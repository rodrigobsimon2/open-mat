class_name BoutCeremony
extends Node
## What happens after the bout ends, as on a UFC BJJ broadcast:
## 1. STOPPAGE: the tap plays out while the referee rushes in (Referee);
## 2. SEPARATE: the referee separates them: both stand and step back
##    (original JB101 return-to-corner step, 1.55 m) and he stands between;
## 3. CELEBRATE: the winner celebrates (original JB05x after a submission,
##    JB15x after a decision; travel-checked so he stays in the bowl);
## 4. REPLAY: the finish again from a low orbiting camera in slow motion
##    (submissions only; ReplayRecorder keeps the last seconds of the bout);
## 5. ANNOUNCE: referee in the middle, fighters on each side facing the
##    camera; JA408/JA409 raises the winner's hand (TwoBoneIK3D on both arms).
## A draw skips the celebration and the hand raise.
## Original clips: common_9.mpc J/B (sys/acno 900-919: acms 104 = JB0xx/JB05x/
## JB15x, 105 = JB10x walks). Which clip the game picks for which result, the
## timings, cameras and the replay window are prototype choices
## (docs/cerimonia_pos_luta.md).
## Example: BoutCeremony.create(arena)

enum Phase { IDLE, STOPPAGE, SEPARATE, CELEBRATE, REPLAY, ANNOUNCE, DONE }

const LIBRARY_PATH: String = "res://assets/motion_extra/ceremony.res"
const STEP_BACK_CLIP: String = "JB101_00_A"
const ANNOUNCE_IDLE_CLIP: String = "JB001_00_A"
const SUBMISSION_CELEBRATIONS: PackedStringArray = [
	"JB050_00_A",
	"JB050_01_A",
	"JB051_00_A",
	"JB052_00_A",
	"JB053_00_A",
	"JB054_00_A",
	"JB055_00_A",
	"JB056_00_A",
]
const DECISION_CELEBRATIONS: PackedStringArray = [
	"JB150_00_A",
	"JB151_00_A",
	"JB153_00_A",
	"JB154_00_A",
	"JB155_00_A",
]
## Bip floor offset at the end of each celebration in the rig frame (m), measured
## on the rig 27/11/2026 (+Z = forward).
const CELEBRATION_TRAVEL: Dictionary = {
	"JB050_00_A": Vector2(-0.06, -0.10),
	"JB050_01_A": Vector2(0.02, 0.19),
	"JB051_00_A": Vector2(0.41, -0.07),
	"JB052_00_A": Vector2(-0.34, -0.11),
	"JB053_00_A": Vector2(0.45, 0.36),
	"JB054_00_A": Vector2(-0.13, -1.49),
	"JB055_00_A": Vector2(0.68, -2.80),
	"JB056_00_A": Vector2(-0.37, -3.04),
	"JB150_00_A": Vector2(0.42, -0.43),
	"JB151_00_A": Vector2(0.45, 0.36),
	"JB153_00_A": Vector2(-0.13, -1.49),
	"JB154_00_A": Vector2(0.20, -2.35),
	"JB155_00_A": Vector2(-0.75, -2.28),
}
const STOP_SECONDS: float = 1.8
const DECISION_STOP_SECONDS: float = 0.6
## Separate anyway if the referee has not reached the fighters by then.
const STOP_TIMEOUT_SEC: float = 6.0
const SEPARATE_BLEND_SEC: float = 0.9
const CELEBRATION_MAX_SEC: float = 7.0
const WALL_MARGIN_M: float = 0.8
const REPLAY_BEFORE_SEC: float = 4.0
const REPLAY_AFTER_SEC: float = 1.5
const REPLAY_SPEED: float = 0.6
const REPLAY_ORBIT_M: float = 3.0
const REPLAY_HEIGHT_M: float = 0.9
const REPLAY_TURN_RAD_PER_SEC: float = 0.25
## Announcement line-up around the bowl centre (referee frame: +Z towards camera).
const LINEUP_BACK_M: float = 0.2
const LINEUP_FRONT_M: float = 0.5
const LINEUP_SIDE_M: float = 0.9
## The winner stands closer so the referee can hold his wrist.
const WINNER_SIDE_M: float = 0.62
## The referee grips the wrist just below the raised hand.
const GRIP_BELOW_HAND_M: float = 0.1
const ANNOUNCE_DELAY_SEC: float = 1.2
const ANNOUNCE_CAMERA_M: float = 4.4
const ANNOUNCE_CAMERA_HEIGHT_M: float = 1.45
## Referee clip time window (s) with the hand up, from the hand traces.
const RAISE_WINDOWS: Dictionary = {
	RefereeGestures.ANNOUNCE_LEFT: Vector2(0.8, 3.6),
	RefereeGestures.ANNOUNCE_RIGHT: Vector2(0.4, 3.6),
}
const RAISE_RAMP_SEC: float = 0.45
const RAISED_HAND_ABOVE_SHOULDER_M: float = 0.58

var arena: GrapplingArena
var referee: Referee
var phase: Phase = Phase.IDLE
var elapsed: float = 0.0
var recorder: ReplayRecorder = ReplayRecorder.new()
var celebration: String = ""
var announce_clip: String = ""
var replay_camera: Camera3D
var announce_camera: Camera3D
var banner: CanvasLayer
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
var _was_finished: bool = false
var _since_finish: float = 0.0
var _replay_cursor: float = 0.0
var _replay_range: Vector2i = Vector2i.ZERO
var _replay_angle: float = 0.0
var _announced: bool = false
var _raise_target: Node3D
var _grip_target: Node3D
var _winner_pole: Node3D
var _referee_pole: Node3D
var _winner_ik: TwoBoneIK3D
var _referee_ik: TwoBoneIK3D


static func create(owner_arena: GrapplingArena) -> BoutCeremony:
	var ceremony: BoutCeremony = BoutCeremony.new()
	ceremony.name = "BoutCeremony"
	ceremony.arena = owner_arena
	owner_arena.add_child(ceremony)
	return ceremony


func _ready() -> void:
	_rng.randomize()
	referee = arena.get_node_or_null("Referee") as Referee
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		ExtraMotion.install(rig, LIBRARY_PATH)
	replay_camera = _camera("ReplayCamera", 52.0)
	announce_camera = _camera("AnnounceCamera", 45.0)
	_raise_target = _marker("RaiseTarget")
	_grip_target = _marker("GripTarget")
	_winner_pole = _marker("WinnerPole")
	_referee_pole = _marker("RefereePole")
	banner = _make_banner()


func _camera(node_name: String, fov: float) -> Camera3D:
	var camera: Camera3D = Camera3D.new()
	camera.name = node_name
	camera.fov = fov
	add_child(camera)
	return camera


func _marker(node_name: String) -> Node3D:
	var marker: Node3D = Node3D.new()
	marker.name = node_name
	add_child(marker)
	return marker


func _make_banner() -> CanvasLayer:
	var layer: CanvasLayer = CanvasLayer.new()
	layer.name = "ReplayBanner"
	layer.layer = 5
	layer.visible = false
	add_child(layer)
	var label: Label = BroadcastStyle.label("REPLAY", 30, Color.WHITE)
	var panel: PanelContainer = BroadcastStyle.panel(BroadcastStyle.RED)
	panel.add_child(label)
	panel.anchor_left = 1.0
	panel.anchor_right = 1.0
	panel.offset_left = -230.0
	panel.offset_right = -40.0
	panel.offset_top = 40.0
	layer.add_child(panel)
	return layer


func rigs() -> Array[FighterRig]:
	var list: Array[FighterRig] = [arena.fighter_a, arena.fighter_b]
	if referee != null:
		list.append(referee.rig)
	return list


func replaying() -> bool:
	return phase == Phase.REPLAY


func shows_submission_hud() -> bool:
	## The hold graphic stays up through the tap, then the ceremony clears it.
	return phase == Phase.IDLE or phase == Phase.STOPPAGE


func fighters_apart() -> bool:
	## Standing on their own (arena slides them independently).
	return phase in [Phase.SEPARATE, Phase.CELEBRATE, Phase.ANNOUNCE, Phase.DONE]


func record() -> void:
	## Called by the arena after the rigs were posed this frame.
	if phase == Phase.REPLAY:
		return
	recorder.record(rigs())


func reset() -> void:
	recorder.clear()
	phase = Phase.IDLE
	elapsed = 0.0
	celebration = ""
	announce_clip = ""
	_announced = false
	_was_finished = false
	_since_finish = 0.0
	banner.visible = false
	_drop_ik()
	if referee != null:
		referee.rig.transform = Transform3D.IDENTITY
		referee.release()
	if arena.fight_camera != null:
		arena.fight_camera.current = true


func _physics_process(delta: float) -> void:
	if arena == null:
		return
	var finished: bool = arena.bout_finished
	if finished and not _was_finished:
		_begin()
	_was_finished = finished
	if phase == Phase.IDLE or phase == Phase.DONE:
		return
	elapsed += delta
	_since_finish += delta
	if _since_finish >= REPLAY_AFTER_SEC:
		recorder.freeze()
	match phase:
		Phase.STOPPAGE:
			var wait: float = (
				STOP_SECONDS if arena.finish_method == "submission" else DECISION_STOP_SECONDS
			)
			var signalled: bool = referee == null or referee.stoppage_signalled()
			if elapsed >= wait and (signalled or elapsed >= STOP_TIMEOUT_SEC):
				_separate()
		Phase.SEPARATE:
			if elapsed >= _clip_length(arena.fighter_a, STEP_BACK_CLIP):
				if arena.finish_method == "draw":
					_announce()
				else:
					_celebrate()
		Phase.CELEBRATE:
			if elapsed >= minf(_clip_length(_winner(), celebration), CELEBRATION_MAX_SEC):
				if arena.finish_method == "submission" and recorder.frames.size() > 1:
					_start_replay()
				else:
					_announce()
		Phase.ANNOUNCE:
			_advance_announce()


func _begin() -> void:
	recorder.mark_finish()
	_since_finish = 0.0
	_enter(Phase.STOPPAGE)


func _enter(next: Phase) -> void:
	phase = next
	elapsed = 0.0


func _winner() -> FighterRig:
	return arena.fighter_b if arena.winner_red else arena.fighter_a


func _loser() -> FighterRig:
	return arena.fighter_a if arena.winner_red else arena.fighter_b


static func _clip_length(rig: FighterRig, clip: String) -> float:
	if rig == null or not rig.has_clip(clip):
		return 0.0
	return rig.anim_player.get_animation(clip).length


static func _floor(point: Vector3) -> Vector2:
	return Vector2(point.x, point.z)


func _separate() -> void:
	## Both stand where they are, face each other and step back to their side.
	var a: Vector2 = _floor(arena.fighter_a.get_pelvis_world_position())
	var b: Vector2 = _floor(arena.fighter_b.get_pelvis_world_position())
	var axis: Vector2 = b - a
	if axis.length() < 0.2:
		axis = Vector2(1.0, 0.0)
	axis = axis.normalized()
	_stand_up(arena.fighter_a, a, axis)
	_stand_up(arena.fighter_b, b, -axis)
	if referee != null:
		referee.stand_at((a + b) * 0.5)
	_enter(Phase.SEPARATE)


func _stand_up(rig: FighterRig, spot: Vector2, facing: Vector2) -> void:
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	_put(rig, spot, facing)
	rig.crossfade_to(STEP_BACK_CLIP, false, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world(visible, SEPARATE_BLEND_SEC)


static func _put(rig: FighterRig, spot: Vector2, facing: Vector2) -> void:
	var y: float = rig.global_position.y
	rig.global_transform = Transform3D(
		Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, y, spot.y)
	)


func _celebrate() -> void:
	var winner: FighterRig = _winner()
	var pool: PackedStringArray = (
		SUBMISSION_CELEBRATIONS if arena.finish_method == "submission" else DECISION_CELEBRATIONS
	)
	celebration = choose_celebration(
		winner.global_transform, _floor(_loser().get_bip_world_position()), pool, _rng
	)
	var visible: Array[Transform3D] = winner.snapshot_world_pose()
	winner.crossfade_to(celebration, false, 0.0)
	winner.anim_player.seek(0.0, true)
	winner.blend_from_world(visible, 0.45)
	_enter(Phase.CELEBRATE)


static func choose_celebration(
	frame: Transform3D, loser: Vector2, pool: PackedStringArray, rng: RandomNumberGenerator
) -> String:
	## A random celebration whose travel keeps the winner inside the flat centre
	## and clear of the loser; JB050 (in place) otherwise.
	var fitting: PackedStringArray = PackedStringArray()
	for clip: String in pool:
		var travel: Vector2 = CELEBRATION_TRAVEL.get(clip, Vector2.ZERO)
		var end: Vector3 = frame * Vector3(travel.x, 0.0, travel.y)
		var end_floor: Vector2 = Vector2(end.x, end.z)
		if BowlGeometry.apothem_distance(end_floor) > BowlGeometry.CENTER_APOTHEM_M - WALL_MARGIN_M:
			continue
		if end_floor.distance_to(loser) < 1.0:
			continue
		fitting.append(clip)
	if fitting.is_empty():
		return pool[0]
	return fitting[rng.randi_range(0, fitting.size() - 1)]


func _start_replay() -> void:
	_enter(Phase.REPLAY)
	recorder.freeze()
	_replay_range = recorder.window(REPLAY_BEFORE_SEC, REPLAY_AFTER_SEC)
	_replay_cursor = float(_replay_range.x)
	_replay_angle = 0.0
	if referee != null:
		referee.hold = true
	replay_camera.current = true
	banner.visible = true


func step_replay(delta: float) -> void:
	## Called by the arena instead of sampling the rigs.
	_replay_cursor += delta * ReplayRecorder.RATE * REPLAY_SPEED
	recorder.apply(rigs(), minf(_replay_cursor, float(_replay_range.y)))
	_replay_angle += REPLAY_TURN_RAD_PER_SEC * delta
	var middle: Vector3 = (
		(arena.fighter_a.get_pelvis_world_position() + arena.fighter_b.get_pelvis_world_position())
		* 0.5
	)
	## Start on the side away from the referee so he stays behind the action.
	var start_dir: Vector3 = (
		middle - referee.rig.get_pelvis_world_position() if referee else Vector3.BACK
	)
	start_dir.y = 0.0
	if start_dir.length() < 0.01:
		start_dir = Vector3.BACK
	var orbit: Vector3 = start_dir.normalized().rotated(Vector3.UP, 0.5 + _replay_angle)
	replay_camera.global_position = (
		middle + orbit * REPLAY_ORBIT_M + Vector3(0.0, REPLAY_HEIGHT_M, 0.0)
	)
	replay_camera.look_at(middle + Vector3(0.0, 0.1, 0.0))
	if _replay_cursor >= float(_replay_range.y):
		banner.visible = false
		if referee != null:
			referee.hold = false
			referee.rig.transform = Transform3D.IDENTITY
		_announce()


func _announce() -> void:
	## Line-up facing the camera: referee behind the centre, winner at his left
	## (+X: JA408 raises the left hand), loser at his right.
	_enter(Phase.ANNOUNCE)
	_announced = false
	var toward_camera: Vector2 = Vector2(0.0, 1.0)
	if arena.fight_camera != null:
		var from_camera: Vector2 = _floor(arena.fight_camera.global_position)
		if from_camera.length() > 0.5:
			toward_camera = from_camera.normalized()
	var side: Vector2 = Vector2(toward_camera.y, -toward_camera.x)  # referee +X (his left)
	var front: Vector2 = toward_camera * LINEUP_FRONT_M
	if referee != null:
		referee.place(-toward_camera * LINEUP_BACK_M, toward_camera)
	var draw: bool = arena.finish_method == "draw"
	var winner_spot: Vector2 = front + side * (LINEUP_SIDE_M if draw else WINNER_SIDE_M)
	var loser_spot: Vector2 = front - side * LINEUP_SIDE_M
	for rig: FighterRig in [_winner(), _loser()]:
		_put(rig, winner_spot if rig == _winner() else loser_spot, toward_camera)
		rig.crossfade_to(ANNOUNCE_IDLE_CLIP, false, 0.0)
		rig.anim_player.seek(0.0, true)
		rig.blend_from_world(rig.snapshot_world_pose(), 0.0)
	var target: Vector3 = (
		Vector3(0.0, 1.3, 0.0) + Vector3(toward_camera.x, 0.0, toward_camera.y) * 0.2
	)
	announce_camera.global_position = (
		Vector3(toward_camera.x, 0.0, toward_camera.y) * ANNOUNCE_CAMERA_M
		+ Vector3(0.0, ANNOUNCE_CAMERA_HEIGHT_M, 0.0)
	)
	announce_camera.look_at(target)
	announce_camera.current = true
	if draw:
		_announced = true  # nobody's hand goes up


func _advance_announce() -> void:
	if not _announced and elapsed >= ANNOUNCE_DELAY_SEC and referee != null:
		_announced = true
		announce_clip = referee.announce()
		_raise_arms()
	if _winner_ik == null or referee == null:
		if _announced and elapsed > ANNOUNCE_DELAY_SEC + 6.0:
			phase = Phase.DONE
		return
	var t: float = (
		referee.rig.current_position() if referee.rig.current_clip() == announce_clip else 99.0
	)
	var window: Vector2 = RAISE_WINDOWS.get(announce_clip, Vector2(0.8, 3.6))
	var weight: float = raise_weight(t, window)
	_winner_ik.influence = weight
	_referee_ik.influence = weight
	_place_raise_target()
	if t >= 99.0 and elapsed > ANNOUNCE_DELAY_SEC + 1.0:
		_drop_ik()
		phase = Phase.DONE


static func raise_weight(t: float, window: Vector2) -> float:
	## 0 -> 1 over RAISE_RAMP_SEC after the window opens, back to 0 at its end.
	var up: float = clampf((t - window.x) / RAISE_RAMP_SEC, 0.0, 1.0)
	var down: float = clampf((window.y + RAISE_RAMP_SEC - t) / RAISE_RAMP_SEC, 0.0, 1.0)
	return smoothstep(0.0, 1.0, minf(up, down))


func _raise_arms() -> void:
	## Winner's arm on the referee's side (his right) and the referee's matching hand.
	var winner_side: String = "R"
	var referee_side: String = "L" if announce_clip == RefereeGestures.ANNOUNCE_LEFT else "R"
	if referee_side == "R":
		winner_side = "L"
	_winner_ik = _make_ik(_winner(), winner_side, _raise_target, _winner_pole)
	_referee_ik = _make_ik(referee.rig, referee_side, _grip_target, _referee_pole)
	_place_raise_target()


func _place_raise_target() -> void:
	var winner: FighterRig = _winner()
	var side: String = "R" if announce_clip == RefereeGestures.ANNOUNCE_LEFT else "L"
	var shoulder: Vector3 = winner.get_bone_world_position("Bip %s UpperArm" % side)
	var toward_referee: Vector3 = referee.global_position - winner.global_position
	toward_referee.y = 0.0
	toward_referee = toward_referee.normalized() if toward_referee.length() > 0.01 else Vector3.ZERO
	_raise_target.global_position = (
		shoulder + Vector3(0.0, RAISED_HAND_ABOVE_SHOULDER_M, 0.0) + toward_referee * 0.08
	)
	_grip_target.global_position = (
		_raise_target.global_position - Vector3(0.0, GRIP_BELOW_HAND_M, 0.0) + toward_referee * 0.05
	)
	var back: Vector3 = -winner.global_basis.z
	_winner_pole.global_position = shoulder - toward_referee * 0.5 + back * 0.3
	var referee_shoulder: Vector3 = referee.rig.get_bone_world_position(
		"Bip %s UpperArm" % ("L" if side == "R" else "R")
	)
	_referee_pole.global_position = (
		referee_shoulder
		+ toward_referee * 0.3
		- referee.global_basis.z * 0.2
		+ Vector3(0.0, -0.4, 0.0)
	)


static func _make_ik(rig: FighterRig, side: String, target: Node3D, pole: Node3D) -> TwoBoneIK3D:
	var ik: TwoBoneIK3D = TwoBoneIK3D.new()
	ik.name = "RaiseArmIK"
	rig.skeleton.add_child(ik)
	ik.setting_count = 1
	ik.set_root_bone_name(0, "Bip %s UpperArm" % side)
	ik.set_middle_bone_name(0, "Bip %s Forearm" % side)
	ik.set_end_bone_name(0, "Bip %s Hand" % side)
	ik.set_target_node(0, ik.get_path_to(target))
	ik.set_pole_node(0, ik.get_path_to(pole))
	ik.influence = 0.0
	return ik


func _drop_ik() -> void:
	for ik: TwoBoneIK3D in [_winner_ik, _referee_ik]:
		if ik != null and is_instance_valid(ik):
			ik.queue_free()
	_winner_ik = null
	_referee_ik = null
