class_name MixamoMotion
extends RefCounted
## Mixamo clips retargeted to the CAF skeleton (operator, 09/12/2026: "para
## animações pode utilizar as do mixamo"), built by
## godot/tools/build_mixamo_motion.gd from inputs/mixamo into one ExtraMotion
## library. The manifest keeps each walking clip's ground speed (its travel is
## stripped; the walker moves the body).
## Example: MixamoMotion.install(rig); rig.play_clip("MX_WALK")

const LIBRARY_PATH: String = "res://assets/motion_extra/mixamo.res"
## Fallback when the manifest has no speed (measured 1.57 m/s on the CAF rig).
const WALK_SPEED_M_S: float = 1.57


static func install(rig: FighterRig) -> void:
	if not rig.has_clip("MX_WALK"):
		ExtraMotion.install(rig, LIBRARY_PATH)


static func speed(clip: String) -> float:
	## Ground speed of a walking clip in m/s. Example: speed("MX_WALK") -> 1.57
	var manifest: Variant = JSON.parse_string(
		FileAccess.get_file_as_string(LIBRARY_PATH.get_basename() + ".json")
	)
	if not manifest is Dictionary:
		push_error("MixamoMotion: unreadable manifest for %s; expected JSON with 'speeds'" % LIBRARY_PATH)
		return WALK_SPEED_M_S
	var speeds: Dictionary = (manifest as Dictionary).get("speeds", {}) as Dictionary
	var value: float = float(speeds.get(clip, 0.0))
	return value if value > 0.0 else WALK_SPEED_M_S
