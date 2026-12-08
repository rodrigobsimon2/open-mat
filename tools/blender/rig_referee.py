"""Bind a clothed Tripo official to the existing CAF rig, retaining its PBR atlas."""

import math
import sys
from pathlib import Path

import bpy

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rig_generic_body as caf


def forward(points):
    floor = min(point.z for point in points)
    shoes = [point.y for point in points if point.z < floor + 0.08]
    return (min(shoes) + max(shoes)) / 2


def rig(source, reference, output):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    armature, parts = caf.import_reference(reference)
    reference_points = [point for part in parts for point in caf.world_vertices(part)]
    body = caf.import_body(source)
    # Tripo figures are upright with the arm span along Blender Y.
    body.rotation_euler.rotate_axis("Z", math.pi / 2)
    bpy.context.view_layer.update()
    if forward(caf.world_vertices(body)) * forward(reference_points) < 0:
        body.rotation_euler.rotate_axis("Z", math.pi)
    caf.fit_height(body, reference_points)
    fingertips = caf.pose_match.match_limbs(armature, reference_points, body)
    surface = caf.skin_weights.posed_surface([part for part in parts if caf.weight_source(part)])
    inpainted = caf.skin_weights.transfer_weights(body, surface)
    bpy.data.objects.remove(surface)
    caf.bake_to_rest(body, armature)
    for bone in armature.pose.bones:
        bone.matrix_basis.identity()
    for part in parts:
        bpy.data.objects.remove(part)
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
    print(f"{Path(output).name}: {len(body.data.vertices)} vertices, {inpainted} interpolated, fingertip offsets {fingertips}")


if __name__ == "__main__":
    rig(*sys.argv[sys.argv.index("--") + 1 :])
