"""Hand weights from the fitted finger chains (run inside Blender).

Operator 09/12/2026: the bodies generated from the A-pose images have their
fingers together. Copying the nearest CAF surface's weights mixed the
neighbouring fingers and phalanges, and the original fist tore 26 to 232
edges per body (edges stretched more than 3x). With the reference already
posed onto the body (pose_match: every CAF fingertip within 2 cm of the
generated one), each finger chain lies inside its generated finger, so the
hand past the wrist is weighted by geometry instead:

- each vertex belongs to the nearest finger chain, blended with the next
  nearest over FINGER_BLEND_M (the skin between two fingers follows both);
- along the chain, each bone owns its own segment, and the weight crosses
  linearly to the next bone over JOINT_BLEND_M either side of the joint;
- behind the knuckles (before the root of the finger) the skin is the hand.

The hand's share of each vertex (Hand + fingers) is kept; only how it splits
among those bones changes, so the wrist blend into the forearm stays.
"""

from __future__ import annotations

import sys
from pathlib import Path

import bpy
import mathutils
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pose_match  # noqa: E402

JOINT_BLEND_M = 0.012
## The knuckles (palm into the first phalanx) bend over a wider band.
KNUCKLE_BLEND_M = 0.02
FINGER_BLEND_M = 0.006


def chain_segments(armature: bpy.types.Object, chain: list[str]) -> list[tuple[str, mathutils.Vector, mathutils.Vector]]:
    ## (bone, head, tail) of each weighted bone of a finger, root to tip;
    ## the nub only ends the last segment.
    heads = [pose_match.bone_head(armature, bone) for bone in chain]
    return [(chain[index], heads[index], heads[index + 1]) for index in range(len(chain) - 1)]


def along_chain(point: mathutils.Vector, segments: list) -> tuple[float, float]:
    ## (distance to the chain, arc length of the nearest point from the
    ## root joint; negative behind the root, in the palm).
    best = (float("inf"), 0.0)
    start = 0.0
    for index, (_, head, tail) in enumerate(segments):
        axis = tail - head
        length = max(axis.length, 1e-6)
        t = min((point - head).dot(axis) / (length * length), 1.0)
        if index > 0 or t > 0.0:
            t = max(t, 0.0)
        distance = (point - (head + axis * max(t, 0.0))).length
        if distance < best[0]:
            best = (distance, start + length * t)
        start += length
    return best


def ramp(arc: float, joint: float, blend: float = JOINT_BLEND_M) -> float:
    ## Share of the bone past a joint at `joint` (linear over the blend).
    ## Example: ramp(0.0, 0.0) -> 0.5
    return min(max((arc - joint + blend) / (2.0 * blend), 0.0), 1.0)


def bone_shares(arc: float, segments: list, hand: str) -> dict[str, float]:
    ## Weights of the hand and of each bone of one finger at `arc`.
    shares = {hand: 1.0 - ramp(arc, 0.0, KNUCKLE_BLEND_M)}
    joint = 0.0
    for index, (bone, head, tail) in enumerate(segments):
        end = joint + (tail - head).length
        past_end = ramp(arc, end) if index < len(segments) - 1 else 0.0
        into = ramp(arc, joint, KNUCKLE_BLEND_M if index == 0 else JOINT_BLEND_M)
        shares[bone] = shares.get(bone, 0.0) + into - past_end
        joint = end
    return shares


def finger_mix(distances: list[float]) -> list[float]:
    ## Share of each finger for a vertex at these distances from the chains.
    ## Example: finger_mix([0.0, 1.0]) -> [1.0, ~0.0]
    nearest = min(distances)
    raw = [float(np.exp(-(d - nearest) / FINGER_BLEND_M)) for d in distances]
    total = sum(raw)
    return [value / total for value in raw]


def weigh_hands(body: bpy.types.Object, armature: bpy.types.Object) -> int:
    ## Rewrites the Hand/finger split of every vertex past each wrist.
    ## Returns the number of vertices rewritten.
    import skin_weights

    names = [group.name for group in body.vertex_groups]
    for side in pose_match.SIDES:
        for chain in pose_match.finger_chains(armature, side):
            for bone in chain[:-1] + [f"Bip {side} Hand"]:
                if bone not in names:
                    body.vertex_groups.new(name=bone)
                    names.append(bone)
    weights = skin_weights.source_weights(body, names)
    column = {name: index for index, name in enumerate(names)}
    points = [body.matrix_world @ v.co for v in body.data.vertices]
    rewritten = 0
    for side in pose_match.SIDES:
        hand = f"Bip {side} Hand"
        chains = [chain_segments(armature, chain) for chain in pose_match.finger_chains(armature, side)]
        owned = [column[hand]] + [column[bone] for segments in chains for bone, _, _ in segments]
        wrist = pose_match.bone_head(armature, hand)
        axis = (wrist - pose_match.bone_head(armature, f"Bip {side} Forearm")).normalized()
        for index, point in enumerate(points):
            share = float(weights[index, owned].sum())
            if share <= 0.0 or (point - wrist).dot(axis) <= 0.0:
                continue
            found = [along_chain(point, segments) for segments in chains]
            mix = finger_mix([distance for distance, _ in found])
            split = np.zeros(len(names), dtype=np.float32)
            for (distance, arc), part, segments in zip(found, mix, chains):
                for bone, value in bone_shares(arc, segments, hand).items():
                    split[column[bone]] += part * value
            weights[index, owned] = 0.0
            weights[index] += split * share
            rewritten += 1
    skin_weights.write_groups(body, names, skin_weights.strongest(weights, skin_weights.MAX_BONES_PER_VERTEX))
    return rewritten


ARMPIT_PASSES = 24
ARMPIT_RINGS = 2


def smooth_armpits(body: bpy.types.Object) -> int:
    ## Operator 09/12/2026: in the ground clips 7 mm armpit edges stretched
    ## past 4.5x where UpperArm fell from 0.58 to 0.46 between neighbours.
    ## Averages the weights over the mesh edges where the upper arm shares
    ## the skin with the spine or the clavicle (and two rings around). Returns the vertices smoothed.
    import skin_weights

    names = [group.name for group in body.vertex_groups]
    weights = skin_weights.source_weights(body, names)
    arm = [i for i, name in enumerate(names) if "UpperArm" in name or "UpArmTwis" in name]
    body_side = [i for i, name in enumerate(names) if "Spine" in name or "Clavicle" in name]
    shared = (weights[:, arm].max(axis=1) > 0.05) & (weights[:, body_side].max(axis=1) > 0.05)
    edges = np.array([tuple(edge.vertices) for edge in body.data.edges], dtype=np.int64)
    table = skin_weights.neighbour_table(edges, len(weights))
    rows = np.flatnonzero(shared)
    for _ in range(ARMPIT_RINGS):
        ring = np.unique(table[rows])
        rows = np.union1d(rows, ring[ring < len(weights)])
    for _ in range(ARMPIT_PASSES):
        weights[rows] = (weights[rows] + skin_weights.neighbour_mean(weights, table, rows)) * 0.5
    skin_weights.write_groups(body, names, skin_weights.strongest(weights, skin_weights.MAX_BONES_PER_VERTEX))
    return len(rows)


def self_check() -> None:
    assert abs(ramp(0.0, 0.0) - 0.5) < 1e-6
    head = mathutils.Vector((0.0, 0.0, 0.0))
    mid = mathutils.Vector((0.05, 0.0, 0.0))
    tip = mathutils.Vector((0.08, 0.0, 0.0))
    segments = [("a", head, mid), ("b", mid, tip)]
    assert abs(along_chain(mathutils.Vector((-0.02, 0.005, 0.0)), segments)[1] + 0.02) < 1e-6
    assert abs(along_chain(mathutils.Vector((0.06, 0.005, 0.0)), segments)[1] - 0.06) < 1e-6
    palm = bone_shares(-0.05, segments, "hand")
    assert palm["hand"] == 1.0 and palm["a"] == 0.0
    middle = bone_shares(0.025, segments, "hand")
    assert middle["a"] == 1.0 and middle["b"] == 0.0 and middle["hand"] == 0.0
    tip_shares = bone_shares(0.09, segments, "hand")
    assert tip_shares["b"] == 1.0
    assert abs(sum(bone_shares(0.05, segments, "hand").values()) - 1.0) < 1e-6
    mixed = finger_mix([0.0, 1.0])
    assert mixed[0] > 0.999


if __name__ == "__main__":
    self_check()
    print("hand_weights: ok")
