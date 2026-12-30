class_name ArenaQuests
extends CanvasLayer
## The board of what there is to do in the arena, at the top right while the athlete
## walks it (operator 18/12/2026: "às vezes não sei onde tenho que ir", "seria legal se
## tivéssemos um quadro de miniquests que poderia ser colapsável"; he chose the board with
## an arrow). D-pad ▲ ▼ marks a line; the marked one shows an arrow to its place and how
## far it is, on the board, nothing on the floor. L3 folds it to that one line. Every line
## has a shortcut: ▶ does it from wherever he is (operator 29/12/2026: "atalhos agora ficam
## no mini menu ações, não precisa mais ser no R1"; 30/12/2026, when only NEXT BOUT had it:
## "o atalho só está funcionando para o next bout", "não tem seta -> para os outros"). A line
## with `ask` shows that question on the first ▶ and is done on the second.
## Example:
##   var board: ArenaQuests = ArenaQuests.install(lobby, stroll)
##   board.add(LocalText.label("STRETCH"), func() -> Vector2: return mats.get_center())

const WIDTH_PX: float = 380.0
const ARROW_PX: float = 22.0


class Quest:
	var text: String
	## -> Vector2 on the floor; Vector2.INF: no place to walk to.
	var where: Callable
	## -> bool: there is such a thing to do now (invalid: always).
	var open: Callable
	## Does it from anywhere, on ▶ (invalid: the line has no shortcut).
	var act: Callable
	## -> String: what ▶ asks before doing it, in the language on screen (invalid or
	## empty: nothing to confirm).
	var ask: Callable


class Pointer:
	extends Control
	## An arrow on the board: up is ahead of the camera, `turn` radians to the right.
	var turn: float = 0.0:
		set(value):
			turn = value
			queue_redraw()
	var ink: Color = Color.WHITE

	func _draw() -> void:
		var reach: float = minf(size.x, size.y) * 0.45
		var shape: PackedVector2Array = []
		for corner: Vector2 in [Vector2(0.0, -1.0), Vector2(0.72, 0.8), Vector2(0.0, 0.36), Vector2(-0.72, 0.8)]:
			shape.append(size * 0.5 + (corner * reach).rotated(turn))
		draw_colored_polygon(shape, ink)


var stroll: VenueStroll
var quests: Array[Quest] = []
var marked: int = 0
var folded: bool = false
## The line whose question is on the board, waiting for the second ▶ (null: none).
var asking: Quest
var _rows: VBoxContainer
var _pointer: Pointer
var _drawn: String = ""


static func install(parent: Node, walk: VenueStroll) -> ArenaQuests:
	var board: ArenaQuests = ArenaQuests.new()
	board.name = "ArenaQuests"
	board.layer = 9  # under the pause menu and the bracket
	board.stroll = walk
	parent.add_child(board)
	return board


func add(text: String, where: Callable, open: Callable = Callable(), act: Callable = Callable()) -> Quest:
	var quest: Quest = Quest.new()
	quest.text = text
	quest.where = where
	quest.open = open
	quest.act = act
	quests.append(quest)
	return quest


func _ready() -> void:
	var panel: PanelContainer = PanelContainer.new()
	panel.mouse_filter = Control.MOUSE_FILTER_IGNORE
	panel.add_theme_stylebox_override("panel", PracticeCard.style())
	panel.set_anchors_preset(Control.PRESET_TOP_RIGHT)
	panel.grow_horizontal = Control.GROW_DIRECTION_BEGIN
	panel.custom_minimum_size.x = WIDTH_PX
	panel.offset_right = -PracticeCard.MARGIN_PX
	panel.offset_left = -PracticeCard.MARGIN_PX - WIDTH_PX
	panel.offset_top = PracticeCard.MARGIN_PX
	add_child(panel)
	_rows = VBoxContainer.new()
	_rows.add_theme_constant_override("separation", 6)
	panel.add_child(_rows)


func shown() -> Array[Quest]:
	## What there is to do now, in the order it was added.
	return quests.filter(func(quest: Quest) -> bool: return not quest.open.is_valid() or quest.open.call())


func current() -> Quest:
	var list: Array[Quest] = shown()
	return list[clampi(marked, 0, list.size() - 1)] if not list.is_empty() else null


func step(by: int) -> void:
	## ▲ ▼: the line above or below, round the ends. A question left behind is a no.
	asking = null
	marked = posmod(clampi(marked, 0, maxi(shown().size() - 1, 0)) + by, maxi(shown().size(), 1))


func title_of(quest: Quest) -> String:
	## What its line says now: its text, or the question it asks.
	return quest.ask.call() if quest == asking else quest.text


func go() -> bool:
	## ▶: does the marked line, or asks first (Quest.ask).
	## Example: board.go() -> true (the bracket opens)
	var quest: Quest = current()
	if quest == null or not quest.act.is_valid():
		return false
	var asks: bool = quest != asking and quest.ask.is_valid() and not str(quest.ask.call()).is_empty()
	asking = quest if asks else null
	if not asks:
		quest.act.call()
	return true


func fold() -> void:
	## L3: the whole board, or only the marked line.
	folded = not folded


func place_of(quest: Quest) -> Vector2:
	return quest.where.call() if quest != null and quest.where.is_valid() else Vector2.INF


func metres() -> int:
	## How far the marked line's place is from where he stands; -1 with no place.
	## Example: board.metres() -> 12
	var place: Vector2 = place_of(current())
	return roundi(place.distance_to(stroll.ground_point())) if place.is_finite() else -1


func turn() -> float:
	## Where the marked place is from the camera: 0 ahead, positive to the right (rad).
	## Example: board.turn() -> 1.57 (to his right on the screen)
	var place: Vector2 = place_of(current())
	if not place.is_finite():
		return 0.0
	var ahead: Vector2 = Vector2(sin(stroll.camera_yaw), cos(stroll.camera_yaw))
	var to: Vector2 = place - stroll.ground_point()
	return atan2(to.dot(Vector2(-ahead.y, ahead.x)), to.dot(ahead))


func _process(_delta: float) -> void:
	var list: Array[Quest] = shown()
	var state: String = "%s|%d|%s|%d" % [",".join(list.map(title_of)), marked, folded, metres()]
	if state != _drawn:
		_drawn = state
		_draw_rows(list)
	if _pointer != null:
		_pointer.turn = turn()


func _draw_rows(list: Array[Quest]) -> void:
	HudRows.clear(_rows)
	_pointer = null
	_rows.get_parent().visible = not list.is_empty()
	if list.is_empty():
		return
	marked = clampi(marked, 0, list.size() - 1)
	if not folded:
		_rows.add_child(HudRows.caption(LocalText.label("TO DO")))
	for index: int in list.size():
		if index == marked or not folded:
			_rows.add_child(_row(list[index], index == marked))
	_rows.add_child(HudRows.hints(_hints(list[marked]), 15))


func _hints(quest: Quest) -> Array:
	var hints: Array = [] if folded else [["▲▼", "MARK"]]
	if quest.act.is_valid():
		hints.append(["▶", "GO"])
	hints.append(["L3", "SHOW" if folded else "HIDE"])
	return hints


func _row(quest: Quest, selected: bool) -> PanelContainer:
	var row: PanelContainer = PanelContainer.new()
	row.mouse_filter = Control.MOUSE_FILTER_IGNORE
	row.add_theme_stylebox_override("panel", HudRows.box(UiFocus.COLOR if selected else HudRows.ROW_FILL, 6, 12.0, 6.0))
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", 10)
	row.add_child(line)
	var ink: Color = UiFocus.TEXT if selected else Color.WHITE
	var arrow: Pointer = Pointer.new()
	arrow.custom_minimum_size = Vector2(ARROW_PX, ARROW_PX)
	arrow.ink = ink
	arrow.modulate.a = 1.0 if selected and place_of(quest).is_finite() else 0.0  # keeps its column
	line.add_child(arrow)
	var title: Label = HudRows.text(title_of(quest), 18, ink, true)
	title.autowrap_mode = TextServer.AUTOWRAP_OFF
	title.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	title.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED  # written by who added it
	title.text = title_of(quest)
	line.add_child(title)
	if selected and metres() >= 0:
		line.add_child(BroadcastStyle.label("%d M" % metres(), 16, ink, true))
	if quest.act.is_valid():
		line.add_child(PadGlyphs.rich("▶", 18, ink, BroadcastStyle.font(true)))
	if selected:
		_pointer = arrow
	return row


func _unhandled_input(event: InputEvent) -> void:
	if not visible or not event is InputEventJoypadButton or not event.pressed:
		return
	match (event as InputEventJoypadButton).button_index:
		JOY_BUTTON_DPAD_UP:
			step(-1)
		JOY_BUTTON_DPAD_DOWN:
			step(1)
		JOY_BUTTON_DPAD_RIGHT when current() != null and current().act.is_valid():
			go()
		JOY_BUTTON_LEFT_STICK:
			fold()
		_:
			return
	get_viewport().set_input_as_handled()
