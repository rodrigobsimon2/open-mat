class_name SubmissionReplay
extends CanvasLayer
## Isolated playback. Never drive the live bout's animation callbacks or scoring.

var clip: SubmissionHighlight
var rigs: Array[FighterRig] = []
var camera: Camera3D
var cursor := 0.0
var progress: ColorRect
var _paused_before: bool


static func play(parent: Node, recording: SubmissionHighlight) -> void:
	if recording == null or recording.frames.size() < 2:
		return
	var replay := SubmissionReplay.new()
	replay.clip = recording
	replay.layer = 100
	replay.process_mode = Node.PROCESS_MODE_ALWAYS
	parent.add_child(replay)


func _ready() -> void:
	_paused_before = get_tree().paused
	get_tree().paused = true
	var screen := SubViewportContainer.new()
	screen.stretch = true
	add_child(screen)
	screen.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var view := SubViewport.new()
	view.own_world_3d = true
	view.msaa_3d = Viewport.MSAA_2X
	screen.add_child(view)
	camera = Camera3D.new()
	view.add_child(camera)
	camera.environment = Environment.new()
	camera.environment.background_mode = Environment.BG_COLOR
	camera.environment.background_color = Color("#101722")
	camera.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	camera.environment.ambient_light_color = Color("#bac9df")
	camera.environment.ambient_light_energy = 0.7
	var key := DirectionalLight3D.new()
	key.rotation_degrees = Vector3(-58, -32, 0)
	key.shadow_enabled = true
	view.add_child(key)
	var mat := MeshInstance3D.new()
	var plane := PlaneMesh.new()
	plane.size = Vector2(60, 60)
	var vinyl := IbjjfTatamiSurface.material().duplicate() as StandardMaterial3D
	vinyl.albedo_color = Color("#36445a")
	vinyl.uv1_scale *= 60
	plane.material = vinyl
	mat.mesh = plane
	view.add_child(mat)
	for i in 2:
		var rig := FighterRig.new()
		view.add_child(rig)
		var look: Array = clip.fighters[i]
		rig.setup(ArenaSetup.BLUE_COLOR if i == 0 else ArenaSetup.RED_COLOR, look[0], look[1])
		if rig.skeleton.get_bone_count() != look[3]:
			queue_free()
			return
		rig.get_node("ModelRoot").scale = look[2]
		rigs.append(rig)
	var banner := BroadcastPanel.new()
	banner.position = Vector2(76, 62)
	banner.size = Vector2(202, 56)
	banner.stripe = BroadcastStyle.RED
	add_child(banner)
	var title := BroadcastStyle.label(LocalText.label("REPLAY"), 30, Color.WHITE, true)
	title.position = Vector2(34, 7)
	banner.add_child(title)
	var back := PadGlyphs.rich(LocalText.prompt("○ BACK"), 24, Color.WHITE, BroadcastStyle.font(true))
	back.position = Vector2(80, 975)
	back.size = Vector2(360, 56)
	add_child(back)
	progress = ColorRect.new()
	progress.position.y = 1074
	progress.color = BroadcastStyle.RED
	add_child(progress)
	_pose()


func _process(delta: float) -> void:
	cursor += delta * SubmissionHighlight.FPS
	if cursor >= clip.frames.size():
		queue_free()
	else:
		_pose()


func _pose() -> void:
	var index := int(cursor)
	var a: Array = clip.frames[index]
	var b: Array = clip.frames[mini(index + 1, clip.frames.size() - 1)]
	var t := cursor - index
	camera.transform = a[0].interpolate_with(b[0], t)
	camera.fov = lerpf(a[1], b[1], t)
	var offset := 0
	var from_pose: Array = a[2]
	var to_pose: Array = b[2]
	for rig in rigs:
		rig.transform = from_pose[offset].interpolate_with(to_pose[offset], t)
		offset += 1
		for bone in rig.skeleton.get_bone_count():
			rig.skeleton.set_bone_pose(bone, from_pose[offset].interpolate_with(to_pose[offset], t))
			offset += 1
	progress.size = Vector2(1920 * cursor / clip.frames.size(), 6)


func _input(event: InputEvent) -> void:
	if event is InputEventJoypadButton or event is InputEventMouseButton:
		get_viewport().set_input_as_handled()
		if event.is_pressed() and (event is InputEventMouseButton or event.button_index in [JOY_BUTTON_A, JOY_BUTTON_B]):
			queue_free()


func _exit_tree() -> void:
	get_tree().paused = _paused_before
