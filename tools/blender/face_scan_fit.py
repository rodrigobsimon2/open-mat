"""Fits the base human's head to a face scan and bakes the scan's skin.

Operator 13/12/2026: "quero escanear meu rosto e colocar no game". The scan is only a
target: the head keeps the base human's vertices, UVs and skin weights, and the scan
becomes a morph (offsets per vertex) and a skin texture. Hair is ignored ("pode por
careca mesmo, não considere o cabelo"): above the forehead the base head stays.

Everything is in the Godot frame of the head OBJ (Y up, the face towards +Z).

    blender --background --python tools/blender/face_scan_fit.py -- \
        <head.obj from godot/tools/face_scan_head.gd> <scan.glb> <base skin.png> \
        <out offsets.json> <out skin.png>
"""

import json
import sys

import bpy
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree

# The face, measured from the tip of the nose (metres): how far back it goes, and from
# the chin to the top of the forehead. FADE_M is the soft edge of the region.
BACK_M = 0.095
BELOW_M = 0.085
ABOVE_M = 0.075
FADE_M = 0.025
# Half the width of the forehead that is painted from the scan; past it the hair starts.
TEMPLE_M = 0.055
# Round each eye the head keeps its own lids; the scan's eye is not painted on them.
EYE_M = 0.02
# Texels brighter than this are bare skin (no beard, brows or nostrils).
BARE_LIGHT = 0.25
# The room's light is what changes over more than 1/LIGHT_SPAN of the texture (the face
# is about a sixth of it wide); LIGHT_SHARE
# of it is taken out, never more than LIGHT_LIMIT times brighter or darker.
LIGHT_SPAN = 80
LIGHT_SHARE = 0.85
LIGHT_LIMIT = 1.8
ICP_ROUNDS = 40
SMOOTH_ROUNDS = 6
AGREE = 0.3


def read_obj(path):
    points, uvs, faces, eyes = [], [], [], []
    for line in open(path):
        parts = line.split()
        if not parts:
            continue
        if parts[:2] == ["#", "eye"]:
            eyes.append([float(c) for c in parts[2:5]])
        elif parts[0] == "v":
            points.append([float(c) for c in parts[1:4]])
        elif parts[0] == "vt":
            uvs.append([float(c) for c in parts[1:3]])
        elif parts[0] == "f":
            faces.append([int(corner.split("/")[0]) - 1 for corner in parts[1:4]])
    return np.array(points), np.array(uvs), np.array(faces), np.array(eyes)


def read_scan(path):
    """The scan in the Godot frame: points, triangles, corner UVs and its image."""
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=path)
    scan = next(o for o in bpy.data.objects if o.type == "MESH")
    mesh = scan.data
    mesh.calc_loop_triangles()
    world = [scan.matrix_world @ v.co for v in mesh.vertices]
    points = np.array([[p.x, p.z, -p.y] for p in world])
    triangles = np.array([t.vertices[:] for t in mesh.loop_triangles])
    layer = mesh.uv_layers.active.data
    corner_uvs = np.array([[layer[i].uv[:] for i in t.loops] for t in mesh.loop_triangles])
    image = next(i for i in bpy.data.images if i.size[0] > 0)
    pixels = np.array(image.pixels[:], dtype=np.float32).reshape(image.size[1], image.size[0], -1)
    return points, triangles, corner_uvs, pixels


def smooth(edge):
    return np.clip(edge, 0.0, 1.0) ** 2 * (3.0 - 2.0 * np.clip(edge, 0.0, 1.0))


def face_mask(points, nose):
    """1 on the face, 0 behind the ears, under the chin and above the forehead."""
    back = smooth((points[:, 2] - (nose[2] - BACK_M)) / FADE_M)
    low = smooth((points[:, 1] - (nose[1] - BELOW_M)) / FADE_M)
    high = smooth(((nose[1] + ABOVE_M) - points[:, 1]) / FADE_M)
    return back * low * high


def bare_skin(points, nose):
    """0 on the temples, where the scan shows hair: above the eyes and beside the brows."""
    beside = smooth((np.abs(points[:, 0] - nose[0]) - TEMPLE_M) / 0.015)
    above = smooth((points[:, 1] - (nose[1] + 0.005)) / 0.02)
    return 1.0 - beside * above


def similarity(source, target):
    """Scale, rotation and shift taking `source` points onto `target` (Umeyama)."""
    mean_s, mean_t = source.mean(axis=0), target.mean(axis=0)
    s, t = source - mean_s, target - mean_t
    u, d, vt = np.linalg.svd(t.T @ s / len(source))
    sign = np.eye(3)
    if np.linalg.det(u) * np.linalg.det(vt) < 0:
        sign[2, 2] = -1.0
    rotation = u @ sign @ vt
    scale = np.trace(np.diag(d) @ sign) / s.var(axis=0).sum()
    return scale, rotation, mean_t - scale * rotation @ mean_s


def tree_of(points, triangles):
    return BVHTree.FromPolygons([Vector(p) for p in points], [tuple(t) for t in triangles])


def align(scan, triangles, head, mask):
    """The scan moved onto the head: nose to nose, then closest points on the face."""
    scan = scan + (head[head[:, 2].argmax()] - scan[scan[:, 2].argmax()])
    chosen = np.nonzero(mask > 0.9)[0]
    for _ in range(ICP_ROUNDS):
        tree = tree_of(scan, triangles)
        hits = np.array([tree.find_nearest(Vector(head[i]))[0][:] for i in chosen])
        gap = np.linalg.norm(hits - head[chosen], axis=1)
        keep = gap < np.percentile(gap, 80)
        scale, rotation, shift = similarity(hits[keep], head[chosen][keep])
        scan = scale * scan @ rotation.T + shift
    return scan, float(gap.mean())


def vertex_normals(points, faces):
    normals = np.zeros_like(points)
    cross = np.cross(points[faces[:, 1]] - points[faces[:, 0]], points[faces[:, 2]] - points[faces[:, 0]])
    for corner in range(3):
        np.add.at(normals, faces[:, corner], cross)
    return normals / np.maximum(np.linalg.norm(normals, axis=1, keepdims=True), 1e-9)


def neighbours(count, faces):
    pairs = np.concatenate([faces[:, [0, 1]], faces[:, [1, 2]], faces[:, [2, 0]]])
    pairs = np.concatenate([pairs, pairs[:, ::-1]])
    return pairs[:, 0], pairs[:, 1], np.bincount(pairs[:, 0], minlength=count).astype(float)


def spread(values, fixed, count, faces, rounds):
    """Averages `values` over the mesh, the `fixed` vertices keeping theirs."""
    a, b, degree = neighbours(count, faces)
    start = values.copy()
    for _ in range(rounds):
        total = np.zeros_like(values)
        np.add.at(total, a, values[b])
        values = total / np.maximum(degree, 1.0)[:, None]
        values[fixed] = start[fixed]
    return values


def eye_distance(points, eyes):
    """How far each point is from the nearer eyeball's axis (metres, seen from the front)."""
    return np.min([np.linalg.norm(points[:, :2] - eye[:2], axis=1) for eye in eyes], axis=0)


def wrap(head, faces, scan, triangles, mask, eyes):
    """Offsets taking the head's face onto the scan. Where the head's surface does not
    face the scan's (inside the eyelids, the nostrils, between the lips) the offset is
    carried over from the vertices around, so those folds move with the face. Also
    returns which vertices face the scan: only those take its colours."""
    tree = tree_of(scan, triangles)
    normals = vertex_normals(head, faces)
    scan_normals = np.cross(scan[triangles[:, 1]] - scan[triangles[:, 0]], scan[triangles[:, 2]] - scan[triangles[:, 0]])
    scan_normals /= np.maximum(np.linalg.norm(scan_normals, axis=1, keepdims=True), 1e-9)
    # A scan may be wound either way: make its normals point the way the head's face does.
    if scan_normals[:, 2].mean() < 0:
        scan_normals = -scan_normals
    offsets = np.zeros_like(head)
    sure = np.zeros(len(head), dtype=bool)
    for index in np.nonzero(mask > 0.0)[0]:
        hit, _normal, triangle, _distance = tree.find_nearest(Vector(head[index]))
        offsets[index] = np.array(hit[:]) - head[index]
        sure[index] = normals[index] @ scan_normals[triangle] > AGREE
    # The scan has the eyeball as skin: the lids keep their own shape round the game's
    # eyeball and only follow the face about them.
    sure &= eye_distance(head, eyes) > EYE_M
    offsets[~sure] = 0.0
    held = sure | (mask <= 0.0)
    offsets = spread(offsets, held, len(head), faces, 60)
    offsets = spread(offsets, mask <= 0.0, len(head), faces, SMOOTH_ROUNDS)
    return offsets * mask[:, None], sure


def sample(pixels, uv):
    height, width = pixels.shape[:2]
    x = min(max(uv[0] % 1.0 * (width - 1), 0), width - 1)
    y = min(max(uv[1] % 1.0 * (height - 1), 0), height - 1)
    return pixels[int(round(y)), int(round(x)), :3]


def barycentric(point, corners):
    a, b, c = corners
    v0, v1, v2 = b - a, c - a, point - a
    d00, d01, d11, d20, d21 = v0 @ v0, v0 @ v1, v1 @ v1, v2 @ v0, v2 @ v1
    bottom = d00 * d11 - d01 * d01
    if abs(bottom) < 1e-18:
        return np.array([1.0, 0.0, 0.0])
    v = (d11 * d20 - d01 * d21) / bottom
    w = (d00 * d21 - d01 * d20) / bottom
    return np.array([1.0 - v - w, v, w])


def bake(size, head, uvs, faces, mask, scan, triangles, corner_uvs, pixels):
    """The scan's colours in the head's UVs: an image and how much of it is face."""
    tree = tree_of(scan, triangles)
    colour = np.zeros((size, size, 3), dtype=np.float32)
    alpha = np.zeros((size, size), dtype=np.float32)
    for face in faces[(mask[faces] > 0.0).any(axis=1)]:
        texel = uvs[face] * (size - 1)
        low = np.floor(texel.min(axis=0)).astype(int)
        high = np.ceil(texel.max(axis=0)).astype(int)
        for y in range(max(low[1], 0), min(high[1], size - 1) + 1):
            for x in range(max(low[0], 0), min(high[0], size - 1) + 1):
                share = barycentric(np.array([x, y], dtype=float), texel)
                if share.min() < -0.02:
                    continue
                hit, _normal, triangle, _distance = tree.find_nearest(Vector(share @ head[face]))
                inside = barycentric(np.array(hit[:]), scan[triangles[triangle]])
                colour[y, x] = sample(pixels, inside @ corner_uvs[triangle])
                alpha[y, x] = share @ mask[face]
    return colour, alpha


def read_png(path):
    image = bpy.data.images.load(path)
    image.colorspace_settings.name = "Non-Color"
    return np.array(image.pixels[:], dtype=np.float32).reshape(image.size[1], image.size[0], -1)


def write_png(path, pixels):
    image = bpy.data.images.new("out", pixels.shape[1], pixels.shape[0], alpha=False)
    image.colorspace_settings.name = "Non-Color"
    rgba = np.concatenate([pixels, np.ones(pixels.shape[:2] + (1,), dtype=np.float32)], axis=2)
    image.pixels = rgba.ravel()
    image.filepath_raw = path
    image.file_format = "PNG"
    image.save()


def box_blur(image, radius):
    """Mean of the square of `radius` texels round each texel (edges repeat)."""
    for axis in (0, 1):
        pad = [(radius + 1, radius) if a == axis else (0, 0) for a in (0, 1)]
        total = np.cumsum(np.pad(image, pad, mode="edge"), axis=axis, dtype=np.float64)
        size = image.shape[axis]
        image = (np.take(total, np.arange(size) + 2 * radius + 1, axis=axis)
                 - np.take(total, np.arange(size), axis=axis)) / (2 * radius + 1)
    return image.astype(np.float32)


def even_light(colour, alpha):
    """The scan's colours with the light of the room taken out (operator 13/12/2026:
    "tente equilibrar a iluminação do meu rosto"): the broad brightness of the bare skin
    is brought to its median, so one cheek is not lit and the other in shade, and the
    pores, brows and beard keep their own contrast."""
    light = colour.mean(axis=2)
    bare = ((alpha > 0.5) & (light > BARE_LIGHT)).astype(np.float32)
    radius = colour.shape[0] // LIGHT_SPAN
    weight = bare
    for _ in range(3):  # three boxes are close to a Gaussian
        weight = box_blur(weight, radius)
    known = weight > 0.02
    out = colour.copy()
    for channel in range(3):  # each channel on its own: the light of a room has a colour
        broad = colour[:, :, channel] * bare
        for _ in range(3):
            broad = box_blur(broad, radius)
        middle = np.median(colour[:, :, channel][bare > 0.0])
        gain = np.where(known, middle * weight / np.maximum(broad, 1e-4), 1.0)
        out[:, :, channel] *= np.clip(gain, 1.0 / LIGHT_LIMIT, LIGHT_LIMIT) ** LIGHT_SHARE
    return np.clip(out, 0.0, 1.0)


def compose(base, colour, alpha):
    """The base skin toned to the scan's, with the scanned face laid over it."""
    skin = base[:, :, :3]
    colour = even_light(colour, alpha)
    bare = (alpha > 0.95) & (colour.mean(axis=2) > BARE_LIGHT)  # cheeks and forehead, no beard or brows
    gain = np.median(colour[bare], axis=0) / np.maximum(np.median(skin[bare], axis=0), 1e-4)
    toned = np.clip(skin * gain, 0.0, 1.0)
    return toned * (1.0 - alpha[:, :, None]) + colour * alpha[:, :, None], gain


def main():
    head_path, scan_path, skin_path, offsets_path, out_skin = sys.argv[sys.argv.index("--") + 1:][:5]
    head, uvs, faces, eyes = read_obj(head_path)
    scan, triangles, corner_uvs, pixels = read_scan(scan_path)
    mask = face_mask(head, head[head[:, 2].argmax()])
    scan, gap = align(scan, triangles, head, mask)
    offsets, seen = wrap(head, faces, scan, triangles, mask, eyes)
    moved = np.nonzero(np.linalg.norm(offsets, axis=1) > 0.00005)[0]
    json.dump({"vertex": moved.tolist(), "offset": np.round(offsets[moved], 6).tolist()}, open(offsets_path, "w"))
    base = read_png(skin_path)
    # The base skin stays on the lids and on what faces backwards (inside the mouth).
    lids = smooth((eye_distance(head, eyes) - EYE_M * 0.55) / (EYE_M * 0.45))
    face_side = mask * (vertex_normals(head, faces)[:, 2] > -0.2)
    paint = face_side * lids * bare_skin(head, head[head[:, 2].argmax()])
    colour, alpha = bake(base.shape[0], head + offsets, uvs, faces, paint, scan, triangles, corner_uvs, pixels)
    skin, gain = compose(base, colour, alpha)
    write_png(out_skin, skin)
    print("FIT gap %.4f m, %d vertices moved, largest %.4f m, skin gain %s" % (gap, len(moved), np.linalg.norm(offsets, axis=1).max(), np.round(gain, 3)))


main()
