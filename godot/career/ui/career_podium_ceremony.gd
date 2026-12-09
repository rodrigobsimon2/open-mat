class_name CareerPodiumCeremony
extends Node3D
## A medal presentation between the recorded tournament result and its summary.

const MEDAL_ORDER: Array[int] = [2, 1, 3]
## Two IBJJF bronze medallists share the third step side by side.
const SHARED_STEP_GAP_M: float = 0.62
const DURATION_SECONDS: float = 7.0
const PODIUM_CHEER: String = "JB150_00_A"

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
	if not _walk_to_podium():
		_present()


func _walk_to_podium() -> bool:
	## From the mat in play to the front of the podium (operator, 09/12/2026);
	## ✕ in the ring or ○ starts the presentation.
	var way: VenueWalkway = VenueWalkway.for_rules(official_arena.event_rules())
	if way == null:
		return false
	var walker: FighterRig = FighterRig.new()
	walker.name = "PodiumWalker"
	add_child(walker)
	ArenaSetup.dress_like_blue(official_arena, walker)
	var facing: Vector2 = way.podium_mark.normalized()
	var stroll: VenueStroll = VenueStroll.create(
		self, walker, way, Vector2.ZERO, facing, way.podium_mark, "✕  GO TO THE PODIUM"
	)
	var present: Callable = func() -> void:
		walker.queue_free()
		stroll.queue_free()
		_present()
	stroll.arrived.connect(present, CONNECT_ONE_SHOT)
	stroll.skipped.connect(present, CONNECT_ONE_SHOT)
	return true


func _present() -> void:
	_presenting = true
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
			_add_athlete(int(group[index]), Vector3(spot, AwardsPodium.step_height(podium, spot), 0))
	_add_caption()


func _add_athlete(entrant: int, on_step: Vector3) -> void:
	var player: bool = entrant == 0
	var rig: FighterRig = FighterRig.new()
	_stage.add_child(rig)
	var profile: CafProfile = session.profile if player else null
	var character: String = profile.character() if profile != null else "face_%02d" % (entrant % 12)
	var appearance: Dictionary = ArenaSetup.bout_appearance(
		official_arena, profile.appearance() if profile != null else {}, not player,
		official_arena.blue_gym_id if player else ""
	)
	rig.setup(ArenaSetup.BLUE_COLOR if player else ArenaSetup.RED_COLOR, character, appearance)
	if profile != null:
		profile.apply_to(rig)
	ExtraMotion.install(rig, BoutCeremony.LIBRARY_PATH)
	var cheer: bool = player and session.last_summary.placement == 1
	MixamoMotion.install(rig)
	rig.play_clip(PODIUM_CHEER if cheer else PostBoutClips.IDLE_CLIP, true, 0)
	if not cheer:
		rig.anim_player.seek(rig.anim_player.current_animation_length * float(entrant) / 4.0, true)  # out of step
	rig.advance_pose(0)
	rig.position = on_step + Vector3.UP * (MatContact.new(rig).lift() + _stage.global_position.y)
	athletes.append(rig)


func _add_caption() -> void:
	var layer: CanvasLayer = CanvasLayer.new()
	add_child(layer)
	var caption: Label = BroadcastStyle.label(event_title, 30, Color.WHITE, true)
	caption.position = Vector2(145, 64)
	layer.add_child(caption)
	var medal: CareerBadge = CareerBadge.medal(session.last_summary.placement, 48.0)
	medal.position = Vector2(80, 76)
	layer.add_child(medal)
	var exit_hint: RichTextLabel = PadGlyphs.rich("✕  CONTINUE TO POST-FIGHT SUMMARY", 22, Color.WHITE, BroadcastStyle.font(true))
	exit_hint.position = Vector2(80, 990)
	exit_hint.size = Vector2(950, 55)
	layer.add_child(exit_hint)


func _process(delta: float) -> void:
	if not _presenting:
		return
	for rig: FighterRig in athletes:
		rig.advance_pose(delta)
		if rig.current_clip() == PODIUM_CHEER and rig.current_position() >= rig.animation_cycle.start_seconds:
			PostBoutClips.settle(rig)
	_elapsed += delta
	if _elapsed >= DURATION_SECONDS:
		_finish()


func _unhandled_input(event: InputEvent) -> void:
	if not _presenting:
		return
	if event is InputEventJoypadButton and event.is_action_pressed(&"ui_accept"):
		get_viewport().set_input_as_handled()
		_finish()


func _finish() -> void:
	if _finished:
		return
	_finished = true
	var tree: SceneTree = get_tree()
	var hub: CareerHub = CareerHub.create(session, true)
	tree.root.add_child(hub)
	tree.current_scene = hub
	queue_free()
