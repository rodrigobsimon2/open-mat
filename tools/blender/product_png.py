"""Product shot of a converted Tripo prop: GLB -> PNG on a transparent ground.

The picture goes into the magazine covers and article pages of
tools/media_layouts as a sponsor's advertisement; the brand enters as its
2D logo beside it, never on the model.

Usage:
  ~/tools/blender/blender --background --python tools/blender/product_png.py -- \
      godot/assets/career/products/beverage.glb godot/assets/career/products/beverage.png \
      [turn_degrees] [pixels]
"""

import math
import sys

import bpy
from mathutils import Vector

VIEW_DISTANCE_M = 5.0
VIEW_RISE = 0.38  # camera height over the distance: a product seen slightly from above
MARGIN = 1.12


def load_bounds(path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=path)
    meshes = [item for item in bpy.data.objects if item.type == "MESH"]
    if not meshes:
        raise SystemExit(f"{path}: expected at least one mesh in the GLB, found none")
    points = [mesh.matrix_world @ Vector(corner) for mesh in meshes for corner in mesh.bound_box]
    low = Vector(min(point[axis] for point in points) for axis in range(3))
    high = Vector(max(point[axis] for point in points) for axis in range(3))
    return low, high


def aim_camera(scene, low, high, turn):
    centre = (low + high) / 2
    camera = bpy.data.objects.new("shot", bpy.data.cameras.new("shot"))
    scene.collection.objects.link(camera)
    scene.camera = camera
    camera.data.type = "ORTHO"
    camera.data.ortho_scale = (high - low).length * MARGIN
    away = Vector((math.sin(turn), -math.cos(turn), VIEW_RISE)) * VIEW_DISTANCE_M
    camera.location = centre + away
    camera.rotation_euler = (centre - camera.location).to_track_quat("-Z", "Y").to_euler()


def render(scene, out_path, pixels):
    scene.render.engine = "BLENDER_WORKBENCH"
    scene.display.shading.light = "STUDIO"
    scene.display.shading.color_type = "TEXTURE"
    scene.display.shading.show_specular_highlight = True
    scene.render.film_transparent = True
    scene.render.image_settings.color_mode = "RGBA"
    scene.render.resolution_x = scene.render.resolution_y = pixels
    scene.render.filepath = out_path
    bpy.ops.render.render(write_still=True)


def main():
    args = sys.argv[sys.argv.index("--") + 1 :]
    if len(args) < 2:
        raise SystemExit(f"usage: -- in.glb out.png [turn_degrees] [pixels], got {args}")
    turn = math.radians(float(args[2])) if len(args) > 2 else math.radians(30.0)
    pixels = int(args[3]) if len(args) > 3 else 1024
    low, high = load_bounds(args[0])
    aim_camera(bpy.context.scene, low, high, turn)
    render(bpy.context.scene, args[1], pixels)


main()
