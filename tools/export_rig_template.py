"""Blender script: reduce fighter_001.glb to the 23 animated Biped bones + root.

Every original clip keys only these bones (measured over original_graph.res,
guard_pull.res and turtle_mirrored.res, 27/11/2026). Helper-bone weights
(fat, twist, fingers, face) are merged into their nearest kept ancestor, so the
reference mesh still deforms. Output: rest-pose template for external riggers.

Example:
    blender --background --python tools/export_rig_template.py -- \
        godot/assets/fighters/001/fighter_001.glb inputs/rig_template/bjj_biped_template
"""

import sys

import bpy

KEPT = {
    "null", "Bip", "Bip Pelvis", "Bip Spine", "Bip Spine1", "Bip Spine2", "Bip Neck", "Bip Head",
    "Bip L Clavicle", "Bip L UpperArm", "Bip L Forearm", "Bip L Hand",
    "Bip R Clavicle", "Bip R UpperArm", "Bip R Forearm", "Bip R Hand",
    "Bip L Thigh", "Bip L Calf", "Bip L Foot", "Bip L Toe0",
    "Bip R Thigh", "Bip R Calf", "Bip R Foot", "Bip R Toe0",
}


def kept_ancestor(bone: bpy.types.Bone) -> str:
    while bone is not None and bone.name not in KEPT:
        bone = bone.parent
    return bone.name if bone is not None else "Bip Pelvis"


def merge_weights(mesh: bpy.types.Object, armature: bpy.types.Object) -> None:
    targets = {b.name: kept_ancestor(b) for b in armature.data.bones}
    for group in list(mesh.vertex_groups):
        target = targets.get(group.name)
        if target is None or target == group.name:
            continue
        dest = mesh.vertex_groups.get(target) or mesh.vertex_groups.new(name=target)
        for vertex in mesh.data.vertices:
            for element in vertex.groups:
                if element.group == group.index:
                    dest.add([vertex.index], element.weight, "ADD")
        mesh.vertex_groups.remove(group)


def main(source: str, output: str) -> None:
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=source)
    armature = next(o for o in bpy.context.scene.objects if o.type == "ARMATURE")
    for mesh in [o for o in bpy.context.scene.objects if o.type == "MESH"]:
        merge_weights(mesh, armature)
    bpy.context.view_layer.objects.active = armature
    bpy.ops.object.mode_set(mode="EDIT")
    for bone in [b for b in armature.data.edit_bones if b.name not in KEPT]:
        armature.data.edit_bones.remove(bone)
    bpy.ops.object.mode_set(mode="OBJECT")
    print("kept bones:", len(armature.data.bones), sorted(b.name for b in armature.data.bones))
    bpy.ops.export_scene.gltf(filepath=output + ".glb", export_animations=False)
    bpy.ops.export_scene.fbx(filepath=output + ".fbx", add_leaf_bones=False, bake_anim=False)


if __name__ == "__main__":
    args = sys.argv[sys.argv.index("--") + 1 :]
    main(args[0], args[1])
