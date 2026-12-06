"""Export named original paired A/B motions as a separate Godot AnimationLibrary.

The fighter GLB is not re-exported; the game installs the library on both rigs.
Clip leaves are resolved through analysis/motion_assets/motion_leaves.json, and
YATR events travel in the manifest so AnimationCycle keeps native loop windows.

python3 -m tools.export_paired_motion_library leg_locks
python3 -m tools.export_paired_motion_library guard_pull
python3 -m tools.export_paired_motion_library guard_attacks
python3 -m tools.export_paired_motion_library single_leg
python3 -m tools.export_paired_motion_library referee --output-dir godot/assets/referee
python3 -m tools.export_paired_motion_library ceremony
python3 -m tools.export_paired_motion_library standing_entries
python3 -m tools.export_paired_motion_library original_graph   # after tools.original_commands
python3 -m tools.export_paired_motion_library position_hold
"""

from __future__ import annotations

import argparse
import re
import hashlib
import json
import os
import subprocess
import tempfile
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.export_submission_finish_assets import native_tracks
from tools.jboy_to_glb import JboyModel, parse_jboy
from tools.yanm_chunks import parse_yatr, split_chunks
from tools.yanm_decoder import decode_yanm
from tools.ycx_reader import extract_pac_entry

# Technique graph (analysis/motion_assets/technique_graph.json), 24/11/2026:
# HA25x GROUND_OPENGUARD -> S00/S13/S14/S15; 59000 NEUTRAL -> S27 inside heel
# hook (both start standing; DB25x/59001 start with a fighter already down).
# L{A,P,Q,R}000 hold idle, 020 tapout, 040 release, 060 chain to sibling lock;
# KJ020 tapout, KJ030 escape, KJ060 chain to kneebar (KJ000 is in the GLB).
# 13131: CLINCH_BACK -> SUBMIT_LINEAR_HOLD_KNEEBAR (inverts_role), the third
# original leg lock entry from a clinch (operator 30/11/2026).
LEG_LOCK_CLIPS: tuple[str, ...] = (
    "HA250_00", "HA253_00", "HA254_00", "HA255_00", "13131_00",
    "59000_00", "KJ020_00", "KJ030_00", "KJ060_00",
    "LA000_00", "LA020_00", "LA040_00", "LA060_00",
    "LP000_00", "LP020_00", "LP040_00", "LP060_00",
    "LQ000_00", "LQ020_00", "LQ040_00", "LQ060_00",
    "LR000_00", "LR020_00", "LR040_00", "LR060_00",
)
# Clinch -> GROUND_OPENGUARDCLINCH with inverts_role=True: A pulls guard.
GUARD_PULL_CLIPS: tuple[str, ...] = (
    "10302_00", "11604_00", "12105_00", "14100_00",
    "HB226_00", "HB227_00", "HB260_00", "HB261_00", "HB262_00",
    "LF020_00", "LK000_00", "LK020_00", "LS000_00", "LS020_00",
)
# Armbar from guard (S: ARMBAR_FROM_B, family LH): flying armbar CB800 is in the
# GLB (CB810 has identical sampled poses, 24/11/2026, so it is skipped); HA26x bottom attacks from open guard; L?040 release to
# open guard (inverts role; LS040 is not in the technique graph); LH060/LF060/LS060 chain armbar <-> triangle/omoplata.
GUARD_ATTACK_CLIPS: tuple[str, ...] = (
    # LH000 replaces the GLB copy: its 0x0004 rotation channel was not decoded
    # when the GLB was built (bones fell back to rest pose: "T-pose", 24/11/2026).
    "LH000_00", "HA260_00", "HA261_00", "HA262_00", "HA264_00",
    "LH020_00", "LH040_00", "LH060_00", "LF040_00", "LF060_00",
    "LK040_00", "LS060_00",
)
# Single leg (original only at the cage, CLINCH_SINGLELEG_CAGE) adapted to open
# mat, plus body lock (CLINCH_BODYLOCK). Pose fits measured 24/11/2026: EL010 is
# a self-matching loop; EL700 ends 0.09 m from AA000; 63100 -> HB000 0.07 m;
# 63102/14101/14230 end on side control/turtle (63102 mirrored); EL402 ends
# 0.16 m from CG010 (original destination: double underhooks at the cage);
# CD501 -> CG010 and CG501 -> HA000 exact.
SINGLE_LEG_CLIPS: tuple[str, ...] = (
    "EL000_00", "EL010_00", "EL402_00", "EL700_00", "63100_00", "63102_00",
    "CG010_00", "CD501_00", "14101_00", "14230_00", "CG501_00",
)
# Referee (referee.mpc, single track A, all in place: the code moves him).
# sys/acms (via sys/acno 500000+): JA000 REF_NEUTRAL idle, JA020 REF_WATCH,
# JA050_00..07 REF_WALK cycles in 8 directions (YATR 0/1 loop window 0..50);
# direction order assumed equal to the fighters' AK100 (_00 front, _02 -X,
# _04 back, _06 +X; AGENTS.md), pending visual check.
# Gestures (recorte referee_gesture_probe, 0x82e952c0/0x82e93fb8/0x82e94378):
# JA400 bout start (phase 6); JA404/JA412 stoppage standing/from the crouch
# then JA410/JA411; JA416/JA418 for S26; JA417 stoppage at the chosen spot
# (every S code); JA408/JA409 winner announcement (phase 10, by side).
REFEREE_CLIPS: tuple[str, ...] = (
    "JA000_00", "JA020_00",
    "JA050_00", "JA050_01", "JA050_02", "JA050_03",
    "JA050_04", "JA050_05", "JA050_06", "JA050_07",
    "JA400_00", "JA404_00", "JA408_00", "JA409_00", "JA410_00",
    "JA411_00", "JA412_00", "JA416_00", "JA417_00", "JA418_00",
    # Announcement family (0x82e94378, juiz+0x76a8 1..5): JA406/JA407/JA413
    # and the rest of JA4xx, exported 30/11/2026 to find the hold of both
    # fighters' wrists before the raise (operator's screenshot of the original).
    "JA401_00", "JA402_00", "JA403_00", "JA405_00", "JA406_00", "JA407_00",
    "JA407_01", "JA413_00", "JA414_00", "JA415_00",
)
# Post-bout ceremony (common_9.mpc J/B, single track A; sys/acno 900-919):
# acms 104 = JB000/JB001 standing settle (guard -> hands down), JB05x and JB15x
# celebrations (arms raised, some walk up to 3 m back); acms 105 = JB10x walks
# (JB101 steps 1.55 m back = return to the corner). Rendered 27/11/2026.
CEREMONY_CLIPS: tuple[str, ...] = (
    "JB000_00", "JB001_00",
    "JB050_00", "JB050_01", "JB051_00", "JB052_00", "JB053_00", "JB054_00", "JB055_00", "JB056_00",
    "JB100_00", "JB101_00", "JB102_00", "JB102_01", "JB103_00",
    "JB150_00", "JB151_00", "JB153_00", "JB154_00", "JB155_00",
)
# Standing walk (navigation.mpc A/K100, single track A; sys/acno 1012-1019 =
# WALK state, eight directions, YATR 0/1 loop window 0..45). The original picks
# the two neighbouring directions from the stick angle and blends them
# (0x82d7b590, 0x82d7ab48, 0x82e47bf8; AGENTS.md).
NAVIGATION_CLIPS: tuple[str, ...] = (
    "AK100_00", "AK100_01", "AK100_02", "AK100_03",
    "AK100_04", "AK100_05", "AK100_06", "AK100_07",
)
# Standing entries (move.mpc, single track A): the solo half the original plays
# before the paired clip takes over. 40000_00 is the standing shot (level change
# and penetration step; pelvis 0.63 m ahead with the head at 0.95 m on frame 22,
# measured 03/12/2026), 59000_10 the dive of the Imanari roll (frame 20 equals
# frame 0 of the paired 59000_00, 0.52 m further on).
STANDING_ENTRY_CLIPS: tuple[str, ...] = ("40000_00", "59000_10")
# Standing takedowns never exported before (03/12/2026, measured on the rig).
# FC (move.mpc, sys/acno 11000-11021, absent from wdat): the open-mat double leg.
# 0x82e47318 queues action 0x2b02 (11010 = FC010) once the shot 40000 lands and
# 0x82c8ad30 tabulates its outcomes (FC010-012, FC030/031, FC300/301, FD002/003).
# FC000 penetration and drive (defender in his AA000 stance on frame 0), FC010
# dump -> closed guard, FC011 -> half guard, FC012/013 -> side control, FC030
# defender sprawls -> front headlock, FC300/301 direct double -> half guard;
# the attacker's hands close to 0.14-0.17 m from the defender's knees.
# FD002 duck under -> CLINCH_BACK. Clinch throws: 12112/12103 hip throws,
# 12113 outside reap, 12111 sacrifice throw (12110 trip -> half guard and
# 10601, the collar-tie reap, already ship in the fighter GLB),
# 13100-13102 from the back (suplex, lift and turn, valley drop), 13130/13132
# and 11700-11702 thrown by track B (inverts_role).
STANDING_THROW_CLIPS: tuple[str, ...] = (
    "FC000_00", "FC010_00", "FC011_00", "FC012_00", "FC013_00", "FC030_00",
    "FC300_00", "FC301_00", "FD002_00",
    "12103_00", "12111_00", "12112_00", "12113_00",
    "13100_00", "13101_00", "13102_00", "13130_00", "13132_00",
    "11700_00", "11701_00", "11702_00",
)
# Walking while tied up (04/12/2026): every clinch family has eight paired
# stepping clips that start and end in its grip pose. Measured on CB: 020 the
# A fighter drives forward (pair travels 1.42 m in 74 frames), 022 he backs up,
# 021 / 023 he circles to his left / right around B; 030-033 are the same four
# driven by B. Families: CA double collar tie, CB single collar tie, CD double
# underhooks, CE over-under, CG body lock, CH back.
CLINCH_WALK_CLIPS: tuple[str, ...] = tuple(
    f"C{family}{number}_00"
    for family in "ABDEGH"
    for number in ("020", "021", "022", "023", "030", "031", "032", "033")
)
# Holding the position (R2 held on the ground, PositionHold). Captured on
# the running original (hold1, 06/12/2026, operator holding R2; clip_match):
# the holder plays a clip of his own while the partner stays in the idle,
# 02 entering, 00 looping, 01 leaving. Seen: HB065 under the guard clinch,
# HE065 under the half guard clinch, HG080 under side control, HG070 on top
# of it. The same families exist per position: X070 on top / X080 underneath
# in A, D, G, J; X060 on top / X065 underneath in the clinch positions B, E, K.
POSITION_HOLD_CLIPS: tuple[str, ...] = tuple(
    f"H{family}{number}_00"
    for family, numbers in (("A", "070080"), ("D", "070080"), ("G", "070080"), ("J", "070080"),
                            ("B", "060065"), ("E", "060065"), ("K", "060065"))
    for number in (numbers[:3], numbers[3:])
)
# Presets whose leaves have only track A (the root-motion footwork experiment
# of 24/11/2026 was replaced by procedural stance steps).
SOLO_PRESETS: frozenset[str] = frozenset({"referee", "ceremony", "navigation", "standing_entries", "position_hold"})
PRESETS: dict[str, tuple[str, ...]] = {
    "double_leg": ("61200_00",),
    "single_leg": SINGLE_LEG_CLIPS,
    "leg_locks": LEG_LOCK_CLIPS,
    "guard_pull": GUARD_PULL_CLIPS,
    "guard_attacks": GUARD_ATTACK_CLIPS,
    "referee": REFEREE_CLIPS,
    "ceremony": CEREMONY_CLIPS,
    "navigation": NAVIGATION_CLIPS,
    "standing_entries": STANDING_ENTRY_CLIPS,
    "standing_throws": STANDING_THROW_CLIPS,
    "clinch_walk": CLINCH_WALK_CLIPS,
    "position_hold": POSITION_HOLD_CLIPS,
}


COMMANDS = Path("godot/assets/original_commands.json")
GLB_EVENTS = Path("godot/assets/fighters/001/yatr_events.json")


def missing_command_clips(commands: dict[str, object], present: set[str]) -> tuple[str, ...]:
    """Variants referenced by original_commands.json whose "_A" clip is not shipped yet."""
    variants = {str(c["motion"]) for c in commands["commands"]}
    for state in commands.get("states", {}).values():
        variants |= {str(state[k]) for k in ("idle", "finish") if state.get(k)}
    return tuple(sorted(v for v in variants if f"{v}_A" not in present))


CURATED_ROUTES = Path("godot/arena/grappling_routes.gd")
ROUTES_JSON = Path("godot/assets/original_routes.json")
DEFENSE_VARIANTS = ("01", "02")  # paired block / active reversal (0x82dc9680, 0x82e62378)


def defense_variants(routes: dict[str, object], curated_source: str, leaf_paths: set[str]) -> tuple[str, ...]:
    """X_01 / X_02 of every playable transition clip X_00 with both roles as leaves.

    defense_variants({"routes": [{"clip": "HA200_00", "kind": "T", "playable": True}]}, "", paths)
    -> ("HA200_01", "HA200_02") when H/A200/01A, 01B, 02A and 02B are leaves.
    """
    clips = {str(r["clip"]) for r in routes["routes"] if r["kind"] in ("T", "U") and r["playable"]}
    clips |= set(re.findall(r'"clip": "([0-9A-Z]{5}_00)"', curated_source))
    out = []
    for clip in sorted(clips):
        for number in DEFENSE_VARIANTS:
            leaf = f"{clip[0]}/{clip[1:5]}/{number}"
            if clip.endswith("_00") and {leaf + "A", leaf + "B"} <= leaf_paths:
                out.append(f"{clip[:5]}_{number}")
    return tuple(out)


def _shipped_clips(output_dir: Path, preset: str) -> set[str]:
    present = set(json.loads(GLB_EVENTS.read_text()))
    for manifest in output_dir.glob("*.json"):
        if manifest.stem != preset:
            present |= set(json.loads(manifest.read_text()).get("events", {}))
    return present


@dataclass(frozen=True)
class LeafRef:
    mpc: str
    path: str
    offset: int
    size: int


def variant_of(path: str) -> str:
    """Map an MPC leaf to its variant name; "H/A250/00A" -> "HA250_00"."""
    parts = path.split("/")
    if len(parts) != 3 or len(parts[2]) != 3:
        raise ValueError(f"motion leaf {path!r}; expected 'X/NNNN/VVR'")
    return f"{parts[0]}{parts[1]}_{parts[2][:2]}"


def index_leaves(leaves_by_mpc: dict[str, object]) -> dict[str, LeafRef]:
    """Index paired leaves by clip name such as "HA250_00_A"."""
    index: dict[str, LeafRef] = {}
    for mpc, rows in leaves_by_mpc.items():
        if not isinstance(rows, list):
            continue
        for row in rows:
            path = str(row["path"])
            if len(path.split("/")) != 3 or path[-1] not in "AB":
                continue
            ref = LeafRef(mpc, path, int(row["offset"]), int(row["size"]))
            index.setdefault(f"{variant_of(path)}_{path[-1]}", ref)
    return index


def export_clips(
    variants: tuple[str, ...], index: dict[str, LeafRef], read_mpc: object, model: JboyModel,
    roles: tuple[str, ...] = ("A", "B"),
) -> dict[str, object]:
    """Decode every role of every variant; read_mpc(name) returns the MPC bytes."""
    clips: list[dict[str, object]] = []
    for variant in variants:
        for role in roles:
            name = f"{variant}_{role}"
            if name not in index:
                raise ValueError(f"clip {name}; expected a paired leaf in motion_leaves.json")
            ref = index[name]
            raw = read_mpc(ref.mpc)[ref.offset : ref.offset + ref.size]
            chunks = split_chunks(raw)
            clip = decode_yanm(chunks["YANM"])
            clips.append({
                "name": name,
                "mpc": ref.mpc,
                "leaf": ref.path,
                "sha256": hashlib.sha256(raw).hexdigest(),
                "length": clip.duration_frames / 60,
                "events": [asdict(e) for e in parse_yatr(chunks["YATR"])] if "YATR" in chunks else [],
                "tracks": native_tracks(model, clip),
            })
    return {"clips": clips}


def _fighter_model() -> JboyModel:
    inventory = json.loads(Path("analysis/xdvdfs_inventory.json").read_text())
    entry = next(e for e in inventory["entries"] if e["path"] == "DAT/chara/001/001.pac")
    with Path(inventory["source"]).open("rb") as stream:
        stream.seek(entry["iso_offset"])
        pac = stream.read(entry["size"])
    return parse_jboy(extract_pac_entry(pac, "001.ymx"))


def _build_library(motion: dict[str, object], output: Path) -> None:
    with tempfile.TemporaryDirectory(prefix="bjj-paired-") as folder:
        source = Path(folder) / "motion.json"
        source.write_text(json.dumps(motion))
        env = {**os.environ, "XDG_DATA_HOME": folder, "XDG_CONFIG_HOME": folder, "XDG_CACHE_HOME": folder}
        subprocess.run(
            ["godot", "--headless", "--path", "godot", "-s", "tools/build_submission_finish_library.gd",
             "--", str(source), str(output.resolve())],
            check=True,
            env=env,
        )


def manifest_of(motion: dict[str, object], preset: str) -> dict[str, object]:
    """Keep provenance and YATR events; drop bulky track samples."""
    clips = [{k: v for k, v in clip.items() if k != "tracks"} for clip in motion["clips"]]
    return {
        "preset": preset,
        "source": "extracted/DAT/motion/*.mpc via analysis/motion_assets/motion_leaves.json",
        "clips": clips,
        "events": {clip["name"]: clip["events"] for clip in clips},
        "original_artwork_modified": False,
        "visual_validation": "pending human operator",
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("preset", choices=sorted(PRESETS) + ["original_graph", "transition_defense"])
    parser.add_argument("--output-dir", type=Path, default=Path("godot/assets/motion_extra"))
    args = parser.parse_args()
    leaves = json.loads(Path("analysis/motion_assets/motion_leaves.json").read_text())
    cache: dict[str, bytes] = {}

    def read_mpc(name: str) -> bytes:
        if name not in cache:
            cache[name] = (Path("extracted/DAT/motion") / name).read_bytes()
        return cache[name]

    if args.preset == "transition_defense":
        leaf_paths = {str(r["path"]) for rows in leaves.values() if isinstance(rows, list) for r in rows}
        variants = defense_variants(json.loads(ROUTES_JSON.read_text()), CURATED_ROUTES.read_text(), leaf_paths)
    else:
        variants = PRESETS.get(args.preset) or missing_command_clips(
            json.loads(COMMANDS.read_text()), _shipped_clips(args.output_dir, args.preset))
    roles = ("A",) if args.preset in SOLO_PRESETS else ("A", "B")
    motion = export_clips(variants, index_leaves(leaves), read_mpc, _fighter_model(), roles)
    output = args.output_dir / f"{args.preset}.res"
    output.parent.mkdir(parents=True, exist_ok=True)
    _build_library(motion, output)
    manifest = manifest_of(motion, args.preset)
    output.with_suffix(".json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(json.dumps({"output": str(output), "clips": len(manifest["clips"])}))


if __name__ == "__main__":
    main()
