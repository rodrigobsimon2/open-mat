"""Small triangle rasteriser: depth maps of a view and the UV layout of the head."""

import numpy as np


def triangles_in(points, triangles, width, height):
    """Yields (index, xs, ys, barycentric [N,3]) for the pixel centres inside
    each triangle of 2D `points`."""
    for index, triangle in enumerate(triangles):
        a, b, c = points[triangle]
        low = np.maximum(np.ceil(np.minimum(np.minimum(a, b), c)), 0).astype(int)
        high = np.minimum(np.floor(np.maximum(np.maximum(a, b), c)), [width - 1, height - 1]).astype(int)
        if (high < low).any():
            continue
        area = (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])
        if abs(area) < 1e-12:
            continue
        xs, ys = np.meshgrid(np.arange(low[0], high[0] + 1), np.arange(low[1], high[1] + 1))
        xs, ys = xs.ravel(), ys.ravel()
        v = ((xs - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (ys - a[1])) / area
        w = ((b[0] - a[0]) * (ys - a[1]) - (xs - a[0]) * (b[1] - a[1])) / area
        u = 1.0 - v - w
        inside = (u >= -1e-6) & (v >= -1e-6) & (w >= -1e-6)
        if inside.any():
            yield index, xs[inside], ys[inside], np.stack([u, v, w], axis=1)[inside]


def depth(points, z, triangles, width, height):
    """Z of the nearest surface at each pixel, inf where nothing is."""
    out = np.full((height, width), np.inf)
    for index, xs, ys, share in triangles_in(points, triangles, width, height):
        # 1/z is what varies linearly on screen.
        value = 1.0 / (share @ (1.0 / z[triangles[index]]))
        out[ys, xs] = np.minimum(out[ys, xs], value)
    return out


def spread(values, mask, uv, triangles, size):
    """One value per vertex over the texels of a size x size atlas, 0 off the face."""
    out = np.zeros((size, size), np.float32)
    for index, xs, ys, share in triangles_in(uv * size - 0.5, triangles, size, size):
        corner = triangles[index]
        if mask[corner].any():
            out[ys, xs] = share @ values[corner]
    return out


def unwrap(vertices, normals, mask, uv, triangles, size):
    """Position, normal and face weight of every texel of a size x size atlas."""
    positions = np.zeros((size, size, 3))
    directions = np.zeros((size, size, 3))
    weight = np.zeros((size, size))
    for index, xs, ys, share in triangles_in(uv * size - 0.5, triangles, size, size):
        corner = triangles[index]
        if not mask[corner].any():
            continue
        positions[ys, xs] = share @ vertices[corner]
        directions[ys, xs] = share @ normals[corner]
        weight[ys, xs] = share @ mask[corner]
    directions /= np.maximum(np.linalg.norm(directions, axis=2, keepdims=True), 1e-12)
    return positions, directions, weight
