"""Export the original belt ceremony scenes (DAT/pms/pb/36NN_00.ypc.yz).

A scene is a YZLI blob with a table of nodes (0x30 B each, from 0x3c): camera,
casts and the belt, each with its own YANM. This writes, per scene, the body
clips of the winner (cast 1), the referee (cast 2) and the presenter (cast 12)
as a Godot AnimationLibrary, and a JSON with the camera and the belt.
Layout and cast roles: analysis/motion_assets/belt_ceremony_probe/README.md.

Example: python3 -m tools.export_belt_scene 3673 --output-dir godot/assets/belt_ceremony
"""

from __future__ import annotations

import argparse
import dataclasses
import json
import struct
import zlib
from pathlib import Path

from tools.export_camera_shots import LENS_HASHES, POSITION_HASHES, TARGET_HASHES
from tools.export_paired_motion_library import _build_library, _fighter_model
from tools.export_submission_finish_assets import native_tracks
from tools.yanm_decoder import RotationKey, TranslationKey, YanmClip, YanmTrack, decode_yanm, euler_zyx_to_quat
from tools.ycx_reader import bone_hash

NODE_TABLE = 0x3C
NODE_BYTES = 0x30
POINTER_BASE = 0x28
CAST_ROLES = {"cast(1)": "WINNER", "cast(2)": "REFEREE", "cast(12)": "PRESENTER"}
BELT_NODE = "OBJ(1020)"
BELT_BONES = ("root", "championbelt", *(f"{side}_belt_{i:02d}" for side in "lr" for i in range(4)))
WORN_PACK = "DAT/caf/belt.pac"
WORN_SHAPE_BYTES = 0x2E0
WORN_BONES_AT = 0x2C
WORN_BONE_BYTES = 0x44
# A bone whose position keys stay this close to its bind keeps the bind (cm).
STILL_CM = 0.05


@dataclasses.dataclass(frozen=True)
class SceneNode:
    name: str
    parent: int
    bone: str
    body: YanmClip | None
    placement: YanmClip | None


def read_scene(blob: bytes) -> list[SceneNode]:
    """Nodes of an inflated scene. Example: read_scene(raw)[9].name == "OBJ(1020)"."""
    count = struct.unpack_from(">H", blob, 0x24)[0]
    nodes: list[SceneNode] = []
    for index in range(count):
        at = NODE_TABLE + index * NODE_BYTES
        name = blob[at : at + 16].split(b"\0")[0].decode("ascii")
        words = struct.unpack_from(">8I", blob, at + 0x10)
        parent = words[2] >> 16
        bone = blob[words[3] + 0x20 :].split(b"\0")[0].decode("ascii") if words[3] else ""
        nodes.append(SceneNode(name, parent, bone, _clip_at(blob, words[4]), _clip_at(blob, words[6])))
    return nodes


def _clip_at(blob: bytes, pointer: int) -> YanmClip | None:
    at = pointer + POINTER_BASE
    if pointer == 0 or blob[at : at + 4] != b"YANM":
        return None
    size = struct.unpack_from(">I", blob, at + 4)[0]
    return decode_yanm(blob[at + 8 : at + 8 + size])


def with_positions(clip: YanmClip) -> YanmClip:
    """Scene bodies carry positions as 0x0100 vectors: use them where the bone moves."""
    tracks = tuple(
        dataclasses.replace(t, translations=t.vectors) if _moves(t) else t for t in clip.tracks
    )
    return dataclasses.replace(clip, tracks=tracks)


def _moves(track: YanmTrack) -> bool:
    return not track.translations and any(
        abs(v) > STILL_CM for key in track.vectors for v in key.pos_cm
    )


def vector_rows(track: YanmTrack | None) -> list[list[float]]:
    """[frame, x, y, z] in Godot metres."""
    return [[k.frame, *(round(v, 4) for v in k.pos_godot_m())] for k in track.vectors] if track else []


def rotation_rows(track: YanmTrack | None) -> list[list[float]]:
    """[frame, x, y, z, w] in Godot axes."""
    return [[k.frame, *(round(v, 5) for v in k.quat_godot_xyzw())] for k in track.rotations] if track else []


def _by_hash(clip: YanmClip | None, hashes: tuple[int, ...]) -> YanmTrack | None:
    return next((t for t in clip.tracks if t.bone_hash in hashes), None) if clip else None


def camera_of(node: SceneNode) -> dict[str, object]:
    lens = _by_hash(node.body, LENS_HASHES)
    return {
        "position": vector_rows(_by_hash(node.placement, POSITION_HASHES)),
        "target": vector_rows(_by_hash(node.body, TARGET_HASHES)),
        "lens": [[k.frame, round(k.pos_cm[2], 4)] for k in lens.vectors] if lens else [],
    }


def belt_of(node: SceneNode, nodes: list[SceneNode]) -> dict[str, object]:
    holder = nodes[node.parent].name if node.parent < len(nodes) else ""
    placement = node.placement.tracks[0] if node.placement else None
    names = {bone_hash(name): name for name in BELT_BONES}
    return {
        "holder": CAST_ROLES.get(holder, ""),
        "bone": node.bone if holder in CAST_ROLES else "",
        "position": vector_rows(placement),
        "rotation": rotation_rows(placement),
        "bones": [
            {"bone": names[t.bone_hash], "rotation": rotation_rows(t)}
            for t in (node.body.tracks if node.body else ()) if t.bone_hash in names
        ],
    }


def export_scene(scene: str, blob: bytes, model) -> tuple[list[dict[str, object]], dict[str, object]]:
    """Body clips and the camera and belt of one scene; blob is the inflated payload."""
    nodes = read_scene(blob)
    clips: list[dict[str, object]] = []
    summary: dict[str, object] = {"scene": scene}
    for node in nodes:
        if node.name in CAST_ROLES and node.body:
            clip = with_positions(node.body)
            summary["frames"] = clip.duration_frames
            clips.append({
                "name": f"PB{scene}_{CAST_ROLES[node.name]}",
                "length": clip.duration_frames / 60,
                "tracks": native_tracks(model, clip),
            })
        elif node.name.startswith("Camera"):
            summary["camera"] = camera_of(node)
        elif node.name == BELT_NODE:
            summary["belt"] = belt_of(node, nodes)
    return clips, summary


def worn_shape(blob: bytes) -> dict[str, list[float]]:
    """One belt shape of caf/belt.pac: per bone [x, y, z, qx, qy, qz, qw], Godot metres, local to its parent.

    A shape is `DUMY` + `POF0` with a count at 0x24 and 0x44 B per bone: name (32 B),
    position in cm, euler radians (decoded like the YANM eulers) and scale.
    Example: worn_shape(body00)["l_belt_01"][:3] -> [0.1344, 0.0, 0.0]
    """
    count = struct.unpack_from(">I", blob, 0x24)[0]
    bones: dict[str, list[float]] = {}
    for index in range(count):
        at = WORN_BONES_AT + index * WORN_BONE_BYTES
        name = blob[at : at + 32].split(b"\0")[0].decode("ascii")
        values = struct.unpack_from(">6f", blob, at + 32)
        position = TranslationKey(0, values[:3]).pos_godot_m()
        turn = RotationKey(0, euler_zyx_to_quat(*values[3:])).quat_godot_xyzw()
        bones[name] = [round(v, 5) for v in (*position, *turn)]
    return bones


def worn_shapes(pack: bytes) -> dict[str, dict[str, list[float]]]:
    """Every shape of caf/belt.pac by entry name (`body00`..`shirt03`)."""
    count = struct.unpack_from(">I", pack, 0)[0]
    shapes: dict[str, dict[str, list[float]]] = {}
    for index in range(count):
        at = 0x10 + index * 0x20
        offset = struct.unpack_from(">I", pack, at + 24)[0]
        name = pack[at : at + 16].split(b"\0")[0].decode("ascii")
        shapes[name] = worn_shape(pack[offset : offset + WORN_SHAPE_BYTES])
    return shapes


def read_disc_file(inventory: dict[str, object], path: str) -> bytes:
    entry = next((e for e in inventory["entries"] if e["path"] == path), None)
    if entry is None:
        raise ValueError(f"disc file {path!r}; expected an entry of analysis/xdvdfs_inventory.json")
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        return stream.read(entry["size"])


def read_disc_scene(inventory: dict[str, object], scene: str) -> bytes:
    path = f"DAT/pms/pb/{scene}_00.ypc.yz"
    entry = next((e for e in inventory["entries"] if e["path"] == path), None)
    if entry is None:
        raise ValueError(f"scene {scene!r}; expected a disc file {path}")
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        return zlib.decompress(stream.read(entry["size"])[16:])


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scenes", nargs="+")
    parser.add_argument("--output-dir", type=Path, default=Path("godot/assets/belt_ceremony"))
    args = parser.parse_args()
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    model = _fighter_model()
    clips: list[dict[str, object]] = []
    scenes: list[dict[str, object]] = []
    for scene in args.scenes:
        bodies, summary = export_scene(scene, read_disc_scene(inventory, scene), model)
        clips.extend(bodies)
        scenes.append(summary)
    args.output_dir.mkdir(parents=True, exist_ok=True)
    _build_library({"clips": clips}, args.output_dir / "belt_ceremony.res")
    (args.output_dir / "belt_ceremony.json").write_text(json.dumps({
        "source": "DAT/pms/pb/36NN_00.ypc.yz",
        "space": "scene space, Godot metres (x, -y, -z of the original cm), 60 frames per second",
        "scenes": scenes,
        "worn": worn_shapes(read_disc_file(inventory, WORN_PACK)),
    }) + "\n")
    print(json.dumps({"scenes": len(scenes), "clips": [c["name"] for c in clips]}))


if __name__ == "__main__":
    main()
