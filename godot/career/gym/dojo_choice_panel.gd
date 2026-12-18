class_name DojoChoicePanel
extends PanelContainer
## The side panel of the academy's technical training (operator 18/12/2026: "tem [que]
## abrir uma hud lateral para eu escolher os exercícios separados por categoria"): where
## the drill is fought between ◀ ▶ and that category's drills under it, D-pad ↑ ↓, as the
## menu and submenu of Learn to Play (operator 18/12/2026, fourth batch: "a parte de
## guarda está na vertical, tem muita informação visual": every category and every
## drill's ratings were listed at once, and a long rating line squeezed the title to one
## letter a line). Nothing is posed behind it: the pair stay where they stand until ✕.
## The grouping is mine.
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
	_rows.add_theme_constant_override("separation", 8)
	add_child(_rows)
	_draw_rows()


func group() -> int:
	## The category of the drill marked. Example: create("guard").group() -> 2
	for index: int in GROUPS.size():
		if chosen in GROUPS[index][1]:
			return index
	return 0


func step(by: int) -> void:
	## ↑ ↓: the other drill of the category open, round the ends.
	var ids: Array = GROUPS[group()][1]
	chosen = ids[posmod(ids.find(chosen) + by, ids.size())]
	_draw_rows()


func switch_group(by: int) -> void:
	## ◀ ▶: the category before or after, on its first drill.
	chosen = GROUPS[posmod(group() + by, GROUPS.size())][1][0]
	_draw_rows()


func _draw_rows() -> void:
	## A menu and its submenu, as Learn to Play's (PracticeMenu): the category between
	## ◀ ▶, one dash a category, and only that category's drills.
	HudRows.clear(_rows)
	_rows.add_child(HudRows.caption(LocalText.label("Technical Drill")))
	var header: HBoxContainer = HBoxContainer.new()
	header.add_theme_constant_override("separation", 8)
	header.add_child(PadGlyphs.rich("◀", 18, Color.WHITE))
	header.add_child(HudRows.tab(str(GROUPS[group()][0]), true, 18))
	header.add_child(PadGlyphs.rich("▶", 18, Color.WHITE))
	_rows.add_child(header)
	var dots: HBoxContainer = HBoxContainer.new()
	dots.add_theme_constant_override("separation", 6)
	for index: int in GROUPS.size():
		var dot: ColorRect = ColorRect.new()
		dot.custom_minimum_size = Vector2(22.0 if index == group() else 10.0, 4.0)
		dot.color = UiFocus.COLOR if index == group() else HudRows.CHIP_FILL
		dots.add_child(dot)
	_rows.add_child(dots)
	for id: String in GROUPS[group()][1]:
		_rows.add_child(HudRows.list_row(LocalText.label(str(CareerTraining.DRILLS[id][0])), "", id == chosen, false, WIDTH_PX - 32.0))
	_rows.add_child(HudRows.caption(trains(chosen)))
	_rows.add_child(HudRows.hints([["✕", "BEGIN"], ["○", "BACK"]]))


static func trains(id: String) -> String:
	## The ratings a drill works, in one line. Example: trains("pass") -> "TOP OFFENSE"
	var names: PackedStringArray = []
	for key: String in CareerTraining.DRILLS[id][1]:
		names.append(CareerTraining.rating_name(key))
	return ", ".join(names)
