class_name DojoChoicePanel
extends PanelContainer
## The side panel of the academy's technical training (operator 18/12/2026: "tem [que]
## abrir uma hud lateral para eu escolher os exercícios separados por categoria"): the six
## drills under where they are fought, D-pad ↑ ↓ on the list. Nothing is posed behind it:
## the pair stay where they stand until ✕. The grouping is mine.
## Example: var panel: DojoChoicePanel = DojoChoicePanel.create("guard")

const WIDTH_PX: float = 452.0
## category -> its drills of CareerTraining.DRILLS, in the list's order.
const GROUPS: Array[Array] = [
	["STANDING", ["takedown", "clinch"]],
	["ON TOP", ["pass", "submission"]],
	["FROM THE BOTTOM", ["guard", "escape"]],
]

var chosen: String = ""
var _rows: VBoxContainer


static func create(first: String) -> DojoChoicePanel:
	var panel: DojoChoicePanel = DojoChoicePanel.new()
	panel.chosen = first if drills().has(first) else drills()[0]
	return panel


static func drills() -> PackedStringArray:
	## The drills in the list's order. Example: drills()[0] -> "takedown"
	var out: PackedStringArray = []
	for group: Array in GROUPS:
		out.append_array(PackedStringArray(group[1]))
	return out


func _ready() -> void:
	add_theme_stylebox_override("panel", PracticeCoach._card_style())
	set_anchors_preset(Control.PRESET_TOP_RIGHT)
	grow_horizontal = Control.GROW_DIRECTION_BEGIN
	custom_minimum_size.x = WIDTH_PX
	offset_right = -PracticeCoach.MARGIN_PX
	offset_left = -PracticeCoach.MARGIN_PX - WIDTH_PX
	offset_top = PracticeCoach.MARGIN_PX
	_rows = VBoxContainer.new()
	_rows.add_theme_constant_override("separation", 6)
	add_child(_rows)
	_draw_rows()


func step(by: int) -> void:
	## ↑ ↓: the drill above or below, round the ends.
	var ids: PackedStringArray = drills()
	chosen = ids[posmod(ids.find(chosen) + by, ids.size())]
	_draw_rows()


func _draw_rows() -> void:
	HudRows.clear(_rows)
	_rows.add_child(HudRows.text("Technical Drill", 26, Color.WHITE, true))
	for group: Array in GROUPS:
		_rows.add_child(HudRows.caption(LocalText.label(str(group[0]))))
		for id: String in group[1]:
			_rows.add_child(HudRows.list_row(LocalText.label(str(CareerTraining.DRILLS[id][0])), trains(id), id == chosen, false, WIDTH_PX - 32.0))
	_rows.add_child(HudRows.hints([["✕", "BEGIN"], ["○", "BACK"]]))


static func trains(id: String) -> String:
	## The ratings a drill works, in one line. Example: trains("pass") -> "TOP OFFENSE"
	var names: PackedStringArray = []
	for key: String in CareerTraining.DRILLS[id][1]:
		names.append(CareerTraining.rating_name(key))
	return ", ".join(names)
