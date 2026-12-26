extends SceneTree
## What each piece of the picture costs on this machine, to set the levels of
## GraphicsQuality (operator 24/12/2026, on his Windows laptop: "tá jogável mas bem
## lento"). One arena in full quality; each variant is switched on, measured and switched
## back, three rounds interleaved, because the laptop heats up and run against run says
## nothing (measured 29/11/2026). The cost is the viewport's own GPU and CPU render time;
## the frame interval is printed too, with vsync off.
## Needs a real GPU and a window:
##   Godot_v4.7.2-stable_win64_console.exe --path godot --fullscreen -s tools/measure_quality_cost.gd -- <out.tsv> [ruleset…]
## At 1080p, QUALITY_ONLY="high;scale 4/3;scale 2" compares native, 1440p and 2160p
## internal rendering. Higher scales are opt-in to avoid overloading small GPUs.

const ARENA: PackedScene = preload("res://arena/grappling_arena.tscn")
## QUALITY_QUICK=1 in the environment runs a few frames of each variant, to try the script
## where the numbers mean nothing (software rendering).
static var QUICK: bool = OS.get_environment("QUALITY_QUICK") == "1"
## QUALITY_FRAMES and QUALITY_ROUNDS shorten a run: at 4 frames a second the full table
## took 37 minutes on the operator's laptop. QUALITY_ONLY="high;low" keeps those variants.
static var SAMPLE_FRAMES: int = 2 if QUICK else maxi(8, int(OS.get_environment("QUALITY_FRAMES")) if OS.has_environment("QUALITY_FRAMES") else 72)
static var SETTLE_FRAMES: int = 2 if QUICK else maxi(4, SAMPLE_FRAMES / 3)
static var WARM_UP_FRAMES: int = 4 if QUICK else 120
static var ROUNDS: int = 1 if QUICK else maxi(1, int(OS.get_environment("QUALITY_ROUNDS")) if OS.has_environment("QUALITY_ROUNDS") else 3)

var _lines: PackedStringArray = []
var _arena: GrapplingArena
var _lens: CameraAttributes


func _initialize() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.is_empty() or DisplayServer.get_name() == "headless":
		push_error("Expected an output file and a window, e.g. -- C:/Temp/quality.tsv ibjjf_open")
		quit(2)
		return
	DisplayServer.window_set_vsync_mode(DisplayServer.VSYNC_DISABLED)
	_say("# %s · %s · %s · window %s" % [RenderingServer.get_video_adapter_name(), RenderingServer.get_current_rendering_method(), OS.get_name(), root.size])
	_say("ruleset\tvariant\tgpu_ms\tcpu_ms\tframe_ms\tticks_per_frame\ttriangles\tdraw_calls\tframe_p95_ms\tscale")
	for ruleset: String in (args.slice(1) if args.size() > 1 else PackedStringArray(["ibjjf_open"])):
		await _measure(ruleset)
	var file: FileAccess = FileAccess.open(args[0], FileAccess.WRITE)
	if file == null:
		push_error("Cannot write %s" % args[0])
		quit(1)
		return
	file.store_string("\n".join(_lines) + "\n")
	file.close()
	quit(0)


func _say(line: String) -> void:
	print(line)
	_lines.append(line)


func _measure(ruleset: String) -> void:
	GraphicsQuality.choose(GraphicsQuality.HIGH, root)
	_arena = ARENA.instantiate()
	_arena.ruleset = ruleset
	root.add_child(_arena)
	var budget: Node = _arena.get_node_or_null("RenderBudget")
	if budget != null:
		budget.free()  # it would change the resolution under the measurement
	Engine.max_fps = 0
	root.scaling_3d_scale = 1.0
	RenderingServer.viewport_set_measure_render_time(root.get_viewport_rid(), true)
	_lens = _arena.fight_camera.attributes
	for frame: int in WARM_UP_FRAMES:
		await process_frame
	var only: PackedStringArray = OS.get_environment("QUALITY_ONLY").split(";", false)
	var variants: Array[Dictionary] = _variants().filter(func(variant: Dictionary) -> bool: return only.is_empty() or variant["name"] in only)
	var samples: Dictionary = {}
	for round_index: int in ROUNDS:
		for variant: Dictionary in variants:
			(variant["on"] as Callable).call()
			var row: PackedFloat64Array = await _sample()
			(variant["off"] as Callable).call()
			print("  round %d  %s  gpu %.1f  frame %.1f" % [round_index + 1, variant["name"], row[0], row[2]])
			samples[variant["name"]] = (samples.get(variant["name"], []) as Array) + [row]
	for variant: Dictionary in variants:
		var row: PackedFloat64Array = _median(samples[variant["name"]])
		_say("%s\t%s\t%.2f\t%.2f\t%.2f\t%.1f\t%d\t%d\t%.2f\t%.4f" % [
			ruleset, variant["name"], row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]
		])
	_arena.free()
	await process_frame


func _sample() -> PackedFloat64Array:
	## Median GPU ms, CPU ms and frame interval over SAMPLE_FRAMES (a change of settings
	## compiles pipelines, and those frames would carry a mean), and what was drawn.
	for frame: int in SETTLE_FRAMES:
		await process_frame
	var rid: RID = root.get_viewport_rid()
	var gpu: Array[float] = []
	var cpu: Array[float] = []
	var frames: Array[float] = []
	var started: int = Time.get_ticks_usec()
	var first_tick: int = Engine.get_physics_frames()
	for frame: int in SAMPLE_FRAMES:
		await process_frame
		gpu.append(RenderingServer.viewport_get_measured_render_time_gpu(rid))
		cpu.append(RenderingServer.viewport_get_measured_render_time_cpu(rid) + RenderingServer.get_frame_setup_time_cpu())
		frames.append((Time.get_ticks_usec() - started) / 1000.0)
		started = Time.get_ticks_usec()
	gpu.sort()
	cpu.sort()
	frames.sort()
	var middle: int = SAMPLE_FRAMES >> 1
	return [
		gpu[middle], cpu[middle], frames[middle], float(Engine.get_physics_frames() - first_tick) / SAMPLE_FRAMES,
		Performance.get_monitor(Performance.RENDER_TOTAL_PRIMITIVES_IN_FRAME), Performance.get_monitor(Performance.RENDER_TOTAL_DRAW_CALLS_IN_FRAME),
		frames[ceili(SAMPLE_FRAMES * 0.95) - 1], root.scaling_3d_scale,
	]


static func _median(rows: Array) -> PackedFloat64Array:
	## Column by column, the middle value of the rounds.
	var out: PackedFloat64Array = []
	for column: int in (rows[0] as PackedFloat64Array).size():
		var values: Array[float] = []
		for row: PackedFloat64Array in rows:
			values.append(row[column])
		values.sort()
		@warning_ignore("integer_division")
		out.append(values[values.size() / 2])
	return out


func _variants() -> Array[Dictionary]:
	var high: Callable = _level.bind(GraphicsQuality.HIGH)
	var none: Callable = func() -> void: pass
	var list: Array[Dictionary] = [{"name": "high", "on": none, "off": none}]
	if not OS.get_environment("QUALITY_ONLY").is_empty():
		list.append(_one("scale 4/3", func() -> void: root.scaling_3d_scale = 4.0 / 3.0, _scale_back))
		list.append(_one("scale 2", func() -> void: root.scaling_3d_scale = 2.0, _scale_back))
	list.append(_one("msaa 2x", func() -> void: root.msaa_3d = Viewport.MSAA_2X, high))
	list.append(_one("msaa off + fxaa", _fxaa, high))
	list.append(_one("ssao off", _environments.bind("ssao_enabled", false), high))
	list.append(_one("ssil off", _environments.bind("ssil_enabled", false), high))
	list.append(_one("glow off", _glow.bind(false), _glow.bind(true)))
	list.append(_one("skin scatter off", func() -> void: RenderingServer.sub_surface_scattering_set_quality(RenderingServer.SUB_SURFACE_SCATTERING_QUALITY_DISABLED), high))
	list.append(_one("shadow 2048, lowest filter", _small_shadows, high))
	list.append(_one("no pcss", _key_lights.bind(false), _key_lights.bind(true)))
	list.append(_one("no shadows", _shadows.bind(false), _shadows.bind(true)))
	list.append(_one("focus off", func() -> void: _arena.fight_camera.attributes = null, high))
	list.append(_one("lod 4 px", func() -> void: root.mesh_lod_threshold = 4.0, high))
	list.append(_one("scale 0.75", func() -> void: root.scaling_3d_scale = 0.75, _scale_back))
	list.append(_one("scale 0.75 fsr", _fsr.bind(0.75), _scale_back))
	list.append(_one("scale 0.5 fsr", _fsr.bind(0.5), _scale_back))
	list.append(_one("no crowd", _show.bind("Crowd", false), _show.bind("Crowd", true)))
	list.append(_one("no multimesh", _show.bind("MultiMeshInstance3D", false), _show.bind("MultiMeshInstance3D", true)))
	list.append(_one("no background bouts", _show.bind("IbjjfBackgroundBouts", false), _show.bind("IbjjfBackgroundBouts", true)))
	list.append(_one("medium", _level.bind(GraphicsQuality.MEDIUM), high))
	list.append(_one("low", _level.bind(GraphicsQuality.LOW), high))
	list.append(_on_low("scale 0.75 fsr", _fsr.bind(0.75), _scale_back))
	list.append(_on_low("scale 0.75", func() -> void: root.scaling_3d_scale = 0.75, _scale_back))
	list.append(_on_low("scale 0.5", func() -> void: root.scaling_3d_scale = 0.5, _scale_back))
	list.append(_on_low("glow off", _glow.bind(false), _glow.bind(true)))
	list.append(_on_low("no shadows", _shadows.bind(false), _shadows.bind(true)))
	list.append(_on_low("no multimesh", _show.bind("MultiMeshInstance3D", false), _show.bind("MultiMeshInstance3D", true)))
	list.append(_on_low("no background bouts", _show.bind("IbjjfBackgroundBouts", false), _show.bind("IbjjfBackgroundBouts", true)))
	return list


func _on_low(name: String, on: Callable, off: Callable) -> Dictionary:
	## A variant measured on top of the LOW level.
	var both_on: Callable = func() -> void:
		_level(GraphicsQuality.LOW)
		on.call()
	var both_off: Callable = func() -> void:
		off.call()
		_level(GraphicsQuality.HIGH)
	return _one("low, " + name, both_on, both_off)


func _glow(on: bool) -> void:
	## Only the glow this script took away comes back: not every hall has it.
	for world: WorldEnvironment in _arena.find_children("*", "WorldEnvironment", true, false):
		var environment: Environment = world.environment
		if environment != null and not on and environment.glow_enabled:
			environment.set_meta("measured_glow", true)
			environment.glow_enabled = false
		elif environment != null and on and environment.has_meta("measured_glow"):
			environment.glow_enabled = true


func _fxaa() -> void:
	root.msaa_3d = Viewport.MSAA_DISABLED
	root.screen_space_aa = Viewport.SCREEN_SPACE_AA_FXAA


func _small_shadows() -> void:
	RenderingServer.directional_shadow_atlas_set_size(2048, true)
	root.positional_shadow_atlas_size = 2048
	RenderingServer.directional_soft_shadow_filter_set_quality(RenderingServer.SHADOW_QUALITY_SOFT_VERY_LOW)
	RenderingServer.positional_soft_shadow_filter_set_quality(RenderingServer.SHADOW_QUALITY_SOFT_VERY_LOW)


static func _one(name: String, on: Callable, off: Callable) -> Dictionary:
	return {"name": name, "on": on, "off": off}


func _level(level: String) -> void:
	## A whole level, with the knobs an arena reads only when it is built.
	GraphicsQuality.choose(level, root)
	_environments("ssao_enabled", GraphicsQuality.knob("ssao"))
	_environments("ssil_enabled", GraphicsQuality.knob("ssil"))
	_key_lights(GraphicsQuality.knob("pcss"))
	_arena.fight_camera.attributes = _lens if GraphicsQuality.knob("focus") else null


func _environments(property: String, value: Variant) -> void:
	for world: WorldEnvironment in _arena.find_children("*", "WorldEnvironment", true, false):
		if world.environment != null:
			world.environment.set(property, value)


func _key_lights(sized: bool) -> void:
	for light: Light3D in _arena.find_children("*", "Light3D", true, false):
		if light.shadow_enabled or light.has_meta("measured_shadow"):
			light.light_size = FullQualityLook.KEY_SIZE_M if sized and not light is DirectionalLight3D else 0.0
			light.light_angular_distance = FullQualityLook.KEY_ANGULAR_DEG if sized and light is DirectionalLight3D else 0.0


func _shadows(on: bool) -> void:
	for light: Light3D in _arena.find_children("*", "Light3D", true, false):
		if light.shadow_enabled and not on:
			light.set_meta("measured_shadow", true)
			light.shadow_enabled = false
		elif on and light.has_meta("measured_shadow"):
			light.shadow_enabled = true


func _fsr(scale: float) -> void:
	root.scaling_3d_mode = Viewport.SCALING_3D_MODE_FSR
	root.scaling_3d_scale = scale


func _scale_back() -> void:
	root.scaling_3d_mode = Viewport.SCALING_3D_MODE_BILINEAR
	root.scaling_3d_scale = 1.0


func _show(type: String, shown: bool) -> void:
	for node: Node in _arena.find_children("*", type, true, false):
		# Only what this script hid comes back: some of these are hidden by the arena.
		if node is Node3D and not shown and (node as Node3D).visible:
			node.set_meta("measured_hidden", true)
			(node as Node3D).visible = false
		elif shown and node.has_meta("measured_hidden"):
			node.remove_meta("measured_hidden")
			(node as Node3D).visible = true
