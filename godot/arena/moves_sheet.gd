class_name MovesSheet
extends VBoxContainer
## The pause menu's Moves page (05/12/2026, operator: "categorize the moves,
## put in sub menus"): the current position on top, one tab per kind of action
## (positions, takedowns, submissions, defense; ArenaStatusText.sections) and
## that tab's commands as input chips. ◀ ▶ switch tabs. A command with more than
## one animation can be changed here: ▲ ▼ pick it, ✕ puts the next one on it
## (MoveLoadout; a position with more than three submissions keeps the others here).
## Example: sheet.show_for(arena); sheet.switch_tab(1); sheet.change()

const WIDTH_PX: float = 744.0
const COUNT_PX: float = 150.0

var position_label: Label
var tabs_box: HBoxContainer
var rows_box: VBoxContainer
var tab: int = 0
## Row under the cursor among the ones that can be changed.
var cursor: int = 0
var sections: Array[Dictionary] = []
var _arena: GrapplingArena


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
	_arena = arena
	position_label.text = LocalText.message("Position: %s") % ArenaStatusText.position_title(arena)
	sections = ArenaStatusText.sections(arena)
	tab = 0
	cursor = 0
	refresh()


func switch_tab(step: int) -> void:
	if sections.is_empty():
		return
	tab = wrapi(tab + step, 0, sections.size())
	cursor = 0
	refresh()


func tab_title() -> String:
	return "" if sections.is_empty() else str(sections[tab]["title"])


func changeable() -> Array:
	## The tab's commands with more than one animation.
	return [] if sections.is_empty() else (sections[tab]["rows"] as Array).filter(func(row: Array) -> bool: return row.size() > 2 and int(row[2]) > 1)


func move(step: int) -> void:
	if not changeable().is_empty():
		cursor = wrapi(cursor + step, 0, changeable().size())
		refresh()


func change() -> void:
	## The next animation on the command under the cursor.
	var rows: Array = changeable()
	if rows.is_empty():
		return
	_arena.loadout.cycle(_arena.state_machine.current_state, _arena.blue_track, str(rows[cursor][0]), _arena.ruleset)
	sections = ArenaStatusText.sections(_arena)
	refresh()


func refresh() -> void:
	HudRows.clear(tabs_box)
	HudRows.clear(rows_box)
	if sections.is_empty():
		return
	var titles: PackedStringArray = PackedStringArray()
	for section: Dictionary in sections:
		titles.append("%s  %d" % [LocalText.label(str(section["title"])), (section["rows"] as Array).size()])
	if sections.size() > 1:
		tabs_box.add_child(PadGlyphs.rich("◀", 20, Color.WHITE))
	tabs_box.add_child(HudRows.tabs(titles, tab, 18))
	if sections.size() > 1:
		tabs_box.add_child(PadGlyphs.rich("▶", 20, Color.WHITE))
	var options: Array = changeable()
	for row: Array in sections[tab]["rows"]:
		rows_box.add_child(_row(row, not options.is_empty() and row == options[cursor]))


func _row(row: Array, selected: bool) -> Control:
	if row.size() < 3 or int(row[2]) < 2:
		return HudRows.command(str(row[0]), str(row[1]), WIDTH_PX, 20)
	var line: HBoxContainer = HudRows.command(str(row[0]), str(row[1]), WIDTH_PX, 20, UiFocus.COLOR if selected else HudRows.TEXT)
	var count: Label = BroadcastStyle.label(_which(str(row[0]), int(row[2])), 16, UiFocus.COLOR if selected else HudRows.MUTED, true)
	count.custom_minimum_size.x = COUNT_PX
	count.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	line.add_child(count)
	return line


func _which(input: String, total: int) -> String:
	## "2 OF 4", or "ANY OF 3" when the command draws one each time.
	var state: String = _arena.state_machine.current_state
	var playing: Array[MoveOption] = _arena.loadout.active(state, _arena.blue_track, input, _arena.ruleset)
	if playing.size() != 1:
		return LocalText.message("ANY OF %d") % total
	var all: Array[MoveOption] = _arena.loadout.options(state, _arena.blue_track, input, _arena.ruleset)
	var at: int = all.find_custom(func(option: MoveOption) -> bool: return option.id == playing[0].id)
	return LocalText.message("%d OF %d") % [at + 1, total]
