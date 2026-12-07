extends RefCounted
## Capture resolved UI after Godot has run its scripts and laid out controls.
## Viewport coordinates include the canvas transform; custom draw is labelled.

static func capture(surface: Node, id: String) -> Dictionary:
	var viewport: Viewport = surface.get_viewport()
	var rect: Rect2 = viewport.get_visible_rect()
	var items: Array[Dictionary] = []
	_visit(surface, items, rect, WHITE, "", 0)
	items.sort_custom(func(a: Dictionary, b: Dictionary) -> bool:
		if a["layer"] != b["layer"]:
			return int(a["layer"]) < int(b["layer"])
		if a["z"] != b["z"]:
			return int(a["z"]) < int(b["z"])
		return int(a["order"]) < int(b["order"]))
	return {"schema": 1, "id": id, "viewport": _box(rect), "nodes": items}


const WHITE: Color = Color.WHITE


static func _visit(node: Node, items: Array[Dictionary], clip: Rect2, tint: Color, source: String, layer: int) -> void:
	if node is Window or (node is CanvasItem and not node.is_visible_in_tree()):
		return
	if node is CanvasLayer:
		if not node.visible:
			return
		layer = node.layer
	var script: Script = node.get_script() as Script
	if script != null and not script.resource_path.is_empty():
		source = script.resource_path
	if node is CanvasItem:
		tint *= node.modulate
	if tint.a < 0.01:
		return
	if node is Control:
		var bounds: Rect2 = node.get_global_transform_with_canvas() * Rect2(Vector2.ZERO, node.size)
		if bounds.has_area():
			_control(node, items, bounds, clip, tint * node.self_modulate, source, layer)
			if node.clip_contents:
				clip = clip.intersection(bounds)
	for child: Node in node.get_children():
		_visit(child, items, clip, tint, source, layer)


static func _control(
	control: Control, items: Array[Dictionary], bounds: Rect2, clip: Rect2, tint: Color, source: String, layer: int
) -> void:
	var item: Dictionary = {
		"kind": control.get_class(), "path": str(control.get_path()), "source": source,
		"rect": _box(bounds), "clip": _box(clip), "layer": layer, "z": control.z_index, "order": items.size(),
	}
	var script: Script = control.get_script() as Script
	if script != null and _draws(script):
		item["custom_draw"] = true
	_style(control, item, tint)
	_text(control, item, tint)
	if control is TextureRect and control.texture != null:
		var resource: String = control.texture.resource_path
		if resource.begins_with("res://") and "::" not in resource:
			item["image"] = resource
			item["object_fit"] = _object_fit(control.stretch_mode)
		else:
			item["custom_draw"] = true
	if control is SubViewportContainer:
		item["custom_draw"] = true
	if item.has("text") or item.has("fill") or item.has("image") or item.has("custom_draw") or item.has("focus"):
		items.append(item)


static func _draws(script: Script) -> bool:
	while script != null:
		if "\nfunc _draw(" in script.source_code:
			return true
		script = script.get_base_script()
	return false


static func _object_fit(mode: int) -> String:
	match mode:
		TextureRect.STRETCH_KEEP_ASPECT, TextureRect.STRETCH_KEEP_ASPECT_CENTERED:
			return "contain"
		TextureRect.STRETCH_KEEP_ASPECT_COVERED:
			return "cover"
		TextureRect.STRETCH_KEEP, TextureRect.STRETCH_KEEP_CENTERED, TextureRect.STRETCH_TILE:
			return "none"
	return "fill"


static func _style(control: Control, item: Dictionary, tint: Color) -> void:
	if control is ColorRect:
		item["fill"] = (control.color * tint).to_html()
	if control is BroadcastPanel:
		item["fill"] = (control.fill * tint).to_html()
	if control is CareerHeader.SlantPlate:
		item["fill"] = (control.fill * tint).to_html()
	var style_name: String = ""
	if control is Panel or control is PanelContainer:
		style_name = "panel"
	elif control is Button or control is LineEdit:
		style_name = "focus" if control.has_focus() else "normal"
	elif control is ProgressBar:
		style_name = "background"
	if not style_name.is_empty():
		var style: StyleBoxFlat = control.get_theme_stylebox(style_name) as StyleBoxFlat
		if style != null:
			item["fill"] = (style.bg_color * tint).to_html()
			var border: int = style.get_border_width_min()
			if border > 0:
				item["border"] = [border, (style.border_color * tint).to_html()]
	if control.focus_mode != Control.FOCUS_NONE:
		item["focus"] = _focus(control)


static func _focus(control: Control) -> Dictionary:
	var result: Dictionary = {
		"active": control.has_focus(),
		"disabled": control is BaseButton and control.disabled,
	}
	for side: Side in [SIDE_LEFT, SIDE_TOP, SIDE_RIGHT, SIDE_BOTTOM]:
		var path: NodePath = control.get_focus_neighbor(side)
		var target: Node = control.get_node_or_null(path) if not path.is_empty() else control.find_valid_focus_neighbor(side)
		if target != null and target.is_visible_in_tree():
			result[["left", "up", "right", "down"][side]] = str(target.get_path())
	return result


static func _text(control: Control, item: Dictionary, tint: Color) -> void:
	var content: String = ""
	var font_name: StringName = &"font"
	var size_name: StringName = &"font_size"
	var color_name: StringName = &"font_color"
	if control is RichTextLabel:
		content = control.get_parsed_text()
		font_name = &"normal_font"
		size_name = &"normal_font_size"
		color_name = &"default_color"
	elif control is Label or control is Button or control is LineEdit:
		content = control.tr(control.text) if control.is_auto_translating() else control.text
		if control is Label and control.uppercase:
			content = content.to_upper()
	if content.strip_edges().is_empty():
		return
	var font: Font = control.get_theme_font(font_name)
	var size: int = control.get_theme_font_size(size_name)
	item["text"] = content
	if control is Button:
		if control.disabled:
			color_name = &"font_disabled_color"
		elif control.has_focus():
			color_name = &"font_focus_color"
	item["color"] = (control.get_theme_color(color_name) * tint).to_html()
	item["font_size"] = size
	item["line_height"] = font.get_height(size) + control.get_theme_constant("line_spacing")
	item["font"] = font.resource_path if font.resource_path.begins_with("res://") else ""
	item["text_align"] = _horizontal(control)
	item["vertical_align"] = ["top", "center", "bottom", "center"][control.vertical_alignment] if control is Label else ("center" if control is Button else "top")
	item["wrap"] = control.autowrap_mode != TextServer.AUTOWRAP_OFF if control is Label or control is RichTextLabel else false
	item["trim"] = control.text_overrun_behavior != TextServer.OVERRUN_NO_TRIMMING if control is Label or control is Button else false
	var text_size: Vector2 = _text_size(control, content, font, size, item["wrap"])
	item["text_size"] = [text_size.x, text_size.y]


static func _horizontal(control: Control) -> String:
	var align: int = HORIZONTAL_ALIGNMENT_LEFT
	if control is Label:
		align = control.horizontal_alignment
	elif control is Button or control is LineEdit:
		align = control.alignment
	return ["left", "center", "right", "justify", "left"][align]


static func _text_size(control: Control, content: String, font: Font, size: int, wrap: bool) -> Vector2:
	if control is RichTextLabel:
		return Vector2(control.get_content_width(), control.get_content_height())
	if wrap:
		return font.get_multiline_string_size(content, HORIZONTAL_ALIGNMENT_LEFT, control.size.x, size)
	return font.get_multiline_string_size(content, HORIZONTAL_ALIGNMENT_LEFT, -1, size)


static func _box(rect: Rect2) -> Array[float]:
	return [rect.position.x, rect.position.y, rect.size.x, rect.size.y]
