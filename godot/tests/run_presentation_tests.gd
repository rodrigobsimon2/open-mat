extends SceneTree
## Imported original assets and live HUD state; appearance is reviewed by the operator.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (
		load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	)
	root.add_child(arena)
	arena.set_physics_process(false)
	_test_eye_resource_paths()
	_test_bars(arena)
	_test_stamina_values(arena)
	_test_eye_rig(arena.fighter_a, Color(0.18, 0.42, 0.82))
	_test_eye_rig(arena.fighter_b, Color(0.82, 0.22, 0.22))
	arena.reset_bout()
	arena._update_hud()
	_expect(
		is_equal_approx(arena.stamina_hud.blue_bar.current_fraction, 1.0),
		"reset refreshes new blue pool"
	)
	_expect(
		is_equal_approx(arena.stamina_hud.red_bar.current_fraction, 1.0),
		"reset refreshes new red pool"
	)
	await process_frame
	arena.free()
	print("Godot presentation tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_bars(arena: GrapplingArena) -> void:
	var hud: StaminaHud = arena.stamina_hud
	var count: int = 0
	for child: Node in hud.get_children():
		if child is StaminaBar:
			count += 1
	_expect(count == 2, "exactly two visual stamina bars")
	_expect(hud.blue_bar != hud.red_bar, "separate fighter bars")
	_expect(
		hud.blue_bar.reversed and not hud.red_bar.reversed,
		"opposing fill directions (red left, blue right)"
	)
	_expect(
		hud.red_bar.position.x < hud.blue_bar.position.x,
		"red corner on the left (broadcast layout)"
	)
	_expect(hud.blue_bar.fighter_color.b > hud.blue_bar.fighter_color.r, "blue fighter tint")
	_expect(hud.red_bar.fighter_color.r > hud.red_bar.fighter_color.b, "red fighter tint")
	for bar: StaminaBar in [hud.blue_bar, hud.red_bar]:
		_expect(bar.fill_texture.get_size() == Vector2(256, 32), "original bar dimensions")
		_expect("stamina_original/" in bar.fill_texture.resource_path, "recovered original graphic")


func _test_stamina_values(arena: GrapplingArena) -> void:
	var pool: StaminaPool = arena.state_machine.stamina_a
	pool.base_max = 100.0
	pool.current_max = 60.0
	pool.current = 50.0
	arena._update_hud()
	_expect(
		is_equal_approx(arena.stamina_hud.blue_bar.current_fraction, 0.5),
		"current divided by base, not ceiling"
	)
	_expect(
		is_equal_approx(arena.stamina_hud.blue_bar.ceiling_fraction, 0.6),
		"fatigue ceiling divided by base"
	)
	_expect(arena.stamina_hud.red_bar.current_fraction > 0.99, "blue fatigue does not change red")
	_expect(
		(
			not "Força" in ArenaStatusText.moves(arena)
			and not "Cardio" in ArenaStatusText.moves(arena)
		),
		"attributes hidden"
	)
	_expect(not "Stamina" in ArenaStatusText.moves(arena), "no numeric stamina readout")
	pool.current = 0.0
	arena._update_hud()
	_expect(
		is_zero_approx(arena.stamina_hud.blue_bar.current_fraction), "empty bar at zero stamina"
	)


func _test_eye_rig(rig: FighterRig, shorts_color: Color) -> void:
	var eyes: int = 0
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if "yVFighterEye" in mesh.mesh.resource_name:
			eyes += 1
			_test_eye_texture(mesh.material_override as StandardMaterial3D)
		elif "shorts_" in mesh.mesh.resource_name:
			var fitted: ShaderMaterial = mesh.material_override as ShaderMaterial
			var linear: Color = shorts_color.srgb_to_linear()
			_expect(
				(
					fitted != null
					and (fitted.get_shader_parameter("albedo") as Vector3).is_equal_approx(
						Vector3(linear.r, linear.g, linear.b)
					)
				),
				"fitted shorts keep fighter color"
			)
		elif "eyes_" in mesh.mesh.resource_name and "yVFighterSkin" in mesh.mesh.resource_name:
			_expect(
				(mesh.material_override as StandardMaterial3D).albedo_color.r < 0.9,
				"eyelid retains skin material"
			)
	_expect(eyes > 0, "original ocular mesh receives texture")


func _test_eye_texture(material: StandardMaterial3D) -> void:
	_expect(material != null, "dedicated textured ocular material")
	if material == null:
		return
	var texture: Texture2D = material.albedo_texture
	_expect(
		texture != null and texture.resource_path == FighterRig.EYE_DIFFUSE_PATH,
		"original recovered eye diffuse applied"
	)
	if texture == null:
		return
	var image: Image = texture.get_image()
	_expect(image.get_size() == Vector2i(128, 128), "original eye dimensions")
	var pupil: Color = image.get_pixel(64, 64)
	_expect(pupil.r < 0.05 and pupil.g < 0.05 and pupil.b < 0.05, "original dark pupil retained")
	_expect(image.has_mipmaps(), "original mip chain retained")


func _test_eye_resource_paths() -> void:
	# Editor previews and existing references must load the canonical DDS too.
	for filename: String in ["eye_diffuse.dds", "eye_diffuse_runtime.dds"]:
		var path: String = "res://assets/fighters/001/eyes/" + filename
		var texture: Texture2D = load(path) as Texture2D
		_expect(texture != null, "loadable eye resource: " + path)
		if texture != null:
			var image: Image = texture.get_image()
			_expect(image.get_data().size() == 87380, "complete mip payload: " + filename)
			_expect(image.get_mipmap_count() == 7, "seven mipmaps after base: " + filename)
