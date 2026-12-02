class_name CafDetailPanel
extends PanelContainer
## Right column under the fighter card of the standalone Create A Fighter: the
## gear colour swatches while GEAR is open. Career ratings live only in the New
## Career build (CafBuildView, operator 30/11/2026).

const WIDTH: float = 470.0

var gear_view: VBoxContainer
var swatches: Dictionary = {}
## Name of the rash guard kit over its swatch ("" with the plain colour).
var kit_label: Label
var titles: Dictionary = {}


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(0.03, 0.03, 0.045, 0.78)
	style.set_content_margin_all(20.0)
	add_theme_stylebox_override("panel", style)
	gear_view = VBoxContainer.new()
	gear_view.add_theme_constant_override("separation", 6)
	add_child(gear_view)
	for key: String in CafProfile.GEAR_KEYS:
		var title: Label = BroadcastStyle.label(String(CafEditRows.GEAR_TITLES[key]), 20, BroadcastStyle.RED, true)
		title.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
		gear_view.add_child(title)
		titles[key] = title
		var swatch: ColorRect = ColorRect.new()
		swatch.custom_minimum_size = Vector2(WIDTH - 40.0, 70.0)
		gear_view.add_child(swatch)
		swatches[key] = swatch
		if key == "rashguard":
			kit_label = BroadcastStyle.label("", 22, Color.WHITE, true)
			kit_label.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
			kit_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
			swatch.add_child(kit_label)
	show_view("")


func show_view(view_name: String) -> void:
	gear_view.visible = view_name == "gear"
	visible = view_name != ""


func refresh(profile: CafProfile, _row: String) -> void:
	for key: String in swatches:
		(swatches[key] as ColorRect).color = profile.gear_color(key)
	var kit: bool = CafRashKits.exists(profile.rashguard_kit)
	kit_label.text = CafRashKits.display_name(profile.rashguard_kit) if kit else ""
	(titles["rashguard"] as Label).text = "RASH GUARD KIT" if kit else String(CafEditRows.GEAR_TITLES["rashguard"])
	if kit:
		(swatches["rashguard"] as ColorRect).color = Color(0.08, 0.08, 0.1)
