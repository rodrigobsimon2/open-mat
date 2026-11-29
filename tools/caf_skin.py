"""Compose a CAF character's 2048x2048 skin atlas from the original texture layers.

REA evidence (docs/modelos_genericos.md, probes caf_parts*_probe, caf_compose_probe):
- static_x.mpc:sys/caftexlist ("DATA"): 27 named regions (face 2048x704 at 0,0; body
  1152x576 at 448,704; arm_l/r, hand_l/r, leg_l/r, foot_l/r ...) of {w, h, x, y} and up
  to 11 layers {0, 0, record slot << 8, 0, w, h, x, y} (w = 0: whole region). Per-slot
  flags (bit0 diffuse, bit1 mask, bit2 normal) at +0x178c.
- Slot -> texture dir table at 0x833226a0 (to0, tb2, tr0, tf0, tw0, th1, th0, ...), item
  texture folder = catalog item +4 (tools.caf_parts.Item.texture).
- Layer files are plain DXT1/DXT5 DDS wrapped in YZLI; grayscale detail, A = coverage.
- 0x82800dc8 tints each layer on the GPU with an HSV colour from the record
  (rec + (index + 0x60) * 4: hue = s32 >> 22 degrees, sat/val = signed bytes * 0.01).
The Xenos pixel shader itself is not reproduced. Observed channels: the diffuse alpha is
skin luminance (scalp/face th0, eyes th1, lower face th2...), later layers replacing
earlier ones in their rect; the RGB is hair (scalp, brows, beard) tinted with the record
hair colour and covered by the layer mask. Output is downsampled to 1024 for runtime.

Example:
    python3 -m tools.caf_skin DAT/chara/990/990.prm out.png
"""

from __future__ import annotations

import colorsys
import re
import struct

# Layers whose diffuse alpha carries skin luminance (scalp/face th0, eyes th1, beard
# areas th2..th5, ears te0/te1) and whose RGB carries hair (scalp hair, brows, beard),
# masked by the "*m.dds" coverage (DUMY header + embedded DXT1, same in R/G/B).
# th4/th5 (43/42) are marks and scars: left out (operator: "manchas" on the faces).
SKIN_DETAIL_SLOTS = (9, 6, 39, 40, 45, 48)
HAIR_SLOTS = {9, 6, 39, 40, 1}
# Face skin alpha sits around 0.4 (102/255) on mid skin: that maps to the plain tone.
SKIN_DETAIL_NEUTRAL = 102.0
FEATHER_PX = 32.0
# Share of the skin detail contrast kept: at full strength the pores read as dirt.
DETAIL_STRENGTH = 0.5
# Half side of the box each detail texel is compared with (texels of the layer).
DETAIL_LEVEL_RADIUS_PX = 24
BEARD_STRENGTH = 0.75
# Face atlas (2048 px) area below the eyes: cheeks, moustache, chin and the neck patch.
BEARD_ZONE = (700, 272, 1360, 704)
BEARD_FLOOR = 0.92
# Face atlas area whose skin detail is cleaned: from the brows to the neck patch.
FACE_CLEAN_ZONE = (620, 110, 1440, 780)
FACE_CLEAN_FEATHER_PX = 70
# Eyebrows in the face atlas: their hair stays at BEARD_STRENGTH.
BROW_ZONE = (850, 160, 1200, 255)
BASE_TONE_HSV = (24.0, 0.42, 0.74)
HAIR_COLOR_INDEX = 2
SKIN_COLOR_INDEX = 0
from tools.caf_scalp import (
    ISLAND_PAD_PX,
    SCALP_GAP_MAX_PX,
    SCALP_ROW_GAP_PX,
    fill_scalp_gaps,
    grow_islands,
)

ATLAS = 2048
# Hair texels at least this covered count as hair when the scalp mesh's
# uncovered borders are painted (tools/caf_scalp.py).
HAIR_EDGE_COVER = 0.5


def decode_dxt(dds: bytes) -> tuple[int, int, bytes]:
    """Top mip of a little-endian DXT1/DXT5 DDS as RGBA8."""
    height, width = struct.unpack_from("<2I", dds, 12)
    fourcc = dds[84:88]
    data = dds[128:]
    block = 8 if fourcc == b"DXT1" else 16
    out = bytearray(width * height * 4)
    bw, bh = (width + 3) // 4, (height + 3) // 4

    def rgb565(value: int) -> tuple[int, int, int]:
        return (
            (value >> 11 & 31) * 255 // 31,
            (value >> 5 & 63) * 255 // 63,
            (value & 31) * 255 // 31,
        )

    for by in range(bh):
        for bx in range(bw):
            at = (by * bw + bx) * block
            alphas = None
            if fourcc == b"DXT5":
                a0, a1 = data[at], data[at + 1]
                bits = int.from_bytes(data[at + 2 : at + 8], "little")
                if a0 > a1:
                    table = [a0, a1] + [
                        ((6 - i) * a0 + (i + 1) * a1) // 7 for i in range(6)
                    ]
                else:
                    table = (
                        [a0, a1]
                        + [((4 - i) * a0 + (i + 1) * a1) // 5 for i in range(4)]
                        + [0, 255]
                    )
                alphas = [table[(bits >> (3 * i)) & 7] for i in range(16)]
                at += 8
            c0, c1, selectors = struct.unpack_from("<HHI", data, at)
            p0, p1 = rgb565(c0), rgb565(c1)
            if c0 > c1 or fourcc != b"DXT1":
                palette = [
                    p0,
                    p1,
                    tuple((2 * a + b) // 3 for a, b in zip(p0, p1)),
                    tuple((a + 2 * b) // 3 for a, b in zip(p0, p1)),
                ]
            else:
                palette = [
                    p0,
                    p1,
                    tuple((a + b) // 2 for a, b in zip(p0, p1)),
                    (0, 0, 0),
                ]
            for i in range(16):
                x, y = bx * 4 + i % 4, by * 4 + i // 4
                if x < width and y < height:
                    color = palette[(selectors >> (2 * i)) & 3]
                    q = (y * width + x) * 4
                    out[q : q + 4] = bytes((*color, alphas[i] if alphas else 255))
    return width, height, bytes(out)


def record_color(record: bytes, index: int) -> tuple[float, float, float]:
    """HSV (degrees, 0..1-ish, 0..1-ish) of record colour `index` (0x82800dc8)."""
    word = struct.unpack_from(">i", record, (0x60 + index) * 4)[0]
    unsigned = word & 0xFFFFFFFF
    hue = word >> 22
    sat = ((unsigned << 10 | unsigned >> 22) & 0xFFFFFFFF) >> 24
    val = ((unsigned << 18 | unsigned >> 14) & 0xFFFFFFFF) >> 24
    signed = lambda v: v - 256 if v > 127 else v  # noqa: E731
    return float(hue), signed(sat) * 0.01, signed(val) * 0.01


def skin_tone(record: bytes) -> tuple[int, int, int]:
    """Base tone shifted by colour 0 (small signed offsets in the referee/fighter records)."""
    dh, ds, dv = record_color(record, SKIN_COLOR_INDEX)
    h = (BASE_TONE_HSV[0] + max(-15.0, min(15.0, dh))) / 360.0
    s = min(1.0, max(0.0, BASE_TONE_HSV[1] + ds * 0.5))
    v = min(1.0, max(0.0, BASE_TONE_HSV[2] + dv * 0.5))
    return tuple(round(c * 255) for c in colorsys.hsv_to_rgb(h, s, v))  # type: ignore[return-value]


def hair_color(record: bytes) -> tuple[int, int, int]:
    h, s, v = record_color(record, HAIR_COLOR_INDEX)
    rgb = colorsys.hsv_to_rgb(
        (h % 360) / 360.0, min(1.0, max(0.0, s)), min(1.0, max(0.0, v))
    )
    return tuple(round(c * 255) for c in rgb)  # type: ignore[return-value]


def parse_regions(texlist: bytes) -> list[dict[str, object]]:
    regions = []
    for match in re.finditer(rb"[a-z_]{3,}", texlist):
        values = struct.unpack_from(">96H", texlist, match.start() + 16)
        layers = []
        for k in range(11):
            entry = values[4 + 8 * k : 12 + 8 * k]
            if len(entry) == 8 and (entry[2] >> 8) != 0xFF and (entry[2] or entry[4]):
                layers.append(
                    {
                        "slot": entry[2] >> 8,
                        "w": entry[4],
                        "h": entry[5],
                        "x": entry[6],
                        "y": entry[7],
                    }
                )
        regions.append(
            {
                "name": match.group().decode(),
                "w": values[0],
                "h": values[1],
                "x": values[2],
                "y": values[3],
                "layers": layers,
            }
        )
    return regions


def _rect(region: dict, layer: dict) -> tuple[int, int, int, int]:
    if layer["w"]:  # layer rects are absolute atlas coordinates
        return layer["x"], layer["y"], layer["w"], layer["h"]
    return region["x"], region["y"], region["w"], region["h"]


def _samples(rect: tuple[int, int, int, int], width: int, height: int):
    # Layers sit at native size from the rect origin: the rect is the slot's
    # maximum footprint (th0 is 1664x512 in a 1664x640 rect); stretching it
    # shifted the features against the head UVs (render 28/11/2026).
    ox, oy, rw, rh = rect
    rw, rh = min(rw, width), min(rh, height)
    for y in range(rh):
        ty = oy + y
        if 0 <= ty < ATLAS:
            sy = y * height // rh
            for x in range(rw):
                tx = ox + x
                if 0 <= tx < ATLAS:
                    yield ty * ATLAS + tx, sy * width + x * width // rw


def local_levels(
    width: int, height: int, pixels: bytes, radius: int, fallback: float
) -> list[float]:
    """Mean visible alpha (> 8) around each texel of a detail layer, box of `radius`.

    Each texel is compared with its own surroundings, so a layer only adds its
    fine detail. With one level for all layers the forehead came out 23%
    lighter than the cheeks, with a straight border between both layers
    (operator 29/11/2026: "manchas no rosto").
    Example: a layer of constant alpha 90 -> 90.0 everywhere.
    """
    stride = width + 1
    total = [0] * (stride * (height + 1))
    count = [0] * (stride * (height + 1))
    for y in range(height):
        row_total = row_count = 0
        for x in range(width):
            alpha = pixels[(y * width + x) * 4 + 3]
            if alpha > 8:
                row_total += alpha
                row_count += 1
            at = (y + 1) * stride + x + 1
            total[at] = total[at - stride] + row_total
            count[at] = count[at - stride] + row_count
    levels = [fallback] * (width * height)
    for y in range(height):
        top, bottom = max(0, y - radius) * stride, min(height, y + radius + 1) * stride
        for x in range(width):
            left, right = max(0, x - radius), min(width, x + radius + 1)
            seen = (
                count[bottom + right]
                - count[bottom + left]
                - count[top + right]
                + count[top + left]
            )
            if seen:
                levels[y * width + x] = (
                    total[bottom + right]
                    - total[bottom + left]
                    - total[top + right]
                    + total[top + left]
                ) / seen
    return levels


def detail_factor(alpha: int, level: float) -> float:
    """Tone multiplier of one detail texel, with the grain at DETAIL_STRENGTH.

    Example: detail_factor(150, 100.0) -> 1.25 at strength 0.5
    """
    return 1.0 + (max(0.25, min(1.5, alpha / level)) - 1.0) * DETAIL_STRENGTH


def mask_cover(pixels: bytes, width: int, height: int, u: float, v: float) -> float:
    """Hair coverage (0-1) of an RGBA mask at texel position (u, v), bilinear.

    The masks are smaller than the layers they cut; read with the nearest texel
    they drew square steps along the nape hairline (render 29/11/2026).
    Example: half way between a 0 and a 255 texel -> 0.5
    """
    x0 = min(max(int(u), 0), width - 1)
    y0 = min(max(int(v), 0), height - 1)
    x1, y1 = min(x0 + 1, width - 1), min(y0 + 1, height - 1)
    fx, fy = min(max(u - x0, 0.0), 1.0), min(max(v - y0, 0.0), 1.0)
    top = pixels[(y0 * width + x0) * 4] * (1 - fx) + pixels[(y0 * width + x1) * 4] * fx
    bottom = (
        pixels[(y1 * width + x0) * 4] * (1 - fx) + pixels[(y1 * width + x1) * 4] * fx
    )
    return (top * (1 - fy) + bottom * fy) / 255.0


def hair_strength(tx: int, ty: int) -> float:
    """How fully the hair colour covers the skin at an atlas texel.

    Full on the scalp: at 75% the skin showed through and the dark hair cards
    drew lines over a lighter head (operator 29/11/2026: "linhas na cabeça").
    The brows (BROW_ZONE) keep the softer BEARD_STRENGTH.
    Example: hair_strength(100, 100) -> 1.0
    """
    x0, y0, x1, y1 = BROW_ZONE
    return BEARD_STRENGTH if x0 <= tx < x1 and y0 <= ty < y1 else 1.0


def clean_face(
    detail: list[float], size: int, zone: tuple[int, int, int, int], feather: int
) -> None:
    """Lift the dark skin detail inside `zone` (x0, y0, x1, y1) towards BEARD_FLOOR.

    The effect fades in over `feather` texels from the zone border: with a hard
    border the cleaned cheeks ended in a straight line under the eyes and beside
    the ears, and the nose above it stayed dark (operator 29/11/2026: "manchas
    no rosto"). Example: a 0.5 texel deep inside the zone becomes 0.815.
    """
    x0, y0, x1, y1 = zone
    for y in range(max(0, y0), min(size, y1)):
        row = y * size
        for x in range(max(0, x0), min(size, x1)):
            value = detail[row + x]
            if value < BEARD_FLOOR:
                weight = min(1.0, min(x - x0, y - y0, x1 - 1 - x, y1 - 1 - y) / feather)
                cleaned = BEARD_FLOOR + (value - BEARD_FLOOR) * 0.25
                detail[row + x] = value + (cleaned - value) * weight


def compose(
    record: bytes,
    regions: list[dict[str, object]],
    layer_source,
    scalp: bytearray | None = None,
) -> bytes:
    """layer_source(slot) -> (diffuse (w, h, rgba), mask (w, h, rgba) | None) or None.
    scalp: UV island map of the scalp mesh (caf_scalp.scalp_islands) or None.
    Returns 2048x2048 RGB: tone x skin detail, then hair colour over masked hair."""
    tone = skin_tone(record)
    hair = hair_color(record)
    detail = [1.0] * (ATLAS * ATLAS)
    hair_layers = []
    neutral = SKIN_DETAIL_NEUTRAL
    base = layer_source(
        9
    )  # scalp/face base (th0): its median skin alpha is the plain tone
    if base is not None:
        alphas = sorted(a for a in base[0][2][3::4] if a > 8)
        if alphas:
            neutral = float(alphas[len(alphas) // 2])
    for region in regions[:10]:
        for layer in region["layers"]:
            slot = layer["slot"]
            if slot not in SKIN_DETAIL_SLOTS and slot not in HAIR_SLOTS:
                continue
            source = layer_source(slot)
            if source is None:
                continue
            (width, height, pixels), mask = source
            rect = _rect(region, layer)
            if slot in SKIN_DETAIL_SLOTS:
                levels = local_levels(
                    width, height, pixels, DETAIL_LEVEL_RADIUS_PX, neutral
                )
                ox, oy = rect[0], rect[1]
                rw, rh = min(rect[2], width), min(rect[3], height)
                for target, sample in _samples(rect, width, height):
                    alpha = pixels[sample * 4 + 3]
                    if alpha > 8:
                        # Feather the layer edge so a replaced patch (e.g. the chin
                        # layer over the neck) does not leave a visible band.
                        tx, ty = target % ATLAS - ox, target // ATLAS - oy
                        edge = min(tx, ty, rw - 1 - tx, rh - 1 - ty)
                        weight = min(1.0, max(0.0, edge / FEATHER_PX))
                        new = detail_factor(alpha, levels[sample])
                        detail[target] += (new - detail[target]) * weight
            if slot in HAIR_SLOTS and mask is not None:
                hair_layers.append((rect, (width, height, pixels), mask))
    # Clean shave (operator 28/11/2026: "rostos sujos de barba"): no stubble shading
    # in the beard zone of the face atlas.
    clean_face(detail, ATLAS, FACE_CLEAN_ZONE, FACE_CLEAN_FEATHER_PX)
    atlas = bytearray(ATLAS * ATLAS * 3)
    for index, factor in enumerate(detail):
        atlas[index * 3 : index * 3 + 3] = bytes(
            min(255, int(c * factor)) for c in tone
        )
    hair_mask = bytearray(ATLAS * ATLAS)
    for rect, (width, height, pixels), (mw, mh, mpx) in hair_layers:
        for target, sample in _samples(rect, width, height):
            u = (sample % width + 0.5) * mw / width - 0.5
            v = (sample // width + 0.5) * mh / height - 0.5
            tx, ty = target % ATLAS, target // ATLAS
            if (
                BEARD_ZONE[0] <= tx < BEARD_ZONE[2]
                and BEARD_ZONE[1] <= ty < BEARD_ZONE[3]
            ):
                continue  # beard and moustache hair: clean shave
            cover = hair_strength(tx, ty) * mask_cover(mpx, mw, mh, u, v)
            if cover <= 0.02:
                continue
            shade = 0.25 + 0.75 * pixels[sample * 4] / 255.0  # colour x strand gray
            o = target * 3
            for c in range(3):
                base = atlas[o + c]
                atlas[o + c] = int(
                    max(0, min(255, base + (hair[c] * shade - base) * cover))
                )
            if cover >= HAIR_EDGE_COVER:
                hair_mask[target] = 1
    if scalp is not None:
        padded = grow_islands(scalp, ATLAS, ISLAND_PAD_PX)
        fill_scalp_gaps(
            atlas,
            hair_mask,
            padded,
            ATLAS,
            SCALP_GAP_MAX_PX + ISLAND_PAD_PX,
            row_gap=SCALP_ROW_GAP_PX + ISLAND_PAD_PX,
        )
    return bytes(atlas)


# Region -> muscle normal file prefix in the tf0 folder of record slot 3 (1, 0).
MUSCLE_NORMALS = {
    "body": "bo",
    "arm_l": "al",
    "arm_r": "ar",
    "hand_l": "hl",
    "hand_r": "hr",
    "leg_l": "ll",
    "leg_r": "lr",
    "foot_l": "fl",
    "foot_r": "fr",
}
# Face "fan" normals blotched the composed face in Godot's lighting (operator, 28/11/2026):
# only the body muscle normals are used.
FACE_NORMAL_SLOTS: tuple[int, ...] = ()


def compose_normals(
    regions: list[dict[str, object]], muscle_source, face_source
) -> bytes:
    """2048x2048 RGB tangent normals (OpenGL): muscle_source(prefix) / face_source(slot)
    return decoded RGB normal images (w, h, rgb) or None."""
    atlas = bytearray(b"\x80\x80\xff" * (ATLAS * ATLAS))
    by_name = {r["name"]: r for r in regions[:10]}
    for name, prefix in MUSCLE_NORMALS.items():
        region = by_name.get(name)
        image = muscle_source(prefix) if region else None
        if image is None:
            continue
        width, height, rgb = image
        ox, oy, rw, rh = region["x"], region["y"], region["w"], region["h"]
        for y in range(rh):
            sy = y * height // rh
            row = (oy + y) * ATLAS
            for x in range(rw):
                q = (sy * width + x * width // rw) * 3
                o = (row + ox + x) * 3
                atlas[o : o + 3] = rgb[q : q + 3]
    face = by_name.get("face")
    for layer in face["layers"] if face else []:
        if layer["slot"] not in FACE_NORMAL_SLOTS:
            continue
        image = face_source(layer["slot"])
        if image is None:
            continue
        width, height, rgb = image
        for target, sample in _samples(_rect(face, layer), width, height):
            atlas[target * 3 : target * 3 + 3] = rgb[sample * 3 : sample * 3 + 3]
    return bytes(atlas)


def downsample(rgb: bytes, size: int, factor: int) -> bytes:
    out = bytearray()
    for y in range(0, size, factor):
        row = y * size
        for x in range(0, size, factor):
            q = (row + x) * 3
            out += rgb[q : q + 3]
    return bytes(out)
