class_name CareerWarmupLobby
extends Node3D
## The warm-up area between bouts (operator, 13/12/2026: "após a luta não volte
## para o menu e sim para a área de aquecimento para esperar o próximo bout"):
## the athlete waits in the event's own venue, stretches (Mixamo Arm and Neck
## Stretching) or sits on a bench (Mixamo Sitting), simulates the time up to
## the next bout, or leaves the event. At the IBJJF a podium athlete can walk
## to the staff with the clipboard and enter the Absolute for free; the ADCC
## Absolute was entered with the registration.
## After a bout he comes straight here in the arena he fought in, with no career
## screen and no music in between, and walks from the mat to the warm-up area
## (operator 13/12/2026: "pode ir direto pra área de aquecimento também sem música").
## Controls (DualSense only), all of them also while he walks: ✕ wait for the next bout
## (1 min), L1 skip the wait, □ stretch where he stands, △ sit, R1 sign up (IBJJF), LS walks
## him off toward the exit door, where ✕ leaves the event (operator 14/12/2026: "a interação
## para sair do evento é só lá", "eu quero ir andando até a saída"); ○ on the way comes back.
## Example: if CareerWarmupLobby.due(session, summary): CareerWarmupLobby.start(session, hub)

const STRETCHES: PackedStringArray = ["MX_ARM_STRETCH", "MX_NECK_STRETCH"]
const SIT_CLIP: String = "MX_SIT_CHAIR"
const IDLE_CLIP: String = "MX_IDLE"
const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
## He sits a little forward of the bench's centre.
const SIT_FORWARD_M: float = 0.06
## The wait between bouts lasts a minute (operator 13/12/2026); L1 skips it.
const WAIT_SECONDS: float = 60.0
const SIGN_PROMPT_FREE: String = "✕  ENTER THE ABSOLUTE · FREE"
const LEAVE_PROMPT: String = "✕  LEAVE THE EVENT"
const WARMUP_PROMPT: String = "✕  WARM UP"
## LS tilt that starts the walk.
const WALK_TILT: float = 0.5
## The venue's people and crowd keep moving while the bout's own arena is stopped.
const LIVE_CLASSES: PackedStringArray = ["VenueStaff", "Crowd", "IbjjfBackgroundBouts", "CornerCoaches"]

enum Mode { MENU, WALKING, WAITING }

var session: CareerSession
## The arena of the bout just fought; null builds the event's venue anew.
var arena: GrapplingArena
var way: VenueWalkway
var rig: FighterRig
var mode: Mode = Mode.MENU
## "idle", "stretch" or "sit".
var activity: String = "idle"
var stretch_index: int = 0
var left_event: bool = false
## The last bout's summary was not shown yet: leaving the event opens it.
var summary_pending: bool = false
var _spots: Dictionary = {}
var _camera: Camera3D
var _prompt: RichTextLabel
var _status: Label
var _stroll: VenueStroll
var _contact: MatContact
var _wait: float = 0.0
var _notice: String = ""
## The minute keeps running while he walks.
var _wait_running: bool = false
## Where he stands when he is not walking, and where he looks.
var _spot: Vector3
var _facing: Vector2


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
	_build_camera_and_hud()
	_spot = _spots["stretch"]
	_facing = _spots["chair_facing"]
	if from_bout:
		_walk_off_the_mat()
	else:
		_stand_idle()
	_refresh_prompt()


func _build_venue() -> void:
	if arena == null:
		arena = _fresh_arena()
	arena.process_mode = Node.PROCESS_MODE_DISABLED
	add_child(arena)
	for layer: Node in arena.find_children("*", "CanvasLayer", true, false):
		(layer as CanvasLayer).hide()
	for kind: String in LIVE_CLASSES:
		for node: Node in arena.find_children("*", kind, true, false):
			node.process_mode = Node.PROCESS_MODE_ALWAYS
	arena.fighter_b.hide()
	var referee: Node3D = arena.get_node_or_null("Referee") as Node3D
	if referee != null:
		referee.hide()
	way = VenueWalkway.for_rules(arena.event_rules())
	_spots = WarmupArea.player_spots(way)
	rig = arena.fighter_a
	RagdollBodies.restore_all(arena.ragdolls)
	rig.get_parent().remove_child(rig)
	add_child(rig)
	rig.mode = FighterRig.Mode.WALK
	rig.anim_player.speed_scale = 1.0
	rig.show()
	MixamoMotion.install(rig)
	_contact = MatContact.new(rig)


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


func _build_camera_and_hud() -> void:
	_camera = Camera3D.new()
	_camera.name = "LobbyCamera"
	_camera.fov = 50.0
	add_child(_camera)
	_camera.make_current()
	var layer: CanvasLayer = CanvasLayer.new()
	layer.layer = 10
	add_child(layer)
	_status = BroadcastStyle.label("", 28, Color.WHITE, true)
	_status.position = Vector2(80.0, 60.0)
	layer.add_child(_status)
	_prompt = PadGlyphs.rich("", 22, Color.WHITE, BroadcastStyle.font(true))
	_prompt.position = Vector2(80.0, 985.0)
	_prompt.size = Vector2(1760.0, 55.0)
	layer.add_child(_prompt)


func _walk_off_the_mat() -> void:
	## From the centre of the mat he fought on to the warm-up area; ✕ in the ring or ○ puts him there.
	var goal: Vector3 = _spots["stretch"]
	_begin_stroll(Vector2.ZERO, Vector2(goal.x, goal.z).normalized(), Vector2(goal.x, goal.z), WARMUP_PROMPT, _back_to_menu)


func _begin_stroll(from: Vector2, facing: Vector2, goal: Vector2, prompt: String, on_arrival: Callable) -> void:
	mode = Mode.WALKING
	activity = "idle"
	_stroll = VenueStroll.create(self, rig, way, from, facing, goal, prompt)
	_stroll.arrived.connect(on_arrival, CONNECT_ONE_SHOT)
	_stroll.skipped.connect(_back_to_menu, CONNECT_ONE_SHOT)


func _stop_where_he_is() -> void:
	## Ends the walk on the spot: what he does next, he does there.
	if _stroll == null:
		return
	var ground: Vector2 = _stroll.ground_point()
	var yaw: float = rig.global_rotation.y
	_spot = Vector3(ground.x, way.floor_y(ground), ground.y)
	_facing = Vector2(sin(yaw), cos(yaw))
	_end_stroll()


func _end_stroll() -> void:
	if _stroll != null:
		_stroll.queue_free()
		_stroll = null
	rig.anim_player.speed_scale = 1.0
	mode = Mode.WAITING if _wait_running else Mode.MENU
	_camera.make_current()


func _stand_at(spot: Vector3, facing: Vector2, clip: String, looped: bool = true) -> void:
	rig.global_rotation = Vector3(0.0, atan2(facing.x, facing.y), 0.0)
	rig.global_position = spot
	rig.play_clip(clip, looped, 0.3)
	rig.advance_pose(0.0)
	var floor_y: float = spot.y
	rig.global_position.y = 0.0
	rig.global_position.y = floor_y + _contact.lift()
	_frame_camera(spot, facing)


func _frame_camera(spot: Vector3, facing: Vector2) -> void:
	## Three-quarter view from the side he faces, looking back at him.
	var front: Vector3 = Vector3(facing.x, 0.0, facing.y)
	var side: Vector3 = front.cross(Vector3.UP)
	_camera.global_position = spot + front * 3.2 + side * 1.6 + Vector3(0.0, 1.5, 0.0)
	_camera.look_at(spot + Vector3(0.0, 1.0, 0.0))


func _stand_idle() -> void:
	activity = "idle"
	_stand_at(_spot, _facing, IDLE_CLIP)


func stretch() -> void:
	## □: loosens up where he stands; pressed again, the next exercise.
	_stop_where_he_is()
	if activity == "sit":
		_spot = _spots["stretch"]
		_facing = _spots["chair_facing"]
	stretch_index = (stretch_index + 1) % STRETCHES.size() if activity == "stretch" else stretch_index
	activity = "stretch"
	_stand_at(_spot, _facing, STRETCHES[stretch_index])
	_refresh_prompt()


func sit() -> void:
	## △: onto the free bench of the warm-up area; pressed again, he gets up.
	_end_stroll()
	if activity == "sit":
		_spot = _spots["stretch"]
		_facing = _spots["chair_facing"]
		_stand_idle()
		_refresh_prompt()
		return
	activity = "sit"
	var seat: Vector3 = _spots["chair"]
	var front: Vector2 = _spots["chair_facing"]
	_stand_at(seat + Vector3(front.x, 0.0, front.y) * SIT_FORWARD_M, front, SIT_CLIP, false)  # sits down and stays seated
	_refresh_prompt()


func next_label() -> String:
	return "WAIT FOR THE ABSOLUTE" if session.absolute_pending() else "WAIT FOR THE NEXT BOUT"


func remaining_seconds() -> float:
	return maxf(0.0, WAIT_SECONDS - _wait)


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


func _refresh_prompt() -> void:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var title: String = LocalText.message("WARM-UP AREA · %s") % event.name
	if can_continue() and session.cup.next_opponent() != null and not session.cup.finished():
		title += "  ·  " + LocalText.message("NEXT: %s") % LocalText.message(session.cup.round_title())
	if _wait_running:
		title += "  ·  " + LocalText.message("NEXT BOUT IN %d:%02d") % [int(remaining_seconds()) / 60, int(remaining_seconds()) % 60]
	var extras: PackedStringArray = [title]
	for extra: String in [result_line(), LocalText.message(_notice)]:
		if not extra.is_empty():
			extras.append(extra)
	_status.text = "  ·  ".join(extras)
	var parts: PackedStringArray = []
	if can_continue() and not _wait_running:
		parts.append("✕  %s" % LocalText.label(next_label()))
	if can_continue():
		parts.append("L1  %s" % LocalText.label("SKIP TO THE NEXT BOUT"))
	parts.append("□  %s" % LocalText.label("STRETCH"))
	parts.append("△  %s" % LocalText.label("STAND UP" if activity == "sit" else "SIT"))
	if session.absolute_signup_open():
		parts.append("R1  %s" % LocalText.label("SIGN UP FOR THE ABSOLUTE"))
	if mode == Mode.WALKING:
		parts.append("○  %s" % LocalText.label("BACK TO THE WARM-UP"))
	else:
		parts.append("LS  %s" % LocalText.label("WALK TO THE EXIT"))
	PadGlyphs.set_text(_prompt, "   ".join(parts))  # drawn DualSense glyphs


func _unhandled_input(event: InputEvent) -> void:
	if not event is InputEventJoypadButton or not event.pressed:
		return
	get_viewport().set_input_as_handled()
	match (event as InputEventJoypadButton).button_index:
		JOY_BUTTON_A:
			_on_next()
		JOY_BUTTON_X:
			stretch()
		JOY_BUTTON_Y:
			sit()
		JOY_BUTTON_LEFT_SHOULDER:
			if can_continue():
				go_to_next_bout()
		JOY_BUTTON_RIGHT_SHOULDER:
			walk_to_registrar()


func _on_next() -> void:
	## ✕: the minute of waiting begins; he can keep walking, stretching or sitting meanwhile.
	if _wait_running or not can_continue():
		return
	_wait_running = true
	_wait = 0.0
	if mode == Mode.MENU:
		mode = Mode.WAITING
	_refresh_prompt()


func _process(delta: float) -> void:
	if _stroll == null:
		rig.advance_pose(delta)  # walking, the stroll advances him: twice a frame he ran (operator 13/12/2026)
		if PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y).length() > WALK_TILT:
			walk_to_exit()
	if not _wait_running:
		return
	_wait += delta
	_refresh_prompt()
	if _wait >= WAIT_SECONDS:
		go_to_next_bout()


func go_to_next_bout() -> void:
	## Back to the bracket: the Absolute begins first when it is the next thing to fight.
	if session.absolute_pending():
		session.begin_absolute()
	session.last_summary = null
	var hub: CareerHub = CareerHub.create(session)
	var tree: SceneTree = get_tree()
	tree.root.add_child(hub)
	tree.current_scene = hub
	hub.open_fight_day(false)
	queue_free()


func walk_to_registrar() -> void:
	## R1 (IBJJF): LS to the staff with the clipboard, ✕ at the ring enters the Absolute.
	if not session.absolute_signup_open():
		return
	_start_walk(WarmupArea.registrar_mark(way), SIGN_PROMPT_FREE, _signed)


func walk_to_exit() -> void:
	## LS: he walks off by himself; the ring marks the exit door, where ✕ leaves the event. ○ comes back.
	if mode == Mode.WALKING:
		return
	_start_walk(way.exit_mark, LEAVE_PROMPT, leave)


func _start_walk(goal: Vector2, prompt: String, on_arrival: Callable) -> void:
	## From where he is, standing, sitting or already walking somewhere else.
	var here: Vector2 = Vector2(rig.global_position.x, rig.global_position.z)
	var yaw: float = rig.global_rotation.y
	_end_stroll()
	_begin_stroll(here, Vector2(sin(yaw), cos(yaw)), goal, prompt, on_arrival)
	_refresh_prompt()


func _signed() -> void:
	if session.sign_absolute_at_arena():
		_notice = "ENTERED THE ABSOLUTE"
	_back_to_menu()


func _back_to_menu() -> void:
	_end_stroll()
	_spot = _spots["stretch"]
	_facing = _spots["chair_facing"]
	_stand_idle()
	_refresh_prompt()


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
