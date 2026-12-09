"""Standard awards podium for every career venue, from the Tripo FBX exports.

Operator, 09/12/2026: one podium for all events, only the texture changes.
The mesh and its neutral light-gray texture are one Tripo text-to-model
generation. Tripo texture tasks did not keep a two-colour layout on every
block, so the game paints the event colours over the neutral map
(AwardsPodium, awards_podium.gdshader). Several name=path skins still work:
`surface_signature` refuses one whose geometry or UV differs. Tripo GLBs
use EXT_meshopt_compression, which neither this Blender nor Godot 4.7 read,
so the sources are FBX with embedded textures.

Usage:
  ~/tools/blender/blender --background --python tools/blender/podium_glb.py -- \
      godot/assets/venues/tripo/podiums/standard.glb \
      neutral=inputs/podium_models/standard.fbx \
      --skins-dir godot/assets/venues/tripo/podiums/skins

The generated mesh faces +X with second place on -Y (measured: steps 0.33,
0.50, 0.18 m along Y). Turning it -90° about Z puts the front on glTF +Z and
second place on the left (-X), as CareerPodiumCeremony stands the medallists.
"""

import hashlib
import math
import sys
from pathlib import Path

import bpy
from mathutils import Matrix, Vector

FRONT_TURN = Matrix.Rotation(-math.pi / 2.0, 4, "Z")
SKIN_MAPS = {"basecolor": "color.jpg", "normal": "normal.png"}


def import_mesh(path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=str(path))
    meshes = [item for item in bpy.data.objects if item.type == "MESH"]
    if len(meshes) != 1:
        raise SystemExit(f"{path}: expected one mesh, found {len(meshes)}")
    return meshes[0]


def surface_signature(mesh):
    # Rounded vertex positions and UVs: equal for a retexture of the same model.
    data = mesh.data
    points = [round(c, 4) for vertex in data.vertices for c in vertex.co]
    uvs = [round(c, 4) for loop in data.uv_layers.active.data for c in loop.uv]
    return hashlib.md5(repr((points, uvs)).encode()).hexdigest()


def stand_on_floor(mesh):
    # Front to +Y-forward export frame, origin at the bottom center.
    mesh.data.transform(FRONT_TURN @ mesh.matrix_world)
    mesh.matrix_world = Matrix.Identity(4)
    points = [vertex.co for vertex in mesh.data.vertices]
    low = Vector((min(p.x for p in points), min(p.y for p in points), min(p.z for p in points)))
    high = Vector((max(p.x for p in points), max(p.y for p in points), max(p.z for p in points)))
    center = Vector(((low.x + high.x) / 2, (low.y + high.y) / 2, low.z))
    mesh.data.transform(Matrix.Translation(-center))
    mesh.name = "Podium"


def export_glb(mesh, output):
    bpy.ops.object.select_all(action="DESELECT")
    mesh.select_set(True)
    bpy.context.view_layer.objects.active = mesh
    bpy.ops.export_scene.gltf(filepath=str(output), export_format="GLB", use_selection=True, export_yup=True)


def save_skin(name, directory):
    # The skin is the generated colour and normal map of one retexture.
    directory.mkdir(parents=True, exist_ok=True)
    for image in bpy.data.images:
        for key, suffix in SKIN_MAPS.items():
            if key in image.name:
                image.filepath_raw = str(directory / f"{name}_{suffix}")
                image.file_format = "JPEG" if suffix.endswith(".jpg") else "PNG"
                image.save()


def main(argv):
    skins_dir = Path(argv[argv.index("--skins-dir") + 1]) if "--skins-dir" in argv else None
    plain = [arg for i, arg in enumerate(argv) if arg != "--skins-dir" and (i == 0 or argv[i - 1] != "--skins-dir")]
    output, skins = Path(plain[0]), [skin.split("=", 1) for skin in plain[1:]]
    if not skins:
        raise SystemExit("expected name=path.fbx skins after the output GLB")
    first = surface_signature(import_mesh(skins[0][1]))
    for name, path in skins:
        if surface_signature(import_mesh(path)) != first:
            raise SystemExit(f"{path}: geometry or UV differs from {skins[0][1]}; a skin must retexture the same mesh")
        save_skin(name, skins_dir)
        print(f"skin {name}: {path}")
    mesh = import_mesh(skins[0][1])
    stand_on_floor(mesh)
    export_glb(mesh, output)
    print(f"{output.name}: {len(mesh.data.vertices)} vertices, {len(skins)} skins")


if __name__ == "__main__":
    main(sys.argv[sys.argv.index("--") + 1 :])
