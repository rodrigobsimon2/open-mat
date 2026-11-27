class_name InputRingBuffer
extends RefCounted
## 20-frame grappling input buffer mirroring 0x82e97840 (tolerance 0x8333a518)
## and PS5 DualSense command mapping (0x821504e8, 0x82d83ad0, 0x82e62108).

const DEFAULT_TOLERANCE_FRAMES: int = 20
const STICK_DEADZONE: float = 0.55

var tolerance_frames: int
var _entries: Array[Dictionary] = []


func _init(p_tolerance_frames: int = DEFAULT_TOLERANCE_FRAMES) -> void:
	tolerance_frames = maxi(p_tolerance_frames, 1)


func push_command(cmd_id: int, frame: int) -> void:
	## Record a decimal grappling command ID stamped at the given 60 fps frame.
	_entries.append({"cmd_id": cmd_id, "frame": frame})
	prune_expired(frame)


func prune_expired(current_frame: int) -> void:
	## Drop buffered commands older than tolerance_frames.
	var cutoff: int = current_frame - tolerance_frames
	var kept: Array[Dictionary] = []
	for entry: Dictionary in _entries:
		if int(entry["frame"]) >= cutoff:
			kept.append(entry)
	_entries = kept


func consume_latest(current_frame: int) -> int:
	## Pop and return the newest non-expired cmd_id, or -1 if empty.
	prune_expired(current_frame)
	if _entries.is_empty():
		return -1
	var entry: Dictionary = _entries.pop_back()
	return int(entry["cmd_id"])


func clear() -> void:
	_entries.clear()


static func mirror_defense_cmd(cmd_id: int) -> int:
	## Mirror right-stick defense/reversal flicks per 0x82e62108 (DAT_82158550).
	match cmd_id:
		1003:
			return 1004
		1004:
			return 1003
		1006:
			return 1008
		1008:
			return 1006
		1013:
			return 1014
		1014:
			return 1013
		1016:
			return 1018
		1018:
			return 1016
		_:
			return cmd_id


static func map_dualsense_flick(stick: Vector2, l1_held: bool, l2_held: bool) -> int:
	## Quantize DualSense Right Stick flick + L1/L2 modifiers into game cmd_id.
	if stick.length() < STICK_DEADZONE:
		return -1
	var mod: int = 0
	if l1_held and l2_held:
		mod = 50
	elif l2_held:
		mod = 20
	elif l1_held:
		mod = 10
	if absf(stick.x) >= absf(stick.y):
		return (1004 if stick.x > 0.0 else 1003) + mod
	return (1006 if stick.y > 0.0 else 1001) + mod
