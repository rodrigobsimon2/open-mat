"""Exit wall: the Tripo wall-with-door FBX cut to a thin slab of real size.

The generation is a deep block (operator 14/12/2026: "gere no tripo as portas
nas paredes e não blocos"), so only its front face is kept, with the door
recess; the back, sides and top are closed with flat quads. Heights are remapped so the door
is DOOR_M tall under a wall of HEIGHT_M, the hall's dark band.

Usage:
  ~/tools/blender/blender --background --python tools/blender/exit_wall_glb.py -- \
      inputs/arena_models/exit-wall.fbx godot/assets/venues/tripo/props/exit-wall.glb
"""

import sys
from pathlib import Path

import bmesh
import bpy

sys.path.insert(0, str(Path(__file__).parent))
from tripo_prop_glb import export_glb, import_meshes, stand_on_floor  # noqa: E402

# Read off the source mesh (its units, front on +X): the cut behind the door
# leaf, the half width of the flat face and the top of the door opening.
CUT_X = 0.175
FRONT_X = 0.357
HALF_Y = 0.42
DOOR_TOP_Z = 0.372
# The slab in metres.
WIDTH_M = 5.0
HEIGHT_M = 3.2
DOOR_M = 2.35
DEPTH_M = 0.35


def cut(mesh, point, normal):
    """Removes what lies on the far side of the plane from `normal`."""
    part = bmesh.new()
    part.from_mesh(mesh)
    geometry = part.verts[:] + part.edges[:] + part.faces[:]
    bmesh.ops.bisect_plane(part, geom=geometry, plane_co=point, plane_no=normal, clear_inner=True)
    part.to_mesh(mesh)
    part.free()


def height_of(z, top):
    if z <= DOOR_TOP_Z:
        return z / DOOR_TOP_Z * DOOR_M
    return DOOR_M + (z - DOOR_TOP_Z) / (top - DOOR_TOP_Z) * (HEIGHT_M - DOOR_M)


def resize(mesh):
    top = max(vertex.co.z for vertex in mesh.vertices)
    for vertex in mesh.vertices:
        x, y, z = vertex.co
        vertex.co = (
            (x - CUT_X) / (FRONT_X - CUT_X) * DEPTH_M,
            y / HALF_Y * WIDTH_M / 2,
            height_of(z, top),
        )


def shell():
    half = WIDTH_M / 2
    # Back quad, then the two sides and the top up to just behind the front face.
    deep = DEPTH_M - 0.04
    corners = [(x, y, z) for x in (0, deep) for y, z in ((half, 0), (-half, 0), (-half, HEIGHT_M), (half, HEIGHT_M))]
    faces = [(0, 1, 2, 3), (3, 2, 6, 7), (1, 5, 6, 2), (0, 3, 7, 4)]
    mesh = bpy.data.meshes.new("Back")
    mesh.from_pydata(corners, [], faces)
    paint = bpy.data.materials.new("Back")
    paint.use_nodes = True
    shader = next(n for n in paint.node_tree.nodes if n.type == "BSDF_PRINCIPLED")
    shader.inputs["Base Color"].default_value = (0.19, 0.19, 0.19, 1.0)
    shader.inputs["Roughness"].default_value = 0.9
    mesh.materials.append(paint)
    panel = bpy.data.objects.new("Back", mesh)
    bpy.context.collection.objects.link(panel)
    return panel


def main(argv):
    if len(argv) != 2:
        raise SystemExit(f"usage: exit_wall_glb.py -- <wall.fbx> <wall.glb>, got {argv}")
    meshes = import_meshes(Path(argv[0]))
    stand_on_floor(meshes)
    for item in meshes:
        cut(item.data, (CUT_X, 0, 0), (1, 0, 0))
        cut(item.data, (0, HALF_Y, 0), (0, -1, 0))
        cut(item.data, (0, -HALF_Y, 0), (0, 1, 0))
        resize(item.data)
    meshes.append(shell())
    points = [vertex.co for item in meshes for vertex in item.data.vertices]
    size = [max(p[axis] for p in points) - min(p[axis] for p in points) for axis in range(3)]
    export_glb(meshes, Path(argv[1]))
    print(f"exit wall: width {size[1]:.3f} height {size[2]:.3f} depth {size[0]:.3f}")


if __name__ == "__main__":
    main(sys.argv[sys.argv.index("--") + 1 :])
