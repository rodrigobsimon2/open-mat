class_name SubmissionHighlight
extends RefCounted
## Sliding window of the displayed poses, including ragdoll, handedness and mat contact.
## Only a career submission win gets a file. Keep the career JSON small.

const FPS := 20
const LIMIT := 7 * FPS
const DIRECTORY := "user://highlights/"
var frames: Array = []
var fighters: Array = []
var venue: Dictionary = {}
var _clock := 0.0


func sample(arena: GrapplingArena, delta: float) -> void:
	_clock += delta
	if _clock < 1.0 / FPS:
		return
	_clock = fmod(_clock, 1.0 / FPS)
	var poses: Array[Transform3D] = []
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		poses.append(rig.global_transform)
		for bone in rig.skeleton.get_bone_count():
			poses.append(rig.skeleton.get_bone_pose(bone))
	if frames.size() == LIMIT:
		frames.pop_front()
	frames.append([arena.fight_camera.global_transform, arena.fight_camera.fov, poses])


func seal(arena: GrapplingArena) -> void:
	if not fighters.is_empty():
		return
	var rules := arena.event_rules()
	venue = {"ruleset": rules.id, "title": rules.event_title, "art": rules.event_art,
		"mat": rules.mat_label, "gym": arena.blue_gym_id}
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		var look := rig.bout_look.duplicate()
		if rig == arena.fighter_a:  # the player's own scan stays out of the file; a rival's face is the game's
			look.erase("scan")
		fighters.append([rig.person, look, rig.get_node("ModelRoot").scale, rig.skeleton.get_bone_count()])


func save() -> String:
	if fighters.size() != 2 or frames.size() < 2:
		return ""
	if DirAccess.make_dir_recursive_absolute(DIRECTORY) != OK:
		push_warning("Could not create highlight directory")
		return ""
	var id := Crypto.new().generate_random_bytes(16).hex_encode()
	var file := FileAccess.open_compressed(DIRECTORY + id, FileAccess.WRITE, FileAccess.COMPRESSION_ZSTD)
	if file == null:
		push_warning("Could not save submission highlight")
		return ""
	file.store_var([fighters, frames, venue])
	file.close()
	return id


static func eligible(won: bool, method: String) -> bool:
	return won and method == "submission"


static func available(bout: Dictionary) -> bool:
	if not eligible(bool(bout.get("won", false)), str(bout.get("method", ""))):
		return false
	var id := str(bout.get("highlight", ""))
	return id.length() == 32 and id.is_valid_hex_number() and FileAccess.file_exists(DIRECTORY + id)


static func read(bout: Dictionary) -> SubmissionHighlight:
	if not available(bout):
		return null
	var file := FileAccess.open_compressed(DIRECTORY + str(bout.highlight), FileAccess.READ, FileAccess.COMPRESSION_ZSTD)
	if file == null:
		return null
	var data: Variant = file.get_var(false)
	if not data is Array or data.size() not in [2, 3] or not data[0] is Array or not data[1] is Array:
		return null
	var clip := SubmissionHighlight.new()
	if data.size() == 3:
		if not data[2] is Dictionary:
			return null
		clip.venue = data[2]
	else:
		clip.venue = _legacy_venue(bout)
	clip.fighters = data[0]
	clip.frames = data[1]
	if clip.fighters.size() != 2 or clip.frames.size() < 2 or clip.frames.size() > LIMIT:
		return null
	var count := 2
	for look: Variant in clip.fighters:
		if not look is Array or look.size() != 4 or not look[0] is String or not look[1] is Dictionary or not look[2] is Vector3 or not look[3] is int:
			return null
		count += look[3]
	for frame: Variant in clip.frames:
		if not frame is Array or frame.size() != 3 or not frame[0] is Transform3D or not frame[1] is float:
			return null
		if not frame[2] is Array or frame[2].size() != count or frame[2].get_typed_builtin() != TYPE_TRANSFORM3D:
			return null
	return clip


static func _legacy_venue(bout: Dictionary) -> Dictionary:
	# Earlier highlights have only the organization and event in the career log.
	var title := str(bout.get("event", "")).to_upper()
	var id := BoutRules.DEFAULT_RULESET
	match str(bout.get("org", "")):
		"IBJJF":
			id = "ibjjf_open"
		"ADCC":
			id = BoutRules.ADCC_WORLDS if "WORLD" in title else BoutRules.ADCC_OPEN
		"UFC BJJ":
			if "OPEN" in title:
				id = BoutRules.UFC_OPENS
	return {"ruleset": id, "title": title}


func event_rules() -> BoutRules:
	var rules := BoutRules.named(str(venue.get("ruleset", BoutRules.DEFAULT_RULESET)))
	if not str(venue.get("title", "")).is_empty():
		rules.event_title = str(venue.title)
	rules.event_art = str(venue.get("art", rules.event_art))
	rules.mat_label = str(venue.get("mat", rules.mat_label))
	return rules
