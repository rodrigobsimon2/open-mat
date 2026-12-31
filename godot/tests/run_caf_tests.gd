extends SceneTree
## Create-A-Fighter: original physique math (AGENTS.md), profile and screens.

var _passed: int = 0
var _failed: int = 0
## Longer than this, the name pushes "31 / 89" out of the editor row (seen 15/12/2026).
const NAME_FITS: int = 18


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_corner_weights()
	_test_facial_hair()
	_test_blend()
	_test_slot_transforms()
	_test_profile()
	_test_shape()
	_test_archetypes()
	_test_event_kits()
	await _test_generic_characters()
	await _test_rig_shape()
	await _test_screen()
	await _test_editor_feedback()
	await _test_title_menu()
	await _test_arena_blue_corner()
	print("Godot CAF tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _worn(rig: FighterRig, node_name: String) -> MeshInstance3D:
	return rig.skeleton.get_node_or_null(node_name) as MeshInstance3D


func _short_sleeves(rig: FighterRig) -> bool:
	## The body shows its forearms besides the bare skin.
	return (_worn(rig, HumanAssembler.BODY_NODE).mesh as ArrayMesh).surface_find_by_name("sleeves") >= 0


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
	_expect(profile.height_cm == 228 and profile.weight_lbs == CafProfile.WEIGHT_MIN_LBS, "height and weight stay in range")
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
	_expect(profile.division_name() == "MIDDLE", "170 lbs is middle")
	# Operator 15/12/2026: the IBJJF's adult male table. The limit itself is inside.
	for row: Array in [[127, "ROOSTER"], [128, "LIGHT FEATHER"], [141, "LIGHT FEATHER"], [142, "FEATHER"], [154, "FEATHER"], [155, "LIGHT"], [168, "LIGHT"], [169, "MIDDLE"], [181, "MIDDLE"], [182, "MEDIUM HEAVY"], [195, "MEDIUM HEAVY"], [208, "HEAVY"], [222, "SUPER HEAVY"], [223, "ULTRA HEAVY"]]:
		body.weight_lbs = row[0]
		_expect(body.division_name() == row[1], "%d lbs is %s, not %s" % [row[0], row[1], body.division_name()])
	# Standard presets and the existing HUE / SATURATION / BRIGHTNESS controls.
	var fresh: CafProfile = CafProfile.new()
	_expect(fresh.gear_color("rashguard").is_equal_approx(CafStandardUniform.DARK), "standard rash guard is black")
	_expect(fresh.gear_color("trunks").is_equal_approx(CafStandardUniform.DARK), "standard fight shorts are black")
	_expect(not fresh.appearance().has("team_logo"), "the CAF has no team badge")
	_expect(CafEditRows.value(fresh, "uniform") == "RAGLAN", "a new fighter wears the first standard uniform")
	_expect(CafEditRows.change(fresh, "uniform", 1) and fresh.uniform_style == 1 and CafEditRows.value(fresh, "uniform") == "SHARDS", "the uniforms are named")
	_expect(CafEditRows.change(fresh, "uniform", -2) and fresh.uniform_style == CafStandardUniform.STYLES.size() - 1, "the uniforms cycle round")
	_expect(CafProfile.from_dict(fresh.to_dict()).uniform_style == fresh.uniform_style and CafProfile.from_dict({}).uniform_style == 0, "the uniform is saved, and older saves wear the first")
	_expect(fresh.appearance()["uniform_style"] == fresh.uniform_style, "the created fighter's appearance carries the uniform")
	fresh.uniform_style = 0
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


func _test_editor_feedback() -> void:
	## Impeccable review of the editor (13/12/2026): numbers, the bar and unsaved edits.
	var screen: CreateAFighter = CreateAFighter.new()
	screen.profile = CafProfile.new()
	root.add_child(screen)
	await process_frame
	_expect(CafSliderTrack.glide(0.0, 1.0, 0.016) > 0.2 and CafSliderTrack.glide(0.0, 1.0, 0.016) < 0.5 and CafSliderTrack.glide(0.999, 1.0, 0.016) == 1.0, "the thumb eases toward its value and lands on it")
	var settle: float = 0.0
	for _i: int in range(13):
		settle = CafSliderTrack.glide(settle, 0.1, 1.0 / 60.0)
	_expect(settle == 0.1, "a step settles inside 0.22 s (DESIGN.md, Movimento)")
	screen.open_category(CafEditRows.CATEGORIES.find("FACE"))
	var track: CafSliderTrack = screen.menu_list._tracks[0]
	_expect(track.visible and not screen.menu_list._lefts[0].visible, "a slider row draws its track and no text arrows")
	screen.change_row(1)
	_expect(screen.menu_list._values[0].text == "+5" and is_equal_approx(track.target, 0.05) and track.shown < track.target, "a tap of ▶ shows +5 at once and the bar glides to it")
	screen.change_row(1, true)
	_expect(screen.menu_list._values[0].text == "+20", "the held repeat moves 10, onto the grid of tens")
	screen.jump_group(1)
	_expect(screen.selected_row() == "shape:brow_height" and "EYES" in screen.menu_list.title_label.text, "R1 jumps to the next group and the title names it")
	screen.jump_group(-1)
	_expect(screen.cursor == 0 and CafShapeRows.ends("shape:head_width") == PackedStringArray(["NARROW", "WIDE"]) and CafShapeRows.ends("shape:jaw") == PackedStringArray(["LESS", "MORE"]), "L1 jumps back; each slider names its two ends")
	_expect(screen.reset_row() and screen.menu_list._values[0].text == "0" and not screen.reset_row(), "△ puts a slider back on the preset")
	screen.change_row(1)
	_expect(screen.menu_list._values[0].get_theme_font("font") == UiTokens.figure_font(500) and screen.menu_list._values[0].custom_minimum_size.x == CafMenuList.SLIDER_VALUE_WIDTH, "values in tabular numerals, one width down the column")
	GamePreferences.reduce_motion = true
	screen.change_row(1)
	_expect(is_equal_approx(track.shown, track.target) and is_equal_approx(track.target, 0.1), "Reduce motion snaps the bar")
	GamePreferences.reduce_motion = false
	_expect("ROW 1 / 21" in screen.menu_list.hint_label.text.to_upper(), "the footer says it counts rows")
	screen.back()
	_expect(screen.category_summary("FACE").begins_with("1 ") and screen.category_summary("BODY") == "PRESET", "the category column says what was changed")
	_expect(screen.unsaved_changes(), "an edit is an unsaved change")
	screen.back()
	_expect(screen.leaving and is_instance_valid(screen) and not screen.is_queued_for_deletion(), "○ with unsaved edits asks first instead of dropping them")
	_expect("DISCARD" in screen.footer_label.text.to_upper() and "SAVE AND EXIT" in screen.footer_label.text.to_upper(), "the prompts offer to save or discard")
	screen.move_cursor(1)
	_expect(not screen.leaving, "moving the cursor keeps editing")
	_expect(not "GEAR" in CafEditRows.CATEGORIES and CafEditRows.rows("GEAR").is_empty(), "no GEAR in the editor: kits belong to the career STORE (operator 13/12/2026)")
	screen.back()
	screen.back()
	_expect(screen.is_queued_for_deletion(), "the second ○ discards and leaves")
	await process_frame


func _test_screen() -> void:
	var screen: CreateAFighter = CreateAFighter.new()
	root.add_child(screen)
	await process_frame
	_expect(not screen.detail.visible, "standalone CAF shows no career ratings")
	_expect((screen.get_node("Desk") as ColorRect).color == UiTokens.PAPER, "MY FIGHTER stands on a plain desk, without the cover")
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
	var look: HumanAppearance = HumanAssembler.look_of(screen.preview_rig)
	_expect(look != null and look.race == HumanLooks.for_character(screen.profile.character()).race, "preview re-dressed with the chosen face")
	screen.back()
	_expect(screen.category == -1, "○ goes back to the category column")
	screen._process(0.016)
	var rash: StandardMaterial3D = _worn(screen.preview_rig, "HumanRashGuard").material_override as StandardMaterial3D
	_expect(rash.albedo_texture == CafStandardUniform.garment_texture(screen.profile.uniform_style, "rashguard"), "the preview wears the selected standard uniform")
	_expect(_short_sleeves(screen.preview_rig), "the default rash guard exposes the forearms")
	# Kits come from the career STORE (CareerStore.wear): put one on the profile.
	screen.profile.rashguard_kit = CafRashKits.ids()[0]
	_wear_in_preview(screen)
	_expect(_wears(screen.preview_rig, screen.profile.rashguard_kit), "the preview wears the kit")
	_expect(not CafRashKits.short_sleeves(screen.profile.rashguard_kit) and not _short_sleeves(screen.preview_rig), "a long-sleeve kit leaves the body's arms off")
	# Short-sleeve kit: its own garment, and the body's arms show.
	screen.profile.rashguard_kit = "kingz_brasil_short"
	_wear_in_preview(screen)
	_expect(screen.profile.rashguard_kit == "kingz_brasil_short" and CafRashKits.short_sleeves(screen.profile.rashguard_kit), "the short-sleeve kit follows the long one")
	_expect(_short_sleeves(screen.preview_rig) and _wears(screen.preview_rig, "kingz_brasil_short"), "a short-sleeve kit shows the body's arms")
	screen.profile.rashguard_kit = ""
	screen.profile.trunks_kit = CafTrunksKits.ids()[0]
	_wear_in_preview(screen)
	var shorts: StandardMaterial3D = _worn(screen.preview_rig, "HumanShorts").material_override as StandardMaterial3D
	_expect(shorts.albedo_texture == CafTrunksKits.texture(screen.profile.trunks_kit), "the preview wears the shorts kit")
	screen.profile.trunks_kit = ""
	_wear_in_preview(screen)
	screen.back()
	# HAIR STYLE: the base human's haircuts (Haircuts).
	_expect(Haircuts.ids().size() >= 80, "the haircuts are listed (%d)" % Haircuts.ids().size())
	screen.profile.face = 0
	screen.open_category(CafEditRows.CATEGORIES.find("HAIR"))
	_expect(screen.selected_row() == "hair_style", "HAIR opens on HAIR STYLE")
	screen.profile.hair_style = 0
	screen.change_row(1)
	screen.change_row(1)
	_expect(screen.profile.hair_style == 2 and CafEditRows.value(screen.profile, "hair_style") == "BUZZ CUT" and CafEditRows.position(screen.profile, "hair_style").begins_with("3 / "), "▶ picks the next haircut, with its name and its place in the list")
	screen._process(0.016)
	_expect(HumanAssembler.look_of(screen.preview_rig).hair == Haircuts.ids()[1], "the chosen haircut replaces the face's own")
	_test_hair_groups(screen)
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


func _test_hair_groups(screen: CreateAFighter) -> void:
	## Operator 15/12/2026: "eu quero mais hair styles". L1 / R1 jump from type to type, and a
	## save names its cut, so a longer list never changes anybody's hair.
	screen.profile.hair_style = 0
	var seen: PackedStringArray = []
	for group: Array in Haircuts.GROUPS:
		screen.jump_group(1)
		seen.append(str(Haircuts.group_of(screen.profile.hair_style)[0]))
		_expect(Haircuts.ids()[screen.profile.hair_style - 1] == (group[1] as Dictionary).keys()[0], "R1 opens %s on its first cut" % group[0])
	screen.jump_group(1)
	_expect(screen.profile.hair_style == 1 and seen.size() == Haircuts.GROUPS.size(), "R1 goes round the types (%s)" % ", ".join(seen))
	screen.jump_group(-1)
	_expect(str(Haircuts.group_of(screen.profile.hair_style)[0]) == "DREADLOCKS", "L1 goes back")
	_expect(CafEditRows.position(screen.profile, "hair_style").ends_with(" / %d" % (Haircuts.ids().size() + 1)), "the row says which of how many")
	for id: String in Haircuts.ids():
		var profile: CafProfile = CafProfile.new()
		profile.hair_style = Haircuts.number_of(id)
		_expect(CafProfile.from_dict(profile.to_dict()).hair_style == profile.hair_style, "%s survives a save" % id)
	_expect(CafProfile.from_dict(CafProfile.new().to_dict()).hair_style == 0, "the preset's own cut does too")
	for old: int in range(1, Haircuts.NUMBERED.size() + 1):
		var style: int = CafProfile.from_dict({"hair_style": old}).hair_style
		_expect(style > 0 and Haircuts.ids()[style - 1] == Haircuts.NUMBERED[old - 1], "a save of version 0.4.0 keeps cut %d (%s)" % [old, Haircuts.NUMBERED[old - 1]])
	_expect(CafProfile.from_dict({"hair_style": 99}).hair_style == 0 and CafProfile.from_dict({"haircut": "gone"}).hair_style == 0, "a cut nobody knows is the preset's own")


func _test_title_menu() -> void:
	var title: TitlePresentation = (
		load("res://arena/title_presentation.tscn").instantiate() as TitlePresentation
	)
	title.skip_to_main_menu = true
	root.add_child(title)
	await process_frame
	var editor: CreateAFighter = title.open_my_fighter()
	_expect(TitlePresentation.MENU_ITEMS[TitlePresentation.MENU_FIGHTER] == "My fighter" and editor != null and not title.main_menu_layer.visible, "MY FIGHTER opens the editor from the main menu (operator 13/12/2026)")
	editor.close(false)
	_expect(title.main_menu_layer.visible, "closing the editor returns to the main menu")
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
	var rival: Dictionary = CareerRoster.all().filter(func(row: Dictionary) -> bool: return row.has("look") and FileAccess.file_exists(RosterFace.PHOTO_SKIN % row.id))[0]
	scene.red_name = rival.name
	scene.red_roster_id = rival.id
	scene.weight_kg_b = rival.weight_kg
	root.add_child(scene)
	scene.set_physics_process(false)
	await process_frame
	_expect(scene.blue_name == "Test Fighter", "blue corner uses the created fighter")
	_expect(
		is_equal_approx(scene.attributes_a.grappling_offense, scene.caf_profile.build_attributes().grappling_offense),
		"blue ratings come from the created fighter"
	)
	ArenaBoutFlow.award_caf_points(scene)
	_expect(scene.caf_points_awarded == -1, "a bout outside the career cannot advance the record")
	scene.career_profile_path = CafProfile.SAVE_PATH
	scene.end_by_decision(0, "decision")
	scene.end_by_decision(0, "decision")
	_expect(scene.caf_points_awarded == 3 * CafProfile.MC_PER_POINT, "decision win pays 1 + 2 points in Mat Coins, once per bout")
	_expect(CafProfile.load_saved().wins == 1, "result saved to the career record")
	var model: Node3D = scene.fighter_a.get_node("ModelRoot")
	_expect(is_equal_approx(model.scale.x, CafPhysique.height_scale(200)), "blue fighter height")
	_expect(
		is_equal_approx((scene.fighter_b.get_node("ModelRoot") as Node3D).scale.x, CafPhysique.height_scale(int(RivalBody.of(scene.red_name, scene.weight_kg_b)["height_cm"]))),
		"the rival has his own height (RivalBody)"
	)
	var worn: HumanAppearance = HumanAssembler.look_of(scene.fighter_b)
	_expect(worn.skin_file == RosterFace.PHOTO_SKIN % rival.id and worn.residual_file == RosterFace.SHAPES % rival.id and worn.eye_file == RosterFace.PHOTO_EYE % rival.id, "the red corner wears the face of the athlete's photo")
	_expect(scene.fighter_b.skeleton.get_node_or_null("HumanEyebrows") == null and scene.fighter_b.skeleton.get_node_or_null("HumanEyelashes") != null, "with the brows painted in the skin and the upper lashes on")
	_expect(_short_sleeves(scene.fighter_a) and _short_sleeves(scene.fighter_b), "the default bout uses short sleeves in both corners")
	_expect(not _wears(scene.fighter_a, "ufc_bjj_blue") and not _wears(scene.fighter_b, "ufc_bjj_red"), "the default bout uses standard uniforms")
	scene.free()
	DirAccess.remove_absolute(ProjectSettings.globalize_path(CafProfile.SAVE_PATH))
	await process_frame


func _test_shape() -> void:
	## BODY and FACE sliders (operator 09/12/2026: bodies like NBA 2K's).
	var profile: CafProfile = CafProfile.new()
	var plain: Vector2 = profile.build()
	_expect(CafShapeRows.change(profile, "shape:muscle", 1) and profile.build().x > plain.x, "MUSCLE adds to the build")
	_expect(CafShapeRows.value(profile, "shape:muscle") == "+10", "a step is 10, shown signed")
	_expect(not "shape:age" in CafShapeRows.rows("BODY") and not profile.appearance().has("age"), "no AGE slider (operator 13/12/2026)")
	for step: int in 30:
		CafShapeRows.change(profile, "shape:nose_width", -1)
	_expect(CafShapeRows.value(profile, "shape:nose_width") == "-100", "a slider stops at its end")
	_expect(is_equal_approx(HumanLooks.for_character("face_07", profile.appearance()).face["nose_width"], -1.0), "the face slider reaches the person")
	_expect(is_equal_approx(HumanLooks.for_character("face_07", profile.appearance()).face["head_width"], 0.3), "over the preset's own face")
	var body: PackedStringArray = HumanAssembler.part("body").morph_names()
	for row: String in CafShapeRows.rows("FACE"):
		var slider: String = CafShapeRows.slider_of(row)
		_expect("face_%s_pos" % slider in body and "face_%s_neg" % slider in body, "%s moves the face" % slider)
	profile.eyes = "green"
	var loaded: CafProfile = CafProfile.from_dict(JSON.parse_string(JSON.stringify(profile.to_dict())))
	_expect(loaded.shape == profile.shape and loaded.eyes == "green", "the sliders are saved")
	_expect(CafProfile.from_dict({"shape": {"third_eye": 1, "jaw": 9}, "eyes": "red"}).shape == {"jaw": 1.0}, "an unknown slider is dropped, a wild value clamped")
	_expect(CafProfile.from_dict({}).build() == plain, "older saves keep their build")


func _test_archetypes() -> void:
	_expect(CafArchetype.ids().size() == 5, "five grappling archetypes (the clinch build joined the wrestler, 19/12/2026)")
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
	_expect(wrestler.physical()["cardio"] == CafBuild.start(wrestler.rating_caps())["cardio"], "the archetype starts where its ready build does")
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
	_expect(profile.award_bout(1, true) == 4 * CafProfile.MC_PER_POINT, "submission win: 1 + 2 + 1")
	_expect(profile.award_bout(-1, false) == CafProfile.MC_PER_POINT, "loss still pays 1")
	_expect(profile.award_bout(0, false) == CafProfile.MC_PER_POINT and profile.record_text() == "1-1-1", "draw + record")
	profile.purse = CareerState.new()
	profile.coins = 3000
	_expect(profile.coins == 3000 and profile.purse.cash == 3000, "the fighter spends the career wallet")
	_expect(CafProfile.upgrade_points(45) == 2 and CafProfile.upgrade_points(59) == 2 and CafProfile.upgrade_points(60) == 3, "2 points below 60, 3 from 60")
	_expect(CafProfile.upgrade_points(69) == 4 and CafProfile.upgrade_points(70) == 5, "cost tier 70")
	_expect(CafProfile.upgrade_points(85) == 8 and CafProfile.upgrade_points(95) == 10, "cost tiers 85/95")
	_expect(CafProfile.upgrade_cost(60) == 3 * CafProfile.MC_PER_POINT, "a point costs MC_PER_POINT Mat Coins")
	var before: int = profile.ratings()["strength"]
	var paid: int = profile.next_upgrade_cost("strength")
	_expect(profile.upgrade("strength") and profile.ratings()["strength"] == before + 1, "+1 rating")
	_expect(profile.coins == 3000 - CafProfile.upgrade_cost(before), "coins spent")
	_expect(not profile.archetype_locked(), "style remains unlocked so the fighter can switch styles freely")
	profile.cycle_archetype(1)
	_expect(profile.archetype_id == "judoka", "style changes even after spending points")
	_expect(profile.next_upgrade_cost("strength") == CafProfile.upgrade_cost(int(profile.ratings()["strength"])) and paid > 0, "the next point costs its tier, with no charge for the points already bought")
	_expect(profile.refund("strength") and profile.coins == 3000, "undo after style switch returns exactly the paid price")
	profile.cycle_archetype(-1)
	_expect(profile.upgrade("strength"), "rating can be bought again after undo")
	_expect(profile.next_upgrade_cost("strength") == paid, "consecutive points of one tier cost the same")
	_expect(profile.refund("strength") and profile.coins == 3000, "undo refunds the cost")
	profile.upgrades = {"cardio": 200}
	_expect(profile.ratings()["cardio"] == profile.rating_cap("cardio") and profile.rating_cap("cardio") < 99, "wrestler cardio stops at its style cap")
	profile.coins = 50000
	profile.legacy_points = 7
	_expect(not profile.can_upgrade("cardio"), "no purchase past the style cap")
	var copy: CafProfile = CafProfile.from_dict(profile.to_dict())
	_expect(copy.ratings()["cardio"] == profile.rating_cap("cardio") and not copy.refund("cardio"), "legacy investment is capped and cannot be cashed out")
	for style: String in CafArchetype.ids():
		copy.archetype_id = style
		var caps: Dictionary = copy.archetype().rating_caps()
		_expect(caps.size() == 13 and CafBuild.block_reason(caps, CafBuild.REFERENCE_LBS, CafBuild.REFERENCE_CM) == "", "%s is a legal ready build" % style)
	_expect(copy.legacy_points == 7 and copy.coins == 0 and copy.upgrades["cardio"] == 200 and copy.wins == 1, "progress saved; old skill points wait for a career, the coins stay in the career")


func _test_purchase_at_cap() -> void:
	var profile: CafProfile = CafProfile.new()
	var key: String = "submission_offense"
	var cap: int = profile.rating_cap(key)
	profile.upgrades[key] = cap - int(profile.ratings()[key]) - 1
	var price: int = profile.next_upgrade_cost(key)
	_expect(not profile.upgrade(key), "no wallet, no purchase")
	profile.purse = CareerState.new()
	profile.coins = price - 1
	_expect(not profile.upgrade(key) and profile.coins == price - 1, "insufficient coins preserve the balance")
	profile.coins = 100000
	_expect(profile.upgrade(key) and profile.ratings()[key] == cap, "last point reaches the ceiling")
	_expect(not profile.upgrade(key) and profile.coins == 100000 - price, "cap rejects purchase with coins to spare")
	_expect(profile.refund(key) and profile.coins == 100000, "undo at cap restores the final price")


func _test_career_body_ratings() -> void:
	var profile: CafProfile = CafProfile.new()
	profile.change_body(1000, 16)
	_expect(profile.weight_lbs == 300 and profile.height_cm == 201 and profile.division_name() == "ULTRA HEAVY", "division ends at the heavy limit")
	var heavy: Dictionary = CafBuild.body_max(profile.weight_lbs, profile.height_cm)
	var light: Dictionary = CafBuild.body_max(125, 170)
	_expect(heavy["strength"] > light["strength"] and heavy["cardio"] < light["cardio"] and heavy["explosion"] < light["explosion"], "a heavy body reaches more strength, less cardio and explosion")
	var lanky: Dictionary = CafBuild.body_max(150, 195)
	var stocky: Dictionary = CafBuild.body_max(150, 165)
	_expect(lanky["bottom_offense"] > stocky["bottom_offense"] and lanky["takedown_defense"] < stocky["takedown_defense"], "a lanky body reaches more guard, less takedown defense")
	_expect(profile.rating_cap("cardio") <= int(heavy["cardio"]), "the ready build is fitted to the body")
	profile.change_body(-1000, 0)
	_expect(profile.weight_lbs == CafProfile.WEIGHT_MIN_LBS and profile.division_name() == "ROOSTER", "the division follows the weight down to the lightest")
	profile.change_body(170 - CafProfile.WEIGHT_MIN_LBS, 0)
	_expect(profile.division_name() == "MIDDLE", "170 lb on the pad is middle")
	profile.legacy_points = 9
	profile.upgrades["strength"] = 4
	profile.wins = 3
	profile.reset_progression()
	_expect(profile.legacy_points == 0 and profile.upgrades.is_empty() and profile.record_text() == "0-0-0", "a new career starts with no points, purchases or record")
	_test_free_build()


func _test_free_build() -> void:
	## CafBuild: caps inside the body, the budget and the link; the build grows to them.
	var profile: CafProfile = CafProfile.new()
	profile.weight_lbs = 170
	profile.height_cm = 180
	var ready: Dictionary = profile.build_caps()
	_expect(CafBuild.price(CafBuild.FLOOR) == 0.0 and CafBuild.price(99) - CafBuild.price(98) > CafBuild.price(70) - CafBuild.price(69), "a cap point costs more near the top")
	_expect(CafBuild.cost(ready) <= CafBuild.BUDGET and CafBuild.BUDGET - CafBuild.cost(ready) < 1.0, "a ready build spends the budget (%.1f)" % CafBuild.cost(ready))
	_expect(profile.overall() == CafBuild.START_OVERALL and CafBuild.ceiling(ready) >= 80, "it starts at 60 and can pass 80")
	_expect(not profile.change_cap("takedown_offense", 1), "nothing goes up with the budget spent")
	_expect(profile.caps.is_empty() and profile.change_cap("clinch_offense", -1) and profile.caps["clinch_offense"] == int(ready["clinch_offense"]) - 1, "lowering a cap makes the build his own")
	_expect(profile.budget_left() >= 1.0 and profile.overall() == CafBuild.START_OVERALL, "the points come back, and he still starts at 60")
	for step: int in range(60):
		profile.change_cap("submission_defense", -1)
	_expect(profile.build_caps()["submission_defense"] >= int(profile.build_caps()["submission_offense"]) - CafBuild.LINK, "defense stays within %d of the attack" % CafBuild.LINK)
	for step: int in range(60):
		profile.change_cap("strength", 1)
	var highest: Dictionary = CafBuild.body_max(170, 180)
	_expect(profile.build_caps()["strength"] <= int(highest["strength"]) and CafBuild.block_reason(profile.build_caps(), 170, 180) == "", "no cap passes the body, and the build stays legal")
	var floor_caps: Dictionary = profile.build_caps()
	floor_caps["cardio"] = CafBuild.FLOOR - 1
	_expect(CafBuild.block_reason(floor_caps, 170, 180) != "", "no cap under the floor")
	var copy: CafProfile = CafProfile.from_dict(profile.to_dict())
	_expect(copy.build_caps() == profile.build_caps() and copy.archetype_id == profile.archetype_id, "the caps are saved")
	copy.change_body(120, 0)
	_expect(CafBuild.block_reason(copy.build_caps(), copy.weight_lbs, copy.height_cm) == "" or CafBuild.cost(copy.build_caps()) <= CafBuild.BUDGET, "another body brings the caps inside it")
	copy.upgrades = {"cardio": 200, "strength": 200}
	_expect(copy.ratings()["cardio"] == copy.build_caps()["cardio"], "ratings stop at the caps")
	copy.cycle_archetype(1)
	_expect(copy.caps.is_empty(), "◀ ▶ deals a ready build again")
	for id: String in CafBuild.ids():
		var caps: Dictionary = CafBuild.fitted(id)
		_expect(CafBuild.closest(caps) == id, "%s is closest to itself" % id)
		for overall: int in [60, 70, 80, 86]:
			var grown: Dictionary = CafBuild.at_overall(caps, overall)
			_expect(CafArchetype.overall(grown) == overall, "%s at %d has that overall (%d)" % [id, overall, CafArchetype.overall(grown)])
		var half: Dictionary = CafBuild.at_overall(caps, 72)
		_expect(CafBuild.KEYS.size() == 13 and Array(CafBuild.KEYS).all(func(key: String) -> bool: return int(half[key]) <= int(caps[key]) + 1), "%s grows inside its caps" % id)
	_expect(CafBuild.describe(CafBuild.fitted("wrestler")).begins_with("WRESTLING") and CafBuild.areas(CafBuild.fitted("guard_player"))[0] == "bottom", "the name comes from the strongest areas")
	var strong: Dictionary = CafBuild.fitted("wrestler")
	strong["strength"] = 99
	var slippery: Dictionary = CafBuild.fitted("wrestler")
	for key: String in CafBuild.KEYS:
		slippery[key] = 85 if key.ends_with("_defense") else 80
	_expect(CafBuild.describe(strong) == "ANVIL" and CafBuild.describe(slippery) == "RUBBER", "the strongest is an anvil, the one who defends everything is rubber")
	_expect(CafBuild.strengths(CafBuild.fitted("leg_locker"))[0] == "submission_offense" and CafBuild.bad_matchup("wrestler") != "wrestler", "strengths and the bad matchup for the hints")


func _test_generic_characters() -> void:
	## The base human (AGENTS.md) replaces the roster mesh.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, "fighter_blue")
	var roster: bool = false
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		roster = roster or (node as MeshInstance3D).mesh.resource_name.begins_with("fighter_001")
	_expect(not roster, "no real roster fighter mesh left")
	_expect(HumanAssembler.look_of(rig) != null, "a fighter is a base human")
	var tall: CafProfile = CafProfile.new()
	tall.height_cm = 200
	tall.weight_lbs = 240
	tall.apply_to(rig)
	_expect(is_equal_approx((rig.get_node("ModelRoot") as Node3D).scale.x, CafPhysique.height_scale(200)), "height is the model's scale")
	_expect(is_equal_approx(HumanAssembler.look_of(rig).weight, tall.build().y), "weight reshapes the body")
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


func _test_facial_hair() -> void:
	## Operator 13/12/2026: "no nosso editor temos que deixar pelos faciais".
	var profile: CafProfile = CafProfile.new()
	_expect("beard" in CafEditRows.rows("HAIR") and CafEditRows.value(profile, "beard") == "SHAVED", "FACIAL HAIR is a row of HAIR, shaved by default")
	_expect(CafEditRows.change(profile, "beard", 1) and CafEditRows.value(profile, "beard") == "STUBBLE", "▶ grows the first style")
	var look: HumanAppearance = HumanLooks.for_character(profile.character(), profile.appearance())
	var skin: StandardMaterial3D = HumanMaterials.skin(look)
	_expect(look.beard == "stubble" and skin.detail_enabled and skin.detail_mask != null, "the look wears it as a coat over the skin")
	_expect(CafProfile.from_dict(profile.to_dict()).beard == 1 and CafProfile.from_dict({}).beard == 0, "it is saved; an old save is shaved")
	for style: String in Array(HumanLooks.BEARDS).filter(func(b: String) -> bool: return not b.is_empty()):
		_expect(HumanStrands.named("beard_" + style) != null, "the %s beard has its strands" % style)
	_expect(CafEditRows.BEARD_NAMES.size() == HumanLooks.BEARDS.size() + 1, "every beard has a name in the editor")
	var named: Dictionary[String, bool] = {}
	for style: int in range(1, Haircuts.ids().size() + 1):
		named[Haircuts.name_of(style)] = true
	var portuguese: Translation = TranslationServer.get_translation_object("pt_BR")
	for cut: String in named:
		var local: String = portuguese.get_message(cut)
		_expect(not local.is_empty() and maxi(local.length(), cut.length()) <= NAME_FITS, "%s / %s is translated and leaves room for its number" % [cut, local])
	_expect(named.size() == Haircuts.ids().size(), "every cut has a name of its own in the editor (%d of %d)" % [named.size(), Haircuts.ids().size()])
	for pair: Array in [["midfade01", "MID FADE"], ["sideright01", "COMBED RIGHT"], ["sideleft01", "COMBED LEFT"], ["bald01", "BALD CROWN"], ["long02", "LONG SWEPT BACK"]]:
		_expect(Haircuts.name_of(Haircuts.number_of(pair[0])) == pair[1], "%s is called %s" % pair)
	var cuts: Dictionary[int, bool] = {}
	for number: int in 1500:
		var cut: int = int(RivalBody.of("Rival %d" % number, 80.0)["hair_style"])
		cuts[cut] = true
		_expect(cut == 0 or not str(Haircuts.group_of(cut)[0]) in RivalBody.LOOSE_HAIR, "no rival competes with loose long hair (%d)" % cut)
	var loose: int = Haircuts.GROUPS.filter(func(group: Array) -> bool: return str(group[0]) in RivalBody.LOOSE_HAIR).reduce(func(sum: int, group: Array) -> int: return sum + group[1].size(), 0)
	_expect(loose > 0 and cuts.size() == Haircuts.ids().size() - loose + 1, "rivals wear every other cut, the new ones too (%d)" % cuts.size())
	var old: CafProfile = CafProfile.from_dict({"face": 12, "shape": {"fat": 0.2, "nose_width": 0.4}})
	_expect(old.face == 0 and old.shape == {"fat": 0.2}, "a save with the removed 13th face opens on the first, without the sliders tuned for it")
	_expect(CafProfile.from_dict({"face": 11, "shape": {"nose_width": 0.4}}).shape.has("nose_width"), "the other faces keep theirs")
