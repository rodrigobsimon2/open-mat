class_name CafBuildView
extends Control
## NEW CAREER · FIGHTER BUILD, laid out after the operator's NBA 2K archetype
## reference (30/11/2026: "assim ó, adapte ... trazendo pro nosso estilo de game
## e hud"): the style name large with the previous / next styles beside it, the
## 13 ratings as segmented columns (CafRatingColumns), then BODY (composition
## pad, CafBodyPad), GAME PLAN (how the style fights and the traits natural to
## it, bought cheaper in the career: FighterTraits; operator 01/12/2026 took the
## trait choice out of the build) and CONTINUE. The
## fighter stands on the left with his name, division and OVERALL. Broadcast
## look: dark panels with a red top stripe, Barlow, cyan focus (UiFocus).
## No record and no skill points here: a new career starts from the build.
## Example: view.refresh(profile, "body")

const LEFT: float = 620.0
const WIDTH: float = 1240.0
const PANEL_FILL: Color = Color(0.03, 0.03, 0.045, 0.80)
const TRAIT_ICON_PX: float = 64.0
const SECTIONS: PackedStringArray = ["style", "body", "continue"]

var style_name: Label
var prev_style: Label
var next_style: Label
var prev_box: PanelContainer
var next_box: PanelContainer
var columns: CafRatingColumns
var body_pad: CafBodyPad
var weight_label: Label
var division_label: Label
var height_label: Label
var plan_text: Label
var natural_row: HBoxContainer
var fighter_name: Label
var fighter_division: Label
var overall_label: Label
var flag_rect: TextureRect
var panels: Dictionary = {}


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	_build_title()
	_build_legend()
	columns = CafRatingColumns.new()
	columns.position = Vector2(LEFT, 300.0)
	columns.size = Vector2(WIDTH, 440.0)
	add_child(columns)
	_build_body()
	_build_plan()
	_build_continue()
	_build_fighter()


static func _label(text: String, font_size: int, color: Color, align: HorizontalAlignment = HORIZONTAL_ALIGNMENT_LEFT) -> Label:
	var label: Label = BroadcastStyle.label(text, font_size, color, true)
	label.horizontal_alignment = align
	return label


static func _panel_style(focused: bool, skew: float = 0.0) -> StyleBoxFlat:
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = PANEL_FILL
	style.skew = Vector2(skew, 0.0)
	style.border_width_top = 4
	style.border_color = BroadcastStyle.RED
	if focused:
		style.border_color = UiFocus.COLOR
		style.set_border_width_all(UiFocus.BORDER)
	style.set_content_margin_all(16.0)
	return style


func _section(row: String, rect: Rect2, title: String) -> VBoxContainer:
	var panel: PanelContainer = PanelContainer.new()
	panel.position = rect.position
	panel.custom_minimum_size = rect.size
	panel.size = rect.size
	panel.add_theme_stylebox_override("panel", _panel_style(false))
	add_child(panel)
	panels[row] = panel
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 8)
	panel.add_child(stack)
	if not title.is_empty():
		stack.add_child(_label(title, 22, BroadcastStyle.RED))
	return stack


func _build_title() -> void:
	var caption: Label = _label("CHOOSE YOUR STYLE", 22, BroadcastStyle.RED, HORIZONTAL_ALIGNMENT_CENTER)
	caption.position = Vector2(LEFT, 92.0)
	caption.size = Vector2(WIDTH, 30.0)
	add_child(caption)
	style_name = _label("", 84, Color.WHITE, HORIZONTAL_ALIGNMENT_CENTER)
	style_name.position = Vector2(LEFT + 300.0, 116.0)
	style_name.size = Vector2(WIDTH - 600.0, 100.0)
	add_child(style_name)
	var underline: ColorRect = ColorRect.new()
	underline.color = BroadcastStyle.RED
	underline.position = Vector2(LEFT + 360.0, 220.0)
	underline.size = Vector2(WIDTH - 720.0, 4.0)
	add_child(underline)
	prev_box = _style_box(Vector2(LEFT, 142.0))
	prev_style = prev_box.get_child(0) as Label
	next_box = _style_box(Vector2(LEFT + WIDTH - 280.0, 142.0))
	next_style = next_box.get_child(0) as Label


func _style_box(at: Vector2) -> PanelContainer:
	var box: PanelContainer = PanelContainer.new()
	box.position = at
	box.custom_minimum_size = Vector2(280.0, 50.0)
	add_child(box)
	var label: Label = _label("", 22, Color.WHITE, HORIZONTAL_ALIGNMENT_CENTER)
	label.clip_text = true
	box.add_child(label)
	return box


func _build_legend() -> void:
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", 26)
	row.alignment = BoxContainer.ALIGNMENT_CENTER
	row.position = Vector2(LEFT, 244.0)
	row.size = Vector2(WIDTH, 30.0)
	add_child(row)
	for entry: Array in [
		[CafRatingColumns.LEVEL, "STARTING LEVEL"], [CafRatingColumns.GAIN, "BODY GAIN"],
		[CafRatingColumns.LOSS, "BODY LOSS"], [CafRatingColumns.ROOM, "ROOM TO CAP"],
		[Color.WHITE, "CAP"],
	]:
		var item: HBoxContainer = HBoxContainer.new()
		item.add_theme_constant_override("separation", 8)
		var swatch: ColorRect = ColorRect.new()
		swatch.color = entry[0]
		swatch.custom_minimum_size = Vector2(26.0, 4.0 if entry[1] == "CAP" else 12.0)
		swatch.size_flags_vertical = Control.SIZE_SHRINK_CENTER
		item.add_child(swatch)
		item.add_child(_label(entry[1], 16, Color(0.80, 0.82, 0.86)))
		row.add_child(item)


func _build_body() -> void:
	var stack: VBoxContainer = _section("body", Rect2(LEFT, 760.0, 460.0, 214.0), "BODY")
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", 18)
	stack.add_child(line)
	var pad_column: VBoxContainer = VBoxContainer.new()
	pad_column.add_theme_constant_override("separation", 2)
	line.add_child(pad_column)
	body_pad = CafBodyPad.new()
	body_pad.custom_minimum_size = Vector2(220.0, 118.0)
	pad_column.add_child(body_pad)
	var axes: HBoxContainer = HBoxContainer.new()
	pad_column.add_child(axes)
	var x_axis: Label = _label("WEIGHT ▶", 14, Color(0.70, 0.72, 0.78))
	x_axis.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	axes.add_child(x_axis)
	axes.add_child(_label("▲ HEIGHT", 14, Color(0.70, 0.72, 0.78), HORIZONTAL_ALIGNMENT_RIGHT))
	var readout: VBoxContainer = VBoxContainer.new()
	readout.add_theme_constant_override("separation", 0)
	line.add_child(readout)
	weight_label = _label("", 30, Color.WHITE)
	readout.add_child(weight_label)
	division_label = _label("", 18, CafRatingColumns.LEVEL)
	readout.add_child(division_label)
	height_label = _label("", 30, Color.WHITE)
	readout.add_child(height_label)


func _build_plan() -> void:
	var stack: VBoxContainer = _section("plan", Rect2(LEFT + 480.0, 760.0, 580.0, 214.0), "GAME PLAN")
	stack.add_theme_constant_override("separation", 6)
	plan_text = _label("", 16, Color.WHITE)
	plan_text.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	plan_text.custom_minimum_size.x = 540.0
	stack.add_child(plan_text)
	stack.add_child(_label("NATURAL TRAITS  ·  1/3 OFF IN THE CAREER", 14, Color(0.70, 0.72, 0.78)))
	natural_row = HBoxContainer.new()
	natural_row.add_theme_constant_override("separation", 10)
	stack.add_child(natural_row)


func _show_naturals(archetype_id: String) -> void:
	for child: Node in natural_row.get_children():
		natural_row.remove_child(child)
		child.queue_free()
	for id: String in FighterTraits.naturals(archetype_id):
		var item: VBoxContainer = VBoxContainer.new()
		item.add_theme_constant_override("separation", 0)
		item.custom_minimum_size = Vector2(100.0, 0.0)
		var picture: TextureRect = TextureRect.new()
		picture.texture = CareerIcons.texture(FighterTraits.icon(id), TRAIT_ICON_PX * 0.75)
		picture.custom_minimum_size = Vector2(TRAIT_ICON_PX, TRAIT_ICON_PX) * 0.75
		picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
		picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
		item.add_child(picture)
		var name_label: Label = _label(FighterTraits.display_name(id), 12, Color.WHITE, HORIZONTAL_ALIGNMENT_CENTER)
		name_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		name_label.custom_minimum_size.x = 100.0
		item.add_child(name_label)
		natural_row.add_child(item)


func _build_continue() -> void:
	var stack: VBoxContainer = _section("continue", Rect2(LEFT + 1080.0, 760.0, 160.0, 214.0), "")
	stack.alignment = BoxContainer.ALIGNMENT_CENTER
	stack.size_flags_vertical = Control.SIZE_EXPAND_FILL
	stack.add_child(_label("CONTINUE", 26, Color.WHITE, HORIZONTAL_ALIGNMENT_CENTER))
	stack.add_child(_label("ORIGIN GYM", 15, Color(0.70, 0.72, 0.78), HORIZONTAL_ALIGNMENT_CENTER))


func _build_fighter() -> void:
	var backing: PanelContainer = PanelContainer.new()
	backing.position = Vector2(56.0, 836.0)
	backing.add_theme_stylebox_override("panel", _panel_style(false))
	add_child(backing)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 2)
	backing.add_child(stack)
	var top: HBoxContainer = HBoxContainer.new()
	top.add_theme_constant_override("separation", 14)
	stack.add_child(top)
	var overall_box: PanelContainer = PanelContainer.new()
	var box_style: StyleBoxFlat = StyleBoxFlat.new()
	box_style.bg_color = BroadcastStyle.RED
	box_style.skew = Vector2(0.18, 0.0)
	box_style.content_margin_left = 16.0
	box_style.content_margin_right = 16.0
	overall_box.add_theme_stylebox_override("panel", box_style)
	top.add_child(overall_box)
	var overall_stack: VBoxContainer = VBoxContainer.new()
	overall_stack.add_theme_constant_override("separation", -10)
	overall_box.add_child(overall_stack)
	overall_stack.add_child(_label("OVR", 16, Color.WHITE, HORIZONTAL_ALIGNMENT_CENTER))
	overall_label = _label("", 52, Color.WHITE, HORIZONTAL_ALIGNMENT_CENTER)
	overall_stack.add_child(overall_label)
	var identity: VBoxContainer = VBoxContainer.new()
	identity.add_theme_constant_override("separation", 0)
	identity.alignment = BoxContainer.ALIGNMENT_CENTER
	top.add_child(identity)
	fighter_name = _label("", 34, Color.WHITE)
	identity.add_child(fighter_name)
	var origin: HBoxContainer = HBoxContainer.new()
	origin.add_theme_constant_override("separation", 10)
	identity.add_child(origin)
	flag_rect = TextureRect.new()
	flag_rect.custom_minimum_size = Vector2(36.0, 24.0)
	flag_rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	flag_rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	origin.add_child(flag_rect)
	fighter_division = _label("", 20, CafRatingColumns.LEVEL)
	origin.add_child(fighter_division)


func refresh(profile: CafProfile, row: String) -> void:
	var all_ids: PackedStringArray = CafArchetype.ids()
	var index: int = all_ids.find(profile.archetype_id)
	style_name.text = profile.archetype().display_name()
	prev_style.text = "◀  " + CafArchetype.named(all_ids[posmod(index - 1, all_ids.size())]).display_name()
	next_style.text = CafArchetype.named(all_ids[posmod(index + 1, all_ids.size())]).display_name() + "  ▶"
	for box: PanelContainer in [prev_box, next_box]:
		box.add_theme_stylebox_override("panel", _style_box_look(row == "style"))
		(box.get_child(0) as Label).add_theme_color_override("font_color", UiFocus.TEXT if row == "style" else Color.WHITE)
	columns.show_ratings(profile.ratings(), profile.ratings(true), _caps(profile))
	body_pad.show_body(profile, row == "body")
	weight_label.text = LocalText.weight(profile.weight_lbs)
	division_label.text = profile.weight_class().get_slice(" /", 0).to_upper()
	height_label.text = LocalText.height(profile.height_cm, profile.height_feet_inches())
	plan_text.text = GamePlan.summary(profile.archetype_id)
	_show_naturals(profile.archetype_id)
	for section: String in panels:
		(panels[section] as PanelContainer).add_theme_stylebox_override("panel", _panel_style(section == row))
	overall_label.text = str(profile.overall())
	fighter_name.text = profile.display_name().to_upper()
	flag_rect.texture = BroadcastStyle.flag(profile.country)
	fighter_division.text = LocalText.division(profile.weight_class())


static func _style_box_look(focused: bool) -> StyleBoxFlat:
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = UiFocus.COLOR if focused else BroadcastStyle.PANEL
	style.skew = Vector2(-0.18, 0.0)
	style.content_margin_left = 18.0
	style.content_margin_right = 18.0
	return style


static func _caps(profile: CafProfile) -> Dictionary:
	var out: Dictionary = {}
	for key: String in profile.ratings():
		out[key] = profile.rating_cap(key)
	return out
