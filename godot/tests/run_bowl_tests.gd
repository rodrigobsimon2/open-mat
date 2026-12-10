extends SceneTree
## Bowl venue geometry (operator package, 24/11/2026) and fighters resting on it.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_profile()
	_test_lift()
	_test_picture_quality()
	for layout: String in [BoutRules.VENUE_BOWL, BoutRules.VENUE_IBJJF_MAT, BoutRules.VENUE_ADCC_MAT, BoutRules.VENUE_ADCC_WORLDS, BoutRules.VENUE_UFC_OPENS]:
		var stage: Node3D = Node3D.new()
		root.add_child(stage)
		EventVenue.install_broadcast_lights(stage, layout)
		_expect(stage.has_node("BroadcastTruss/Braces") and stage.get_node("BroadcastBankLeft").get_child_count() == 5 and stage.has_node("BroadcastBankRight/Panel3"), "paired panel banks for " + layout)
		var audio: FightSfx = FightSfx.new()
		audio.venue_layout = layout
		stage.add_child(audio)
		var bus: StringName = audio._round_voice.bus
		var index: int = AudioServer.get_bus_index(bus)
		_expect(index > 0 and AudioServer.get_bus_effect(index, 1) is AudioEffectReverb, "room reflections for " + layout)
		stage.free()
		_expect(AudioServer.get_bus_index(bus) < 0, "room bus released for " + layout)
	_test_full_quality_look()
	await _test_fighters_rest_on_ramp()
	print("Godot bowl tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_profile() -> void:
	var c: float = BowlGeometry.CENTER_APOTHEM_M
	var r: float = BowlGeometry.RAMP_APOTHEM_M
	_expect(
		is_equal_approx(c, OctagonBoundary.WALL_APOTHEM_M),
		"flat centre = original octagon fighting area (4.63 m)"
	)
	_expect(BowlGeometry.floor_height(Vector2.ZERO) == 0.0, "flat centre at y = 0")
	_expect(
		BowlGeometry.floor_height(Vector2(c - 0.01, 0.0)) == 0.0, "centre is flat up to its apothem"
	)
	_expect(
		is_equal_approx(
			BowlGeometry.floor_height(Vector2(BowlGeometry.HALF_WIDTH_M, 0.0)),
			BowlGeometry.RAMP_HEIGHT_M
		),
		"rim top at full wall height"
	)
	var middle: float = BowlGeometry.floor_height(Vector2((c + r) / 2.0, 0.0))
	_expect(
		is_equal_approx(middle, BowlGeometry.RAMP_HEIGHT_M * pow(0.5, 1.85)),
		"wall follows h t^1.85 (%.3f)" % middle
	)
	var diagonal: Vector2 = Vector2((c + r) / 2.0, 0.0).rotated(PI / 4.0)
	_expect(
		is_equal_approx(BowlGeometry.floor_height(diagonal), middle),
		"eight identical walls (45° faces)"
	)
	_expect(
		BowlGeometry.STUDIO_SCALE > 1.4,
		"studio enlarged with the bowl (x%.2f)" % BowlGeometry.STUDIO_SCALE
	)


func _test_picture_quality() -> void:
	# Operator 29/11/2026: "não poupe gpu ou cpu"; these cost under 2 ms there.
	var venue: Node = (
		(load("res://assets/venues/bowl/bowl_arena.tscn") as PackedScene).instantiate()
	)
	var world: WorldEnvironment = venue.get_node("Ambiente") as WorldEnvironment
	_expect(world.environment.glow_enabled, "the venue has its glare pass")
	_expect(
		int(ProjectSettings.get_setting("rendering/anti_aliasing/quality/msaa_3d")) == 2,
		"edges are smoothed with MSAA 4x"
	)
	# 06/12/2026 (analysis/graphics_gap/README.md): overhead, the key hid the
	# fighters' shadows under their own bodies and left the faces dark.
	var key: SpotLight3D = venue.get_node("LuzPrincipal") as SpotLight3D
	var aim: Vector3 = -key.basis.z
	var tilt_deg: float = rad_to_deg(aim.angle_to(Vector3.DOWN))
	_expect(
		tilt_deg > 15.0 and tilt_deg < 40.0,
		"key light off the vertical so shadows fall beside the fighters (%.1f deg)" % tilt_deg
	)
	var hit: Vector3 = key.position + aim * (key.position.y / -aim.y)
	_expect(hit.length() < 0.05, "key light still aims at the centre of the mat (%s)" % hit)
	for fill_name: String in ["LuzTatame0", "LuzTatame3"]:
		var fill: OmniLight3D = venue.get_node(fill_name) as OmniLight3D
		_expect(
			fill.position.y < 4.0 and not fill.shadow_enabled,
			"%s lights the fighters from the side, without a shadow map" % fill_name
		)
	_expect(
		world.environment.adjustment_saturation > 1.0
		and world.environment.adjustment_saturation <= 1.2,
		"colours slightly fuller than neutral, as in the original captures"
	)
	venue.free()


func _test_lift() -> void:
	var resting: Array[Vector4] = [Vector4(0.0, 0.1, 0.0, 0.1)]
	_expect(
		is_zero_approx(BowlGeometry.lift_for(resting)),
		"sphere touching the flat centre needs no lift"
	)
	var x: float = (BowlGeometry.CENTER_APOTHEM_M + BowlGeometry.RAMP_APOTHEM_M) / 2.0
	var on_ramp: Array[Vector4] = [Vector4(x, 0.1, 0.0, 0.1), Vector4(0.0, 0.1, 0.0, 0.1)]
	_expect(
		is_equal_approx(BowlGeometry.lift_for(on_ramp), BowlGeometry.floor_height(Vector2(x, 0.0))),
		"lift follows the highest floor under any sphere"
	)


func _test_full_quality_look() -> void:
	## M4 target (operator 06/12/2026): Forward+, SSAO/SSIL, soft key, skin scattering.
	_expect(str(ProjectSettings.get_setting("rendering/renderer/rendering_method")) == "forward_plus", "Forward+ renderer")
	var environment: Environment = Environment.new()
	FullQualityLook.apply_environment(environment)
	_expect(environment.ssao_enabled and environment.ssil_enabled, "contact occlusion and bounce light on")
	var arena: Node3D = Node3D.new()
	var world: WorldEnvironment = WorldEnvironment.new()
	world.environment = Environment.new()
	var key: SpotLight3D = SpotLight3D.new()
	key.shadow_enabled = true
	var fill: OmniLight3D = OmniLight3D.new()
	var sun: DirectionalLight3D = DirectionalLight3D.new()
	sun.shadow_enabled = true
	for node: Node in [world, key, fill, sun]:
		arena.add_child(node)
	FullQualityLook.apply(arena)
	_expect(world.environment.ssao_enabled, "the venue's environment gets the look")
	_expect(key.light_size > 0.0 and is_equal_approx(key.shadow_blur, FullQualityLook.KEY_SHADOW_BLUR), "the key casts a soft shadow from a light of real size")
	_expect(sun.light_angular_distance > 0.0, "a sun key gets an angular size")
	_expect(fill.light_size == 0.0, "shadowless fills are left alone")
	arena.free()
	var skin: StandardMaterial3D = StandardMaterial3D.new()
	FighterRig.add_skin_response(skin, 0.6)
	_expect(skin.subsurf_scatter_enabled and skin.subsurf_scatter_skin_mode, "skin scatters light")
	var venue_parent: Node3D = Node3D.new()
	var bowl: Node3D = EventVenue.install(venue_parent, BoutRules.named("ufc_bjj"))
	_expect(bowl.find_child("ScoreSheet", true, false) != null and bowl.find_child("StepNosing", true, false) != null, "judges desk and stand edges")
	var floor_mesh: MeshInstance3D = bowl.get_node("Bowl/ColisaoBowl/Superficie")
	_expect(floor_mesh.get_active_material(0).normal_texture != null, "woven bowl relief")
	var lit: Array[Node] = venue_parent.find_children("*", "WorldEnvironment", true, false)
	_expect(not lit.is_empty() and (lit[0] as WorldEnvironment).environment.ssao_enabled, "every arena gets the look when installed")
	venue_parent.free()


func _test_fighters_rest_on_ramp() -> void:
	## Fighters never climb the graduated walls (operator, 24/11/2026).
	var arena: GrapplingArena = (
		(load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	)
	root.add_child(arena)
	arena.set_physics_process(false)
	for state: String in ["GROUND_MOUNT", "NEUTRAL"]:
		arena._enter_idle_state(state)
		arena.grapple_anchor.position = Vector3(BowlGeometry.RAMP_APOTHEM_M, 0.0, 0.0)
		arena._clamp_fighters_above_tatame()
		for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
			for sphere: Vector4 in fighter.get_contact_world_spheres():
				_expect(
					(
						BowlGeometry.apothem_distance(Vector2(sphere.x, sphere.z)) + sphere.w
						<= BowlGeometry.CENTER_APOTHEM_M + 0.002
					),
					"%s body stays off the walls" % state
				)
		var gap: float = MatContact.pair_lift(arena._mat_a, arena._mat_b)
		_expect(absf(gap) < 0.005, "%s pair rests on the flat centre at the wall foot (%.3f m)" % [state, gap])
	var monster: MeshInstance3D = (
		arena.get_node_or_null("BowlArena/Bowl/Rampa2_monster") as MeshInstance3D
	)
	_expect(
		monster != null and monster.mesh.get_aabb().size.x > 1.0,
		"Monster ramp logo enlarged (> 1.0 m wide)"
	)
	arena.free()
