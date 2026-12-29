class_name CareerPodiumCeremony
extends Node3D
## A medal presentation after the recorded tournament result: the medallists on the event's
## podium, each with the medal on the neck (PodiumMedal; the division's too on the podium
## of the Absolute). When it is over the others step off and the athlete is loose in the
## arena (CareerWarmupLobby): the Push Press BJJ reporter, the staff of the Absolute and the
## ways out are there, and the summary waits for the door (operator 13/12/2026: "depois que
## terminou a entrevista pós pódio me levou pro menu da carreira, não tem que ir pra lá";
## "pode liberar o pódio dos outros atletas").

const MEDAL_ORDER: Array[int] = [2, 1, 3]
## Two IBJJF bronze medallists share the third step side by side.
const SHARED_STEP_GAP_M: float = 0.62
const DURATION_SECONDS: float = 7.0

var session: CareerSession
var event_title: String
## Podium texture of the event (AwardsPodium.skin).
var skin: String
var official_arena: GrapplingArena
var athletes: Array[FighterRig] = []
var _stage: Node3D
var _elapsed: float = 0.0
var _finished: bool = false
## False while he walks from the mat to the podium (VenueStroll).
var _presenting: bool = false
var _podium: Node3D
var _bracket: CanvasLayer
var _walk: VenueStroll


static func start(arena: GrapplingArena, career: CareerSession, asset: String) -> void:
	var ceremony: CareerPodiumCeremony = CareerPodiumCeremony.new()
	ceremony.name = "CareerPodiumCeremony"
	ceremony.session = career
	ceremony.event_title = arena.event_rules().event_title
	ceremony.skin = asset
	ceremony.official_arena = arena
	var tree: SceneTree = arena.get_tree()
	tree.paused = false
	arena.get_parent().remove_child(arena)
	tree.root.add_child(ceremony)
	tree.current_scene = ceremony


func _ready() -> void:
	# Keep the award podium, crowd and lights in their actual venue.
	official_arena.process_mode = Node.PROCESS_MODE_DISABLED
	add_child(official_arena)
	official_arena.fighter_a.hide()
	official_arena.fighter_b.hide()
	CareerWarmupLobby.hide_referee(official_arena)
	for node: Node in official_arena.find_children("*", "CanvasLayer", true, false):
		(node as CanvasLayer).hide()
	var podium: Node3D
	for node: Node in get_tree().get_nodes_in_group(AwardsPodium.GROUP):
		if official_arena.is_ancestor_of(node):
			podium = node as Node3D
			break
	if podium == null:
		push_error("Missing awards podium for " + skin)
		_finish.call_deferred()
		return
	_podium = podium
	var way: VenueWalkway = VenueWalkway.for_rules(official_arena.event_rules())
	if way != null:
		PushPressReporter.install(official_arena, way)
	# Staff, coaches, crowd, the other mats' bouts and the reporter stood frozen through the
	# walk and the presentation (operator 13/12/2026: "vou pro pódio, fica todo mundo travado").
	CareerWarmupLobby.keep_venue_alive(official_arena)
	if not _walk_to_podium():
		_present()


func _walk_to_podium() -> bool:
	## From the mat in play to the front of the podium (operator, 09/12/2026);
	## the board goes straight there or opens the final bracket. ✕ at the podium or ○ on the
	## walk presents too.
	var way: VenueWalkway = VenueWalkway.for_rules(official_arena.event_rules())
	if way == null:
		return false
	way.blocked.append_array(PushPressReporter.footprints(way))  # installed in _ready: walked round, not through
	var walker: FighterRig = official_arena.fighter_a
	RagdollBodies.restore_all(official_arena.ragdolls)
	walker.show()
	var facing: Vector2 = way.podium_mark.normalized()
	var stroll: VenueStroll = VenueStroll.create(
		self, walker, way, Vector2.ZERO, facing, way.podium_mark, "✕  GO TO THE PODIUM"
	)
	_walk = stroll
	# On the way he may dress for the photo at his bag (PodiumGear).
	PodiumGear.install(stroll, walker, way, CareerGear.packed(session.profile, session.state), func() -> bool: return not _presenting and _bracket == null)
	# The board went with the bout (operator 18/12/2026: "a hud de mini quests sumiu").
	var board: ArenaQuests = ArenaQuests.install(stroll, stroll)
	board.add(LocalText.label("GO TO THE PODIUM"), func() -> Vector2: return way.podium_mark, Callable(), _present)
	board.add(LocalText.label("FINAL BRACKET"), Callable(), Callable(), _open_bracket)
	stroll.arrived.connect(_present, CONNECT_ONE_SHOT)
	stroll.skipped.connect(_present, CONNECT_ONE_SHOT)
	return true


func _present() -> void:
	if _presenting:
		return
	_presenting = true
	if _walk != null:
		# The bracket shortcut bypasses VenueStroll._finish. Stop grounding the
		# walker immediately, even if physics runs before the deferred deletion.
		_walk.set_physics_process(false)
		_walk.queue_free()
	if _bracket != null:
		_bracket.queue_free()
		_bracket = null
	_reward_gear()
	var podium: Node3D = _podium
	_stage = Node3D.new()
	add_child(_stage)
	_stage.global_transform = podium.global_transform
	var camera: Camera3D = Camera3D.new()
	camera.fov = 42.0
	_stage.add_child(camera)
	camera.position = Vector3(0.15, 1.67, 4.9)
	camera.look_at(_stage.to_global(Vector3(0, 1.40, 0)))
	camera.make_current()
	var key: SpotLight3D = SpotLight3D.new()
	_stage.add_child(key)
	key.position = Vector3(0, 3.25, 3.2)
	key.look_at(_stage.to_global(Vector3(0, 1.25, 0)))
	key.spot_range = 9.0
	key.spot_angle = 43.0
	key.light_energy = 1.25
	var placements: Dictionary = session.cup.podium_entrants()
	for slot: int in range(MEDAL_ORDER.size()):
		var group: Array = placements.get(MEDAL_ORDER[slot], [])
		var x: float = (slot - 1) * AwardsPodium.SIZE.x / 3.0
		for index: int in range(group.size()):
			var spot: float = x + (index - (group.size() - 1) * 0.5) * SHARED_STEP_GAP_M
			var rig: FighterRig = _add_athlete(int(group[index]), Vector3(spot, AwardsPodium.step_height(podium, spot), 0))
			_hang_medals(rig, int(group[index]), MEDAL_ORDER[slot])
	_add_caption()


func _reward_gear() -> void:
	## Sneakers or sunglasses on the podium: a share of the podium's followers, in the
	## summary too (CareerGear.PODIUM).
	var summary: CareerResults.Summary = session.last_summary
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	if summary == null or event == null or summary.placement <= 0:
		return
	var base: int = CareerResults.PODIUM_FOLLOWERS[summary.placement] * maxi(1, event.stars)
	summary.followers += CareerGear.reward(session.state, PodiumGear.worn(official_arena.fighter_a), base, CareerGear.PODIUM)
	session.save()


func _hang_medals(rig: FighterRig, entrant: int, placement: int) -> void:
	## The medal of the step; on the podium of the Absolute also the one of the division, for
	## everyone who won one today (CareerSession.division_medal_of).
	PodiumMedal.hang(rig, placement)
	PodiumMedal.hang(rig, session.division_medal_of(entrant), 1)


func _add_athlete(entrant: int, on_step: Vector3) -> FighterRig:
	var player: bool = entrant == 0
	var rig: FighterRig = _player_rig() if player else _medallist_rig(entrant)
	ExtraMotion.install(rig, BoutCeremony.LIBRARY_PATH)
	MixamoMotion.install(rig)
	# Nobody celebrates on the podium, the champion included (operator 13/12/2026: "ele
	# não tem que comemorar no pódio não, é um idle mesmo").
	rig.play_clip(PostBoutClips.IDLE_CLIP, true, 0)
	rig.anim_player.seek(rig.anim_player.current_animation_length * float(entrant) / 4.0, true)  # out of step
	rig.advance_pose(0)
	rig.position = on_step + Vector3.UP * (MatContact.new(rig).lift() + _stage.global_position.y)
	rig.set_meta("entrant", entrant)
	athletes.append(rig)
	return rig


func _player_rig() -> FighterRig:
	## The fighter who just left the mat, taken up to the podium.
	var rig: FighterRig = official_arena.fighter_a
	rig.mode = FighterRig.Mode.WALK
	rig.anim_player.speed_scale = 1.0
	rig.get_parent().remove_child(rig)
	_stage.add_child(rig)
	rig.transform = Transform3D.IDENTITY
	rig.show()
	return rig


func _medallist_rig(entrant: int) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	_stage.add_child(rig)
	var rival: CareerTournament.Entrant = session.cup.entrants[entrant]
	ArenaSetup.dress_rival(official_arena, rig, rival.name, rival.weight_kg, CareerRoster.gym_id(rival.gym), rival.kits, rival.roster_id)
	return rig


func _add_caption() -> void:
	var layer: CanvasLayer = CanvasLayer.new()
	add_child(layer)
	var caption: Label = BroadcastStyle.label(event_title, 30, Color.WHITE, true)
	caption.position = Vector2(145, 64)
	layer.add_child(caption)
	var medal: CareerBadge = CareerBadge.medal(session.last_summary.placement, 48.0)
	medal.position = Vector2(80, 76)
	layer.add_child(medal)
	var exit_hint: RichTextLabel = PadGlyphs.rich(LocalText.prompt("✕  CONTINUE"), 22, Color.WHITE, BroadcastStyle.font(true))
	exit_hint.position = Vector2(80, 990)
	exit_hint.size = Vector2(950, 55)
	layer.add_child(exit_hint)


func _process(delta: float) -> void:
	if not _presenting:
		return
	for rig: FighterRig in athletes:
		rig.advance_pose(delta)
	_elapsed += delta
	if _elapsed >= DURATION_SECONDS:
		_finish()


func _unhandled_input(event: InputEvent) -> void:
	if not event is InputEventJoypadButton or not event.pressed:
		return
	if not _presenting:
		_bracket_input(event)
		return
	if event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		_finish()


func _open_bracket() -> void:
	## The finished bracket over the walk (operator 23/12/2026), from the board.
	_bracket = CanvasLayer.new()
	_bracket.layer = 11
	add_child(_bracket)
	CareerBracketView.overlay(_bracket, session, "✕ GO TO THE PODIUM")
	_pause_walk(true)
	_walk.rig.play_clip(VenueStroll.IDLE_CLIP, true, 0.25)


func _pause_walk(stopped: bool) -> void:
	_walk.hold = stopped
	_walk.active = not stopped
	_walk.set_process_unhandled_input(not stopped)
	(_walk.get_node("ArenaQuests") as CanvasLayer).visible = not stopped


func _bracket_input(event: InputEventJoypadButton) -> void:
	## ✕ to the podium, ○ back to the walk.
	if _bracket == null:
		return
	get_viewport().set_input_as_handled()
	if event.button_index == JOY_BUTTON_A:
		_present()
	elif event.button_index == JOY_BUTTON_B:
		_bracket.queue_free()
		_bracket = null
		_pause_walk(false)


func _finish() -> void:
	## The presentation is over: he steps off the podium, loose in the arena, and the others
	## leave it. Where nobody walks, the summary.
	if _finished:
		return
	_finished = true
	var way: VenueWalkway = VenueWalkway.for_rules(official_arena.event_rules())
	if way == null or not _presenting:
		_open_summary()
		return
	CareerWarmupLobby.start(session, self, official_arena, way.podium_mark)
	queue_free()


func _open_summary() -> void:
	var tree: SceneTree = get_tree()
	var hub: CareerHub = CareerHub.create(session, true)
	tree.root.add_child(hub)
	tree.current_scene = hub
	queue_free()
