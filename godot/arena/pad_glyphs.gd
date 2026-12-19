class_name PadGlyphs
extends RefCounted
## The one set of DualSense button glyphs every prompt uses (operator,
## 30/11/2026: standardise the PlayStation buttons). Glyphs are the project's
## own SVG drawings (tools/build_pad_glyphs.py, assets/ui/pad), never font
## characters: prompt text is written with the usual symbols and tokens and
## turned into inline images here.
## Tokens: ✕ ○ □ △, L1 R1 L2 R2, LS RS L3 R3, OPTIONS (START is shown as
## OPTIONS, the DualSense has no START), D-PAD, ▲▼ / ↕ (D-pad up / down),
## ◀▶ / ◀ ▶ (D-pad left / right), ▲ ▼ ◀ ▶ alone and an "X" after "+ " ("L1 + X").
## Prompts are always written with the DualSense tokens. With `style` on XBOX the same
## tokens draw the Xbox buttons (operator 17/12/2026: "coloque glyphs de xbox também,
## deixe no options ou reconheça qual joystick está no momento"): ✕ ○ □ △ become
## A B X Y, L1 R1 L2 R2 become LB RB LT RT. GamePreferences chooses the style.
## Example: PadGlyphs.rich("✕ SELECT    ○ BACK", 18, Color.WHITE)

const PLAYSTATION: String = "playstation"
const XBOX: String = "xbox"
## Keyboard alone, and keyboard with the mouse as the right hand (operator 19/12/2026).
## These two sets are not files: KeyGlyphs draws them from the keys in use.
const KEYBOARD: String = "keyboard"
const KEYBOARD_MOUSE: String = "keyboard_mouse"
## The same file names in every folder.
const DIRS: Dictionary = {
	PLAYSTATION: "res://assets/ui/pad/", XBOX: "res://assets/ui/pad_xbox/",
	KEYBOARD: "res://assets/ui/pad_keyboard/", KEYBOARD_MOUSE: "res://assets/ui/pad_keyboard_mouse/",
}
const TOKENS: Dictionary = {
	"✕": "cross", "○": "circle", "□": "square", "△": "triangle",
	"L1": "l1", "R1": "r1", "L2": "l2", "R2": "r2",
	"LS": "ls", "RS": "rs", "L3": "l3", "R3": "r3",
	"OPTIONS": "options", "START": "options",
	"D-PAD": "dpad", "▲▼": "dpad_ud", "↕": "dpad_ud", "◀▶": "dpad_lr", "◀ ▶": "dpad_lr", "▲": "dpad_up", "▼": "dpad_down", "◀": "dpad_left", "▶": "dpad_right", "X": "cross",
}
## Glyph height relative to the text's font size.
const SCALE: float = 1.3
const PATTERN: String = "◀ ?▶|[◀▶]|▲▼|[▲▼]|↕|[✕○□△]|\\bD-PAD\\b|\\b[LR][123S]\\b|\\bOPTIONS\\b|\\bSTART\\b|(?<=\\+ )X\\b"

static var style: String = PLAYSTATION
static var _regex: RegEx = null
static var _cache: Dictionary = {}


static func glyph_name(token: String) -> String:
	return str(TOKENS.get(token.strip_edges(), ""))


static func path(token: String) -> String:
	var name: String = glyph_name(token)
	return "" if name.is_empty() else str(DIRS[style]) + name + ".svg"


static func restyle(next: String, under: Node) -> void:
	## Switches the set and redraws what is already on screen under `under`: every glyph in
	## a RichTextLabel and every button icon. Example: PadGlyphs.restyle(PadGlyphs.XBOX, get_tree().root)
	if not DIRS.has(next) or next == style:
		return
	if next in [KEYBOARD, KEYBOARD_MOUSE] and not KeyGlyphs.built():
		KeyGlyphs.build()
	var before: String = DIRS[style]
	style = next
	_cache.clear()
	if under == null:
		return
	for node: Node in under.find_children("*", "RichTextLabel", true, false):
		var label: RichTextLabel = node as RichTextLabel
		if before in label.text:
			label.text = label.text.replace(before, str(DIRS[style]))
	for node: Node in under.find_children("*", "Button", true, false):
		var button: Button = node as Button
		if button.icon != null and button.icon.resource_path.begins_with(before):
			button.icon = load(button.icon.resource_path.replace(before, str(DIRS[style]))) as Texture2D


static func redraw(under: Node) -> void:
	## Lays the prompts out again after KeyGlyphs drew a key that changed (a keycap is as
	## wide as its word). Example: PadGlyphs.redraw(get_tree().root)
	for node: Node in under.find_children("*", "RichTextLabel", true, false):
		var label: RichTextLabel = node as RichTextLabel
		if str(DIRS[style]) in label.text:
			var shown: String = label.text
			label.text = ""
			label.text = shown


static func texture(token: String) -> Texture2D:
	var file: String = path(token)
	if file.is_empty():
		return null
	if not _cache.has(file):
		_cache[file] = load(file) as Texture2D if ResourceLoader.exists(file) else null
	return _cache[file]


static func height_for(font_size: int) -> int:
	return roundi(font_size * SCALE)


static func _pattern() -> RegEx:
	if _regex == null:
		_regex = RegEx.create_from_string(PATTERN)
	return _regex


static func bbcode(text: String, font_size: int) -> String:
	## Plain prompt text -> BBCode with each token as an inline glyph.
	## Example: bbcode("L1 / R1 TABS", 18) -> "[img height=23]res://…/l1.svg[/img] / …"
	var out: String = ""
	var cursor: int = 0
	var px: int = height_for(font_size)
	for match: RegExMatch in _pattern().search_all(text):
		out += _escape(text.substr(cursor, match.get_start() - cursor))
		var file: String = path(match.get_string())
		out += match.get_string() if file.is_empty() else "[img height=%d]%s[/img]" % [px, file]
		cursor = match.get_end()
	return out + _escape(text.substr(cursor))


static func _escape(plain: String) -> String:
	## Literal brackets ("[L1 + X] Armbar") must not open BBCode tags.
	return plain.replace("[", "[lb]")


static func has_token(text: String) -> bool:
	return _pattern().search(text) != null


static func rich(text: String, font_size: int, color: Color, font: Font = null, align: HorizontalAlignment = HORIZONTAL_ALIGNMENT_LEFT) -> RichTextLabel:
	## A one-line (or wrapping, if given a width) label that shows glyphs.
	var label: RichTextLabel = RichTextLabel.new()
	label.bbcode_enabled = true
	label.fit_content = true
	label.scroll_active = false
	label.autowrap_mode = TextServer.AUTOWRAP_OFF
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	label.focus_mode = Control.FOCUS_NONE
	label.horizontal_alignment = align
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	if font != null:
		label.add_theme_font_override("normal_font", font)
	label.add_theme_font_size_override("normal_font_size", font_size)
	label.add_theme_color_override("default_color", color)
	set_text(label, text)
	return label


static func set_text(label: RichTextLabel, text: String) -> void:
	label.set_meta(&"pad_source", text)
	label.text = bbcode(LocalText.message(text), label.get_theme_font_size("normal_font_size"))


static func decorate_button(button: Button, font_size: int = 24) -> void:
	## "✕  CONTINUE" -> the cross glyph as the button's icon and "CONTINUE" as text.
	var match: RegExMatch = _pattern().search(button.text)
	if match == null or match.get_start() != 0:
		return
	var icon: Texture2D = texture(match.get_string())
	if icon == null:
		return
	button.icon = icon
	button.text = button.text.substr(match.get_end()).strip_edges()
	button.add_theme_constant_override("icon_max_width", height_for(font_size))
	button.add_theme_constant_override("h_separation", 14)
	button.add_theme_color_override("icon_focus_color", Color.WHITE)
	button.add_theme_color_override("icon_disabled_color", Color(1, 1, 1, 0.45))
