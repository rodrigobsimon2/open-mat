class_name CareerPodiumCeremony
extends Node3D
## A medal presentation between the recorded tournament result and its summary.

const PODIUM_SIZE: Vector3 = Vector3(4.5, 0.70, 1.20)
const MEDAL_ORDER: Array[int] = [2, 1, 3]
const DURATION_SECONDS: float = 7.0
const PODIUM_CHEER: String = "JB150_00_A"

var session: CareerSession
var event_title: String
var model_id: String
var official_arena: GrapplingArena
var athletes: Array[FighterRig] = []
var _elapsed: float = 0.0
var _finished: bool = false


static func start(arena: GrapplingArena, career: CareerSession, asset: String) -> void:
	var ceremony: CareerPodiumCeremony = CareerPodiumCeremony.new()
	ceremony.name = "CareerPodiumCeremony"
	ceremony.session = career
	ceremony.event_title = arena.event_rules().event_title
	ceremony.model_id = asset
	ceremony.official_arena = arena
	var tree: SceneTree = arena.get_tree()
	tree.paused = false
	arena.get_parent().remove_child(arena)
	tree.root.add_child(ceremony)
	tree.current_scene = ceremony
	arena.queue_free()


func _ready() -> void:
	var podium: Node3D = TripoVenueModel.place(
		self, "podiums/" + model_id, Transform3D.IDENTITY, PODIUM_SIZE, -PI / 2.0
	)
	var background: Color = Color("#152030")
	var environment: WorldEnvironment = WorldEnvironment.new()
	environment.environment = Environment.new()
	environment.environment.background_mode = Environment.BG_COLOR
	environment.environment.background_color = background
	environment.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.environment.ambient_light_color = Color.WHITE
	environment.environment.ambient_light_energy = 0.65
	add_child(environment)
	IbjjfPavilion.box(self, "AwardsFloor", Vector3(0, -0.06, 0), Vector3(26, 0.12, 26), IbjjfPavilion.material(background, 0.85))
	var key: DirectionalLight3D = DirectionalLight3D.new()
	key.rotation_degrees = Vector3(-38, -25, 0)
	key.light_energy = 1.25
	key.shadow_enabled = true
	add_child(key)
	var camera: Camera3D = Camera3D.new()
	camera.fov = 40
	add_child(camera)
	camera.position = Vector3(0, 1.85, 6.5)
	camera.look_at(Vector3(0, 1.25, 0))
	camera.make_current()
	var placements: Dictionary = _medalists()
	for slot: int in range(MEDAL_ORDER.size()):
		var place: int = MEDAL_ORDER[slot]
		if placements.has(place):
			var x: float = (slot - 1) * PODIUM_SIZE.x / 3.15
			_add_athlete(int(placements[place]), Vector3(x, _step_height(podium, x), 0))
	official_arena = null
	_add_caption()


func _medalists() -> Dictionary:
	var cup: CareerTournament = session.cup
	var medalists: Dictionary = {}
	if cup != null and cup.rounds.size() >= 2:
		var final_result: PackedInt32Array = cup.rounds[-1]
		var finalists: PackedInt32Array = cup.rounds[-2]
		if final_result.size() == 1 and finalists.size() == 2:
			medalists[1] = final_result[0]
			medalists[2] = finalists[0] if finalists[1] == final_result[0] else finalists[1]
	medalists[session.last_summary.placement] = 0
	return medalists


func _step_height(podium: Node3D, x: float) -> float:
	# Use the imported walking surface under the center of each step.
	var highest: float = 0.0
	for item: Node in podium.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		var inverse: Transform3D = mesh.global_transform.affine_inverse()
		var from: Vector3 = inverse * Vector3(x, 2, 0)
		var to: Vector3 = inverse * Vector3(x, -1, 0)
		for surface: int in range(mesh.mesh.get_surface_count()):
			var arrays: Array = mesh.mesh.surface_get_arrays(surface)
			var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
			var indices: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
			for index: int in range(0, indices.size(), 3):
				var hit: Variant = Geometry3D.segment_intersects_triangle(
					from, to, vertices[indices[index]], vertices[indices[index + 1]], vertices[indices[index + 2]]
				)
				if hit != null:
					highest = maxf(highest, (mesh.global_transform * (hit as Vector3)).y)
	return highest


func _add_athlete(entrant: int, on_step: Vector3) -> void:
	var player: bool = entrant == 0
	var rig: FighterRig = FighterRig.new()
	add_child(rig)
	var profile: CafProfile = session.profile if player else null
	var character: String = profile.character() if profile != null else (ArenaSetup.BLUE_CHARACTER if player else ArenaSetup.RED_CHARACTER)
	var appearance: Dictionary = ArenaSetup.bout_appearance(
		official_arena, profile.appearance() if profile != null else {}, not player,
		official_arena.blue_gym_id if player else ""
	)
	rig.setup(ArenaSetup.BLUE_COLOR if player else ArenaSetup.RED_COLOR, character, appearance)
	if profile != null:
		profile.apply_to(rig)
	ExtraMotion.install(rig, BoutCeremony.LIBRARY_PATH)
	var cheer: bool = player and session.last_summary.placement == 1
	rig.play_clip(PODIUM_CHEER if cheer else PostBoutClips.WAIT_CLIPS[0 if player else 1], true, 0)
	if not cheer:
		rig.anim_player.seek(rig.animation_cycle.start_seconds, true)
	rig.advance_pose(0)
	rig.position = on_step + Vector3.UP * MatContact.new(rig).lift()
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
	for rig: FighterRig in athletes:
		rig.advance_pose(delta)
		if rig.current_clip() == PODIUM_CHEER and rig.current_position() >= rig.animation_cycle.start_seconds:
			PostBoutClips.settle(rig)
	_elapsed += delta
	if _elapsed >= DURATION_SECONDS:
		_finish()


func _unhandled_input(event: InputEvent) -> void:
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
