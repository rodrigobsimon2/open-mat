class_name CafDetailPanel
extends PanelContainer
## Right column under the fighter card: what the open category edits.
## Read-only career ratings or gear swatches for the selected category.

const WIDTH: float = 470.0
const BUILD_HINTS: Dictionary[String, String] = {
	"badge": "Choose one specialization. Use left or right to try another.",
	"style": "Style sets the starting ratings and their ceilings.",
	"continue": "Each purchase raises the next SP price for that attribute.",
	"height": "More height favors guard attacks. A shorter build favors takedown defense.",
	"weight": "More weight favors strength. A lighter build favors cardio.",
	"weight_class": "Changing division changes your weigh-in and physical ratings.",
	"height_physique":
	"LS right favors strength over cardio and explosion. LS up favors top offense over bottom defense.",
}

var abilities_view: VBoxContainer
var gear_view: VBoxContainer
var style_label: Label
var effect_label: Label
var rating_rows: Dictionary[String, Label] = {}
var cap_rows: Dictionary[String, Label] = {}
var price_rows: Dictionary[String, Label] = {}
var badge_label: Label
var swatches: Dictionary = {}


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(0.03, 0.03, 0.045, 0.78)
	style.set_content_margin_all(20.0)
	add_theme_stylebox_override("panel", style)
	var holder: VBoxContainer = VBoxContainer.new()
	add_child(holder)
	abilities_view = _view(holder)
	gear_view = _view(holder)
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
	abilities_view.visible = view_name == "abilities"
	gear_view.visible = view_name == "gear"
	visible = view_name != ""


func _build_abilities() -> void:
	style_label = _caption(abilities_view, "", 22, Color.WHITE)
	effect_label = _caption(abilities_view, "", 16, Color.WHITE)
	effect_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	badge_label = _caption(abilities_view, "", 16, Color(1.0, 0.82, 0.43))
	badge_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	_caption(
		abilities_view,
		"Body change vs. same style at 155 lb / 185 cm, grid center",
		14,
		Color.WHITE
	)
	var heading: HBoxContainer = HBoxContainer.new()
	abilities_view.add_child(heading)
	_caption(heading, "ATTRIBUTE", 16, BroadcastStyle.RED).size_flags_horizontal = (
		Control.SIZE_EXPAND_FILL
	)
	for column: String in ["RATING", "CAP", "NEXT"]:
		_number_column(heading, column)
	for key: String in CafEditRows.rating_keys():
		var row: HBoxContainer = HBoxContainer.new()
		abilities_view.add_child(row)
		var label: Label = _caption(row, CafEditRows.rating_label(key), 16, Color.WHITE)
		label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		rating_rows[key] = _number_column(row, "")
		cap_rows[key] = _number_column(row, "")
		price_rows[key] = _number_column(row, "")


static func _number_column(parent: Control, initial: String) -> Label:
	var label: Label = _caption(parent, initial, 16, Color.WHITE)
	label.custom_minimum_size.x = 66.0
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	return label


static func _show_change(label: Label, value: int, baseline: int) -> void:
	var change: int = value - baseline
	label.text = str(value) if change == 0 else "%d %+d" % [value, change]
	var tint: Color = Color.WHITE
	if change != 0:
		tint = Color("#84e5a3") if change > 0 else Color("#ff9a88")
	label.add_theme_color_override("font_color", tint)


func _build_gear() -> void:
	for key: String in CafProfile.GEAR_KEYS:
		_caption(gear_view, String(CafEditRows.GEAR_TITLES[key]), 20, BroadcastStyle.RED)
		var swatch: ColorRect = ColorRect.new()
		swatch.custom_minimum_size = Vector2(WIDTH - 40.0, 70.0)
		gear_view.add_child(swatch)
		swatches[key] = swatch


func refresh(profile: CafProfile, row: String) -> void:
	if abilities_view.visible:
		style_label.text = profile.archetype().display_name()
		effect_label.text = BUILD_HINTS.get(
			row,
			(
				"%d lb · %d cm. Choose your build in New Career. Spend SP in Training."
				% [profile.weight_lbs, profile.height_cm]
			)
		)
		badge_label.text = CafEditRows.badge_effect(profile.badge)
		_refresh_ratings(profile)
	for key: String in swatches:
		(swatches[key] as ColorRect).color = profile.gear_color(key)


func _refresh_ratings(profile: CafProfile) -> void:
	var ratings: Dictionary = profile.ratings()
	var neutral: Dictionary = profile.ratings(true)
	var style_caps: Dictionary = profile.archetype().rating_caps()
	for key: String in rating_rows:
		var cap: int = profile.rating_cap(key)
		_show_change(rating_rows[key], int(ratings[key]), int(neutral[key]))
		_show_change(cap_rows[key], cap, int(style_caps[key]))
		price_rows[key].text = (
			"%d SP" % profile.next_upgrade_cost(key) if ratings[key] < cap else "MAX"
		)
