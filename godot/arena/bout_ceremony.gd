class_name BoutCeremony
extends Node
## What happens after the bout ends. The order follows the original game's
## post-bout code (REA post_bout_probe / post_bout2_probe, 28/11/2026,
## docs/cerimonia_pos_luta.md):
## - a finish (submission): only the winner gets up. He lowers his guard
##   (JB000/JB001) and that clip's last-frame event chains a random celebration
##   from JB051-JB056 (0x82c63b10 -> 0x82b96d70). Nothing in the code read so
##   far stands the loser up: he stays where he tapped;
## - time up (decision or draw): both walk away with different clips from
##   JB054-JB056, or wait in JB050_00/01 when there is no room (0x82b9e800);
##   after the announcement the winner celebrates with JB150/151/153/154/155
##   and the other plays JB100 (0x82e41f80 -> 0x82b96cc8).
## Phases: STOPPAGE (the tap plays out, referee rushes in) -> SEPARATE (the
## break above) -> CELEBRATE and REPLAY (finish only) -> ANNOUNCE (line-up,
## JA408, WinnerHandRaise) -> CELEBRATE (decision only) -> DONE.
## Prototype parts: timings, cameras, the replay, the line-up cut and where the
## winner stands up. The original "no room" test compares an angle
## (0x82d68000); here PostBoutClips.choose_clear() checks each clip's measured travel.
## Example: BoutCeremony.create(arena)

enum Phase { IDLE, STOPPAGE, SEPARATE, CELEBRATE, REPLAY, ANNOUNCE, DONE }

const LIBRARY_PATH: String = "res://assets/motion_extra/ceremony.res"
const REACTION_BLEND_SEC: float = 0.3
## The finish and the tap are held for the length of the tap clip before the
## cut (operator 28/11/2026: "they split apart right away").
const STOP_SECONDS_MIN: float = 1.5
const STOP_SECONDS_MAX: float = 4.5
const DECISION_STOP_SECONDS: float = 0.6
## Separate anyway if the referee has not reached the fighters by then.
const STOP_TIMEOUT_SEC: float = 6.0
const SEPARATE_BLEND_SEC: float = 0.9
## Time up: the walk-away clips last 8-10 s; the line-up cuts in earlier.
const WALK_AWAY_MAX_SEC: float = 4.5
const CELEBRATION_MAX_SEC: float = 7.0
const REPLAY_BEFORE_SEC: float = 4.0
const REPLAY_AFTER_SEC: float = 1.5
const REPLAY_SPEED: float = 0.6
const REPLAY_ORBIT_M: float = 3.0
const REPLAY_HEIGHT_M: float = 0.9
const REPLAY_TURN_RAD_PER_SEC: float = 0.25
## Announcement line-up around the bowl centre (referee frame: +Z towards camera).
## JA408 steps 0.52 m forward, so he ends just behind the fighters' line, and its
## hands reach the wrists of fighters 0.72 m to each side (WinnerHandRaise).
## The referee starts LINEUP_BACK_M behind the centre and JA408 steps him
## 0.52 m forward: the fighters' line is where he ends, so nobody stands in
## front of or behind the other (REA 29/11/2026: the original has no paired
## fighter clip for this; the bodies keep apart by their collision cylinders).
## Operator 30/11/2026 ("separe mais os atletas e posicione o juiz no meio
## como é feito no original"): WinnerHandRaise cancels the clip's forward step,
## so the referee stays on the line, a little behind the fighters
## (LINEUP_BACK_M), and they stand 0.85 m to each side.
const LINEUP_BACK_M: float = 0.0
const LINEUP_FRONT_M: float = 0.0
## "Perfect spacing" (operator 30/11/2026): each fighter stands where his hanging
## wrist in JB050_00 meets the referee's palm at the JA408 grip (YATR 212 at
## frame 23, hand pose 25 from frame 25). Palms relative to the referee's root
## at 0.45 s, measured on the rig (x = his left, y = towards the camera):
## left (0.29, 0.12), right (-0.27, 0.14). The spots are solved on the rigs in
## _held_spot, so no IK has to stretch an arm to reach (it did at 0.85 m).
const HOLD_PALM_LEFT: Vector2 = Vector2(0.29, 0.12)
const HOLD_PALM_RIGHT: Vector2 = Vector2(-0.27, 0.14)
## JB050_00 time when the referee grips: ANNOUNCE_DELAY_SEC + HOLD_AT 0.45 s.
const HOLD_WAIT_TIME: float = 1.65
const HELD_SIDE_M: float = 0.85
const WINNER_SIDE_M: float = 0.85
## A draw: nobody is held, they stand wider.
const LINEUP_SIDE_M: float = 0.9
const ANNOUNCE_DELAY_SEC: float = 1.2
const ANNOUNCE_CAMERA_M: float = 4.4
const ANNOUNCE_CAMERA_HEIGHT_M: float = 1.45

var arena: GrapplingArena
var referee: Referee
var phase: Phase = Phase.IDLE
var elapsed: float = 0.0
var recorder: ReplayRecorder = ReplayRecorder.new()
var celebration: String = ""
## What the loser plays after the cut.
var loser_clip: String = ""
var announce_clip: String = ""
var replay_camera: Camera3D
var announce_camera: Camera3D
var banner: CanvasLayer
var hand_raise: WinnerHandRaise
var cut: SceneCut
var winner_camera: WinnerCamera
var finale: CeremonyFinale
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
var _was_finished: bool = false
var _since_finish: float = 0.0
var _replay_cursor: float = 0.0
var _replay_range: Vector2i = Vector2i.ZERO
var _replay_angle: float = 0.0
var _announced: bool = false
var _separate_seconds: float = 0.0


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
	CinematicLens.apply(replay_camera, REPLAY_ORBIT_M)
	CinematicLens.apply(announce_camera, ANNOUNCE_CAMERA_M)
	hand_raise = WinnerHandRaise.create(self)
	cut = SceneCut.create(self)
	winner_camera = WinnerCamera.create(self)
	finale = CeremonyFinale.create(self)
	if referee != null and arena.fight_camera != null:
		arena.fight_camera.referee_rig = referee.rig  # the stoppage is framed with him
	banner = CeremonyFinale.make_replay_banner(self)


func _camera(node_name: String, fov: float) -> Camera3D:
	var camera: Camera3D = Camera3D.new()
	camera.name = node_name
	camera.fov = fov
	add_child(camera)
	return camera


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
	loser_clip = ""
	announce_clip = ""
	_announced = false
	_was_finished = false
	_since_finish = 0.0
	banner.visible = false
	hand_raise.end()
	finale.light_off()
	winner_camera.release()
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
			_advance_stoppage()
		Phase.SEPARATE:
			_advance_separate()
		Phase.CELEBRATE:
			_advance_celebrate()
		Phase.ANNOUNCE:
			_advance_announce()


func _advance_stoppage() -> void:
	var wait: float = DECISION_STOP_SECONDS
	if arena.finish_method == "submission":
		wait = stop_seconds(_clip_length(arena.fighter_a, arena.fighter_a.current_clip()))
	var signalled: bool = referee == null or referee.stoppage_signalled()
	if elapsed >= wait and (signalled or elapsed >= STOP_TIMEOUT_SEC):
		_separate()


static func stop_seconds(finish_clip_sec: float) -> float:
	## The tap plays to its end and the cut follows: held longer, the fighters
	## froze in the last frame of the tap (operator 29/11/2026: the loser "fica
	## no chão jogado"). Example: stop_seconds(2.6) -> 2.6
	return clampf(finish_clip_sec, STOP_SECONDS_MIN, STOP_SECONDS_MAX)


func _advance_separate() -> void:
	if elapsed < _separate_seconds:
		return
	if arena.finish_method == "submission":
		_celebrate()
	else:
		_announce()


func _advance_celebrate() -> void:
	if elapsed < minf(_clip_length(_winner(), celebration), CELEBRATION_MAX_SEC):
		return
	if arena.finish_method != "submission":
		phase = Phase.DONE
	elif recorder.frames.size() > 1:
		_start_replay()
	else:
		_announce()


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
	if arena.finish_method == "submission":
		_winner_gets_up()
	else:
		_both_walk_away()
	_enter(Phase.SEPARATE)


func _winner_gets_up() -> void:
	## Finish: a cut to both fighters standing, as in the original (its
	## end-of-bout state only has standing actions). The winner lowers his guard
	## (JB000/JB001) and the other backs away with his arms down, the action
	## 0x82b9e800 draws for the fighter without a result mark (JB054-JB056).
	var winner: FighterRig = _winner()
	var down: Vector2 = _floor(_loser().get_pelvis_world_position())
	var spot: Vector2 = PostBoutSpots.clear_spot(_floor(winner.get_pelvis_world_position()), down)
	var away: Vector2 = PostBoutSpots.loser_spot(spot, down)
	var settle: String = PostBoutClips.SETTLE_CLIPS[_rng.randi_range(
		0, PostBoutClips.SETTLE_CLIPS.size() - 1
	)]
	var facing: Transform3D = Transform3D(
		Basis(Vector3.UP, atan2((spot - away).x, (spot - away).y)), Vector3(away.x, 0.0, away.y)
	)
	loser_clip = PostBoutClips.choose_clear(
		facing, spot, PostBoutClips.WALK_AWAY_CLIPS, PostBoutClips.WAIT_CLIPS[1], _rng
	)
	_stand_in_line(winner, spot, away - spot, settle, false)
	_stand_in_line(_loser(), away, spot - away, loser_clip, false)
	_separate_seconds = _clip_length(winner, settle)
	var aside: Vector2 = PostBoutSpots.aside_spot(
		spot, away, _floor(arena.fight_camera.global_position)
	)
	if referee != null:
		aside = PostBoutSpots.aside_spot(spot, away, _floor(referee.global_position))
		referee.stand_at(aside)
	winner_camera.frame(winner, _loser(), Vector3(aside.x, 0.0, aside.y))
	finale.light_from(winner_camera)
	cut.dip()


func _both_walk_away() -> void:
	## Time up: each takes a different walk-away clip; waits in place without room.
	var a: Vector2 = _floor(arena.fighter_a.get_pelvis_world_position())
	var b: Vector2 = _floor(arena.fighter_b.get_pelvis_world_position())
	var axis: Vector2 = (b - a).normalized() if a.distance_to(b) > 0.2 else Vector2.RIGHT
	var first: String = _walk_away(arena.fighter_a, a, axis, b, "")
	_walk_away(arena.fighter_b, b, -axis, a, first)
	_separate_seconds = WALK_AWAY_MAX_SEC
	if referee != null:
		referee.stand_at(PostBoutSpots.aside_spot(a, b, _floor(referee.global_position)))


func _walk_away(
	rig: FighterRig, spot: Vector2, facing: Vector2, other: Vector2, taken: String
) -> String:
	var frame: Transform3D = Transform3D(
		Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, 0.0, spot.y)
	)
	var pool: PackedStringArray = PackedStringArray()
	for clip: String in PostBoutClips.WALK_AWAY_CLIPS:
		if clip != taken:
			pool.append(clip)
	var fallback: String = (
		PostBoutClips.WAIT_CLIPS[1]
		if taken == PostBoutClips.WAIT_CLIPS[0]
		else PostBoutClips.WAIT_CLIPS[0]
	)
	var clip: String = PostBoutClips.choose_clear(frame, other, pool, fallback, _rng)
	_stand_up(rig, spot, facing, clip)
	return clip


func _stand_up(rig: FighterRig, spot: Vector2, facing: Vector2, clip: String) -> void:
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	_put(rig, spot, facing)
	rig.crossfade_to(clip, false, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world(visible, SEPARATE_BLEND_SEC)


static func _put(rig: FighterRig, spot: Vector2, facing: Vector2) -> void:
	var y: float = rig.global_position.y
	rig.global_transform = Transform3D(
		Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, y, spot.y)
	)


func _celebrate() -> void:
	## Finish: chained from the settle clip. Decision: after the announcement,
	## while the other fighter plays JB100.
	var winner: FighterRig = _winner()
	var submission: bool = arena.finish_method == "submission"
	var pool: PackedStringArray = PostBoutClips.without(
		(
			PostBoutClips.SUBMISSION_CELEBRATIONS
			if submission
			else PostBoutClips.DECISION_CELEBRATIONS
		),
		loser_clip
	)
	celebration = PostBoutClips.choose_clear(
		winner.global_transform, _floor(_loser().get_pelvis_world_position()), pool, pool[0], _rng
	)
	_react(winner, celebration, false)
	if not submission:
		loser_clip = PostBoutClips.DECISION_LOSER_CLIP
		_react(_loser(), loser_clip, false)
	_enter(Phase.CELEBRATE)


static func _react(rig: FighterRig, clip: String, looped: bool) -> void:
	## Start `clip` from its first frame, blending from the pose on screen.
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	rig.crossfade_to(clip, looped, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world(visible, REACTION_BLEND_SEC)


func _start_replay() -> void:
	_enter(Phase.REPLAY)
	recorder.freeze()
	_replay_range = recorder.window(REPLAY_BEFORE_SEC, REPLAY_AFTER_SEC)
	_replay_cursor = float(_replay_range.x)
	_replay_angle = 0.0
	if referee != null:
		referee.hold = true
	replay_camera.current = true
	finale.light_off()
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
	# Inside the camera room and over the ramp: the orbit went out past the rim
	# and filmed the outside of the bowl (capture 29/11/2026).
	replay_camera.global_position = arena.fight_camera.safe_position(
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
	var toward_camera: Vector2 = _camera_direction()
	if referee != null:
		referee.place(-toward_camera * LINEUP_BACK_M, toward_camera)
	_line_up(toward_camera)
	_frame_announcement(toward_camera)
	# Nobody's hand goes up after a draw.
	_announced = arena.finish_method == "draw"


func _camera_direction() -> Vector2:
	if arena.fight_camera == null:
		return Vector2(0.0, 1.0)
	var from_camera: Vector2 = _floor(arena.fight_camera.global_position)
	return from_camera.normalized() if from_camera.length() > 0.5 else Vector2(0.0, 1.0)


func _line_up(toward_camera: Vector2) -> void:
	## Both wait in the original JB050 (actions 902/903). The guard comes down once
	## (frames 0-30) and the idle loops on the clip's YATR window (events 0/1,
	## AnimationCycle). Both use JB050_00, the one with the arms hanging: in
	## JB050_01 the hands are clasped in front at 1.2 m and the referee's grip
	## at hip height cannot reach them (measured 30/11/2026).
	var left: Vector2 = Vector2(toward_camera.y, -toward_camera.x)  # referee +X (his left)
	var wait: String = PostBoutClips.WAIT_CLIPS[0]
	if arena.finish_method == "draw":
		_stand_in_line(_winner(), left * LINEUP_SIDE_M, toward_camera, wait, true)
		_stand_in_line(_loser(), -left * LINEUP_SIDE_M, toward_camera, wait, true)
		return
	var winner_spot: Vector2 = _held_spot(_winner(), wait, HOLD_PALM_LEFT, toward_camera)
	var loser_spot: Vector2 = _held_spot(_loser(), wait, HOLD_PALM_RIGHT, toward_camera)
	_stand_in_line(_winner(), winner_spot, toward_camera, wait, true)
	_stand_in_line(_loser(), loser_spot, toward_camera, wait, true)


static func _held_spot(rig: FighterRig, clip: String, palm: Vector2, toward_camera: Vector2) -> Vector2:
	## Where to stand so the hand nearer the referee hangs exactly on his palm at
	## the grip. Example: winner -> about (0.67, 0.16) in the referee's frame.
	var left: Vector2 = Vector2(toward_camera.y, -toward_camera.x)
	var target: Vector2 = left * palm.x + toward_camera * palm.y
	_put(rig, Vector2.ZERO, toward_camera)
	rig.pose_clip_at(clip, true, HOLD_WAIT_TIME)
	# The hand on the referee's side is the inner one: the winner (on his left)
	# offers the hand with the smallest left coordinate, the loser the largest.
	var best: Vector2 = Vector2.ZERO
	var best_side: float = INF
	for side: String in ["L", "R"]:
		var hand: Vector2 = _floor(rig.get_bone_world_position("Bip %s Hand" % side))
		var inward: float = hand.dot(left) * signf(palm.x)
		if inward < best_side:
			best_side = inward
			best = hand
	return target - best


static func _stand_in_line(
	rig: FighterRig, spot: Vector2, facing: Vector2, clip: String, looped: bool = true
) -> void:
	## Put the fighter standing on `spot` in `clip`, with no blend (a cut).
	_put(rig, spot, facing)
	rig.crossfade_to(clip, looped, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world(rig.snapshot_world_pose(), 0.0)


func _frame_announcement(toward_camera: Vector2) -> void:
	var forward: Vector3 = Vector3(toward_camera.x, 0.0, toward_camera.y)
	announce_camera.global_position = (
		forward * ANNOUNCE_CAMERA_M + Vector3(0.0, ANNOUNCE_CAMERA_HEIGHT_M, 0.0)
	)
	announce_camera.look_at(Vector3(0.0, 1.3, 0.0) + forward * 0.2)
	announce_camera.current = true
	finale.light_from(announce_camera)


func _advance_announce() -> void:
	if not _announced and elapsed >= ANNOUNCE_DELAY_SEC and referee != null:
		_announced = true
		announce_clip = referee.announce()
		hand_raise.begin(_winner(), _loser(), referee.rig, announce_clip)
	if not hand_raise.active():
		if _announced and elapsed > ANNOUNCE_DELAY_SEC + 6.0:
			phase = Phase.DONE
		return
	if referee.rig.current_clip() == announce_clip:
		hand_raise.update(referee.rig.current_position())
	elif elapsed > ANNOUNCE_DELAY_SEC + 1.0:
		hand_raise.end()
		_after_announcement()


func _after_announcement() -> void:
	## Hand down: the winner celebrates and the other walks off, after a finish
	## as after a decision (CeremonyFinale.cheer).
	celebration = finale.cheer(_winner(), _loser(), _rng)
	loser_clip = PostBoutClips.DECISION_LOSER_CLIP
	phase = Phase.DONE
