extends SceneTree
## Evidência de analysis/graphics_gap/README.md (06/12/2026): variantes de luz e
## pele intercaladas na mesma execução no bowl, com capturas e ms de GPU.
## v0 = valores de antes; v4 = o que foi aplicado. _make_sky() guarda os valores
## do céu hemisférico testado e rejeitado (+2,2 ms). Rodar no Windows:
## Godot_v4.7.2-stable_win64.exe --path <projeto>\godot -s <este arquivo>
## Saída: %TEMP%\openmat_gfx\v<N>_{stand,mount}.png e "GPU vN x ms" no console.
var OUT: String = OS.get_environment("TEMP").replace("\\", "/") + "/openmat_gfx/"
var arena: GrapplingArena
var key: SpotLight3D
var env: Environment
var skins: Array[StandardMaterial3D] = []
var cloths: Array[StandardMaterial3D] = []
var base_env: Environment
var sky: Sky
const N: int = 5

func _initialize() -> void:
	DirAccess.make_dir_recursive_absolute(OUT)
	arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.practice = true
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	current_scene = arena
	_run()

func _collect(node: Node) -> void:
	if node is MeshInstance3D and (node as MeshInstance3D).material_override is StandardMaterial3D:
		var m: StandardMaterial3D = (node as MeshInstance3D).material_override
		if m.rim_enabled:
			skins.append(m)
		elif m.normal_enabled:
			cloths.append(m)
	for c: Node in node.get_children():
		_collect(c)

func _make_sky() -> Sky:
	var p: ProceduralSkyMaterial = ProceduralSkyMaterial.new()
	p.sky_top_color = Color(1.0, 0.96, 0.9)
	p.sky_horizon_color = Color(0.62, 0.66, 0.74)
	p.ground_horizon_color = Color(0.62, 0.66, 0.74)
	p.ground_bottom_color = Color(0.42, 0.46, 0.5)
	p.sky_curve = 0.35
	p.ground_curve = 0.35
	p.sun_angle_max = 0.0
	var s: Sky = Sky.new()
	s.sky_material = p
	s.radiance_size = Sky.RADIANCE_SIZE_64
	s.process_mode = Sky.PROCESS_MODE_QUALITY
	return s

var fills: Array[OmniLight3D] = []
var fill_pos: Array[Vector3] = []

func _apply(v: int) -> void:
	# 0 base; 1 key offset; 2 +kicker/fill/ambient; 3 +skin; 4 +grade
	if v >= 1:
		key.position = Vector3(3.2, 9.0, 2.6)
		key.look_at(Vector3.ZERO)
		key.shadow_blur = 1.2 if v >= 2 else 2.0
	else:
		key.position = Vector3(0, 9, 0)
		key.rotation_degrees = Vector3(-90, 0, 0)
		key.shadow_blur = 2.0
	if v >= 3:
		fills[0].position = Vector3(-5.5, 3.2, -4.5)
		fills[0].light_energy = 1.8
		fills[1].position = Vector3(-4.5, 3.0, 5.0)
		fills[1].light_energy = 0.9
		fills[1].light_color = Color("#ffe9d6")
		env.ambient_light_color = Color("#d6cdc8")
		env.ambient_light_energy = 0.3
		key.light_energy = 3.0
	else:
		for i: int in 2:
			fills[i].position = fill_pos[i]
			fills[i].light_energy = 1.6
			fills[i].light_color = Color("#dfe8ff")
		env.ambient_light_color = Color("#aab6d6")
		key.light_energy = 2.6
	for m: StandardMaterial3D in skins:
		m.normal_scale = 0.3 if v >= 4 else 0.2
		m.roughness = 0.45 if v >= 4 else 0.6
		m.rim = 0.3 if v >= 4 else 0.2
	for m: StandardMaterial3D in cloths:
		m.normal_scale = 0.3 if v >= 4 else 0.15
	env.adjustment_saturation = 1.1 if v >= 4 else 1.0

func _wait(frames: int) -> void:
	for i: int in frames:
		await process_frame

func _gpu(frames: int) -> float:
	var rid: RID = root.get_viewport_rid()
	var total: float = 0.0
	for i: int in frames:
		await process_frame
		total += RenderingServer.viewport_get_measured_render_time_gpu(rid)
	return total / frames

func _shot(name: String) -> void:
	await RenderingServer.frame_post_draw
	var img: Image = root.get_texture().get_image()
	img.resize(1280, 720, Image.INTERPOLATE_LANCZOS)
	img.save_png(OUT + name + ".png")

func _run() -> void:
	RenderingServer.viewport_set_measure_render_time(root.get_viewport_rid(), true)
	await _wait(60)
	arena.get_node("RenderBudget").process_mode = Node.PROCESS_MODE_DISABLED
	root.scaling_3d_scale = 1.0
	key = arena.find_child("LuzPrincipal", true, false) as SpotLight3D
	env = (arena.find_child("Ambiente", true, false) as WorldEnvironment).environment
	for n: String in ["LuzTatame0", "LuzTatame3"]:
		fills.append(arena.find_child(n, true, false) as OmniLight3D)
		fill_pos.append(fills[-1].position)
	_collect(arena.fighter_a)
	_collect(arena.fighter_b)
	print("skins ", skins.size(), " cloths ", cloths.size())
	for v: int in N:
		_apply(v)
		await _wait(20)
		await _shot("v%d_stand" % v)
	PracticeDrills.stage(arena, "GROUND_MOUNT", false, 1.0, "")
	await _wait(120)
	for v: int in N:
		_apply(v)
		await _wait(20)
		await _shot("v%d_mount" % v)
	var sums: Array[float] = [0.0, 0.0, 0.0, 0.0, 0.0]
	for r: int in 8:
		for v: int in N:
			_apply(v)
			await _wait(15)
			sums[v] += await _gpu(45)
	for v: int in N:
		print("GPU v%d %.2f ms" % [v, sums[v] / 8.0])
	quit()
