class_name Referee
extends Node3D
## The referee: walks to the spot chosen by RefereePositioning for the current
## position (sys/refd_ufc record) and faces the fighters. Original states
## (0x82dbebf0, sys/acms): REF_NEUTRAL idle JA000, REF_WALK JA050_00..07 in
## eight directions, REF_WATCH JA020 when the fight is on the ground. The
## clips are in place; the code moves him (docs/sfx_juiz.md). Gestures follow
## RefereeGestures: JA400 at the start, the stoppage when a submission ends the
## bout (after walking to the stoppage spot) and the winner announcement.
## The original referee model is a parametric character (chara/990-991 .prm +
## accessories), not decoded yet: the fighter mesh with a dark tint stands in.
## Example: Referee.create(arena) -> node already added under `arena`.

enum Phase { START, FOLLOW, STOPPAGE, ANNOUNCE }

const LIBRARY_PATH: String = "res://assets/referee/referee.res"
const REFD_PATH: String = "res://assets/referee/refd.json"
const IDLE_CLIP: String = "JA000_00_A"
const WATCH_CLIP: String = "JA020_00_A"
const WALK_CLIP_FORMAT: String = "JA050_%02d_A"
## Prototype values (the original speed constants are not decoded yet).
const WALK_SPEED_MPS: float = 1.2
const ARRIVE_M: float = 0.15
const RETARGET_SECONDS: float = 0.5
const TURN_RATE: float = 6.0
const AREA_MARGIN_M: float = 0.4
const START_POSITION: Vector3 = Vector3(3.0, 0.0, 0.0)
const TINT: Color = Color(0.08, 0.08, 0.09)
## Stoppage walk speed (prototype: the original speed constants are not decoded).
const RUSH_SPEED_MPS: float = 2.4

var rig: FighterRig
var phase: Phase = Phase.START
var arena: GrapplingArena
var target: Vector2 = Vector2(START_POSITION.x, START_POSITION.z)
var _queue: PackedStringArray = PackedStringArray()
var _was_finished: bool = false
var _spot_found: bool = false
var _table: Dictionary = {}
var _state_codes: Dictionary = {}
var _retarget_left: float = 0.0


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
	ExtraMotion.install(rig, LIBRARY_PATH)
	rig.clip_finished.connect(_on_clip_finished)
	_perform(PackedStringArray([RefereeGestures.START]))


func _physics_process(delta: float) -> void:
	if arena == null or arena.fighter_a == null:
		return
	_watch_bout()
	if phase == Phase.FOLLOW:
		_retarget_left -= delta
		if _retarget_left <= 0.0:
			_retarget_left = RETARGET_SECONDS
			target = pick_target()
		_step(delta, WALK_SPEED_MPS)
	elif phase == Phase.STOPPAGE and _queue.size() > 0 and rig.current_clip() != _queue[0]:
		_step(delta, RUSH_SPEED_MPS)
		if _floor(global_position).distance_to(target) <= ARRIVE_M:
			rig.play_clip(_queue[0], false, 0.15)
	else:
		_face_fighters(delta)
	rig.advance_pose(delta)


func _watch_bout() -> void:
	var finished: bool = arena.bout_finished
	if finished and not _was_finished:
		_begin_stoppage()
	elif not finished and _was_finished:
		_queue.clear()
		phase = Phase.FOLLOW
	_was_finished = finished


func _begin_stoppage() -> void:
	## Submission ended the bout: walk to the stoppage spot, then gesture.
	## A decision skips the stoppage and goes to the winner announcement
	## (0x82e94378 phase 10); a draw announces nobody.
	if arena.finish_method == "decision":
		phase = Phase.ANNOUNCE
		_perform(PackedStringArray([RefereeGestures.announce(_winner_local())]))
		return
	if arena.finish_method == "draw":
		_queue.clear()
		phase = Phase.ANNOUNCE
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
		phase = Phase.ANNOUNCE
		_perform(PackedStringArray([RefereeGestures.announce(_winner_local())]))
		return
	rig.play_clip(IDLE_CLIP, true)
	if phase == Phase.START:
		phase = Phase.FOLLOW


func _winner_local() -> Vector3:
	var winner: FighterRig = arena.fighter_b if arena.winner_red else arena.fighter_a
	return global_transform.affine_inverse() * winner.get_bip_world_position()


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
	var middle: Vector2 = (
		(
			_floor(arena.fighter_a.get_bip_world_position())
			+ _floor(arena.fighter_b.get_bip_world_position())
		)
		* 0.5
	)
	_face(middle - _floor(global_position), delta)


func _step(delta: float, speed: float) -> void:
	var here: Vector2 = _floor(global_position)
	_face_fighters(delta)
	var to_target: Vector2 = target - here
	if to_target.length() <= ARRIVE_M:
		if phase == Phase.FOLLOW:
			rig.play_clip(_rest_clip(), true)
		return
	var travel: Vector2 = to_target.limit_length(speed * delta)
	global_position += Vector3(travel.x, 0.0, travel.y)
	var local: Vector3 = global_basis.inverse() * Vector3(to_target.x, 0.0, to_target.y)
	rig.play_clip(WALK_CLIP_FORMAT % RefereePositioning.walk_direction_index(local), true)


func _rest_clip() -> String:
	var state: String = arena.state_machine.current_state
	return WATCH_CLIP if state.begins_with("GROUND_") or state.begins_with("SUBMIT_") else IDLE_CLIP


func _face(direction: Vector2, delta: float) -> void:
	if direction.length() < 0.01:
		return
	var yaw: float = atan2(direction.x, direction.y)  # rig forward is +Z
	var wanted: Quaternion = Basis(Vector3.UP, yaw).get_rotation_quaternion()
	global_basis = Basis(
		global_basis.get_rotation_quaternion().slerp(wanted, 1.0 - exp(-TURN_RATE * delta))
	)


static func _floor(point: Vector3) -> Vector2:
	return Vector2(point.x, point.z)
