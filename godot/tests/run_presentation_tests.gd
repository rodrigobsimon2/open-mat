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
	_test_broadcast_lens(arena)
	_test_bars(arena)
	_test_stamina_values(arena)
	_test_eye_rig(arena.fighter_a)
	_test_eye_rig(arena.fighter_b)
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


func _test_eye_rig(rig: FighterRig) -> void:
	var eyes: int = 0
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh.name == "HumanEyes":
			eyes += 1
			_expect((mesh.material_override as StandardMaterial3D).albedo_texture != null, "the eyes have their iris texture")
	_expect(eyes == 1, "the fighter has eyes")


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
		TitlePresentation.COVER_LOGO_PATH,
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
	_expect(is_equal_approx(title.cover_logo.modulate.a, 1.0), "the logo is on the cover when the menu starts to appear")
	var prompt: RichTextLabel = title.press_start_banner.get_child(0) as RichTextLabel
	_expect(prompt.position.y >= TitlePresentation.COVER_LOGO_RECT.end.y and prompt.get_rect().end.x <= TitlePresentation.LETTERING_LEFT, "the prompt reads on the plain wall, under the logo")
	title._process(TitlePresentation.CROSSFADE_SECONDS + 0.1)
	_expect(is_zero_approx(title.cover_logo.modulate.a) and title.main_menu_layer.modulate.a == 1.0, "the logo leaves as the menu fades in")
	title._enter_phase(TitlePresentation.Phase.PRESS_START)
	_expect(is_equal_approx(title.cover_logo.modulate.a, 1.0), "○ back to the cover brings the logo back")
	title._enter_phase(TitlePresentation.Phase.MAIN_MENU)
	_expect(
		title.phase == TitlePresentation.Phase.MAIN_MENU and title.main_menu_layer.visible,
		"controller confirm opens NBA 2K-style main menu over cover art"
	)
	_expect(title.buttons.size() == 5 and title.buttons[TitlePresentation.MENU_LEARN].text == "LEARN TO PLAY", "practice available from main menu")
	var version: Label = title.main_menu_layer.get_node("VersionLabel") as Label
	var number: String = str(ProjectSettings.get_setting("application/config/version"))
	_expect(
		RegEx.create_from_string("^\\d+\\.\\d+\\.\\d+$").search(number) != null and version.text == "VERSION " + number + " BETA",
		"main menu shows the project version (%s)" % version.text
	)
	ProjectSettings.set_setting(TitlePresentation.BUILD_SETTING, 12)
	_expect(TitlePresentation.version_text() == "VERSION %s BETA, BUILD 12" % number, "an exported build shows its build number")
	ProjectSettings.set_setting(TitlePresentation.BUILD_SETTING, null)
	title.choose(TitlePresentation.MENU_OPTIONS)
	var options: OptionsPanel = title.options_panel
	_expect(options != null and options.language.has_focus(), "Options opens with controller focus on language")
	_expect("MENU VOLUME" in options.ui_volume.text, "menu volume in English")
	await _test_menu_audio(options)
	options.language.pressed.emit()
	_expect("VOLUME DOS MENUS" in options.ui_volume.text, "menu volume in Portuguese")
	_expect("VIBRAÇÃO DO CONTROLE" in options.vibration.text, "controller vibration in Portuguese")
	_expect(TranslationServer.get_locale() == "pt_BR" and GamePreferences.metric, "PT-BR selects metric display")
	_expect(title.buttons[TitlePresentation.MENU_CAREER].tr("Career mode") == "Modo carreira", "Portuguese catalog is active")
	_expect(TitlePresentation.version_text().begins_with("VERSÃO "), "version label is translated")
	_expect(LocalText.weight(155) == "70,3 kg" and LocalText.height(185, "6'1\"") == "185 cm", "metric display uses kg and cm")
	_expect(LocalText.division("Light / 168.0 lbs / 76.0 kg") == "LEVE / 76,0 kg", "division caption is localized, with the kilos of the table")
	_expect(LocalText.division("LIGHT") == "LEVE" and LocalText.division("−65.9 KG") == "−65,9 kg", "IBJJF names and ADCC limits use their own display formats")
	_expect("Ande pelo tatame" in PracticeLessons.cue(PracticeLessons.TABLE[0]), "lesson steps are localized")
	_test_lesson_rows()
	options.units.pressed.emit()
	_expect(LocalText.weight(155) == "155 lbs" and LocalText.height(185, "6'1\"") == "6'1\"", "imperial override applies to both displayed measurements")
	var saved: ConfigFile = ConfigFile.new()
	_expect(saved.load(GamePreferences.SAVE_PATH) == OK and saved.get_value("display", "language") == "pt_BR" and not saved.get_value("display", "metric"), "unit override persists separately")
	options.language.pressed.emit()
	_test_pad_icons(options)
	_test_graphics(options)
	options.closed.emit()
	_expect(title.options_panel == null and title.buttons[TitlePresentation.MENU_OPTIONS].has_focus(), "closing Options restores controller focus")
	_expect(title.buttons[0].text == "CAREER MODE" and not "Events showcase" in TitlePresentation.MENU_ITEMS, "the menu opens on Career mode, the showcase is gone (operator 10/12/2026)")
	# Operator 18/12/2026: "coloquei para traduzir e o main menu continuou em PT-BR".
	for wanted: String in ["MODO CARREIRA", "CAREER MODE"]:
		title.choose(TitlePresentation.MENU_OPTIONS)
		title.options_panel.language.pressed.emit()
		title.options_panel.closed.emit()
		_expect(title.buttons.size() == TitlePresentation.MENU_ITEMS.size() and title.buttons[0].text == wanted and title.buttons[TitlePresentation.MENU_OPTIONS].has_focus(), "the menu is written again in the language chosen in Options (%s)" % title.buttons[0].text)
	var pictures: Array = title.main_menu_layer.find_children("*", "TextureRect", true, false).filter(
		func(rect: TextureRect) -> bool: return not rect.texture is GradientTexture2D
	)
	_expect(pictures.is_empty(), "no event preview card beside the menu (only the desk scrim)")
	var ibjjf_tex: Texture2D = load(TitlePresentation.IBJJF_LOGO_PATH) as Texture2D
	var ibjjf_img: Image = ibjjf_tex.get_image() if ibjjf_tex != null else null
	_expect(
		ibjjf_img != null and ibjjf_img.get_pixel(91, 148).a < 0.05,
		"IBJJF upper counter of letter B is transparent (no stray white fill)"
	)
	var launched: GrapplingArena = load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	launched.play_pre_fight_intro = true
	root.add_child(launched)
	await process_frame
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
		launched.fighter_b.current_clip() == BoutIntro.WAIT_CLIP and launched.fighter_a.current_clip() == BoutIntro.WAIT_CLIP,
		"both fighters wait in Idle in the corner shots, not in the fighting stance (operator 09/12/2026)"
	)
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
		launched.fighter_a.current_clip() == BoutIntro.WAIT_CLIP and launched.fighter_b.current_clip() == BoutIntro.WAIT_CLIP,
		"the face-off is in Idle: the handshake waits for the end of the bout"
	)
	launched.intro._physics_process(BoutIntro.TAPE_SECONDS + 0.1)
	_expect(
		(
			not launched.intro.active()
			and launched.scoreboard.visible
			and launched.fight_camera.current
		),
		"finishing pre-fight presentation activates fight camera, HUD, and Round 1"
	)
	launched.free()
	await _check_menu_and_practice(title)


func _check_menu_and_practice(title: TitlePresentation) -> void:
	# No box since the Hallmark redesign: the list must still end above
	# the prompt line however many options it has.
	var last: Button = title.buttons[title.buttons.size() - 1]
	_expect(
		last.get_global_rect().end.y <= 1080.0 - UiTokens.SAFE_Y - 48.0,
		"the main menu list ends above the prompt line"
	)
	title.choose(TitlePresentation.MENU_LEARN)
	_expect(title.course_menu != null and not title.main_menu_layer.visible, "LEARN TO PLAY asks which course first")
	title._close_courses()
	_expect(title.main_menu_layer.visible, "and gives the menu back")
	var gym: GrapplingArena = title.launch_practice()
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


func _test_lesson_rows() -> void:
	## Operator 17/12/2026: in double underhooks the card offered the drag from the back.
	var entry: Dictionary = PracticeLessons.TABLE[PracticeCoach.BACK]
	var card: VBoxContainer = VBoxContainer.new()
	for row: Dictionary in PracticeLessons.rows(entry):
		var line: Control = Control.new()
		line.set_meta(&"at", row["at"])
		card.add_child(line)
	var lit: Callable = func(state: String) -> Array:
		PracticeCoach.light_rows(card, entry, state)
		return card.get_children().map(func(line: Control) -> bool: return line.modulate.a == 1.0)
	_expect(lit.call("CLINCH_D_UNDER") == [true, false], "in double underhooks only the duck under is lit")
	_expect(lit.call("CLINCH_BACK") == [false, true], "behind him only the drag to the turtle is lit")
	_expect(lit.call("GROUND_BACKSIDECTRL") == [true, true], "elsewhere the card is whole")
	card.free()
	var title: TitlePresentation = TitlePresentation.new()
	var arena: GrapplingArena = title.launch_practice()
	_expect(arena.event_uniform, "Learn to Play wears the UFC BJJ uniform of its bowl")
	arena.free()
	title.free()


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
	# Operator 18/12/2026: the music muffled in the training rooms, and R3 is the fight's.
	player.context = SoundtrackPlayer.CONTEXT_MENU
	player.current = by_title["Qual É?"]
	player.set_muffled(true)
	var skip: InputEventAction = InputEventAction.new()
	skip.action = SoundtrackPlayer.SKIP_ACTION
	skip.pressed = true
	player._unhandled_input(skip)
	player.show_now_playing(player.current)
	player._animate_card(0.1)
	_expect(player.current == by_title["Qual É?"] and not player.card.visible, "muffled, R3 does not skip the track and no card shows")
	_expect(player.player.bus == SoundtrackPlayer.MUFFLED_BUS and is_equal_approx(player._fade_target_db, SoundtrackPlayer.MUFFLED_DB), "the music goes low behind a low-pass filter")
	player.set_muffled(false)
	_expect(player.player.bus == &"Master" and is_equal_approx(player._fade_target_db, SoundtrackPlayer.VOLUME_DB), "and comes back whole in the menus")
	_expect(InputMap.has_action(SoundtrackPlayer.SKIP_ACTION), "R3 skip action registered")
	player.free()


func _test_menu_audio(options: OptionsPanel) -> void:
	var sounds := root.get_node("MenuSounds") as UiAudio
	var bus: int = AudioServer.get_bus_index(&"UI")
	_expect(bus > 0 and AudioServer.get_bus_send(bus) == &"Master", "menus have their own bus")
	for voice: AudioStreamPlayer in sounds._voices:
		_expect(voice.bus == &"UI" and voice.stream.get_length() > 0.0, "routed " + voice.name)
	var previous: int = GamePreferences.ui_volume
	GamePreferences.set_ui_volume(100)
	options.ui_volume.grab_focus()
	options.ui_volume.pressed.emit()
	_expect(AudioServer.is_bus_mute(bus) and options.ui_volume.has_focus(), "menu volume cycles to mute and keeps focus")
	var right := InputEventAction.new()
	right.action = &"ui_right"
	right.pressed = true
	options._unhandled_input(right)
	var saved := ConfigFile.new()
	_expect(saved.load(GamePreferences.SAVE_PATH) == OK and saved.get_value("audio", "ui_volume") == 10, "menu volume persists")
	_expect(not AudioServer.is_bus_mute(bus) and is_equal_approx(AudioServer.get_bus_volume_linear(bus), 0.1), "right restores sound at ten percent")
	GamePreferences.set_ui_volume(previous)
	var was_enabled: bool = GamePreferences.vibration
	options.vibration.pressed.emit()
	_expect(saved.load(GamePreferences.SAVE_PATH) == OK and saved.get_value("input", "vibration") == (not was_enabled), "vibration preference persists")
	options.vibration.pressed.emit()
	options.language.grab_focus()
	await process_frame
	var button := Button.new()
	options.add_child(button)
	button.pressed.emit()
	_expect(sounds._pending == UiAudio.Cue.CONFIRM, "dynamic buttons connect automatically")
	UiAudio.cue(UiAudio.Cue.LOCKED)
	button.focus_entered.emit()
	_expect(sounds._pending == UiAudio.Cue.LOCKED, "blocked purchase wins over click and focus")
	await process_frame
	_expect(sounds._voices[UiAudio.Cue.LOCKED].playing, "the blocked sound plays")
	button.free()


func _test_graphics(options: OptionsPanel) -> void:
	## Operator 24/12/2026: OPTIONS → GRAPHICS, for the Windows laptops the full picture is slow on.
	var integrated: RenderingDevice.DeviceType = RenderingDevice.DEVICE_TYPE_INTEGRATED_GPU
	_expect(GraphicsQuality.pick("Intel(R) Iris(R) Xe Graphics", integrated) == GraphicsQuality.LOW, "automatic: an integrated chip starts on low")
	_expect(GraphicsQuality.pick("Apple M4", integrated) == GraphicsQuality.HIGH and GraphicsQuality.pick("NVIDIA GeForce RTX 3060", RenderingDevice.DEVICE_TYPE_DISCRETE_GPU) == GraphicsQuality.HIGH, "the Mac and a discrete card keep the full picture")
	_expect(GraphicsQuality.choice == GraphicsQuality.AUTO and GraphicsQuality.level == GraphicsQuality.HIGH and "AUTOM" in options.graphics.text.to_upper(), "headless and the offscreen tools stay on high, and the row says what automatic picked")
	for level: String in [GraphicsQuality.MEDIUM, GraphicsQuality.LOW]:
		_expect((GraphicsQuality.TABLE[level] as Dictionary).keys() == (GraphicsQuality.TABLE[GraphicsQuality.HIGH] as Dictionary).keys(), "%s sets every knob" % level)
	options.graphics.pressed.emit()
	options.graphics.pressed.emit()
	options.graphics.pressed.emit()
	_expect(GraphicsQuality.choice == GraphicsQuality.LOW and root.msaa_3d == Viewport.MSAA_DISABLED and root.screen_space_aa == Viewport.SCREEN_SPACE_AA_DISABLED and is_equal_approx(root.mesh_lod_threshold, 1.0), "three steps on: low, with nothing softening the picture and the meshes at full detail (operator 25/12/2026)")
	var saved: ConfigFile = ConfigFile.new()
	_expect(saved.load(GamePreferences.SAVE_PATH) == OK and saved.get_value("display", "graphics") == GraphicsQuality.LOW, "the choice is saved")
	var environment: Environment = Environment.new()
	environment.glow_enabled = true
	FullQualityLook.apply_environment(environment)
	var nine: Array[Vector2] = []
	for index: int in 9:
		nine.append(Vector2(index * 8.0, 0.0))
	var near: Array[Vector2] = IbjjfBackgroundBouts.kept(nine, float(GraphicsQuality.knob("bouts")))
	_expect(not environment.glow_enabled and not GraphicsQuality.knob("focus") and float(GraphicsQuality.knob("crowd")) < 0.5 and near.size() == 4 and near[0] == nine[0] and near[3] == nine[3] and IbjjfBackgroundBouts.kept(nine, 1.0).size() == 9, "on low: no bloom, no depth of field, a third of the crowd and the four nearest background bouts")
	var budget: RenderBudget = RenderBudget.new()
	_expect(not environment.ssao_enabled and not environment.ssil_enabled and is_equal_approx(budget.review(0.75, 40.0), 0.7), "on low an arena is built without SSAO and SSIL, and the resolution never falls under 70%")
	var full_rate_ms: float = budget.budget_ms
	for window: int in RenderBudget.FLOORED_WINDOWS:
		budget.review(0.7, 40.0)
	_expect(is_equal_approx(budget.budget_ms, full_rate_ms * 2.0) and not RenderBudget.late(30.0, budget.budget_ms), "still late at the floor: low settles for half the frame rate, where a 30 ms frame is on time")
	budget.free()
	options.graphics.pressed.emit()
	FullQualityLook.apply_environment(environment)
	_expect(GraphicsQuality.choice == GraphicsQuality.AUTO and root.msaa_3d == Viewport.MSAA_4X and environment.ssao_enabled and environment.ssil_enabled, "and back to automatic, the full picture here")


func _test_pad_icons(options: OptionsPanel) -> void:
	## Operator 17/12/2026: "coloque glyphs de xbox também, deixe no options ou reconheça
	## qual joystick está no momento".
	_expect(GamePreferences.pad_style("Xbox Series X Controller") == PadGlyphs.XBOX and GamePreferences.pad_style("XInput Gamepad") == PadGlyphs.XBOX, "pad_style(): a Microsoft pad draws the Xbox buttons")
	_expect(GamePreferences.pad_style("DualSense Wireless Controller") == PadGlyphs.PLAYSTATION and GamePreferences.pad_style("") == PadGlyphs.PLAYSTATION, "pad_style(): any other pad, or none, draws the DualSense")
	for token: String in PadGlyphs.TOKENS:
		var file: String = str(PadGlyphs.DIRS[PadGlyphs.XBOX]) + str(PadGlyphs.TOKENS[token]) + ".svg"
		_expect(ResourceLoader.exists(file), "the Xbox set has %s" % file)
	var prompts: RichTextLabel = UiKit.prompt_bar([["✕", "Select"], ["L1", "Tabs"]])
	var button: Button = Button.new()
	button.text = "✕  CONTINUE"
	PadGlyphs.decorate_button(button)
	options.add_child(prompts)
	options.add_child(button)
	_expect(GamePreferences.pad_icons == GamePreferences.PAD_AUTO and PadGlyphs.style == PadGlyphs.PLAYSTATION and "AUTOM" in options.icons.text.to_upper(), "icons start on automatic, and without a pad that is the DualSense (%s)" % options.icons.text)
	GamePreferences.pad_name = "Xbox Wireless Controller"
	GamePreferences.apply_pad_icons(root)
	_expect(PadGlyphs.style == PadGlyphs.XBOX and "pad_xbox/cross.svg" in prompts.text and "pad_xbox/l1.svg" in prompts.text and "ui/pad/" not in prompts.text, "an Xbox pad redraws the prompts on screen")
	_expect(button.icon.resource_path == "res://assets/ui/pad_xbox/cross.svg", "and the icon of a button (%s)" % button.icon.resource_path)
	options.icons.pressed.emit()
	_expect(GamePreferences.pad_icons == PadGlyphs.PLAYSTATION and PadGlyphs.style == PadGlyphs.PLAYSTATION and "ui/pad/cross.svg" in prompts.text and "PLAYSTATION" in options.icons.text, "Options fixes the DualSense set over the pad in use")
	options.icons.pressed.emit()
	_expect(PadGlyphs.style == PadGlyphs.XBOX and PadGlyphs.path("R2") == "res://assets/ui/pad_xbox/r2.svg" and "XBOX" in options.icons.text, "then the Xbox set")
	var saved: ConfigFile = ConfigFile.new()
	_expect(saved.load(GamePreferences.SAVE_PATH) == OK and saved.get_value("display", "pad_icons") == PadGlyphs.XBOX, "the choice is saved")
	options.icons.pressed.emit()
	_expect(PadGlyphs.style == PadGlyphs.KEYBOARD_MOUSE and "pad_keyboard_mouse/cross.svg" in prompts.text and "MOUSE" in options.icons.text, "then keyboard + mouse (operator 19/12/2026), drawn by KeyGlyphs (%s)" % options.icons.text)
	options.icons.pressed.emit()
	_expect(PadGlyphs.style == PadGlyphs.KEYBOARD and PadGlyphs.texture("✕") != null and button.icon.resource_path.ends_with("pad_keyboard/cross.svg"), "then the keyboard alone")
	options.icons.pressed.emit()
	GamePreferences.pad_name = ""
	GamePreferences.device = GamePreferences.PAD
	GamePreferences.apply_pad_icons(root)
	_expect(GamePreferences.pad_icons == GamePreferences.PAD_AUTO and PadGlyphs.style == PadGlyphs.PLAYSTATION, "and back to automatic")
	prompts.free()
	button.free()


func _test_broadcast_lens(arena: GrapplingArena) -> void:
	## Operator 17/12/2026: no motion blur; a lens that breathes and a soft background instead.
	var camera: GrapplingCamera = arena.fight_camera
	var focus: BroadcastFocus = camera.get_node_or_null("BroadcastFocus") as BroadcastFocus
	var lens: CameraAttributesPractical = camera.attributes as CameraAttributesPractical
	_expect(camera.compositor == null and camera.get_node_or_null("MotionBlurLook") == null, "the fight camera has no motion blur")
	_expect(focus != null and lens != null and lens.dof_blur_far_enabled and not lens.dof_blur_near_enabled, "only what is behind the pair goes soft")
	if focus != null and lens != null:
		focus._process(0.0)
		var reach: float = 0.0
		for point: Vector3 in camera.framing_points():
			reach = maxf(reach, camera.global_position.distance_to(point))
		_expect(lens.dof_blur_far_distance > reach, "both fighters are inside the sharp range (%.2f > %.2f m)" % [lens.dof_blur_far_distance, reach])
		var background_start: float = camera.global_position.distance_to(camera.focus_world) + BroadcastFocus.SHARP_BEHIND_M
		var points: PackedVector3Array = camera.framing_points()
		for fighter: int in 2:
			var stretched: PackedVector3Array = points.duplicate()
			stretched[fighter * GrapplingCamera.FRAMING_BONES.size()] = camera.to_global(Vector3.FORWARD * (background_start + 1.0))
			camera._framing_tangent(stretched)
			focus._process(0.0)
			_expect(is_equal_approx(lens.dof_blur_far_distance, background_start + 1.0 + BroadcastFocus.BODY_MARGIN_M), "either fighter can extend the sharp range")
		camera._framing_tangent(points)
		focus._process(0.0)
		_expect(is_equal_approx(lens.dof_blur_far_distance, maxf(background_start, camera.farthest_fighter_depth + BroadcastFocus.BODY_MARGIN_M)), "the sharp range follows the pair back")
	_expect(BroadcastFocus.amount_for("ground") > BroadcastFocus.amount_for("standing"), "the background is softer on the ground")
	_expect(is_equal_approx(GrapplingCamera.breath("submission", 0.0), -3.0), "the lens closes 3 degrees on a submission contest")
	_expect(GrapplingCamera.breath("ground", 1.0) == 0.0 and GrapplingCamera.breath("ground", 2.0) < 0.0, "a ground position closes the lens only once it has been still for 1.5 s")
	_expect(GrapplingCamera.breath("transition", 0.0) > 0.0 and GrapplingCamera.breath("standing", 9.0) == 0.0, "a standing transition opens the lens, standing leaves it")
	GamePreferences.reduce_motion = true
	_expect(GrapplingCamera.breath("submission", 0.0) == 0.0, "Reduce motion keeps the lens still")
	GamePreferences.reduce_motion = false
