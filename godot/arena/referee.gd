class_name Referee
extends Node3D
## The referee: walks to the spot chosen by RefereePositioning for the current
## position (sys/refd_ufc record) and faces the fighters. Original states
## (0x82dbebf0, sys/acms): REF_NEUTRAL idle JA000, REF_WALK JA050_00..07 in
## eight directions, REF_WATCH JA020 when the fight is on the ground. The walk
## clips carry their own travel in the Bip track (measured 29/11/2026: 1.80 m/s
## straight, 1.52 m/s on the back diagonals, stance foot still): DirectionalWalk
## moves him by that speed (AGENTS.md). Gestures follow
## RefereeGestures: JA400 at the start, the stoppage when a submission ends the
## bout (after walking to the stoppage spot).
## After the stoppage he waits where BoutCeremony sends him (STAND: beside the
## fighters).
## He is a base human in the event's clothes (HumanStaff).
## Example: Referee.create(arena) -> node already added under `arena`.

enum Phase { START, FOLLOW, STOPPAGE, STAND }

const LIBRARY_PATH: String = "res://assets/referee/referee.res"
const REFD_PATH: String = "res://assets/referee/refd.json"
const IDLE_CLIP: String = "JA000_00_A"
const WATCH_CLIP: String = "JA020_00_A"
const WALK_CLIP_FORMAT: String = "JA050_%02d_A"
## Loop window of the JA050 cycles (YATR 0/1: frames 0..50).
const WALK_CYCLE_SEC: float = 50.0 / 60.0
## Share of the walk cycle's own speed (1.8 m/s straight). Prototype: when the
## original walks him at full pace is not decoded.
const WALK_PACE: float = 0.75
const ARRIVE_M: float = 0.15
const RETARGET_SECONDS: float = 1.5
## Turning (prototype; operator 29/11/2026: still "a dizzy turkey" in play): he
## snapped round to face every move and, while walking, the turn kept changing
## which of the eight walk clips fitted. Now he turns calmly, hardly at all
## while he walks, and ignores small changes of direction.
const TURN_RATE: float = 3.0
const WALK_TURN_RATE: float = 1.0
const FACING_DEADZONE_RAD: float = 0.2
const AREA_MARGIN_M: float = 0.4
const START_POSITION: Vector3 = Vector3(3.0, 0.0, 0.0)
const TINT: Color = Color(0.08, 0.08, 0.09)
## Stoppage: he hurries in (prototype; faster than the cycle's own pace).
const RUSH_PACE: float = 1.3
## While he is in the picture he looks for a better spot this often.
const SHOT_RETARGET_SECONDS: float = 0.4
## Keep the current spot while every body is at least KEEP_MIN_M away and the
## fight's middle within KEEP_MAX_M (prototype hysteresis).
const KEEP_MIN_M: float = 1.0
const KEEP_MAX_M: float = 4.2
## Walking clearance around the fighters' bodies (prototype).
const BODY_CLEARANCE_M: float = 0.75
## Event 212 in the stoppage gestures (~frame 40-43 at 60 fps).
const STOP_TOUCH_SEC: float = 0.72
## Walking hysteresis (operator 28/11/2026: he wobbled "like a dizzy turkey"): start
## only for a real move, keep a walk direction for a moment, blend the clips.
const START_WALK_M: float = 0.5
const LINE_SLIDE_M_S: float = 0.5
## In line his hips are this near the middle between the two fighters (operator
## 20/12/2026: "deixe o juiz centralizado no meio"; his idle stands 9 cm off the rig).
const LINE_CENTRED_M: float = 0.03
const WALK_BLEND_SEC: float = 0.3

var rig: FighterRig
var _mat_contact: MatContact
var phase: Phase = Phase.START
var arena: GrapplingArena
var target: Vector2 = Vector2(START_POSITION.x, START_POSITION.z)
## STAND: where to wait and which way to face (Vector2.ZERO = face the fighters).
var stand_target: Vector2 = Vector2.ZERO
var stand_facing: Vector2 = Vector2.ZERO
var _stand_given: bool = false
var _queue: PackedStringArray = PackedStringArray()
var _was_finished: bool = false
var _spot_found: bool = false
var _table: Dictionary = {}
var _state_codes: Dictionary = {}
var _retarget_left: float = 0.0
var walk: DirectionalWalk
var _walking: bool = false
## Between the two fighters for the arm raise (WinnerArmRaise): they stand closer to him
## than he lets anyone come, so he is not pushed away and walks any distance to the spot.
var in_line: bool = false
## He got to the line and only slides onto its middle from there.
var _in_place: bool = false
## Playing the announce gesture: the clip moves his hips, nothing else moves him.
var _announcing: bool = false
## He is playing his part of an original scene (play_scene): nothing else moves him.
var _in_scene: bool = false


static func create(owner_arena: GrapplingArena) -> Referee:
	var referee: Referee = Referee.new()
	referee.name = "Referee"
	referee.arena = owner_arena
	owner_arena.add_child(referee)
	referee.global_position = START_POSITION
	return referee


func _ready() -> void:
	var refd: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(REFD_PATH)) as Dictionary
	if refd == null:
		push_error("Referee: unreadable %s; run tools/export_referee_assets.py" % REFD_PATH)
		refd = {}
	_table = refd.get("ufc", {}) as Dictionary
	_state_codes = refd.get("state_codes", {}) as Dictionary
	rig = FighterRig.new()
	rig.name = "RefereeRig"
	add_child(rig)
	rig.setup(TINT)
	var rules: BoutRules = arena.event_rules() if arena != null else BoutRules.named("ufc_bjj")
	HumanAssembler.dress(rig, HumanStaff.named(HumanStaff.official(rules, randi())))
	_mat_contact = MatContact.new(rig)
	CameraFade.apply(rig)  # he melts away when he ends up right in front of the camera
	ExtraMotion.install(rig, LIBRARY_PATH)
	walk = DirectionalWalk.new(rig, [IDLE_CLIP, WATCH_CLIP], WALK_CLIP_FORMAT, WALK_CYCLE_SEC)
	rig.walk_layer = walk
	rig.clip_finished.connect(_on_clip_finished)
	_perform(PackedStringArray([RefereeGestures.START]))


func _physics_process(delta: float) -> void:
	if arena == null or arena.fighter_a == null:
		return
	_watch_bout()
	if _in_scene:
		pass  # the scene's clip carries him
	elif phase == Phase.FOLLOW:
		_retarget_left -= delta
		if _retarget_left <= 0.0:
			_retarget_left = SHOT_RETARGET_SECONDS if in_the_shot() else RETARGET_SECONDS
			target = follow_target()
		_step(delta, RUSH_PACE if in_the_shot() else WALK_PACE)
	elif phase == Phase.STOPPAGE and _queue.size() > 0 and rig.current_clip() != _queue[0]:
		_step(delta, RUSH_PACE)
		if _floor(global_position).distance_to(target) <= ARRIVE_M:
			_stop_walking()
			rig.play_clip(_queue[0], false, 0.15)
	elif phase == Phase.STAND:
		_stand(delta)
	elif stand_facing != Vector2.ZERO:
		_face(stand_facing, delta)
	else:
		_face_fighters(delta)
	rig.advance_pose(delta)
	# The official follows the original clips. Correct the shoe contact on
	# their fitted skin without feeding a fight ragdoll into the referee.
	var lift: float = rig.position.y + _mat_contact.lift()
	rig.position.y = lerpf(rig.position.y, clampf(lift, -0.12, 0.12), 1.0 - exp(-delta * 22.0))
	# Touching is the gesture itself during the stoppage, and a
	# push during JA400 slid him without a step (operator 28/11/2026).
	if (phase == Phase.FOLLOW or phase == Phase.STAND) and not in_line:
		_push_out_of_fighters()


func _watch_bout() -> void:
	var finished: bool = arena.bout_finished
	if finished and not _was_finished:
		_begin_stoppage()
	elif not finished and _was_finished:
		release()
	_was_finished = finished


func _begin_stoppage() -> void:
	## Submission ended the bout: walk to the stoppage spot, then gesture.
	## At time up, wait beside the fighters.
	if arena.finish_method == "decision" or arena.finish_method == "draw":
		_queue.clear()
		_enter_stand()
		return
	var code: String = RefereePositioning.code_for(
		arena.state_machine.current_state, _table, _state_codes
	)
	var here: Vector2 = _floor(global_position)
	target = pick_target()
	_spot_found = not target.is_equal_approx(here)  # choose() keeps `here` when nothing is valid
	var watching: bool = rig.current_clip() == WATCH_CLIP
	_queue = RefereeGestures.stoppage(code, _spot_found, watching)
	phase = Phase.STOPPAGE


func _perform(clips: PackedStringArray) -> void:
	_queue = clips
	if not _queue.is_empty():
		rig.play_clip(_queue[0], false, 0.15)


func _on_clip_finished(clip: String) -> void:
	if _queue.is_empty() or clip != _queue[0]:
		return
	_queue.remove_at(0)
	if not _queue.is_empty():
		rig.play_clip(_queue[0], false, 0.15)
		return
	if phase == Phase.STOPPAGE:
		_enter_stand()
		return
	rig.play_clip(IDLE_CLIP, true)
	if phase == Phase.START:
		phase = Phase.FOLLOW


func _enter_stand() -> void:
	phase = Phase.STAND
	_stand_given = false
	rig.play_clip(IDLE_CLIP, true, 0.3)


func stoppage_signalled() -> bool:
	## True once the stoppage gesture reached the moment he steps in on the
	## fighters (YATR event 212: JA417 frame 43, JA404 frame 40, JA412 frame 40).
	if phase != Phase.STOPPAGE:
		return true
	return (
		not _queue.is_empty()
		and rig.current_clip() == _queue[0]
		and rig.current_position() >= STOP_TOUCH_SEC
	)


func stand_at(point: Vector2, facing: Vector2 = Vector2.ZERO) -> void:
	## Ceremony: walk to `point` and wait facing `facing` (zero = the fighters).
	phase = Phase.STAND
	stand_target = point
	stand_facing = facing
	_stand_given = true
	in_line = false
	_announcing = false
	_in_scene = false
	_in_place = false


func place(point: Vector2, facing: Vector2) -> void:
	## Ceremony: appear at `point` facing `facing` (announcement line-up).
	_put_at(point, facing)
	phase = Phase.STAND
	rig.play_clip(IDLE_CLIP, true, 0.0)


func begin_start_at(point: Vector2, facing: Vector2) -> void:
	## Appear clear of the face-off pair and perform the original JA400 start
	## gesture there. Example: begin_start_at(Vector2(0.0, -1.35), Vector2(0.0, 1.0))
	_put_at(point, facing)
	phase = Phase.START
	_perform(PackedStringArray([RefereeGestures.START]))


func take_position() -> void:
	## Round start after the intro: appear on the spot for the current position
	## facing the fighters and follow from there, instead of walking in while
	## the round opens (operator 28/11/2026: he staggered in at "fight!").
	var spot: Vector2 = pick_target()
	place(spot, fighters_middle() - spot)
	release()
	target = spot


func _put_at(point: Vector2, facing: Vector2) -> void:
	global_position = Vector3(point.x, global_position.y, point.y)
	global_basis = Basis(Vector3.UP, atan2(facing.x, facing.y))
	stand_target = point
	stand_facing = facing
	_stand_given = true
	_stop_walking()


func hold_line(point: Vector2, facing: Vector2) -> void:
	## Ceremony: walk in between the fighters and face `facing` with them.
	## Example: referee.hold_line(raise.middle, raise.facing)
	MixamoMotion.install(rig)
	stand_at(point, facing)
	in_line = true


func announce(clip: String) -> void:
	## The original's winner announcement, once, from where he stands in line.
	## Example: referee.announce(WinnerArmRaise.ANNOUNCE_LEFT)
	_announcing = true
	rig.play_clip(clip, false, 0.15)


func play_scene(clip: String, at: Transform3D) -> void:
	## A scene of the original: he stands where it puts him and plays his part once.
	## Example: referee.play_scene(BeltHandover.clip("REFEREE"), scene)
	_stop_walking()
	phase = Phase.STAND
	_in_scene = true
	global_transform = Transform3D(at.basis, Vector3(at.origin.x, global_position.y, at.origin.z))
	rig.play_clip(clip, false, 0.0)



func line_held() -> bool:
	return in_line and _in_place and _floor(rig.get_pelvis_world_position()).distance_to(stand_target) <= LINE_CENTRED_M


func release() -> void:
	## Back to following the bout (new bout / restart).
	_queue.clear()
	in_line = false
	_announcing = false
	_in_scene = false
	_in_place = false
	_stand_given = false
	stand_facing = Vector2.ZERO
	_stop_walking()
	phase = Phase.FOLLOW


func fighters_middle() -> Vector2:
	## Floor point halfway between the two fighters.
	var a: Vector2 = _floor(arena.fighter_a.get_bip_world_position())
	return (a + _floor(arena.fighter_b.get_bip_world_position())) * 0.5


func _stand(delta: float) -> void:
	## Same step rules as FOLLOW (operator 28/11/2026: here he still swapped the
	## walk clip every frame and set off for any small distance).
	if not _stand_given:
		stand_target = fighters_middle()
		_stand_given = true
	if stand_facing != Vector2.ZERO:
		_face(stand_facing, delta)
	else:
		_face_fighters(delta)
	var goal: Vector2 = stand_target
	if in_line:
		goal -= _floor(rig.get_pelvis_world_position()) - _floor(global_position)  # his hips on the spot, not the rig
	var distance: float = _floor(global_position).distance_to(goal)
	var too_close_to_start: bool = not in_line and not _walking and distance < START_WALK_M
	if _in_place or distance <= ARRIVE_M or too_close_to_start or (not in_line and _stand_spot_taken(distance)):
		if _announcing:
			return
		_rest(WinnerArmRaise.LINE_CLIP if in_line else IDLE_CLIP)
		if in_line:
			# The last step is a slide: walking again for 10 cm made him shuffle in place.
			_in_place = true
			var slide: Vector2 = (goal - _floor(global_position)).limit_length(LINE_SLIDE_M_S * delta)
			global_position += Vector3(slide.x, 0.0, slide.y)
		return
	_walk_towards(goal, WALK_PACE, delta)


func _stand_spot_taken(distance: float) -> bool:
	## A fighter is on the spot: wait at his clearance instead of circling him.
	if distance > BODY_CLEARANCE_M + ARRIVE_M:
		return false
	for body: Vector2 in _bodies():
		if stand_target.distance_to(body) < BODY_CLEARANCE_M:
			return true
	return false


func _rest(clip: String) -> void:
	if not _walking and rig.current_clip() == clip:
		return
	_stop_walking()
	rig.play_clip(clip, true, WALK_BLEND_SEC)


func _stop_walking() -> void:
	_walking = false


func _walk_towards(goal: Vector2, pace: float, delta: float) -> void:
	## Steer around the bodies and walk by the cycle's own travel: the eight
	## JA050 directions are blended by where he really goes, relative to where
	## he faces.
	var here: Vector2 = _floor(global_position)
	_walking = true
	var heading: Vector2 = RefereePositioning.steer(here, goal, [] as Array[Vector2] if in_line else _bodies(), BODY_CLEARANCE_M)
	rig.play_clip(IDLE_CLIP, true, WALK_BLEND_SEC)
	var move: Vector3 = walk.advance(Vector3(heading.x, 0.0, heading.y), pace, delta)
	global_position += move.limit_length(here.distance_to(goal))


func in_the_shot() -> bool:
	## True while he stands on the camera's side of the fight: he then hurries
	## to his next spot instead of strolling through the picture.
	if arena.fight_camera == null:
		return false
	var bodies: Array[Vector2] = _bodies()
	var middle: Vector2 = Vector2.ZERO
	for body: Vector2 in bodies:
		middle += body / maxi(bodies.size(), 1)
	return RefereePositioning.blocks_camera(
		_floor(global_position), middle, _floor(arena.fight_camera.global_position)
	)


func follow_target() -> Vector2:
	## Stay put while the current spot still works (operator 27/11/2026: he
	## walked far too much chasing the nearest candidate every half second).
	var here: Vector2 = _floor(global_position)
	var camera: Vector2 = (
		_floor(arena.fight_camera.global_position) if arena.fight_camera != null else Vector2.ZERO
	)
	if spot_still_good(here, _bodies(), camera):
		return here
	return pick_target()


static func spot_still_good(here: Vector2, bodies: Array[Vector2], camera: Vector2) -> bool:
	## Clear of every body, close enough to see the action, inside the area and
	## not standing between the camera and the fight.
	if not inside_area(here) or bodies.is_empty():
		return false
	var middle: Vector2 = Vector2.ZERO
	var nearest: float = INF
	for body: Vector2 in bodies:
		middle += body / bodies.size()
		nearest = minf(nearest, here.distance_to(body))
	if nearest < KEEP_MIN_M or here.distance_to(middle) > KEEP_MAX_M:
		return false
	var to_camera: Vector2 = camera - middle
	return to_camera.length() < 0.001 or (here - middle).dot(to_camera.normalized()) <= 0.5


func pick_target() -> Vector2:
	var a: Vector2 = _floor(arena.fighter_a.get_bip_world_position())
	var b: Vector2 = _floor(arena.fighter_b.get_bip_world_position())
	var record: Dictionary = RefereePositioning.record_for(
		arena.state_machine.current_state, _table, _state_codes
	)
	var camera: Vector2 = (
		_floor(arena.fight_camera.global_position) if arena.fight_camera != null else Vector2.ZERO
	)
	var spots: Array[RefereePositioning.RefereeSpot] = RefereePositioning.candidates(a, b, record)
	return RefereePositioning.choose(spots, _floor(global_position), [a, b], camera, inside_area)


static func inside_area(spot: Vector2) -> bool:
	return BowlGeometry.apothem_distance(spot) <= BowlGeometry.CENTER_APOTHEM_M - AREA_MARGIN_M


func _face_fighters(delta: float) -> void:
	_face(fighters_middle() - _floor(global_position), delta)


func _step(delta: float, pace: float) -> void:
	_face_fighters(delta)
	var distance: float = _floor(global_position).distance_to(target)
	var following: bool = phase == Phase.FOLLOW
	if distance <= ARRIVE_M or (following and not _walking and distance < START_WALK_M):
		_stop_walking()
		if following:
			rig.play_clip(_rest_clip(), true, WALK_BLEND_SEC)
		return
	_walk_towards(target, pace, delta)


func _bodies() -> Array[Vector2]:
	## Floor points of both fighters' bodies (pelvis and head: a fighter on the
	## ground spans ~1 m) the referee walks around.
	var points: Array[Vector2] = []
	for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
		points.append(_floor(fighter.get_pelvis_world_position()))
		points.append(_floor(fighter.get_head_world_position()))
	return points


func _push_out_of_fighters() -> void:
	## Lower-priority cylinder contact (`0x82d6bc68` + `0x82d671b0`): only the
	## referee moves out of the fighters' cylinders (the fight is never displaced).
	FighterSeparation.push_referee(self, rig, [arena.fighter_a, arena.fighter_b])


func _rest_clip() -> String:
	var state: String = arena.state_machine.current_state
	return WATCH_CLIP if state.begins_with("GROUND_") or state.begins_with("SUBMIT_") else IDLE_CLIP


func _face(direction: Vector2, delta: float) -> void:
	if direction.length() < 0.01:
		return
	var yaw: float = atan2(direction.x, direction.y)  # rig forward is +Z
	if absf(wrapf(yaw - global_rotation.y, -PI, PI)) < FACING_DEADZONE_RAD:
		return
	var wanted: Quaternion = Basis(Vector3.UP, yaw).get_rotation_quaternion()
	var rate: float = WALK_TURN_RATE if _walking else TURN_RATE
	global_basis = Basis(
		global_basis.get_rotation_quaternion().slerp(wanted, 1.0 - exp(-rate * delta))
	)


static func _floor(point: Vector3) -> Vector2:
	return Vector2(point.x, point.z)
