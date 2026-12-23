class_name CareerBracketView
extends Control
## Elimination tree of a CareerTournament: one column per round (round of 16 /
## quarterfinals -> final -> champion), a box per bout with both names and
## overalls, the winner in white and the loser dimmed, bouts not yet fought as
## TBD. The player's entries are royal blue with a cyan edge (their path).
## Career UI v2: Barlow Condensed, square boxes, cyan for the athlete.
## Example: add_child(CareerBracketView.create(cup, Vector2(1180, 760)))

const BOX_HEIGHT: float = 84.0
const NAME_PX: int = 21
const TITLE_PX: int = 20
const TITLE_BAND: float = 44.0
const COLUMN_GAP: float = 34.0
const MAT_PX: int = 15
const MAT_TAG_PX: float = 20.0
## The column of the overalls at the right of a box.
const OVERALL_PX: float = 46.0

var cup: CareerTournament
var _font: Font


const BRACKET_RECT: Rect2 = Rect2(160.0, 90.0, 1600.0, 900.0)


static func overlay(layer: CanvasLayer, session: CareerSession, confirm: String) -> VBoxContainer:
	var dim: ColorRect = ColorRect.new()
	dim.color = UiTokens.SCRIM
	dim.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	layer.add_child(dim)
	var stack := CareerStyle.vbox(12)
	stack.position = BRACKET_RECT.position
	stack.size = BRACKET_RECT.size
	layer.add_child(stack)
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(session.event_id)
	var title: String = LocalText.message("TOURNAMENT BRACKET · %s · %s") % [event.name, LocalText.division(event.division(session.profile))]
	stack.add_child(CareerFifa.section(title, CareerStyle.BLUE, BRACKET_RECT.size.x))
	stack.add_child(CareerBracketView.create(session.cup, BRACKET_RECT.size - Vector2(0.0, 150.0)))
	var rival: CareerTournament.Entrant = session.cup.next_opponent()
	if rival != null:
		var line: String = LocalText.message("NEXT OPPONENT · %s") % LocalText.message(session.cup.round_title())
		var where: String = "  ·  " + session.cup.mat_label() if not session.cup.mat_label().is_empty() else ""
		stack.add_child(CareerFifa.text("%s  ·  %s  ·  %s%s" % [line, rival.name, rival.gym, where], 22, CareerStyle.TEXT, true))
	stack.add_child(CareerFifa.pad_prompt([confirm, "○ BACK"], 22))
	return stack


static func create(tournament: CareerTournament, size_px: Vector2) -> CareerBracketView:
	var view: CareerBracketView = CareerBracketView.new()
	view.cup = tournament
	view.custom_minimum_size = size_px
	view.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return view


func _ready() -> void:
	_font = CareerFifa.title_font(700)


func columns() -> int:
	if cup.entrants.size() == 3:
		return 3
	return int(round(log(float(cup.rounds[0].size())) / log(2.0))) + 1


func _draw() -> void:
	if cup == null:
		return
	var count: int = columns()
	var width: float = (size.x - COLUMN_GAP * (count - 1)) / count
	if cup.entrants.size() == 3:
		_draw_three(width)
		return
	for column: int in range(count):
		var slots: int = cup.rounds[0].size() >> column
		var x: float = column * (width + COLUMN_GAP)
		var title: String = _column_title(slots)
		draw_string(_font, Vector2(x, 24.0), LocalText.label(title), HORIZONTAL_ALIGNMENT_LEFT, width, TITLE_PX, UiTokens.INK_2)
		draw_rect(Rect2(x, 32.0, width, 2.0), Color(UiTokens.INK, 0.18))
		for pair: int in range(maxi(1, slots / 2)):
			_draw_bout(column, pair, slots, Rect2(x, 0.0, width, size.y))
		if slots == 1 and not cup.bronze_pair.is_empty():
			_draw_pair(cup.bronze_pair, cup.bronze_winner, Vector2(x, size.y - BOX_HEIGHT - 5), width, cup.bronze_rival >= 0, "THIRD PLACE")


func _draw_three(width: float) -> void:
	var gap: float = width + COLUMN_GAP
	var band: float = (size.y - TITLE_BAND) / 3.0
	var second := PackedInt32Array([_entrant_at(1, 0), cup.waiting])
	var gold := PackedInt32Array([cup.winner_of(0, 0), cup.winner_of(1, 0)])
	var winner: int = cup.winner_of(2, 0)
	_draw_pair(cup.rounds[0], gold[0], Vector2(0, TITLE_BAND + band * 0.5), width, cup.rounds.size() == 1, "FIRST BOUT")
	_draw_pair(second, gold[1], Vector2(0, TITLE_BAND + band * 1.5), width, cup.rounds.size() == 2, "SECOND BOUT")
	_draw_pair(gold, winner, Vector2(gap, TITLE_BAND + band), width, cup.is_final(), "GOLD MEDAL MATCH")
	_draw_pair(PackedInt32Array([winner]), winner, Vector2(2 * gap, TITLE_BAND + band), width, false, "CHAMPION")


func _draw_pair(pair: PackedInt32Array, winner: int, at: Vector2, width: float, active: bool, title: String) -> void:
	if not title.is_empty():
		draw_string(_font, at - Vector2(0, 15), LocalText.label(title), HORIZONTAL_ALIGNMENT_LEFT, width, TITLE_PX, UiTokens.INK_2)
	var box := Rect2(at, Vector2(width, BOX_HEIGHT * 0.5 * pair.size()))
	draw_rect(box, Color(UiTokens.PAPER, 0.96))
	for i: int in range(pair.size()):
		_draw_entry(pair[i], winner, Rect2(at + Vector2(0, i * BOX_HEIGHT * 0.5), Vector2(width, BOX_HEIGHT * 0.5)))
	if active:
		_draw_mat_tag(box)


func _column_title(slots: int) -> String:
	match slots:
		1:
			return "CHAMPION"
		2:
			return "GOLD MEDAL MATCH"
		4:
			return "SEMIFINALS"
		8:
			return "QUARTERFINALS"
	return LocalText.message("ROUND OF %d") % slots


func _draw_bout(column: int, pair: int, slots: int, area: Rect2) -> void:
	var rows: int = maxi(1, slots / 2)
	var band: float = (area.size.y - TITLE_BAND) / rows
	var y: float = TITLE_BAND + band * pair + (band - box_height(rows, area.size.y)) * 0.5
	if column > 0:
		_draw_link(Vector2(area.position.x, y + box_height(rows, area.size.y) * (0.5 if slots > 1 else 0.25)))
	var tall: float = box_height(rows, area.size.y)
	var box: Rect2 = Rect2(area.position.x, y, area.size.x, tall if slots > 1 else tall * 0.5)
	draw_rect(box, Color(UiTokens.PAPER, 0.96))
	draw_rect(box, Color(UiTokens.INK, 0.12), false, 1.0)
	var entries: PackedInt32Array = PackedInt32Array([_entrant_at(column, 0)])
	if slots > 1:
		entries = PackedInt32Array([_entrant_at(column, pair * 2), _entrant_at(column, pair * 2 + 1)])
	var winner: int = cup.winner_of(column, pair * 2) if slots > 1 else entries[0]
	for line: int in range(entries.size()):
		_draw_entry(entries[line], winner, Rect2(box.position + Vector2(0, line * tall * 0.5), Vector2(box.size.x, tall * 0.5)), column == 0)
	if slots > 1 and winner < 0 and column == cup.rounds.size() - 1 and cup.player_alive and cup.player_slot() / 2 == pair:
		_draw_mat_tag(box)


static func box_height(rows: int, area_height: float) -> float:
	## Bout box height: BOX_HEIGHT, or less when a 16-man first round needs it.
	return minf(BOX_HEIGHT, (area_height - TITLE_BAND) / maxi(rows, 1) - 10.0)


func _draw_link(at: Vector2) -> void:
	## Short connector from the previous round's column into this box.
	draw_rect(Rect2(at.x - COLUMN_GAP * 0.6, at.y - 1.0, COLUMN_GAP * 0.6, 2.0), CareerStyle.BORDER)


func _entrant_at(column: int, slot: int) -> int:
	if column >= cup.rounds.size():
		return -1
	var alive: PackedInt32Array = cup.rounds[column]
	return alive[slot] if slot < alive.size() else -1


func _draw_entry(index: int, winner: int, rect: Rect2, first_round: bool = false) -> void:
	if index < 0:
		# In the first round an empty slot is a bye of a better seed; later it is not decided yet.
		draw_string(_font, rect.position + Vector2(14.0, _baseline(rect)), LocalText.label("BYE" if first_round else "TBD"), HORIZONTAL_ALIGNMENT_LEFT, rect.size.x - 20.0, NAME_PX, CareerStyle.DIM)
		return
	var entrant: CareerTournament.Entrant = cup.entrants[index]
	if entrant.is_player:
		draw_rect(rect, Color(CareerFifa.ROYAL, 0.85))
		draw_rect(Rect2(rect.position, Vector2(5.0, rect.size.y)), CareerFifa.CYAN)
	var lost: bool = winner >= 0 and winner != index
	var color: Color = CareerStyle.DIM if lost else CareerStyle.TEXT
	var text: String = ("%s%s" % [entrant.name, LocalText.message(" (you)") if entrant.is_player else ""]).to_upper()
	draw_string(_font, rect.position + Vector2(14.0, _baseline(rect)), text, HORIZONTAL_ALIGNMENT_LEFT, rect.size.x - 70.0, NAME_PX, color)
	draw_string(_font, rect.position + Vector2(rect.size.x - OVERALL_PX, _baseline(rect)), str(entrant.overall), HORIZONTAL_ALIGNMENT_LEFT, 40.0, NAME_PX, color)


static func _baseline(rect: Rect2) -> float:
	## Text baseline that centres NAME_PX type in an entry row.
	return rect.size.y * 0.5 + NAME_PX * 0.36


func _draw_mat_tag(box: Rect2) -> void:
	## Where the athlete's next bout is fought, on the edge of its box (operator
	## 18/12/2026: "às vezes eu não sei nem em qual mat lutar, isso tem que ficar na bracket").
	var mat: String = cup.mat_label()  # as the hall prints it, in any language
	if mat.is_empty():
		return
	var width: float = _font.get_string_size(mat, HORIZONTAL_ALIGNMENT_LEFT, -1, MAT_PX).x + 16.0
	var tag: Rect2 = Rect2(box.end.x - OVERALL_PX - width - 12.0, box.position.y - MAT_TAG_PX * 0.5, width, MAT_TAG_PX)  # clear of the overalls
	draw_rect(tag, CareerFifa.CYAN)
	draw_string(_font, tag.position + Vector2(8.0, MAT_TAG_PX * 0.5 + MAT_PX * 0.36), mat, HORIZONTAL_ALIGNMENT_LEFT, -1, MAT_PX, UiFocus.TEXT)
