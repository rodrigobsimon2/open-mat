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
	_test_motion_blur(arena)
	_test_bars(arena)
	_test_stamina_values(arena)
	_test_eye_rig(arena.fighter_a, Color(0.18, 0.42, 0.82))
	_test_eye_rig(arena.fighter_b, Color(0.82, 0.22, 0.22))
	arena.reset_bout()
	ArenaHud.refresh(arena)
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
	await _test_title_presentation()
	_test_soundtrack()
	_test_sentence_case_labels()
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(self)
	if soundtrack != null:
		soundtrack.player.stop()
		soundtrack.player.stream = null
		soundtrack.free()
	await process_frame
	print("Godot presentation tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _test_sentence_case_labels() -> void:
	## Operator 07/12/2026: labels back in CAPITALS; prose keeps its case,
	## glyph tokens and format specifiers survive, middle dots become commas.
	var locale: String = TranslationServer.get_locale()
	TranslationServer.set_locale("en")
	_expect(LocalText.label("Skin tone") == "SKIN TONE", "labels go to capitals")
	_expect(LocalText.label("✕ Advance week      OPTIONS save") == "✕ ADVANCE WEEK      OPTIONS SAVE", "pad tokens survive")
	_expect(LocalText.label("%d / %d for %s (R%d %d:%02d)") == "%d / %d FOR %s (R%d %d:%02d)", "format specifiers stay usable")
	_expect(LocalText.label("Block 1 · mon–tue") == "BLOCK 1, MON–TUE", "middle dots become commas")
	_expect(LocalText.label("Your next official bout will appear here.") == "Your next official bout will appear here.", "a sentence keeps its case")
	_expect(LocalText.proper("Rio Open") == "RIO OPEN", "event names in capitals")
	_expect(LocalText.prompt("L1 R1 Tabs") == "L1 R1 TABS", "prompts keep their glyphs")
	TranslationServer.set_locale(locale)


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
	ArenaHud.refresh(arena)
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
	ArenaHud.refresh(arena)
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
			var trunks: StandardMaterial3D = mesh.material_override as StandardMaterial3D
			_expect(
				trunks != null and trunks.albedo_color.is_equal_approx(shorts_color),
				"shorts keep fighter color"
			)
		elif "eyes_" in mesh.mesh.resource_name and "yVFighterSkin" in mesh.mesh.resource_name:
			var lid: StandardMaterial3D = mesh.material_override as StandardMaterial3D
			_expect(
				lid.albedo_texture != null and lid.albedo_texture.resource_path.ends_with("skin_diffuse.png"),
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


func _test_title_presentation() -> void:
	for path: String in [
		TitlePresentation.OPEN_MAT_LOGO_PATH,
		TitlePresentation.COVER_SCREEN_PATH,
		TitlePresentation.UFC_BJJ_LOGO_PATH,
		TitlePresentation.ADCC_LOGO_PATH,
		TitlePresentation.IBJJF_LOGO_PATH,
	]:
		_expect(load(path) is Texture2D, "presentation texture loads: " + path)
	for logo_path: String in [
		TitlePresentation.OPEN_MAT_LOGO_PATH,
		TitlePresentation.UFC_BJJ_LOGO_PATH,
		TitlePresentation.ADCC_LOGO_PATH,
	]:
		var tex: Texture2D = load(logo_path) as Texture2D
		var img: Image = tex.get_image() if tex != null else null
		_expect(
			img != null and img.get_pixel(0, 0).a < 0.05,
			"transparent background on corner of logo: " + logo_path
		)
	var title: TitlePresentation = (
		load("res://arena/title_presentation.tscn").instantiate() as TitlePresentation
	)
	root.add_child(title)
	await process_frame
	_expect(
		(
			title.phase == TitlePresentation.Phase.EVENTS_DISCLAIMER
			and title.disclaimer_screen.visible
		),
		"boots into event logos + legal disclaimer screen"
	)
	_expect(title.event_logo_rects.size() == 3, "the 3 event logos (UFC BJJ, ADCC, IBJJF) on the disclaimer screen")
	for panel: PanelContainer in title.disclaimer_screen.find_children("*", "PanelContainer", true, false):
		_expect((panel.get_theme_stylebox("panel") as StyleBoxFlat).bg_color.a == 0, "opening logos and notice on black")
	_expect(title.disclaimer_label.get_theme_color("font_color") == UiTokens.INK_2, "readable notice on black")
	var disclaimer: String = title.disclaimer_label.text.to_lower()
	_expect(
		(
			"registered trademarks" in disclaimer
			and "non-profit" in disclaimer
			and "educational" in disclaimer
		),
		"legal disclaimer states registered trademarks, non-profit and educational purpose"
	)
	title._process(TitlePresentation.DISCLAIMER_SECONDS + 0.1)
	_expect(
		title.phase == TitlePresentation.Phase.STUDIO_LOGO and title.studio_screen.visible,
		"advances from event logos disclaimer to Open Mat studio logo splash"
	)
	title._process(TitlePresentation.STUDIO_SECONDS + 0.1)
	_expect(
		title.phase == TitlePresentation.Phase.PRESS_START and title.cover_screen.visible,
		"advances from studio logo to Open Mat 26 cover screen"
	)
	_expect(
		SoundtrackPlayer.find(self) == null or SoundtrackPlayer.find(self).context.is_empty(),
		"no soundtrack before the main menu"
	)
	title._enter_phase(TitlePresentation.Phase.MAIN_MENU)
	_expect(
		SoundtrackPlayer.find(self) != null
		and SoundtrackPlayer.find(self).context == SoundtrackPlayer.CONTEXT_MENU,
		"soundtrack starts when ✕ opens the main menu"
	)
	_expect(title.buttons[0].get_parent().position.y >= 300.0, "menu clears the cover logo")
	_expect(
		title.phase == TitlePresentation.Phase.MAIN_MENU and title.main_menu_layer.visible,
		"controller confirm opens NBA 2K-style main menu over cover art"
	)
	_expect(title.buttons.size() == 5 and title.buttons[TitlePresentation.MENU_LEARN].text == "LEARN TO PLAY", "practice available from main menu")
	title.choose(TitlePresentation.MENU_OPTIONS)
	var options: OptionsPanel = title.options_panel
	_expect(options != null and options.language.has_focus(), "Options opens with controller focus on language")
	options.language.pressed.emit()
	_expect(TranslationServer.get_locale() == "pt_BR" and GamePreferences.metric, "PT-BR selects metric display")
	_expect(title.buttons[TitlePresentation.MENU_CAREER].tr("Career mode") == "Modo carreira", "Portuguese catalog is active")
	_expect(LocalText.weight(155) == "70,3 kg" and LocalText.height(185, "6'1\"") == "185 cm", "metric display uses kg and cm")
	_expect(LocalText.division("Lightweight / 155 lbs") == "PESO LEVE / 70,3 kg", "division caption is localized and converted")
	_expect(LocalText.division("LIGHT") == "LEVE" and LocalText.division("−65.9 KG") == "−65,9 kg", "IBJJF names and ADCC limits use their own display formats")
	_expect("Ande pelo tatame" in PracticeLessons.cue(PracticeLessons.TABLE[0]), "lesson steps are localized")
	options.units.pressed.emit()
	_expect(LocalText.weight(155) == "155 lbs" and LocalText.height(185, "6'1\"") == "6'1\"", "imperial override applies to both displayed measurements")
	var saved: ConfigFile = ConfigFile.new()
	_expect(saved.load(GamePreferences.SAVE_PATH) == OK and saved.get_value("display", "language") == "pt_BR" and not saved.get_value("display", "metric"), "unit override persists separately")
	options.language.pressed.emit()
	options.closed.emit()
	_expect(title.options_panel == null and title.buttons[TitlePresentation.MENU_OPTIONS].has_focus(), "closing Options restores controller focus")
	_expect(
		(
			title.buttons[0].text == "EVENTS SHOWCASE"
			and not "PLAY MATCH" in TitlePresentation.MENU_ITEMS
		),
		"EVENTS SHOWCASE takes PLAY MATCH's place at the top"
	)
	var pictures: Array = title.main_menu_layer.find_children("*", "TextureRect", true, false).filter(
		func(rect: TextureRect) -> bool: return not rect.texture is GradientTexture2D
	)
	_expect(pictures.is_empty(), "no event preview card beside the menu (only the desk scrim)")
	title.choose(TitlePresentation.MENU_EVENTS)
	var picker: EventShowcase = title.event_showcase
	_expect(picker != null and picker.cards.size() == 5 and not title.main_menu_layer.visible, "Events Showcase opens the event picker")
	picker.cards[1].focus_entered.emit()
	_expect(picker.focused == 1 and "IBJJF" in (picker.detail.get_child(1) as Label).text, "focusing a card shows its event")
	picker.closed.emit()
	await process_frame
	_expect(title.event_showcase == null and title.main_menu_layer.visible, "○ backs out to the menu")
	_expect(
		title.buttons[TitlePresentation.MENU_EVENTS].has_focus(),
		"○ returns focus to EVENTS SHOWCASE"
	)
	title.open_event_showcase()
	title.event_showcase.choose(1)
	_expect(title.selected_ruleset == "ibjjf_open" and title.pending_ruleset == "ibjjf_open", "picking the IBJJF Open selects it")
	_expect(title.phase == TitlePresentation.Phase.LOADING and "IBJJF" in title.loading_header_label.text, "picking an event goes straight to its loading screen")
	_expect(title.loading_photo.texture == BroadcastStyle.HALL_PHOTO, "event loading shows the venue's photograph")
	_expect(title.loading_names_label.get_theme_color("font_color") == UiTokens.INK, "loading matchup is the ink display head")
	title._enter_phase(TitlePresentation.Phase.MAIN_MENU)
	title.selected_ruleset = "ufc_bjj"
	var ibjjf_tex: Texture2D = load(TitlePresentation.IBJJF_LOGO_PATH) as Texture2D
	var ibjjf_img: Image = ibjjf_tex.get_image() if ibjjf_tex != null else null
	_expect(
		ibjjf_img != null and ibjjf_img.get_pixel(91, 148).a < 0.05,
		"IBJJF upper counter of letter B is transparent (no stray white fill)"
	)
	title.choose(TitlePresentation.MENU_EVENTS)
	title.event_showcase.choose(0)
	_expect(
		title.phase == TitlePresentation.Phase.LOADING and title.loading_screen.visible,
		"picking UFC BJJ in the showcase opens the broadcast Loading Screen first"
	)
	title._process(TitlePresentation.LOADING_SECONDS * 0.5)
	_expect(
		title.loading_bar_fill.size.x > 100.0 and "%" in title.loading_status_label.text,
		"loading screen animates progress bar and percentage"
	)
	var launched: GrapplingArena = title.complete_loading()
	await process_frame
	_expect(
		launched != null and launched.ruleset == "ufc_bjj",
		"completing Loading Screen launches GrapplingArena with the UFC BJJ ruleset"
	)
	_expect(
		(
			launched != null
			and launched.intro != null
			and launched.intro.active()
			and launched.intro.phase == BoutIntro.Phase.RED_CORNER
			and not launched.scoreboard.visible
		),
		"bout starts with pre-fight Fighter Presentation (Red Corner intro) instead of immediate fight"
	)
	_expect(
		launched.fighter_b.current_clip() in BoutIntro.BOW_CLIPS and launched.fighter_a.current_clip() == BoutIntro.WAIT_CLIP,
		"Red bows to step on the mat while Blue waits in Idle (operator 09/12/2026)"
	)
	var bowed: FighterRig = launched.fighter_b
	bowed.anim_player.seek(bowed.anim_player.current_animation_length, true)
	launched.intro._physics_process(0.0)
	_expect(bowed.current_clip() == BoutIntro.WAIT_CLIP, "the bow flows into the Idle wait")
	launched.intro._physics_process(BoutIntro.CORNER_SECONDS + 0.1)
	_expect(
		(
			launched.intro.phase == BoutIntro.Phase.BLUE_CORNER
			and "LUCAS MORAES" in launched.intro.card_name.text
		),
		"pre-fight presentation advances to Blue Corner introduction"
	)
	launched.intro._physics_process(BoutIntro.CORNER_SECONDS + 0.1)
	_expect(
		(
			launched.intro.phase == BoutIntro.Phase.TALE_OF_THE_TAPE
			and launched.intro.tape_card.visible
			and "TALE OF THE TAPE" in launched.intro.tape_header_label.text
		),
		"pre-fight presentation shows Tale of the Tape matchup graphic and center face-off"
	)
	_expect(
		launched.fighter_a.current_clip() == BoutIntro.HANDSHAKE_CLIPS[0] and launched.fighter_b.current_clip() == BoutIntro.HANDSHAKE_CLIPS[1],
		"the fighters shake hands at centre mat"
	)
	var grip: float = INF
	for second: float in [1.5, 1.8, 2.1]:
		launched.fighter_a.pose_clip_at(BoutIntro.HANDSHAKE_CLIPS[0], false, second)
		launched.fighter_b.pose_clip_at(BoutIntro.HANDSHAKE_CLIPS[1], false, second)
		grip = minf(grip, launched.fighter_a.get_bone_world_position("Bip R Hand").distance_to(launched.fighter_b.get_bone_world_position("Bip R Hand")))
	_expect(grip < 0.12, "their right hands meet in the handshake (%.2f m apart)" % grip)
	launched.intro._physics_process(BoutIntro.TAPE_SECONDS + 0.1)
	_expect(
		(
			not launched.intro.active()
			and launched.scoreboard.visible
			and launched.fight_camera.current
		),
		"finishing pre-fight presentation activates fight camera, HUD, and Round 1"
	)
	# Regression (operator 30/11/2026): after a showcase bout the arena waited
	# for START; it must go back to the main menu once the post-fight ends.
	var exit: ShowcaseBoutExit = launched.get_node_or_null("ShowcaseBoutExit") as ShowcaseBoutExit
	_expect(exit != null, "showcase bouts install the automatic return to the main menu")
	if exit != null:
		exit.set_process(false)
		exit.advance(60.0)
		_expect(not exit._done, "no return while the bout is still on")
		launched.bout.phase = BoutDirector.Phase.OVER
		if launched.ceremony != null:
			launched.ceremony.phase = BoutCeremony.Phase.DONE
		exit.advance(1.0)
		_expect(not exit._done, "the post-fight scene settles before leaving")
		var title_back: TitlePresentation = null
		exit.advance(ShowcaseBoutExit.AFTER_CEREMONY_SECONDS)
		var left: bool = exit._done
		await process_frame
		title_back = current_scene as TitlePresentation
		_expect(
			left and title_back != null and title_back.phase == TitlePresentation.Phase.MAIN_MENU,
			"after the ceremony it lands on the main menu, no START needed"
		)
		if title_back != null:
			# No box since the Hallmark redesign: the list must still end above
			# the prompt line however many options it has.
			var last: Button = title_back.buttons[title_back.buttons.size() - 1]
			_expect(
				last.get_global_rect().end.y <= 1080.0 - UiTokens.SAFE_Y - 48.0,
				"the main menu list ends above the prompt line"
			)
			var gym: GrapplingArena = title_back.choose(TitlePresentation.MENU_LEARN)
			_expect(gym.coach != null and gym.practice and not gym.opponent_ai, "menu opens guided practice")
			var seconds: float = gym.bout.time_left
			gym._physics_process(0.5)
			_expect(gym.bout.time_left == seconds and not gym.scoreboard.visible, "practice has no clock pressure")
			gym.coach.select(PracticeCoach.SURVIVE)
			_expect(gym.submission_minigame.active and not gym.contest.player_is_attacker, "defensive chase uses RS as defender")
			gym.restart_bout()
			_expect(gym.coach.lesson == PracticeCoach.SURVIVE and gym.submission_minigame.active, "restart repeats current exercise")
			gym.free()
		await process_frame
		return
	if launched != null:
		launched.free()
	await process_frame


func _test_soundtrack() -> void:
	var rows: Array[Dictionary] = SoundtrackPlayer.load_catalog(SoundtrackPlayer.CSV_PATH)
	_expect(rows.size() == 25, "soundtrack CSV lists 25 curated tracks")
	_expect(rows[0]["title"] == "Playsom" and rows[0]["artist"] == "BaianaSystem", "CSV columns")
	_expect(String(rows[0]["category"]).begins_with("Pressão"), "BOM stripped, category kept")
	SoundtrackPlayer.attach_files(
		rows,
		PackedStringArray(
			[
				"res://m/Racionais MC's - Quanto Vale o Show.mp3",
				"res://m/Marcelo D2 - Qual É.ogg",
				"res://m/Unknown Band - Extra Song.mp3",
				"res://m/Kanye West, Lupe Fiasco - Touch The Sky.mp3",
				"res://m/Burna Boy - Ye.mp3",
				"res://m/Jorge Ben Jor - Ponta De Lança Africano.mp3",
			]
		)
	)
	var by_title: Dictionary = {}
	for row: Dictionary in rows:
		by_title[row["title"]] = row
	_expect(
		by_title["Quanto Vale o Show?"]["path"].ends_with("Quanto Vale o Show.mp3"),
		"spotDL file matched despite punctuation"
	)
	_expect(by_title["Qual É?"]["path"].ends_with(".ogg"), "accent-insensitive match")
	_expect(by_title["Playsom"]["path"] == "", "missing file stays unplayable")
	_expect(by_title["Ye"]["path"].ends_with("Burna Boy - Ye.mp3"), "short title not taken by Kanye")
	_expect(by_title["Touch the Sky"]["path"].contains("Touch The Sky"), "Kanye keeps his track")
	_expect(
		by_title["Ponta de Lança Africano (Umbabarauma)"]["path"].contains("Ponta De Lan"),
		"CSV parenthetical subtitle optional"
	)
	_expect(
		by_title.has("Extra Song") and by_title["Extra Song"]["artist"] == "Unknown Band",
		"unlisted file becomes an extra track"
	)
	var player: SoundtrackPlayer = SoundtrackPlayer.new()
	player._setup()
	player.catalog = rows
	var menu_queue: Array[Dictionary] = player.build_queue(SoundtrackPlayer.CONTEXT_MENU)
	_expect(menu_queue.size() == 6, "only tracks with files are queued")
	_expect(
		String(menu_queue[0]["category"]).begins_with("Resenha")
		or String(menu_queue[0]["category"]).begins_with("Clássicos"),
		"menu context plays menu categories first"
	)
	var loading_queue: Array[Dictionary] = player.build_queue(SoundtrackPlayer.CONTEXT_LOADING)
	_expect(
		loading_queue[0]["title"] == "Quanto Vale o Show?", "loading plays championship first"
	)
	player.show_now_playing(by_title["Qual É?"])
	player._animate_card(SoundtrackPlayer.CARD_SLIDE_SECONDS)
	_expect(player.card.visible, "NOW PLAYING card slides in")
	_expect(player.card.position.y > 900.0, "NOW PLAYING card sits at the bottom")
	_expect("Qual É? — Marcelo D2" in player.card_title.text, "card shows track and artist")
	_expect(PadGlyphs.path("R3") in player.card_detail.text and "NEXT TRACK" in player.card_detail.text, "card advertises R3 skip (glyph)")
	player._animate_card(SoundtrackPlayer.CARD_HOLD_SECONDS + SoundtrackPlayer.CARD_SLIDE_SECONDS)
	player._animate_card(0.01)
	_expect(not player.card.visible, "NOW PLAYING card hides after hold")
	_expect(InputMap.has_action(SoundtrackPlayer.SKIP_ACTION), "R3 skip action registered")
	player.free()


func _test_motion_blur(arena: GrapplingArena) -> void:
	## Operator 07/12/2026: motion blur from the addon on the fight camera.
	var look: MotionBlurLook = arena.fight_camera.get_node_or_null("MotionBlurLook") as MotionBlurLook
	_expect(look != null and arena.fight_camera.compositor != null, "the fight camera carries the motion blur")
	_expect(look != null and look.effect in arena.fight_camera.compositor.compositor_effects, "the blur is in the camera's compositor")
	_expect(look != null and look.effect.needs_motion_vectors and is_equal_approx(float(look.effect.get("intensity")), MotionBlurLook.INTENSITY), "the effect reads motion vectors at a 180° shutter")
	var base: Transform3D = Transform3D.IDENTITY
	_expect(MotionBlurLook.is_jump(base, base.translated(Vector3(3.0, 0.0, 0.0))), "a 3 m camera step is a cut")
	_expect(MotionBlurLook.is_jump(base, base.rotated(Vector3.UP, deg_to_rad(45.0))), "a 45° turn in one frame is a cut")
	_expect(not MotionBlurLook.is_jump(base, base.translated(Vector3(0.05, 0.0, 0.0))), "a broadcast drift is not a cut")
	var camera: Camera3D = Camera3D.new()
	GamePreferences.reduce_motion = true
	_expect(MotionBlurLook.install(camera) == null and camera.compositor == null, "Reduce motion keeps the picture sharp")
	if look != null:
		look._process(0.0)
		_expect(not look.effect.enabled, "Reduce motion switched on mid-fight takes the blur off")
	GamePreferences.reduce_motion = false
	camera.free()
