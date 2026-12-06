extends SceneTree
## Before/after of FullQualityLook in the bowl, standing and in the mount
## (06/12/2026). v0 = the Mobile-era picture (no SSAO/SSIL/PCSS/scattering),
## v1 = FullQualityLook. Prints the GPU ms of each on a real GPU.
## godot --path godot -s tools/capture_full_quality.gd -- <out_dir>
var arena: GrapplingArena
var out_dir: String = "user://full_quality"


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if not args.is_empty():
		out_dir = args[0]
	DirAccess.make_dir_recursive_absolute(out_dir)
	arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.practice = true
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	current_scene = arena
	_run()


func _variant(full: bool) -> void:
	var world: WorldEnvironment = arena.find_child("Ambiente", true, false) as WorldEnvironment
	world.environment.ssao_enabled = full
	world.environment.ssil_enabled = full
	for light: Node in arena.find_children("*", "Light3D", true, false):
		if (light as Light3D).shadow_enabled:
			(light as Light3D).light_size = FullQualityLook.KEY_SIZE_M if full else 0.0
			(light as Light3D).shadow_blur = FullQualityLook.KEY_SHADOW_BLUR if full else 1.2
	for node: Node in arena.find_children("*", "MeshInstance3D", true, false):
		var material: StandardMaterial3D = (node as MeshInstance3D).material_override as StandardMaterial3D
		if material != null and material.rim_enabled:
			material.subsurf_scatter_enabled = full


func _wait(frames: int) -> void:
	for i: int in frames:
		await process_frame


func _gpu(frames: int) -> float:
	var total: float = 0.0
	for i: int in frames:
		await process_frame
		total += RenderingServer.viewport_get_measured_render_time_gpu(root.get_viewport_rid())
	return total / frames


func _shot(name: String) -> void:
	await RenderingServer.frame_post_draw
	root.get_texture().get_image().save_png(out_dir.path_join(name + ".png"))


func _run() -> void:
	RenderingServer.viewport_set_measure_render_time(root.get_viewport_rid(), true)
	await _wait(30)
	arena.get_node("RenderBudget").process_mode = Node.PROCESS_MODE_DISABLED
	root.scaling_3d_scale = 1.0
	for pose: String in ["stand", "mount"]:
		if pose == "mount":
			PracticeDrills.stage(arena, "GROUND_MOUNT", false, 1.0, "")
			await _wait(90)
		for v: int in 2:
			_variant(v == 1)
			await _wait(10)
			await _shot("v%d_%s" % [v, pose])
			print("GPU v%d %s %.2f ms" % [v, pose, await _gpu(30)])
	quit()
