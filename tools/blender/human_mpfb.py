"""MPFB humans sampled for the base body (inside Blender, MPFB installed).

MPFB 2.0.18 and the CC0 MakeHuman asset packs live outside the repository,
in an isolated Blender profile (tools/setup_mpfb.sh); run Blender with
BLENDER_USER_RESOURCES pointing at it. One sample is one freshly created
human with the given macros and targets, its proxies (eyes, eyebrows,
eyelashes, teeth, tongue) fitted, and the game_engine rig fitted to it.
"""

from __future__ import annotations

import importlib
import os
import sys
from dataclasses import dataclass, field

import bpy
import numpy as np

## Haircuts of the MakeHuman system assets (CC0), worn one at a time.
HAIRCUTS = ("short01", "short02", "short03", "short04", "afro01", "bob01", "bob02", "braid01", "long01", "ponytail01")
## Proxies fitted to every sample: (part name, asset folder, asset name, MPFB type).
PROXIES = (
    ("eyes", "eyes", "high-poly", "Eyes"),
    ("eyebrows", "eyebrows", "eyebrow001", "Eyebrows"),
    ("eyelashes", "eyelashes", "eyelashes01", "Eyelashes"),
    ("teeth", "teeth", "teeth_base", "Teeth"),
    ("tongue", "tongue", "tongue01", "Tongue"),
    *((f"hair_{name}", "hair", name, "Hair") for name in HAIRCUTS),
)
PARTS = tuple(part for part, _, _, _ in PROXIES)
RIG = "game_engine"


def service(module: str, name: str):
    """An MPFB class; extensions import under a generated package name."""
    for loaded in list(sys.modules):
        if loaded.endswith(module):
            return getattr(importlib.import_module(loaded), name)
    raise RuntimeError(f"MPFB module {module} not loaded; run Blender with BLENDER_USER_RESOURCES of tools/setup_mpfb.sh")


def targets_root() -> str:
    return service("mpfb.services.locationservice", "LocationService").get_mpfb_data("targets")


def asset_path(folder: str, name: str, extension: str = "mhclo") -> str:
    path = service("mpfb.services.assetservice", "AssetService").find_asset_absolute_path(f"{name}.{extension}", asset_subdir=folder)
    if path is None:
        raise FileNotFoundError(f"MPFB asset {folder}/{name}.{extension} missing; install the CC0 system assets (tools/setup_mpfb.sh)")
    return path


def macro_dict(macros: dict[str, float], race: dict[str, float] | None) -> dict:
    target_service = service("mpfb.services.targetservice", "TargetService")
    values = target_service.get_default_macro_info_dict()
    values.update({key: value for key, value in macros.items()})
    if race is not None:
        values["race"] = dict(race)
    return values


@dataclass
class Sample:
    """One human at rest: every basemesh vertex (helpers included), each
    proxy's vertices and the rig's joints ("bone" head, "bone.tail")."""

    body: np.ndarray
    proxies: dict[str, np.ndarray]
    joints: dict[str, np.ndarray]
    objects: list = field(default_factory=list)


def create(macros: dict[str, float], race: dict[str, float] | None = None, targets: tuple = (), proxies: tuple = PROXIES) -> tuple:
    """Basemesh, rig and proxies of a new human. `targets` = ((path, weight), ...)."""
    humans = service("mpfb.services.humanservice", "HumanService")
    target_service = service("mpfb.services.targetservice", "TargetService")
    body = humans.create_human(macro_detail_dict=macro_dict(macros, race))
    for path, weight in targets:
        target_service.load_target(body, os.path.join(targets_root(), path + ".target.gz"), weight=weight)
    worn = {}
    for part, folder, name, kind in proxies:
        worn[part] = humans.add_mhclo_asset(asset_path(folder, name), body, asset_type=kind, subdiv_levels=0, material_type="GAMEENGINE")
    humans.add_builtin_rig(body, RIG)
    humans.refit(body)
    return body, body.parent, worn


def rest_points(obj) -> np.ndarray:
    """World positions with shape keys mixed and every modifier off."""
    states = [(modifier, modifier.show_viewport) for modifier in obj.modifiers]
    for modifier, _ in states:
        modifier.show_viewport = False
    bpy.context.view_layer.update()
    evaluated = obj.evaluated_get(bpy.context.evaluated_depsgraph_get())
    mesh = evaluated.to_mesh()
    points = np.empty(len(mesh.vertices) * 3)
    mesh.vertices.foreach_get("co", points)
    evaluated.to_mesh_clear()
    for modifier, shown in states:
        modifier.show_viewport = shown
    matrix = np.array(obj.matrix_world)
    points = points.reshape(-1, 3)
    return points @ matrix[:3, :3].T + matrix[:3, 3]


def joints(rig) -> dict[str, np.ndarray]:
    matrix = rig.matrix_world
    out: dict[str, np.ndarray] = {}
    for bone in rig.data.bones:
        out[bone.name] = np.array(matrix @ bone.head_local)
        out[bone.name + ".tail"] = np.array(matrix @ bone.tail_local)
    return out


def sample(macros: dict[str, float], race: dict[str, float] | None = None, targets: tuple = (), keep: bool = False, proxies: tuple = PROXIES) -> Sample:
    """A human read at rest and, unless `keep`, deleted again."""
    body, rig, worn = create(macros, race, targets, proxies)
    rig.data.pose_position = "REST"
    taken = Sample(rest_points(body), {name: rest_points(obj) for name, obj in worn.items()}, joints(rig))
    objects = [rig, body, *worn.values()]
    if keep:
        taken.objects = objects
        return taken
    for obj in objects:
        bpy.data.objects.remove(obj, do_unlink=True)
    return taken


def body_vertices(body) -> np.ndarray:
    """Indices of the drawn body (vertex group "body"); the rest are MPFB
    helper meshes (joint cubes, clothing helpers)."""
    group = body.vertex_groups["body"].index
    return np.array([v.index for v in body.data.vertices if any(g.group == group and g.weight > 0 for g in v.groups)])


def bone_weights(obj, bones: list[str]) -> np.ndarray:
    """vertices x bones matrix of the rig's vertex groups."""
    out = np.zeros((len(obj.data.vertices), len(bones)))
    column = {obj.vertex_groups[name].index: i for i, name in enumerate(bones) if name in obj.vertex_groups}
    for vertex in obj.data.vertices:
        for entry in vertex.groups:
            if entry.group in column:
                out[vertex.index, column[entry.group]] = entry.weight
    return out
