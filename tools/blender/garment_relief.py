"""Relief of a sculpted garment as a flat drawing (operator 10/12/2026:
uniforms). A Tripo garment has real seams, hems and folds; the game's garment
is a slice of the base human, smooth. This measures how far each point of the
sculpture stands out of its own smoothed shape and draws it, front | back, as
the grey sheet `rashguard_kit relief` fits onto the game's garment:

  ~/tools/blender/blender --background --python tools/blender/garment_relief.py -- \
      inputs/garment_models/rash_guard.fbx OUT.png [SPAN_M]

The sculpture stands facing +X. Grey 128 is flush; FULL_M either way is
black or white; pure white paper surrounds it (never reached by the cloth).
"""

import sys

import bpy
import numpy as np

SIDE = 2048
MARGIN = 1.04
# The sculpture's widest span in metres on a fighter, so depths are real:
# 1.5 a long-sleeve shirt with the arms out, 0.55 a pair of shorts.
SPAN_M = 1.5
# Folds wider than this are the body's shape, which the game already has.
FOLD_M = 0.012
FULL_M = 0.004
PAPER = 255
CLOTH = (4, 235)


def load_mesh(path, span):
    """Vertices (x right, y depth to the viewer, z up, seen from the front) and triangles."""
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=path)
    item = next(o for o in bpy.data.objects if o.type == "MESH")
    item.data.calc_loop_triangles()
    points = np.empty(len(item.data.vertices) * 3)
    item.data.vertices.foreach_get("co", points)
    matrix = np.array(item.matrix_world)
    points = points.reshape(-1, 3) @ matrix[:3, :3].T + matrix[:3, 3]
    triangles = np.empty(len(item.data.loop_triangles) * 3, dtype=np.int32)
    item.data.loop_triangles.foreach_get("vertices", triangles)
    facing = np.stack([points[:, 1], points[:, 0], points[:, 2]], axis=1)
    return facing * (span / np.ptp(facing[:, 0])), triangles.reshape(-1, 3)


def neighbours(triangles):
    pairs = np.concatenate([triangles[:, [0, 1]], triangles[:, [1, 2]], triangles[:, [2, 0]]])
    pairs = np.unique(np.sort(pairs, axis=1), axis=0)
    return np.concatenate([pairs[:, 0], pairs[:, 1]]), np.concatenate([pairs[:, 1], pairs[:, 0]])


def smoothed(values, links, rounds):
    """`values` averaged over the mesh's neighbours `rounds` times."""
    start, end = links
    count = np.maximum(np.bincount(start, minlength=len(values)), 1)
    out = values.copy()
    for _ in range(rounds):
        out = np.stack([np.bincount(start, out[end, k], len(values)) / count for k in range(out.shape[1])], axis=1)
    return out


def relief(points, triangles):
    """Metres each vertex stands out of the garment's smooth shape."""
    links = neighbours(triangles)
    edge = np.median(np.linalg.norm(points[links[0]] - points[links[1]], axis=1))
    rounds = int((FOLD_M / edge) ** 2)
    base = smoothed(points, links, rounds)
    corners = base[triangles]
    faces = np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0])
    normals = np.stack([sum(np.bincount(triangles[:, c], faces[:, k], len(points)) for c in range(3)) for k in range(3)], axis=1)
    normals /= np.maximum(np.linalg.norm(normals, axis=1, keepdims=True), 1e-12)
    out = np.sum((points - base) * normals, axis=1, keepdims=True)
    if np.sum(normals * (points - points.mean(axis=0))) < 0:
        out = -out
    # Round limbs shrink as a whole when smoothed: only local differences count.
    return (out - smoothed(out, links, rounds))[:, 0]


def draw(points, triangles, heights, frame, toward):
    """SIDE x SIDE grey view; `toward` is +1 from the front, -1 from behind."""
    centre, scale = frame
    x = (0.5 + toward * (points[:, 0] - centre[0]) / scale) * SIDE
    y = (0.5 - (points[:, 2] - centre[1]) / scale) * SIDE
    grey = np.clip(128 + heights / FULL_M * 127, *CLOTH)
    image = np.full((SIDE, SIDE), PAPER, dtype=np.float32)
    nearest = np.full((SIDE, SIDE), -np.inf, dtype=np.float32)
    flat = np.stack([x, y], axis=1)[triangles]
    reach = np.ptp(flat, axis=1).max(axis=1)
    # Every triangle as a grid of samples at least two to a pixel.
    for low, high in ((0, 4), (4, 12), (12, 40), (40, SIDE)):
        group = triangles[(reach >= low) & (reach < high)]
        stamp(image, nearest, group, (x, y, points[:, 1] * toward, grey), min(high, 160) * 2)
    return image


def stamp(image, nearest, triangles, values, steps):
    for a in range(steps + 1):
        weights = [(a, b, steps - a - b) for b in range(steps + 1 - a)]
        for weight in weights:
            mixed = [value[triangles] @ (np.array(weight) / steps) for value in values]
            order = np.argsort(mixed[2])
            px, py = mixed[0][order].astype(int), mixed[1][order].astype(int)
            depth, tone = mixed[2][order], mixed[3][order]
            wins = depth > nearest[py, px]
            nearest[py[wins], px[wins]] = depth[wins]
            image[py[wins], px[wins]] = tone[wins]


def save(image, path):
    rows, columns = image.shape
    pixels = np.ones((rows, columns, 4), dtype=np.float32)
    pixels[:, :, :3] = (image / 255.0)[::-1, :, None]
    sheet = bpy.data.images.new("relief", columns, rows)
    sheet.colorspace_settings.name = "Non-Color"
    sheet.pixels.foreach_set(pixels.ravel())
    sheet.filepath_raw, sheet.file_format = path, "PNG"
    sheet.save()


def main():
    source, out, *span = sys.argv[sys.argv.index("--") + 1 :]
    points, triangles = load_mesh(source, float(span[0]) if span else SPAN_M)
    heights = relief(points, triangles)
    low, high = points.min(axis=0), points.max(axis=0)
    frame = ((low + high)[[0, 2]] / 2, max(np.ptp(points[:, 0]), np.ptp(points[:, 2])) * MARGIN)
    views = [draw(points, triangles, heights, frame, toward) for toward in (1, -1)]
    save(np.hstack(views), out)
    print("relief", out, "mm at 1/50/99%:", np.round(np.percentile(heights, [1, 50, 99]) * 1000, 2))


main()
