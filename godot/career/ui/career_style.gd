class_name CareerStyle
extends RefCounted
## Career mode design tokens (operator spec "composicao de telas e UI", 29/11/2026):
## 1920x1080 base, 48 px side / 32 px top-bottom safe margins, Barlow Semi
## Condensed (BroadcastStyle fonts), graphite canvas #0E1116, panels #181D26
## at 92% with a #2A3241 border and slanted headers, focus red #D92332,
## institutional blue #1E62D0, green gains, amber fatigue, alert red debt /
## injury / CREONTE. What the D-pad focuses follows UiFocus (cyan), like
## every other menu.
## Example: CareerStyle.label("HUB", 22, CareerStyle.TEXT, true)

# Roles mapped onto the one system (UiTokens, Hallmark redesign 07/12/2026);
# FOCUS no longer means red: headers are ink, red belongs to the red corner.
const CANVAS: Color = UiTokens.PAPER
const PANEL: Color = Color(UiTokens.PAPER_2, 0.96)
const PANEL_SOLID: Color = UiTokens.PAPER_2
const BORDER: Color = UiTokens.RULE
const FOCUS: Color = UiTokens.INK_2
const BLUE: Color = UiTokens.CORNER_BLUE
const GREEN: Color = UiTokens.SUCCESS
const AMBER: Color = UiTokens.WARNING
const ALERT: Color = UiTokens.ERROR
const GOLD: Color = UiTokens.WARNING
const TEXT: Color = UiTokens.INK
const MUTED: Color = UiTokens.MUTED
const DIM: Color = UiTokens.MUTED
const MARGIN_X: float = 48.0
const MARGIN_Y: float = 32.0
const WIDTH: float = 1920.0
const HEIGHT: float = 1080.0
const SMALLEST_PX: int = 18
const BODY_SCALE: float = 1.14
const TITLE_FROM_PX: int = 24


static func readable(size: int) -> int:
	## Small type grows for a TV across the room (operator 29/11/2026: "ajuste
	## fontes"): nothing under SMALLEST_PX, body sizes 14 % larger, titles kept.
	if size >= TITLE_FROM_PX:
		return size
	return maxi(SMALLEST_PX, roundi(size * BODY_SCALE))


static func label(text: String, size: int, color: Color = TEXT, bold: bool = false) -> Label:
	## Body face (Inter) for labels, the display face when `bold`.
	var px: int = readable(size)
	var result: Label = UiTokens.head(LocalText.label(text), px, color) if bold else UiTokens.text(LocalText.label(text), px, color)
	result.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	result.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	return result


static func wrap(text: String, size: int, color: Color, width: float) -> Label:
	var result: Label = label(text, size, color)
	result.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	result.custom_minimum_size = Vector2(width, 0.0)
	result.vertical_alignment = VERTICAL_ALIGNMENT_TOP
	return result


static func box_style(fill: Color, border: Color = BORDER, width: int = 1) -> StyleBoxFlat:
	var style: StyleBoxFlat = UiTokens.box(fill, border, width)
	style.content_margin_left = UiTokens.SPACE_LG
	style.content_margin_right = UiTokens.SPACE_LG
	style.content_margin_top = UiTokens.SPACE_MD
	style.content_margin_bottom = UiTokens.SPACE_MD
	return style


static func panel(min_size: Vector2 = Vector2.ZERO, fill: Color = PANEL) -> PanelContainer:
	var box: PanelContainer = PanelContainer.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	box.custom_minimum_size = min_size
	box.add_theme_stylebox_override("panel", box_style(fill))
	return box


static func header(text: String, accent: Color = FOCUS, width: float = 0.0) -> BroadcastPanel:
	## Section header: a flat desk bar, the title in ink (the accent
	## argument is kept for callers; the desk has no coloured stripes).
	var bar: BroadcastPanel = BroadcastPanel.new()
	bar.square = true
	bar.fill = UiTokens.PAPER_2
	bar.stripe = Color.TRANSPARENT
	bar.custom_minimum_size = Vector2(width, 42.0)
	var caption: Label = label(text, 19, TEXT, true)
	caption.position = Vector2(24.0, 0.0)
	caption.size = Vector2(maxf(width, 200.0) - 30.0, 42.0)
	caption.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	caption.offset_left = 24.0
	bar.add_child(caption)
	return bar


static func card_button(min_size: Vector2) -> Button:
	## Focusable card: graphite at rest, thick cyan frame + cyan wash when the
	## D-pad lands (UiFocus, the one focus language of every menu).
	var button: Button = Button.new()
	button.custom_minimum_size = min_size
	button.focus_mode = Control.FOCUS_ALL
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.clip_contents = true
	var rest: StyleBoxFlat = box_style(PANEL_SOLID)
	var focused: StyleBoxFlat = box_style(Color(UiFocus.COLOR, 0.18), UiFocus.COLOR, UiFocus.BORDER)
	for state: String in ["normal", "disabled", "hover"]:
		button.add_theme_stylebox_override(state, rest)
	for state: String in ["pressed", "hover_pressed"]:
		button.add_theme_stylebox_override(state, focused)
	CareerFifa.focus_frame(button, Color(UiFocus.COLOR, 0.18))
	button.add_theme_font_override("font", UiTokens.body_font(600))
	button.add_theme_font_size_override("font_size", readable(20))
	return button


static func action_button(text: String, accent: Color = FOCUS, width: float = 320.0) -> Button:
	## Solid slanted call to action ("△ ADVANCE WEEK", "✕ REGISTER").
	var button: Button = Button.new()
	button.text = LocalText.label(text)
	button.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	button.custom_minimum_size = Vector2(width, 56.0)
	button.add_theme_font_override("font", UiTokens.body_font(600))
	button.add_theme_font_size_override("font_size", UiTokens.BODY)
	UiFocus.style_list_button(button, UiTokens.PAPER_3, TEXT, UiTokens.RULE)
	PadGlyphs.decorate_button(button, 24)
	return button


static func ignore_mouse(root: Control) -> void:
	## Children of a card never steal focus or clicks from the card.
	for child: Node in root.get_children():
		if child is Control:
			(child as Control).mouse_filter = Control.MOUSE_FILTER_IGNORE
			(child as Control).focus_mode = Control.FOCUS_NONE
			ignore_mouse(child as Control)


static var _textures: Dictionary = {}


static func cached_texture(path: String) -> Texture2D:
	## Logos stay cached: screens rebuild on every refresh and a freed texture
	## was read again from disk (slow over the WSL share on Windows).
	if path.is_empty():
		return null
	if not _textures.has(path):
		_textures[path] = load(path) as Texture2D if ResourceLoader.exists(path) else null
	return _textures[path]


static func logo(path: String, size: Vector2) -> Control:
	## Operator logo; dark marks get a light plate (CareerCatalog.DARK_LOGOS).
	var rect: TextureRect = TextureRect.new()
	rect.texture = cached_texture(path)
	rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	rect.custom_minimum_size = size
	rect.mouse_filter = Control.MOUSE_FILTER_IGNORE
	if not CareerCatalog.is_dark_logo(path):
		return rect
	var plate: PanelContainer = PanelContainer.new()
	var style: StyleBoxFlat = box_style(UiTokens.LOGO_PLATE, UiTokens.LOGO_PLATE, 0)
	style.set_corner_radius_all(UiTokens.LOGO_PLATE_RADIUS)
	style.content_margin_left = 6.0
	style.content_margin_right = 6.0
	style.content_margin_top = 3.0
	style.content_margin_bottom = 3.0
	plate.add_theme_stylebox_override("panel", style)
	plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
	plate.size_flags_vertical = Control.SIZE_SHRINK_CENTER  # a plate, not a column
	rect.custom_minimum_size = size - Vector2(12.0, 6.0)
	plate.add_child(rect)
	return plate


static func gym_mark(gym_id: String, size: float) -> Control:
	var path: String = CareerCatalog.gym_logo(gym_id)
	if not path.is_empty():
		return logo(path, Vector2(size, size))
	var gym: Dictionary = CareerCatalog.gym(gym_id)
	return CareerBadge.crest(gym_id, str(gym.get("abbr", "?")), gym.get("color", BLUE), size)


static func sponsor_mark(sponsor_id: String, size: Vector2) -> Control:
	## The sponsor's logo (with a light plate for dark marks), or a shield fallback.
	var path: String = CareerCatalog.sponsor_logo(sponsor_id)
	if not path.is_empty():
		return logo(path, size)
	var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
	var side: float = minf(size.x, size.y)
	return CareerBadge.crest("sponsor_" + sponsor_id, str(entry.get("abbr", "?")), entry.get("color", BLUE), side)


static func sender_mark(sender_id: String, size: Vector2, state: CareerState = null) -> Control:
	## Who writes a message (CareerCatalog.sender): its logo, the face of a roster
	## athlete, or the initials of any other person on a crest.
	## Example: sender_mark("kingz", Vector2(64, 64))
	var who: Dictionary = CareerCatalog.sender(sender_id)
	if not str(who["logo"]).is_empty():
		return logo(str(who["logo"]), size)
	var athlete: Dictionary = AthleteFace.athlete_named(str(who["name"]), state)
	if not athlete.is_empty():
		var side: float = minf(size.x, size.y)
		return AthleteFace.create(athlete, Vector2(side, side))
	var words: PackedStringArray = str(who["name"]).split(" ", false)
	var initials: String = (words[0].left(1) + words[-1].left(1)).to_upper() if not words.is_empty() else "?"
	return CareerBadge.crest("sender_" + sender_id, initials, DIM, minf(size.x, size.y))


static func org_mark(org: String, size: Vector2, on_light: bool = false) -> Control:
	## `on_light`: the variant made for light plates when the org has one.
	var entry: Dictionary = CareerCatalog.ORGS.get(org, {})
	if entry.is_empty():
		return CareerBadge.tag(org, DIM, size)
	return logo(str(entry.get("logo_light", entry["logo"]) if on_light else entry["logo"]), size)


static func event_mark(event: CareerCalendar.CareerEvent, size: Vector2) -> Control:
	## The event's own banner (IBJJF artwork from the operator) or, without
	## one, the organization's logo.
	var art: String = CareerCalendar.art_path(event)
	if art.is_empty():
		return org_mark(event.org, size)
	return logo(art, size)


static func money(amount: int) -> String:
	var digits: String = str(absi(amount))
	var grouped: String = ""
	while digits.length() > 3:
		grouped = "," + digits.right(3) + grouped
		digits = digits.left(digits.length() - 3)
	## Mat Coins (operator 16/12/2026). Example: money(1250) -> "1,250 MC".
	return ("-" if amount < 0 else "") + digits + grouped + " MC"


static func signed(amount: int, suffix: String = "") -> String:
	return ("+" if amount > 0 else "") + str(amount) + suffix


static func hbox(separation: int = 12) -> HBoxContainer:
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", separation)
	row.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return row


static func vbox(separation: int = 10) -> VBoxContainer:
	var column: VBoxContainer = VBoxContainer.new()
	column.add_theme_constant_override("separation", separation)
	column.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return column
