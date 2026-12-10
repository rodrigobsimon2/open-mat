"""Street clothes and shoes of officials and coaches, on the base human.

Operator 09/12/2026: referees and coaches come from the same base as the
fighters. The clothes are MakeHuman's own CC0 suits and shoes. MPFB fits each
to the sampled body; here it is laid on the CAF skeleton with the weights of
the body points its .mhclo file ties every vertex to, and measured again for
the shapes that change the body (the face's do not reach the clothes).
"""

from __future__ import annotations

import os
from pathlib import Path

import bpy
import numpy as np

import human_fit
import human_mpfb
import human_shapes

## (part, asset folder, asset name, MPFB type)
PROXIES = (
    ("suit", "clothes", "male_elegantsuit01", "Clothes"),
    ("shirt", "clothes", "male_casualsuit01", "Clothes"),
    ("striped", "clothes", "male_casualsuit03", "Clothes"),
    ("tee", "clothes", "male_casualsuit04", "Clothes"),
    ("jacket", "clothes", "male_casualsuit05", "Clothes"),
    ("white_tee", "clothes", "male_casualsuit06", "Clothes"),
    ("woman_tee", "clothes", "female_casualsuit01", "Clothes"),
    ("shoes_black", "clothes", "shoes03", "Clothes"),
    ("shoes_brown", "clothes", "shoes01", "Clothes"),
    ("shoes_white", "clothes", "shoes05", "Clothes"),
    ("shoes_blue", "clothes", "shoes06", "Clothes"),
)
PARTS = tuple(part for part, _, _, _ in PROXIES)
## How far the socks are drawn in, as a share of their radius.
SOCK_PULL = 0.22
BODY_KINDS = ("grid", "race", "age")


def tied_weights(path: str, body: np.ndarray) -> np.ndarray:
    """Weights of a garment's vertices from the .mhclo "verts" table: one
    body vertex, or three with their shares."""
    rows, reading = [], False
    for line in Path(path).read_text(encoding="utf-8", errors="replace").splitlines():
        fields = line.split()
        if fields[:1] == ["verts"]:
            reading = True
        elif reading and fields and fields[0].lstrip("-").isdigit() and len(fields) in (1, 9):
            ids = [int(v) for v in fields[:3]] if len(fields) == 9 else [int(fields[0])]
            shares = np.clip([float(v) for v in fields[3:6]], 0.0, None) if len(fields) == 9 else np.ones(1)
            rows.append(shares @ body[ids] / max(shares.sum(), 1e-6))
        elif rows and fields:
            break
    if not rows:
        raise ValueError(f"no verts table in {path}; expected a MakeHuman .mhclo")
    return human_fit.normalized(np.array(rows))


def filled(weights: np.ndarray, points: np.ndarray) -> np.ndarray:
    """Body weights with unweighted helper vertices taking their nearest
    weighted neighbour's."""
    bare = np.flatnonzero(weights.sum(axis=1) <= 0.0)
    known = np.flatnonzero(weights.sum(axis=1) > 0.0)
    out = weights.copy()
    for vertex in bare:
        out[vertex] = weights[known[((points[known] - points[vertex]) ** 2).sum(axis=1).argmin()]]
    return out / out.sum(axis=1, keepdims=True)


class Wardrobe:
    """Every outfit laid on the CAF skeleton and its body shapes."""

    def __init__(self, fitter, full_weights: np.ndarray, bones: list[str]) -> None:
        self.fitter, self.bones = fitter, bones
        self.weights = {part: tied_weights(human_mpfb.asset_path(folder, name), full_weights)
                        for part, folder, name, _ in PROXIES}

    def lay(self, sample: human_mpfb.Sample) -> dict[str, np.ndarray]:
        maps = self.fitter.maps(sample)
        return {part: human_fit.skin(sample.proxies[part], self.weights[part], self.bones, maps) for part in PARTS}

    def sampled(self, shape: human_shapes.Shape) -> dict[str, np.ndarray]:
        return self.lay(human_mpfb.sample(shape.macro_values(), shape.race_values(), shape.targets, proxies=PROXIES))

    def measure(self) -> tuple[dict[str, np.ndarray], dict[str, dict[str, np.ndarray]]]:
        """Rest points per part and, per shape, the offsets per part; kept in
        HUMAN_SHAPES_CACHE's folder between runs."""
        shapes = [s for s in human_shapes.all_shapes() if s.kind in BODY_KINDS]
        cache = os.environ.get("HUMAN_SHAPES_CACHE")
        cache = Path(cache).with_name("human_outfits.npz") if cache else None
        if cache and cache.exists():
            stored = np.load(cache)
            return ({p: stored[p] for p in PARTS}, {s.name: {p: stored[f"{s.name}/{p}"] for p in PARTS} for s in shapes})
        bases = {name: self.sampled(shape) for name, shape in human_shapes.BASES.items()}
        offsets = {}
        for shape in shapes:
            laid = self.sampled(shape)
            offsets[shape.name] = {p: laid[p] - bases[shape.base][p] for p in PARTS}
            print(f"outfits {shape.name}")
        if cache:
            np.savez(cache, **bases["male"], **{f"{s}/{p}": d for s, parts in offsets.items() for p, d in parts.items()})
        return bases["male"], offsets


def caf_weights(points: np.ndarray, weights: np.ndarray, bones: list[str], caf: dict) -> tuple[np.ndarray, list[str]]:
    """CAF weights of a garment, softened along the hip creases and, the
    cloth being loose there, round the armpits (a jacket's 5 mm buttonholes
    and lining tore at 4.5x with the arm raised)."""
    out, names = human_fit.caf_weights(points, weights, bones, caf)
    for _, side in human_fit.SIDES:
        out = human_fit.soften(points, out, human_fit.shared_strength(out, names, "Bip Pelvis", f"Bip {side} Thigh"), 0.03)
        out = human_fit.soften(points, out, human_fit.shared_strength(out, names, "Bip Spine2", f"Bip {side} UpperArm"), 0.05)
    return human_fit.strongest(out), names


def tucked_socks(points: np.ndarray, caf: dict) -> np.ndarray:
    """The socks drawn in towards the shin, so they stay inside narrow
    trousers (they showed through the woman's jeans)."""
    out = points.copy()
    for side, sign in (("L", 1.0), ("R", -1.0)):
        knee, ankle = caf[f"Bip {side} Calf"], caf[f"Bip {side} Foot"]
        mine = points[:, 0] * sign > 0.0
        along = human_fit.along_segment(points, knee, ankle)
        axis = knee + along[:, None] * (ankle - knee)
        pull = SOCK_PULL * human_fit.ramp(points[:, 2], ankle[2], ankle[2] + 0.04)
        out = np.where(mine[:, None], points + (axis - points) * pull[:, None], out)
    return out


def objects(bones: list[str]) -> dict[str, bpy.types.Object]:
    """Fresh copies of the outfits on the neutral man, for their topology."""
    neutral = human_mpfb.sample(human_shapes.NEUTRAL, human_shapes.THIRDS, keep=True, proxies=PROXIES)
    return dict(zip(PARTS, neutral.objects[2:]))
