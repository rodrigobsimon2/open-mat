"""Small readers shared by the generic-body rigging steps (CAF part meshes)."""

from __future__ import annotations

import bpy
import mathutils


def world_vertices(obj: bpy.types.Object) -> list[mathutils.Vector]:
    return [obj.matrix_world @ v.co for v in obj.data.vertices]


def part_name(obj: bpy.types.Object) -> str:
    ## Mesh data "mesh_4_rg_yVFurSurface" (or "..._mesh_4_rg_...") -> "rg_yVFurSurface"
    tail = obj.data.name.rsplit("mesh_", 1)[-1]
    return tail.split("_", 1)[-1] if "_" in tail else tail


def dominant_bone(obj: bpy.types.Object, vertex: bpy.types.MeshVertex) -> str:
    if not vertex.groups:
        return ""
    best = max(vertex.groups, key=lambda element: element.weight)
    return obj.vertex_groups[best.group].name


def to_godot(vector: mathutils.Vector, digits: int = 5) -> list[float]:
    ## Blender (x, y, z) -> glTF/Godot (x, z, -y).
    return [round(vector[0], digits), round(vector[2], digits), round(-vector[1], digits)]
