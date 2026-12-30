class_name CareerWarmupLobby
extends Node3D
## The athlete loose in the event's arena between bouts and after the podium (operator,
## 13/12/2026: "após a luta não volte para o menu e sim para a área de aquecimento para
## esperar o próximo bout"; "depois que terminou a entrevista pós pódio me levou pro menu da
## carreira, não tem que ir pra lá"): he stretches on the warm-up mats (Mixamo Arm and Neck
## Stretching), sits on the free bench (Mixamo Sitting), opens the bracket to go to the next
## bout, talks to the Push Press BJJ reporter by the podium, enters the IBJJF Absolute with
## the staff with a clipboard (one in the warm-up area, one by the podium), or leaves the
## event by one of its doors. He comes straight here in the arena he fought in, with no
## career screen and no music in between, in one walk with one camera, the one that follows
## him (same day: "tem que ser tudo fluido sem troca de cenas ou camera").
## Controls (DualSense only): LS walks, RS turns the camera, R1 (or L1) opens the bracket over
## the arena, where ✕ starts the next bout ("deixe l1 como see bracket"); R1 NEXT BOUT is the
## first line of the board at the top right (ArenaQuests, operator 18/12/2026; from 15/12 it
## was a fixed prompt at the bottom). The rest is where it is
## done, and its prompt only shows there (operator 13/12/2026: "os ícones devem aparecer
## quando eu estou perto da cadeira, perto do npc com a prancheta, em pé no tatame da área
## de aquecimento [...] pra não poluir muito visualmente"; no rings on the floor, no title
## on top): □ stretches on the warm-up mats (the arm, then the neck), △ sits by the free
## bench, ✕ by the staff enters the Absolute, ✕ by the reporter gives the interview, ✕ at a
## door leaves the event ("a interação para sair do evento é só lá"). ○ or LS ends a
## stretch and gets him up.
## Example: if CareerWarmupLobby.due(session, summary): CareerWarmupLobby.start(session, hub)

## □ on the warm-up mats: the arm, the neck, then down for the sit-ups and up again
## (operator 16/12/2026, his Mixamo downloads).
const STRETCHES: PackedStringArray = ["MX_ARM_STRETCH", "MX_NECK_STRETCH", "MX_SITUP_START", "MX_SITUP", "MX_SITUP_END"]
## The bench (operator 16/12/2026: "o jogador fica completamente congelado quando senta
## no banco aí coloquei como chair sit"). SIT_CLIP gets him up from the seat, and played
## backwards sits him down; seated he breathes in SEAT_IDLE. Both clips start seated, so
## the rig stands on the seat while he sits, SEAT_TRAVEL_M behind where he stood.
const SIT_CLIP: String = "MX_CHAIR_STAND"
const SEAT_IDLE: String = "MX_CHAIR_IDLE"
const SEAT_TRAVEL_M: float = 0.44
const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const SIGN_PROMPT_FREE: String = "✕  ENTER THE ABSOLUTE · FREE"
const LEAVE_PROMPT: String = "✕  LEAVE THE EVENT"
const SIT_PROMPT: String = "△  SIT"
const STRETCH_PROMPT: String = "□  STRETCH"
## LS tilt that ends a stretch or gets him up from the bench.
const WALK_TILT: float = 0.5
## △ this close to the bench walks him the last steps by himself.
const SEAT_REACH_M: float = 1.6
const DOOR_REACH_M: float = 1.6
const SEAT_STEP_SPEED: float = 0.6
const TURN_RAD_PER_SEC: float = 6.0
const BLEND_SEC: float = 0.4
## The spinner turns at least this long before the next arena takes the screen.
const LOADING_MIN_SEC: float = 0.6
## The venue's people and crowd keep moving while the bout's own arena is stopped. The
## patches under the fighters follow them too: stopped, they stayed on the mat where the
## two had shaken hands (operator 13/12/2026: "ficam duas marcas pretas no tatame").
const LIVE_CLASSES: PackedStringArray = ["VenueStaff", "Crowd", "IbjjfBackgroundBouts", "CornerCoaches", "ContactShade"]


class Spot:
	## A place where something is done: its prompt shows within `reach` of `at` (or inside
	## `area`), while `open` says so; ✕ there calls `action` (none: another button does it).
	var at: Vector2
	var reach: float
	var area: Rect2 = Rect2()
	var prompt: String
	var action: Callable
	var open: Callable

	func holds(point: Vector2) -> bool:
		if open.is_valid() and not open.call():
			return false
		return area.has_point(point) if area.has_area() else point.distance_to(at) <= reach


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
## Where the walk starts when he does not stand on walkable floor (off the podium).
var start_at: Vector2 = Vector2.INF
var spots: Array[Spot] = []
## The spot he stands in now (null: none), whose prompt shows.
var near: Spot
## The grade of the bout just fought, while it shows (null with none).
var grade_bar: PerformanceBar
## The interview at the reporter, while it lasts.
var interview: ArenaInterview
## The spinner turns: the next bout's arena is loading.
var loading: bool = false
var _places: Dictionary = {}
var _notice_label: Label
## What there is to do and where (ArenaQuests): R1 NEXT BOUT is its first line.
var board: ArenaQuests
var _store_layer: CanvasLayer
var _stroll: VenueStroll
## The bracket over the arena (L1), while it is open.
var _bracket: CanvasLayer
var _bracket_stack: VBoxContainer
var _loading_clock: float = 0.0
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


static func start(
	career: CareerSession, from: Node, bout_arena: GrapplingArena = null, at: Vector2 = Vector2.INF
) -> CareerWarmupLobby:
	## `from` is the screen left behind. With the `bout_arena` just fought he stays in it
	## and walks off the mat (or from `at`, off the podium); the bout's summary then waits
	## for the way out of the event.
	var lobby: CareerWarmupLobby = CareerWarmupLobby.new()
	lobby.name = "CareerWarmupLobby"
	lobby.session = career
	lobby.arena = bout_arena
	lobby.summary_pending = bout_arena != null
	lobby.start_at = at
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
	add_to_group(PhonePad.FULL_CONTROLS)
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(get_tree())
	if soundtrack != null:
		soundtrack.fade_out()  # no menu music in the arena
	var from_bout: bool = arena != null
	_build_venue()
	_build_hud()
	_begin_walk(from_bout)
	_build_spots()
	_build_board()
	PodiumGear.install(self, rig, way, CareerGear.packed(session.profile, session.state), func() -> bool: return activity == "walk" and interview == null and not bracket_open())


func _build_venue() -> void:
	if arena == null:
		arena = _fresh_arena()
	arena.process_mode = Node.PROCESS_MODE_DISABLED
	add_child(arena)
	var menu: PauseMenu = arena.get_node_or_null("PauseMenu") as PauseMenu
	if menu != null:  # the pause's way out is the door's, a forfeit with bouts ahead
		menu.set_leave("LEAVE THE EVENT", leave, "FORFEIT? CONFIRM" if session.cup != null and not session.cup.finished() else "")
	for layer: Node in arena.find_children("*", "CanvasLayer", true, false):
		(layer as CanvasLayer).hide()
	keep_venue_alive(arena)
	arena.fighter_b.hide()
	hide_referee(arena)
	way = VenueWalkway.for_rules(arena.event_rules())
	_places = WarmupArea.player_spots(way)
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


static func hide_referee(stopped_arena: Node) -> void:
	## The bout's referee has no bout left to run: stopped with the arena he stood frozen on
	## the mat (operator 13/12/2026: "o juiz após terminar a categoria ficou congelado").
	var referee: Node3D = stopped_arena.get_node_or_null("Referee") as Node3D
	if referee != null:
		referee.hide()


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
	## Nothing on top of the screen (operator 13/12/2026: "remova os textos lá de cima"): only
	## what he just did, over the prompt ("ENTERED THE ABSOLUTE").
	var layer: CanvasLayer = CanvasLayer.new()
	layer.layer = 10
	add_child(layer)
	_notice_label = BroadcastStyle.label("", 24, Color.WHITE, true)
	_notice_label.position = Vector2(80.0, 930.0)
	layer.add_child(_notice_label)
	var summary: CareerResults.Summary = session.last_summary
	if not summary_pending or summary == null:
		return
	if summary.grade.is_empty():
		return
	# Operator 24/12/2026: the grade is the bar of the bout, not a line of text. Here it
	# says what it paid, over the notice, and fades (the quest board has the top corner).
	grade_bar = PerformanceBar.new()
	layer.add_child(grade_bar)
	grade_bar.position = Vector2(80.0, 850.0)
	grade_bar.settle(arena.bout_stats, summary.grade_score, "+" + CareerStyle.money(summary.earnings["PERFORMANCE"]))


func _begin_walk(from_bout: bool) -> void:
	## From where he stands on the mat he fought on (or in front of the podium, or, with no
	## bout behind, in the warm-up area), the camera coming from the bout's own.
	var here: Vector2 = Vector2(rig.global_position.x, rig.global_position.z)
	var facing: Vector2 = Vector2(sin(rig.global_rotation.y), cos(rig.global_rotation.y))
	if start_at.is_finite():
		here = start_at
	elif not from_bout:
		var spot: Vector3 = _places["stretch"]
		here = Vector2(spot.x, spot.z)
		facing = _places["chair_facing"]
	_stroll = VenueStroll.create(self, rig, way, here, facing, here, "")
	if start_at.is_finite():
		# Off the podium he faces the hall, and behind him is the backdrop: the camera went
		# into it (operator 19/12/2026: "em todo pódio [...] fica tudo preto"). It stays in
		# front of him, as when he walks into a gym; RS turns it.
		_stroll.camera_yaw = rig.global_rotation.y + PI
	_stroll.arrived.connect(_arrived)
	_stroll.skipped.connect(_cancelled)
	if _has_view:
		_stroll.camera.global_transform = _view_from


func open_store() -> void:
	if _store_layer != null or not way.shop_mark.is_finite():
		return
	_stroll.hold = true
	_stroll.set_process_unhandled_input(false)
	_store_layer = CanvasLayer.new()
	_store_layer.layer = 15
	add_child(_store_layer)
	var store := CareerHub.create(session)
	store.venue_store = true
	store.store_closed.connect(_close_store)
	_store_layer.add_child(store)
	_show_board()


func _close_store() -> void:
	_store_layer.queue_free()
	_store_layer = null
	_stroll.set_process_unhandled_input(true)
	_walk_on()
	_show_board()


func _build_spots() -> void:
	if way.shop_mark.is_finite():
		_add_spot(way.shop_mark, VenueStroll.REACH_M, "✕  STORE", open_store)
	for door: Vector2 in way.exit_marks:
		_add_spot(door, DOOR_REACH_M, LEAVE_PROMPT, leave)
	for staff: Vector2 in WarmupArea.registrar_marks(way):
		_add_spot(staff, VenueStroll.REACH_M, SIGN_PROMPT_FREE, _signed, session.absolute_signup_open)
	_add_spot(PushPressReporter.mark(way), VenueStroll.REACH_M, PushPressReporter.PROMPT, give_interview, interview_open)
	if arena.find_child("PushPressReporter", true, false) != null:
		way.blocked.append_array(PushPressReporter.footprints(way))  # he and his board are there to walk round
	var seat: Vector3 = _places["chair"]
	_add_spot(Vector2(seat.x, seat.z), SEAT_REACH_M, SIT_PROMPT, Callable())
	_add_spot(Vector2.ZERO, 0.0, STRETCH_PROMPT, Callable()).area = WarmupArea.mats_rect(way)


func _add_spot(at: Vector2, reach: float, prompt: String, action: Callable, open: Callable = Callable()) -> Spot:
	var spot: Spot = Spot.new()
	spot.at = at
	spot.reach = reach
	spot.prompt = prompt
	spot.action = action
	spot.open = open
	spots.append(spot)
	return spot


func spot_at(point: Vector2) -> Spot:
	## The nearest place of the list that holds the point (the mats, an area, come last).
	## Example: lobby.spot_at(way.exit_marks[0]).prompt -> "✕  LEAVE THE EVENT"
	var best: Spot = null
	for spot: Spot in spots:
		if not spot.holds(point):
			continue
		if best == null or best.area.has_area() or (not spot.area.has_area() and point.distance_to(spot.at) < point.distance_to(best.at)):
			best = spot
	return best


func _build_board() -> void:
	## The board at the top right (operator 18/12/2026: "às vezes não sei onde tenho que ir",
	## "esses tooltips e textos fixos ficam horríveis"): the next bout and its mat first, then
	## the places of the arena, each with an arrow and the metres when marked. ▶ does any of
	## them without the walk (operator 30/12/2026: "não tem seta -> para os outros").
	board = ArenaQuests.install(self, _stroll)
	var mat: String = session.cup.mat_label() if session.cup != null else ""
	board.add(LocalText.label("NEXT BOUT") + ("" if mat.is_empty() else "  ·  " + mat), Callable(), can_continue, see_bracket)
	board.add(LocalText.label("TALK TO THE PRESS"), func() -> Vector2: return PushPressReporter.mark(way), interview_open, _go_to_the_press)
	board.add(LocalText.label("ENTER THE ABSOLUTE"), func() -> Vector2: return _nearest(WarmupArea.registrar_marks(way)), session.absolute_signup_open, _signed)
	# Stretching and the bench are one line, and only with a bout ahead (operator
	# 18/12/2026: "englobe elas em 'warmup area', mas quando não tem mais o que fazer ela
	# pode sair da lista"); the □ and △ prompts stay where they are done.
	board.add(LocalText.label("WARM-UP AREA"), func() -> Vector2: return WarmupArea.mats_rect(way).get_center(), func() -> bool: return can_continue() or session.absolute_signup_open(), _go_to_warmup)
	if way.shop_mark.is_finite():
		board.add(LocalText.label("STORE"), func() -> Vector2: return way.shop_mark, Callable(), _go_to_the_store)
	var exit: ArenaQuests.Quest = board.add(LocalText.label("LEAVE THE EVENT"), func() -> Vector2: return _nearest(way.exit_marks), Callable(), leave)
	exit.ask = func() -> String: return LocalText.label("FORFEIT? CONFIRM") if can_continue() else ""


func _go_to_the_press() -> void:
	## ▶: in front of the reporter at once, and the interview begins.
	_on_his_feet()
	_stroll.place(PushPressReporter.mark(way), PushPressReporter.away_of(way))
	give_interview()


func _go_to_warmup() -> void:
	## ▶: onto the warm-up mats, where □ stretches. In sneakers the mats refuse him
	## (PodiumGear): beside his bag then, where he takes them off.
	_on_his_feet()
	if not PodiumGear.worn(rig).is_empty():
		var beside: Vector2 = _beside_the_bag()
		_stroll.place(beside, (WarmupArea.bag_mark(way) - beside).normalized())
		return
	var spot: Vector3 = _places["stretch"]
	var mats: Rect2 = WarmupArea.mats_rect(way).grow(-0.2)
	_stroll.place(Vector2(spot.x, spot.z).clamp(mats.position, mats.end), _places["chair_facing"])


func _beside_the_bag() -> Vector2:
	## Open floor within reach of the bag, in front of the bench first; the seat with none.
	var front: float = Vector2(_places["chair_facing"]).angle()
	for turn: int in 16:
		var side: float = ceilf(turn * 0.5) * (1.0 if turn % 2 == 1 else -1.0)
		var spot: Vector2 = WarmupArea.bag_mark(way) + Vector2.from_angle(front + side * TAU / 16.0) * (PodiumGear.REACH_M - 0.1)
		if way.contains(spot):
			return spot
	return Vector2(_places["chair"].x, _places["chair"].z)


func _go_to_the_store() -> void:
	## ▶: the store over the arena, from where he stands.
	_on_his_feet()
	open_store()


func _on_his_feet() -> void:
	## Whatever he was doing ends at once, for a shortcut of the board.
	if activity in ["sit_down", "sit", "stand_up"]:
		_stood_up()
	elif activity != "walk":
		_walk_on()


func _nearest(places: Array[Vector2]) -> Vector2:
	## The one of `places` nearest to where he stands (Vector2.INF: none).
	var here: Vector2 = _stroll.ground_point()
	var best: Vector2 = Vector2.INF
	for place: Vector2 in places:
		if not best.is_finite() or place.distance_to(here) < best.distance_to(here):
			best = place
	return best


func _show_board() -> void:
	## Hidden behind the bracket and during the interview.
	board.visible = _store_layer == null and not bracket_open() and interview == null


func _look_around() -> void:
	## The prompt of where he stands, while he walks.
	near = spot_at(_stroll.ground_point()) if activity == "walk" and interview == null else null
	_stroll.target_area = near.area if near != null else Rect2()
	if near == null:
		_stroll.retarget(Vector2.INF, "")
	else:
		_stroll.retarget(near.at, near.prompt, near.reach)


func _arrived() -> void:
	## ✕ where he stands: what the place is for.
	if near != null and near.action.is_valid():
		near.action.call()


func _cancelled() -> void:
	## ○: he stops what he was doing.
	if activity == "stretch":
		_walk_on()
	elif activity == "sit":
		stand_up()


func _walk_on() -> void:
	activity = "walk"
	rig.anim_player.speed_scale = 1.0
	_stroll.hold = bracket_open()


func _wants_to_walk() -> bool:
	return not bracket_open() and PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y).length() > WALK_TILT


func clip_over() -> bool:
	## The clip he plays reached its end (its start, played backwards).
	var clip: Animation = rig.anim_player.get_animation(rig.current_clip())
	if activity == "sit_down":
		return rig.current_position() <= 0.05
	return not rig.anim_player.is_playing() or rig.current_position() >= clip.length - 0.05


func on_warmup_mats() -> bool:
	return WarmupArea.mats_rect(way).has_point(_stroll.ground_point())


func stretch() -> void:
	## □ on the warm-up mats: loosens up where he stands, the arm and then the neck, one after
	## the other; pressed again, the next exercise at once. LS walks on.
	if activity == "stretch":
		_next_stretch()
	elif activity == "walk" and on_warmup_mats():
		activity = "stretch"
		stretch_index = 0
		_stroll.hold = true
		rig.anim_player.speed_scale = 1.0
		rig.play_clip(STRETCHES[stretch_index], false, BLEND_SEC)


func _next_stretch() -> void:
	stretch_index = (stretch_index + 1) % STRETCHES.size()
	rig.play_clip(STRETCHES[stretch_index], false, BLEND_SEC)


func sit() -> void:
	## △ by the free bench: he walks the last steps to it and sits. Seated, he gets up.
	if activity == "sit":
		stand_up()
	elif activity == "walk" and near_seat():
		activity = "to_seat"
		_stroll.hold = true


func near_seat() -> bool:
	var seat: Vector3 = _places["chair"]
	return _stroll.ground_point().distance_to(Vector2(seat.x, seat.z)) <= SEAT_REACH_M


func _step_to_seat(delta: float) -> void:
	## Walks him to where the clip sits him on the bench, then turns his back to it.
	var seat: Vector3 = _places["chair"]
	var gap: Vector2 = Vector2(seat.x, seat.z) - _stroll.ground_point()
	var facing: Vector2 = _places["chair_facing"]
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
		activity = "sit_down"
		_stroll.stand_on(_stroll.ground_point() - facing * SEAT_TRAVEL_M)
		rig.crossfade_to(SIT_CLIP, false, 0.0, true)


func stand_up() -> void:
	if activity != "sit":
		return
	activity = "stand_up"
	rig.play_clip(SIT_CLIP, false, BLEND_SEC)


func _seated() -> void:
	activity = "sit"
	rig.play_clip(SEAT_IDLE, true, BLEND_SEC)


func _stood_up() -> void:
	## The clip left him SEAT_TRAVEL_M in front of the seat: the rig follows.
	var facing: Vector2 = _places["chair_facing"]
	_stroll.stand_on(_stroll.ground_point() + facing * SEAT_TRAVEL_M)
	rig.play_clip(VenueStroll.IDLE_CLIP, true, 0.0)
	_walk_on()


func _physics_process(delta: float) -> void:
	if interview != null or _store_layer != null:
		return
	match activity:
		"stretch":
			if _wants_to_walk():
				_walk_on()
			elif clip_over():
				_next_stretch()
		"to_seat":
			_step_to_seat(delta)
		"sit_down":
			if clip_over():
				_seated()
		"sit":
			if _wants_to_walk():
				stand_up()
		"stand_up":
			if clip_over():
				_stood_up()
	if not bracket_open():
		_look_around()


func _process(delta: float) -> void:
	_show_board()
	if not loading:
		return
	_loading_clock += delta
	if _loading_clock >= LOADING_MIN_SEC and ResourceLoader.load_threaded_get_status(ARENA_SCENE) != ResourceLoader.THREAD_LOAD_IN_PROGRESS:
		launch_next_bout()


func can_continue() -> bool:
	## A next bout exists: the event goes on, or the Absolute begins.
	return session.cup != null and (not session.cup.finished() or session.absolute_pending())


func _unhandled_input(event: InputEvent) -> void:
	if not event is InputEventJoypadButton or not event.pressed or interview != null or _store_layer != null:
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


func bracket_open() -> bool:
	return _bracket != null


func see_bracket() -> void:
	## NEXT BOUT on the board: the bracket over the arena, where ✕ starts the next bout; the Absolute begins first
	## when it is the next thing to fight. He goes on breathing, stretching or seated behind
	## it (operator 13/12/2026: "quando eu coloco pra ver o bracket meu personagem não
	## deveria congelar"); only LS and the place's buttons wait.
	if bracket_open() or not can_continue():
		return
	if session.absolute_pending():
		session.begin_absolute()
	_bracket = CanvasLayer.new()
	_bracket.layer = 11
	add_child(_bracket)
	_bracket_stack = CareerBracketView.overlay(_bracket, session, "✕ STEP ON THE MAT")
	_stroll.set_process_unhandled_input(false)
	_stroll.hold = true
	_stroll.retarget(Vector2.INF, "")
	if activity == "walk":
		rig.play_clip(VenueStroll.IDLE_CLIP, true, 0.25)
		rig.anim_player.speed_scale = 1.0


func close_bracket() -> void:
	if not bracket_open() or loading:
		return
	_bracket.queue_free()
	_bracket = null
	_stroll.set_process_unhandled_input(true)
	_stroll.hold = activity != "walk"


func _bracket_input(button: JoyButton) -> void:
	if button == JOY_BUTTON_A:
		step_on_the_mat()
	elif button == JOY_BUTTON_B:
		close_bracket()


func step_on_the_mat() -> void:
	## ✕ on the bracket: a spinner in place of the prompt while the next arena loads.
	if loading or not bracket_open():
		return
	loading = true
	_loading_clock = 0.0
	_bracket_stack.get_child(_bracket_stack.get_child_count() - 1).queue_free()
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", UiTokens.SPACE_SM)
	row.add_child(UiSpinner.new(36.0))
	row.add_child(CareerFifa.text(LocalText.label("LOADING"), 22, CareerStyle.TEXT, true))
	_bracket_stack.add_child(row)
	ResourceLoader.load_threaded_request(ARENA_SCENE)


func launch_next_bout() -> GrapplingArena:
	## Straight into the next bout's arena, as CareerHub.launch_bout does.
	loading = false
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


func _signed() -> void:
	if session.sign_absolute_at_arena():
		_notice_label.text = LocalText.label("ENTERED THE ABSOLUTE")


func interview_open() -> bool:
	## A medal just won and not talked about yet, with the reporter in this arena.
	var summary: CareerResults.Summary = session.last_summary
	return (
		summary_pending and summary != null and summary.placement > 0 and summary.interview_posted.is_empty()
		and _reporter() != null
	)


func _reporter() -> VenueStaff:
	return arena.find_child("PushPressReporter", true, false) as VenueStaff


func give_interview() -> void:
	## ✕ at the reporter: the interview there, with the camera of the walk (ArenaInterview).
	if interview != null or not interview_open():
		return
	_stroll.linger()
	interview = ArenaInterview.begin(self, session, rig, _reporter().rigs[0])
	interview.finished.connect(_interview_over, CONNECT_ONE_SHOT)


func _interview_over() -> void:
	# The gear he wore to the cameras (CareerGear): a share of what the interview gave.
	var gain: int = int(session.state.latest_interview.get("followers", 0)) if not session.last_summary.interview_posted.is_empty() else 0
	session.state.interview_followers += CareerGear.reward(session.state, PodiumGear.worn(rig), gain, CareerGear.INTERVIEW)
	session.save()
	interview.queue_free()
	interview = null
	_walk_on()


func leave() -> void:
	## ✕ at an exit door: out of the event. With bouts still ahead it counts as a forfeit; the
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
