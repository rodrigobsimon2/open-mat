class_name TitlePresentation
extends Control
## NBA 2K-style startup presentation and main menu for Open Mat 26.
## Sequence (controller-only, DualSense):
## 1. EVENTS_DISCLAIMER: featured grappling organization logos with transparent
##    backgrounds (UFC BJJ, ADCC, IBJJF) + legal disclaimer. ONE Championship
##    left the game on 03/12/2026 (operator: "já temos 3 eventos incríveis");
## 2. STUDIO_LOGO: transparent Open Mat project splash logo with smooth fade & scale;
## 3. PRESS_START: Open Mat 26 cover art with smooth crossfade and pulsing prompt;
## 4. MAIN_MENU: NBA 2K-style blade menu sliding & fading over the cover art.
## Example: var title := load("res://arena/title_presentation.tscn").instantiate()

enum Phase { EVENTS_DISCLAIMER, STUDIO_LOGO, PRESS_START, MAIN_MENU }

const ARENA_SCENE_PATH: String = "res://arena/grappling_arena.tscn"
const PRESENTATION_DIR: String = "res://assets/presentation/"
const OPEN_MAT_LOGO_PATH: String = PRESENTATION_DIR + "open-mat-logo.png"
const COVER_SCREEN_PATH: String = PRESENTATION_DIR + "open-mat-26-presentation-screen.jpg"
## The logo's own piece of the cover and its place on the 1920 x 1080 screen. Over the
## wall it gives the whole picture back (tools/cover_art, from inputs/cover/).
const COVER_LOGO_PATH: String = PRESENTATION_DIR + "open-mat-cover-logo.png"
const COVER_LOGO_RECT: Rect2 = Rect2(36.0, 180.0, 768.0, 360.0)
const UFC_BJJ_LOGO_PATH: String = PRESENTATION_DIR + "ufc-bjj-logo.png"
const ADCC_LOGO_PATH: String = PRESENTATION_DIR + "adcc-logo.png"
const IBJJF_LOGO_PATH: String = PRESENTATION_DIR + "ibjjf-logo.svg"

const EVENT_LOGOS: PackedStringArray = [
	UFC_BJJ_LOGO_PATH,
	ADCC_LOGO_PATH,
	IBJJF_LOGO_PATH,
]
const EVENT_TITLES: PackedStringArray = [
	"UFC BJJ",
	"ADCC Submission Fighting",
	"IBJJF No-Gi",
]
## Operator, 28/11/2026: only four entries; CAREER MODE joined on 29/11/2026
## with the career specs. Events showcase left on 10/12/2026 ("vamos focar
## todos os nossos esforços no modo carreira"): every bout is a career bout.
## Sentence case since the Hallmark redesign (07/12/2026).
const MENU_ITEMS: PackedStringArray = [
	"Career mode",
	"My fighter",
	"Learn to play",
	"Options",
	"Quit game",
]
const MENU_CAREER: int = 0
## Back on the main menu, out of the career tabs (operator 13/12/2026).
const MENU_FIGHTER: int = 1
const MENU_LEARN: int = 2
const MENU_OPTIONS: int = 3
const MENU_QUIT: int = 4
const DISCLAIMER_TEXT: String = (
	"All featured event names, brands, and logos — including UFC BJJ, ADCC Submission Fighting "
	+ "World Federation, and International Brazilian Jiu-Jitsu Federation (IBJJF) "
	+ "— are registered trademarks of their respective owners. Animations, sounds and data "
	+ "recovered from UFC Undisputed 3 and EA Sports UFC (mobile) belong to their rights holders.\n"
	+ "Open Mat is a personal, non-commercial, non-profit project created strictly for educational "
	+ "and research purposes. It is not affiliated with, endorsed by, or sponsored by any "
	+ "featured organization."
)
## The version caption above the main menu prompts, and the setting where
## tools/export_game.sh stamps the build number.
const VERSION_HEIGHT: float = 32.0
const BUILD_SETTING: String = "open_mat/build"
## Opening splashes (trademark notice, studio logo) on black (operator,
## 30/11/2026), like the engine's boot splash (project.godot).
const SPLASH_BG: Color = Color.BLACK
const DISCLAIMER_SECONDS: float = 5.4
const STUDIO_SECONDS: float = 3.8
const FADE_SECONDS: float = 1.15
const CROSSFADE_SECONDS: float = 0.65
const MENU_WIDTH: float = 520.0
## The menu takes the place of the cover's logo, which leaves as it fades in (operator,
## 15/12/2026: "remover ela quando o fade do menu aparecer").
const MENU_TOP: float = 340.0
## The soundtrack card shows R3 whenever a track starts; here it ran over the lettering.
const MENU_PROMPTS: Array = [["▲▼ LS", "Navigate"], ["✕", "Select"], ["○", "Title screen"]]
## The lettering of the cover starts here: text stays on the plain wall to its left.
const LETTERING_LEFT: float = 830.0
## Where the notice of a newer version rests: bottom centre, above the prompts.
const TOAST_AT: Vector2 = Vector2((1920.0 - UpdateToast.SIZE.x) / 2.0, 1080.0 - UiTokens.SAFE_Y - 64.0 - UpdateToast.SIZE.y)
const CONFIRM_SEC: float = 1.0

var skip_to_main_menu: bool = false
var phase: Phase = Phase.EVENTS_DISCLAIMER
var elapsed: float = 0.0
var disclaimer_screen: Control
var studio_screen: Control
var studio_logo: TextureRect
var cover_screen: Control
var cover_logo: TextureRect
var press_start_banner: Control
var main_menu_layer: Control
var disclaimer_label: Label
var event_logo_rects: Array[TextureRect] = []
var buttons: Array[Button] = []
var options_panel: OptionsPanel
var course_menu: CourseMenu
var career_entry: CareerEntry
var welcome_panel: WelcomePanel
var updater: Updater
var toast: UpdateToast
var _transition_curtain: ColorRect
var _curtain_alpha: float = 1.0


func _ready() -> void:
	if DisplayServer.window_get_mode() != DisplayServer.WINDOW_MODE_FULLSCREEN:
		DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_FULLSCREEN)
	PauseMenu.ensure_pad_buttons()
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	_build_disclaimer_screen()
	_build_studio_screen()
	_build_cover_screen()
	_build_curtain()
	_enter_phase(Phase.MAIN_MENU if skip_to_main_menu else Phase.EVENTS_DISCLAIMER)
	FaceRestore.in_background(self, CafProfile.load_saved())
	updater = Updater.ensure(get_tree())
	# The menu is up: a downloaded build that gets here works.
	var boot: Node = get_node_or_null(^"/root/UpdateBoot")
	if boot != null:
		get_tree().create_timer(CONFIRM_SEC).timeout.connect(Callable(boot, &"confirm"))


func _process(delta: float) -> void:
	elapsed += delta
	_curtain_alpha = move_toward(_curtain_alpha, 0.0, delta / CROSSFADE_SECONDS)
	if _transition_curtain != null:
		_transition_curtain.color.a = smoothstep(0.0, 1.0, _curtain_alpha)
	if phase == Phase.EVENTS_DISCLAIMER:
		disclaimer_screen.modulate.a = _envelope_alpha(elapsed, DISCLAIMER_SECONDS)
		if elapsed >= DISCLAIMER_SECONDS:
			_enter_phase(Phase.STUDIO_LOGO)
	elif phase == Phase.STUDIO_LOGO:
		studio_screen.modulate.a = _envelope_alpha(elapsed, STUDIO_SECONDS)
		_animate_studio_logo()
		if elapsed >= STUDIO_SECONDS:
			_enter_phase(Phase.PRESS_START)
	elif phase == Phase.PRESS_START:
		UiKit.fade_in(cover_screen, elapsed / CROSSFADE_SECONDS)
	elif phase == Phase.MAIN_MENU and main_menu_layer != null:
		UiKit.fade_in(main_menu_layer, elapsed / CROSSFADE_SECONDS)
		cover_logo.modulate.a = 1.0 - main_menu_layer.modulate.a
		if is_instance_valid(updater):
			toast.tell(updater.stage, updater.version, updater.share())


func _animate_studio_logo() -> void:
	if studio_logo == null:
		return
	var progress: float = clampf(elapsed / STUDIO_SECONDS, 0.0, 1.0)
	if UiTokens.reduce_motion():
		progress = 1.0
	var scale_factor: float = lerpf(0.95, 1.02, smoothstep(0.0, 1.0, progress))
	studio_logo.scale = Vector2(scale_factor, scale_factor)


static func _envelope_alpha(time_sec: float, duration_sec: float) -> float:
	## Smooth cubic fade-in and fade-out envelope for splash screens.
	var fade_in: float = smoothstep(0.0, 1.0, clampf(time_sec / FADE_SECONDS, 0.0, 1.0))
	var fade_out: float = smoothstep(
		0.0, 1.0, clampf((duration_sec - time_sec) / FADE_SECONDS, 0.0, 1.0)
	)
	return minf(fade_in, fade_out)


func _unhandled_input(event: InputEvent) -> void:
	var confirm: bool = (
		event.is_action_pressed(&"ui_accept") or event.is_action_pressed(PauseMenu.ACTION)
	)
	if phase == Phase.EVENTS_DISCLAIMER and confirm:
		_enter_phase(Phase.STUDIO_LOGO)
		get_viewport().set_input_as_handled()
	elif phase == Phase.STUDIO_LOGO and confirm:
		_enter_phase(Phase.PRESS_START)
		get_viewport().set_input_as_handled()
	elif phase == Phase.PRESS_START and confirm:
		_enter_phase(Phase.MAIN_MENU)
		get_viewport().set_input_as_handled()
	elif phase == Phase.MAIN_MENU and options_panel == null and welcome_panel == null:
		_menu_input(event)


func _menu_input(event: InputEvent) -> void:
	var button: InputEventJoypadButton = event as InputEventJoypadButton
	if event.is_action_pressed(&"ui_cancel"):
		_enter_phase(Phase.PRESS_START)
		get_viewport().set_input_as_handled()
	elif toast.prompt.visible and toast.visible and button != null and button.pressed and button.button_index == JOY_BUTTON_X:
		get_viewport().set_input_as_handled()
		updater.restart()


func _enter_phase(next: Phase) -> void:
	var changed_screen: bool = (
		next in [Phase.EVENTS_DISCLAIMER, Phase.STUDIO_LOGO]
		or (phase in [Phase.EVENTS_DISCLAIMER, Phase.STUDIO_LOGO] and next == Phase.PRESS_START)
	)
	phase = next
	elapsed = 0.0
	if changed_screen:
		_curtain_alpha = 0.85
	disclaimer_screen.visible = next == Phase.EVENTS_DISCLAIMER
	studio_screen.visible = next == Phase.STUDIO_LOGO
	cover_screen.visible = next == Phase.PRESS_START or next == Phase.MAIN_MENU
	press_start_banner.visible = next == Phase.PRESS_START
	main_menu_layer.visible = next == Phase.MAIN_MENU
	disclaimer_screen.modulate.a = 1.0
	studio_screen.modulate.a = 1.0
	cover_screen.modulate.a = 1.0
	cover_logo.modulate.a = 1.0
	if next == Phase.MAIN_MENU and not buttons.is_empty():
		main_menu_layer.modulate.a = 0.0
		buttons[0].grab_focus()
		# The soundtrack starts only once ✕ opens the main menu (operator, 28/11/2026).
		SoundtrackPlayer.ensure(get_tree()).play_context(SoundtrackPlayer.CONTEXT_MENU)
		if WelcomePanel.due():
			open_welcome()


func open_welcome(panel: WelcomePanel = WelcomePanel.new()) -> WelcomePanel:
	main_menu_layer.hide()
	welcome_panel = panel
	welcome_panel.closed.connect(_close_welcome)
	add_child(welcome_panel)
	move_child(_transition_curtain, -1)
	return welcome_panel


func _close_welcome() -> void:
	welcome_panel.queue_free()
	welcome_panel = null
	main_menu_layer.show()
	buttons[0].grab_focus()


func _build_curtain() -> void:
	_transition_curtain = ColorRect.new()
	_transition_curtain.name = "TransitionCurtain"
	_transition_curtain.color = Color(0.0, 0.0, 0.0, 0.0)
	_transition_curtain.mouse_filter = Control.MOUSE_FILTER_IGNORE
	_transition_curtain.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(_transition_curtain)


func _build_disclaimer_screen() -> void:
	## The three organisations on black, then the notice: one head, the
	## logos on a line, the notice in body type (Hallmark redesign 07/12/2026).
	disclaimer_screen = _full_backdrop(SPLASH_BG, "DisclaimerScreen")
	var header: Label = UiTokens.head("Featured grappling events", UiTokens.SECTION, UiTokens.INK)
	header.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	header.size = Vector2(1920.0, 60.0)
	header.position = Vector2(0.0, 120.0)
	disclaimer_screen.add_child(header)
	var row: HBoxContainer = HBoxContainer.new()
	row.alignment = BoxContainer.ALIGNMENT_CENTER
	row.add_theme_constant_override("separation", int(UiTokens.SPACE_2XL))
	row.position = Vector2(160.0, 240.0)
	row.size = Vector2(1600.0, 270.0)
	disclaimer_screen.add_child(row)
	for index: int in range(EVENT_LOGOS.size()):
		row.add_child(_make_event_card(EVENT_LOGOS[index], EVENT_TITLES[index]))
	_build_disclaimer_box()


func _make_event_card(logo_path: String, title_text: String) -> VBoxContainer:
	var stack: VBoxContainer = VBoxContainer.new()
	stack.alignment = BoxContainer.ALIGNMENT_CENTER
	stack.add_theme_constant_override("separation", int(UiTokens.SPACE_MD))
	stack.custom_minimum_size = Vector2(340.0, 260.0)
	var rect: TextureRect = _texture_rect(logo_path, Vector2(280.0, 165.0))
	stack.add_child(rect)
	event_logo_rects.append(rect)
	var caption: Label = UiTokens.text(title_text, UiTokens.BODY, UiTokens.INK_2, 600)
	caption.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	stack.add_child(caption)
	return stack


func _build_disclaimer_box() -> void:
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", int(UiTokens.SPACE_SM))
	stack.position = Vector2((1920.0 - 1240.0) * 0.5, 600.0)
	stack.size = Vector2(1240.0, 0.0)
	disclaimer_screen.add_child(stack)
	stack.add_child(UiTokens.rule(1240.0))
	var heading: Label = UiTokens.text(
		"Registered trademarks — non-profit educational project", UiTokens.LEAD, UiTokens.INK, 600
	)
	stack.add_child(heading)
	disclaimer_label = UiTokens.wrapped(DISCLAIMER_TEXT, UiTokens.BODY, UiTokens.INK_2, 1240.0)
	stack.add_child(disclaimer_label)
	var prompt: RichTextLabel = UiKit.prompt_bar([["✕ / OPTIONS", "Continue"]], UiTokens.BODY, HORIZONTAL_ALIGNMENT_CENTER)
	prompt.fit_content = false
	prompt.position = Vector2(0.0, 940.0)
	prompt.size = Vector2(1920.0, 40.0)
	disclaimer_screen.add_child(prompt)


func _build_studio_screen() -> void:
	studio_screen = _full_backdrop(SPLASH_BG, "StudioScreen")
	studio_logo = _texture_rect(OPEN_MAT_LOGO_PATH, Vector2(980.0, 520.0))
	studio_logo.position = Vector2((1920.0 - 980.0) * 0.5, (1080.0 - 520.0) * 0.5 - 24.0)
	studio_logo.pivot_offset = Vector2(490.0, 260.0)
	studio_screen.add_child(studio_logo)
	var subtitle: Label = UiTokens.text(
		"No-gi submission grappling, an educational prototype", UiTokens.LEAD, UiTokens.INK_2, 500
	)
	subtitle.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	subtitle.position = Vector2(0.0, 910.0)
	subtitle.size = Vector2(1920.0, 40.0)
	studio_screen.add_child(subtitle)


func _build_cover_screen() -> void:
	cover_screen = Control.new()
	cover_screen.name = "CoverScreen"
	cover_screen.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(cover_screen)
	var artwork: TextureRect = TextureRect.new()
	artwork.name = "CoverArtwork"
	artwork.texture = load(COVER_SCREEN_PATH) as Texture2D
	artwork.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	artwork.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	artwork.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	cover_screen.add_child(artwork)
	cover_logo = _texture_rect(COVER_LOGO_PATH, COVER_LOGO_RECT.size)
	cover_logo.name = "CoverLogo"
	cover_logo.position = COVER_LOGO_RECT.position
	cover_screen.add_child(cover_logo)
	_build_press_start_banner()
	_build_main_menu_layer()


func _build_press_start_banner() -> void:
	## One steady line under the logo, on the plain wall: no plate, no pulse (motion is
	## state only).
	var prompt: RichTextLabel = PadGlyphs.rich(
		"Press ✕ or OPTIONS to begin", UiTokens.LEAD, UiTokens.INK, UiTokens.body_font(600)
	)
	prompt.fit_content = false
	prompt.position = Vector2(UiTokens.SAFE_X + 24.0, COVER_LOGO_RECT.end.y + 24.0)
	prompt.size = Vector2(LETTERING_LEFT - prompt.position.x, 48.0)
	press_start_banner = Control.new()
	press_start_banner.mouse_filter = Control.MOUSE_FILTER_IGNORE
	press_start_banner.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	press_start_banner.add_child(prompt)
	cover_screen.add_child(press_start_banner)


func _build_main_menu_layer() -> void:
	## The cover stays the picture; a desk scrim on the left carries a
	## typographic list (Hallmark redesign 07/12/2026): rows split by
	## hairlines, the cream plate only on the row under the D-pad.
	main_menu_layer = Control.new()
	main_menu_layer.name = "MainMenuLayer"
	main_menu_layer.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	cover_screen.add_child(main_menu_layer)
	main_menu_layer.add_child(UiKit.scrim(0.55))
	var stack: VBoxContainer = _build_menu_buttons()
	stack.position = Vector2(UiTokens.SAFE_X + 24.0, MENU_TOP)
	var footer: RichTextLabel = UiKit.prompt_bar(MENU_PROMPTS)
	footer.fit_content = false
	footer.position = Vector2(UiTokens.SAFE_X + 24.0, 1080.0 - UiTokens.SAFE_Y - 48.0)
	footer.size = Vector2(LETTERING_LEFT - footer.position.x, 48.0)
	main_menu_layer.add_child(footer)
	main_menu_layer.add_child(_build_version_label())
	toast = UpdateToast.new()
	main_menu_layer.add_child(toast)
	toast.place(TOAST_AT)


func _build_version_label() -> Label:
	## Which build is running (operator, 14/12/2026: "e a versão"), on the
	## desk scrim just above the prompts: the right corner is the soundtrack card's.
	## Example: "VERSION 0.1.0" in English, "VERSÃO 0.1.0" in Portuguese.
	var label: Label = Label.new()
	label.name = "VersionLabel"
	label.text = version_text()
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	label.add_theme_font_override("font", UiTokens.body_font(600))
	label.add_theme_font_size_override("font_size", UiTokens.CAPTION)
	label.add_theme_color_override("font_color", UiTokens.MUTED)
	label.position = Vector2(UiTokens.SAFE_X + 24.0, 1080.0 - UiTokens.SAFE_Y - 48.0 - VERSION_HEIGHT)
	label.size = Vector2(MENU_WIDTH, VERSION_HEIGHT)
	return label


static func version_text() -> String:
	## config/version of project.godot, the number the release and the
	## download page show, and the build that tools/export_game.sh stamps as
	## open_mat/build (the workflow's run number; absent in the editor).
	## Example: "VERSION 0.1.0, BUILD 12"; "VERSION 0.1.0" without a build.
	## The number stays three figures for the export; BETA is only said here and on the
	## page (operator 19/12/2026: "podemos colocar 1.0 e chamar de beta").
	var version: String = str(ProjectSettings.get_setting("application/config/version", "")) + " BETA"
	var build: int = int(ProjectSettings.get_setting(BUILD_SETTING, 0))
	if build <= 0:
		return LocalText.label("Version %s") % version
	return LocalText.label("Version %s, build %d") % [version, build]


func _build_menu_buttons() -> VBoxContainer:
	var stack: VBoxContainer = UiKit.menu_list(MENU_ITEMS, MENU_WIDTH)
	main_menu_layer.add_child(stack)
	var rows: Array[Button] = UiKit.buttons_of(stack)
	for index: int in range(rows.size()):
		rows[index].pressed.connect(choose.bind(index))
		buttons.append(rows[index])
	return stack


static func _style_menu_button(button: Button) -> void:
	## Menu rows elsewhere (Options, Practice): the same look as UiKit.menu_row.
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.add_theme_font_override("font", UiTokens.body_font(600))
	button.add_theme_font_size_override("font_size", UiTokens.LEAD)
	UiFocus.style_list_button(button, UiTokens.PAPER_2, UiTokens.INK, Color.TRANSPARENT, 0.0, UiTokens.SPACE_LG)


func choose(index: int) -> void:
	match index:
		MENU_CAREER:
			open_career()
		MENU_FIGHTER:
			open_my_fighter()
		MENU_LEARN:
			open_courses()
		MENU_OPTIONS:
			open_options()
		MENU_QUIT:
			get_tree().quit()


func open_courses() -> void:
	## LEARN TO PLAY: with or without the gi (CourseMenu), then the arena.
	main_menu_layer.hide()
	course_menu = CourseMenu.new()
	course_menu.picked.connect(launch_practice)
	course_menu.closed.connect(_close_courses)
	cover_screen.add_child(course_menu)


func _close_courses() -> void:
	course_menu.queue_free()
	course_menu = null
	main_menu_layer.show()
	buttons[MENU_LEARN].grab_focus()


func open_options() -> void:
	main_menu_layer.hide()
	options_panel = OptionsPanel.new()
	options_panel.closed.connect(_close_options)
	add_child(options_panel)
	move_child(_transition_curtain, -1)


func _close_options() -> void:
	options_panel.queue_free()
	options_panel = null
	for node: Node in find_children("*", "RichTextLabel", true, false):
		if node.has_meta(&"pad_source"):
			PadGlyphs.set_text(node as RichTextLabel, str(node.get_meta(&"pad_source")))
	# The menu is written again in the language OPTIONS may have changed (operator
	# 18/12/2026: "coloquei para traduzir e o main menu continuou em PT-BR").
	var order: int = main_menu_layer.get_index()
	main_menu_layer.free()
	buttons.clear()
	_build_main_menu_layer()
	cover_screen.move_child(main_menu_layer, order)
	buttons[MENU_OPTIONS].grab_focus()


func open_career() -> CareerEntry:
	## CAREER MODE: continue / new career (career/ui/career_entry.gd).
	get_viewport().gui_release_focus()
	main_menu_layer.visible = false
	career_entry = CareerEntry.new()
	career_entry.name = "CareerEntry"
	career_entry.back_requested.connect(_on_career_back)
	add_child(career_entry)
	move_child(_transition_curtain, -1)
	return career_entry


func open_my_fighter() -> CreateAFighter:
	## MY FIGHTER: identity and looks of the created fighter. A saved career lends its
	## wardrobe (kits bought in the STORE) and takes the new name.
	get_viewport().gui_release_focus()
	main_menu_layer.visible = false
	var editor: CreateAFighter = CreateAFighter.new()
	editor.name = "CreateAFighter"
	editor.wardrobe = CareerState.load_saved()
	editor.closed.connect(_on_my_fighter_closed.bind(editor))
	add_child(editor)
	move_child(_transition_curtain, -1)
	return editor


func _on_my_fighter_closed(saved: bool, editor: CreateAFighter) -> void:
	if saved and editor.wardrobe != null:
		editor.wardrobe.athlete = editor.profile.display_name()
		editor.wardrobe.save()
	main_menu_layer.visible = true
	buttons[MENU_FIGHTER].grab_focus()


func _on_career_back() -> void:
	if career_entry != null:
		career_entry.queue_free()
		career_entry = null
	main_menu_layer.visible = true
	buttons[MENU_CAREER].grab_focus()


func launch_practice(in_gi: bool = false) -> GrapplingArena:
	## LEARN TO PLAY: the arena with the coach, no clock and no opponent AI. The gi course is in
	## the hall of the IBJJF, whose bouts are the ones fought in it (operator 27/12/2026).
	var arena: GrapplingArena = (load(ARENA_SCENE_PATH) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = BoutRules.IBJJF_GI_OPEN if in_gi else "ufc_bjj"
	arena.practice = true
	# The bowl is the UFC BJJ's: both wear its uniform (operator 17/12/2026).
	arena.event_uniform = not in_gi
	arena.blue_gi = "blue"  # the card calls them Blue and Red
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(get_tree())
	if soundtrack != null:
		soundtrack.fade_out()
	if get_tree() != null:
		get_tree().root.add_child(arena)
		get_tree().current_scene = arena
	queue_free()
	return arena


func _full_backdrop(color: Color, node_name: String) -> Control:
	var rect: ColorRect = ColorRect.new()
	rect.name = node_name
	rect.color = color
	rect.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(rect)
	return rect


static func _texture_rect(path: String, min_size: Vector2) -> TextureRect:
	var rect: TextureRect = TextureRect.new()
	rect.texture = load(path) as Texture2D
	rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	rect.custom_minimum_size = min_size
	rect.size = min_size
	return rect
