extends SceneTree
## Create-A-Fighter: original physique math (docs/criar_lutador.md), profile and screens.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_corner_weights()
	_test_blend()
	_test_slot_transforms()
	_test_profile()
	_test_archetypes()
	await _test_generic_characters()
	await _test_rig_shape()
	await _test_screen()
	await _test_title_menu()
	await _test_arena_blue_corner()
	print("Godot CAF tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_corner_weights() -> void:
	_expect(CafPhysique.corner_weights(50, 50) == PackedFloat32Array([0, 0, 0, 0]), "center: no corner")
	_expect(CafPhysique.corner_weights(100, 100) == PackedFloat32Array([100, 0, 0, 0]), "+X+Y corner")
	_expect(CafPhysique.corner_weights(0, 0) == PackedFloat32Array([0, 0, 0, 100]), "-X-Y corner")
	_expect(CafPhysique.corner_weights(100, 50) == PackedFloat32Array([50, 50, 0, 0]), "+X edge")
	_expect(CafPhysique.cell_to_value(40) == 100.0 and CafPhysique.cell_to_value(1) == 2.5, "grid step")


func _test_blend() -> void:
	var corners: Array = CafPhysique.table()["corners"]
	_expect(corners.size() == 4 and (corners[0] as Array).size() == 27, "4 corners x 27 slots")
	var at_corner: Array[Dictionary] = CafPhysique.blend(100, 100)
	_expect(at_corner[1]["s"].is_equal_approx(Vector4(1, 1.2, 1.2, 1.2)), "full weight = corner 0 pelvis")
	var center: Array[Dictionary] = CafPhysique.blend(50, 50)
	_expect(center[1]["s"].is_equal_approx(Vector4(1, 1.1, 1.1, 1.1)), "center = mean of corners")
	_expect(CafPhysique.blend(0, 0)[1]["s"].is_equal_approx(Vector4.ONE), "-X-Y corner keeps pelvis")


func _test_slot_transforms() -> void:
	var by_bone: Dictionary = CafPhysique.slot_transforms(100, 100)
	_expect(not by_bone.has("Bip Head"), "head alignment slot skipped")
	var neck: Transform3D = by_bone["Bip Neck"]
	_expect(neck.origin.is_equal_approx(Vector3(0, -0.005, 0)), "neck +0.5 cm mapped to Godot axes")
	var pelvis: Transform3D = by_bone["Bip Pelvis"]
	_expect(pelvis.basis.get_scale().is_equal_approx(Vector3.ONE * 1.2), "pelvis scale 1.2")
	_expect(is_equal_approx(CafPhysique.height_scale(185), 1.0), "185 cm is the reference size")


func _test_profile() -> void:
	var profile: CafProfile = CafProfile.new()
	profile.first_name = "x".repeat(40)
	profile.height_cm = 300
	profile.weight_lbs = 10
	profile.country = "zz"
	profile.clamp_values()
	_expect(profile.first_name.length() == 25, "25-char name like the original record")
	_expect(profile.height_cm == 228 and profile.weight_lbs == 135, "original height/weight ranges")
	_expect(profile.country == "br", "unknown country falls back")
	profile.physique_cell = Vector2i(40, 0)
	_expect(profile.physique_x() == 100.0 and profile.physique_y() == 100.0, "top-right = X100 Y100")
	profile.weight_lbs = 170
	_expect(profile.weight_class().begins_with("Welterweight"), "170 lbs is welterweight")
	var path: String = "user://caf_test/fighter.json"
	profile.first_name = "Rodrigo"
	_expect(profile.save(path) == OK, "profile saved")
	var loaded: CafProfile = CafProfile.load_saved(path)
	_expect(
		loaded != null and loaded.first_name == "Rodrigo" and loaded.physique_cell == Vector2i(40, 0),
		"profile round trip"
	)
	DirAccess.remove_absolute(ProjectSettings.globalize_path(path))


func _test_rig_shape() -> void:
	var rig: FighterRig = FighterRig.new()
	var other: FighterRig = FighterRig.new()
	root.add_child(rig)
	root.add_child(other)
	rig.setup(Color.WHITE)
	other.setup(Color.WHITE)
	var changed: int = CafPhysique.apply(rig, 100, 100, 200)
	_expect(changed > 0, "skin binds reshaped")
	var model: Node3D = rig.get_node("ModelRoot")
	_expect(is_equal_approx(model.scale.x, 200 * CafPhysique.HEIGHT_SCALE_PER_CM), "height scale")
	var mesh: MeshInstance3D = CafPhysique._skinned_meshes(rig)[0]
	var twin: MeshInstance3D = CafPhysique._skinned_meshes(other)[0]
	_expect(mesh.skin != twin.skin, "each fighter owns its reshaped skin")
	CafPhysique.apply(rig, 0, 0, 185)
	var originals: Array = mesh.get_meta(CafPhysique.ORIGINAL_BINDS_META)
	var pelvis_bind: int = -1
	for bind: int in range(mesh.skin.get_bind_count()):
		if mesh.skin.get_bind_name(bind) == &"Bip Pelvis":
			pelvis_bind = bind
	_expect(
		pelvis_bind >= 0 and mesh.skin.get_bind_pose(pelvis_bind).is_equal_approx(originals[pelvis_bind]),
		"reapplying starts from the original binds"
	)
	rig.free()
	other.free()
	await process_frame


func _test_screen() -> void:
	var screen: CreateAFighter = CreateAFighter.new()
	root.add_child(screen)
	await process_frame
	screen.set_physique_cell(Vector2i(20, 20))
	screen.move_physique(Vector2(3.4, -2.0))
	_expect(screen.profile.physique_cell == Vector2i(23, 18), "LS walks whole grid cells")
	var height: int = screen.profile.height_cm
	screen.change_height(2.5)
	_expect(screen.profile.height_cm == mini(height + 2, CafProfile.HEIGHT_MAX_CM), "RS changes cm")
	screen.profile.weight_lbs = 150
	var weight: int = screen.profile.weight_lbs
	screen.change_weight(1)
	_expect(screen.profile.weight_lbs == weight + 1, "R1 adds a pound")
	screen.change_weight(20)
	_expect(screen.profile.weight_lbs == 155, "R1 stays inside the division")
	screen.change_weight_class(1)
	_expect(screen.profile.weight_class().begins_with("Welterweight") and screen.profile.weight_lbs == 170, "R2 moves up a division")
	screen.change_weight_class(-5)
	_expect(screen.profile.weight_class().begins_with("Bantamweight") and screen.profile.weight_lbs == 135, "L2 moves down to the lightest division")
	screen.change_weight_class(20)
	_expect(screen.profile.weight_class().begins_with("Super Heavyweight") and screen.profile.weight_lbs == 300, "R2 stops at the heaviest division")
	_expect(CafProfile.WEIGHT_CLASSES.size() == 9, "nine divisions on the fighter card")
	_expect(screen.profile.ibjjf_weight_class() == "ULTRA HEAVY" and screen.profile.event_weight_class("IBJJF") == "ULTRA HEAVY", "IBJJF names its own divisions")
	_expect(screen.profile.event_weight_class("UFC BJJ").begins_with("SUPER HEAVYWEIGHT"), "other organizations use the card's division")
	screen.profile.weight_lbs = 170
	_expect(screen.profile.ibjjf_weight_class() == "MIDDLE", "170 lbs is an IBJJF middleweight")
	screen.profile.weight_lbs = 155
	screen.selected_rating = 0
	screen.select_rating(-3)
	_expect(screen.selected_appearance() == "face", "D-pad reaches the appearance rows")
	var face: int = screen.profile.face
	screen.upgrade_selected()
	_expect(screen.profile.face == posmod(face + 1, CafProfile.FACE_COUNT), "→ changes the face")
	screen._process(0.016)
	var face_parts: int = 0
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		if mesh is MeshInstance3D and screen.profile.character() in String((mesh as MeshInstance3D).mesh.resource_name):
			face_parts += 1
	_expect(face_parts > 0, "preview re-dressed with the chosen face")
	screen.selected_rating = 0
	var board: OnScreenKeyboard = screen.open_keyboard(0)
	screen.first_name_edit.text = ""
	board.cursor = Vector2i(0, 1)
	board.press(OnScreenKeyboard.ROWS[1][0])
	board.press("SPACE")
	board.press("DEL")
	board.switch_field(1)
	board.press("Z")
	_expect(screen.first_name_edit.text == "Q" and screen.last_name_edit.text.ends_with("Z"), "on-screen keyboard types into the name fields")
	screen.nickname_edit.text = ""
	board.press(OnScreenKeyboard.NEXT_FIELD)
	board.press("K")
	_expect(board.field_index == 2 and screen.nickname_edit.text == "K", "NEXT FIELD key reaches the nickname")
	_expect("▶ NICKNAME:  K_" in board.fields_text() and "LAST NAME" in board.fields_text(), "keyboard shows the three fields and the active one")
	board.press(OnScreenKeyboard.NEXT_FIELD)
	_expect(board.field_index == 0, "NEXT FIELD wraps to the first name")
	_expect(OnScreenKeyboard.NEXT_FIELD in OnScreenKeyboard.ROWS[4], "NEXT FIELD is a key the cursor can press")
	_expect(screen._typing(), "sticks and pads stay with the keyboard while it is open")
	board.close()
	await process_frame
	_expect(not screen._typing(), "keyboard closes")
	screen._process(0.016)
	var model: Node3D = screen.preview_rig.get_node("ModelRoot")
	_expect(
		is_equal_approx(model.scale.x, CafPhysique.height_scale(screen.profile.height_cm)),
		"preview follows the edited height"
	)
	_expect("CM" in screen.height_label.text and "LBS" in screen.weight_label.text, "readouts")
	screen.profile.archetype_id = "wrestler"
	screen.change_archetype(1)
	_expect(screen.archetype_label.text == "CLINCH FIGHTER", "△ cycles the archetype")
	_expect(screen.signature_labels[0].text != "", "signature techniques listed")
	screen.first_name_edit.text = "Test"
	screen.last_name_edit.text = "Fighter"
	screen.close(true)
	await process_frame
	var saved: CafProfile = CafProfile.load_saved()
	_expect(saved != null and saved.display_name() == "Test Fighter", "✕ saves the fighter")
	_expect(saved != null and saved.archetype_id == "clinch", "archetype saved with the fighter")


func _test_title_menu() -> void:
	var title: TitlePresentation = (
		load("res://arena/title_presentation.tscn").instantiate() as TitlePresentation
	)
	title.skip_to_main_menu = true
	root.add_child(title)
	await process_frame
	_expect(TitlePresentation.MENU_ITEMS[TitlePresentation.MENU_CREATE] == "CREATE A FIGHTER", "menu entry")
	_expect("TEST FIGHTER (BRA)" in title.featured_label.text, "featured bout shows created fighter")
	title.choose(TitlePresentation.MENU_CREATE)
	var screen: CreateAFighter = title.create_a_fighter
	_expect(screen != null and not title.main_menu_layer.visible, "CAF replaces the menu")
	screen.close(false)
	await process_frame
	_expect(title.main_menu_layer.visible, "○ returns to the main menu")
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(self)
	if soundtrack != null:
		soundtrack.player.stop()
		soundtrack.free()
	title.free()
	await process_frame


func _test_arena_blue_corner() -> void:
	var scene: GrapplingArena = (
		load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	)
	scene.caf_profile = CafProfile.load_saved()
	scene.caf_profile.height_cm = 200
	root.add_child(scene)
	scene.set_physics_process(false)
	await process_frame
	_expect(scene.blue_name == "Test Fighter", "blue corner uses the created fighter")
	_expect(
		is_equal_approx(scene.attributes_a.grappling_offense, scene.caf_profile.build_attributes().grappling_offense),
		"blue ratings come from the created fighter"
	)
	var points_before: int = scene.caf_profile.skill_points
	scene.end_by_decision(0, "decision")
	scene.end_by_decision(0, "decision")
	_expect(scene.caf_points_awarded == 5, "decision win pays 3 + 2 points")
	_expect(scene.caf_profile.skill_points == points_before + 5, "points banked once per bout")
	_expect(CafProfile.load_saved().wins == 1, "result saved to the career record")
	var model: Node3D = scene.fighter_a.get_node("ModelRoot")
	_expect(is_equal_approx(model.scale.x, CafPhysique.height_scale(200)), "blue fighter height")
	_expect(
		is_equal_approx((scene.fighter_b.get_node("ModelRoot") as Node3D).scale.x, 1.0),
		"red corner untouched"
	)
	scene.free()
	DirAccess.remove_absolute(ProjectSettings.globalize_path(CafProfile.SAVE_PATH))
	await process_frame


func _test_archetypes() -> void:
	_expect(CafArchetype.ids().size() == 6, "six grappling archetypes")
	var styles: Dictionary = CafArchetype.data()["styles"]
	_expect(styles.size() == 5 and styles.has("SAMBO"), "five original grappling templates")
	for id: String in CafArchetype.ids():
		var archetype: CafArchetype = CafArchetype.named(id)
		var levels: Dictionary = archetype.technique_levels()
		var valid: bool = not levels.is_empty()
		for key: String in levels:
			valid = valid and levels[key] >= 1 and levels[key] <= 3
		_expect(valid, "%s technique levels 1..3 from its template" % id)
		_expect(CafArchetype.overall(archetype.base_ratings(50.0)) == 60, "%s starts at overall 60" % id)
	var guard: CafArchetype = CafArchetype.named("guard_player")
	var passer: CafArchetype = CafArchetype.named("pressure_passer")
	_expect(guard.style() == passer.style(), "both BJJ archetypes share the BJJ template")
	_expect(guard.technique_levels() != passer.technique_levels(), "BJJ split shifts levels")
	var legs: PackedStringArray = CafArchetype.named("leg_locker").signature_techniques()
	_expect(legs.size() > 0 and RegEx.create_from_string("(?i)heel|ankle|knee|toe").search(legs[0]) != null, "leg locker signature")
	_expect(CafArchetype.rating_tier(74) == 0 and CafArchetype.rating_tier(75) == 1, "75 tier")
	_expect(CafArchetype.rating_tier(90) == 4, "90+ tier")
	var wrestler: CafArchetype = CafArchetype.named("wrestler")
	var heavy: Dictionary = wrestler.physical(100.0)
	var middle: Dictionary = wrestler.physical(50.0)
	_expect(heavy["strength"] - middle["strength"] == 5, "heavy physique +5 strength")
	var heavy_sum: int = heavy["strength"] + heavy["cardio"] + heavy["explosion"]
	var middle_sum: int = middle["strength"] + middle["cardio"] + middle["explosion"]
	_expect(absi(heavy_sum - middle_sum) <= 1, "physique trade is zero-sum")
	var ratings: Dictionary = guard.base_ratings(50.0)
	_expect(ratings["bottom_offense"] > ratings["takedown_offense"], "guard player shape kept")
	var attributes: GrapplingAttributes = guard.grappling_attributes(50.0)
	_expect(attributes.submission_offense == ratings["submission_offense"], "submission offense mapped")
	_expect(
		is_equal_approx(
			attributes.grappling_offense,
			(ratings["clinch_offense"] + ratings["takedown_offense"] + ratings["top_offense"] + ratings["bottom_offense"]) / 4.0
		),
		"positional mean"
	)
	_test_progression()
	_expect(CafArchetype.named("unknown").definition["id"] == "wrestler", "unknown id falls back")
	var techniques: Array = CafArchetype.data()["techniques"]
	_expect(techniques.size() > 100 and Array(techniques[0]["costs"]).map(func(v: Variant) -> int: return int(v)) == [100, 200, 300], "original level costs")


func _test_progression() -> void:
	var profile: CafProfile = CafProfile.new()
	profile.archetype_id = "wrestler"
	_expect(profile.overall() == 60, "new fighter overall 60")
	_expect(profile.award_bout(1, true) == 6, "submission win: 3 + 2 + 1")
	_expect(profile.award_bout(-1, false) == 3, "loss still pays 3")
	_expect(profile.award_bout(0, false) == 3 and profile.record_text() == "1-1-1", "draw + record")
	_expect(CafProfile.upgrade_cost(69) == 1 and CafProfile.upgrade_cost(70) == 2, "cost tier 70")
	_expect(CafProfile.upgrade_cost(85) == 3 and CafProfile.upgrade_cost(95) == 4, "cost tiers 80/90")
	var before: int = profile.ratings()["strength"]
	_expect(profile.upgrade("strength") and profile.ratings()["strength"] == before + 1, "+1 rating")
	_expect(profile.skill_points == 12 - CafProfile.upgrade_cost(before), "points spent")
	_expect(profile.archetype_locked(), "spending locks the archetype")
	profile.cycle_archetype(1)
	_expect(profile.archetype_id == "wrestler", "locked archetype does not change")
	_expect(profile.refund("strength") and profile.skill_points == 12, "undo refunds the cost")
	profile.upgrades = {"cardio": 200}
	_expect(profile.ratings()["cardio"] == 99, "ratings cap at 99")
	profile.skill_points = 50
	_expect(not profile.can_upgrade("cardio"), "no upgrade past 99")
	var copy: CafProfile = CafProfile.from_dict(profile.to_dict())
	_expect(copy.skill_points == 50 and copy.upgrades["cardio"] == 200 and copy.wins == 1, "progress saved")


func _test_generic_characters() -> void:
	## Generic CAF characters (docs/modelos_genericos.md) replace the roster mesh.
	for character: String in ["fighter_blue", "fighter_red", "referee_ufc", "corner_a"]:
		_expect(CafCharacter.exists(character), "%s exported" % character)
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, "fighter_blue")
	var roster: bool = false
	var skinned: int = 0
	var textured: bool = false
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		roster = roster or mesh.mesh.resource_name.begins_with("fighter_001")
		if mesh.skin != null and mesh.get_parent() == rig.skeleton:
			skinned += 1
		var material: StandardMaterial3D = mesh.material_override as StandardMaterial3D
		textured = textured or (material != null and material.albedo_texture != null and material.albedo_texture.resource_path.ends_with("_skin.png"))
	_expect(not roster, "no real roster fighter mesh left")
	_expect(skinned >= 10, "CAF parts (merged per material) bound to the animated skeleton")
	_expect(textured, "composed skin atlas applied")
	_expect(CafCharacter.part_of("fighter_blue_mesh_12_ha_t_yVFighterSkin") == "ha_t", "part names")
	_expect(CafPhysique.apply(rig, 100, 100, 190) > 0, "physique still reshapes CAF meshes")
	rig.free()
	await process_frame
