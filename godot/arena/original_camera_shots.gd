class_name OriginalCameraShots
extends RefCounted
## The original authored cameras (DAT/motion/CURCamera/*.mpc, exported by
## tools/export_camera_shots.py): for each motion family a few alternative
## cameras with position, look-at target and lens, in the paired clip space.
## Observed in the data (29/11/2026): ground positions have four cameras each
## (H?18x_00A..D), 1.3-2.0 m high and 1-2.6 m from the fighters; the lens triple
## is vertical 4:3, horizontal 4:3 and a third angle 1.25 times narrower in
## tangent. Inference: the third value is the widescreen vertical field of view.
## Not decoded: which of the alternatives the game picks and when it cuts.
## Example:
##   var shots: OriginalCameraShots = OriginalCameraShots.load_default()
##   var shot: Shot = shots.nearest("HA", anchor.global_transform, camera.global_position)

const DEFAULT_PATH: String = "res://assets/cameras/original_shots.json"
## Ground positions use the "18x" shots of their family (H/A181, H/S180...).
const GROUND_SHOT_DIGITS: String = "18"

var _by_family: Dictionary = {}
var _by_name: Dictionary = {}


class Shot:
	extends RefCounted
	var name: String
	var position: Vector3
	var target: Vector3
	var fov_deg: float


static func load_default() -> OriginalCameraShots:
	var shots: OriginalCameraShots = OriginalCameraShots.new()
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(DEFAULT_PATH))
	if not parsed is Dictionary:
		push_error(
			"OriginalCameraShots: unreadable %s; run tools/export_camera_shots.py" % DEFAULT_PATH
		)
		return shots
	for entry: Dictionary in (parsed as Dictionary).get("shots", []):
		shots.add(entry)
	return shots


static func family_of(clip_base: String) -> String:
	## Motion family of a clip; "HA000_00" -> "HA".
	return clip_base.substr(0, 2)


static func widescreen_fov_deg(lens: Array) -> float:
	## Third lens value in degrees; 46 when the shot carries no lens.
	return rad_to_deg(float(lens[2])) if lens.size() >= 3 else 46.0


func add(entry: Dictionary) -> void:
	var name: String = str(entry.get("name", ""))
	var positions: Array = entry.get("position", [])
	var targets: Array = entry.get("target", [])
	if name.length() < 5 or positions.is_empty() or targets.is_empty():
		return
	var shot: Shot = Shot.new()
	shot.name = name
	shot.position = _vector(positions[0])
	shot.target = _vector(targets[0])
	shot.fov_deg = widescreen_fov_deg(entry.get("lens", []))
	_by_name[name] = shot
	if name.substr(2, 2) != GROUND_SHOT_DIGITS or name.contains("_cam"):
		return
	if not _by_family.has(family_of(name)):
		_by_family[family_of(name)] = []
	(_by_family[family_of(name)] as Array).append(shot)


func for_clip(clip_base: String) -> Shot:
	## The first camera authored for one clip, e.g. for_clip("LD020_00") is the
	## armbar finish camera LD020_00A; null when the clip has none.
	return _by_name.get(clip_base + "A") as Shot


func has_family(family: String) -> bool:
	return _by_family.has(family)


func nearest(family: String, clip_space: Transform3D, from: Vector3) -> Shot:
	## The alternative whose world position is closest to `from` (prototype rule:
	## keeps the camera on the side it is already on). Null without that family.
	var best: Shot = null
	for shot: Shot in _by_family.get(family, []):
		if (
			best == null
			or (
				(clip_space * shot.position).distance_to(from)
				< (clip_space * best.position).distance_to(from)
			)
		):
			best = shot
	return best


static func _vector(row: Array) -> Vector3:
	## Rows are [frame, x, y, z].
	return Vector3(float(row[1]), float(row[2]), float(row[3]))
