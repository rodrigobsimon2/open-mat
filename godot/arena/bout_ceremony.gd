class_name BoutCeremony
extends Node
## Keep the tap, cut to separate recoveries and walk into the announcement line.
enum Phase { IDLE, STOPPAGE, SEPARATE, DONE }

const LIBRARY_PATH: String = "res://assets/motion_extra/ceremony.res"
## The finish and the tap are held for the length of the tap clip before the
## cut (operator 28/11/2026: "they split apart right away").
const STOP_SECONDS_MIN: float = 1.5
const STOP_SECONDS_MAX: float = 4.5
const DECISION_STOP_SECONDS: float = 0.6
## Separate anyway if the referee has not reached the fighters by then.
const STOP_TIMEOUT_SEC: float = 6.0
## After the arm raise the referee waits this far behind the line.
const REFEREE_BACK_M: float = 1.5

var arena: GrapplingArena
var referee: Referee
var phase: Phase = Phase.IDLE
var elapsed: float = 0.0
var cut: SceneCut
var winner_camera: WinnerCamera
var finale: CeremonyFinale
var highlight := SubmissionHighlight.new()
var _was_finished: bool = false
var _separate_seconds: float = 0.0
## The referee lifts the winner's arm (WinnerArmRaise): what closes a bout with a winner.
var arm_raise: WinnerArmRaise
## The handshake, only when asked for (shake_hands(); operator 20/12/2026: "vamos fazer o
## aperto de mão opcional").
var handshake: PostBoutHandshake
const REACTIONS: Dictionary = {JOY_BUTTON_Y: "MX_CLAPPING", JOY_BUTTON_B: "MX_RALLYING"}
var gesture := ""
var reaction := ""
## The original's belt scene (BeltHandover), in place of the arm raise of a UFC BJJ title bout.
var belt_handover: BeltHandover


static func create(owner_arena: GrapplingArena) -> BoutCeremony:
	var ceremony: BoutCeremony = BoutCeremony.new()
	ceremony.name = "BoutCeremony"
	ceremony.arena = owner_arena
	owner_arena.add_child(ceremony)
	return ceremony


func _ready() -> void:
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
	return phase in [Phase.SEPARATE, Phase.DONE]


func reset() -> void:
	highlight = SubmissionHighlight.new()
	phase = Phase.IDLE
	elapsed = 0.0
	handshake = null
	gesture = ""
	reaction = ""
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
	var fighting := phase == Phase.IDLE and not arena.interval and (arena.intro == null or not arena.intro.active())
	if (fighting or phase == Phase.STOPPAGE) and arena.fight_camera != null and not arena.practice:
		highlight.sample(arena, delta)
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


func _advance_stoppage() -> void:
	var wait: float = DECISION_STOP_SECONDS
	if arena.finish_method == "submission":
		wait = stop_seconds(_clip_length(arena.fighter_a, arena.fighter_a.current_clip()))
	var signalled: bool = referee == null or referee.stoppage_signalled()
	if elapsed >= wait and (signalled or elapsed >= STOP_TIMEOUT_SEC):
		if SubmissionHighlight.eligible(not arena.winner_red, arena.finish_method) and highlight.frames.size() >= 2:
			highlight.seal(arena)
			if DisplayServer.get_name() != "headless":
				SubmissionReplay.play(self, highlight)
		_separate()


static func stop_seconds(finish_clip_sec: float) -> float:
	## The tap plays to its end and the cut follows: held longer, the fighters
	## froze in the last frame of the tap (operator 29/11/2026: the loser "fica
	## no chão jogado"). Example: stop_seconds(2.6) -> 2.6
	return clampf(finish_clip_sec, STOP_SECONDS_MIN, STOP_SECONDS_MAX)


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
	elif not reaction.is_empty():
		_advance_reaction(delta)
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
	return phase == Phase.DONE and reaction.is_empty() and (arm_raise == null or arm_raise.over) and (handshake == null or not handshake.shaking) and (belt_handover == null or belt_handover.over())


func can_shake() -> bool:
	return gesture.is_empty() and closed() and handshake == null and belt_handover == null


func shake_hands() -> void:
	## The optional handshake, once the arm came down. Example: ceremony.shake_hands()
	if can_shake():
		handshake = PostBoutHandshake.begin(_winner(), _loser(), arena.finish_method == "draw")
		if handshake != null:
			gesture = "shake"


func _winner() -> FighterRig:
	return arena.fighter_b if arena.winner_red else arena.fighter_a


func _loser() -> FighterRig:
	return arena.fighter_a if arena.winner_red else arena.fighter_b


static func _clip_length(rig: FighterRig, clip: String) -> float:
	if rig == null or not rig.has_clip(clip):
		return 0.0
	return rig.anim_player.get_animation(clip).length


func _separate() -> void:
	# The original has no paired post-tap release. Cut across the disengagement
	# instead of interpolating intertwined limbs to two unrelated walking poses.
	arena.is_transitioning = false
	arena.standing_entry.cancel()
	_separate_seconds = 0.6
	_recover(arena.fighter_a, -1.35)
	_recover(arena.fighter_b, 1.35)
	var behind := Vector2(0.0, -1.8)
	if referee != null:
		referee.place(behind, Vector2.DOWN)
		referee.stand_at(behind, Vector2.DOWN)
	winner_camera.frame(_winner(), _loser(), Vector3(behind.x, 0.0, behind.y))
	finale.light_from(winner_camera)
	cut.dip()
	_enter(Phase.SEPARATE)


func _recover(rig: FighterRig, x: float) -> void:
	MixamoMotion.install(rig)
	var hips := rig.get_pelvis_world_position()
	var head := rig.get_head_world_position()
	var clip := WinnerArmRaise.LINE_CLIP
	if hips.y < 0.7 or head.y < 1.1:
		# Shoulder line crossed with the spine gives the front of the chest.
		var across := rig.get_bone_world_position("Bip L UpperArm") - rig.get_bone_world_position("Bip R UpperArm")
		clip = "MX_SITUP_END" if across.cross(head - hips).y > 0.0 else "MX_PUSH_UP_END"
		_separate_seconds = maxf(_separate_seconds, _clip_length(rig, clip))
	rig.global_transform = Transform3D(Basis.IDENTITY, Vector3(x, 0.0, 0.0))
	rig.crossfade_to(clip, clip == WinnerArmRaise.LINE_CLIP, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world([], 0.0)


func _advance_separate() -> void:
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		var clip := rig.current_clip()
		if clip != WinnerArmRaise.LINE_CLIP and elapsed >= _clip_length(rig, clip) - 0.12:
			rig.play_clip(WinnerArmRaise.LINE_CLIP, true, 0.24)
	if elapsed >= _separate_seconds:
		_enter(Phase.DONE)


func can_react() -> bool:
	# The title scene still owns the champion and the belt behind its prompt.
	return gesture.is_empty() and closed() and belt_handover == null


func react(button: int) -> void:
	if not can_react() or not REACTIONS.has(button):
		return
	var athlete := arena.fighter_a
	var clip: String = REACTIONS[button]
	if not athlete.has_clip(clip):
		return
	gesture = "clap" if button == JOY_BUTTON_Y else "rally"
	reaction = clip
	athlete.restart_blended(clip, false, 0.22)


func _advance_reaction(delta: float) -> void:
	var athlete := arena.fighter_a
	# Turn to the crowd.
	var facing := winner_camera.global_position - athlete.global_position
	athlete.global_rotation.y = rotate_toward(athlete.global_rotation.y, atan2(facing.x, facing.z), 4.0 * delta)
	if athlete.current_clip() != reaction or athlete.current_position() >= _clip_length(athlete, reaction) - 0.08:
		reaction = ""
		PostBoutClips.settle(athlete, arena.winner_red or arena.finish_method == "draw")
