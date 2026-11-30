class_name CafDetailPanel
extends PanelContainer
## Right column under the fighter card: what the open category edits.
## - "physique": the original HEIGHT/PHYSIQUE grid (41 x 41 cells, 0x82a3eb50)
##   with the height, weight and division readouts;
## - "abilities": the archetype (STYLE), overall, the 13 ratings and the
##   signature techniques of the archetype's original template;
## - "gear": the rash guard and trunks colours;
## - "": hidden.
## Example: panel.show_view("physique"); panel.refresh(profile, "rating:cardio")

const WIDTH: float = 470.0
const GRID_PIXELS: float = 300.0
const BAR_WIDTH: float = 110.0
const TIER_COLORS: Array[Color] = [
	Color(0.86, 0.88, 0.92), Color(0.55, 0.85, 0.55), Color(0.40, 0.75, 1.0),
	Color(1.0, 0.80, 0.30), Color(1.0, 0.45, 0.35),
]

var physique_view: VBoxContainer
var abilities_view: VBoxContainer
var gear_view: VBoxContainer
var physique_grid: Control
var physique_label: Label
var height_label: Label
var weight_label: Label
var archetype_label: Label
var style_label: Label
var signature_labels: Array[Label] = []
var rating_rows: Dictionary = {}
var swatches: Dictionary = {}
var _profile: CafProfile


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(0.03, 0.03, 0.045, 0.78)
	style.set_content_margin_all(20.0)
	add_theme_stylebox_override("panel", style)
	var holder: VBoxContainer = VBoxContainer.new()
	add_child(holder)
	physique_view = _view(holder)
	abilities_view = _view(holder)
	gear_view = _view(holder)
	_build_physique()
	_build_abilities()
	_build_gear()
	show_view("")


static func _view(parent: Control) -> VBoxContainer:
	var view: VBoxContainer = VBoxContainer.new()
	view.add_theme_constant_override("separation", 6)
	parent.add_child(view)
	return view


static func _caption(parent: Control, text: String, size: int, color: Color) -> Label:
	var label: Label = BroadcastStyle.label(text, size, color, true)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	label.clip_text = true
	parent.add_child(label)
	return label


func show_view(view_name: String) -> void:
	physique_view.visible = view_name == "physique"
	abilities_view.visible = view_name == "abilities"
	gear_view.visible = view_name == "gear"
	visible = view_name != ""


func _build_physique() -> void:
	_caption(physique_view, "HEIGHT/PHYSIQUE", 20, BroadcastStyle.RED)
	physique_grid = Control.new()
	physique_grid.custom_minimum_size = Vector2(GRID_PIXELS, GRID_PIXELS)
	physique_grid.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	physique_grid.draw.connect(_draw_grid)
	physique_view.add_child(physique_grid)
	physique_label = _caption(physique_view, "", 18, Color.WHITE)
	height_label = _caption(physique_view, "", 22, Color.WHITE)
	weight_label = _caption(physique_view, "", 22, Color.WHITE)


func _build_abilities() -> void:
	_caption(abilities_view, "STYLE", 18, BroadcastStyle.RED)
	archetype_label = _caption(abilities_view, "", 28, Color.WHITE)
	style_label = _caption(abilities_view, "", 15, Color(0.70, 0.72, 0.78))
	for key: String in CafArchetype.PHYSICAL:
		rating_rows[key] = _rating_row(String(CafArchetype.PHYSICAL_LABELS[key]))
	for area: String in CafArchetype.SKILL_AREAS:
		rating_rows[area] = _rating_row(String(CafArchetype.SKILL_LABELS[area]))
	_caption(abilities_view, "TECHNIQUE", 18, BroadcastStyle.RED)
	for _i: int in range(4):
		signature_labels.append(_caption(abilities_view, "", 16, Color(0.86, 0.88, 0.92)))


func _rating_row(caption: String) -> Dictionary:
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", 10)
	abilities_view.add_child(row)
	var name_label: Label = BroadcastStyle.label(caption, 15, Color(0.82, 0.84, 0.88), true)
	name_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	name_label.custom_minimum_size = Vector2(210.0, 22.0)
	row.add_child(name_label)
	var track: ColorRect = ColorRect.new()
	track.color = Color(0.20, 0.21, 0.24)
	track.custom_minimum_size = Vector2(BAR_WIDTH, 10.0)
	track.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	row.add_child(track)
	var fill: ColorRect = ColorRect.new()
	fill.size = Vector2(0.0, 10.0)
	track.add_child(fill)
	var value: Label = BroadcastStyle.label("", 16, Color.WHITE, true)
	value.custom_minimum_size = Vector2(70.0, 22.0)
	row.add_child(value)
	return {"fill": fill, "value": value, "name": name_label}


func _build_gear() -> void:
	for key: String in CafProfile.GEAR_KEYS:
		_caption(gear_view, String(CafEditRows.GEAR_TITLES[key]), 20, BroadcastStyle.RED)
		var swatch: ColorRect = ColorRect.new()
		swatch.custom_minimum_size = Vector2(WIDTH - 40.0, 70.0)
		gear_view.add_child(swatch)
		swatches[key] = swatch


func refresh(profile: CafProfile, row: String) -> void:
	_profile = profile
	physique_label.text = "PHYSIQUE  X %d  ·  Y %d" % [
		roundi(profile.physique_x()), roundi(profile.physique_y())
	]
	height_label.text = "HEIGHT  %d CM  (%s)" % [profile.height_cm, profile.height_feet_inches()]
	weight_label.text = "WEIGHT  %d LBS  ·  %s" % [
		profile.weight_lbs, profile.weight_class().get_slice(" /", 0).to_upper()
	]
	physique_grid.queue_redraw()
	_refresh_abilities(profile, row.trim_prefix("rating:") if row.begins_with("rating:") else "")
	for key: String in swatches:
		(swatches[key] as ColorRect).color = profile.gear_color(key)


func _refresh_abilities(profile: CafProfile, selected: String) -> void:
	var archetype: CafArchetype = profile.archetype()
	archetype_label.text = archetype.display_name() + ("  ·  LOCKED" if profile.archetype_locked() else "")
	style_label.text = "BASE STYLE: %s  ·  %d TECHNIQUES" % [
		archetype.style(), archetype.technique_levels().size()
	]
	var ratings: Dictionary = profile.ratings()
	for key: String in CafArchetype.PHYSICAL:
		_set_row(rating_rows[key], [ratings[key]], [key == selected])
	for area: String in CafArchetype.SKILL_AREAS:
		_set_row(
			rating_rows[area],
			[ratings[area + "_offense"], ratings[area + "_defense"]],
			[selected == area + "_offense", selected == area + "_defense"]
		)
	var signature: PackedStringArray = archetype.signature_techniques(signature_labels.size())
	for i: int in range(signature_labels.size()):
		signature_labels[i].text = ("·  " + signature[i]) if i < signature.size() else ""


func _set_row(row: Dictionary, values: Array, selected: Array) -> void:
	## The bar shows offense; the text "offense / defense", the edited one in brackets.
	var lead: int = int(values[0])
	var fill: ColorRect = row["fill"]
	fill.size.x = BAR_WIDTH * lead / 100.0
	fill.color = TIER_COLORS[CafArchetype.rating_tier(lead)]
	var parts: PackedStringArray = []
	for i: int in range(values.size()):
		parts.append("[%d]" % int(values[i]) if selected[i] else str(int(values[i])))
	(row["name"] as Label).add_theme_color_override(
		"font_color", Color.WHITE if true in selected else Color(0.82, 0.84, 0.88)
	)
	(row["value"] as Label).text = " / ".join(parts)
	(row["value"] as Label).add_theme_color_override("font_color", fill.color)


func _draw_grid() -> void:
	if _profile == null:
		return
	var size_px: float = GRID_PIXELS
	physique_grid.draw_rect(Rect2(Vector2.ZERO, Vector2(size_px, size_px)), Color(0.08, 0.08, 0.1))
	for line: int in range(0, CafPhysique.GRID_CELLS + 1, 5):
		var at: float = size_px * line / CafPhysique.GRID_CELLS
		var tint: Color = Color(1, 1, 1, 0.22 if line == 20 else 0.08)
		physique_grid.draw_line(Vector2(at, 0.0), Vector2(at, size_px), tint)
		physique_grid.draw_line(Vector2(0.0, at), Vector2(size_px, at), tint)
	var cursor: Vector2 = Vector2(_profile.physique_cell) / CafPhysique.GRID_CELLS * size_px
	physique_grid.draw_circle(cursor, 10.0, BroadcastStyle.RED)
	physique_grid.draw_arc(cursor, 14.0, 0.0, TAU, 24, Color.WHITE, 2.0)
