class_name GrapplingCamera
extends Camera3D
## Two-fighter broadcast framing. On the ground it uses the original authored
## cameras (OriginalCameraShots) when the position's family has them; everywhere
## else the parameters are prototype presentation choices.
## See docs/cameras_grappling.md.

const FRAMING_BONES: PackedStringArray = [
	"Bip Pelvis", "Bip Head", "Bip L Foot", "Bip R Foot", "Bip L Hand", "Bip R Hand"
]
const POSITION_RESPONSE: float = 1.8
const FOCUS_RESPONSE: float = 2.8
const VELOCITY_RESPONSE: float = 2.5
const FOV_RESPONSE: float = 1.5
const YAW_RESPONSE: float = 0.25
const YAW_DEADZONE_RAD: float = 0.22
const MAX_ORBIT_RAD_PER_SEC: float = 0.12
## Past this error the side view is lost and a fighter's back covers the action
## (operator 29/11/2026, single leg): the orbit speeds up until it is back.
const LOST_VIEW_RAD: float = 0.6
const BLOCKED_VIEW_RAD: float = 1.2
const CATCH_UP_ORBIT_RAD_PER_SEC: float = 1.4
const LEAD_SECONDS: float = 0.02
const MAX_LEAD_SPEED_MPS: float = 0.8
const CAGE_CLEARANCE_M: float = 0.45
const MIN_CAMERA_HEIGHT_M: float = 3.0
const MAX_FOV_DEG: float = 78.0
## The original fight camera (sys/pcam_v3 read by 0x82cd6790 and 0x82cd61e8):
## the lens eases to field 4 of the parameter set, 30 degrees in the normal
## sets, and the distance is field 6 (36; taken as 3.6 m) plus a pull-back
## while a head, hand or foot leaves the screen margins. The prototype used a
## fixed distance and a 45-48 degree lens (operator 29/11/2026: "as cameras nao
## estao adaptadas com zoom"). Here the lens stays at 30 degrees and the camera
## backs away up to MAX_PULL_BACK; past that, or against the walls, it opens.
const ORIGINAL_LENS_DEG: float = 30.0
const ORIGINAL_DISTANCE_M: float = 3.6
const MAX_PULL_BACK: float = 1.6


class ShotParameters:
	extends RefCounted
	var distance_m: float
	var height_m: float
	var fov_deg: float

	func _init(distance: float, height: float, field_of_view: float) -> void:
		distance_m = distance
		height_m = height
		fov_deg = field_of_view


var fighter_a: FighterRig
var fighter_b: FighterRig
var focus_world: Vector3 = Vector3.ZERO
var filtered_velocity: Vector3 = Vector3.ZERO
var view_yaw: float = 0.6
var shot_kind: String = "standing"
## Set by the arena: the original shots, the node carrying the paired clip
## space, and the family of the position being held ("" = prototype framing).
var original_shots: OriginalCameraShots
var clip_space: Node3D
var shot_family: String = ""
## Set by the arena while a submission finish clip plays ("" = none), e.g. "LD020_00".
var finish_clip: String = ""
var _previous_center: Vector3 = Vector3.ZERO
var _configured: bool = false


func setup(first_fighter: FighterRig, second_fighter: FighterRig) -> void:
	## Inject both subjects after rig setup; e.g. camera.setup(fighter_a, fighter_b).
	fighter_a = first_fighter
	fighter_b = second_fighter
	near = 0.08
	far = 240.0
	keep_aspect = Camera3D.KEEP_HEIGHT
	var points: PackedVector3Array = framing_points()
	focus_world = _subject_center(points)
	_previous_center = focus_world
	filtered_velocity = Vector3.ZERO
	view_yaw = _desired_yaw()
	var shot: ShotParameters = _shot_for("NEUTRAL", false, false)
	global_position = _camera_destination(shot, points)
	look_at(focus_world, Vector3.UP)
	fov = maxf(shot.fov_deg, _required_fov(points))
	_configured = true


func advance(delta: float, state: String, transitioning: bool, bout_finished: bool) -> void:
	## Call after animation/grounding each physics tick; never reads player input.
	if not _configured or not is_finite(delta) or delta <= 0.0:
		return
	var points: PackedVector3Array = framing_points()
	var shot: ShotParameters = _shot_for(state, transitioning, bout_finished)
	_update_focus(points, delta)
	var authored: OriginalCameraShots.Shot = _authored_shot(transitioning, bout_finished)
	if authored != null:
		_follow_authored(authored, points, delta)
		return
	var yaw_delta: float = wrapf(_desired_yaw() - view_yaw, -PI, PI)
	if absf(yaw_delta) > YAW_DEADZONE_RAD:
		var limit: float = orbit_limit(absf(yaw_delta)) * delta
		var response: float = YAW_RESPONSE if absf(yaw_delta) < LOST_VIEW_RAD else 6.0
		view_yaw += clampf(yaw_delta * blend_weight(response, delta), -limit, limit)
	var target: Vector3 = _camera_destination(shot, points)
	global_position = global_position.lerp(target, blend_weight(POSITION_RESPONSE, delta))
	global_position = _safe_position(global_position)
	look_at(focus_world, Vector3.UP)
	var required: float = _required_fov(points)
	var desired: float = maxf(shot.fov_deg, required)
	fov = maxf(required, lerpf(fov, desired, blend_weight(FOV_RESPONSE, delta)))


func _authored_shot(transitioning: bool, bout_finished: bool) -> OriginalCameraShots.Shot:
	if original_shots == null or clip_space == null:
		return null
	if bout_finished and finish_clip != "":
		return original_shots.for_clip(finish_clip)  # the original finish camera
	if transitioning or bout_finished:
		return null
	if shot_kind != "ground" or not original_shots.has_family(shot_family):
		return null
	return original_shots.nearest(shot_family, clip_space.global_transform, global_position)


func _follow_authored(
	shot: OriginalCameraShots.Shot, points: PackedVector3Array, delta: float
) -> void:
	## Ease into the authored camera: its place and aim are fixed in the paired
	## clip space, so it rides with the pair instead of chasing the bodies.
	var frame: Transform3D = clip_space.global_transform
	global_position = global_position.lerp(
		frame * shot.position, blend_weight(POSITION_RESPONSE, delta)
	)
	focus_world = focus_world.lerp(frame * shot.target, blend_weight(FOCUS_RESPONSE, delta))
	look_at(focus_world, Vector3.UP)
	# The authored lens fits the original bodies in the original pose; open it
	# when a hand, a foot or a head of these fighters would leave the frame
	# (operator 29/11/2026: the cameras did not adapt their zoom).
	var wanted: float = maxf(shot.fov_deg, _required_fov(points))
	fov = lerpf(fov, wanted, blend_weight(FOV_RESPONSE, delta))


static func orbit_limit(yaw_error_rad: float) -> float:
	## Orbit speed limit (rad/s): slow while the side view holds, fast once lost.
	## Example: orbit_limit(0.3) -> 0.12; orbit_limit(1.3) -> 1.4
	var lost: float = clampf(
		(yaw_error_rad - LOST_VIEW_RAD) / (BLOCKED_VIEW_RAD - LOST_VIEW_RAD), 0.0, 1.0
	)
	return lerpf(MAX_ORBIT_RAD_PER_SEC, CATCH_UP_ORBIT_RAD_PER_SEC, lost)


func framing_points() -> PackedVector3Array:
	## Sample both bodies, rather than following the initiator/root alone.
	var points: PackedVector3Array = PackedVector3Array()
	for fighter: FighterRig in [fighter_a, fighter_b]:
		for bone_name: String in FRAMING_BONES:
			points.append(fighter.get_bone_world_position(bone_name))
	return points


func _subject_center(points: PackedVector3Array) -> Vector3:
	## Anchor focus on pelvis/head cores so hand and foot swings do not shake the camera.
	if points.size() >= 8:
		var stride: int = FRAMING_BONES.size()
		var core: Vector3 = (points[0] + points[1] + points[stride] + points[stride + 1]) * 0.25
		core.y = maxf(core.y + 0.04, 0.35)
		return core
	var minimum: Vector3 = points[0]
	var maximum: Vector3 = points[0]
	for point: Vector3 in points:
		minimum = minimum.min(point)
		maximum = maximum.max(point)
	var center: Vector3 = (minimum + maximum) * 0.5
	center.y = maxf(center.y + 0.08, 0.35)
	return center


func _update_focus(points: PackedVector3Array, delta: float) -> void:
	var center: Vector3 = _subject_center(points)
	var velocity: Vector3 = ((center - _previous_center) / delta).limit_length(MAX_LEAD_SPEED_MPS)
	filtered_velocity = filtered_velocity.lerp(velocity, blend_weight(VELOCITY_RESPONSE, delta))
	_previous_center = center
	var target: Vector3 = center + filtered_velocity * LEAD_SECONDS
	focus_world = focus_world.lerp(target, blend_weight(FOCUS_RESPONSE, delta))


func _desired_yaw() -> float:
	var separation: Vector3 = (
		fighter_b.get_pelvis_world_position() - fighter_a.get_pelvis_world_position()
	)
	separation.y = 0.0
	if separation.length() < 0.35:
		return view_yaw
	var side: Vector3 = Vector3(-separation.z, 0.0, separation.x).normalized()
	var previous_side: Vector3 = Vector3(sin(view_yaw), 0.0, cos(view_yaw))
	if side.dot(previous_side) < 0.0:
		side = -side
	return atan2(side.x, side.z)


func _shot_for(state: String, transitioning: bool, bout_finished: bool) -> ShotParameters:
	shot_kind = _classify_shot(state, transitioning, bout_finished)
	match shot_kind:
		"finish":
			return ShotParameters.new(5.0, 3.9, 49.0)
		"transition":
			return ShotParameters.new(ORIGINAL_DISTANCE_M, 3.4, ORIGINAL_LENS_DEG)
		"submission":
			return ShotParameters.new(ORIGINAL_DISTANCE_M, 3.6, ORIGINAL_LENS_DEG)
		"ground":
			return ShotParameters.new(ORIGINAL_DISTANCE_M, 3.5, ORIGINAL_LENS_DEG)
		"clinch":
			return ShotParameters.new(ORIGINAL_DISTANCE_M, 3.3, ORIGINAL_LENS_DEG)
	return ShotParameters.new(ORIGINAL_DISTANCE_M, 3.2, ORIGINAL_LENS_DEG)


func _classify_shot(state: String, transitioning: bool, bout_finished: bool) -> String:
	if bout_finished:
		return "finish"
	if transitioning:
		return "transition"
	if state.begins_with("SUBMIT_"):
		return "submission"
	if state.begins_with("GROUND_"):
		return "ground"
	if state.begins_with("CLINCH_"):
		return "clinch"
	return "standing"


static func fitted_distance(
	base_m: float, current_m: float, framing_tangent: float, lens_deg: float
) -> float:
	## Distance at which what is framed now fits the lens: never nearer than the
	## shot's own distance, never further than MAX_PULL_BACK times it.
	## Example: fitted_distance(3.6, 3.6, tan(deg_to_rad(20.0)), 30.0) -> 4.89
	var wanted: float = current_m * framing_tangent / tan(deg_to_rad(lens_deg * 0.5))
	return clampf(wanted, base_m, base_m * MAX_PULL_BACK)


func _camera_destination(shot: ShotParameters, points: PackedVector3Array) -> Vector3:
	var side: Vector3 = Vector3(sin(view_yaw), 0.0, cos(view_yaw))
	var offset: Vector3 = global_position - focus_world
	var current_m: float = Vector2(offset.x, offset.z).length()
	var distance_m: float = (
		fitted_distance(shot.distance_m, current_m, _framing_tangent(points), shot.fov_deg)
		if _configured
		else shot.distance_m
	)
	var target: Vector3 = focus_world + side * distance_m
	target.y = shot.height_m + focus_world.y * 0.2
	return _safe_position(target)


func _safe_position(target: Vector3) -> Vector3:
	var safe: Vector3 = OctagonBoundary.clamp_inside(target, CAGE_CLEARANCE_M)
	safe.y = maxf(safe.y, MIN_CAMERA_HEIGHT_M)
	return safe


func _required_fov(points: PackedVector3Array) -> float:
	return clampf(rad_to_deg(2.0 * atan(_framing_tangent(points))), ORIGINAL_LENS_DEG, MAX_FOV_DEG)


func _framing_tangent(points: PackedVector3Array) -> float:
	## Tangent of the half lens that holds every point with its margin.
	var camera_inverse: Transform3D = global_transform.affine_inverse()
	var tangent: float = 0.0
	var aspect: float = _viewport_aspect()
	for point: Vector3 in points:
		var local: Vector3 = camera_inverse * point
		var depth: float = maxf(-local.z, near)
		tangent = maxf(tangent, (absf(local.y) + 0.25) / depth)
		tangent = maxf(tangent, (absf(local.x) + 0.30) / (depth * aspect))
	return tangent * 1.12


func _viewport_aspect() -> float:
	var dimensions: Vector2 = get_viewport().get_visible_rect().size
	return maxf(dimensions.x / maxf(dimensions.y, 1.0), 0.5)


static func blend_weight(response: float, delta: float) -> float:
	## Exponential response is independent of the simulation tick frequency.
	return 1.0 - exp(-maxf(response, 0.0) * maxf(delta, 0.0))
