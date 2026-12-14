"""Removes the room's light from a scanned skin (operator 13/12/2026). Shared by
the processor and tools/blender/face_scan_fit.py."""

import numpy as np

# Texels brighter than this are bare skin (no beard, brows or nostrils).
BARE_LIGHT = 0.25
# The light is what changes over more than 1/LIGHT_SPAN of the texture;
# LIGHT_SHARE of it is taken out, never more than LIGHT_LIMIT times either way.
LIGHT_SPAN = 80
LIGHT_SHARE = 0.85
LIGHT_LIMIT = 1.8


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
    """The broad brightness of the bare skin is brought to its median, so one
    cheek is not lit and the other in shade; pores, brows and beard keep their
    own contrast."""
    light = colour.mean(axis=2)
    bare = ((alpha > 0.5) & (light > BARE_LIGHT)).astype(np.float32)
    if not bare.any():
        return colour.copy()
    radius = max(colour.shape[0] // LIGHT_SPAN, 1)
    weight = bare
    for _ in range(3):  # three boxes are close to a Gaussian
        weight = box_blur(weight, radius)
    known = weight > 0.02
    out = colour.copy()
    for channel in range(3):  # each channel on its own: a room's light has a colour
        broad = colour[:, :, channel] * bare
        for _ in range(3):
            broad = box_blur(broad, radius)
        middle = np.median(colour[:, :, channel][bare > 0.0])
        gain = np.where(known, middle * weight / np.maximum(broad, 1e-4), 1.0)
        out[:, :, channel] *= np.clip(gain, 1.0 / LIGHT_LIMIT, LIGHT_LIMIT) ** LIGHT_SHARE
    return np.clip(out, 0.0, 1.0)
