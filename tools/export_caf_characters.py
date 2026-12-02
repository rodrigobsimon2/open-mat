"""Export generic CAF-built characters (fighters, referees, cornermen) as GLB.

Each character comes from an original CAF record (DAT/chara/NNN/NNN.prm) resolved by
tools.caf_parts; only the meshes that the context shows are kept (no gloves for
grappling: shorts + rash guard per operator decision, 28/11/2026). Meshes share the
146-bone CAF skeleton, whose body bones match the roster rig, so Godot re-binds them
on the animated FighterRig skeleton (godot/arena/caf_character.gd).
Writes godot/assets/caf/characters/<name>.glb and <name>.json.

Example:
    python3 -m tools.export_caf_characters
"""

from __future__ import annotations

import json
import struct
import sys
from pathlib import Path

from tools.caf_parts import Catalog, record_slots, resolve
from tools.caf_scalp import scalp_islands
from tools.caf_skin import (
    ATLAS,
    compose,
    compose_normals,
    decode_dxt,
    downsample,
    hair_color,
    parse_regions,
    skin_tone,
)
from tools.export_fighter_textures import write_png
from tools.ycx_reader import decompress_yzli
from tools.jboy_to_glb import build_glb, merge_rigged_models, parse_jboy
from tools.mpc_catalog import inventory_mpc

OUTPUT = Path("godot/assets/caf/characters")
SKIN_SIZE = 1024
IMAGE = Path("extracted/default.memory.bin")
IMAGE_BASE = 0x82000000
TEXTURE_DIRS_AT = 0x833226A0  # record slot -> texture dir (0x82802640)


def texture_dirs() -> list[str | None]:
    image = IMAGE.read_bytes()
    dirs: list[str | None] = []
    for slot in range(54):
        pointer = struct.unpack_from(">I", image, TEXTURE_DIRS_AT - IMAGE_BASE + 4 * slot)[0]
        dirs.append(image[pointer - IMAGE_BASE : pointer - IMAGE_BASE + 8].split(b"\0")[0].decode() if pointer else None)
    return dirs


# Clothing part -> record slot of its texture (0x833226a0: 2 tr0 rash guard,
# 12 ts1 shirt, 15 tt0 trunks).
CLOTH_SLOTS = {"rg": 2, "pa_s": 15, "sh_u": 12, "sh_b": 12}
CLOTH_SIZE = 512
CLOTH_LOW = 0.82
CLOTH_RANGE = 0.23


def _decode_leaf(caf: bytes, leaves: dict, path: str):
    leaf = leaves[path]
    raw = decompress_yzli(caf[leaf.offset : leaf.offset + leaf.size])
    at = raw.find(b"DDS ")
    return decode_dxt(raw[at:]) if at >= 0 else None


def _shrink(width: int, height: int, data: bytes, channels: int, size: int) -> tuple[int, int, bytes]:
    step = max(1, width // size)
    w, h = len(range(0, width, step)), len(range(0, height, step))
    out = bytearray()
    for y in range(0, height, step):
        row = y * width
        for x in range(0, width, step):
            q = (row + x) * channels
            out += data[q : q + channels]
    return w, h, bytes(out)


def cloth_textures(name: str, record: bytes, catalog: Catalog, caf: bytes, leaves: dict,
                   dirs: list) -> dict[str, dict[str, str]]:
    """Gray clothing diffuse normalised so the fabric's mean is white (tinted in Godot
    by the corner/record colour) plus its DXT5nm normal map, per clothing part."""
    from tools.export_fighter_textures import normal_from_dxt5nm

    slots = record_slots(record)
    out: dict[str, dict[str, str]] = {}
    for part, slot in CLOTH_SLOTS.items():
        category, index = divmod(slot, 3)
        item = catalog.item(category, index, slots[(category, index)][0])
        if item is None or not item.texture or dirs[slot] is None:
            continue
        prefix = f"root/texture/{dirs[slot]}/{item.texture:05d}/"
        files = sorted(p for p in leaves if p.startswith(prefix))
        diffuse = next((p for p in files if Path(p).stem.endswith("d")), None)
        if diffuse is None:
            continue
        decoded = _decode_leaf(caf, leaves, diffuse)
        if decoded is None:
            continue
        width, height, rgba = decoded
        fabric = [v for v in rgba[0::4] if v > 24]
        mean = sum(fabric) / len(fabric) if fabric else 128.0
        # Subtle detail around the tint: texture background (unused texels) stays
        # neutral so UV islands that touch it do not show black blocks.
        gray = bytes(
            255 if v <= 24 else max(0, min(255, int(255 * (CLOTH_LOW + CLOTH_RANGE * min(1.2, v / mean) / 1.2))))
            for v in rgba[0::4]
        )
        rgb = bytes(b for v in gray for b in (v, v, v))
        w, h, small = _shrink(width, height, rgb, 3, CLOTH_SIZE)
        entry = {"d": f"{name}_{part}_d.png"}
        write_png(OUTPUT / entry["d"], w, h, small, 3)
        normal = next((p for p in files if Path(p).stem.endswith("n")), None)
        decoded_n = _decode_leaf(caf, leaves, normal) if normal else None
        if decoded_n is not None:
            nw, nh, nrgba = decoded_n
            w, h, small = _shrink(nw, nh, normal_from_dxt5nm(nrgba), 3, CLOTH_SIZE)
            entry["n"] = f"{name}_{part}_n.png"
            write_png(OUTPUT / entry["n"], w, h, small, 3)
        out[part] = entry
    return out


HAIR_GRAY = 150  # strands keep their natural shading (colour x gray, like the game)
HAIR_SLOT = 9  # (3, 0): hair item; its th0 folder holds had.dds (strands + card alpha)


def hair_texture(name: str, record: bytes, catalog: Catalog, caf: bytes, leaves: dict,
                 output: Path = OUTPUT) -> str | None:
    """Gray strands normalised to a bright mean (tinted by the record hair colour in Godot)
    with the original card alpha, 512 wide RGBA, written to `output`."""
    item = catalog.item(3, 0, record_slots(record)[(3, 0)][0])
    path = f"root/texture/th0/{item.texture:05d}/had.dds" if item and item.texture else None
    if path is None or path not in leaves:
        return None
    decoded = _decode_leaf(caf, leaves, path)
    if decoded is None:
        return None
    width, height, rgba = decoded
    strands = [v for v, a in zip(rgba[0::4], rgba[3::4]) if a > 64]
    mean = sum(strands) / len(strands) if strands else 128.0
    out = bytearray()
    for i in range(0, len(rgba), 4):
        v = min(255, int(rgba[i] * HAIR_GRAY / mean))
        out += bytes((v, v, v, rgba[i + 3]))
    w, h, small = _shrink(width, height, bytes(out), 4, 512)
    file_name = f"{name}_hair_d.png"
    write_png(output / file_name, w, h, small, 4)
    return file_name


def normal_atlas(record: bytes, catalog: Catalog, caf: bytes, leaves: dict, regions: list,
                 dirs: list) -> bytes:
    from tools.export_fighter_textures import normal_from_dxt5nm

    slots = record_slots(record)

    def folder(slot: int) -> str | None:
        category, index = divmod(slot, 3)
        item = catalog.item(category, index, slots[(category, index)][0])
        if item is None or not item.texture or dirs[slot] is None:
            return None
        return f"root/texture/{dirs[slot]}/{item.texture:05d}/"

    def load(path: str | None):
        if path is None or path not in leaves:
            return None
        decoded = _decode_leaf(caf, leaves, path)
        if decoded is None:
            return None
        width, height, rgba = decoded
        return width, height, normal_from_dxt5nm(rgba)

    muscle = folder(3)
    atlas = compose_normals(
        regions,
        lambda prefix: load(muscle + prefix + "n.dds" if muscle else None),
        lambda slot: load((folder(slot) or "") + "fan.dds" if folder(slot) else None),
    )
    return downsample(atlas, ATLAS, ATLAS // SKIN_SIZE)


def scalp_map(model) -> bytearray | None:
    """UV islands of the scalp skin mesh (part ha, yVFighterSkin), if the character has one."""
    for mesh in model.meshes:
        if mesh.shader.startswith("ha_") and "yVFighterSkin" in mesh.shader:
            return scalp_islands(mesh.uvs, mesh.triangles, ATLAS)
    return None


def skin_atlas(record: bytes, catalog: Catalog, caf: bytes, leaves: dict, regions: list, dirs: list,
               scalp: bytearray | None = None) -> bytes:
    slots = record_slots(record)

    def layer_source(slot: int):
        category, index = divmod(slot, 3)
        item = catalog.item(category, index, slots[(category, index)][0])
        if item is None or not item.texture or dirs[slot] is None:
            return None
        prefix = f"root/texture/{dirs[slot]}/{item.texture:05d}/"
        def load(suffix: str):
            files = sorted(p for p in leaves if p.startswith(prefix) and p.endswith(suffix))
            if not files:
                return None
            leaf = leaves[files[0]]
            raw = decompress_yzli(caf[leaf.offset : leaf.offset + leaf.size])
            at = raw.find(b"DDS ")  # masks embed the DDS after a DUMY header
            return decode_dxt(raw[at:]) if at >= 0 else None

        diffuse = load("d.dds")
        return None if diffuse is None else (diffuse, load("m.dds"))

    return downsample(compose(record, regions, layer_source, scalp), ATLAS, ATLAS // SKIN_SIZE)
FIGHTER_PARTS = {"bo", "le", "re", "lf", "rf", "lk", "rk", "ha", "pa", "rg"}
# No "sg": ms1 is a shin guard (yVFighterGlove pad); the trunks' skin pieces already
# cover ankle to thigh, and CafCharacter paints them as trousers.
OFFICIAL_PARTS = {"bo", "le", "re", "lf", "rf", "lk", "rk", "ha", "sh", "pa"}  # clean shave: no be/mu
# Officials wear black trousers: the CAF has no long trousers, so the trunks slot uses
# the tight LL spats (to the knee) and the bare legs below are painted (CafCharacter).
OFFICIAL_ITEMS = {(5, 0): 8001}
# Standard equipment (operator): every fighter wears the same short under the rash
# guard. Until 02/12/2026 the compression 08001 LL spats (to the knee); the operator
# asked for a short fight short, no compression: 3001 Middle (mid-thigh).
FIGHTER_ITEMS = {(5, 0): 3001, (17, 2): 3001}
# Referee in the original UFC referee's uniform (operator 30/11/2026: polo and
# trousers "assim como está o herb dean"): the CAF gives only the generic head,
# ears, hair and arms; the polo, trousers, shoes and gloved hands come from
# tools/export_referee_outfit.py. "polo" is a pseudo stem hiding the body under it.
POLO_PARTS = {"bo", "le", "re", "ha"}
# name -> (record, visible part stems). 7xx records are generic career fighters.
# Short hair only (operator: long hair "down to the backside").
FACE_RECORDS = (700, 712, 718, 723, 730, 744, 708, 757, 770, 806, 714, 732)

CHARACTERS = {
    "fighter_blue": ("DAT/chara/700/700.prm", FIGHTER_PARTS),
    # 703 ("rude_wave") read as missing hair; 723 has short hair.
    "fighter_red": ("DAT/chara/723/723.prm", FIGHTER_PARTS),
    "referee_ufc": ("DAT/chara/990/990.prm", OFFICIAL_PARTS),
    "referee_pride": ("DAT/chara/991/991.prm", OFFICIAL_PARTS),
    "referee_polo": ("DAT/chara/990/990.prm", POLO_PARTS),
    "corner_a": ("DAT/chara/903/903.prm", OFFICIAL_PARTS),
    "corner_b": ("DAT/chara/905/905.prm", OFFICIAL_PARTS),
    # Create A Fighter faces: generic opponents (no real fighter) with full hair or shaved.
    **{f"face_{i:02d}": (f"DAT/chara/{n}/{n}.prm", FIGHTER_PARTS) for i, n in enumerate(FACE_RECORDS)},
}


class Disc:
    def __init__(self) -> None:
        self.inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
        self.stream = Path(self.inventory["source"]).open("rb")

    def read(self, path: str) -> bytes:
        entry = next(e for e in self.inventory["entries"] if e["path"] == path)
        self.stream.seek(entry["iso_offset"])
        return self.stream.read(entry["size"])


# bo.dat submeshes hidden under clothing (the game draws only uncovered body pieces;
# clothing brings the skin it leaves visible: rash guard hands/wrists/collar, trunks legs).
# 0 wrists, 1 shoulders, 8 neck base, 10 belly, 11 chest, 12/15 upper chest, 13/14 arms,
# 16 arm patch, 17/18 hands; 2-7, 9 head and face.
COVERED_BODY = {
    "rg": {0, 1, 8, 10, 11, 12, 13, 14, 15, 16, 17, 18},
    "sh": {10},  # belly only: V-necks and hoodies show the chest
    # Under the referee's polo: shoulders, belly, chest and upper chest
    # and the wrist band piece (it carries the tape look). Arms, hands, neck and
    # head stay (no gloves, operator 30/11/2026).
    "polo": {1, 10, 11, 12, 15},
}


# Short-sleeve rash guard kits (operator 02/12/2026, docs/kits_rashguard.md): the CAF
# has one rash guard mesh (rashguard_01, long sleeves). A short-sleeve kit cuts the
# sleeve in its texture alpha past SHORT_SLEEVE_T (0 shoulder joint, 1 elbow joint);
# the body's arms (regions 13 and 14), which rg hides, are exported as part "ba"
# from SLEEVE_TUCK_T under the hem down, and Godot shows them only with such a kit.
SHORT_SLEEVE_T = 0.55
SLEEVE_TUCK_T = 0.12
# Body arms (13, 14) and region 1, the shoulder caps plus the band between the
# forearm and the wrist (the arms stop 3-4 cm short of the wrist ring).
ARM_REGIONS = (13, 14, 1)
# The body's wrists (region 0), which the long sleeve's cuff covered: without
# them a short sleeve left a gap between the forearm and the rash guard's hands.
WRIST_REGION = 0
ARM_RADIUS_CM = 9.0
# The hem rises toward the shoulder on the underside of the arm (as a real short
# sleeve): t + SLEEVE_UNDERSIDE_T x the downward part of the offset from the arm's
# axis, so the hem is not a square ring round the arm.
SLEEVE_UNDERSIDE_T = 0.45
# The forearm segment (elbow->wrist) counts from a little before the elbow to
# past the wrist, so the cuff is cut whatever the bend of the rest pose.
FOREARM_FROM = -0.1
FOREARM_TO = 1.5
# Under the sleeve the arm skin is pulled toward the arm's axis so it never shows
# through the fabric: full at the hem, easing out SLEEVE_TUCK_EASE_T past it.
SLEEVE_TUCK_CM = 0.8
SLEEVE_TUCK_EASE_T = 0.08
SLEEVES_JSON = Path("godot/assets/caf/rash_kits/sleeves.json")


def arm_joints(model) -> dict[str, tuple[tuple[float, float, float], ...]]:
    """Shoulder, elbow and wrist of each arm (cm, model space): centroid of the
    vertices shared between the bones on either side of the joint (weights over
    0.25 each)."""
    names = {bone.index: bone.name for bone in model.bones}

    def centroid(side: str, upper: tuple[str, ...], lower: tuple[str, ...]) -> tuple[float, float, float]:
        points = []
        for mesh in model.meshes:
            for position, joints, weights in zip(mesh.positions_cm, mesh.joints, mesh.weights):
                bone_weight: dict[str, float] = {}
                for joint, weight in zip(joints, weights):
                    key = names.get(joint, "")
                    bone_weight[key] = bone_weight.get(key, 0.0) + weight
                a = sum(bone_weight.get(f"Bip {side} {n}", 0.0) for n in upper)
                b = sum(bone_weight.get(f"Bip {side} {n}", 0.0) for n in lower)
                if a > 0.25 and b > 0.25:
                    points.append(position)
        return tuple(sum(p[i] for p in points) / len(points) for i in range(3))

    return {
        side: (
            centroid(side, ("Clavicle",), ("UpperArm", "UpArmTwis")),
            centroid(side, ("UpperArm", "UpArmTwis"), ("Forearm", "ForeTwist")),
            centroid(side, ("Forearm", "ForeTwist"), ("Hand",)),
        )
        for side in "LR"
    }


def _segment(position, start, end):
    """(s along start->end, closest point on its line, distance to it)."""
    axis = [e - a for a, e in zip(start, end)]
    s = sum((p - a) * x for p, a, x in zip(position, start, axis)) / sum(x * x for x in axis)
    closest = [a + x * s for a, x in zip(start, axis)]
    return s, closest, sum((p - c) ** 2 for p, c in zip(position, closest)) ** 0.5


def _arm_point(position, joints):
    """(t, closest point on the arm's axis) or None off the arms. Upper arm:
    t 0 shoulder to 1 elbow, plus the underside rise (SLEEVE_UNDERSIDE_T).
    Forearm: 1 + the part of elbow->wrist, within ARM_RADIUS_CM of it (the cuff
    sits off the upper arm line once the elbow bends). Model space: +y is down."""
    best = None
    for shoulder, elbow, wrist in joints.values():
        along, closest, distance = _segment(position, elbow, wrist)
        if FOREARM_FROM <= along <= FOREARM_TO and distance < ARM_RADIUS_CM and (best is None or 1.0 + along > best[0]):
            best = (1.0 + along, closest)
        t, closest, distance = _segment(position, shoulder, elbow)
        if t > 0.0 and distance < ARM_RADIUS_CM * max(1.0, t):
            down = max(0.0, (position[1] - closest[1]) / distance) if distance > 1e-6 else 0.0
            t_hem = t + SLEEVE_UNDERSIDE_T * down
            if best is None or t_hem > best[0]:
                best = (t_hem, closest)
    return best


def sleeve_t(position, joints) -> float:
    """Along the arm, 0 at the shoulder joint and 1 at the elbow, risen on the
    underside; 0 off the arms (behind the shoulder or farther than
    ARM_RADIUS_CM from the upper arm line). Same rule as src/cut.rs."""
    hit = _arm_point(position, joints)
    return 0.0 if hit is None else hit[0]


def short_sleeve_arms(body, joints):
    """The body's arm regions from SLEEVE_TUCK_T under the short sleeve's hem down,
    and its wrists (WRIST_REGION)."""
    from dataclasses import replace

    from tools.jboy_to_glb import JboyModel

    meshes = []
    for index in ARM_REGIONS + (WRIST_REGION,):
        mesh = body.meshes[index]
        t = [sleeve_t(p, joints) for p in mesh.positions_cm]
        positions = []
        for p in mesh.positions_cm:
            hit = _arm_point(p, joints)
            if hit is None:
                positions.append(p)
                continue
            t_p, closest = hit
            ease = min(1.0, max(0.0, (SHORT_SLEEVE_T + SLEEVE_TUCK_EASE_T - t_p) / SLEEVE_TUCK_EASE_T))
            out = [a - c for a, c in zip(p, closest)]
            length = sum(o * o for o in out) ** 0.5 or 1.0
            positions.append(tuple(a - o / length * SLEEVE_TUCK_CM * ease for a, o in zip(p, out)))
        tris = mesh.triangles
        kept = []
        for i in range(0, len(tris), 3):
            a, b, c = tris[i : i + 3]
            if index == WRIST_REGION or max(t[a], t[b], t[c]) >= SHORT_SLEEVE_T - SLEEVE_TUCK_T:
                kept += [a, b, c]
        meshes.append(replace(mesh, positions_cm=tuple(positions), triangles=tuple(kept)))
    return JboyModel(bones=body.bones, meshes=tuple(meshes), textures=body.textures)


def write_sleeves(joints) -> None:
    """Joints in glb space (m; x, -y, -z as build_glb writes) for tools/rashguard_kit."""
    from tools.jboy_to_glb import CM_TO_METERS

    def glb(p):
        return [round(p[0] * CM_TO_METERS, 5), round(-p[1] * CM_TO_METERS, 5), round(-p[2] * CM_TO_METERS, 5)]

    data = {
        "short_t": SHORT_SLEEVE_T,
        "underside_t": SLEEVE_UNDERSIDE_T,
        "arm_radius_m": ARM_RADIUS_CM * CM_TO_METERS,
        "forearm_s": [FOREARM_FROM, FOREARM_TO],
        "arms": {side: {"shoulder": glb(s), "elbow": glb(e), "wrist": glb(w)} for side, (s, e, w) in joints.items()},
    }
    SLEEVES_JSON.write_text(json.dumps(data, indent=1) + "\n")


def visible_body(model, worn: set[str]):
    from tools.jboy_to_glb import JboyModel

    hidden: set[int] = set()
    for stem in worn:
        hidden |= COVERED_BODY.get(stem, set())
    meshes = tuple(m for index, m in enumerate(model.meshes) if index not in hidden)
    return JboyModel(bones=model.bones, meshes=meshes, textures=model.textures)


def part_files(leaves: dict[str, object], directory: str, stem: str) -> list[str]:
    prefix = "root/" + directory
    return sorted(
        path
        for path in leaves
        if path.startswith(prefix)
        and "/" not in path[len(prefix) :]
        and Path(path).stem.split("_")[0] == stem
        and path.endswith(".dat")
    )


def override_items(record: bytes, overrides: dict[tuple[int, int], int]) -> bytes:
    """Replace record item ids, e.g. {(5, 0): 8001} puts LL spats on an official."""
    patched = bytearray(record)
    for (category, slot), item_id in overrides.items():
        struct.pack_into(">H", patched, 8 + 4 * (category * 3 + slot), item_id)
        patched[8 + 4 * (category * 3 + slot) + 2] = 0  # base variant
    return bytes(patched)


HAIR_CATEGORY, HAIR_SLOT_INDEX = 3, 0


def full_hair_variant(record: bytes) -> bytes:
    """Hair variants other than 00 carry only part of the scalp cap (e.g. mh0/00046/01 has
    the back half: 162 vertices vs 315), leaving the top of the head open in our render
    (operator: "cabeca cortada"). Generated characters use the complete variant 00."""
    at = 8 + 4 * (HAIR_CATEGORY * 3 + HAIR_SLOT_INDEX) + 2
    return record[:at] + b"\0" + record[at + 1 :]


def merge_by_material(model):
    """One mesh per material key (part + shader): ~45 draw calls -> ~15 per character.
    Meshes share the skeleton, so vertices, skin weights and indices just concatenate."""
    from tools.jboy_to_glb import JboyMesh, JboyModel

    groups: dict[str, list] = {}
    for mesh in model.meshes:
        groups.setdefault(mesh.shader, []).append(mesh)
    merged = []
    for key, meshes in groups.items():
        positions, normals, uvs, joints, weights, triangles = [], [], [], [], [], []
        for mesh in meshes:
            base = len(positions)
            positions += mesh.positions_cm
            normals += mesh.normals
            uvs += mesh.uvs
            joints += mesh.joints
            weights += mesh.weights
            triangles += [base + t for t in mesh.triangles]
        merged.append(JboyMesh(len(merged), key, meshes[0].diffuse_tex_index, tuple(positions),
                               tuple(normals), tuple(uvs), tuple(joints), tuple(weights),
                               tuple(triangles)))
    return JboyModel(bones=model.bones, meshes=tuple(merged), textures=model.textures)


def export_character(name: str, record: bytes, allowed: set[str], catalog: Catalog, caf: bytes,
                     leaves: dict, regions: list | None = None, dirs: list | None = None) -> dict[str, object]:
    parts = resolve(record, catalog, allowed)
    worn = {part.stem for part in parts}
    if allowed is POLO_PARTS:
        worn.add("polo")
    models = []
    listing = []
    arms = None
    for part in parts:
        for path in part_files(leaves, part.directory, part.stem):
            leaf = leaves[path]
            model = parse_jboy(caf[leaf.offset : leaf.offset + leaf.size])
            label = Path(path).stem
            if label == "bo":
                if "rg" in worn:
                    # Last, so the other meshes keep their indices (rashguard_kit --mesh).
                    joints = arm_joints(model)
                    arms = ("ba", short_sleeve_arms(model, joints))
                    if allowed is FIGHTER_PARTS:
                        write_sleeves(joints)
                model = visible_body(model, worn)
            models.append((label, model))
            listing.append({"file": path[5:], "item": part.item.name, "category": part.category})
    if arms is not None:
        models.append(arms)
    merged = merge_by_material(merge_rigged_models(models))
    OUTPUT.mkdir(parents=True, exist_ok=True)
    (OUTPUT / f"{name}.glb").write_bytes(build_glb(merged))
    meshes = [
        {
            "mesh": index,
            "part": mesh.shader.split("_y")[0],
            "shader": mesh.shader,
            "texture": None if mesh.diffuse_tex_index is None else merged.textures[mesh.diffuse_tex_index],
        }
        for index, mesh in enumerate(merged.meshes)
    ]
    report = {"name": name, "parts": listing, "meshes": meshes, "bones": len(merged.bones)}
    if regions is not None and dirs is not None:
        atlas = skin_atlas(record, catalog, caf, leaves, regions, dirs, scalp_map(merged))
        write_png(OUTPUT / f"{name}_skin.png", SKIN_SIZE, SKIN_SIZE, atlas, 3)
        report["skin"] = f"{name}_skin.png"
        report["skin_tone"] = [c / 255 for c in skin_tone(record)]
        report["hair_color"] = [c / 255 for c in hair_color(record)]
        write_png(OUTPUT / f"{name}_skin_n.png", SKIN_SIZE, SKIN_SIZE,
                  normal_atlas(record, catalog, caf, leaves, regions, dirs), 3)
        report["skin_normal"] = f"{name}_skin_n.png"
        # The polo referee wears no CAF clothing (his uniform is the original's).
        report["cloth"] = {} if allowed is POLO_PARTS else cloth_textures(name, record, catalog, caf, leaves, dirs)
        hair = hair_texture(name, record, catalog, caf, leaves)
        if hair:
            report["hair"] = hair
    (OUTPUT / f"{name}.json").write_text(json.dumps(report, indent=1) + "\n")
    return report


def main(argv: list[str]) -> None:
    disc = Disc()
    static = disc.read("DAT/static_x.mpc")
    leaf = next(l for l in inventory_mpc(static) if l.path == "root/sys/cafdata")
    catalog = Catalog(static[leaf.offset : leaf.offset + leaf.size])
    caf = disc.read("DAT/caf/cafdata_yz.mpc")
    texlist_leaf = next(l for l in inventory_mpc(static) if l.path == "root/sys/caftexlist")
    regions = parse_regions(static[texlist_leaf.offset : texlist_leaf.offset + texlist_leaf.size])
    dirs = texture_dirs()
    leaves = {l.path: l for l in inventory_mpc(caf)}
    wanted = argv[1:] or list(CHARACTERS)
    for name in wanted:
        record_path, allowed = CHARACTERS[name]
        record = full_hair_variant(disc.read(record_path))
        if allowed is OFFICIAL_PARTS:
            record = override_items(record, OFFICIAL_ITEMS)
        else:
            record = override_items(record, FIGHTER_ITEMS)
        report = export_character(name, record, allowed, catalog, caf, leaves, regions, dirs)
        print(name, len(report["meshes"]), "meshes", [p["file"] for p in report["parts"]])


if __name__ == "__main__":
    main(sys.argv)
