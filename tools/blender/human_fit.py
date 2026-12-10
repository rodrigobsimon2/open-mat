"""Lay an MPFB human on the original CAF skeleton, with MPFB's own weights.

Operator 09/12/2026: every human (fighters, referees, coaches) starts from one
MakeHuman/MPFB base mesh with morphs, rigged once on the CAF skeleton. The
earlier generated bodies copied weights from the nearest CAF surface and tore
(worm arms, shredded wrists). Here nothing is copied from a surface:

1. each MPFB bone gets an affine map from its rest frame onto the CAF joint
   that plays the same role (rotation carried down the chain, the body's
   stature scaled to the CAF's, each segment stretched along itself to the
   CAF segment's length; the four spine bones share one map so the torso is
   not warped by the different joint spacing);
2. the mesh is moved by those maps with MPFB's authored weights (linear blend
   skinning), which puts it in the CAF rest pose with its joints on the CAF
   joints;
3. the weights are renamed to CAF bones: the spine is spread over the CAF
   spine joints by height, and each limb segment is shared with the CAF twist
   bone at its middle (UpArmTwis, ForeTwist, ThighTwis, CalfTwist,
   NeckTwist), which TwistBones turns at run time.

Pure numpy: build_human_base.py feeds it joint positions and weight matrices.
Run inside Blender for the self-check: blender -b -P tools/blender/human_fit.py
"""

from __future__ import annotations

from dataclasses import dataclass

import numpy as np

SIDES = (("l", "L"), ("r", "R"))
DIGITS = (("thumb", "0"), ("index", "1"), ("middle", "2"), ("ring", "3"), ("pinky", "4"))
TORSO = ("pelvis", "spine_01", "spine_02", "spine_03")
CAF_SPINE = ("Bip Pelvis", "Bip Spine", "Bip Spine1", "Bip Spine2")
MAX_BONES_PER_VERTEX = 4
## Share of a limb segment's weight handed to the twist bone at its middle,
## ramped from TWIST_FROM to TWIST_TO of the way along the segment.
TWIST_FROM = 0.2
TWIST_TO = 0.85


@dataclass(frozen=True)
class Segment:
    """One MPFB bone and the CAF bone it becomes.

    `src_end`/`dst_end` name the joint the segment points at ("bone" = that
    bone's head, "bone.tail" = its tail); `parent` is the MPFB bone whose
    rotation is carried down; `stretch` False keeps the segment's length (the
    head) or matches a whole frame (the hand)."""

    bone: str
    caf: str
    src_end: str
    dst_end: str
    parent: str | None
    stretch: bool = True


def segments() -> list[Segment]:
    """Every MPFB game_engine bone with weights, parents before children."""
    out = [
        Segment("torso", CAF_SPINE[0], "neck_01", "Bip Neck", None),
        Segment("neck_01", "Bip Neck", "head", "Bip Head", "torso"),
        Segment("head", "Bip Head", "head.tail", "Bip HeadNub", "neck_01", stretch=False),
    ]
    for side, caf in SIDES:
        bip = f"Bip {caf} "
        out += [
            Segment(f"clavicle_{side}", bip + "Clavicle", f"upperarm_{side}", bip + "UpperArm", "torso"),
            Segment(f"upperarm_{side}", bip + "UpperArm", f"lowerarm_{side}", bip + "Forearm", f"clavicle_{side}"),
            Segment(f"lowerarm_{side}", bip + "Forearm", f"hand_{side}", bip + "Hand", f"upperarm_{side}"),
            Segment(f"hand_{side}", bip + "Hand", f"middle_01_{side}", bip + "Finger2", f"lowerarm_{side}", stretch=False),
            Segment(f"thigh_{side}", bip + "Thigh", f"calf_{side}", bip + "Calf", "torso"),
            Segment(f"calf_{side}", bip + "Calf", f"foot_{side}", bip + "Foot", f"thigh_{side}"),
            Segment(f"foot_{side}", bip + "Foot", f"ball_{side}", bip + "Toe0", f"calf_{side}"),
            Segment(f"ball_{side}", bip + "Toe0", f"ball_{side}.tail", bip + "ToeNub", f"foot_{side}"),
        ]
        for digit, number in DIGITS:
            names = [f"{digit}_0{i}_{side}" for i in (1, 2, 3)]
            cafs = [bip + f"Finger{number}", bip + f"Finger{number}1", bip + f"Finger{number}2"]
            ends = [names[1], names[2], names[2] + ".tail"]
            caf_ends = [cafs[1], cafs[2], bip + f"Finger{number}Nu"]
            parents = [f"hand_{side}", names[0], names[1]]
            out += [Segment(n, c, e, ce, p) for n, c, e, ce, p in zip(names, cafs, ends, caf_ends, parents)]
    return out


## CAF limb bone -> the twist bone at the middle of its segment, and the CAF
## joint that ends the segment.
TWISTS = {
    "Bip Neck": ("Bip NeckTwist", "Bip Head"),
    **{f"Bip {s} UpperArm": (f"Bip {s} UpArmTwis", f"Bip {s} Forearm") for _, s in SIDES},
    **{f"Bip {s} Forearm": (f"Bip {s} ForeTwist", f"Bip {s} Hand") for _, s in SIDES},
    **{f"Bip {s} Thigh": (f"Bip {s} ThighTwis", f"Bip {s} Calf") for _, s in SIDES},
    **{f"Bip {s} Calf": (f"Bip {s} CalfTwist", f"Bip {s} Foot") for _, s in SIDES},
}


def unit(vector: np.ndarray) -> np.ndarray:
    length = float(np.linalg.norm(vector))
    if length < 1e-9:
        raise ValueError(f"zero-length direction {vector}; expected two distinct joints")
    return vector / length


def rotation_between(a: np.ndarray, b: np.ndarray) -> np.ndarray:
    """Smallest rotation (3x3) taking direction a onto direction b.
    Example: rotation_between(x, y) @ x -> y"""
    a, b = unit(a), unit(b)
    axis = np.cross(a, b)
    cosine = float(np.dot(a, b))
    if np.linalg.norm(axis) < 1e-9:
        if cosine > 0:
            return np.eye(3)
        other = unit(np.cross(a, [1.0, 0.0, 0.0] if abs(a[0]) < 0.9 else [0.0, 1.0, 0.0]))
        return 2.0 * np.outer(other, other) - np.eye(3)
    k = np.array([[0, -axis[2], axis[1]], [axis[2], 0, -axis[0]], [-axis[1], axis[0], 0]])
    return np.eye(3) + k + k @ k / (1.0 + cosine)


def frame(along: np.ndarray, across: np.ndarray) -> np.ndarray:
    """Orthonormal axes as columns: x = `across` made square to y = `along`."""
    y = unit(along)
    x = unit(across - y * np.dot(across, y))
    return np.column_stack([x, y, np.cross(x, y)])


@dataclass
class BoneMap:
    """p' = dst_head + linear @ (p - src_head)."""

    src_head: np.ndarray
    dst_head: np.ndarray
    rotation: np.ndarray
    linear: np.ndarray

    def apply(self, points: np.ndarray) -> np.ndarray:
        return self.dst_head + (points - self.src_head) @ self.linear.T

    def turn(self, vectors: np.ndarray) -> np.ndarray:
        ## Offsets (shape deltas) only feel the linear part.
        return vectors @ self.linear.T


## CAF names cut at 15 letters differ once: the right thumb's tip is
## "Bip R FingerNub", the left one's "Bip L Finger0Nu".
JOINT_ALIASES = {"Bip R Finger0Nu": "Bip R FingerNub"}


def _joint(joints: dict[str, np.ndarray], name: str) -> np.ndarray:
    if name not in joints and JOINT_ALIASES.get(name) in joints:
        name = JOINT_ALIASES[name]
    if name not in joints:
        raise KeyError(f"joint {name!r} missing; expected one of {sorted(joints)[:8]}...")
    return np.asarray(joints[name], dtype=float)


def _head_of(segment: Segment) -> str:
    return TORSO[0] if segment.bone == "torso" else segment.bone


def bone_maps(src: dict[str, np.ndarray], dst: dict[str, np.ndarray], scale: float) -> dict[str, BoneMap]:
    """Map of every MPFB bone (the four spine bones share "torso").

    `src` holds MPFB joints ("bone" head, "bone.tail"), `dst` CAF joint heads;
    `scale` is CAF stature over the body's."""
    maps: dict[str, BoneMap] = {}
    for seg in segments():
        head, dst_head = _joint(src, _head_of(seg)), _joint(dst, seg.caf)
        along, dst_along = _joint(src, seg.src_end) - head, _joint(dst, seg.dst_end) - dst_head
        carried = maps[seg.parent].rotation if seg.parent else np.eye(3)
        rotation = rotation_between(carried @ along, dst_along) @ carried
        if seg.bone.startswith("hand_"):
            rotation = _hand_rotation(src, dst, seg)
        stretch = np.eye(3)
        if seg.stretch:
            d = unit(along)
            stretch += (np.linalg.norm(dst_along) / (scale * np.linalg.norm(along)) - 1.0) * np.outer(d, d)
        maps[seg.bone] = BoneMap(head, dst_head, rotation, rotation @ (scale * stretch))
    for bone in TORSO:
        maps[bone] = maps["torso"]
    return maps


def _hand_rotation(src: dict[str, np.ndarray], dst: dict[str, np.ndarray], seg: Segment) -> np.ndarray:
    ## Palm onto palm: wrist -> middle knuckle and the index-to-little line
    ## (the clips grip with the CAF hand's frame). The chain alone leaves the
    ## MPFB palm 3.4 degrees off.
    side = seg.bone[-1]
    caf = seg.caf.split()[1]
    src_frame = frame(_joint(src, f"middle_01_{side}") - _joint(src, seg.bone),
                      _joint(src, f"index_01_{side}") - _joint(src, f"pinky_01_{side}"))
    dst_frame = frame(_joint(dst, f"Bip {caf} Finger2") - _joint(dst, seg.caf),
                      _joint(dst, f"Bip {caf} Finger1") - _joint(dst, f"Bip {caf} Finger4"))
    return dst_frame @ src_frame.T


def skin(points: np.ndarray, weights: np.ndarray, bones: list[str], maps: dict[str, BoneMap], offsets: bool = False) -> np.ndarray:
    """Linear blend of the maps by `weights` (vertices x bones, rows summing
    to 1). With `offsets`, `points` are shape deltas and only turn."""
    out = np.zeros_like(points)
    for column, bone in enumerate(bones):
        share = weights[:, column]
        used = share > 0.0
        if not used.any():
            continue
        moved = maps[bone].turn(points[used]) if offsets else maps[bone].apply(points[used])
        out[used] += moved * share[used, None]
    return out


def normalized(weights: np.ndarray) -> np.ndarray:
    total = weights.sum(axis=1, keepdims=True)
    if (total <= 0.0).any():
        raise ValueError(f"{int((total <= 0).sum())} vertices carry no weight; expected every vertex skinned")
    return weights / total


def strongest(weights: np.ndarray, count: int = MAX_BONES_PER_VERTEX) -> np.ndarray:
    """Keep the `count` largest weights per vertex, renormalized."""
    if weights.shape[1] > count:
        cut = np.partition(weights, -count, axis=1)[:, -count][:, None]
        weights = np.where(weights >= cut, weights, 0.0)
    return normalized(weights)


def ramp(t: np.ndarray, start: float, end: float) -> np.ndarray:
    x = np.clip((t - start) / (end - start), 0.0, 1.0)
    return x * x * (3.0 - 2.0 * x)


def along_segment(points: np.ndarray, start: np.ndarray, end: np.ndarray) -> np.ndarray:
    axis = end - start
    return (points - start) @ axis / float(axis @ axis)


## Share of a spine span blended at each joint: a third left the soft body's
## lower back at 5.6x when bent double (HA263).
SPINE_BLEND = 0.6


def spine_shares(heights: np.ndarray, joints: list[float]) -> np.ndarray:
    """Columns = CAF spine bones: each owns the span from its joint to the
    next, blended over SPINE_BLEND of the span at each joint.
    Example: spine_shares(np.array([0.0]), [0.0, 1.0, 2.0, 3.0])[0] -> [1, 0, 0, 0]"""
    shares = np.zeros((len(heights), len(joints)))
    shares[:, 0] = 1.0
    for index in range(1, len(joints)):
        band = (joints[index] - joints[index - 1]) * SPINE_BLEND
        up = ramp(heights, joints[index] - band / 2.0, joints[index] + band / 2.0)
        shares[:, index] = up
        shares[:, index - 1] -= up
    return np.clip(shares, 0.0, 1.0)


def caf_weights(points: np.ndarray, weights: np.ndarray, bones: list[str], dst: dict[str, np.ndarray]) -> tuple[np.ndarray, list[str]]:
    """MPFB weights (columns `bones`) of a mesh already in the CAF pose ->
    CAF weights and their bone names, at most four per vertex."""
    renamed = {seg.bone: seg.caf for seg in segments() if seg.bone != "torso"}
    names = sorted({renamed[b] for b in bones if b in renamed and b not in TORSO} | set(CAF_SPINE)
                   | {twist for twist, _ in TWISTS.values()})
    index = {name: i for i, name in enumerate(names)}
    out = np.zeros((len(points), len(names)))
    torso = sum(weights[:, bones.index(b)] for b in TORSO if b in bones)
    spine = spine_shares(points[:, 2], [float(_joint(dst, b)[2]) for b in CAF_SPINE])
    for column, bone in enumerate(CAF_SPINE):
        out[:, index[bone]] += torso * spine[:, column]
    for column, bone in enumerate(bones):
        if bone in TORSO or bone not in renamed:
            continue
        caf = renamed[bone]
        share = weights[:, column]
        if caf in TWISTS:
            twist, end = TWISTS[caf]
            t = along_segment(points, _joint(dst, caf), _joint(dst, end))
            handed = share * ramp(t, TWIST_FROM, TWIST_TO)
            out[:, index[twist]] += handed
            share = share - handed
        out[:, index[caf]] += share
    return out, names


def soften(points: np.ndarray, weights: np.ndarray, strength: np.ndarray, radius: float) -> np.ndarray:
    """Weights of the vertices with `strength` > 0 blended toward their
    Gaussian average over `radius` (metres, straight distance), by strength.
    Example: soften(p, w, crotch_strength(p, crotch), 0.03)"""
    out = weights.copy()
    sigma2 = 2.0 * (radius / 2.0) ** 2
    chosen = np.flatnonzero(strength > 0.0)
    for chunk in np.array_split(chosen, max(1, len(chosen) // 512)):
        if len(chunk) == 0:
            continue
        d2 = ((points[chunk, None, :] - points[None, :, :]) ** 2).sum(axis=2)
        kernel = np.where(d2 <= radius * radius, np.exp(-d2 / sigma2), 0.0)
        average = kernel @ weights / kernel.sum(axis=1, keepdims=True)
        share = strength[chunk, None]
        out[chunk] = (1.0 - share) * weights[chunk] + share * average
    return out


def crotch_strength(points: np.ndarray, crotch: np.ndarray) -> np.ndarray:
    """1 within 3 cm across and 5 cm up or down of the crotch point, fading
    to 0 at 6 and 10 cm. MPFB's perineum hands 0.15 to 0.40 of a thigh over
    5 mm edges: with the legs apart (mount) they opened to 6.7x."""
    across = 1.0 - ramp(np.abs(points[:, 0] - crotch[0]), 0.03, 0.06)
    height = 1.0 - ramp(np.abs(points[:, 2] - crotch[2]), 0.05, 0.10)
    return across * height


def sphere_strength(points: np.ndarray, center: np.ndarray, inner: float, outer: float) -> np.ndarray:
    """1 within `inner` metres of `center`, fading to 0 at `outer`."""
    return 1.0 - ramp(np.linalg.norm(points - center, axis=1), inner, outer)


## Where MPFB hands a vertex from one bone to the next over a few millimetres
## and the original clips open it past 4x (measured 09/12/2026 on the
## neutral and extreme bodies): CAF joint, offset (m), strength radii
## (inner, outer) and the averaging radius. The rear armpit gave 0.36 to 0.76
## of the upper arm over 15 mm, 13 cm behind the shoulder joint (5.7x with
## the arm raised, heavy body); the elbow crease 1.0 to 0.5 forearm over
## 10 mm (3.9x, soft body); the
## toe crease (the foot's whole width) 0.8 foot to 1.0 toe over 3 mm (4.3x);
## the knuckles' skin, 2-2.5 cm off the joint, 0.96 to 0.5 hand over 3 mm
## (3.7x in the fist, soft body).
SOFT_JOINTS = [
    *[(f"Bip {s} UpperArm", (0.0, 0.06, -0.05), (0.08, 0.12), 0.04) for _, s in SIDES],
    *[(f"Bip {s} Forearm", (0.0, 0.0, 0.0), (0.04, 0.06), 0.02) for _, s in SIDES],
    *[(f"Bip {s} Toe0", (0.0, 0.0, 0.0), (0.05, 0.07), 0.015) for _, s in SIDES],
    *[(f"Bip {s} Finger{n}", (0.0, 0.0, 0.0), (0.02, 0.03), 0.008) for _, s in SIDES for n in (1, 2, 3, 4)],
]


def shared_strength(weights: np.ndarray, names: list[str], a: str, b: str) -> np.ndarray:
    """1 where bones `a` and `b` both hold over a fifth of the vertex, 0
    under a twentieth: the seam between two bones."""
    return ramp(np.minimum(weights[:, names.index(a)], weights[:, names.index(b)]), 0.05, 0.2)


def soften_joints(points: np.ndarray, weights: np.ndarray, names: list[str], dst: dict[str, np.ndarray]) -> np.ndarray:
    """CAF weights softened at the crotch, along the hip creases and at
    SOFT_JOINTS. Over every original clip, the crease from the perineum to
    the hip (pelvis with thigh) held most of the edges past 4x. The same
    softening along the armpit spread the arm over the chest and made it
    worse (woman: 22 -> 36 poses past 4x), so the armpit keeps its sphere."""
    crotch = crotch_point(points, float(_joint(dst, "Bip L Thigh")[2]))
    weights = soften(points, weights, crotch_strength(points, crotch), 0.045)
    for _, side in SIDES:
        weights = soften(points, weights, shared_strength(weights, names, "Bip Pelvis", f"Bip {side} Thigh"), 0.03)
    for joint, offset, (inner, outer), radius in SOFT_JOINTS:
        center = _joint(dst, joint) + np.array(offset)
        weights = soften(points, weights, sphere_strength(points, center, inner, outer), radius)
    return weights


def crotch_point(points: np.ndarray, hip_height: float) -> np.ndarray:
    """Lowest vertex on the midline between the knees and the hips."""
    midline = (np.abs(points[:, 0]) < 0.005) & (points[:, 2] > hip_height * 0.6) & (points[:, 2] < hip_height)
    if not midline.any():
        raise ValueError(f"no midline vertex below the hips at {hip_height:.3f} m; expected a closed crotch")
    candidates = points[midline]
    return candidates[candidates[:, 2].argmin()]


def self_check() -> None:
    x, y, z = np.eye(3)
    assert np.allclose(rotation_between(x, y) @ x, y)
    assert np.allclose(rotation_between(x, -x) @ x, -x)
    spread = spine_shares(np.array([0.0, 1.0, 1.5, 2.9]), [0.0, 1.0, 2.0, 3.0])
    assert np.allclose(spread.sum(axis=1), 1.0), spread
    assert np.allclose(spread[0], [1, 0, 0, 0]) and spread[2, 1] == 1.0, spread
    grid = np.array([[0.0, 0.0, 0.0], [0.01, 0.0, 0.0], [0.5, 0.0, 0.0]])
    sharp = np.array([[1.0, 0.0], [0.0, 1.0], [0.0, 1.0]])
    smooth = soften(grid, sharp, np.array([1.0, 1.0, 0.0]), 0.03)
    seam = shared_strength(np.array([[0.5, 0.5], [0.97, 0.03]]), ["a", "b"], "a", "b")
    assert np.allclose(seam, [1.0, 0.0]), seam
    assert 0.2 < smooth[0, 1] < 0.8 and np.allclose(smooth[2], [0, 1]) and np.allclose(smooth.sum(axis=1), 1), smooth
    kept = strongest(np.array([[0.1, 0.2, 0.3, 0.4, 0.5]]), 4)
    assert kept[0, 0] == 0.0 and np.isclose(kept.sum(), 1.0), kept
    # A straight two-bone arm along x is laid along -z, twice as long.
    src = {"a": np.zeros(3), "b": x, "b.tail": 2 * x}
    dst = {"A": np.zeros(3), "B": -2 * z, "BN": -4 * z}
    chain = [Segment("a", "A", "b", "B", None), Segment("b", "B", "b.tail", "BN", "a")]
    maps: dict[str, BoneMap] = {}
    for seg in chain:
        head, dst_head = src[seg.bone], dst[seg.caf]
        along, dst_along = src[seg.src_end] - head, dst[seg.dst_end] - dst_head
        carried = maps[seg.parent].rotation if seg.parent else np.eye(3)
        rotation = rotation_between(carried @ along, dst_along) @ carried
        d = unit(along)
        stretch = np.eye(3) + (np.linalg.norm(dst_along) / np.linalg.norm(along) - 1.0) * np.outer(d, d)
        maps[seg.bone] = BoneMap(head, dst_head, rotation, rotation @ stretch)
    moved = skin(np.array([[0.5, 0.1, 0.0], [1.5, 0.0, 0.0]]), np.array([[1.0, 0.0], [0.0, 1.0]]), ["a", "b"], maps)
    assert np.allclose(moved[1], [0, 0, -3]) and np.isclose(moved[0, 2], -1.0), moved
    assert len({seg.bone for seg in segments()}) == len(segments())
    print("human_fit: ok")


if __name__ == "__main__":
    self_check()
