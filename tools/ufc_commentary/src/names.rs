//! The names behind the ids of the banks: Wwise keeps only the FNV-1 hash (32 bits) of each, in lower
//! case. These were found by hashing the words of the trade and of the executable (`default.pe`); the
//! names of the events themselves were not found.

const NAMES: &[&str] = &[
    "attacker", "defender", "attacker_ground_position", "clinch_position", "event_type", "fight_position",
    "fight_type", "replay_type", "sub_attempt", "sub_escape_type", "sub_improve_type", "submission_type",
    "round_winner", "round_loser", "full_name", "generic", "winner", "referee", "same", "different",
    "ground", "clinch", "standup", "up_down", "top", "bottom", "down", "low", "high", "head", "body", "leg", "cage",
    "takedown_start", "clinch_start", "standup_start", "submission_start", "takedown_defense",
    "double_leg", "single_leg", "judo_throw", "judo_trip", "wrestler_slam", "wrestler_throw", "wrestler_stand_up_head",
    "slam", "throw", "trip", "sprawl", "reversal", "land_sweep_jitsu", "posture", "pass", "fail",
    "mount", "side_control", "half_guard", "open_guard", "closed_guard", "butterfly_guard", "rubber_guard",
    "north_south", "back_side_control", "crucifix", "top_control", "back_clinch", "body_lock", "muay_thai_clinch",
    "armbar", "kimura", "americana", "omoplata", "gogoplata", "guillotine", "standing_guillotine", "triangle_choke",
    "arm_triangle_choke", "north_south_choke", "arm_choke", "leg_lock", "knee_bar", "heel_hook", "ankle_lock",
    "submission", "tapout", "decision", "knockout", "rocked", "kick", "knee",
];

pub fn hash(name: &str) -> u32 {
    name.bytes().fold(2_166_136_261, |sum: u32, byte| sum.wrapping_mul(16_777_619) ^ u32::from(byte.to_ascii_lowercase()))
}

/// The name of an id, or the id. Example: of(0x24A0E70C) is "half_guard".
pub fn of(id: u32) -> String {
    let known = NAMES.iter().find(|name| hash(name) == id);
    known.map_or(format!("{id:08x}"), |name| (*name).to_string())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_known_id_gets_its_name_and_another_stays_a_number() {
        assert_eq!(of(0x24A0_E70C), "half_guard");
        assert_eq!(of(hash("Half_Guard")), "half_guard");
        assert_eq!(of(1), "00000001");
    }
}
