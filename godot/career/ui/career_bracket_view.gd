class_name CareerBracketView
extends Control
## Elimination tree of a CareerTournament: one column per round (round of 16 /
## quarterfinals -> final -> champion), a box per bout with both names and
## overalls, the winner in white and the loser dimmed, bouts not yet fought as
## TBD. The player's entries are blue with a red edge (their path).
## Example: add_child(CareerBracketView.create(cup, Vector2(1180, 760)))

const BOX_HEIGHT: float = 64.0
const COLUMN_GAP: float = 34.0

var cup: CareerTournament
var _font: Font


static func create(tournament: CareerTournament, size_px: Vector2) -> CareerBracketView:
	var view: CareerBracketView = CareerBracketView.new()
	view.cup = tournament
	view.custom_minimum_size = size_px
	view.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return view


func _ready() -> void:
	_font = BroadcastStyle.font(true)


func columns() -> int:
	return int(round(log(float(cup.rounds[0].size())) / log(2.0))) + 1


func _draw() -> void:
	if cup == null:
		return
	var count: int = columns()
	var width: float = (size.x - COLUMN_GAP * (count - 1)) / count
	for column: int in range(count):
		var slots: int = cup.rounds[0].size() >> column
		var x: float = column * (width + COLUMN_GAP)
		var title: String = _column_title(slots)
		draw_string(_font, Vector2(x, 20.0), title, HORIZONTAL_ALIGNMENT_LEFT, width, 18, CareerStyle.MUTED)
		for pair: int in range(maxi(1, slots / 2)):
			_draw_bout(column, pair, slots, Rect2(x, 0.0, width, size.y))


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
	return "ROUND OF %d" % slots


func _draw_bout(column: int, pair: int, slots: int, area: Rect2) -> void:
	var rows: int = maxi(1, slots / 2)
	var band: float = (area.size.y - 36.0) / rows
	var y: float = 36.0 + band * pair + (band - BOX_HEIGHT) * 0.5
	var box: Rect2 = Rect2(area.position.x, y, area.size.x, BOX_HEIGHT if slots > 1 else BOX_HEIGHT * 0.5)
	draw_rect(box, CareerStyle.PANEL_SOLID)
	draw_rect(box, CareerStyle.BORDER, false, 1.0)
	var entries: PackedInt32Array = PackedInt32Array([_entrant_at(column, 0)])
	if slots > 1:
		entries = PackedInt32Array([_entrant_at(column, pair * 2), _entrant_at(column, pair * 2 + 1)])
	var winner: int = cup.winner_of(column, pair * 2) if slots > 1 else entries[0]
	for line: int in range(entries.size()):
		_draw_entry(entries[line], winner, Rect2(box.position + Vector2(0, line * BOX_HEIGHT * 0.5), Vector2(box.size.x, BOX_HEIGHT * 0.5)))


func _entrant_at(column: int, slot: int) -> int:
	if column >= cup.rounds.size():
		return -1
	var alive: PackedInt32Array = cup.rounds[column]
	return alive[slot] if slot < alive.size() else -1


func _draw_entry(index: int, winner: int, rect: Rect2) -> void:
	if index < 0:
		draw_string(_font, rect.position + Vector2(12.0, 22.0), "TBD", HORIZONTAL_ALIGNMENT_LEFT, rect.size.x - 20.0, 17, CareerStyle.DIM)
		return
	var entrant: CareerTournament.Entrant = cup.entrants[index]
	if entrant.is_player:
		draw_rect(rect, Color(CareerStyle.BLUE, 0.55))
		draw_rect(Rect2(rect.position, Vector2(5.0, rect.size.y)), CareerStyle.FOCUS)
	var lost: bool = winner >= 0 and winner != index
	var color: Color = CareerStyle.DIM if lost else CareerStyle.TEXT
	var text: String = "%s%s" % [entrant.name.to_upper(), " (YOU)" if entrant.is_player else ""]
	draw_string(_font, rect.position + Vector2(12.0, 22.0), text, HORIZONTAL_ALIGNMENT_LEFT, rect.size.x - 60.0, 17, color)
	draw_string(_font, rect.position + Vector2(rect.size.x - 40.0, 22.0), str(entrant.overall), HORIZONTAL_ALIGNMENT_LEFT, 36.0, 17, color)
