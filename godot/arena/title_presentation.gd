class_name TitlePresentation
extends Control
## NBA 2K-style startup presentation, main menu, and loading screen for Open Mat 26.
## Sequence (controller-only, DualSense):
## 1. EVENTS_DISCLAIMER: featured grappling organization logos with transparent
##    backgrounds (UFC BJJ, ADCC, IBJJF, ONE Championship) + legal disclaimer;
## 2. STUDIO_LOGO: transparent Open Mat project splash logo with smooth fade & scale;
## 3. PRESS_START: Open Mat 26 cover art with smooth crossfade and pulsing prompt;
## 4. MAIN_MENU: NBA 2K-style blade menu sliding & fading over the cover art;
## 5. LOADING: broadcast matchup loading screen with progress bar before the bout.
## Example: var title := load("res://arena/title_presentation.tscn").instantiate()

enum Phase { EVENTS_DISCLAIMER, STUDIO_LOGO, PRESS_START, MAIN_MENU, LOADING }

const ARENA_SCENE_PATH: String = "res://arena/grappling_arena.tscn"
const PRESENTATION_DIR: String = "res://assets/presentation/"
const OPEN_MAT_LOGO_PATH: String = PRESENTATION_DIR + "open-mat-logo.png"
const COVER_SCREEN_PATH: String = PRESENTATION_DIR + "open-mat-26-presentation-screen.jpg"
const UFC_BJJ_LOGO_PATH: String = PRESENTATION_DIR + "ufc-bjj-logo.png"
const ADCC_LOGO_PATH: String = PRESENTATION_DIR + "adcc-logo.png"
const IBJJF_LOGO_PATH: String = PRESENTATION_DIR + "ibjjf-logo.svg"
const ONE_LOGO_PATH: String = PRESENTATION_DIR + "one-championship-logo.png"

const EVENT_LOGOS: PackedStringArray = [
	UFC_BJJ_LOGO_PATH,
	ADCC_LOGO_PATH,
	IBJJF_LOGO_PATH,
	ONE_LOGO_PATH,
]
const EVENT_TITLES: PackedStringArray = [
	"UFC BJJ",
	"ADCC SUBMISSION FIGHTING",
	"IBJJF NO-GI",
	"ONE SUBMISSION GRAPPLING",
]
const EVENT_SUMMARIES: PackedStringArray = [
	"3 ROUNDS × 5:00  ·  10-POINT MUST  ·  CLOSED SCORING  ·  BOWL ARENA",
	"FEATURED EVENT FORMAT  ·  SUBMISSION & WRESTLING SCORING",
	"1 × 10:00  ·  POINTS, ADVANTAGES & PENALTIES  ·  IBJJF HALL  ·  PLAYABLE",
	"FEATURED EVENT FORMAT  ·  1 ROUND × 10:00  ·  CAGE SUBMISSION RULES",
]
## Operator, 28/11/2026: only four entries; CAREER MODE joined on 29/11/2026
## with the career specs. EVENTS SHOWCASE picks the event (EventShowcase) and
## loads it; PLAY MATCH replays the last picked event (UFC BJJ by default).
const MENU_ITEMS: PackedStringArray = [
	"PLAY MATCH",
	"CAREER MODE",
	"CREATE A FIGHTER",
	"EVENTS SHOWCASE",
	"QUIT GAME",
]
const MENU_PLAY: int = 0
const MENU_CAREER: int = 1
const MENU_CREATE: int = 2
const MENU_EVENTS: int = 3
const MENU_QUIT: int = 4
const ORG_LOGOS: Dictionary = {
	"UFC BJJ": UFC_BJJ_LOGO_PATH, "ADCC": ADCC_LOGO_PATH, "IBJJF": IBJJF_LOGO_PATH, "ONE": ONE_LOGO_PATH
}
const DISCLAIMER_TEXT: String = (
	"All featured event names, brands, and logos — including UFC BJJ, ADCC Submission Fighting "
	+ "World Federation, International Brazilian Jiu-Jitsu Federation (IBJJF), and ONE Championship "
	+ "— are registered trademarks of their respective owners.\n"
	+ "Open Mat is a personal, non-commercial, non-profit project created strictly for educational "
	+ "and research purposes. It is not affiliated with, endorsed by, or sponsored by any "
	+ "featured organization."
)
const LOADING_TIPS: PackedStringArray = [
	"TIP: Shoot with L2 + RS, sprawl with R2, and attack submissions with L1 + ✕ / △ / ○ / □.",
	"TIP: Pace explosive transitions — eroding your stamina cap makes submission defense harder.",
	"TIP: Between rounds, check your corner report for strengths and controller adjustments.",
]
const RED_CORNER_LABEL: String = "RYAN COLE (USA)"
const DEFAULT_BLUE_LABEL: String = "LUCAS MORAES (BRA)"
const COUNTRY_CODES: Dictionary = {"br": "BRA", "us": "USA", "ca": "CAN", "gb": "GBR", "jp": "JPN"}
## Opening splashes (trademark notice, studio logo) on black (operator,
## 30/11/2026), like the engine's boot splash (project.godot).
const SPLASH_BG: Color = Color.BLACK
const DISCLAIMER_SECONDS: float = 5.4
const STUDIO_SECONDS: float = 3.8
const LOADING_SECONDS: float = 2.2
const FADE_SECONDS: float = 1.15
const CROSSFADE_SECONDS: float = 0.65
const MENU_WIDTH: float = 440.0
## Below the OPEN MAT logo of the cover art (logo ends near y = 280 at 1080p).
const MENU_TOP: float = 360.0
const PREVIEW_WIDTH: float = 520.0
const LOADING_BAR_WIDTH: float = 980.0

var skip_to_main_menu: bool = false
var phase: Phase = Phase.EVENTS_DISCLAIMER
var elapsed: float = 0.0
var showcased_event: int = 0
## Event of PLAY MATCH: the last one picked in EVENTS SHOWCASE.
var selected_ruleset: String = "ufc_bjj"
var event_showcase: EventShowcase
var loading_event_logo: TextureRect
var pending_ruleset: String = "ufc_bjj"
var pending_defense: bool = false
var disclaimer_screen: Control
var studio_screen: Control
var studio_logo: TextureRect
var cover_screen: Control
var press_start_banner: Control
var main_menu_layer: Control
var loading_screen: Control
var loading_header_label: Label
var loading_status_label: Label
var loading_tip_label: RichTextLabel
var loading_bar_fill: ColorRect
var disclaimer_label: Label
var event_logo_rects: Array[TextureRect] = []
var buttons: Array[Button] = []
var preview_logo: TextureRect
var preview_title: Label
var preview_summary: Label
var featured_label: Label
var loading_division: Label
var loading_names_label: Label
var create_a_fighter: CreateAFighter
var career_entry: CareerEntry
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
	_build_loading_screen()
	_build_curtain()
	_enter_phase(Phase.MAIN_MENU if skip_to_main_menu else Phase.EVENTS_DISCLAIMER)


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
		var enter_t: float = smoothstep(0.0, 1.0, clampf(elapsed / CROSSFADE_SECONDS, 0.0, 1.0))
		cover_screen.modulate.a = enter_t
		if press_start_banner != null:
			press_start_banner.modulate.a = enter_t * (0.65 + 0.35 * sin(elapsed * 2.6))
	elif phase == Phase.MAIN_MENU and main_menu_layer != null:
		var menu_t: float = smoothstep(0.0, 1.0, clampf(elapsed / CROSSFADE_SECONDS, 0.0, 1.0))
		main_menu_layer.modulate.a = menu_t
		main_menu_layer.position.x = lerpf(-28.0, 0.0, menu_t)
	elif phase == Phase.LOADING:
		_advance_loading()


func _advance_loading() -> void:
	var progress: float = smoothstep(0.0, 1.0, clampf(elapsed / LOADING_SECONDS, 0.0, 1.0))
	if loading_bar_fill != null:
		loading_bar_fill.size.x = LOADING_BAR_WIDTH * progress
	if loading_status_label != null:
		loading_status_label.text = (
			"LOADING %s, FIGHTER RIGS & BROADCAST PRESENTATION... %d%%"
			% [_venue_caption(), roundi(progress * 100.0)]
		)
	if elapsed >= LOADING_SECONDS:
		complete_loading()


func _venue_caption() -> String:
	match BoutRules.named(pending_ruleset).venue:
		BoutRules.VENUE_IBJJF_MAT:
			return "IBJJF CONVENTION HALL"
		BoutRules.VENUE_ADCC_WORLDS:
			return "ADCC WORLD CHAMPIONSHIP STADIUM"
		BoutRules.VENUE_ADCC_MAT:
			return "ADCC GYM"
	return "BOWL ARENA"


func complete_loading() -> GrapplingArena:
	if phase != Phase.LOADING:
		return null
	return launch_bout(pending_ruleset, pending_defense)


func _animate_studio_logo() -> void:
	if studio_logo == null:
		return
	var progress: float = clampf(elapsed / STUDIO_SECONDS, 0.0, 1.0)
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
	elif phase == Phase.MAIN_MENU and event.is_action_pressed(&"ui_cancel"):
		_enter_phase(Phase.PRESS_START)
		get_viewport().set_input_as_handled()


func _enter_phase(next: Phase) -> void:
	var changed_screen: bool = (
		next in [Phase.EVENTS_DISCLAIMER, Phase.STUDIO_LOGO, Phase.LOADING]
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
	if loading_screen != null:
		loading_screen.visible = next == Phase.LOADING
	disclaimer_screen.modulate.a = 1.0
	studio_screen.modulate.a = 1.0
	cover_screen.modulate.a = 1.0
	if next == Phase.MAIN_MENU and not buttons.is_empty():
		main_menu_layer.modulate.a = 0.0
		buttons[0].grab_focus()
		_refresh_preview(0)
		# The soundtrack starts only once ✕ opens the main menu (operator, 28/11/2026).
		SoundtrackPlayer.ensure(get_tree()).play_context(SoundtrackPlayer.CONTEXT_MENU)
	elif next == Phase.LOADING:
		_prepare_loading_view()
		var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(get_tree())
		if soundtrack != null:
			soundtrack.play_context(SoundtrackPlayer.CONTEXT_LOADING)


func _prepare_loading_view() -> void:
	var mode_title: String = "UFC BJJ — OFFICIAL BOUT"
	if BoutRules.named(pending_ruleset).is_adcc():
		mode_title = BoutRules.named(pending_ruleset).event_title
	elif pending_ruleset.begins_with("ibjjf"):
		mode_title = "IBJJF NO-GI — %s" % BoutRules.named(pending_ruleset).event_title
	if pending_defense:
		mode_title = "UFC BJJ — SUBMISSION DEFENSE DRILL"
	elif pending_ruleset == "ufc_bjj_title":
		mode_title = "UFC BJJ — CHAMPIONSHIP TITLE BOUT"
	loading_division.text = BoutRules.named(pending_ruleset).mat_label + "  ·  " + _venue_caption() if BoutRules.named(pending_ruleset).is_adcc() else "LIGHTWEIGHT / 155 LBS  ·  " + _venue_caption()
	loading_header_label.text = "LOADING  ·  %s" % mode_title
	var org: String = str(EventShowcase.EVENTS[EventShowcase.index_of(pending_ruleset)]["org"])
	loading_event_logo.texture = load(str(ORG_LOGOS.get(org, UFC_BJJ_LOGO_PATH))) as Texture2D
	loading_bar_fill.size.x = 0.0
	loading_status_label.text = (
		"LOADING %s, FIGHTER RIGS & BROADCAST PRESENTATION... 0%%" % _venue_caption()
	)
	var tip_index: int = 1 if pending_ruleset == "ufc_bjj_title" else (2 if pending_defense else 0)
	PadGlyphs.set_text(loading_tip_label, LOADING_TIPS[tip_index])


func _build_curtain() -> void:
	_transition_curtain = ColorRect.new()
	_transition_curtain.name = "TransitionCurtain"
	_transition_curtain.color = Color(0.0, 0.0, 0.0, 0.0)
	_transition_curtain.mouse_filter = Control.MOUSE_FILTER_IGNORE
	_transition_curtain.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(_transition_curtain)


func _build_disclaimer_screen() -> void:
	disclaimer_screen = _full_backdrop(SPLASH_BG, "DisclaimerScreen")
	var header: Label = BroadcastStyle.label("FEATURED GRAPPLING EVENTS", 24, Color.WHITE, true)
	header.size = Vector2(760.0, 52.0)
	header.position = Vector2((1920.0 - 760.0) * 0.5, 110.0)
	disclaimer_screen.add_child(header)
	var row: HBoxContainer = HBoxContainer.new()
	row.alignment = BoxContainer.ALIGNMENT_CENTER
	row.add_theme_constant_override("separation", 36)
	row.position = Vector2(160.0, 240.0)
	row.size = Vector2(1600.0, 270.0)
	disclaimer_screen.add_child(row)
	for index: int in range(EVENT_LOGOS.size()):
		row.add_child(_make_event_card(EVENT_LOGOS[index], EVENT_TITLES[index]))
	_build_disclaimer_box()


func _make_event_card(logo_path: String, title_text: String) -> PanelContainer:
	var card: PanelContainer = _card_box(Vector2(340.0, 260.0), Color.TRANSPARENT)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.alignment = BoxContainer.ALIGNMENT_CENTER
	stack.add_theme_constant_override("separation", 14)
	card.add_child(stack)
	var rect: TextureRect = _texture_rect(logo_path, Vector2(280.0, 165.0))
	stack.add_child(rect)
	event_logo_rects.append(rect)
	var caption: Label = BroadcastStyle.label(title_text, 18, Color.WHITE, true)
	stack.add_child(caption)
	return card


func _build_disclaimer_box() -> void:
	var box: PanelContainer = _card_box(Vector2(1420.0, 210.0), Color.TRANSPARENT)
	box.position = Vector2((1920.0 - 1420.0) * 0.5, 610.0)
	disclaimer_screen.add_child(box)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 10)
	box.add_child(stack)
	var heading: Label = BroadcastStyle.label(
		"REGISTERED TRADEMARKS — NON-PROFIT EDUCATIONAL PROJECT", 20, Color("#ff6874"), true
	)
	stack.add_child(heading)
	disclaimer_label = BroadcastStyle.label(DISCLAIMER_TEXT, 18, Color.WHITE, false)
	disclaimer_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	disclaimer_label.custom_minimum_size = Vector2(1340.0, 110.0)
	stack.add_child(disclaimer_label)
	var prompt: RichTextLabel = PadGlyphs.rich(
		"✕ / OPTIONS  CONTINUE", 17, Color(0.86, 0.90, 0.96), BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER
	)
	prompt.fit_content = false
	prompt.position = Vector2(0.0, 910.0)
	prompt.size = Vector2(1920.0, 32.0)
	disclaimer_screen.add_child(prompt)


func _build_studio_screen() -> void:
	studio_screen = _full_backdrop(SPLASH_BG, "StudioScreen")
	studio_logo = _texture_rect(OPEN_MAT_LOGO_PATH, Vector2(980.0, 520.0))
	studio_logo.position = Vector2((1920.0 - 980.0) * 0.5, (1080.0 - 520.0) * 0.5 - 24.0)
	studio_logo.pivot_offset = Vector2(490.0, 260.0)
	studio_screen.add_child(studio_logo)
	var subtitle: Label = BroadcastStyle.label(
		"NO-GI SUBMISSION GRAPPLING  ·  EDUCATIONAL PROTOTYPE", 22, Color(0.88, 0.91, 0.96), true
	)
	subtitle.position = Vector2(0.0, 910.0)
	subtitle.size = Vector2(1920.0, 36.0)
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
	_build_press_start_banner()
	_build_main_menu_layer()


func _build_press_start_banner() -> void:
	press_start_banner = _make_bar("PRESS  ✕  OR  OPTIONS  TO  BEGIN", 540.0, BroadcastStyle.BLUE)
	press_start_banner.position = Vector2((1920.0 - 540.0) * 0.5, 920.0)
	cover_screen.add_child(press_start_banner)


func _build_main_menu_layer() -> void:
	main_menu_layer = Control.new()
	main_menu_layer.name = "MainMenuLayer"
	main_menu_layer.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	cover_screen.add_child(main_menu_layer)
	var shade: Panel = Panel.new()
	shade.position = Vector2(56.0, MENU_TOP - 28.0)
	shade.size = Vector2(MENU_WIDTH + 64.0, 444.0)
	var shade_style: StyleBoxFlat = StyleBoxFlat.new()
	shade_style.bg_color = Color(0.06, 0.11, 0.21, 0.78)
	shade_style.border_width_top = 4
	shade_style.border_color = BroadcastStyle.RED  # cyan is only the focus
	shade.add_theme_stylebox_override("panel", shade_style)
	main_menu_layer.add_child(shade)
	_build_menu_buttons()
	_build_preview_card()
	var footer: BroadcastPanel = _make_bar(
		"▲▼ LS  NAVIGATE      ✕  SELECT      ○  TITLE SCREEN      R3  NEXT TRACK",
		900.0,
		BroadcastStyle.BLUE
	)
	footer.position = Vector2(88.0, 960.0)
	main_menu_layer.add_child(footer)


func _build_menu_buttons() -> void:
	var stack: VBoxContainer = VBoxContainer.new()
	stack.position = Vector2(88.0, MENU_TOP)
	stack.add_theme_constant_override("separation", 14)
	main_menu_layer.add_child(stack)
	stack.add_child(_make_bar("OPEN MAT 26  ·  MAIN MENU", MENU_WIDTH, BroadcastStyle.RED))
	for index: int in range(MENU_ITEMS.size()):
		var button: Button = Button.new()
		button.text = MENU_ITEMS[index]
		button.custom_minimum_size = Vector2(MENU_WIDTH, 54.0)
		_style_menu_button(button)
		button.pressed.connect(choose.bind(index))
		button.focus_entered.connect(_on_button_focused.bind(index))
		stack.add_child(button)
		buttons.append(button)


static func _style_menu_button(button: Button) -> void:
	## Light silver blades matching the cover and career v2 palette; the focused
	## one is solid cyan with dark text (UiFocus: red is the header bar's colour,
	## so a red row read as a second selection).
	button.add_theme_font_override("font", BroadcastStyle.font(true))
	button.add_theme_font_size_override("font_size", 24)
	UiFocus.style_list_button(button, Color(0.91, 0.92, 0.95, 0.96), Color(0.08, 0.10, 0.14), BroadcastStyle.BLUE, 0.25)


func _build_preview_card() -> void:
	var card: PanelContainer = _card_box(Vector2(PREVIEW_WIDTH, 340.0), Color(0.91, 0.92, 0.95, 0.96))
	card.position = Vector2(1920.0 - PREVIEW_WIDTH - 88.0, 560.0)
	main_menu_layer.add_child(card)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 12)
	card.add_child(stack)
	preview_logo = _texture_rect(UFC_BJJ_LOGO_PATH, Vector2(460.0, 150.0))
	stack.add_child(preview_logo)
	preview_title = BroadcastStyle.label("UFC BJJ", 26, Color(0.08, 0.10, 0.14), true)
	stack.add_child(preview_title)
	preview_summary = BroadcastStyle.label("", 17, Color(0.22, 0.26, 0.33), false)
	preview_summary.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	preview_summary.custom_minimum_size = Vector2(PREVIEW_WIDTH - 56.0, 52.0)
	stack.add_child(preview_summary)
	featured_label = BroadcastStyle.label("", 17, BroadcastStyle.RED, true)
	stack.add_child(featured_label)
	_refresh_matchup()


func _build_loading_screen() -> void:
	loading_screen = _full_backdrop(Color.BLACK, "LoadingScreen")
	var left_logo: TextureRect = _texture_rect(OPEN_MAT_LOGO_PATH, Vector2(360.0, 160.0))
	left_logo.position = Vector2(110.0, 72.0)
	loading_screen.add_child(left_logo)
	loading_event_logo = _texture_rect(UFC_BJJ_LOGO_PATH, Vector2(280.0, 140.0))
	loading_event_logo.position = Vector2(1920.0 - 390.0, 82.0)
	loading_screen.add_child(loading_event_logo)
	loading_header_label = BroadcastStyle.label("", 24, Color.WHITE, true)
	loading_header_label.size = Vector2(1040.0, 52.0)
	loading_header_label.position = Vector2(440.0, 290.0)
	loading_screen.add_child(loading_header_label)
	var card: PanelContainer = _card_box(Vector2(1040.0, 310.0), Color.TRANSPARENT)
	card.position = Vector2((1920.0 - 1040.0) * 0.5, 360.0)
	loading_screen.add_child(card)
	_populate_loading_card(card)


func _populate_loading_card(card: PanelContainer) -> void:
	var stack: VBoxContainer = VBoxContainer.new()
	stack.alignment = BoxContainer.ALIGNMENT_CENTER
	stack.add_theme_constant_override("separation", 18)
	card.add_child(stack)
	loading_division = BroadcastStyle.label(
		"LIGHTWEIGHT / 155 LBS  ·  BOWL ARENA", 22, Color("#ff6874"), true
	)
	stack.add_child(loading_division)
	loading_names_label = BroadcastStyle.label("", 38, Color.WHITE, true)
	stack.add_child(loading_names_label)
	_refresh_matchup()
	var track: ColorRect = ColorRect.new()
	track.color = Color("#1d2930")
	track.custom_minimum_size = Vector2(LOADING_BAR_WIDTH, 18.0)
	track.size = Vector2(LOADING_BAR_WIDTH, 18.0)
	stack.add_child(track)
	loading_bar_fill = ColorRect.new()
	loading_bar_fill.color = Color("#00D4FF")
	loading_bar_fill.size = Vector2(0.0, 18.0)
	track.add_child(loading_bar_fill)
	loading_status_label = BroadcastStyle.label("", 18, Color.WHITE, true)
	stack.add_child(loading_status_label)
	loading_tip_label = PadGlyphs.rich("", 18, Color("#cbd7e0"), BroadcastStyle.font(false), HORIZONTAL_ALIGNMENT_CENTER)
	loading_tip_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	loading_tip_label.custom_minimum_size = Vector2(LOADING_BAR_WIDTH, 48.0)
	stack.add_child(loading_tip_label)


func _on_button_focused(index: int) -> void:
	if index == MENU_PLAY or index == MENU_EVENTS:
		_refresh_selected_preview()
	else:
		_refresh_preview(0)


func _refresh_selected_preview() -> void:
	## Preview card of the event PLAY MATCH will load.
	var entry: Dictionary = EventShowcase.EVENTS[EventShowcase.index_of(selected_ruleset)]
	preview_logo.texture = load(str(ORG_LOGOS.get(str(entry["org"]), UFC_BJJ_LOGO_PATH))) as Texture2D
	preview_title.text = str(entry["title"])
	preview_summary.text = "%s  ·  %s" % [entry["format"], entry["scoring"]]


func _refresh_preview(event_index: int) -> void:
	var clamped: int = posmod(event_index, EVENT_LOGOS.size())
	preview_logo.texture = load(EVENT_LOGOS[clamped]) as Texture2D
	preview_title.text = EVENT_TITLES[clamped]
	preview_summary.text = EVENT_SUMMARIES[clamped]


func choose(index: int) -> GrapplingArena:
	match index:
		MENU_PLAY:
			pending_ruleset = selected_ruleset
			pending_defense = false
			_enter_phase(Phase.LOADING)
		MENU_CAREER:
			open_career()
		MENU_CREATE:
			open_create_a_fighter()
		MENU_EVENTS:
			open_event_showcase()
		MENU_QUIT:
			get_tree().quit()
	return null


func open_create_a_fighter() -> CreateAFighter:
	## The created fighter becomes the blue corner of every bout (CafProfile).
	get_viewport().gui_release_focus()
	main_menu_layer.visible = false
	create_a_fighter = CreateAFighter.new()
	create_a_fighter.name = "CreateAFighter"
	create_a_fighter.closed.connect(_on_create_a_fighter_closed)
	add_child(create_a_fighter)
	move_child(_transition_curtain, -1)
	return create_a_fighter


func open_event_showcase() -> EventShowcase:
	get_viewport().gui_release_focus()
	main_menu_layer.visible = false
	event_showcase = EventShowcase.new()
	event_showcase.name = "EventShowcase"
	event_showcase.world_format = maxi(0, EventShowcase.WORLD_FORMATS.find(selected_ruleset))
	event_showcase.adcc_final = selected_ruleset == BoutRules.ADCC_OPEN + BoutRules.ADCC_FINAL_SUFFIX
	event_showcase.picked.connect(_on_event_picked)
	event_showcase.closed.connect(_close_event_showcase)
	add_child(event_showcase)
	event_showcase.cards[EventShowcase.index_of(selected_ruleset)].grab_focus()
	move_child(_transition_curtain, -1)
	return event_showcase


func _close_event_showcase() -> void:
	if event_showcase != null:
		event_showcase.queue_free()
		event_showcase = null
	main_menu_layer.visible = true
	buttons[MENU_EVENTS].grab_focus()
	_refresh_selected_preview()


func _on_event_picked(ruleset: String) -> void:
	selected_ruleset = ruleset
	showcased_event = EventShowcase.index_of(ruleset)
	_close_event_showcase()
	choose(MENU_PLAY)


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


func _on_career_back() -> void:
	if career_entry != null:
		career_entry.queue_free()
		career_entry = null
	main_menu_layer.visible = true
	buttons[MENU_CAREER].grab_focus()


func _on_create_a_fighter_closed(_saved: bool) -> void:
	create_a_fighter = null
	_refresh_matchup()
	if phase == Phase.MAIN_MENU:
		main_menu_layer.visible = true
		buttons[MENU_CREATE].grab_focus()


static func blue_corner_label() -> String:
	var profile: CafProfile = CafProfile.load_saved()
	if profile == null or profile.display_name().is_empty():
		return DEFAULT_BLUE_LABEL
	return "%s (%s)" % [
		profile.display_name().to_upper(), COUNTRY_CODES.get(profile.country, profile.country.to_upper())
	]


func _refresh_matchup() -> void:
	var blue: String = blue_corner_label()
	if featured_label != null:
		featured_label.text = "FEATURED BOUT: %s  VS  %s" % [blue, RED_CORNER_LABEL]
	if loading_names_label != null:
		loading_names_label.text = "%s     VS     %s" % [RED_CORNER_LABEL, blue]


func launch_bout(selected_ruleset: String, defense_drill: bool) -> GrapplingArena:
	var packed: PackedScene = load(ARENA_SCENE_PATH) as PackedScene
	var arena: GrapplingArena = packed.instantiate() as GrapplingArena
	arena.ruleset = selected_ruleset
	arena.train_submission_defense = defense_drill
	arena.play_pre_fight_intro = true
	arena.caf_profile = CafProfile.load_saved()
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


static func _make_bar(text: String, width: float, accent: Color, glyphs: bool = false) -> BroadcastPanel:
	var bar: BroadcastPanel = BroadcastPanel.new()
	bar.stripe = accent
	bar.shade = (
		BroadcastStyle.RED_SHADE if accent == BroadcastStyle.RED else BroadcastStyle.BLUE_SHADE
	)
	bar.custom_minimum_size = Vector2(width, 52.0)
	bar.size = Vector2(width, 52.0)
	## Bars that mention a button draw its glyph (PadGlyphs); plain titles stay Labels.
	var label: Control
	if glyphs or PadGlyphs.has_token(text):
		var rich: RichTextLabel = PadGlyphs.rich(text, 22, Color.WHITE, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER)
		rich.fit_content = false
		label = rich
	else:
		label = BroadcastStyle.label(text, 22, Color.WHITE, true)
	label.size = bar.size
	bar.add_child(label)
	return bar


static func _card_box(min_size: Vector2, fill: Color) -> PanelContainer:
	var box: PanelContainer = PanelContainer.new()
	box.custom_minimum_size = min_size
	box.size = min_size
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = fill
	style.border_width_left = 6 if fill.a > 0 else 0
	style.border_color = BroadcastStyle.RED
	style.content_margin_left = 24.0
	style.content_margin_right = 24.0
	style.content_margin_top = 18.0
	style.content_margin_bottom = 18.0
	box.add_theme_stylebox_override("panel", style)
	return box


static func _texture_rect(path: String, min_size: Vector2) -> TextureRect:
	var rect: TextureRect = TextureRect.new()
	rect.texture = load(path) as Texture2D
	rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	rect.custom_minimum_size = min_size
	rect.size = min_size
	return rect
