class_name RefereeGestures
extends RefCounted
## Which original referee gesture (referee.mpc JA4xx) plays at each moment of
## the bout, as decided by the game (REA/Ghidra Xenon, docs/sfx_juiz.md):
## - 0x82e952c0 phase 6 (bout start): JA400 in the default mode.
## - Bout won (`referee+0x74e0` 3/4), loser in a submission (acms class 14):
##   0x82cb61e0 gives type 15 for every S00..S27 code when 0x82cb64d0 found a
##   stoppage spot, otherwise 11 (12 for S26). 0x82e93fb8 maps 15 -> JA417,
##   12 -> JA416/JA418, 11 -> JA404 (or JA412 from the watch crouch JA002/
##   JA003/JA02001/JA02002) followed by JA410/JA411.
## - 0x82e94378 phase 10 type 2 (winner announcement): JA408 / JA409 by side
##   (0x82cb7468, not decoded). Measured on the rig (27/11/2026): JA408 raises
##   the LEFT hand toward +X local (hand 1.55 m high, 0.6 m left, 1.0 m ahead),
##   JA409 the RIGHT hand toward -X; so a winner at +X gets JA408.
## Example: RefereeGestures.stoppage("S07", true, false) -> ["JA417_00_A"].

const START: String = "JA400_00_A"
const STOP_AT_SPOT: String = "JA417_00_A"
const STOP_S26: String = "JA416_00_A"
const STOP_STANDING: String = "JA404_00_A"
const STOP_FROM_WATCH: String = "JA412_00_A"
const AFTER_STOP: String = "JA410_00_A"
const ANNOUNCE_LEFT: String = "JA408_00_A"
const ANNOUNCE_RIGHT: String = "JA409_00_A"


static func stoppage(position_code: String, spot_found: bool, watching: bool) -> PackedStringArray:
	## One-shot clips, in order, when a submission ends the bout.
	var is_submission: bool = position_code.begins_with("S")
	if is_submission and spot_found:
		return PackedStringArray([STOP_AT_SPOT])
	if position_code == "S26":
		return PackedStringArray([STOP_S26])
	return PackedStringArray([STOP_FROM_WATCH if watching else STOP_STANDING, AFTER_STOP])


static func announce(winner_local: Vector3) -> String:
	## Winner position in the referee's frame (+Z facing, +X = his left).
	return ANNOUNCE_LEFT if winner_local.x > 0.0 else ANNOUNCE_RIGHT
