class_name BoutCeremony
extends Node
## What happens after the bout ends. The order follows the original game's
## post-bout code (REA post_bout_probe / post_bout2_probe, 28/11/2026,
## AGENTS.md). Submission finishes keep the tap and celebration.
## Decisions end after the walk-away and celebration. Draws end after the walk-away.
enum Phase { IDLE, STOPPAGE, SEPARATE, CELEBRATE, DONE }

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
## Time up: the walk-away clips last 8-10 s; celebrate before they finish.
const WALK_AWAY_MAX_SEC: float = 4.5
const CELEBRATION_MAX_SEC: float = 7.0
## After the arm raise the referee waits this far behind the line.
const REFEREE_BACK_M: float = 1.5

var arena: GrapplingArena
var referee: Referee
var phase: Phase = Phase.IDLE
var elapsed: float = 0.0
var celebration: String = ""
## What the loser plays after the cut.
var loser_clip: String = ""
var cut: SceneCut
var winner_camera: WinnerCamera
var finale: CeremonyFinale
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
var _was_finished: bool = false
var _separate_seconds: float = 0.0
## The referee lifts the winner's arm (WinnerArmRaise): what closes a bout with a winner.
var arm_raise: WinnerArmRaise
## The handshake, only when asked for (shake_hands(); operator 20/12/2026: "vamos fazer o
## aperto de mão opcional").
var handshake: PostBoutHandshake
## The original's belt scene (BeltHandover), in place of the arm raise of a UFC BJJ title bout.
var belt_handover: BeltHandover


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
	cut = SceneCut.create(self)
	winner_camera = WinnerCamera.create(self)
	finale = CeremonyFinale.create(self)
	if referee != null and arena.fight_camera != null:
		arena.fight_camera.referee_rig = referee.rig  # the stoppage is framed with him


func shows_submission_hud() -> bool:
	## The hold graphic stays up through the tap, then the ceremony clears it.
	return phase == Phase.IDLE or phase == Phase.STOPPAGE


func fighters_apart() -> bool:
	## Standing on their own (arena slides them independently).
	return phase in [Phase.SEPARATE, Phase.CELEBRATE, Phase.DONE]


func reset() -> void:
	phase = Phase.IDLE
	elapsed = 0.0
	celebration = ""
	loser_clip = ""
	handshake = null
	arm_raise = null
	if belt_handover != null:
		belt_handover.queue_free()
		belt_handover = null
	_was_finished = false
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
		_enter(Phase.STOPPAGE)
	_was_finished = finished
	if phase == Phase.DONE:
		_advance_close(delta)
		return
	if phase == Phase.IDLE:
		return
	elapsed += delta
	match phase:
		Phase.STOPPAGE:
			_advance_stoppage()
		Phase.SEPARATE:
			_advance_separate()
		Phase.CELEBRATE:
			_advance_celebrate()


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
	if arena.finish_method == "draw":
		_enter(Phase.DONE)
	else:
		_celebrate()


func _advance_celebrate() -> void:
	if elapsed < minf(_clip_length(_winner(), celebration), CELEBRATION_MAX_SEC):
		return
	_enter(Phase.DONE)


func _enter(next: Phase) -> void:
	phase = next
	elapsed = 0.0
	if next == Phase.DONE:
		_begin_close()


func _begin_close() -> void:
	## A winner: the arm raise. A draw has no arm to lift, and the two just wait.
	if arena.finish_method == "draw":
		PostBoutClips.settle(_winner(), true)
		PostBoutClips.settle(_loser(), true)
		return
	var camera: Camera3D = get_viewport().get_camera_3d()
	var seen_from: Vector3 = camera.global_position if camera != null else Vector3.ZERO
	arm_raise = WinnerArmRaise.begin(_winner(), _loser(), referee.rig if referee != null else null, seen_from)
	if referee != null:
		referee.hold_line(arm_raise.official_spot(), arm_raise.facing)


func _advance_close(delta: float) -> void:
	if arm_raise != null and not arm_raise.over:
		var waited: bool = arm_raise.walking
		arm_raise.advance(delta, referee == null or referee.line_held())
		if waited and not arm_raise.walking and BeltHandover.title_bout(arena.ruleset):
			_begin_belt_scene()
		elif waited and not arm_raise.walking and referee != null:
			referee.announce(arm_raise.announce_clip())
		if arm_raise.over:
			_after_raise()
	elif handshake != null:
		handshake.advance(delta)


func _after_raise() -> void:
	## He steps back out of the line. In a title bout he is in the belt scene.
	if referee != null and belt_handover == null:
		referee.stand_at(arm_raise.middle - arm_raise.facing * REFEREE_BACK_M, arm_raise.facing)


func _begin_belt_scene() -> void:
	## A title bout: with the two in line, the picture cuts to the original's belt scene,
	## which has its own arm raise (BeltHandover). The loser waits where he stands.
	arm_raise.over = true
	belt_handover = BeltHandover.begin(arena, _winner(), referee)
	cut.dip()


func closed() -> bool:
	## The post-bout scene has played: the result can be taken away.
	return phase == Phase.DONE and (arm_raise == null or arm_raise.over) and (handshake == null or not handshake.shaking) and (belt_handover == null or belt_handover.over())


func can_shake() -> bool:
	return closed() and handshake == null and belt_handover == null


func shake_hands() -> void:
	## The optional handshake, once the arm came down. Example: ceremony.shake_hands()
	if can_shake():
		handshake = PostBoutHandshake.begin(_winner(), _loser(), arena.finish_method == "draw")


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
	_cut_to_pose(winner, spot, away - spot, settle, false)
	_cut_to_pose(_loser(), away, spot - away, loser_clip, false)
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
	## Finish: chained from the settle clip. Decision: after the fighters separate,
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


static func _cut_to_pose(
	rig: FighterRig, spot: Vector2, facing: Vector2, clip: String, looped: bool = true
) -> void:
	## Put the fighter standing on `spot` in `clip`, with no blend (a cut).
	_put(rig, spot, facing)
	rig.crossfade_to(clip, looped, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world(rig.snapshot_world_pose(), 0.0)
