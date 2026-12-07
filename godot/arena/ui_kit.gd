class_name UiKit
extends RefCounted
## Shared pieces of the redesigned screens (Hallmark, 07/12/2026; DESIGN.md):
## the typographic menu list, the DualSense prompt bar, the screen title and
## the photo backdrop with the desk scrim. Colours, faces and sizes come only
## from UiTokens.
## Example: var bar: Control = UiKit.prompt_bar([["✕", "Select"], ["○", "Back"]])

const ROW_HEIGHT: float = 64.0
const PROMPT_GAP: int = 40


static func menu_row(caption: String, width: float, size: int = UiTokens.LEAD) -> Button:
	## A menu entry: ink text on the bare desk at rest, the cream plate with
	## dark ink under the D-pad (UiFocus). Rows are separated by hairlines
	## drawn by menu_list, never by a box around each one.
	var button: Button = Button.new()
	button.text = LocalText.label(caption)
	button.custom_minimum_size = Vector2(width, ROW_HEIGHT)
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.focus_mode = Control.FOCUS_ALL
	button.add_theme_font_override("font", UiTokens.body_font(600))
	button.add_theme_font_size_override("font_size", size)
	UiFocus.style_list_button(button, Color.TRANSPARENT, UiTokens.INK, Color.TRANSPARENT, 0.0, UiTokens.SPACE_LG)
	return button


static func menu_list(captions: PackedStringArray, width: float) -> VBoxContainer:
	## Rows with a hairline between them; returns the column (buttons are the
	## children that are Buttons, in caption order).
	var column: VBoxContainer = VBoxContainer.new()
	column.add_theme_constant_override("separation", 0)
	column.mouse_filter = Control.MOUSE_FILTER_IGNORE
	for index: int in range(captions.size()):
		if index > 0:
			column.add_child(UiTokens.rule(width))
		column.add_child(menu_row(captions[index], width))
	return column


static func buttons_of(column: Container) -> Array[Button]:
	var found: Array[Button] = []
	for child: Node in column.get_children():
		if child is Button:
			found.append(child as Button)
	return found


static func prompt_text(pairs: Array) -> String:
	## [["✕", "Select"], ["○", "Back"]] -> "✕ Selecionar      ○ Voltar" (labels
	## localized one by one, glyph tokens kept for PadGlyphs).
	var parts: PackedStringArray = []
	for pair: Array in pairs:
		parts.append("%s %s" % [str(pair[0]), LocalText.label(str(pair[1]))])
	return "      ".join(parts)


static func prompt_bar(pairs: Array, size: int = UiTokens.BODY, align: HorizontalAlignment = HORIZONTAL_ALIGNMENT_LEFT) -> RichTextLabel:
	## The DualSense prompts at the foot of a screen: glyphs drawn, labels in
	## sentence case, no plate behind them.
	var label: RichTextLabel = PadGlyphs.rich("", size, UiTokens.INK_2, UiTokens.body_font(600), align)
	set_prompts(label, pairs)
	return label


static func set_prompts(label: RichTextLabel, pairs: Array) -> void:
	label.set_meta(&"pad_source", prompt_text(pairs))
	label.text = PadGlyphs.bbcode(prompt_text(pairs), label.get_theme_font_size("normal_font_size"))


static func screen_title(content: String, size: int = UiTokens.DISPLAY) -> Label:
	## The one display head of a screen: Barlow Condensed 700, ink, its own case.
	return UiTokens.head(LocalText.label(content), size, UiTokens.INK, 700)


static func backdrop(parent: Control, texture: Texture2D, cover_left: float = 0.62) -> Control:
	## Full-screen photograph under a desk scrim that is solid on the left
	## (where the menu reads) and clears toward the right (where the picture
	## carries the screen).
	var holder: Control = Control.new()
	holder.mouse_filter = Control.MOUSE_FILTER_IGNORE
	holder.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	parent.add_child(holder)
	var ground: ColorRect = ColorRect.new()
	ground.color = UiTokens.PAPER
	ground.mouse_filter = Control.MOUSE_FILTER_IGNORE
	ground.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	holder.add_child(ground)
	var picture: TextureRect = TextureRect.new()
	picture.texture = texture
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	picture.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	holder.add_child(picture)
	holder.add_child(scrim(cover_left))
	return holder


static func scrim(cover_left: float) -> TextureRect:
	## Desk colour from 94 % at the left edge to clear at `cover_left` of the width.
	## Solid enough behind the text column (half of `cover_left`), then it clears.
	var ramp: Gradient = Gradient.new()
	ramp.set_color(0, Color(UiTokens.PAPER, 0.94))
	ramp.set_color(1, Color(UiTokens.PAPER, 0.0))
	ramp.set_offset(1, clampf(cover_left, 0.05, 1.0))
	ramp.add_point(clampf(cover_left, 0.05, 1.0) * 0.5, Color(UiTokens.PAPER, 0.86))
	var texture: GradientTexture2D = GradientTexture2D.new()
	texture.gradient = ramp
	texture.width = 256
	texture.height = 4
	var shade: TextureRect = TextureRect.new()
	shade.texture = texture
	shade.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	shade.stretch_mode = TextureRect.STRETCH_SCALE
	shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	shade.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	return shade


static func bottom_scrim(parent: Control, top: float, strength: float = 0.92) -> TextureRect:
	## Desk colour rising from clear at `top` to `strength` at the bottom edge,
	## so text set on the lower part of a photograph keeps its contrast.
	var ramp: Gradient = Gradient.new()
	ramp.set_color(0, Color(UiTokens.PAPER, 0.0))
	ramp.set_color(1, Color(UiTokens.PAPER, strength))
	ramp.add_point(0.45, Color(UiTokens.PAPER, strength * 0.85))
	var texture: GradientTexture2D = GradientTexture2D.new()
	texture.gradient = ramp
	texture.fill_from = Vector2(0.5, 0.0)
	texture.fill_to = Vector2(0.5, 1.0)
	texture.width = 4
	texture.height = 128
	var shade: TextureRect = TextureRect.new()
	shade.texture = texture
	shade.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	shade.stretch_mode = TextureRect.STRETCH_SCALE
	shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	shade.position = Vector2(0.0, top)
	shade.size = Vector2(1920.0, 1080.0 - top)
	parent.add_child(shade)
	return shade


static func fade_in(item: CanvasItem, progress: float) -> void:
	## Opacity-only entrance (Hallmark Floor 2); instant under Reduce motion.
	item.modulate.a = 1.0 if UiTokens.reduce_motion() else smoothstep(0.0, 1.0, clampf(progress, 0.0, 1.0))
