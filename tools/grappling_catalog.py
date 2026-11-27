"""Export a pure no-gi BJJ / grappling catalog and PS5 DualSense input map.

Strictly excludes striking (wdat kind 1 and any *_STRIKE* states).
Sources verified via REA/Ghidra Xenon (docs/grappling.md):
- wdat(kind=2)+0x60 >> 25 (signed 7-bit): transition defense/reversal window
  in frames at 60 fps (0x82dcf808); -1 means fallback to YATR 0.
- wdat(kind=2)+0x28: max-stamina drain ratios (bits 9..15 for clinch/sub,
  bits 0..6 for ground/posture; scaled by 0.01; 0x82db7ef0, 0x82dc7138).
- 0x821504e8..0x82150bcc (147-entry controller map), 0x82d83ad0, 0x82e62108:
  grappling command IDs (1000..1129, 2000) mapped to PS5 DualSense inputs.

Example:
    python3 -m tools.grappling_catalog analysis/motion_assets/grappling_catalog.json
"""

from __future__ import annotations

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.state_names import base_state

STRIKE_TOKENS = ("STRIKE", "PIYORI", "DAMAGE")
BUFFER_TOLERANCE_FRAMES = 20
OCTAGON_STICK_DEADZONE = 0.7


class GrapplingCatalogError(ValueError):
    """Raised when input records violate expected wdat/graph formats."""


@dataclass(frozen=True)
class GrapplingTechnique:
    technique_key: int
    motion: str
    variant: str | None
    start_state_id: int
    start_state: str
    end_state_id: int | None
    end_state: str | None
    category: str
    inverts_role: bool
    reversal_window_frames: int | None
    max_stamina_drain_clinch: float
    max_stamina_drain_ground: float


@dataclass(frozen=True)
class DualSenseBinding:
    cmd_id: int
    action: str
    dualsense_input: str
    context: str
    notes: str = ""


def decode_reversal_window(raw: bytes) -> int | None:
    """Decode signed 7-bit reversal window from wdat(kind=2)+0x60 >> 25.

    Example: decode_reversal_window(raw_104b) -> 18 (frames) or None if -1.
    """
    if len(raw) < 0x64:
        raise GrapplingCatalogError(f"wdat kind-2 length {len(raw)}; expected >= 100 bytes")
    word = struct.unpack_from(">I", raw, 0x60)[0]
    signed = (word >> 25) - 128 if (word >> 25) >= 64 else (word >> 25)
    return None if signed < 0 else signed


def decode_stamina_drain_rates(raw: bytes) -> tuple[float, float]:
    """Return (clinch_sub_rate, ground_rate) from wdat(kind=2)+0x28.

    Example: decode_stamina_drain_rates(raw_104b) -> (0.25, 0.15).
    """
    if len(raw) < 0x2C:
        raise GrapplingCatalogError(f"wdat kind-2 length {len(raw)}; expected >= 44 bytes")
    word = struct.unpack_from(">I", raw, 0x28)[0]
    clinch_rate = round(((word >> 9) & 0x7F) * 0.01, 4)
    ground_rate = round((word & 0x7F) * 0.01, 4)
    return clinch_rate, ground_rate


def is_striking_state(name: str | None) -> bool:
    """Return True if a state name belongs to striking/knockdown damage."""
    if not name:
        return False
    upper = name.upper()
    return any(token in upper for token in STRIKE_TOKENS)


def classify_grappling_edge(start_name: str, end_name: str | None) -> str | None:
    """Classify a pure grappling transition; return None for non-grappling edges."""
    if is_striking_state(start_name) or is_striking_state(end_name):
        return None
    s_base = base_state(start_name)
    e_base = base_state(end_name) if end_name else ""
    if "SUBMIT_LINEAR" in s_base or "SUBMIT_LINEAR" in e_base:
        return "submission_linear"
    if "SUBMIT_ISOLATION" in s_base or "SUBMIT_ISOLATION" in e_base:
        return "submission_isolation"
    if "GROUND" in s_base:
        return _classify_from_ground(s_base, e_base)
    if "CLINCH" in s_base:
        return _classify_from_clinch(e_base)
    if s_base in ("NEUTRAL", "WALK", "STEP", "SPRAWL", "CAGE_STAND", "CAGE_STAND_STOP"):
        return _classify_from_stand(e_base)
    return None


def _classify_from_ground(s_base: str, e_base: str) -> str:
    if not e_base:
        return "ground_transition"
    if e_base in ("NEUTRAL", "CAGE_STAND", "CAGE_STAND_STOP"):
        return "escape"
    if "GROUND" in e_base and ("CLINCH" in s_base) != ("CLINCH" in e_base):
        return "posture_change"
    return "ground_transition"


def _classify_from_clinch(e_base: str) -> str:
    if "GROUND" in e_base:
        return "takedown"
    if e_base in ("NEUTRAL", "CAGE_STAND", "CAGE_STAND_STOP"):
        return "clinch_break"
    return "clinch_shift"


def _classify_from_stand(e_base: str) -> str | None:
    if "CLINCH" in e_base:
        return "stand_to_clinch"
    if "GROUND" in e_base or "SPRAWL" in e_base:
        return "takedown"
    return None


def build_dualsense_map() -> list[DualSenseBinding]:
    """Return the pure-grappling PS5 DualSense command map (0x821504e8, 0x82d83ad0)."""
    return [
        DualSenseBinding(1000, "submission_attempt", "R3 (Click Right Stick)", "ground/clinch"),
        DualSenseBinding(2000, "standup_or_escape", "L3 (Click Left Stick)", "ground"),
        DualSenseBinding(1003, "grapple_flick_left", "RS Flick Left", "defense/clinch/ground", "Mirrors 1003<->1004"),
        DualSenseBinding(1004, "grapple_flick_right", "RS Flick Right", "defense/clinch/ground", "Mirrors 1003<->1004"),
        DualSenseBinding(1006, "grapple_flick_down_right", "RS Flick Down-Right", "defense/clinch/ground", "Mirrors 1006<->1008"),
        DualSenseBinding(1008, "grapple_flick_down_left", "RS Flick Down-Left", "defense/clinch/ground", "Mirrors 1006<->1008"),
        DualSenseBinding(1013, "major_flick_left", "L1 + RS Flick Left", "clinch/ground/sub_iso", "L1 adds +10 modifier"),
        DualSenseBinding(1014, "major_flick_right", "L1 + RS Flick Right", "clinch/ground/sub_iso", "L1 adds +10 modifier"),
        DualSenseBinding(1023, "takedown_or_shoot", "L2 + RS Flick Left/Forward", "stand/clinch", "L2 adds +20 modifier"),
        DualSenseBinding(1024, "takedown_or_shoot_alt", "L2 + RS Flick Right/Forward", "stand/clinch", "L2 adds +20 modifier"),
        DualSenseBinding(1060, "minor_transition_arc_0", "RS Quarter-Circle (Minor)", "clinch/ground", "1060..1067 arcs"),
        DualSenseBinding(1070, "major_transition_arc_0", "L1 + RS Quarter-Circle (Major)", "clinch/ground", "1070..1077 (+10 L1)"),
        DualSenseBinding(1080, "takedown_arc", "L2 + RS Quarter-Circle", "stand/clinch", "1080..1087 (+20 L2)"),
    ]


def parse_technique_key(value: object) -> int:
    """Parse a technique key from int or hex string (e.g. 'a00400' -> 0xa00400)."""
    if isinstance(value, int):
        return value
    if isinstance(value, str):
        return int(value, 16)
    raise GrapplingCatalogError(f"invalid technique key {value!r}; expected int or hex str")


def build_catalog(
    graph_rows: list[dict[str, object]],
    wdat_raw_by_key: dict[tuple[int, str], bytes],
    state_names: dict[int, str],
) -> list[GrapplingTechnique]:
    """Filter technique_graph rows down to pure grappling with reversal & stamina metadata."""
    techniques: list[GrapplingTechnique] = []
    for row in graph_rows:
        if row.get("kind") != 2:
            continue
        start_num = row.get("start_number")
        if not isinstance(start_num, int) or start_num not in state_names:
            continue
        start_name = state_names[start_num]
        end_num = row.get("end_number_a")
        end_name = state_names.get(end_num) if isinstance(end_num, int) else None
        category = classify_grappling_edge(start_name, end_name)
        if category is None:
            continue
        tech_key = parse_technique_key(row["technique"])
        motion = str(row["motion"])
        raw = wdat_raw_by_key.get((tech_key, motion))
        rev_win = decode_reversal_window(raw) if raw else None
        stam_clinch, stam_ground = decode_stamina_drain_rates(raw) if raw else (0.0, 0.0)
        techniques.append(
            GrapplingTechnique(
                technique_key=tech_key,
                motion=motion,
                variant=str(row["variant_used"]) if row.get("variant_used") else None,
                start_state_id=start_num,
                start_state=base_state(start_name),
                end_state_id=end_num if isinstance(end_num, int) else None,
                end_state=base_state(end_name) if end_name else None,
                category=category,
                inverts_role=bool(row.get("inverts_role", False)),
                reversal_window_frames=rev_win,
                max_stamina_drain_clinch=stam_clinch,
                max_stamina_drain_ground=stam_ground,
            )
        )
    return techniques


def export_catalog(assets_dir: Path, output_path: Path) -> int:
    """Build and write the pure-grappling catalog + DualSense map JSON."""
    graph = json.loads((assets_dir / "technique_graph.json").read_text())
    wdat = json.loads((assets_dir / "wdat_records.json").read_text())
    states_raw = json.loads((assets_dir / "state_names.json").read_text())
    state_names = {int(k): str(v) for k, v in states_raw.items()}
    wdat_raw: dict[tuple[int, str], bytes] = {
        (parse_technique_key(r[0]), str(r[3])): bytes.fromhex(str(r[4]))
        for r in wdat["rows"]
        if int(r[1]) == 2
    }
    techniques = build_catalog(graph["rows"], wdat_raw, state_names)
    payload = {
        "schema_version": 1,
        "scope": "pure_nogi_grappling_no_striking",
        "constants": {
            "fps": 60,
            "input_buffer_tolerance_frames": BUFFER_TOLERANCE_FRAMES,
            "submission_octagon_stick_deadzone": OCTAGON_STICK_DEADZONE,
            "submission_meter_range": [-100, 100],
            "submission_linear_stages": 20,
        },
        "dualsense_bindings": [asdict(b) for b in build_dualsense_map()],
        "technique_count": len(techniques),
        "techniques": [asdict(t) for t in techniques],
    }
    output_path.write_text(json.dumps(payload, indent=2) + "\n")
    return len(techniques)


def main(output_path: Path, assets_dir: Path = Path("analysis/motion_assets")) -> None:
    count = export_catalog(assets_dir, output_path)
    print(f"Exported {count} pure-grappling techniques -> {output_path}")


if __name__ == "__main__":
    if len(sys.argv) not in (2, 3):
        sys.exit("usage: python3 -m tools.grappling_catalog <out.json> [assets_dir]")
    out = Path(sys.argv[1])
    src = Path(sys.argv[2]) if len(sys.argv) == 3 else Path("analysis/motion_assets")
    main(out, src)
