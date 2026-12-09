"""Static Tripo prop: FBX with embedded textures -> GLB standing on its base.

Tripo GLBs use EXT_meshopt_compression, which neither this Blender nor
Godot 4.7 read, so props are exported from Tripo as FBX (embedded textures,
blender preset) and converted here. Every mesh keeps its material; the
transforms are applied and the origin moved to the bottom centre, so
TripoVenueModel.place can fit the prop to a footprint.

Usage:
  ~/tools/blender/blender --background --python tools/blender/tripo_prop_glb.py -- \
      inputs/arena_models/warmup-bench.fbx godot/assets/venues/tripo/props/warmup-bench.glb \
      [--max-faces 20000]

HD generations default to about a million faces even for a flat mat;
--max-faces collapses each mesh to its share of that budget (UVs kept).
"""

import sys
from pathlib import Path

import bpy
from mathutils import Matrix, Vector


def import_meshes(path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=str(path))
    meshes = [item for item in bpy.data.objects if item.type == "MESH"]
    if not meshes:
        raise SystemExit(f"{path}: expected at least one mesh in the FBX, found none")
    return meshes


def stand_on_floor(meshes):
    # Bake world transforms, then put the bottom centre of all meshes at the origin.
    for mesh in meshes:
        mesh.data.transform(mesh.matrix_world)
        mesh.parent = None
        mesh.matrix_world = Matrix.Identity(4)
    points = [vertex.co for mesh in meshes for vertex in mesh.data.vertices]
    low = Vector((min(p.x for p in points), min(p.y for p in points), min(p.z for p in points)))
    high = Vector((max(p.x for p in points), max(p.y for p in points), max(p.z for p in points)))
    center = Vector(((low.x + high.x) / 2, (low.y + high.y) / 2, low.z))
    for mesh in meshes:
        mesh.data.transform(Matrix.Translation(-center))
    return high - low


def decimate(meshes, max_faces):
    total = sum(len(mesh.data.polygons) for mesh in meshes)
    if total <= max_faces:
        return
    for mesh in meshes:
        modifier = mesh.modifiers.new("Budget", "DECIMATE")
        modifier.ratio = max_faces / total
        bpy.context.view_layer.objects.active = mesh
        bpy.ops.object.modifier_apply(modifier=modifier.name)


def export_glb(meshes, output):
    bpy.ops.object.select_all(action="DESELECT")
    for mesh in meshes:
        mesh.select_set(True)
    bpy.context.view_layer.objects.active = meshes[0]
    output.parent.mkdir(parents=True, exist_ok=True)
    bpy.ops.export_scene.gltf(filepath=str(output), export_format="GLB", use_selection=True, export_yup=True)


def main(argv):
    max_faces = int(argv[argv.index("--max-faces") + 1]) if "--max-faces" in argv else 0
    paths = [arg for i, arg in enumerate(argv) if arg != "--max-faces" and (i == 0 or argv[i - 1] != "--max-faces")]
    if len(paths) != 2:
        raise SystemExit("usage: tripo_prop_glb.py -- <prop.fbx> <prop.glb> [--max-faces N]")
    source, output = Path(paths[0]), Path(paths[1])
    meshes = import_meshes(source)
    if max_faces > 0:
        decimate(meshes, max_faces)
    size = stand_on_floor(meshes)
    export_glb(meshes, output)
    vertices = sum(len(mesh.data.vertices) for mesh in meshes)
    print(f"{output.name}: {len(meshes)} meshes, {vertices} vertices, size {size.x:.3f} x {size.y:.3f} x {size.z:.3f}")


if __name__ == "__main__":
    main(sys.argv[sys.argv.index("--") + 1 :])
