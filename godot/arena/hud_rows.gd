class_name HudRows
extends RefCounted
## Building blocks shared by the Learn to Play card, its lesson browser and the
## pause menu's Moves sheet (operator 05/12/2026: "make it look more UX and UI
## friendly, now it looks like an html list"). An input is a dark chip with the
## drawn DualSense glyphs in a fixed column, the text sits beside it; tabs and
## rows follow UiFocus (solid cyan with dark text is the one under the D-pad).
## Example: box.add_child(HudRows.command("L1 + R3", "Kimura", 360.0))

const CHIP_FILL: Color = Color(1.0, 1.0, 1.0, 0.09)
const ROW_FILL: Color = Color(1.0, 1.0, 1.0, 0.04)
const MUTED: Color = Color(0.70, 0.73, 0.80)
const TEXT: Color = Color(0.92, 0.93, 0.95)
const DONE: Color = Color(0.45, 0.90, 0.55)
const CHIP_PX: float = 150.0
const FONT_PX: int = 18


static func box(fill: Color, radius: int = 6, pad_x: float = 10.0, pad_y: float = 4.0) -> StyleBoxFlat:
	## Rounded flat box: chips, rows and tabs.
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = fill
	style.set_corner_radius_all(radius)
	style.content_margin_left = pad_x
	style.content_margin_right = pad_x
	style.content_margin_top = pad_y
	style.content_margin_bottom = pad_y
	return style


static func chip(input: String, font_px: int = FONT_PX, width: float = CHIP_PX) -> PanelContainer:
	## "L1 + R3" drawn as glyphs inside a dark pill of a fixed width.
	var pill: PanelContainer = PanelContainer.new()
	pill.mouse_filter = Control.MOUSE_FILTER_IGNORE
	pill.custom_minimum_size.x = width
	pill.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	pill.add_theme_stylebox_override("panel", box(CHIP_FILL))
	pill.add_child(PadGlyphs.rich(input, font_px, Color.WHITE, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_CENTER))
	return pill


static func text(value: String, font_px: int, color: Color, bold: bool = false) -> Label:
	## Left-aligned, wrapping label in the broadcast font.
	var label: Label = BroadcastStyle.label(LocalText.message(value), font_px, color, bold)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	return label


static func command(input: String, what: String, width: float, font_px: int = FONT_PX, color: Color = TEXT) -> HBoxContainer:
	## One "[chip]  what the body does" row.
	var row: HBoxContainer = HBoxContainer.new()
	row.mouse_filter = Control.MOUSE_FILTER_IGNORE
	row.custom_minimum_size.x = width
	row.add_theme_constant_override("separation", 12)
	row.add_child(chip(input, font_px))
	row.add_child(text(what, font_px, color))
	return row


static func caption(value: String, color: Color = MUTED, font_px: int = 14) -> Label:
	## Small upper-case section caption ("OR", "ALSO", a category name).
	var label: Label = text(value.to_upper(), font_px, color, true)
	label.autowrap_mode = TextServer.AUTOWRAP_OFF
	return label


static func tabs(titles: PackedStringArray, current: int, font_px: int = 16) -> HBoxContainer:
	## Category strip: the current tab is solid cyan, the others are dim pills.
	var strip: HBoxContainer = HBoxContainer.new()
	strip.mouse_filter = Control.MOUSE_FILTER_IGNORE
	strip.add_theme_constant_override("separation", 6)
	for index: int in range(titles.size()):
		strip.add_child(tab(titles[index], index == current, font_px))
	return strip


static func tab(title: String, selected: bool, font_px: int = 16) -> PanelContainer:
	var pill: PanelContainer = PanelContainer.new()
	pill.mouse_filter = Control.MOUSE_FILTER_IGNORE
	pill.add_theme_stylebox_override("panel", box(UiFocus.COLOR if selected else CHIP_FILL, 6, 10.0, 3.0))
	var color: Color = UiFocus.TEXT if selected else MUTED
	var label: Label = BroadcastStyle.label(LocalText.label(title), font_px, color, true)
	pill.add_child(label)
	return pill


static func list_row(title: String, detail: String, selected: bool, done: bool, width: float) -> PanelContainer:
	## Lesson row: check badge, title, and a muted detail on the right.
	var row: PanelContainer = PanelContainer.new()
	row.mouse_filter = Control.MOUSE_FILTER_IGNORE
	row.custom_minimum_size.x = width
	row.add_theme_stylebox_override("panel", box(UiFocus.COLOR if selected else ROW_FILL, 6, 12.0, 6.0))
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", 10)
	row.add_child(line)
	var ink: Color = UiFocus.TEXT if selected else Color.WHITE
	var mark: Color = UiFocus.TEXT if selected else (DONE if done else MUTED)
	var badge: Label = BroadcastStyle.label("✓" if done else "•", 18, mark, true)
	badge.custom_minimum_size.x = 16.0  # titles line up whatever the mark
	line.add_child(badge)
	line.add_child(text(title, 18, ink, true))
	var side: Label = BroadcastStyle.label(LocalText.message(detail), 14, UiFocus.TEXT if selected else MUTED)
	line.add_child(side)
	return row


static func hints(pairs: Array, font_px: int = 17) -> HBoxContainer:
	## Footer of [input, action] pairs: "◀ ▶ Lesson   ▼ Lessons".
	var strip: HBoxContainer = HBoxContainer.new()
	strip.mouse_filter = Control.MOUSE_FILTER_IGNORE
	strip.add_theme_constant_override("separation", 14)
	for pair: Array in pairs:
		var item: HBoxContainer = HBoxContainer.new()
		item.add_theme_constant_override("separation", 5)
		var glyph: RichTextLabel = PadGlyphs.rich(str(pair[0]), font_px, Color.WHITE, BroadcastStyle.font(true))
		glyph.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED  # "OPTIONS" is a glyph, not a word
		item.add_child(glyph)
		var caption: Label = BroadcastStyle.label(LocalText.label(str(pair[1])), font_px, MUTED)
		caption.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
		item.add_child(caption)
		strip.add_child(item)
	return strip


static func clear(container: Node) -> void:
	for child: Node in container.get_children():
		container.remove_child(child)
		child.queue_free()
