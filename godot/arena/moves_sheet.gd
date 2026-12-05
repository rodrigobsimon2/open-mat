class_name MovesSheet
extends VBoxContainer
## The pause menu's Moves page (05/12/2026, operator: "categorize the moves,
## put in sub menus"): the current position on top, one tab per kind of action
## (positions, takedowns, submissions, defense; ArenaStatusText.sections) and
## that tab's commands as input chips. ◀ ▶ switch tabs.
## Example: sheet.show_for(arena); sheet.switch_tab(1)

const WIDTH_PX: float = 744.0

var position_label: Label
var tabs_box: HBoxContainer
var rows_box: VBoxContainer
var tab: int = 0
var sections: Array[Dictionary] = []


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_theme_constant_override("separation", 12)
	position_label = HudRows.text("", 22, Color.WHITE, true)
	add_child(position_label)
	tabs_box = HBoxContainer.new()
	tabs_box.add_theme_constant_override("separation", 10)
	add_child(tabs_box)
	rows_box = VBoxContainer.new()
	rows_box.add_theme_constant_override("separation", 8)
	add_child(rows_box)


func show_for(arena: GrapplingArena) -> void:
	## Reads the arena's position and opens on the first tab.
	position_label.text = LocalText.message("Position: %s") % ArenaStatusText.position_title(arena)
	sections = ArenaStatusText.sections(arena)
	tab = 0
	refresh()


func switch_tab(step: int) -> void:
	if sections.is_empty():
		return
	tab = wrapi(tab + step, 0, sections.size())
	refresh()


func tab_title() -> String:
	return "" if sections.is_empty() else str(sections[tab]["title"])


func refresh() -> void:
	HudRows.clear(tabs_box)
	HudRows.clear(rows_box)
	if sections.is_empty():
		return
	var titles: PackedStringArray = PackedStringArray()
	for section: Dictionary in sections:
		titles.append("%s  %d" % [LocalText.message(str(section["title"])), (section["rows"] as Array).size()])
	if sections.size() > 1:
		tabs_box.add_child(PadGlyphs.rich("◀", 20, Color.WHITE))
	tabs_box.add_child(HudRows.tabs(titles, tab, 18))
	if sections.size() > 1:
		tabs_box.add_child(PadGlyphs.rich("▶", 20, Color.WHITE))
	for row: Array in sections[tab]["rows"]:
		rows_box.add_child(HudRows.command(str(row[0]), str(row[1]), WIDTH_PX, 20))
