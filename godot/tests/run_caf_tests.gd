extends SceneTree
## Create-A-Fighter: original physique math (AGENTS.md), profile and screens.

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
	_test_event_kits()
	await _test_generic_characters()
	await _test_rig_shape()
	_test_generic_base_body()
	await _test_screen()
	await _test_title_menu()
	await _test_arena_blue_corner()
	print("Godot CAF tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _rig_parts(rig: FighterRig) -> Array[String]:
	var parts: Array[String] = []
	for mesh: Node in rig.skeleton.get_children():
		if mesh is MeshInstance3D and (mesh as MeshInstance3D).mesh != null:
			parts.append(CafCharacter.part_of((mesh as MeshInstance3D).mesh.resource_name))
	return parts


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
	var body: CafProfile = CafProfile.new()
	_expect(is_equal_approx(body.physique_x(), 50.0) and body.physique_y() == 50.0, "155 lb / 185 cm is the grid centre")
	body.weight_lbs = 230
	_expect(body.physique_x() > 75.0, "heavier for the same height = bulkier shape")
	body.height_cm = 210
	var taller: float = body.physique_x()
	_expect(taller < 75.0, "the same weight on a taller frame is leaner (%.1f)" % taller)
	_expect(body.change_body(500, -500) and body.weight_lbs == 300 and body.height_cm == 165, "composition stops at the original ranges")
	_expect(body.body_point() == Vector2(1.0, 0.0), "heaviest and shortest = bottom-right of the pad")
	_expect(not body.change_body(1, -1), "no change past the corner")
	profile.weight_lbs = 170
	_expect(profile.weight_class().begins_with("Welterweight"), "170 lbs is welterweight")
	# Standard presets and the existing HUE / SATURATION / BRIGHTNESS controls.
	var fresh: CafProfile = CafProfile.new()
	_expect(fresh.gear_color("rashguard").is_equal_approx(CafStandardUniform.DARK), "standard rash guard is black")
	_expect(fresh.gear_color("trunks").is_equal_approx(CafStandardUniform.DARK), "standard fight shorts are black")
	_expect(not fresh.appearance().has("team_logo"), "the CAF has no team badge")
	_expect(CafEditRows.change(fresh, "uniform", 1) and CafEditRows.value(fresh, "uniform") == "WHITE", "GEAR can select the white uniform")
	_expect(fresh.gear_color("trunks").is_equal_approx(CafStandardUniform.LIGHT), "white preset applies to both garments")
	_expect(CafEditRows.change(fresh, "uniform", -1) and CafEditRows.value(fresh, "uniform") == "BLACK", "GEAR can return to the black uniform")
	fresh.change_gear("trunks", 0, -10.0)
	_expect(is_equal_approx(fresh.trunks_hsv.x, 350.0), "hue wraps round the wheel")
	fresh.change_gear("trunks", 2, 500.0)
	_expect(is_equal_approx(fresh.trunks_hsv.z, 100.0), "brightness stops at 100")
	_expect(CafProfile.from_dict({}).rashguard_hsv == CafProfile.DEFAULT_RASHGUARD_HSV, "older saves keep the default gear")
	var old: CafProfile = CafProfile.from_dict({"rashguard_hsv": [217.5, 78.04878, 82.0], "trunks_hsv": [217.5, 78.04878, 45.1]})
	_expect(old.gear_color("rashguard").is_equal_approx(CafStandardUniform.DARK) and old.gear_color("trunks").is_equal_approx(CafStandardUniform.DARK), "the old default blue kit migrates to black")
	profile.rashguard_hsv = Vector3(10.0, 50.0, 60.0)
	var path: String = "user://caf_test/fighter.json"
	profile.first_name = "Rodrigo"
	_expect(profile.save(path) == OK, "profile saved")
	var loaded: CafProfile = CafProfile.load_saved(path)
	_expect(
		loaded != null and loaded.first_name == "Rodrigo" and loaded.weight_lbs == 170,
		"profile round trip"
	)
	_expect(loaded != null and loaded.rashguard_hsv == Vector3(10.0, 50.0, 60.0), "gear colours saved")
	# RASH GUARD KIT (AGENTS.md): plain colour, then each kit.
	_expect("kingz_brasil" in CafRashKits.ids(), "the Kingz Brasil kit is listed")
	_expect(CafRashKits.cycle("", 1) == CafRashKits.ids()[0] and CafRashKits.cycle("", -1) == CafRashKits.ids()[-1], "kits wrap after the plain colour")
	_expect(not profile.appearance().has("rashguard_kit"), "no kit by default")
	profile.cycle_appearance("rashguard_kit", 1)
	_expect(profile.appearance().get("rashguard_kit", "") == CafRashKits.ids()[0], "the kit goes into the appearance")
	_expect(CafEditRows.value(profile, "rashguard:0") == "KIT" and not CafEditRows.change(profile, "rashguard:0", 1), "the kit covers the rash guard colour rows")
	_expect(profile.save(path) == OK and CafProfile.load_saved(path).rashguard_kit == CafRashKits.ids()[0], "kit saved")
	_expect(CafProfile.from_dict({"rashguard_kit": "missing"}).rashguard_kit == "", "an unknown kit falls back to the plain colour")
	# TRUNKS KIT: the same, on the 3001 Middle fight shorts.
	_expect("kingz" in CafTrunksKits.ids(), "the Kingz shorts kit is listed")
	_expect(not profile.appearance().has("trunks_kit"), "no shorts kit by default")
	profile.cycle_appearance("trunks_kit", 1)
	_expect(profile.appearance().get("trunks_kit", "") == CafTrunksKits.ids()[0], "the shorts kit goes into the appearance")
	_expect(CafEditRows.value(profile, "trunks:2") == "KIT" and not CafEditRows.change(profile, "trunks:2", 1), "the shorts kit covers the trunks colour rows")
	_expect(CafEditRows.value(profile, "trunks_kit") == "Kore V2 Men's Shorts Blue | Kingz", "TRUNKS KIT shows the kit name (English)")
	_expect(profile.save(path) == OK and CafProfile.load_saved(path).trunks_kit == CafTrunksKits.ids()[0], "shorts kit saved")
	_expect(CafProfile.from_dict({"trunks_kit": "missing"}).trunks_kit == "", "an unknown shorts kit falls back to the plain colour")
	DirAccess.remove_absolute(ProjectSettings.globalize_path(path))


func _wear_in_preview(screen: CreateAFighter) -> void:
	## What change_row does after a change: rebuild the preview.
	screen._shape_dirty = true
	screen._refresh()
	screen._process(0.016)


func _test_generic_base_body() -> void:
	## Operator 07/12/2026: the generated base body, rigged on the CAF skeleton
	## (tools/blender/rig_generic_body.py), dresses a FighterRig by bone name.
	const BODY: String = "res://assets/caf/base/generic_body.glb"
	_expect(ResourceLoader.exists(BODY), "the rigged base body is in the project")
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	_expect(CafCharacter.attach_extra(rig, BODY, StandardMaterial3D.new(), false) == 1, "the base body dresses the rig")
	var body: MeshInstance3D = null
	for child: Node in rig.skeleton.get_children():
		if child is MeshInstance3D and child.has_meta(CafCharacter.EXTRA_META):
			body = child as MeshInstance3D
	_expect(body != null and body.skin.get_bind_count() == 146, "skinned to the 146 CAF bones")
	var missing: int = 0
	for bind: int in range(body.skin.get_bind_count() if body != null else 0):
		missing += int(rig.skeleton.find_bone(String(body.skin.get_bind_name(bind))) < 0)
	_expect(body != null and missing == 0, "every bone of the base body exists on the rig (%d missing)" % missing)
	_expect(body != null and absf(body.mesh.get_aabb().size.y - 1.83) < 0.05, "base body stands at the CAF height: %.2f m" % body.mesh.get_aabb().size.y)
	rig.free()
	_test_base_body_rules()
	_test_base_body_dress()
	_test_garment_fit()
	_test_base_body_holds_together()


func _test_base_body_rules() -> void:
	_expect(GenericBaseBody.replaces("x_mesh_0_bo_yVFighterSkin", "bo"), "the base body replaces the CAF skin")
	_expect(GenericBaseBody.replaces("x_mesh_1_bo_e_yVFighterEye", "bo_e"), "and the CAF eyes")
	_expect(not GenericBaseBody.replaces("x_mesh_6_ha_yVFighterSkin", "ha"), "the haircut's cap stays")
	_expect(not GenericBaseBody.replaces("x_mesh_4_rg_yVFurSurface", "rg"), "the rash guard stays")
	_expect(not ("sleeves" in GenericBaseBody.visible_slots(true, true)), "long sleeves hide the arms")
	_expect("sleeves" in GenericBaseBody.visible_slots(false, true), "short sleeves show them")
	_expect(not ("torso" in GenericBaseBody.visible_slots(false, false)), "the torso always hides under the rash guard")
	var mean: Color = GenericBaseBody._mean_skin()
	var tinted: Color = GenericBaseBody.tint_for(Color(0.3, 0.2, 0.1))
	_expect(absf(mean.r * tinted.r - 0.3) < 0.001 and absf(mean.b * tinted.b - 0.1) < 0.001, "the tint turns the texture's mean skin into the asked tone")
	# Operator 07/12/2026: keep the generated head, fit the CAF hair to it.
	var fit: Transform3D = GenericBaseBody.hair_fit()
	_expect(fit != Transform3D.IDENTITY, "the report carries the haircut fit")
	var scale: Vector3 = fit.basis.get_scale()
	_expect(scale.x > 0.8 and scale.x < 1.25 and scale.y > 0.8 and scale.y < 1.25, "the fit stays a near-uniform skull change: %s" % scale)
	_expect(GenericBaseBody.hair_floor() > 1.4 and GenericBaseBody.hair_floor() < 1.9, "the cap floor sits on the head: %.2f" % GenericBaseBody.hair_floor())
	var points: PackedVector3Array = [Vector3(0, 1.5, 0), Vector3(0.1, 1.5, 0), Vector3(0, 1.55, 0), Vector3(0, 1.7, 0)]
	var kept: PackedInt32Array = GenericBaseBody.keep_above(points, PackedInt32Array([0, 1, 2, 0, 1, 3]), Transform3D.IDENTITY, 1.6)
	_expect(kept == PackedInt32Array([0, 1, 3]), "cap triangles wholly below the floor are dropped: %s" % kept)
	var tone: Color = CafCharacter.record_skin_tone("face_03")
	_expect(tone != CafCharacter.SKIN_TONE and tone.r > tone.b, "the record's skin tone is read: %s" % tone)
	_expect(CafCharacter.record_skin_tone("missing") == CafCharacter.SKIN_TONE, "a missing record falls back to the default tone")


func _test_base_body_dress() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE, ArenaSetup.BLUE_CHARACTER, {"base_body": true})
	var body: MeshInstance3D = rig.skeleton.get_node_or_null(GenericBaseBody.MESH_NAME) as MeshInstance3D
	_expect(body != null and body.visible, "dress with base_body wears the generic body")
	var shown_skin: int = 0
	for child: Node in rig.skeleton.get_children():
		var mesh: MeshInstance3D = child as MeshInstance3D
		if mesh != null and mesh != body and mesh.visible and mesh.mesh != null:
			shown_skin += int(GenericBaseBody.replaces(mesh.mesh.resource_name, CafCharacter.part_of(mesh.mesh.resource_name)))
	_expect(shown_skin == 0, "no CAF skin part left showing (%d)" % shown_skin)
	_expect(body != null and body.mesh.get_surface_count() < 5, "covered surfaces are dropped, not drawn")
	# Operator 08/12/2026: the CAF collar showed in tufts on the generated neck.
	var source: Node = (load(CafCharacter.base_path(ArenaSetup.BLUE_CHARACTER) + ".glb") as PackedScene).instantiate()
	var moved: int = _moved_vertices(_part_mesh(source, "rg"), _part_mesh(rig.skeleton, "rg"))
	_expect(moved > 300, "the rash guard is laid over the generated skin (%d vertices moved)" % moved)
	source.free()
	rig.free()


func _test_base_body_holds_together() -> void:
	## Operator review 08/12/2026: with the weights copied from the nearest CAF
	## face, edges stretched up to 13x in the ground clips (spikes from the
	## armpit and the crotch) and 9x in the original fist. The CAF rash guard
	## and shorts themselves reach 3.5x in these clips.
	# Operator 09/12/2026: three bodies generated from the A-pose images.
	# Their 3 mm armpit edges still reach 4.5-6x when the arm is raised on
	# the ground (2 to 6 of ~70 000 edges) and a few finger edges 3-4x in
	# the fist; nothing tears past 6x and 4x.
	for body: String in GenericBaseBody.BODIES:
		var rig: FighterRig = FighterRig.new()
		root.add_child(rig)
		rig.setup(Color.WHITE, ArenaSetup.BLUE_CHARACTER, {"base_body": true, "base_body_id": body})
		var skin: Skin = (rig.skeleton.get_node(GenericBaseBody.MESH_NAME) as MeshInstance3D).skin
		var source: Node = (load(GenericBaseBody.glb_path(body)) as PackedScene).instantiate()
		var whole: Mesh = (source.find_children("*", "MeshInstance3D", true, false)[0] as MeshInstance3D).mesh
		_expect(SkinStretch.torn_edges(whole, skin, rig.skeleton, 1.1) == 0, "%s rests undeformed on the rig" % body)
		for clip: String in ["HB000_02_B", "HM000_00_A", "LB000_00_A", "HG000_00_A"]:
			rig.pose_clip_at(clip, true, 0.5)
			var stretched: int = SkinStretch.torn_edges(whole, skin, rig.skeleton, 4.5)
			var torn: int = SkinStretch.torn_edges(whole, skin, rig.skeleton, 6.0)
			_expect(torn == 0 and stretched <= 6, "no edge of %s tears in %s (%d over 6x, %d over 4.5x)" % [body, clip, torn, stretched])
		rig.skeleton.reset_bone_poses()
		for side: String in ["L", "R"]:
			var fist: Dictionary = HandPoses.pose(side, 2)
			for bone: String in fist:
				rig.skeleton.set_bone_pose_rotation(rig.skeleton.find_bone(bone), fist[bone])
		var fist_torn: int = SkinStretch.torn_edges(whole, skin, rig.skeleton, 4.0)
		var fist_stretched: int = SkinStretch.torn_edges(whole, skin, rig.skeleton, 3.0)
		_expect(fist_torn == 0 and fist_stretched <= 6, "the original fist closes the %s hand without tearing (%d over 4x, %d over 3x)" % [body, fist_torn, fist_stretched])
		source.free()
		rig.free()
	_expect(GenericBaseBody.body_for(Color(0.24, 0.15, 0.1), "x") == "generic_body_2", "a dark CAF skin tone wears the darker body")
	_expect(GenericBaseBody.body_for(Color(0.8, 0.62, 0.52), "x") != "generic_body_2", "a light one does not")
	var light: Dictionary = {}
	for seed: String in ["a", "b", "c", "d", "e", "f", "g", "h"]:
		light[GenericBaseBody.body_for(Color(0.55, 0.41, 0.34), seed)] = true
	_expect(light.size() == 2, "bodies of the same tone alternate by name: %s" % light.keys())
	# Operator 08/12/2026: the generated body is every fighter's body; the
	# CAF body stays on the referee, the corners and the crowd.
	var fighter: FighterRig = FighterRig.new()
	root.add_child(fighter)
	fighter.setup(Color.WHITE, ArenaSetup.RED_CHARACTER)
	_expect(fighter.skeleton.has_node(GenericBaseBody.MESH_NAME), "a fighter wears the generated body by default")
	_expect(CafProfile.new().appearance().get("base_body", false), "the created fighter wears it too")
	var official: Referee = Referee.new()
	root.add_child(official)
	_expect(official.find_child(GenericBaseBody.MESH_NAME, true, false) == null, "the referee keeps the CAF body")
	fighter.free()
	official.free()


func _part_mesh(root: Node, part: String) -> Mesh:
	for child: Node in root.find_children("*", "MeshInstance3D", true, false):
		var mesh: Mesh = (child as MeshInstance3D).mesh
		if mesh != null and CafCharacter.part_of(mesh.resource_name) == part and "yVFur" in mesh.resource_name:
			return mesh
	return null


func _moved_vertices(before: Mesh, after: Mesh) -> int:
	if before == null or after == null:
		return 0
	var moved: int = 0
	for surface: int in range(mini(before.get_surface_count(), after.get_surface_count())):
		var old: PackedVector3Array = before.surface_get_arrays(surface)[Mesh.ARRAY_VERTEX]
		var new: PackedVector3Array = after.surface_get_arrays(surface)[Mesh.ARRAY_VERTEX]
		for index: int in range(mini(old.size(), new.size())):
			moved += int(old[index].distance_to(new[index]) > 0.0005)
	return moved


func _test_garment_fit() -> void:
	var cells: Dictionary = {Vector3i(0, 1600, 79): [[Vector3(0.0, 1.6, 0.0799996), Vector3(0, 0, 0.01)]]}
	_expect(GenericBaseBody.offset_at(cells, Vector3(0.0, 1.6, 0.0799996)) == Vector3(0, 0, 0.01), "a recorded garment vertex gets its offset")
	_expect(GenericBaseBody.offset_at(cells, Vector3(0.0, 1.6, 0.0800001)) == Vector3(0, 0, 0.01), "also across a cell border")
	_expect(GenericBaseBody.offset_at(cells, Vector3(0.0, 1.6, 0.0810000)) == Vector3.ZERO, "an unrecorded vertex stays")
	var report: Dictionary = GenericBaseBody.garment_fit()
	var largest: float = 0.0
	for cell: Vector3i in report:
		for entry: Array in report[cell]:
			largest = maxf(largest, (entry[1] as Vector3).length())
	_expect(not report.is_empty() and largest < 0.05, "the report carries garment offsets of a few cm: %.3f m" % largest)
	var mesh: ArrayMesh = ArrayMesh.new()
	var arrays: Array = []
	arrays.resize(Mesh.ARRAY_MAX)
	arrays[Mesh.ARRAY_VERTEX] = PackedVector3Array([Vector3(0.0, 1.6, 0.0799996), Vector3(0.1, 1.6, 0.08), Vector3(0, 1.7, 0.08)])
	mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
	mesh.resource_name = "x_mesh_4_rg_yVFurSurface"
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.mesh = mesh
	GenericBaseBody.fit_garment(instance, cells)
	var points: PackedVector3Array = instance.mesh.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]
	_expect(points[0].is_equal_approx(Vector3(0.0, 1.6, 0.0899996)) and points[1] == Vector3(0.1, 1.6, 0.08), "fit_garment moves only the recorded vertices: %s" % points)
	_expect(instance.mesh.resource_name == mesh.resource_name, "the fitted garment keeps its part name")
	instance.free()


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
	_expect(not screen.detail.visible, "standalone CAF shows no career ratings")
	_expect(screen.build_view == null and not "class_label" in screen.card, "standalone CAF card has no division or OVERALL")
	screen.open_category(CafEditRows.CATEGORIES.find("BASIC INFORMATION"))
	_expect(not screen.detail.visible, "BASIC INFORMATION shows no career ratings")
	screen.back()
	# Original layout (caf.ytx CAF TOP): categories first, rows inside each.
	_expect(screen.category == -1 and screen.selected_row() == "", "the screen opens on the category column")
	_expect(CafEditRows.CATEGORIES[0] == "BASIC INFORMATION" and "FINISHED" in CafEditRows.CATEGORIES, "original category names")
	screen.open_category(CafEditRows.CATEGORIES.find("PHYSICAL APPEARANCE"))
	screen.cursor = CafEditRows.rows("PHYSICAL APPEARANCE").find("face")
	var face: int = screen.profile.face
	screen.change_row(1)
	_expect(screen.profile.face == posmod(face + 1, CafProfile.FACE_COUNT), "▶ changes the face preset")
	screen._process(0.016)
	_expect(screen.preview.close_up, "the preview frames the head while the face is edited")
	var face_parts: int = 0
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		if mesh is MeshInstance3D and screen.profile.character() in String((mesh as MeshInstance3D).mesh.resource_name):
			face_parts += 1
	_expect(face_parts > 0, "preview re-dressed with the chosen face")
	screen.back()
	_expect(screen.category == -1, "○ goes back to the category column")
	screen.open_category(CafEditRows.CATEGORIES.find("GEAR"))
	_expect(screen.selected_row() == "rashguard_kit", "GEAR opens on rash guard")
	_expect(CafEditRows.rows("GEAR") == PackedStringArray(["rashguard_kit", "trunks_kit"]), "GEAR only offers rash guard and shorts")
	_expect(not screen.change_row(1), "a new fighter starts with the standard kit")
	screen._process(0.016)
	var rash_tinted: bool = false
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		var material: StandardMaterial3D = (mesh as MeshInstance3D).material_override as StandardMaterial3D if mesh is MeshInstance3D else null
		if material != null and CafCharacter.part_of((mesh as MeshInstance3D).mesh.resource_name) == "rg" and material.albedo_texture != null:
			var atlas: Image = material.albedo_texture.get_image()
			var fabric: Color = atlas.get_pixel(512, 890)
			var badge: Color = atlas.get_pixelv(CafStandardUniform.OPEN_MAT_CHEST.get_center())
			var expected: Color = screen.profile.gear_color("rashguard")
			var same_color: bool = Vector3(fabric.r, fabric.g, fabric.b).distance_to(Vector3(expected.r, expected.g, expected.b)) < 0.008
			rash_tinted = rash_tinted or (same_color and badge != fabric)
	_expect(rash_tinted, "the preview wears the selected rash guard colour and chest badge")
	_expect(CafCharacter.ARMS_PART in _rig_parts(screen.preview_rig), "the default rash guard exposes the forearms")
	# Kits come from the career STORE (CareerStore.wear): put one on the profile.
	screen.profile.rashguard_kit = CafRashKits.ids()[0]
	_wear_in_preview(screen)
	var kit_worn: bool = false
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		var material: StandardMaterial3D = (mesh as MeshInstance3D).material_override as StandardMaterial3D if mesh is MeshInstance3D else null
		if material != null and CafCharacter.part_of((mesh as MeshInstance3D).mesh.resource_name) == "rg" and material.albedo_texture == CafRashKits.texture(screen.profile.rashguard_kit):
			kit_worn = material.detail_enabled and material.detail_albedo != null
	_expect(kit_worn, "the preview wears the kit with the original seams over it")
	_expect(not CafRashKits.short_sleeves(screen.profile.rashguard_kit) and _rig_parts(screen.preview_rig).count(CafCharacter.ARMS_PART) == 0, "a long-sleeve kit leaves the body's arms off")
	# Short-sleeve kit: the sleeve is cut in the texture alpha and the body's arms show.
	screen.profile.rashguard_kit = "kingz_brasil_short"
	_wear_in_preview(screen)
	_expect(screen.profile.rashguard_kit == "kingz_brasil_short" and CafRashKits.short_sleeves(screen.profile.rashguard_kit), "the short-sleeve kit follows the long one")
	_expect(_rig_parts(screen.preview_rig).count(CafCharacter.ARMS_PART) > 0, "a short-sleeve kit shows the body's arms")
	var sleeve_cut: bool = false
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		var material: StandardMaterial3D = (mesh as MeshInstance3D).material_override as StandardMaterial3D if mesh is MeshInstance3D else null
		if material != null and material.albedo_texture == CafRashKits.texture(screen.profile.rashguard_kit):
			sleeve_cut = material.transparency == BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR and material.cull_mode == BaseMaterial3D.CULL_DISABLED
	_expect(sleeve_cut, "the short sleeve is cut by alpha scissor")
	screen.profile.rashguard_kit = ""
	screen.profile.trunks_kit = CafTrunksKits.ids()[0]
	_wear_in_preview(screen)
	var shorts_worn: bool = false
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		var material: StandardMaterial3D = (mesh as MeshInstance3D).material_override as StandardMaterial3D if mesh is MeshInstance3D else null
		if material != null and CafCharacter.part_of((mesh as MeshInstance3D).mesh.resource_name) == "pa_s":
			shorts_worn = material.albedo_texture == CafTrunksKits.texture(screen.profile.trunks_kit) and material.detail_enabled
	_expect(shorts_worn, "the preview wears the shorts kit with the original seams over it")
	screen.profile.trunks_kit = ""
	_wear_in_preview(screen)
	screen.back()
	# HAIR STYLE: the face record with another hair item (tools/export_caf_hair_styles.py).
	_expect(CafHairStyles.count() >= 12, "the short haircuts are listed (%d)" % CafHairStyles.count())
	screen.profile.face = 0
	screen.open_category(CafEditRows.CATEGORIES.find("HAIR"))
	_expect(screen.selected_row() == "hair_style", "HAIR opens on HAIR STYLE")
	screen.profile.hair_style = 0
	screen.change_row(1)
	screen.change_row(1)
	_expect(screen.profile.hair_style == 2 and CafEditRows.value(screen.profile, "hair_style") == "STYLE 02", "▶ picks the next haircut")
	screen._process(0.016)
	var haircut_meshes: int = 0
	var own_hair_meshes: int = 0
	for mesh: Node in screen.preview_rig.skeleton.get_children():
		if not mesh is MeshInstance3D:
			continue
		var mesh_name: String = String((mesh as MeshInstance3D).mesh.resource_name)
		if mesh_name.begins_with("hair_"):
			haircut_meshes += 1
		elif CafCharacter.part_of(mesh_name).begins_with("ha"):
			own_hair_meshes += 1
	_expect(haircut_meshes > 0 and own_hair_meshes == 0, "the chosen haircut replaces the face's own (%d / %d)" % [haircut_meshes, own_hair_meshes])
	screen.profile.hair_style = 0
	screen.back()
	_expect("FIGHTER ABILITIES" not in CafEditRows.CATEGORIES, "SP purchases belong in career training")
	screen.open_category(CafEditRows.CATEGORIES.find("BASIC INFORMATION"))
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
	var prior_style: String = screen.profile.archetype_id
	_expect("style" not in CafEditRows.rows("BASIC INFORMATION"), "CAF only edits identity and appearance")
	_expect("body" not in CafEditRows.rows("PHYSICAL APPEARANCE"), "body build belongs in New Career")
	screen.first_name_edit.text = "Test"
	screen.last_name_edit.text = "Fighter"
	screen.close(true)
	await process_frame
	var saved: CafProfile = CafProfile.load_saved()
	_expect(saved != null and saved.display_name() == "Test Fighter", "✕ saves the fighter")
	_expect(saved != null and saved.archetype_id == prior_style, "cosmetic edits preserve career style")


func _test_title_menu() -> void:
	var title: TitlePresentation = (
		load("res://arena/title_presentation.tscn").instantiate() as TitlePresentation
	)
	title.skip_to_main_menu = true
	root.add_child(title)
	await process_frame
	_expect(not "CREATE A FIGHTER" in TitlePresentation.MENU_ITEMS, "menu entry")
	_expect(
		"TEST FIGHTER (BRA)" in title.loading_names_label.text,
		"loading matchup shows created fighter"
	)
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
	ArenaBoutFlow.award_caf_points(scene)
	_expect(scene.caf_points_awarded == -1 and scene.caf_profile.skill_points == points_before, "showcase cannot advance the career record")
	scene.career_profile_path = CafProfile.SAVE_PATH
	scene.end_by_decision(0, "decision")
	scene.end_by_decision(0, "decision")
	_expect(scene.caf_points_awarded == 3, "decision win pays 1 + 2 points")
	_expect(scene.caf_profile.skill_points == points_before + 3, "points banked once per bout")
	_expect(CafProfile.load_saved().wins == 1, "result saved to the career record")
	var model: Node3D = scene.fighter_a.get_node("ModelRoot")
	_expect(is_equal_approx(model.scale.x, CafPhysique.height_scale(200)), "blue fighter height")
	_expect(
		is_equal_approx((scene.fighter_b.get_node("ModelRoot") as Node3D).scale.x, 1.0),
		"red corner untouched"
	)
	_expect(CafCharacter.ARMS_PART in _rig_parts(scene.fighter_a) and CafCharacter.ARMS_PART in _rig_parts(scene.fighter_b), "the default bout uses short sleeves in both corners")
	_expect(not _wears(scene.fighter_a, "ufc_bjj_blue") and not _wears(scene.fighter_b, "ufc_bjj_red"), "the default bout uses standard uniforms")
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
	_test_purchase_at_cap()
	_test_career_body_ratings()
	_expect(CafArchetype.named("unknown").definition["id"] == "wrestler", "unknown id falls back")
	var techniques: Array = CafArchetype.data()["techniques"]
	_expect(techniques.size() > 100 and Array(techniques[0]["costs"]).map(func(v: Variant) -> int: return int(v)) == [100, 200, 300], "original level costs")


func _test_progression() -> void:
	var profile: CafProfile = CafProfile.new()
	profile.archetype_id = "wrestler"
	_expect(profile.overall() == 60, "new fighter overall 60")
	_expect(profile.award_bout(1, true) == 4, "submission win: 1 + 2 + 1")
	_expect(profile.award_bout(-1, false) == 1, "loss still pays 1")
	_expect(profile.award_bout(0, false) == 1 and profile.record_text() == "1-1-1", "draw + record")
	profile.skill_points = 12
	_expect(CafProfile.upgrade_cost(45) == 2 and CafProfile.upgrade_cost(59) == 2 and CafProfile.upgrade_cost(60) == 3, "2 SP below 60, 3 from 60")
	_expect(CafProfile.upgrade_cost(69) == 4 and CafProfile.upgrade_cost(70) == 5, "cost tier 70")
	_expect(CafProfile.upgrade_cost(85) == 8 and CafProfile.upgrade_cost(95) == 10, "cost tiers 85/95")
	var before: int = profile.ratings()["strength"]
	var paid: int = profile.next_upgrade_cost("strength")
	_expect(profile.upgrade("strength") and profile.ratings()["strength"] == before + 1, "+1 rating")
	_expect(profile.skill_points == 12 - CafProfile.upgrade_cost(before), "points spent")
	_expect(not profile.archetype_locked(), "style remains unlocked so the fighter can switch styles freely")
	profile.cycle_archetype(1)
	_expect(profile.archetype_id == "clinch", "style changes even after spending points")
	_expect(profile.next_upgrade_cost("strength") > paid, "new purchase reflects investment and current style")
	_expect(profile.refund("strength") and profile.skill_points == 12, "undo after style switch returns exactly the paid price")
	profile.cycle_archetype(-1)
	_expect(profile.upgrade("strength"), "rating can be bought again after undo")
	_expect(profile.next_upgrade_cost("strength") >= paid + 1, "even consecutive upgrades within one tier grow in price")
	_expect(profile.refund("strength") and profile.skill_points == 12, "undo refunds the cost")
	profile.upgrades = {"cardio": 200}
	_expect(profile.ratings()["cardio"] == profile.rating_cap("cardio") and profile.rating_cap("cardio") < 99, "wrestler cardio stops at its style cap")
	profile.skill_points = 50
	_expect(not profile.can_upgrade("cardio"), "no purchase past the style cap")
	var copy: CafProfile = CafProfile.from_dict(profile.to_dict())
	_expect(copy.ratings()["cardio"] == profile.rating_cap("cardio") and not copy.refund("cardio"), "legacy investment is capped and cannot be cashed out")
	for style: String in CafArchetype.ids():
		copy.archetype_id = style
		var caps: Dictionary = copy.archetype().rating_caps()
		_expect(caps.size() == 13 and caps.values().count(99) == 1, "%s reserves 99 for its specialty" % style)
	_expect(copy.skill_points == 50 and copy.upgrades["cardio"] == 200 and copy.wins == 1, "progress saved")


func _test_purchase_at_cap() -> void:
	var profile: CafProfile = CafProfile.new()
	var key: String = "submission_offense"
	var cap: int = profile.rating_cap(key)
	profile.upgrades[key] = cap - int(profile.ratings()[key]) - 1
	var price: int = profile.next_upgrade_cost(key)
	profile.skill_points = price - 1
	_expect(not profile.upgrade(key) and profile.skill_points == price - 1, "insufficient SP preserves balance")
	profile.skill_points = 1000
	_expect(profile.upgrade(key) and profile.ratings()[key] == cap, "last point reaches the ceiling")
	_expect(not profile.upgrade(key) and profile.skill_points == 1000 - price, "cap rejects purchase with SP to spare")
	_expect(profile.refund(key) and profile.skill_points == 1000, "undo at cap restores the final price")


func _test_career_body_ratings() -> void:
	var profile: CafProfile = CafProfile.new()
	profile.change_body(1000, 16)
	_expect(profile.weight_lbs == 300 and profile.height_cm == 201 and profile.ibjjf_weight_class() == "ULTRA HEAVY", "division ends at the heavy limit")
	var legacy: Dictionary = profile.ratings()
	profile.career_build = true
	_expect(profile.ratings()["strength"] == legacy["strength"] + 5, "career weight changes playable strength")
	_expect(profile.build_attributes().cardio == legacy["cardio"] - 5, "career weight trades cardio for strength")
	_expect(profile.ratings()["takedown_defense"] == legacy["takedown_defense"] - 2, "height trades takedown defense for guard offense")
	profile.change_body(-1000, 0)
	_expect(profile.weight_lbs == 135 and profile.weight_class_index() == 0, "the division follows the weight down to the lightest")
	profile.change_body(35, 0)
	_expect(profile.weight_class().begins_with("Welterweight"), "170 lb on the pad is welterweight")
	profile.skill_points = 9
	profile.upgrades["strength"] = 4
	profile.wins = 3
	profile.reset_progression()
	_expect(profile.skill_points == 0 and profile.upgrades.is_empty() and profile.record_text() == "0-0-0", "a new career starts with no points, purchases or record")
	var saved: Dictionary = profile.to_dict()
	saved.erase("career_build")
	_expect(CafProfile.from_dict(saved).build_modifiers().is_empty(), "older saves keep their previous ratings")


func _test_generic_characters() -> void:
	## Generic CAF characters (AGENTS.md) replace the roster mesh.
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


func _wears(rig: FighterRig, kit: String) -> bool:
	## True when one of the rig's meshes shows that rash guard kit's texture.
	var texture: Texture2D = CafRashKits.texture(kit)
	for mesh: Node in rig.skeleton.get_children():
		if mesh is MeshInstance3D and (mesh as MeshInstance3D).material_override is StandardMaterial3D:
			if ((mesh as MeshInstance3D).material_override as StandardMaterial3D).albedo_texture == texture:
				return true
	return false


func _test_event_kits() -> void:
	## UFC BJJ uniforms: worn at the event, never sold nor picked in the CAF.
	_expect(not "ufc_bjj_blue" in CafRashKits.ids() and not "ufc_bjj_red" in CafTrunksKits.ids(), "event kits stay out of the CAF cycle")
	for entry: Dictionary in CareerStore.items():
		_expect(not str(entry["id"]).begins_with("ufc_bjj"), "STORE never sells %s" % entry["id"])
	_expect(CafRashKits.exists("ufc_bjj_red") and CafTrunksKits.texture("ufc_bjj_blue") != null, "event kits load")
	var red: Dictionary = EventKits.dress({"rashguard_kit": "kingz_slide"}, "ufc_bjj_title", true)
	_expect(red["rashguard_kit"] == "ufc_bjj_red" and red["trunks_kit"] == "ufc_bjj_red", "title bout: red corner uniform over the owned kit")
	_expect(EventKits.dress({}, "ufc_bjj", false)["trunks_kit"] == "ufc_bjj_blue", "blue corner uniform")
	for other: String in ["ibjjf_open", "adcc_open", "unknown_event"]:
		_expect(EventKits.dress({"rashguard_kit": "kingz_slide"}, other, false) == {"rashguard_kit": "kingz_slide"}, "%s keeps the athlete's own kit" % other)
