"""Projects the photos onto the head's UVs and blends them with the base skin
(plan v4, section 6). `bake` is the NumPy reference; openmat_face is the same
thing in Rust (TEXTURE_BACKEND=rust)."""

import os

import numpy as np

import face_core
import raster
from face_light import BARE_LIGHT, even_light

TILE = 256
# The face, from the tip of the nose in the fitting frame (metres), as in
# tools/blender/face_scan_fit.py.
BACK_M, BELOW_M, ABOVE_M, FADE_M = 0.095, 0.085, 0.075, 0.025
# How far the base skin may be darkened or lightened towards the photos.
TONE_LIMITS = (0.25, 1.6)


def smooth(edge):
    edge = np.clip(edge, 0.0, 1.0)
    return edge * edge * (3.0 - 2.0 * edge)


def face_mask(vertices):
    """1 on the face, 0 behind the ears, under the chin and above the forehead."""
    nose = vertices[vertices[:, 2].argmin()]
    back = smooth((nose[2] + BACK_M - vertices[:, 2]) / FADE_M)
    low = smooth((nose[1] + BELOW_M - vertices[:, 1]) / FADE_M)
    high = smooth((vertices[:, 1] - (nose[1] - ABOVE_M)) / FADE_M)
    return back * low * high


def tone(base_rgb, face_texels, photo_skin):
    """The whole base skin brought to the colour of the player's own, so neck and
    body match the face. Both samples are [N,3] sRGB; bare, lit skin only."""
    def middle(sample):
        lit = sample[sample.mean(axis=1) > BARE_LIGHT * 255]
        return np.median(lit if len(lit) else sample, axis=0)

    gain = np.clip(middle(photo_skin) / np.maximum(middle(face_texels), 1.0), *TONE_LIMITS)
    return np.clip(np.round(base_rgb * gain), 0, 255).astype(np.uint8)


def linear(rgb):
    return np.where(rgb <= 0.04045, rgb / 12.92, ((rgb + 0.055) / 1.055) ** 2.4)


def srgb(value):
    value = np.clip(value, 0.0, 1.0)
    return np.where(value <= 0.0031308, value * 12.92, 1.055 * value ** (1 / 2.4) - 0.055)


def bake_numpy(positions, normals, triangles, uv, mask, views, base_rgb):
    """views: {rgb uint8, mask bool, camera (fx,fy,cx,cy), pose [6], quality}.
    Returns (albedo uint8 sRGB, coverage bool)."""
    size = base_rgb.shape[0]
    points, directions, weight = raster.unwrap(positions, normals, mask, uv, triangles, size)
    prepared = []
    for view in views:
        xy, z = face_core.projetar(positions, view["pose"], view["camera"])
        height, width = view["rgb"].shape[:2]
        prepared.append((view, linear(view["rgb"] / 255.0), raster.depth(xy, z, triangles, width, height)))
    skin = linear(base_rgb / 255.0)
    out, coverage = skin.copy(), np.zeros((size, size), bool)
    for top in range(0, size, TILE):
        for left in range(0, size, TILE):
            tile = (slice(top, top + TILE), slice(left, left + TILE))
            if not (weight[tile] > 0).any():
                continue
            samples = [face_core.amostrar(points[tile], directions[tile], view["pose"], view["camera"],
                                          image, depth, view["mask"], view["quality"])
                       for view, image, depth in prepared]
            colour, seen = face_core.fundir(skin[tile], samples)
            share = weight[tile][..., None]
            out[tile] = colour * share + skin[tile] * (1 - share)
            coverage[tile] = seen & (weight[tile] > 0)
    return np.round(srgb(out) * 255).astype(np.uint8), coverage


def bake(positions, normals, triangles, uv, mask, views, base_rgb, backend=""):
    if (backend or os.environ.get("TEXTURE_BACKEND", "python")) != "rust":
        return bake_numpy(positions, normals, triangles, uv, mask, views, base_rgb)
    import openmat_face

    size = base_rgb.shape[0]
    weight = raster.spread(mask, mask, uv, triangles, size)
    result = openmat_face.bake_uv(
        positions=positions.astype(np.float32), normals=normals.astype(np.float32),
        triangles=triangles.astype(np.uint32),
        corner_uv=np.ascontiguousarray(uv[triangles], dtype=np.float32),
        face_mask=weight,
        views=[dict(view, camera=[float(v) for v in view["camera"]], pose=[float(v) for v in view["pose"]])
               for view in views],
        base_rgb=np.ascontiguousarray(base_rgb), tile_size=TILE)
    return result["albedo"], result["coverage"]


def finish(albedo, coverage, base_rgb):
    """Takes the room's light out of what the photos painted, once."""
    painted = albedo.astype(np.float32) / 255
    out = even_light(painted, coverage.astype(np.float32))
    del painted  # 2048 x 2048 texels: every spare copy counts against 1 GB
    out = np.round(out * 255).astype(np.uint8)
    out[~coverage] = base_rgb[~coverage]
    return out
