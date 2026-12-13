class_name CafDetailPanel
extends PanelContainer
## Right column under the fighter card of the standalone Create A Fighter: the
## gear colour swatches while GEAR is open, the sliders as columns in BODY and
## FACE (CafShapeColumns). Career ratings live only in the New
## Career build (CafBuildView, operator 30/11/2026).

const WIDTH: float = 470.0

var gear_view: VBoxContainer
var shape_view: CafShapeColumns
var swatches: Dictionary = {}
## Name of each garment's kit over its swatch ("" with the plain colour).
var kit_labels: Dictionary = {}
var titles: Dictionary = {}


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	add_theme_stylebox_override("panel", UiTokens.box(Color(UiTokens.PAPER_2, 0.92), UiTokens.RULE, UiTokens.RULE_WIDTH, UiTokens.SPACE_LG))
	gear_view = VBoxContainer.new()
	gear_view.add_theme_constant_override("separation", int(UiTokens.SPACE_XS))
	add_child(gear_view)
	shape_view = CafShapeColumns.new()
	add_child(shape_view)
	for key: String in CafProfile.GEAR_KEYS:
		var title: Label = UiTokens.text(LocalText.label(CafEditRows.label(key + "_kit")), UiTokens.BODY, UiTokens.MUTED, 500)
		title.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
		gear_view.add_child(title)
		titles[key] = title
		var swatch: ColorRect = ColorRect.new()
		swatch.custom_minimum_size = Vector2(WIDTH - UiTokens.SPACE_LG * 2.0, 64.0)
		gear_view.add_child(swatch)
		swatches[key] = swatch
		var kit_label: Label = UiTokens.text("", UiTokens.BODY, UiTokens.INK, 600)
		kit_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		kit_label.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
		kit_label.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		kit_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		# Product names are long: they break inside the card (operator 10/12/2026).
		kit_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		swatch.add_child(kit_label)
		kit_labels[key] = kit_label
	show_view("")


func show_view(view_name: String) -> void:
	gear_view.visible = view_name == "gear"
	shape_view.visible = view_name == "shape"
	reset_size()
	visible = view_name != ""


func refresh(profile: CafProfile, row: String) -> void:
	shape_view.show_group(profile, row)
	for key: String in swatches:
		(swatches[key] as ColorRect).color = UiTokens.PAPER_3
	var kits: Dictionary = {
		"rashguard": [CafRashKits.catalog, profile.rashguard_kit, "RASH GUARD KIT"],
		"trunks": [CafTrunksKits.catalog, profile.trunks_kit, "TRUNKS KIT"],
	}
	for key: String in kits:
		var catalog: CafKitCatalog = kits[key][0]
		var id: String = kits[key][1]
		var kit: bool = catalog.exists(id)
		(kit_labels[key] as Label).text = catalog.display_name(id) if kit else LocalText.label(CafStandardUniform.NAMES[profile.uniform_style])
		(titles[key] as Label).text = LocalText.label(CafEditRows.label(key + "_kit"))
		if kit:
			(swatches[key] as ColorRect).color = UiTokens.PAPER_3
