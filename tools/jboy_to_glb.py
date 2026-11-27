"""Parse JBOY (Yuke's YOBJ BE) meshes/skeletons and export native Godot glTF 2.0 (.glb).

Verified on DAT/chara/001/001.pac -> 001.ymx (16 meshes, 167 bones, skinning)
and DAT/stage/octagon_00.pac -> oct*.ymx (static cage meshes). See
docs/fisica_animacao_3d.md. Zero third-party dependencies (stdlib only).

Example:
    python3 -m tools.jboy_to_glb 001.ymx 001.glb
"""

from __future__ import annotations

import json
import math
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

from tools.yanm_decoder import YanmClip, euler_zyx_to_quat
from tools.ycx_reader import CM_TO_METERS, YZLI_MAGIC, decompress_yzli

JBOY_MAGIC = b"JBOY"
MESH_DESC_BYTES = 0xB8
BONE_DESC_BYTES = 80
GLB_MAGIC = 0x46546C67  # "glTF"


class JboyFormatError(ValueError):
    """Raised when a JBOY binary is truncated or violates expected structure."""


@dataclass(frozen=True)
class JboyBone:
    index: int
    name: str
    parent: int
    pos_cm: tuple[float, float, float]
    rot_euler_rad: tuple[float, float, float]


@dataclass(frozen=True)
class JboyMesh:
    index: int
    shader: str
    diffuse_tex_index: int | None
    positions_cm: tuple[tuple[float, float, float], ...]
    normals: tuple[tuple[float, float, float], ...]
    uvs: tuple[tuple[float, float], ...]
    joints: tuple[tuple[int, int, int, int], ...]
    weights: tuple[tuple[float, float, float, float], ...]
    triangles: tuple[int, ...]


@dataclass(frozen=True)
class JboyModel:
    bones: tuple[JboyBone, ...]
    meshes: tuple[JboyMesh, ...]
    textures: tuple[str, ...]


def unpack_triangle_strip(strip: list[int]) -> list[int]:
    """Convert a Left-Handed JBOY triangle strip into a Right-Handed CCW triangle list."""
    tris: list[int] = []
    for i in range(len(strip) - 2):
        a, b, c = strip[i], strip[i + 1], strip[i + 2]
        if a == b or b == c or a == c:
            continue
        if i % 2 == 0:
            tris.extend((a, c, b))
        else:
            tris.extend((a, b, c))
    return tris


def parse_jboy(blob: bytes) -> JboyModel:
    """Parse a JBOY (or YZLI-wrapped JBOY) binary into bones, meshes, and textures."""
    if blob[:4] == YZLI_MAGIC:
        blob = decompress_yzli(blob)
    if len(blob) < 64 or blob[:4] != JBOY_MAGIC:
        raise JboyFormatError(f"expected JBOY magic; got {blob[:4]!r}")
    hdr = struct.unpack_from(">16I", blob, 0)
    nmesh, moff = hdr[6], hdr[7] + 8
    nbones, boff = hdr[8], hdr[10] + 8
    toff, ntex = hdr[11] + 8, hdr[13]
    bones = tuple(_parse_bones(blob, boff, nbones))
    textures = tuple(_parse_tex_names(blob, toff, ntex))
    meshes = tuple(_parse_mesh(blob, moff + i * MESH_DESC_BYTES, i, nbones) for i in range(nmesh))
    return JboyModel(bones=bones, meshes=meshes, textures=textures)


def _parse_bones(blob: bytes, offset: int, count: int) -> list[JboyBone]:
    bones: list[JboyBone] = []
    for i in range(count):
        at = offset + i * BONE_DESC_BYTES
        if at + BONE_DESC_BYTES > len(blob):
            raise JboyFormatError(f"bone {i} at {at:#x} exceeds {len(blob):#x}")
        name = blob[at : at + 16].split(b"\x00", 1)[0].decode("ascii", "ignore")
        px, py, pz, _ = struct.unpack_from(">4f", blob, at + 16)
        rx, ry, rz, _ = struct.unpack_from(">4f", blob, at + 32)
        parent = struct.unpack_from(">i", blob, at + 48)[0]
        bones.append(JboyBone(i, name, parent, (px, py, pz), (rx, ry, rz)))
    return bones


def _parse_tex_names(blob: bytes, offset: int, count: int) -> list[str]:
    names: list[str] = []
    for i in range(count):
        at = offset + i * 16
        if at + 16 <= len(blob):
            names.append(blob[at : at + 16].split(b"\x00", 1)[0].decode("ascii", "ignore"))
    return names


def _parse_mesh(blob: bytes, at: int, index: int, nbones: int) -> JboyMesh:
    u = struct.unpack_from(">46I", blob, at)
    v_cnt, pal_cnt = u[0], min(u[2], 20)
    palette = tuple(b - 1 for b in u[3 : 3 + pal_cnt])
    infl = max(1, min(u[23], 8))
    shader = blob[at + 0x7C : at + 0x8C].split(b"\x00", 1)[0].decode("ascii", "ignore")
    pos_off = struct.unpack_from(">I", blob, u[26] + 8)[0] + 8
    skin_off, uv_off = u[27] + 8, u[28] + 8
    skin_stride = infl * 8
    positions: list[tuple[float, float, float]] = []
    normals: list[tuple[float, float, float]] = []
    uvs: list[tuple[float, float]] = []
    joints: list[tuple[int, int, int, int]] = []
    weights: list[tuple[float, float, float, float]] = []
    for v in range(v_cnt):
        px, py, pz, nx, ny, nz = struct.unpack_from(">6f", blob, pos_off + v * 28)
        positions.append((px, py, pz))
        normals.append((nx, ny, nz))
        u0, v0 = struct.unpack_from(">2f", blob, uv_off + v * 8)
        uvs.append((u0, v0))
        j4, w4 = _read_skin_vertex(blob, skin_off + v * skin_stride, infl, palette, nbones)
        joints.append(j4)
        weights.append(w4)
    idx_hdr = u[39] + 8
    _prim, idx_cnt, _idx_off = struct.unpack_from(">3I", blob, idx_hdr)
    strip = list(struct.unpack_from(f">{idx_cnt}H", blob, idx_hdr + 12))
    diffuse = _find_diffuse_tex_index(blob, u[38] + 8)
    return JboyMesh(
        index=index,
        shader=shader,
        diffuse_tex_index=diffuse,
        positions_cm=tuple(positions),
        normals=tuple(normals),
        uvs=tuple(uvs),
        joints=tuple(joints),
        weights=tuple(weights),
        triangles=tuple(unpack_triangle_strip(strip)),
    )


def _read_skin_vertex(
    blob: bytes, at: int, infl: int, palette: tuple[int, ...], nbones: int
) -> tuple[tuple[int, int, int, int], tuple[float, float, float, float]]:
    pairs: list[tuple[float, int]] = []
    for k in range(infl):
        pidx = blob[at + k * 8]
        w = struct.unpack_from(">f", blob, at + k * 8 + 4)[0]
        if pidx < len(palette) and 0 <= palette[pidx] < nbones and w > 0.0:
            pairs.append((w, palette[pidx]))
    pairs.sort(reverse=True)
    top = pairs[:4]
    js = [0, 0, 0, 0]
    ws = [0.0, 0.0, 0.0, 0.0]
    for k, (w, bidx) in enumerate(top):
        js[k] = bidx
        ws[k] = w
    total = sum(ws)
    if total > 0.0:
        ws = [w / total for w in ws]
    else:
        ws[0] = 1.0
    return (js[0], js[1], js[2], js[3]), (ws[0], ws[1], ws[2], ws[3])


def _find_diffuse_tex_index(blob: bytes, mat_table_off: int) -> int | None:
    for i in range(16):
        if mat_table_off + (i + 1) * 4 > len(blob):
            break
        ptr = struct.unpack_from(">I", blob, mat_table_off + i * 4)[0] + 8
        if ptr + 24 > len(blob):
            continue
        pname = blob[ptr : ptr + 16].split(b"\x00", 1)[0]
        if pname in (b"g_mDiffusePrm", b"g_texDiffuse"):
            return struct.unpack_from(">I", blob, ptr + 20)[0]
    return None


def _mat4_from_trs(pos: tuple[float, float, float], q: tuple[float, float, float, float]) -> list[float]:
    """Column-major 4x4 matrix from translation and quaternion (x,y,z,w)."""
    x, y, z, w = q
    xx, yy, zz = x * x, y * y, z * z
    xy, xz, yz = x * y, x * z, y * z
    wx, wy, wz = w * x, w * y, w * z
    return [
        1 - 2 * (yy + zz), 2 * (xy + wz), 2 * (xz - wy), 0.0,
        2 * (xy - wz), 1 - 2 * (xx + zz), 2 * (yz + wx), 0.0,
        2 * (xz + wy), 2 * (yz - wx), 1 - 2 * (xx + yy), 0.0,
        pos[0], pos[1], pos[2], 1.0,
    ]


def _mat4_mul(a: list[float], b: list[float]) -> list[float]:
    out = [0.0] * 16
    for col in range(4):
        for row in range(4):
            out[col * 4 + row] = sum(a[k * 4 + row] * b[col * 4 + k] for k in range(4))
    return out


def _mat4_rigid_inv(m: list[float]) -> list[float]:
    """Invert a rigid TRS 4x4 column-major matrix (orthonormal rotation + translation)."""
    r00, r10, r20 = m[0], m[1], m[2]
    r01, r11, r21 = m[4], m[5], m[6]
    r02, r12, r22 = m[8], m[9], m[10]
    tx, ty, tz = m[12], m[13], m[14]
    return [
        r00, r01, r02, 0.0,
        r10, r11, r12, 0.0,
        r20, r21, r22, 0.0,
        -(r00 * tx + r10 * ty + r20 * tz),
        -(r01 * tx + r11 * ty + r21 * tz),
        -(r02 * tx + r12 * ty + r22 * tz),
        1.0,
    ]


def merge_static_models(
    named_models: list[tuple[str, JboyModel]],
    shared_textures: tuple[str, ...] | None = None,
) -> JboyModel:
    """Combine multiple static JBOY parts (e.g. octagon panels) into one model."""
    meshes: list[JboyMesh] = []
    textures: list[str] = list(shared_textures) if shared_textures is not None else []
    for part_name, model in named_models:
        tex_base = 0 if shared_textures is not None else len(textures)
        if shared_textures is None:
            textures.extend(model.textures)
        for m in model.meshes:
            tex_idx = None if m.diffuse_tex_index is None else tex_base + m.diffuse_tex_index
            meshes.append(
                JboyMesh(
                    index=len(meshes),
                    shader=f"{part_name}_{m.shader}",
                    diffuse_tex_index=tex_idx,
                    positions_cm=m.positions_cm,
                    normals=m.normals,
                    uvs=m.uvs,
                    joints=m.joints,
                    weights=m.weights,
                    triangles=m.triangles,
                )
            )
    return JboyModel(bones=(), meshes=tuple(meshes), textures=tuple(textures))


def merge_rigged_models(named_models: list[tuple[str, JboyModel]]) -> JboyModel:
    """Combine rigged fighter parts sharing the same skeleton (body, shorts, eyes, teeth)."""
    if not named_models:
        return JboyModel(bones=(), meshes=(), textures=())
    base_bones = named_models[0][1].bones
    meshes: list[JboyMesh] = []
    textures: list[str] = []
    for part_name, model in named_models:
        tex_base = len(textures)
        textures.extend(model.textures)
        inflate_cm = 0.25 if part_name == "shorts" else 0.0
        for m in model.meshes:
            tex_idx = None if m.diffuse_tex_index is None else tex_base + m.diffuse_tex_index
            positions = (
                tuple(
                    (px - nx * inflate_cm, py - ny * inflate_cm, pz - nz * inflate_cm)
                    for (px, py, pz), (nx, ny, nz) in zip(m.positions_cm, m.normals)
                )
                if inflate_cm > 0.0
                else m.positions_cm
            )
            meshes.append(
                JboyMesh(
                    index=len(meshes),
                    shader=f"{part_name}_{m.shader}",
                    diffuse_tex_index=tex_idx,
                    positions_cm=positions,
                    normals=m.normals,
                    uvs=m.uvs,
                    joints=m.joints,
                    weights=m.weights,
                    triangles=m.triangles,
                )
            )
    return JboyModel(bones=base_bones, meshes=tuple(meshes), textures=tuple(textures))


def build_glb(model: JboyModel, clips: dict[str, YanmClip] | None = None) -> bytes:
    """Serialize a JboyModel (and optional YANM clips) into a valid glTF 2.0 .glb."""
    bin_buf = bytearray()
    views: list[dict[str, int]] = []
    accessors: list[dict[str, object]] = []

    def add_buf(raw: bytes, comp_type: int, acc_type: str, count: int, minmax: bool = False) -> int:
        while len(bin_buf) % 4:
            bin_buf.append(0)
        offset = len(bin_buf)
        bin_buf.extend(raw)
        view_idx = len(views)
        views.append({"buffer": 0, "byteOffset": offset, "byteLength": len(raw)})
        acc: dict[str, object] = {
            "bufferView": view_idx,
            "componentType": comp_type,
            "count": count,
            "type": acc_type,
        }
        if minmax and acc_type == "VEC3" and count > 0:
            vals = list(struct.iter_unpack("<3f", raw))
            acc["min"] = [min(v[i] for v in vals) for i in range(3)]
            acc["max"] = [max(v[i] for v in vals) for i in range(3)]
        acc_idx = len(accessors)
        accessors.append(acc)
        return acc_idx

    nodes: list[dict[str, object]] = []
    world_mats: list[list[float]] = []
    bone_node_by_name: dict[str, int] = {}
    bone_bind_pos_m: list[tuple[float, float, float]] = []
    for b in model.bones:
        pos = (b.pos_cm[0] * CM_TO_METERS, -b.pos_cm[1] * CM_TO_METERS, -b.pos_cm[2] * CM_TO_METERS)
        qx, qy, qz, qw = euler_zyx_to_quat(*b.rot_euler_rad)
        q_godot = (qx, -qy, -qz, qw)
        local_m = _mat4_from_trs(pos, q_godot)
        world_m = _mat4_mul(world_mats[b.parent], local_m) if 0 <= b.parent < len(world_mats) else local_m
        world_mats.append(world_m)
        bone_bind_pos_m.append(pos)
        nodes.append({"name": b.name or f"bone_{b.index}", "translation": list(pos), "rotation": list(q_godot)})
        bone_node_by_name[b.name] = b.index
    if "null" in bone_node_by_name:
        bone_node_by_name["root_A"] = bone_node_by_name["null"]
        bone_node_by_name["root_B"] = bone_node_by_name["null"]
    for b in model.bones:
        if 0 <= b.parent < len(nodes):
            nodes[b.parent].setdefault("children", []).append(b.index)  # type: ignore[union-attr]

    skins: list[dict[str, object]] = []
    if model.bones:
        ibm_bytes = b"".join(struct.pack("<16f", *_mat4_rigid_inv(m)) for m in world_mats)
        ibm_acc = add_buf(ibm_bytes, 5126, "MAT4", len(model.bones))
        skins.append({"joints": list(range(len(model.bones))), "inverseBindMatrices": ibm_acc})

    gltf_meshes: list[dict[str, object]] = []
    mesh_node_indices: list[int] = []
    for m in model.meshes:
        if not m.triangles:
            continue
        pos_b = b"".join(struct.pack("<3f", x * CM_TO_METERS, -y * CM_TO_METERS, -z * CM_TO_METERS) for x, y, z in m.positions_cm)
        nrm_b = b"".join(struct.pack("<3f", -nx, ny, nz) for nx, ny, nz in m.normals)
        uv_b = b"".join(struct.pack("<2f", u, v) for u, v in m.uvs)
        idx_b = struct.pack(f"<{len(m.triangles)}H", *m.triangles)
        attrs: dict[str, int] = {
            "POSITION": add_buf(pos_b, 5126, "VEC3", len(m.positions_cm), minmax=True),
            "NORMAL": add_buf(nrm_b, 5126, "VEC3", len(m.normals)),
            "TEXCOORD_0": add_buf(uv_b, 5126, "VEC2", len(m.uvs)),
        }
        if skins:
            j_b = b"".join(struct.pack("<4H", *j) for j in m.joints)
            w_b = b"".join(struct.pack("<4f", *w) for w in m.weights)
            attrs["JOINTS_0"] = add_buf(j_b, 5123, "VEC4", len(m.joints))
            attrs["WEIGHTS_0"] = add_buf(w_b, 5126, "VEC4", len(m.weights))
        mesh_idx = len(gltf_meshes)
        gltf_meshes.append({"name": f"mesh_{m.index}_{m.shader}", "primitives": [{"attributes": attrs, "indices": add_buf(idx_b, 5123, "SCALAR", len(m.triangles))}]})
        node_idx = len(nodes)
        node: dict[str, object] = {"name": f"Mesh_{m.index}", "mesh": mesh_idx}
        if skins:
            node["skin"] = 0
        nodes.append(node)
        mesh_node_indices.append(node_idx)

    animations: list[dict[str, object]] = []
    for clip_name, clip in (clips or {}).items():
        channels: list[dict[str, object]] = []
        samplers: list[dict[str, object]] = []
        for tr in clip.tracks:
            if not tr.bone_name or tr.bone_name not in bone_node_by_name:
                continue
            target_node = bone_node_by_name[tr.bone_name]
            bx, by, bz = bone_bind_pos_m[target_node]
            if tr.translations:
                t_sec = struct.pack(f"<{len(tr.translations)}f", *(k.frame / 60.0 for k in tr.translations))
                v_raw = b"".join(
                    struct.pack("<3f", bx + k.pos_godot_m()[0], by + k.pos_godot_m()[1], bz + k.pos_godot_m()[2])
                    for k in tr.translations
                )
                s_idx = len(samplers)
                samplers.append({"input": add_buf(t_sec, 5126, "SCALAR", len(tr.translations)), "output": add_buf(v_raw, 5126, "VEC3", len(tr.translations))})
                channels.append({"sampler": s_idx, "target": {"node": target_node, "path": "translation"}})
            if tr.rotations:
                t_sec = struct.pack(f"<{len(tr.rotations)}f", *(k.frame / 60.0 for k in tr.rotations))
                q_raw = b"".join(struct.pack("<4f", *k.quat_godot_xyzw()) for k in tr.rotations)
                s_idx = len(samplers)
                samplers.append({"input": add_buf(t_sec, 5126, "SCALAR", len(tr.rotations)), "output": add_buf(q_raw, 5126, "VEC4", len(tr.rotations))})
                channels.append({"sampler": s_idx, "target": {"node": target_node, "path": "rotation"}})
        if channels:
            animations.append({"name": clip_name, "channels": channels, "samplers": samplers})

    roots = [b.index for b in model.bones if b.parent < 0] + mesh_node_indices
    doc: dict[str, object] = {
        "asset": {"version": "2.0", "generator": "bjj-decomp tools.jboy_to_glb"},
        "scene": 0,
        "scenes": [{"nodes": roots}],
        "nodes": nodes,
        "meshes": gltf_meshes,
        "buffers": [{"byteLength": len(bin_buf)}],
        "bufferViews": views,
        "accessors": accessors,
    }
    if skins:
        doc["skins"] = skins
    if animations:
        doc["animations"] = animations
    return _pack_glb(doc, bytes(bin_buf))


def _pack_glb(doc: dict[str, object], bin_data: bytes) -> bytes:
    json_bytes = json.dumps(doc, separators=(",", ":")).encode("utf-8")
    while len(json_bytes) % 4:
        json_bytes += b" "
    while len(bin_data) % 4:
        bin_data += b"\x00"
    total = 12 + 8 + len(json_bytes) + 8 + len(bin_data)
    return (
        struct.pack("<3I", GLB_MAGIC, 2, total)
        + struct.pack("<2I", len(json_bytes), 0x4E4F534A)
        + json_bytes
        + struct.pack("<2I", len(bin_data), 0x004E4942)
        + bin_data
    )


def main(input_path: Path, output_path: Path) -> None:
    model = parse_jboy(input_path.read_bytes())
    glb = build_glb(model)
    output_path.write_bytes(glb)
    print(f"Exported {len(model.meshes)} meshes, {len(model.bones)} bones ({len(glb)} B) -> {output_path}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: python3 -m tools.jboy_to_glb <input.ymx> <output.glb>")
    main(Path(sys.argv[1]), Path(sys.argv[2]))
