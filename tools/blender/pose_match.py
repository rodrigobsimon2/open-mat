"""Pose the reference CAF skeleton like a generated body, limb by limb.

The generated body arrives in its own A-pose, with its own hand: the weights
only transfer well when the reference surface lies over it. Upper arms and
thighs are turned onto the body's limbs (shoulder -> fingertip, hip -> foot);
then each hand is turned onto the body's hand and each finger onto the body's
finger (operator 08/12/2026: the original fist tore the generated hand,
whose index finger lay between two finger bones).

The body's fingertips are the five peaks of the distance walked over its
surface from the wrist.
"""

from __future__ import annotations

import heapq

import bpy
import mathutils

FOOT_BAND_M = 0.10
SIDES = {"L": 1.0, "R": -1.0}
## The hand is the surface within HAND_REACH_M past the wrist, along the arm.
HAND_REACH_M = 0.30
## A fingertip is the farthest vertex from the wrist within TIP_SPAN_M walked
## over the surface (two fingertips are a whole finger apart, twice over).
TIP_SPAN_M = 0.03
FINGERS = 5

Graph = dict[int, list[tuple[int, float]]]


def fingertip(points: list[mathutils.Vector], sign: float) -> mathutils.Vector:
    return max(points, key=lambda p: p.x * sign)


def foot_center(points: list[mathutils.Vector], sign: float) -> mathutils.Vector:
    floor = min(p.z for p in points)
    feet = [p for p in points if p.z < floor + FOOT_BAND_M and p.x * sign > 0.0]
    return sum(feet, mathutils.Vector()) / len(feet)


def bone_head(armature: bpy.types.Object, bone: str) -> mathutils.Vector:
    return armature.matrix_world @ armature.pose.bones[bone].head


def rotate_bone(armature: bpy.types.Object, bone: str, turn: mathutils.Matrix) -> None:
    ## Rotate a pose bone about its head by the world rotation `turn` (3x3).
    pose_bone = armature.pose.bones[bone]
    pivot = mathutils.Matrix.Translation(bone_head(armature, bone))
    world = armature.matrix_world @ pose_bone.matrix
    pose_bone.matrix = armature.matrix_world.inverted() @ pivot @ turn.to_4x4() @ pivot.inverted() @ world
    bpy.context.view_layer.update()


def turn_bone(armature: bpy.types.Object, bone: str, source: mathutils.Vector, target: mathutils.Vector) -> None:
    ## Rotate a pose bone about its head so `source` (world) swings onto `target`.
    head = bone_head(armature, bone)
    rotate_bone(armature, bone, (source - head).rotation_difference(target - head).to_matrix())


def surface_graph(mesh: bpy.types.Mesh, points: list[mathutils.Vector]) -> Graph:
    graph: Graph = {index: [] for index in range(len(points))}
    for edge in mesh.edges:
        a, b = edge.vertices
        length = (points[a] - points[b]).length
        graph[a].append((b, length))
        graph[b].append((a, length))
    return graph


def walked(graph: Graph, seeds: list[int], inside: set[int], reach: float = float("inf")) -> dict[int, float]:
    ## Shortest distance over the surface from `seeds`, staying `inside`.
    ## Example: walked({0: [(1, 2.0)], 1: [(0, 2.0)]}, [0], {0, 1}) -> {0: 0.0, 1: 2.0}
    distance = {seed: 0.0 for seed in seeds}
    queue = [(0.0, seed) for seed in seeds]
    while queue:
        so_far, vertex = heapq.heappop(queue)
        if so_far > distance.get(vertex, float("inf")):
            continue
        for other, length in graph[vertex]:
            total = so_far + length
            if other in inside and total <= reach and total < distance.get(other, float("inf")):
                distance[other] = total
                heapq.heappush(queue, (total, other))
    return distance


def peaks(graph: Graph, height: dict[int, float], span: float, count: int) -> list[int]:
    ## The `count` highest vertices that top everything within `span` of them.
    found: list[int] = []
    inside = set(height)
    for vertex in sorted(height, key=height.get, reverse=True):
        if any(height.get(other, 0.0) > height[vertex] for other, _ in graph[vertex]):
            continue
        if all(height[other] <= height[vertex] for other in walked(graph, [vertex], inside, span)):
            found.append(vertex)
        if len(found) == count:
            break
    return found


def thumb_first(tips: list[mathutils.Vector], wrist: mathutils.Vector) -> list[mathutils.Vector]:
    ## Thumb (the tip nearest the wrist), then index..little by distance from it
    ## across the hand.
    ## Example: tips along x at 0 (near the wrist), 3, 1, 2 -> 0, 1, 2, 3
    thumb = min(tips, key=lambda tip: (tip - wrist).length)
    others = [tip for tip in tips if tip is not thumb]
    along = (sum(others, mathutils.Vector()) / len(others) - wrist).normalized()
    across = lambda tip: ((tip - thumb) - along * (tip - thumb).dot(along)).length
    return [thumb] + sorted(others, key=across)


def body_fingertips(points: list[mathutils.Vector], graph: Graph, wrist: mathutils.Vector, along: mathutils.Vector) -> list[mathutils.Vector]:
    ## The generated hand's fingertips, thumb first.
    hand = {i for i, p in enumerate(points) if 0.0 < (p - wrist).dot(along) and (p - wrist).length < HAND_REACH_M}
    ring = [i for i in hand if any(other not in hand for other, _ in graph[i])]
    tips = [points[i] for i in peaks(graph, walked(graph, ring, hand), TIP_SPAN_M, FINGERS)]
    if len(tips) != FINGERS:
        raise SystemExit(f"expected {FINGERS} fingertips past the wrist at {tuple(wrist)}, found {len(tips)}")
    return thumb_first(tips, wrist)


def finger_chains(armature: bpy.types.Object, side: str) -> list[list[str]]:
    ## Bone names root -> nub of Finger0 (thumb) .. Finger4 (little).
    chains = []
    for digit in range(FINGERS):
        chain = [f"Bip {side} Finger{digit}"]
        while True:
            children = [c.name for c in armature.data.bones[chain[-1]].children if "Finger" in c.name]
            if not children:
                break
            chain.append(children[0])
        chains.append(chain)
    return chains


def hand_frame(wrist: mathutils.Vector, tips: list[mathutils.Vector]) -> mathutils.Matrix:
    ## Axes of a hand as columns: wrist -> fingers, little -> index, palm normal.
    along = (sum(tips[1:], mathutils.Vector()) / (len(tips) - 1) - wrist).normalized()
    across = tips[1] - tips[-1]
    across = (across - along * across.dot(along)).normalized()
    frame = mathutils.Matrix((along, across, along.cross(across)))
    frame.transpose()
    return frame


def match_hand(armature: bpy.types.Object, side: str, tips: list[mathutils.Vector]) -> list[float]:
    ## Turns the hand onto the body's hand, then each finger onto its
    ## fingertip. Returns the distance left from each bone tip to the body's.
    chains = finger_chains(armature, side)
    hand = f"Bip {side} Hand"
    nubs = lambda: [bone_head(armature, chain[-1]) for chain in chains]
    wrist = bone_head(armature, hand)
    rotate_bone(armature, hand, hand_frame(wrist, tips) @ hand_frame(wrist, nubs()).transposed())
    for chain, tip in zip(chains, tips):
        turn_bone(armature, chain[0], bone_head(armature, chain[-1]), tip)
    return [round((nub - tip).length, 4) for nub, tip in zip(nubs(), tips)]


## Arm length (shoulder -> fingertip) the body may differ from the reference
## before its arm is shortened or lengthened to match.
ARM_TOLERANCE_M = 0.015
## The arm is resized past this distance from the shoulder along it, so the
## shoulder and the armpit stay where they are.
ARM_ROOT_M = 0.12
## Farther than this from the arm's axis is not arm (the torso and the thigh).
ARM_RADIUS_M = 0.12


def arm_vertices(points: list[mathutils.Vector], graph: Graph, shoulder: mathutils.Vector, tip: mathutils.Vector) -> dict[int, float]:
    ## The arm past ARM_ROOT_M: the surface reachable from the fingertip
    ## without leaving the arm's cylinder; vertex -> distance along the arm.
    axis = (tip - shoulder).normalized()
    along = lambda i: (points[i] - shoulder).dot(axis)
    radial = lambda i: ((points[i] - shoulder) - axis * along(i)).length
    inside = {i for i in range(len(points)) if along(i) > ARM_ROOT_M and radial(i) < ARM_RADIUS_M}
    seed = min(inside, key=lambda i: (points[i] - tip).length)
    return {i: along(i) for i in walked(graph, [seed], inside)}


def fit_arm_length(armature: bpy.types.Object, body: bpy.types.Object) -> dict[str, float]:
    ## Operator 09/12/2026: the generated bodies do not share the CAF's
    ## proportions; body 2's fingertips lay 5 cm past the fitted CAF fingers
    ## and the original fist tore 266 edges. The skeleton stays the original
    ## (the clips need it), so with the reference already posed like the body
    ## (match_limbs) the arm past the shoulder is scaled along its axis until
    ## the middle fingertip sits at the CAF middle finger's end. Returns the
    ## scale used per side (1.0 within ARM_TOLERANCE_M).
    points = [body.matrix_world @ v.co for v in body.data.vertices]
    graph = surface_graph(body.data, points)
    inverse = body.matrix_world.inverted()
    scales: dict[str, float] = {}
    for side in SIDES:
        shoulder = bone_head(armature, f"Bip {side} UpperArm")
        wrist = bone_head(armature, f"Bip {side} Hand")
        along = (wrist - bone_head(armature, f"Bip {side} Forearm")).normalized()
        tip = body_fingertips(points, graph, wrist, along)[2]
        nub = bone_head(armature, finger_chains(armature, side)[2][-1])
        body_length = (tip - shoulder).length
        ref_length = (nub - shoulder).length
        scales[side] = 1.0
        if abs(body_length - ref_length) <= ARM_TOLERANCE_M:
            continue
        scale = (ref_length - ARM_ROOT_M) / (body_length - ARM_ROOT_M)
        axis = (tip - shoulder).normalized()
        for index, distance in arm_vertices(points, graph, shoulder, tip).items():
            moved = points[index] + axis * (distance - ARM_ROOT_M) * (scale - 1.0)
            body.data.vertices[index].co = inverse @ moved
        scales[side] = round(scale, 4)
    body.data.update()
    return scales


def match_limbs(armature: bpy.types.Object, ref_points: list[mathutils.Vector], body: bpy.types.Object) -> dict[str, list[float]]:
    ## Poses the reference like `body`; returns the fingertip distances left
    ## per side (thumb..little, metres).
    points = [body.matrix_world @ v.co for v in body.data.vertices]
    graph = surface_graph(body.data, points)
    left: dict[str, list[float]] = {}
    for side, sign in SIDES.items():
        turn_bone(armature, f"Bip {side} UpperArm", fingertip(ref_points, sign), fingertip(points, sign))
        turn_bone(armature, f"Bip {side} Thigh", foot_center(ref_points, sign), foot_center(points, sign))
        wrist = bone_head(armature, f"Bip {side} Hand")
        along = (wrist - bone_head(armature, f"Bip {side} Forearm")).normalized()
        left[side] = match_hand(armature, side, body_fingertips(points, graph, wrist, along))
    return left


def self_check() -> None:
    graph: Graph = {0: [(1, 1.0)], 1: [(0, 1.0), (2, 1.0)], 2: [(1, 1.0), (3, 1.0)], 3: [(2, 1.0)]}
    height = walked(graph, [1], {0, 1, 2, 3})
    assert height == {1: 0.0, 0: 1.0, 2: 1.0, 3: 2.0}, height
    assert peaks(graph, height, 0.5, 2) == [3, 0], peaks(graph, height, 0.5, 2)
    tips = [mathutils.Vector((x, 5.0 if x else 1.0, 0.0)) for x in (0.0, 3.0, 1.0, 2.0)]
    assert [tip.x for tip in thumb_first(tips, mathutils.Vector((1.5, 0.0, 0.0)))] == [0.0, 1.0, 2.0, 3.0]


if __name__ == "__main__":
    self_check()
    print("pose_match: ok")
