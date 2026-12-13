class_name CareerWarmupLobby
extends Node3D
## The warm-up area between bouts (operator, 13/12/2026: "após a luta não volte
## para o menu e sim para a área de aquecimento para esperar o próximo bout"):
## the athlete waits in the event's own venue, stretches (Mixamo Arm and Neck
## Stretching) or sits on a chair (Mixamo Sitting), simulates the time up to
## the next bout, or leaves the event. At the IBJJF a podium athlete can walk
## to the staff with the clipboard and enter the Absolute for free; the ADCC
## Absolute was entered with the registration.
## Controls (DualSense only): ✕ wait for the next bout (1 min), L1 skip the wait, □ stretch, △ sit, R1 sign up
## (IBJJF), LS walks him off toward the exit door, where ✕ leaves the event (operator 14/12/2026: "a
## interação para sair do evento é só lá", "eu quero ir andando até a saída"); ○ on the way comes back.
## Example: if CareerWarmupLobby.due(session, summary): CareerWarmupLobby.start(session, hub)

const STRETCHES: PackedStringArray = ["MX_ARM_STRETCH", "MX_NECK_STRETCH"]
const SIT_CLIP: String = "MX_SIT_CHAIR"
const IDLE_CLIP: String = "MX_IDLE"
const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const CHAIR_SIZE: Vector3 = Vector3(0.46, 0.86, 0.5)
## He sits a little forward of the chair's centre.
const SIT_FORWARD_M: float = 0.06
## The wait between bouts lasts a minute (operator 13/12/2026); L1 skips it.
const WAIT_SECONDS: float = 60.0
const SIGN_PROMPT_FREE: String = "✕  ENTER THE ABSOLUTE · FREE"
const LEAVE_PROMPT: String = "✕  LEAVE THE EVENT"
## LS tilt that starts the walk.
const WALK_TILT: float = 0.5

enum Mode { MENU, WALKING, WAITING }

var session: CareerSession
var arena: GrapplingArena
var way: VenueWalkway
var rig: FighterRig
var mode: Mode = Mode.MENU
## "idle", "stretch" or "sit".
var activity: String = "idle"
var stretch_index: int = 0
var left_event: bool = false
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


static func due(career: CareerSession, summary: CareerResults.Summary) -> bool:
	## After a bout the athlete goes to the warm-up area while the event goes on, when an
	## Absolute is to be fought or entered, or when he lost (his way out). A venue
	## without a walkway (the bowl) has none.
	if career.cup == null or summary == null or not has_walkway(career):
		return false
	if summary.method == "forfeit":
		return false  # he already left
	return not summary.event_over or career.absolute_pending() or career.absolute_signup_open() or not summary.won


static func has_walkway(career: CareerSession) -> bool:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(career.event_id)
	return event != null and VenueWalkway.for_rules(BoutRules.named(event.ruleset)) != null


static func start(career: CareerSession, from: Node) -> CareerWarmupLobby:
	var lobby: CareerWarmupLobby = CareerWarmupLobby.new()
	lobby.name = "CareerWarmupLobby"
	lobby.session = career
	var tree: SceneTree = from.get_tree()
	tree.paused = false
	tree.root.add_child(lobby)
	tree.current_scene = lobby
	from.queue_free()
	return lobby


func _ready() -> void:
	_build_venue()
	_build_camera_and_hud()
	_stand_idle()
	_refresh_prompt()


func _build_venue() -> void:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	arena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = event.ruleset
	arena.event_title = event.name
	arena.event_art = CareerCalendar.art_path(event)
	arena.opponent_ai = false
	arena.caf_profile = session.profile
	arena.career_profile_path = session.profile_path
	arena.blue_gym_id = session.state.active_gym_id
	arena.process_mode = Node.PROCESS_MODE_DISABLED
	add_child(arena)
	for layer: Node in arena.find_children("*", "CanvasLayer", true, false):
		(layer as CanvasLayer).hide()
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
	_place_chair()


func _place_chair() -> void:
	var seat: Vector3 = _spots["chair"]
	var front: Vector2 = _spots["chair_facing"]
	var spot: Transform3D = Transform3D(Basis(Vector3.UP, atan2(front.x, front.y)), seat)
	TripoVenueModel.place(self, "props/folding-chair", spot, CHAIR_SIZE, FoldingChairs.MODEL_HEADING)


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
	## Three-quarter view from the field side, looking back at him.
	var front: Vector3 = Vector3(facing.x, 0.0, facing.y)
	var side: Vector3 = front.cross(Vector3.UP)
	_camera.global_position = spot + front * 3.2 + side * 1.6 + Vector3(0.0, 1.5, 0.0)
	_camera.look_at(spot + Vector3(0.0, 1.0, 0.0))


func _stand_idle() -> void:
	activity = "idle"
	var stretch: Vector3 = _spots["stretch"]
	_stand_at(stretch, _spots["chair_facing"], IDLE_CLIP)


func stretch() -> void:
	## □: loosens up between the athletes; pressed again, the next exercise.
	if mode == Mode.WALKING:
		return
	stretch_index = (stretch_index + 1) % STRETCHES.size() if activity == "stretch" else stretch_index
	activity = "stretch"
	_stand_at(_spots["stretch"], _spots["chair_facing"], STRETCHES[stretch_index])
	_refresh_prompt()


func sit() -> void:
	## △: onto the chair; pressed again, he gets up.
	if mode == Mode.WALKING:
		return
	if activity == "sit":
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


func _refresh_prompt() -> void:
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var title: String = LocalText.message("WARM-UP AREA · %s") % event.name
	if can_continue() and session.cup.next_opponent() != null and not session.cup.finished():
		title += "  ·  " + LocalText.message("NEXT: %s") % LocalText.message(session.cup.round_title())
	if mode == Mode.WAITING:
		title += "  ·  " + LocalText.message("NEXT BOUT IN %d:%02d") % [int(remaining_seconds()) / 60, int(remaining_seconds()) % 60]
	_status.text = title if _notice.is_empty() else "%s  ·  %s" % [title, LocalText.message(_notice)]
	var parts: PackedStringArray = []
	if can_continue() and mode != Mode.WAITING:
		parts.append("✕  %s" % LocalText.label(next_label()))
	if can_continue():
		parts.append("L1  %s" % LocalText.label("SKIP TO THE NEXT BOUT"))
	parts.append("□  %s" % LocalText.label("STRETCH"))
	parts.append("△  %s" % LocalText.label("STAND UP" if activity == "sit" else "SIT"))
	if session.absolute_signup_open():
		parts.append("R1  %s" % LocalText.label("SIGN UP FOR THE ABSOLUTE"))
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
			if mode != Mode.WALKING and can_continue():
				go_to_next_bout()
		JOY_BUTTON_RIGHT_SHOULDER:
			walk_to_registrar()


func _on_next() -> void:
	## ✕: the minute of waiting begins; he can keep stretching or sitting meanwhile.
	if mode != Mode.MENU or not can_continue():
		return
	mode = Mode.WAITING
	_wait_running = true
	_wait = 0.0
	_refresh_prompt()


func _process(delta: float) -> void:
	rig.advance_pose(delta)
	if mode != Mode.WALKING and PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y).length() > WALK_TILT:
		walk_to_exit()
	if not _wait_running:
		return
	_wait += delta
	if mode == Mode.WAITING:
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
	if mode == Mode.WALKING or not session.absolute_signup_open():
		return
	mode = Mode.WALKING
	var here: Vector2 = Vector2(rig.global_position.x, rig.global_position.z)
	_stroll = VenueStroll.create(self, rig, way, here, _spots["chair_facing"], WarmupArea.registrar_mark(way), SIGN_PROMPT_FREE)
	_stroll.arrived.connect(_signed, CONNECT_ONE_SHOT)
	_stroll.skipped.connect(_back_to_menu, CONNECT_ONE_SHOT)


func walk_to_exit() -> void:
	## LS: he walks off by himself; the ring marks the exit door, where ✕ leaves the event. ○ comes back.
	if mode == Mode.WALKING:
		return
	mode = Mode.WALKING
	var here: Vector2 = Vector2(rig.global_position.x, rig.global_position.z)
	_stroll = VenueStroll.create(self, rig, way, here, _spots["chair_facing"], way.exit_mark, LEAVE_PROMPT)
	_stroll.arrived.connect(leave, CONNECT_ONE_SHOT)
	_stroll.skipped.connect(_back_to_menu, CONNECT_ONE_SHOT)


func _signed() -> void:
	if session.sign_absolute_at_arena():
		_notice = "ENTERED THE ABSOLUTE"
	_back_to_menu()


func _back_to_menu() -> void:
	if _stroll != null:
		_stroll.queue_free()
		_stroll = null
	mode = Mode.WAITING if _wait_running else Mode.MENU
	_camera.make_current()
	_stand_idle()
	_refresh_prompt()


func leave() -> void:
	## ✕ at the exit door: out of the event. With bouts still ahead it counts as a forfeit; the
	## athlete goes on to the post-fight summary (or straight to the hub when it is over).
	left_event = true
	var base: String = session.division_event_id()
	if base in session.state.absolute_entries:  # an Absolute he walks away from is not kept in the save
		session.state.absolute_entries.remove_at(session.state.absolute_entries.find(base))
	var forfeited: bool = session.cup != null and not session.cup.finished()
	if forfeited:
		session.forfeit_rest()
	var hub: CareerHub = CareerHub.create(session, forfeited)
	var tree: SceneTree = get_tree()
	tree.root.add_child(hub)
	tree.current_scene = hub
	if not forfeited:
		hub.close_fight_day()
	queue_free()
