class_name GrapplingCamera
extends Camera3D
## Two-fighter broadcast framing. On the ground it uses the original authored
## cameras (OriginalCameraShots) when the position's family has them; everywhere
## else the parameters are prototype presentation choices.
## See AGENTS.md.

const FRAMING_BONES: PackedStringArray = [
	"Bip Pelvis", "Bip Head", "Bip L Foot", "Bip R Foot", "Bip L Hand", "Bip R Hand"
]
const POSITION_RESPONSE: float = 1.8
const FOCUS_RESPONSE: float = 2.8
const AUTHORED_FOCUS_RESPONSE: float = 3.8
const VELOCITY_RESPONSE: float = 2.5
const FOV_RESPONSE: float = 1.5
## Opening is faster than closing: a limb leaving the frame is caught in about
## a quarter of a second.
const WIDEN_RESPONSE: float = 6.0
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
## The camera stays inside the walls, so it only has to clear the mat.
const MIN_CAMERA_HEIGHT_M: float = 0.6
const MAX_FOV_DEG: float = 78.0
## The original fight camera, from two sources:
## - sys/pcam_v3: field 6 of the camera parameter sets is 36 in the normal sets
##   and 60 in the wide ones, and 0x82cd61e8 keeps "field 6 + widening" in the
##   camera (the widening grows while a head, hand or foot leaves the margins);
## - gameplay with the HUD on in DAT/mov/mode_car.wmv (stand up sparring,
##   94-106 s): the fighters fill about 82% of the frame height, their heads
##   show above the far fence top and the horizon sits a little above the
##   centre. With a 36 degree lens that is a camera about 3.2 m away, 1.35 m
##   high and tilted 6 degrees down, side-on.
## The prototype sat 3 m up and 4.8 m away with a 45-48 degree lens (operator
## 29/11/2026: "as cameras nao estao adaptadas com zoom"). Two readings tried
## the same day were dropped: a 30 degree lens with a pull-back (field 4
## misread) and a high camera measured on mode_hlr.wmv, which is a replay.
const ORIGINAL_LENS_DEG: float = 36.0
## Room kept around heads, hands and feet before the lens opens. In the
## original gameplay the standing fighters reach from the bottom edge to just
## under the top one, so the margins are small (they were 0.25 and 0.30 m plus
## 12%, which opened the lens to about 47 degrees on a standing pair).
const FRAME_MARGIN_UP_M: float = 0.06
const FRAME_MARGIN_SIDE_M: float = 0.15
## From the head's joint to the crown. Somebody on his feet over a guard is near a camera that is low
## and close for the mat, and the joint alone left the top of the head out (29/12/2026); standing, the
## shot is the original's and keeps its margins. It counts in full from the second height on.
const CROWN_M: float = 0.2
const STANDING_HEAD_M: Vector2 = Vector2(0.9, 1.3)
const STANDING_DISTANCE_M: float = 3.2
const STANDING_HEIGHT_M: float = 1.35
## Ground positions without an authored camera: prototype values in the range
## of the authored ground cameras. Measured on them (29/11/2026, open guard,
## half guard, mount): 1.2-1.8 m from the pair, 1.3-2.0 m high, 32-53 degrees
## down. 2.2 m / 1.4 m looked along the mat at the top fighter's back.
const GROUND_DISTANCE_M: float = 2.1
const GROUND_HEIGHT_M: float = 1.75
## Clearance kept above the bowl ramp when the camera rides over it.
const RAMP_CLEARANCE_M: float = 0.45
## Finish: the original finish camera of the tap clip holds this long, then the
## shot opens to take in the referee rushing in to stop the bout (operator
## 29/11/2026: "pós luta com o juiz interrompendo"; the close finish camera
## never showed him).
const AUTHORED_FINISH_SEC: float = 1.1
## The lens breathes with the bout (operator 17/12/2026, instead of the motion blur: "acho
## que um FOV e ajustes na câmera seriam melhores"): it closes on a submission contest and on
## a ground position held for STILL_SEC, and opens on a standing transition. Degrees added to
## the shot's lens; my calibration, not from the original (its field 6 only widens).
const LENS_SUBMISSION_DEG: float = -3.0
const LENS_STILL_DEG: float = -1.5
const LENS_MOVING_DEG: float = 2.0
const STILL_SEC: float = 1.5
const REFEREE_FRAMING_BONES: PackedStringArray = ["Bip Pelvis", "Bip Head", "Bip L Foot", "Bip R Foot"]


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
var farthest_fighter_depth: float = 0.0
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
## Set by BoutCeremony: the referee joins the framing once the bout is over.
var referee_rig: FighterRig = null
## Share of the picture's width a card covers on the right: the pair is framed in what is left (Learn to Play).
var covered_right: float = 0.0
var _finish_time: float = 0.0
var _still_time: float = 0.0
var _previous_center: Vector3 = Vector3.ZERO
## The move or position being shown is on the ground.
var _on_the_mat: bool = false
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
	global_position = _camera_destination(shot)
	look_at(focus_world, Vector3.UP)
	fov = maxf(shot.fov_deg, _required_fov(points))
	_configured = true


func advance(delta: float, state: String, transitioning: bool, bout_finished: bool) -> void:
	## Call after animation/grounding each physics tick; never reads player input.
	if not _configured or not is_finite(delta) or delta <= 0.0:
		return
	h_offset = side_step(covered_right, global_position.distance_to(focus_world), fov, _viewport_aspect())
	_finish_time = _finish_time + delta if bout_finished else 0.0
	_on_the_mat = state.begins_with("GROUND_")
	var shot: ShotParameters = _shot_for(state, transitioning, bout_finished)
	_still_time = _still_time + delta if shot_kind == "ground" and not transitioning else 0.0
	shot.fov_deg += breath(shot_kind, _still_time)
	var points: PackedVector3Array = framing_points()
	var authored: OriginalCameraShots.Shot = _authored_shot(transitioning, bout_finished)
	_update_focus(points, delta, authored)
	if authored != null:
		_follow_authored(authored, points, delta)
		return
	var yaw_delta: float = wrapf(_desired_yaw() - view_yaw, -PI, PI)
	if absf(yaw_delta) > YAW_DEADZONE_RAD:
		var limit: float = orbit_limit(absf(yaw_delta)) * delta
		var response: float = YAW_RESPONSE if absf(yaw_delta) < LOST_VIEW_RAD else 6.0
		view_yaw += clampf(yaw_delta * blend_weight(response, delta), -limit, limit)
	var target: Vector3 = _camera_destination(shot)
	global_position = global_position.lerp(target, blend_weight(POSITION_RESPONSE, delta))
	global_position = safe_position(global_position)
	look_at(focus_world, Vector3.UP)
	fov = eased_lens(fov, maxf(shot.fov_deg, _required_fov(points)), delta)


func _authored_shot(transitioning: bool, bout_finished: bool) -> OriginalCameraShots.Shot:
	if original_shots == null or clip_space == null:
		return null
	if bout_finished and finish_clip != "" and _finish_time < AUTHORED_FINISH_SEC:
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
		safe_position(frame * shot.position), blend_weight(POSITION_RESPONSE, delta)
	)
	look_at(focus_world, Vector3.UP)
	# The authored lens fits the original bodies in the original pose; open it
	# when a hand, a foot or a head of these fighters would leave the frame
	# (operator 29/11/2026: the cameras did not adapt their zoom).
	fov = eased_lens(fov, maxf(shot.fov_deg + breath(shot_kind, _still_time), _required_fov(points)), delta)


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
	if _frames_referee():
		for bone_name: String in REFEREE_FRAMING_BONES:
			points.append(referee_rig.get_bone_world_position(bone_name))
	return points


func _frames_referee() -> bool:
	return shot_kind == "finish" and referee_rig != null and is_instance_valid(referee_rig)


func _subject_center(points: PackedVector3Array) -> Vector3:
	## Anchor focus on pelvis/head cores so hand and foot swings do not shake the camera.
	if points.size() >= 8:
		var stride: int = FRAMING_BONES.size()
		var core: Vector3 = (points[0] + points[1] + points[stride] + points[stride + 1]) * 0.25
		if points.size() >= stride * 2 + 2:
			# The referee pulls the middle a third of the way towards him.
			var referee_core: Vector3 = (points[stride * 2] + points[stride * 2 + 1]) * 0.5
			core = core.lerp(referee_core, 1.0 / 3.0)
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


func _update_focus(points: PackedVector3Array, delta: float, authored: OriginalCameraShots.Shot) -> void:
	var center: Vector3 = _subject_center(points)
	var velocity: Vector3 = ((center - _previous_center) / delta).limit_length(MAX_LEAD_SPEED_MPS)
	filtered_velocity = filtered_velocity.lerp(velocity, blend_weight(VELOCITY_RESPONSE, delta))
	_previous_center = center
	var target: Vector3 = center + filtered_velocity * LEAD_SECONDS
	# Blend the two targets before damping. Two successive lerps doubled the
	# tracking rate on the first tick of an authored shot.
	if authored != null:
		target = target.lerp(clip_space.global_transform * authored.target, 0.5)
	var response: float = AUTHORED_FOCUS_RESPONSE if authored != null else FOCUS_RESPONSE
	focus_world = focus_world.lerp(target, blend_weight(response, delta))


func _desired_yaw() -> float:
	## Side-on to the pair: across the line between the pelvises when standing,
	## across the bodies' long axis on the ground (there the pelvises sit on top
	## of each other, and the camera kept whatever side it had: in side control
	## and the clinch variants it looked down the top fighter's back, capture of
	## 29/11/2026).
	var separation: Vector3 = (
		fighter_b.get_pelvis_world_position() - fighter_a.get_pelvis_world_position()
	)
	separation.y = 0.0
	if _frames_referee():
		# Side-on to the line from the pair to the referee: all three in a row.
		var middle: Vector3 = (
			fighter_a.get_pelvis_world_position() + fighter_b.get_pelvis_world_position()
		) * 0.5
		var to_referee: Vector3 = referee_rig.get_pelvis_world_position() - middle
		to_referee.y = 0.0
		if to_referee.length() > 0.5:
			separation = to_referee
	elif shot_kind == "ground" or shot_kind == "submission":
		var axis: Vector2 = body_axis(
			[_spine(fighter_a), _spine(fighter_b)]
		)
		if axis != Vector2.ZERO:
			separation = Vector3(axis.x, 0.0, axis.y)
	if separation.length() < 0.35 and shot_kind != "ground" and shot_kind != "submission":
		return view_yaw
	if separation.length() < 0.001:
		return view_yaw
	var side: Vector3 = Vector3(-separation.z, 0.0, separation.x).normalized()
	var previous_side: Vector3 = Vector3(sin(view_yaw), 0.0, cos(view_yaw))
	if side.dot(previous_side) < 0.0:
		side = -side
	return atan2(side.x, side.z)


func _spine(fighter: FighterRig) -> Vector2:
	var spine: Vector3 = fighter.get_bone_world_position("Bip Head") - fighter.get_pelvis_world_position()
	return Vector2(spine.x, spine.z)


static func body_axis(spines: Array[Vector2]) -> Vector2:
	## Mean direction of the bodies' long axes (head to pelvis, on the floor),
	## averaged as undirected lines: a pair lying head to feet still has one axis.
	## Returns a unit vector (x, z), or zero when every spine is upright.
	## Example: body_axis([Vector2(1, 0), Vector2(-1, 0)]) -> Vector2(1, 0)
	var doubled: Vector2 = Vector2.ZERO
	for spine: Vector2 in spines:
		var length: float = spine.length()
		if length < 0.15:
			continue  # standing: no axis on the floor
		doubled += Vector2.from_angle(spine.angle() * 2.0) * length
	if doubled.length() < 0.05:
		return Vector2.ZERO
	return Vector2.from_angle(doubled.angle() * 0.5)


func _shot_for(state: String, transitioning: bool, bout_finished: bool) -> ShotParameters:
	shot_kind = _classify_shot(state, transitioning, bout_finished)
	match shot_kind:
		"finish":
			return ShotParameters.new(4.0, 1.9, 49.0)
		"transition":
			return ShotParameters.new(STANDING_DISTANCE_M, STANDING_HEIGHT_M, ORIGINAL_LENS_DEG)
		"submission":
			return ShotParameters.new(GROUND_DISTANCE_M, GROUND_HEIGHT_M, ORIGINAL_LENS_DEG)
		"ground":
			return ShotParameters.new(GROUND_DISTANCE_M, GROUND_HEIGHT_M, ORIGINAL_LENS_DEG)
		"clinch":
			return ShotParameters.new(STANDING_DISTANCE_M, STANDING_HEIGHT_M, ORIGINAL_LENS_DEG)
	return ShotParameters.new(STANDING_DISTANCE_M, STANDING_HEIGHT_M, ORIGINAL_LENS_DEG)


func _classify_shot(state: String, transitioning: bool, bout_finished: bool) -> String:
	var grounded: bool = false
	if bout_finished:
		return "finish"
	if transitioning:
		# A move between ground positions keeps the ground shot: backing off to
		# the standing distance and returning made the camera travel 4 m each time.
		grounded = state.begins_with("GROUND_") or state.begins_with("SUBMIT_")
		return "ground" if grounded else "transition"
	if state.begins_with("SUBMIT_"):
		return "submission"
	if state.begins_with("GROUND_"):
		return "ground"
	if state.begins_with("CLINCH_"):
		return "clinch"
	return "standing"


static func breath(kind: String, still_sec: float) -> float:
	## Degrees the lens closes (negative) or opens for the moment of the bout; 0 under Reduce
	## motion. Example: breath("submission", 0.0) -> -3.0
	if GamePreferences.reduce_motion:
		return 0.0
	match kind:
		"submission":
			return LENS_SUBMISSION_DEG
		"transition":
			return LENS_MOVING_DEG
		"ground":
			return LENS_STILL_DEG if still_sec > STILL_SEC else 0.0
	return 0.0


static func eased_lens(current_deg: float, wanted_deg: float, delta: float) -> float:
	## The lens moves towards `wanted_deg`, quickly when it has to open and
	## slowly when it closes, never in one step. It used to snap open to keep
	## every limb in frame: up to 24 degrees in a single frame during ground
	## transitions (measured 29/11/2026). The original also limits how fast
	## its lens widens (0x8333a864).
	## Example: eased_lens(36.0, 60.0, 1.0 / 60.0) -> 38.3
	var response: float = WIDEN_RESPONSE if wanted_deg > current_deg else FOV_RESPONSE
	return lerpf(current_deg, wanted_deg, blend_weight(response, delta))


func _camera_destination(shot: ShotParameters) -> Vector3:
	var side: Vector3 = Vector3(sin(view_yaw), 0.0, cos(view_yaw))
	var target: Vector3 = focus_world + side * shot.distance_m
	target.y = shot.height_m + focus_world.y * 0.2
	# The lift belongs to the destination only: applied to the camera itself it
	# moved it up to 1.6 m in one frame when a ground transition began
	# (measured 29/11/2026; the old 3 m floor did the same).
	return lifted(safe_position(target), focus_world, shot.distance_m)


static func lifted(position: Vector3, focus: Vector3, distance_m: float) -> Vector3:
	## Where the walls hold the camera nearer to the pair than the shot asks,
	## it rises until it is that far away again (prototype rule: a low camera
	## pressed against the fighters could not frame them).
	## Example: lifted(Vector3(1, 1, 0), Vector3.ZERO, 3.0).y -> 2.83
	var flat_m: float = Vector2(position.x - focus.x, position.z - focus.z).length()
	if flat_m >= distance_m:
		return position
	var lifted_y: float = focus.y + sqrt(distance_m * distance_m - flat_m * flat_m)
	return Vector3(position.x, maxf(position.y, lifted_y), position.z)


func safe_position(target: Vector3) -> Vector3:
	## Inside the venue's camera room (past the fighters' limit where the walls
	## are open ramps or there is no wall) and above the floor under it.
	var safe: Vector3 = OctagonBoundary.clamp_inside(
		target, CAGE_CLEARANCE_M - OctagonBoundary.camera_room_m
	)
	var floor_y: float = 0.0
	if OctagonBoundary.camera_over_ramps:
		floor_y = BowlGeometry.floor_height(Vector2(safe.x, safe.z)) + RAMP_CLEARANCE_M
	safe.y = maxf(safe.y, maxf(MIN_CAMERA_HEIGHT_M, floor_y))
	return safe


func _required_fov(points: PackedVector3Array) -> float:
	var tangent: float = _framing_tangent(_with_crowns(points))
	return clampf(rad_to_deg(2.0 * atan(tangent)), ORIGINAL_LENS_DEG + LENS_SUBMISSION_DEG, MAX_FOV_DEG)


func _with_crowns(points: PackedVector3Array) -> PackedVector3Array:
	if not _on_the_mat:
		return points
	var crowned: PackedVector3Array = points.duplicate()
	var bones: int = FRAMING_BONES.size()
	for head: int in range(FRAMING_BONES.find("Bip Head"), mini(2 * bones, points.size()), bones):
		crowned[head].y += crown_m(points[head].y)
	return crowned


static func crown_m(head_m: float) -> float:
	## Room for the top of a head at this height. Example: crown_m(1.5) -> 0.2; crown_m(0.4) -> 0.0
	return CROWN_M * smoothstep(STANDING_HEAD_M.x, STANDING_HEAD_M.y, head_m)


static func side_step(covered: float, depth_m: float, lens_deg: float, aspect: float) -> float:
	## Metres the picture moves so that the subject stands in the middle of the part no card covers.
	## Example: side_step(0.25, 4.0, 90.0, 2.0) -> 2.0, a quarter of the 8 m half picture.
	return covered * depth_m * tan(deg_to_rad(lens_deg) * 0.5) * aspect


func _framing_tangent(points: PackedVector3Array) -> float:
	## Tangent of the half lens that holds every point with its margin.
	var camera_inverse: Transform3D = global_transform.affine_inverse()
	var tangent: float = 0.0
	var aspect: float = _viewport_aspect() * (1.0 - covered_right)
	farthest_fighter_depth = 0.0
	var fighter_points: int = FRAMING_BONES.size() * 2
	for index: int in points.size():
		var local: Vector3 = camera_inverse * points[index]
		var depth: float = maxf(-local.z, near)
		if index < fighter_points:
			farthest_fighter_depth = maxf(farthest_fighter_depth, depth)
		tangent = maxf(tangent, (absf(local.y) + FRAME_MARGIN_UP_M) / depth)
		tangent = maxf(tangent, (absf(local.x) + FRAME_MARGIN_SIDE_M) / (depth * aspect))
	return tangent


func _viewport_aspect() -> float:
	var dimensions: Vector2 = get_viewport().get_visible_rect().size
	return maxf(dimensions.x / maxf(dimensions.y, 1.0), 0.5)


static func blend_weight(response: float, delta: float) -> float:
	## Exponential response is independent of the simulation tick frequency.
	return 1.0 - exp(-maxf(response, 0.0) * maxf(delta, 0.0))
