"""Bind a clothed Tripo official to the existing CAF rig, retaining its PBR atlas."""

import math
import sys
from pathlib import Path

import bmesh
import bpy
from mathutils import Matrix, Vector
from mathutils.bvhtree import BVHTree
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rig_generic_body as caf


def facing(points):
    # Signed Y the figure faces: the toe reaches farther ahead of the ankle
    # than the heel behind it. The shoes' midpoint (the earlier test) is
    # almost centred on the Tripo officials, so all four were rigged facing
    # backwards on the CAF skeleton, with the face over the nape and the
    # joints bending the wrong way (operator, 09/12/2026: "monstros").
    floor = min(point.z for point in points)
    height = max(point.z for point in points) - floor
    reach = 0.0
    for sign in (1.0, -1.0):
        foot = [point.y for point in points if point.z < floor + 0.07 * height and point.x * sign > 0]
        ankle = [point.y for point in points if floor + 0.05 * height < point.z < floor + 0.08 * height and point.x * sign > 0]
        middle = sum(ankle) / len(ankle)
        reach += (max(foot) - middle) - (middle - min(foot))
    return reach

def weld_seams(body):
    mesh = bmesh.new()
    mesh.from_mesh(body.data)
    bmesh.ops.remove_doubles(mesh, verts=list(mesh.verts), dist=0.0001)
    mesh.to_mesh(body.data)
    mesh.free()
    body.data.update()


def rigid_face(body, armature):
    # Facial controls authored for CAF's eyes, lips and jaw do not line up
    # with the generated features. Preserve torso and limb deformation.
    head = armature.data.bones["Bip Head"]
    descendants = {bone.name for bone in head.children_recursive}
    groups = [group for group in body.vertex_groups if group.name in descendants]
    if not groups:
        return
    face = {group.index for group in groups}
    group = body.vertex_groups.get(head.name)
    if group is None:
        group = body.vertex_groups.new(name=head.name)
    for vertex in body.data.vertices:
        weight = sum(entry.weight for entry in vertex.groups if entry.group in face)
        if weight > 0:
            group.add([vertex.index], weight, "ADD")
    for old in groups:
        body.vertex_groups.remove(old)


JAW_DROP_M = 0.07
# Head column around the neck joint: narrow sideways (the shoulders keep the
# torso), deep towards the face, which sits ~15 cm ahead of the joint.
HEAD_HALF_WIDTH_M = 0.11
HEAD_BACK_M = 0.14
HEAD_FRONT_M = 0.26
TORSO_ABOVE_NECK_M = 0.03


def face_side(armature):
    # +1 or -1: the Y side the skeleton faces (the toe is ahead of the ankle).
    bones = armature.data.bones
    return 1.0 if bones["Bip L Toe0"].head_local.y > bones["Bip L Foot"].head_local.y else -1.0


def in_neck_column(point, neck, face_sign):
    depth = (point.y - neck.y) * face_sign
    return abs(point.x - neck.x) <= HEAD_HALF_WIDTH_M and -HEAD_BACK_M <= depth <= HEAD_FRONT_M


def in_skull(point, head, face_sign):
    # Skull above the head joint, and the jaw down to JAW_DROP_M in front of it.
    return point.z >= head.z or (point.z >= head.z - JAW_DROP_M and (point.y - head.y) * face_sign > 0.03)


def rigid_jaw(body, armature, face_sign):
    # The CAF neck and rash guard collar sit apart from the generated neck, so
    # the chin took Spine2 and Neck weights and stretched down whenever a clip
    # turned the head (walk, idle). Jaw and skull follow the head only; above
    # the neck joint the torso no longer pulls the skin.
    head = armature.matrix_world @ armature.pose.bones["Bip Head"].head
    neck = armature.matrix_world @ armature.pose.bones["Bip Neck"].head
    names = {group.index: group.name for group in body.vertex_groups}
    head_group = body.vertex_groups["Bip Head"]
    for vertex in body.data.vertices:
        point = body.matrix_world @ vertex.co
        if not in_neck_column(point, neck, face_sign) or point.z < neck.z + TORSO_ABOVE_NECK_M:
            continue
        in_head = in_skull(point, head, face_sign)
        for group in [entry.group for entry in vertex.groups]:
            name = names[group]
            if in_head and name != "Bip Head" or name.startswith("Bip Spine"):
                body.vertex_groups[name].remove([vertex.index])
        if in_head or not vertex.groups:
            head_group.add([vertex.index], 1.0, "REPLACE")
            continue
        total = sum(entry.weight for entry in vertex.groups)
        for entry in vertex.groups:
            entry.weight /= total


FINGER_BACK_M = 0.015


def finger_bones(armature, side):
    return [bone for bone in armature.data.bones if bone.name.startswith(f"Bip {side} Finger")]


def fingers_ahead(body, armature):
    # Nearest-surface weights put the thumb tip and the little finger on the
    # wrist and forearm (the Tripo hand is open, the CAF fist half closed), so
    # the wrist and the referee's cuff tore whenever a clip curled the fingers.
    # A finger bone only pulls the skin from its own joint towards the tip;
    # behind it the weight goes back to the hand.
    names = {group.index: group.name for group in body.vertex_groups}
    for side in "LR":
        posed = lambda name: armature.matrix_world @ armature.pose.bones[name].head
        wrist = posed(f"Bip {side} Hand")
        axis = (posed(f"Bip {side} Finger2") - wrist).normalized()
        starts = {bone.name: (posed(bone.name) - wrist).dot(axis) for bone in finger_bones(armature, side)}
        hand = body.vertex_groups[f"Bip {side} Hand"]
        for vertex in body.data.vertices:
            reach = (body.matrix_world @ vertex.co - wrist).dot(axis)
            # Copy the entries first: removing a group frees the live ones.
            for group, weight in [(entry.group, entry.weight) for entry in vertex.groups]:
                name = names[group]
                if name in starts and reach < starts[name] - FINGER_BACK_M:
                    hand.add([vertex.index], weight, "ADD")
                    body.vertex_groups[name].remove([vertex.index])


FINAL_SMOOTH_PASSES = 6


def smooth_weights(body, armature, face_sign):
    # Nearest-surface weights change abruptly between neighbours (pelvis and
    # thigh, clavicle and arm, neck and head) and even within one bone the
    # secondary influences jump: in the stoppage clips (JA410–JA418) those
    # edges stretched past 3.5×. Average over the mesh's own edges, keeping the
    # skull rigid on the head.
    transfer = caf.skin_weights
    names = [group.name for group in body.vertex_groups]
    weights = transfer.source_weights(body, names)
    head = armature.matrix_world @ armature.pose.bones["Bip Head"].head
    neck = armature.matrix_world @ armature.pose.bones["Bip Neck"].head
    points = caf.world_vertices(body)
    pinned = np.array([in_neck_column(point, neck, face_sign) and in_skull(point, head, face_sign)
                       for point in points], dtype=bool)
    edges = np.array([tuple(edge.vertices) for edge in body.data.edges], dtype=np.int64)
    table = transfer.neighbour_table(edges, len(weights))
    present = table < len(weights)
    moving = np.flatnonzero(~pinned & present.any(axis=1))
    adjacent = table[moving][present[moving]]
    counts = present[moving].sum(axis=1)
    starts = np.r_[0, counts.cumsum()[:-1]]
    for _ in range(FINAL_SMOOTH_PASSES):
        mean = np.add.reduceat(weights[adjacent], starts, axis=0) / counts[:, None]
        weights[moving] = (weights[moving] + mean) * 0.5
    transfer.write_groups(body, names, transfer.strongest(weights, transfer.MAX_BONES_PER_VERTEX))


# The officials' arms and legs are thicker than the CAF limbs (and the CAF
# reference wears a rash guard), so the skin test of skin_weights (3 cm, 35°)
# rejected every forearm vertex and inpainting spread hand and spine weights
# over the whole arm. Near the posed CAF surface the nearest weights are right
# whatever the normal says; farther out (loose shirt and trousers) is inpainted.
NEAR_M = 0.06


def near_surface(body, surface):
    points = [surface.matrix_world @ vertex.co for vertex in surface.data.vertices]
    tree = BVHTree.FromPolygons(points, [tuple(poly.vertices) for poly in surface.data.polygons])
    return np.array([tree.find_nearest(body.matrix_world @ vertex.co)[3] <= NEAR_M
                     for vertex in body.data.vertices], dtype=bool)


def fit_weights(body, surface):
    transfer = caf.skin_weights
    names = [group.name for group in surface.vertex_groups]
    weights = transfer.source_weights(surface, names)
    used = np.flatnonzero(np.any(weights, axis=0))
    found, trusted = transfer.matched_weights(body, surface, weights[:, used])
    trusted |= near_surface(body, surface)
    edges = np.array([tuple(edge.vertices) for edge in body.data.edges], dtype=np.int64)
    table = transfer.neighbour_table(edges, len(found))
    present = table < len(found)
    incomplete = np.flatnonzero(~trusted)
    filled = found.copy()
    # The garment's unsupported regions can be broad. Use the actual
    # adjacency, so seam vertices don't pad every row to the maximum valence.
    for selected, passes in ((incomplete, transfer.INPAINT_PASSES),
                             (np.arange(len(found)), transfer.SMOOTH_PASSES)):
        graph = selected[present[selected].any(axis=1)]
        if len(graph) == 0:
            continue
        adjacent = table[graph][present[graph]]
        counts = present[graph].sum(axis=1)
        starts = np.r_[0, counts.cumsum()[:-1]]
        for _ in range(passes):
            mean = np.add.reduceat(filled[adjacent], starts, axis=0) / counts[:, None]
            filled[graph] = mean if selected is incomplete else (filled[graph] + mean) * 0.5
    strongest = transfer.strongest(filled, transfer.MAX_BONES_PER_VERTEX)
    transfer.write_groups(body, [names[index] for index in used], strongest)
    return len(incomplete)


def tune_materials(body):
    for material in body.data.materials:
        for node in material.node_tree.nodes:
            if node.type == "NORMAL_MAP":
                node.inputs["Strength"].default_value = 0.35
            if node.type == "BSDF_PRINCIPLED":
                for label, value in (("Metallic", 0.0), ("Roughness", 0.82)):
                    socket = node.inputs[label]
                    for link in list(socket.links):
                        material.node_tree.links.remove(link)
                    socket.default_value = value


ARM_CHAIN = (("UpperArm", "Forearm"), ("Forearm", "Hand"), ("Hand", "Finger2"))
LEG_CHAIN = (("Thigh", "Calf"), ("Calf", "Foot"))


def straighten(armature, side, chain, target):
    # The Tripo officials stand with straight limbs, while the CAF rest pose bends
    # the elbow and the wrist. Turning only the root bone left the CAF hand beside
    # the generated forearm, so that forearm copied hand and thumb weights and
    # folded into a flat strip in every clip (operator, 09/12/2026: "monstros").
    pose = caf.pose_match
    for bone, child in chain:
        head = pose.bone_head(armature, f"Bip {side} {bone}")
        tip = pose.bone_head(armature, f"Bip {side} {child}")
        pose.turn_bone(armature, f"Bip {side} {bone}", tip,
                       head + (target - head).normalized() * (tip - head).length)


def ankle_center(points, sign):
    # Aim the shin at the generated ankle, not at the middle of the sole:
    # aimed at the sole, the CAF ankle sat over the shoe's middle and the heel
    # ended ~15 cm behind the pivot, swinging whenever a clip turned the foot.
    floor = min(point.z for point in points)
    height = max(point.z for point in points) - floor
    ankle = [point for point in points
             if floor + 0.05 * height < point.z < floor + 0.08 * height and point.x * sign > 0]
    return sum(ankle, Vector()) / len(ankle)


# Fingertips lie 9–19 cm past the CAF wrist on every official. A watch or a
# cuff at the wrist is a surface of its own whose edges read as five "tips"
# 2–3 cm out (ufc-bjj-1, right hand): the hand was turned 256° and the bake
# tore wrist and band. Look again past such a band before giving up.
TIP_REACH_M = 0.07
WRIST_SKIPS_M = (0.0, 0.03, 0.05)


def hand_tips(armature, side, points, graph):
    pose = caf.pose_match
    wrist = pose.bone_head(armature, f"Bip {side} Hand")
    along = (wrist - pose.bone_head(armature, f"Bip {side} Forearm")).normalized()
    for skip in WRIST_SKIPS_M:
        try:
            tips = pose.body_fingertips(points, graph, wrist + along * skip, along)
        except SystemExit as error:
            # Closed or fused fingers have fewer than five distinct surface peaks.
            print(f"{side} hand, {skip} m past the wrist: {error}")
            continue
        reach = sorted((tip - wrist).dot(along) for tip in tips)[len(tips) // 2]
        if reach >= TIP_REACH_M:
            return tips
        print(f"{side} hand, {skip} m past the wrist: tips only {reach:.3f} m out")
    print(f"{side} hand uses CAF finger placement")
    return None


# A correct fit turns the hand under 35° (all four officials); fingers held
# together leave the palm side ambiguous and the frame flips (ibjjf, left
# hand: 176°), which baked the hand back to front and shredded the cuff.
HAND_TURN_LIMIT_DEG = 90.0


def fit_hand(armature, side, tips):
    pose = caf.pose_match
    hand = f"Bip {side} Hand"
    bones = [hand] + [name for chain in pose.finger_chains(armature, side) for name in chain]
    saved = {name: armature.pose.bones[name].matrix_basis.copy() for name in bones}
    before = armature.pose.bones[hand].matrix.to_quaternion()
    pose.match_hand(armature, side, tips)
    turn = math.degrees(before.rotation_difference(armature.pose.bones[hand].matrix.to_quaternion()).angle)
    if min(turn, 360.0 - turn) <= HAND_TURN_LIMIT_DEG:
        return
    print(f"{side} hand fit turned {turn:.0f}°: aiming the CAF hand at the fingertips instead")
    for name, basis in saved.items():
        armature.pose.bones[name].matrix_basis = basis
    bpy.context.view_layer.update()
    nubs = [pose.bone_head(armature, chain[-1]) for chain in pose.finger_chains(armature, side)]
    pose.turn_bone(armature, hand, sum(nubs, Vector()) / len(nubs), sum(tips, Vector()) / len(tips))


def fit_limbs(armature, reference_points, body):
    pose = caf.pose_match
    points = caf.world_vertices(body)
    graph = pose.surface_graph(body.data, points)
    for side, sign in pose.SIDES.items():
        straighten(armature, side, ARM_CHAIN, pose.fingertip(points, sign))
        straighten(armature, side, LEG_CHAIN, ankle_center(points, sign))
        tips = hand_tips(armature, side, points, graph)
        if tips:
            fit_hand(armature, side, tips)


def rig(source, reference, output):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    armature, parts = caf.import_reference(reference)
    reference_points = [point for part in parts for point in caf.world_vertices(part)]
    body = caf.import_body(source)
    # Tripo figures are upright with the arm span along Blender Y.
    body.matrix_world = Matrix.Rotation(math.pi / 2, 4, "Z") @ body.matrix_world
    bpy.context.view_layer.update()
    if facing(caf.world_vertices(body)) * facing(reference_points) < 0:
        body.matrix_world = Matrix.Rotation(math.pi, 4, "Z") @ body.matrix_world
    caf.fit_height(body, reference_points)
    fit_limbs(armature, reference_points, body)
    weld_seams(body)
    surface = caf.skin_weights.posed_surface([part for part in parts if caf.weight_source(part)])
    inpainted = fit_weights(body, surface)
    bpy.data.objects.remove(surface)
    # Clean the weights while the skeleton still has the body's pose: the bake
    # below moves each vertex by them, so a thumb weight left on the wrist
    # tore the wrist and cuff into the rest mesh itself.
    rigid_face(body, armature)
    rigid_jaw(body, armature, face_side(armature))
    fingers_ahead(body, armature)
    smooth_weights(body, armature, face_side(armature))
    fingers_ahead(body, armature)
    caf.bake_to_rest(body, armature)
    for bone in armature.pose.bones:
        bone.matrix_basis.identity()
    for part in parts:
        bpy.data.objects.remove(part)
    tune_materials(body)
    body.name = "Official"
    body.parent = armature
    modifier = body.modifiers.new("CAF Skeleton", "ARMATURE")
    modifier.object = armature
    bpy.ops.object.select_all(action="DESELECT")
    body.select_set(True)
    armature.select_set(True)
    bpy.context.view_layer.objects.active = armature
    bpy.ops.export_scene.gltf(
        filepath=output, export_format="GLB", use_selection=True, export_skins=True,
        export_animations=False, export_yup=True,
    )
    print(f"{Path(output).name}: {len(body.data.vertices)} vertices, {inpainted} interpolated")


if __name__ == "__main__":
    rig(*sys.argv[sys.argv.index("--") + 1 :])
