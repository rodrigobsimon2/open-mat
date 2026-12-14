class_name CareerWarmupLobby
extends Node3D
## The warm-up area between bouts (operator, 13/12/2026: "após a luta não volte
## para o menu e sim para a área de aquecimento para esperar o próximo bout"):
## the athlete waits in the event's own venue, stretches (Mixamo Arm and Neck
## Stretching) or sits on a bench (Mixamo Sitting), opens the bracket to go to the
## next bout, or leaves the event. At the IBJJF a podium athlete can walk
## to the staff with the clipboard and enter the Absolute for free; the ADCC
## Absolute was entered with the registration.
## After a bout he comes straight here in the arena he fought in, with no career
## screen and no music in between (operator 13/12/2026: "pode ir direto pra área de
## aquecimento também sem música").
## It is one walk from the mat to the way out, with one camera, the one that follows
## him: nothing here cuts or puts him somewhere else (operator 13/12/2026: "tem que ser
## tudo fluido sem troca de cenas ou camera"). He stretches where he stands, and he walks
## the last steps to the bench before he sits.
## Controls (DualSense only): LS walks, RS turns the camera, L1 opens the bracket over the
## arena, where ✕ starts the next bout (same day: "deixe l1 como see bracket"; "tá sempre
## voltando pro menu do career, tem que continuar na arena": no career screen in between),
## □ stretches (the arm, then
## the neck, one after the other), △ sits (near the bench; from farther the ring marks it),
## R1 marks the staff of the Absolute (IBJJF), ○ puts the ring back on the exit door, where
## ✕ leaves the event (operator 14/12/2026: "a interação para sair do evento é só lá").
## The screen lists none of them: only the ring's own prompt shows, where he stands in it
## (operator 13/12/2026: "tire todos esses comandos [...] tá sujando a tela").
## Example: if CareerWarmupLobby.due(session, summary): CareerWarmupLobby.start(session, hub)

const STRETCHES: PackedStringArray = ["MX_ARM_STRETCH", "MX_NECK_STRETCH"]
const SIT_CLIP: String = "MX_SIT_CHAIR"
const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const SIGN_PROMPT_FREE: String = "✕  ENTER THE ABSOLUTE · FREE"
const LEAVE_PROMPT: String = "✕  LEAVE THE EVENT"
const SIT_PROMPT: String = "✕  SIT"
## LS tilt that ends a stretch or gets him up from the bench.
const WALK_TILT: float = 0.5
## △ this close to the bench walks him the last steps by himself.
const SEAT_REACH_M: float = 1.6
const SEAT_STEP_SPEED: float = 0.6
const TURN_RAD_PER_SEC: float = 6.0
const BLEND_SEC: float = 0.4
## He gets up faster than the clip sits him down.
const STAND_UP_SPEED: float = 1.6
const BRACKET_RECT: Rect2 = Rect2(160.0, 90.0, 1600.0, 900.0)
## The venue's people and crowd keep moving while the bout's own arena is stopped. The
## patches under the fighters follow them too: stopped, they stayed on the mat where the
## two had shaken hands (operator 13/12/2026: "ficam duas marcas pretas no tatame").
const LIVE_CLASSES: PackedStringArray = ["VenueStaff", "Crowd", "IbjjfBackgroundBouts", "CornerCoaches", "ContactShade"]

var session: CareerSession
## The arena of the bout just fought; null builds the event's venue anew.
var arena: GrapplingArena
var way: VenueWalkway
var rig: FighterRig
## "walk", "stretch", "to_seat" (the last steps to the bench), "sit" or "stand_up".
var activity: String = "walk"
var stretch_index: int = 0
var left_event: bool = false
## The last bout's summary was not shown yet: leaving the event opens it.
var summary_pending: bool = false
var _spots: Dictionary = {}
var _status: Label
var _stroll: VenueStroll
var _notice: String = ""
## What ✕ at the ring does.
var _on_arrival: Callable
## The bracket over the arena (L1), while it is open.
var _bracket: CanvasLayer
## The camera of the bout he comes from: the walk's camera starts there.
var _view_from: Transform3D
var _has_view: bool = false


static func due(career: CareerSession, summary: CareerResults.Summary) -> bool:
	## After a bout the athlete goes to the warm-up area while the event goes on, when an
	## Absolute is to be fought or entered, or when he lost (his way out). A venue
	## without a walkway (the bowl) has none, and he does not come back once he left.
	if career.cup == null or summary == null or career.left_arena or not has_walkway(career):
		return false
	if summary.method == "forfeit":
		return false  # he already left
	return not summary.event_over or career.absolute_pending() or career.absolute_signup_open() or not summary.won


static func has_walkway(career: CareerSession) -> bool:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(career.event_id)
	return event != null and VenueWalkway.for_rules(BoutRules.named(event.ruleset)) != null


static func start(career: CareerSession, from: Node, bout_arena: GrapplingArena = null) -> CareerWarmupLobby:
	## `from` is the screen left behind. With the `bout_arena` just fought he stays in it
	## and walks off the mat; the bout's summary then waits for the way out of the event.
	var lobby: CareerWarmupLobby = CareerWarmupLobby.new()
	lobby.name = "CareerWarmupLobby"
	lobby.session = career
	lobby.arena = bout_arena
	lobby.summary_pending = bout_arena != null
	var tree: SceneTree = from.get_tree()
	tree.paused = false
	var view: Camera3D = tree.root.get_camera_3d()
	if bout_arena != null and view != null:
		lobby._view_from = view.global_transform
		lobby._has_view = true
	if bout_arena != null:
		bout_arena.get_parent().remove_child(bout_arena)
	else:
		from.queue_free()
	tree.root.add_child(lobby)
	tree.current_scene = lobby
	return lobby


func _ready() -> void:
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(get_tree())
	if soundtrack != null:
		soundtrack.fade_out()  # no menu music in the arena
	var from_bout: bool = arena != null
	_build_venue()
	_build_hud()
	_begin_walk(from_bout)
	_refresh_status()


func _build_venue() -> void:
	if arena == null:
		arena = _fresh_arena()
	arena.process_mode = Node.PROCESS_MODE_DISABLED
	add_child(arena)
	for layer: Node in arena.find_children("*", "CanvasLayer", true, false):
		(layer as CanvasLayer).hide()
	keep_venue_alive(arena)
	arena.fighter_b.hide()
	var referee: Node3D = arena.get_node_or_null("Referee") as Node3D
	if referee != null:
		referee.hide()
	way = VenueWalkway.for_rules(arena.event_rules())
	_spots = WarmupArea.player_spots(way)
	rig = arena.fighter_a
	RagdollBodies.restore_all(arena.ragdolls)
	var stands: Transform3D = rig.global_transform
	rig.get_parent().remove_child(rig)
	add_child(rig)
	rig.global_transform = stands
	rig.mode = FighterRig.Mode.WALK
	rig.anim_player.speed_scale = 1.0
	rig.show()
	MixamoMotion.install(rig)


static func keep_venue_alive(stopped_arena: Node) -> void:
	## The people of a stopped arena go on moving (LIVE_CLASSES).
	## Example: arena.process_mode = Node.PROCESS_MODE_DISABLED; keep_venue_alive(arena)
	for kind: String in LIVE_CLASSES:
		for node: Node in stopped_arena.find_children("*", kind, true, false):
			node.process_mode = Node.PROCESS_MODE_ALWAYS


func _fresh_arena() -> GrapplingArena:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var venue: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	venue.ruleset = event.ruleset
	venue.event_title = event.name
	venue.event_art = CareerCalendar.art_path(event)
	venue.opponent_ai = false
	venue.caf_profile = session.profile
	venue.career_profile_path = session.profile_path
	venue.blue_gym_id = session.state.active_gym_id
	return venue


func _build_hud() -> void:
	var layer: CanvasLayer = CanvasLayer.new()
	layer.layer = 10
	add_child(layer)
	_status = BroadcastStyle.label("", 28, Color.WHITE, true)
	_status.position = Vector2(80.0, 60.0)
	layer.add_child(_status)


func _begin_walk(from_bout: bool) -> void:
	## From where he stands on the mat he fought on (or, with no bout behind, in the warm-up
	## area), the camera coming from the bout's own.
	var here: Vector2 = Vector2(rig.global_position.x, rig.global_position.z)
	var facing: Vector2 = Vector2(sin(rig.global_rotation.y), cos(rig.global_rotation.y))
	if not from_bout:
		var spot: Vector3 = _spots["stretch"]
		here = Vector2(spot.x, spot.z)
		facing = _spots["chair_facing"]
	_stroll = VenueStroll.create(self, rig, way, here, facing, way.exit_mark, LEAVE_PROMPT)
	_stroll.arrived.connect(_arrived)
	_stroll.skipped.connect(_cancelled)
	_on_arrival = leave
	if _has_view:
		_stroll.camera.global_transform = _view_from


func _aim(goal: Vector2, prompt: String, on_arrival: Callable) -> void:
	_on_arrival = on_arrival
	_stroll.retarget(goal, prompt)


func _aim_at_exit() -> void:
	_aim(way.exit_mark, LEAVE_PROMPT, leave)


func _arrived() -> void:
	## ✕ at the ring: what the ring stood for; the walk goes on with the ring on the exit.
	var action: Callable = _on_arrival
	_aim_at_exit()
	action.call()
	if not left_event:
		_refresh_status()


func _cancelled() -> void:
	## ○: the ring back on the exit door, and he stops what he was doing.
	_aim_at_exit()
	if activity == "stretch":
		_walk_on()
	elif activity == "sit":
		stand_up()
	_refresh_status()


func _walk_on() -> void:
	activity = "walk"
	rig.anim_player.speed_scale = 1.0
	_stroll.hold = false
	_refresh_status()


func _wants_to_walk() -> bool:
	return PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y).length() > WALK_TILT


func clip_over() -> bool:
	## The clip he plays reached its end (its start, played backwards).
	var clip: Animation = rig.anim_player.get_animation(rig.current_clip())
	if activity == "stand_up":
		return rig.current_position() <= 0.05
	return not rig.anim_player.is_playing() or rig.current_position() >= clip.length - 0.05


func stretch() -> void:
	## □: loosens up where he stands, the arm and then the neck, one after the other; pressed
	## again, the next exercise at once. LS walks on.
	if activity == "stretch":
		_next_stretch()
	elif activity == "walk":
		activity = "stretch"
		stretch_index = 0
		_stroll.hold = true
		rig.anim_player.speed_scale = 1.0
		rig.play_clip(STRETCHES[stretch_index], false, BLEND_SEC)
		_refresh_status()


func _next_stretch() -> void:
	stretch_index = (stretch_index + 1) % STRETCHES.size()
	rig.play_clip(STRETCHES[stretch_index], false, BLEND_SEC)


func sit() -> void:
	## △: near the free bench he walks the last steps to it and sits; from farther away the
	## ring marks the bench (✕ there sits). Seated, he gets up.
	if activity == "sit":
		stand_up()
	elif activity in ["walk", "stretch"]:
		if near_seat():
			_go_sit()
		else:
			_walk_on()
			var mark: Vector3 = _spots["chair_mark"]
			_aim(Vector2(mark.x, mark.z), SIT_PROMPT, _go_sit)
	_refresh_status()


func near_seat() -> bool:
	var seat: Vector3 = _spots["chair"]
	return _stroll.ground_point().distance_to(Vector2(seat.x, seat.z)) <= SEAT_REACH_M


func _go_sit() -> void:
	activity = "to_seat"
	_stroll.hold = true


func _step_to_seat(delta: float) -> void:
	## Walks him to where the clip sits him on the bench, then turns his back to it.
	var seat: Vector3 = _spots["chair"]
	var gap: Vector2 = Vector2(seat.x, seat.z) - _stroll.ground_point()
	var facing: Vector2 = _spots["chair_facing"]
	var arrived: bool = gap.length() < 0.02
	var wanted: float = atan2(facing.x, facing.y) if arrived else atan2(gap.x, gap.y)
	var yaw: float = rotate_toward(rig.global_rotation.y, wanted, TURN_RAD_PER_SEC * delta)
	rig.global_rotation = Vector3(0.0, yaw, 0.0)
	rig.play_clip(VenueStroll.IDLE_CLIP if arrived else VenueStroll.WALK_CLIP, true, 0.25)
	rig.anim_player.speed_scale = 1.0 if arrived else SEAT_STEP_SPEED
	if not arrived:
		var reach: float = MixamoMotion.speed(VenueStroll.WALK_CLIP) * SEAT_STEP_SPEED * delta
		_stroll.stand_on(_stroll.ground_point() + gap.limit_length(reach))
	elif absf(angle_difference(yaw, wanted)) < 0.02:
		activity = "sit"
		rig.play_clip(SIT_CLIP, false, BLEND_SEC)  # sits down and stays seated
		_refresh_status()


func stand_up() -> void:
	## The sitting clip backwards, once he is seated.
	if activity != "sit" or not clip_over():
		return
	activity = "stand_up"
	rig.crossfade_to(SIT_CLIP, false, 0.0, true)
	rig.anim_player.speed_scale = STAND_UP_SPEED
	_refresh_status()


func _physics_process(delta: float) -> void:
	if bracket_open():
		return
	match activity:
		"stretch":
			if _wants_to_walk():
				_walk_on()
			elif clip_over():
				_next_stretch()
		"to_seat":
			_step_to_seat(delta)
		"sit":
			if _wants_to_walk():
				stand_up()
		"stand_up":
			if clip_over():
				_walk_on()


func can_continue() -> bool:
	## A next bout exists: the event goes on, or the Absolute begins.
	return session.cup != null and (not session.cup.finished() or session.absolute_pending())


func result_line() -> String:
	## The bout he just left, in a line (its full summary waits for the way out).
	var summary: CareerResults.Summary = session.last_summary
	if not summary_pending or summary == null:
		return ""
	var verdict: String = LocalText.message("WON BY %s" if summary.won else "LOST BY %s") % LocalText.message(summary.method.to_upper())
	return "%s  ·  +%d SP" % [verdict, summary.skill_points]


func _refresh_status() -> void:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var title: String = LocalText.message("WARM-UP AREA · %s") % event.name
	if can_continue() and session.cup.next_opponent() != null and not session.cup.finished():
		title += "  ·  " + LocalText.message("NEXT: %s") % LocalText.message(session.cup.round_title())
	var extras: PackedStringArray = [title]
	for extra: String in [result_line(), LocalText.message(_notice)]:
		if not extra.is_empty():
			extras.append(extra)
	_status.text = "  ·  ".join(extras)


func _unhandled_input(event: InputEvent) -> void:
	if not event is InputEventJoypadButton or not event.pressed:
		return
	get_viewport().set_input_as_handled()
	if bracket_open():
		_bracket_input((event as InputEventJoypadButton).button_index)
		return
	match (event as InputEventJoypadButton).button_index:
		JOY_BUTTON_X:
			stretch()
		JOY_BUTTON_Y:
			sit()
		JOY_BUTTON_LEFT_SHOULDER:
			if can_continue():
				see_bracket()
		JOY_BUTTON_RIGHT_SHOULDER:
			walk_to_registrar()


func bracket_open() -> bool:
	return _bracket != null


func see_bracket() -> void:
	## L1: the bracket over the arena, where ✕ starts the next bout; the Absolute begins first
	## when it is the next thing to fight.
	if bracket_open() or not can_continue():
		return
	if session.absolute_pending():
		session.begin_absolute()
	_bracket = CanvasLayer.new()
	_bracket.layer = 11
	add_child(_bracket)
	var dim: ColorRect = ColorRect.new()
	dim.color = UiTokens.SCRIM
	dim.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	_bracket.add_child(dim)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	stack.position = BRACKET_RECT.position
	stack.size = BRACKET_RECT.size
	_bracket.add_child(stack)
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var title: String = LocalText.message("TOURNAMENT BRACKET · %s · %s") % [event.name, LocalText.division(event.division(session.profile))]
	stack.add_child(CareerFifa.section(title, CareerStyle.BLUE, BRACKET_RECT.size.x))
	stack.add_child(CareerBracketView.create(session.cup, BRACKET_RECT.size - Vector2(0.0, 150.0)))
	var rival: CareerTournament.Entrant = session.cup.next_opponent()
	if rival != null:
		var line: String = LocalText.message("NEXT OPPONENT · %s") % LocalText.message(session.cup.round_title())
		stack.add_child(CareerFifa.text("%s  ·  %s  ·  %s" % [line, rival.name, rival.gym], 22, CareerStyle.TEXT, true))
	stack.add_child(CareerFifa.pad_prompt(["✕ STEP ON THE MAT", "○ BACK"], 22))
	_stroll.set_process_unhandled_input(false)
	_stroll.set_physics_process(false)


func close_bracket() -> void:
	if not bracket_open():
		return
	_bracket.queue_free()
	_bracket = null
	_stroll.set_process_unhandled_input(true)
	_stroll.set_physics_process(true)
	_refresh_status()  # the Absolute may have begun


func _bracket_input(button: JoyButton) -> void:
	if button == JOY_BUTTON_A:
		launch_next_bout()
	elif button in [JOY_BUTTON_B, JOY_BUTTON_LEFT_SHOULDER]:
		close_bracket()


func launch_next_bout() -> GrapplingArena:
	## ✕ on the bracket: straight into the next bout's arena, as CareerHub.launch_bout does.
	session.last_summary = null
	var next: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	session.setup_arena(next)
	next.play_pre_fight_intro = true
	CareerBoutExit.install(next, session)
	var tree: SceneTree = get_tree()
	tree.root.add_child(next)
	tree.current_scene = next
	queue_free()
	return next


func walk_to_registrar() -> void:
	## R1 (IBJJF): the ring on the staff with the clipboard, where ✕ enters the Absolute.
	if not session.absolute_signup_open():
		return
	if activity == "stretch":
		_walk_on()
	_aim(WarmupArea.registrar_mark(way), SIGN_PROMPT_FREE, _signed)


func _signed() -> void:
	if session.sign_absolute_at_arena():
		_notice = "ENTERED THE ABSOLUTE"


func leave() -> void:
	## ✕ at the exit door: out of the event. With bouts still ahead it counts as a forfeit; the
	## athlete goes on to the post-fight summary (or straight to the hub when he has seen it).
	left_event = true
	session.left_arena = true
	var base: String = session.division_event_id()
	if base in session.state.absolute_entries:  # an Absolute he walks away from is not kept in the save
		session.state.absolute_entries.remove_at(session.state.absolute_entries.find(base))
	var forfeited: bool = session.cup != null and not session.cup.finished()
	if forfeited:
		session.forfeit_rest()
	var with_summary: bool = forfeited or (summary_pending and session.last_summary != null)
	var hub: CareerHub = CareerHub.create(session, with_summary)
	var tree: SceneTree = get_tree()
	tree.root.add_child(hub)
	tree.current_scene = hub
	if not with_summary:
		hub.close_fight_day()
	queue_free()
