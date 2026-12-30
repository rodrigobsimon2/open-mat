class_name BoutCeremony
extends Node
## What closes a bout, as the original closes it (operator 29/12/2026: "pegue as comemorações que não
## usam a grade e o corte de câmera quando a luta acaba, bem como o clipe onde a mão é levantada"):
## the tap is held, the picture cuts, and the original's own scenes follow with the original's own
## cameras: the winner celebrates over the whole mat, the three stand in line for the announcement and
## the referee lifts the winner's arm (PostBoutScenes, CutsceneStage). Then the two
## wait at the line for the prompt and its optional gestures. The IBJJF and the ADCC go from the finish
## to the line, and the arm goes up seen from afar.
enum Phase { IDLE, STOPPAGE, SCENES, DONE }

const LIBRARY_PATH: String = "res://assets/motion_extra/ceremony.res"
## The finish and the tap are held for the length of the tap clip before the
## cut (operator 28/11/2026: "they split apart right away").
const STOP_SECONDS_MIN: float = 1.5
const STOP_SECONDS_MAX: float = 4.5
const DECISION_STOP_SECONDS: float = 0.6
## Separate anyway if the referee has not reached the fighters by then.
const STOP_TIMEOUT_SEC: float = 6.0
## At the line after the scenes: each fighter this far from the middle, the referee this far behind.
const LINE_SIDE_M: float = 1.0
const REFEREE_BACK_M: float = 1.8
const LINE_CLIP: String = "MX_BRIEFCASE_IDLE"
## The original holds these until the player presses a button, up to 38 s: ours are cut here (calibration).
## A celebration plays to its end.
const LONGEST_SEC: Dictionary = {PostBoutScenes.LINED_UP: 8.0, PostBoutScenes.ARM: 10.0, PostBoutScenes.BELT: 16.0}
## A press this soon after a cut was meant for the shot before.
const SKIP_AFTER_SEC: float = 0.4

var arena: GrapplingArena
var referee: Referee
var phase: Phase = Phase.IDLE
var elapsed: float = 0.0
var cut: SceneCut
var winner_camera: WinnerCamera
var finale: CeremonyFinale
var highlight := SubmissionHighlight.new()
var _was_finished: bool = false
## The scenes still to play (PostBoutScenes.playlist), and the one on the picture.
var playlist: Array[Dictionary] = []
var playing: Dictionary = {}
var stage: CutsceneStage
var card: ResultCard
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
## The handshake, only when asked for (shake_hands(); operator 20/12/2026: "vamos fazer o
## aperto de mão opcional").
var handshake: PostBoutHandshake
const REACTIONS: Dictionary = {JOY_BUTTON_Y: "MX_CLAPPING", JOY_BUTTON_B: "MX_RALLYING"}
var gesture := ""
var reaction := ""
## Who brings the belt of a UFC BJJ title bout, and the belt on the champion from then on.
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
	stage = CutsceneStage.create(self)
	card = ResultCard.create(self)
	_rng.randomize()
	if referee != null and arena.fight_camera != null:
		arena.fight_camera.referee_rig = referee.rig  # the stoppage is framed with him


func shows_submission_hud() -> bool:
	## The hold graphic stays up through the tap, then the ceremony clears it. No tap, no graphic.
	return phase == Phase.IDLE or (phase == Phase.STOPPAGE and arena.finish_method == "submission")


func fighters_apart() -> bool:
	## Standing on their own (arena slides them independently).
	return phase in [Phase.SCENES, Phase.DONE]


func plays_scene() -> bool:
	## A scene of the original is on: it places the people, and the scoreboard is off the picture.
	return phase == Phase.SCENES


func reset() -> void:
	highlight = SubmissionHighlight.new()
	phase = Phase.IDLE
	elapsed = 0.0
	handshake = null
	gesture = ""
	reaction = ""
	if belt_handover != null:
		belt_handover.queue_free()
		belt_handover = null
	_was_finished = false
	playlist.clear()
	_leave_scenes()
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
		_choose_scenes()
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
		Phase.SCENES:
			if stage.over():
				_next_scene()
			elif stage.done_with_referee():
				RefereeRest.stay(referee)
				stage.let_go_of_referee()


func _advance_stoppage() -> void:
	var wait: float = DECISION_STOP_SECONDS
	if arena.finish_method == "submission":
		if arena.hold_exit != null:  # still on the way to the tap
			elapsed = 0.0
			return
		wait = stop_seconds(_clip_length(arena.fighter_a, arena.fighter_a.current_clip()))
	var signalled: bool = referee == null or referee.stoppage_signalled()
	if elapsed >= wait and (signalled or elapsed >= STOP_TIMEOUT_SEC):
		if SubmissionHighlight.eligible(not arena.winner_red, arena.finish_method) and highlight.frames.size() >= 2:
			highlight.seal(arena)
			if DisplayServer.get_name() != "headless":
				SubmissionReplay.play(self, highlight)
		_begin_scenes()


static func stop_seconds(finish_clip_sec: float) -> float:
	## The tap plays to its end and the cut follows: held longer, the fighters
	## froze in the last frame of the tap (operator 29/11/2026: the loser "fica
	## no chão jogado"). Example: stop_seconds(2.6) -> 2.6
	return clampf(finish_clip_sec, STOP_SECONDS_MIN, STOP_SECONDS_MAX)


func _enter(next: Phase) -> void:
	phase = next
	elapsed = 0.0


func _choose_scenes() -> void:
	## Drawn as the bout ends, and read from the disk during the tap.
	var kind: String = str(arena.bout.result.get("kind", "")) if arena.bout != null else ""
	var judged: bool = kind in ["unanimous", "split", "majority", "championship", "referee"]
	# arena.finish_method only tells a disqualification in the ADCC (30/12/2026: the others celebrated it).
	var method: String = "dq" if kind == "dq" else arena.finish_method
	if PostBoutScenes.closes_plainly(arena.ruleset):
		playlist = PostBoutScenes.plain_playlist(method, judged, _rng)
	else:
		playlist = PostBoutScenes.playlist(method, judged, BeltHandover.title_bout(arena.ruleset), _rng)
	for shot: Dictionary in playlist:
		for key: String in ["scene", "line"]:
			if shot.has(key):
				ResourceLoader.load_threaded_request(CutsceneShot.path_of(shot[key]))


func _begin_scenes() -> void:
	arena.is_transitioning = false
	arena.hold_exit = null
	arena.standing_entry.cancel()
	if referee != null:
		CameraFade.hold(referee.rig, true)
	finale.light_from(stage.camera)
	_enter(Phase.SCENES)
	card.skip.show()
	_next_scene()
	cut.dip()


func _next_scene() -> void:
	## The original goes from one shot to the next in a cut.
	if playlist.is_empty():
		_close()
		return
	playing = playlist.pop_front()
	elapsed = 0.0
	var shot: CutsceneShot = _loaded(playing["scene"])
	var longest: float = LONGEST_SEC.get(playing["cast"], INF)
	var rigs: Dictionary = _people(playing["cast"])
	if referee != null:
		_place_referee(shot, rigs, longest)
	stage.play(shot, rigs, _about(rigs), longest)
	if playing.has("line"):
		_loser().visible = true
		stage.film_from_afar(_loser(), _loaded(playing["line"]))
	arena._clamp_fighters_above_tatame()
	_caption()


func _place_referee(shot: CutsceneShot, rigs: Dictionary, seconds: float) -> void:
	## Into his part of a shot, or in idle out of the way of a shot he has no part in.
	if referee.rig in rigs.values():
		referee.enter_scene()
		return
	var hips: Vector3 = referee.rig.get_bip_world_position()
	var winner: int = rigs.keys()[0]
	var spot: Vector2 = RefereeRest.out_of_the_way(shot, winner, seconds, Vector2(hips.x, hips.z))
	RefereeRest.wait_at(referee, spot, -spot)


static func _loaded(scene: int) -> CutsceneShot:
	## One that _choose_scenes asked for.
	return ResourceLoader.load_threaded_get(CutsceneShot.path_of(scene)) as CutsceneShot


func _people(cast: Dictionary) -> Dictionary:
	## {cast: rig} of a shot; whoever is not in it is off the picture.
	var roles: Dictionary = {PostBoutScenes.WINNER: _winner(), PostBoutScenes.LOSER: _loser()}
	if referee != null:
		roles[PostBoutScenes.REFEREE] = referee.rig
	if cast == PostBoutScenes.BELT:
		if belt_handover != null:
			belt_handover.queue_free()
		belt_handover = BeltHandover.begin(arena, _winner(), PostBoutScenes.BELTS[playing["scene"]])
		roles[PostBoutScenes.PRESENTER] = belt_handover.presenter
	var rigs: Dictionary = {}
	for number: int in cast:
		if roles.has(cast[number]):
			rigs[number] = roles[cast[number]]
	for rig: FighterRig in roles.values():
		rig.visible = rig in rigs.values()
	return rigs


func _about(rigs: Dictionary) -> int:
	## The cast a shot is about: the winner, or the taller of the two where both are in it.
	var fighters: Array = rigs.keys().filter(func(cast: int) -> bool: return cast < CutsceneStage.REFEREE)
	fighters.sort_custom(func(a: int, b: int) -> bool: return CutsceneStage.height_of(rigs[a]) > CutsceneStage.height_of(rigs[b]))
	return fighters[0]


func _caption() -> void:
	## The winner's name comes up with his arm, or with the belt.
	if playing["cast"] in [PostBoutScenes.ARM, PostBoutScenes.BELT]:
		_name_winner()


func _name_winner() -> void:
	if arena.bout == null:
		return
	var red: bool = arena.winner_red
	card.announce(arena.red_name if red else arena.blue_name, arena.red_country if red else arena.blue_country, arena.bout.how_it_ended(), red)


func _unhandled_input(event: InputEvent) -> void:
	if not plays_scene() or elapsed < SKIP_AFTER_SEC or not event.is_action_pressed(&"ui_accept"):
		return
	_next_scene()
	get_viewport().set_input_as_handled()


func _leave_scenes() -> void:
	playing = {}
	stage.stop()
	card.clear()
	if belt_handover != null:
		belt_handover.finish()
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		rig.visible = true
	if referee != null:
		referee.rig.visible = true
		referee.rig.transform = Transform3D.IDENTITY  # a scene moves the body away from the referee's own place
		CameraFade.hold(referee.rig, false)


func _close() -> void:
	## Back to our own camera, with the two at the line and the referee behind it.
	_leave_scenes()
	_enter(Phase.DONE)
	_stand(_winner(), LINE_SIDE_M)
	_stand(_loser(), -LINE_SIDE_M)
	var behind := Vector2(0.0, -REFEREE_BACK_M)
	if referee != null:
		referee.place(behind, Vector2.DOWN)
		referee.stand_at(behind, Vector2.DOWN)
	winner_camera.frame(_winner(), _loser(), Vector3(behind.x, 0.0, behind.y))
	finale.light_from(winner_camera)
	cut.dip()
	PostBoutClips.settle(_winner(), arena.finish_method == "draw")
	PostBoutClips.settle(_loser(), true)


func _stand(rig: FighterRig, x: float) -> void:
	## On his spot of the line, facing the camera, in the first frame of the wait.
	MixamoMotion.install(rig)
	rig.global_transform = Transform3D(Basis.IDENTITY, Vector3(x, 0.0, 0.0))
	rig.crossfade_to(LINE_CLIP, true, 0.0)
	rig.anim_player.seek(0.0, true)
	rig.blend_from_world([], 0.0)


func _advance_close(delta: float) -> void:
	elapsed += delta
	if not reaction.is_empty():
		_advance_reaction(delta)
	elif handshake != null:
		handshake.advance(delta)


func closed() -> bool:
	## The post-bout scene has played: the result can be taken away.
	return phase == Phase.DONE and reaction.is_empty() and (handshake == null or not handshake.shaking)


func can_shake() -> bool:
	return gesture.is_empty() and closed() and handshake == null


func shake_hands() -> void:
	## The optional handshake, once the scenes ended. Example: ceremony.shake_hands()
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


func can_react() -> bool:
	return gesture.is_empty() and closed()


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
