class_name RefereePositioning
extends RefCounted
## Original referee spot candidates (REA/Ghidra Xenon, docs/sfx_juiz.md).
## 0x82e808c0 builds 10 candidates relative to the fighters' axis A -> B:
## four around fighter A (±158°, ±100°) and four around fighter B (±22°, ±78°)
## at refd field 2 with clearance field 3, plus two at ±90° from the midpoint at
## field 0 with clearance field 1. The per-position record (sys/refd_ufc) comes
## from tools/export_referee_assets.py. Ground records have field 0 = 0, so the
## side spots are skipped. Validity and the choice among candidates are
## prototype rules (not decoded): inside the area, clear of both fighters, and
## not between the camera and the fighters; the nearest valid spot wins.
## Example: RefereePositioning.candidates(a, b, record) -> Array[RefereeSpot].

## Angles from the IEEE constants stored by 0x82e808c0 (0x40307cda, 0x3fdf66f3,
## 0x3ec49809, 0x3fae40f1, 0x3fc90fdb).
const AROUND_A: PackedFloat32Array = [2.7576, -2.7576, 1.7453, -1.7453]
const AROUND_B: PackedFloat32Array = [0.3840, -0.3840, 1.3613, -1.3613]
const AROUND_MIDDLE: PackedFloat32Array = [PI / 2.0, -PI / 2.0]
const CM_TO_M: float = 0.01
## pptb code per family when a state has no refd record (prototype choice).
const FAMILY_FALLBACK: Dictionary = {"SUBMIT_": "S00", "GROUND_": "C05", "CLINCH_": "B04"}
const STANDING_FALLBACK: String = "A00"


class RefereeSpot:
	var position: Vector2
	var clearance: float

	func _init(spot: Vector2, clear_m: float) -> void:
		position = spot
		clearance = clear_m


static func candidates(a: Vector2, b: Vector2, record: Dictionary) -> Array[RefereeSpot]:
	## Spots in metres on the floor plane (x, z).
	var axis: Vector2 = (b - a).normalized() if a.distance_to(b) > 0.001 else Vector2(0.0, 1.0)
	var orbit: float = float(record.get("orbit_radius_cm", 0)) * CM_TO_M
	var orbit_clear: float = float(record.get("orbit_clearance_cm", 0)) * CM_TO_M
	var spots: Array[RefereeSpot] = []
	_add_ring(spots, a, axis, AROUND_A, orbit, orbit_clear)
	_add_ring(spots, b, axis, AROUND_B, orbit, orbit_clear)
	var side: float = float(record.get("side_radius_cm", 0)) * CM_TO_M
	if side > 0.0:
		var side_clear: float = float(record.get("side_clearance_cm", 0)) * CM_TO_M
		_add_ring(spots, (a + b) * 0.5, axis, AROUND_MIDDLE, side, side_clear)
	return spots


static func _add_ring(
	spots: Array[RefereeSpot],
	center: Vector2,
	axis: Vector2,
	angles: PackedFloat32Array,
	radius: float,
	clearance: float
) -> void:
	if radius <= 0.0:
		return
	for angle: float in angles:
		spots.append(RefereeSpot.new(center + axis.rotated(angle) * radius, clearance))


static func choose(
	spots: Array[RefereeSpot],
	current: Vector2,
	fighters: Array[Vector2],
	camera: Vector2,
	inside: Callable
) -> Vector2:
	## Nearest valid spot to `current`; spots that hide the fighters from the
	## camera are used only when nothing else is valid. Keeps `current` otherwise.
	var best: Vector2 = current
	var best_cost: float = INF
	var middle: Vector2 = (fighters[0] + fighters[1]) * 0.5 if fighters.size() >= 2 else current
	for spot: RefereeSpot in spots:
		if not inside.call(spot.position) or not _clear_of(spot, fighters):
			continue
		var cost: float = spot.position.distance_to(current)
		if _blocks_camera(spot.position, middle, camera):
			cost += 100.0
		if cost < best_cost:
			best_cost = cost
			best = spot.position
	return best


static func _clear_of(spot: RefereeSpot, fighters: Array[Vector2]) -> bool:
	for fighter: Vector2 in fighters:
		if spot.position.distance_to(fighter) < spot.clearance:
			return false
	return true


static func _blocks_camera(spot: Vector2, middle: Vector2, camera: Vector2) -> bool:
	## True when the spot is on the camera's side of the fighters.
	var to_camera: Vector2 = camera - middle
	return to_camera.length() > 0.001 and (spot - middle).dot(to_camera.normalized()) > 0.5


static func record_for(state: String, table: Dictionary, state_codes: Dictionary) -> Dictionary:
	## refd record for an arena state, e.g. "GROUND_MOUNT" -> I05.
	return table.get(code_for(state, table, state_codes), {}) as Dictionary


static func code_for(state: String, table: Dictionary, state_codes: Dictionary) -> String:
	## pptb code of an arena state, with the family fallback when unknown.
	var code: String = String(state_codes.get(state, ""))
	if table.has(code):
		return code
	for prefix: String in FAMILY_FALLBACK:
		if state.begins_with(prefix):
			return String(FAMILY_FALLBACK[prefix])
	return STANDING_FALLBACK


static func walk_direction_index(local_direction: Vector3) -> int:
	## JA050_00..07 variant for a move in the referee's local frame (+Z = facing):
	## _00 front, _02 -X, _04 back, _06 +X (fighters' AK100 order, converted).
	var angle: float = atan2(-local_direction.x, local_direction.z)
	return posmod(roundi(angle / (PI / 4.0)), 8)
