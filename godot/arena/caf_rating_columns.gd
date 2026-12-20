class_name CafRatingColumns
extends Control
## The 13 career ratings of the New Career build as vertical segmented columns
## (operator 30/11/2026: "atributos tipo nba2k em colunas", adapted to the
## broadcast look). Each column: STARTING LEVEL / CAP on top, a bar cut into
## segments of 3 rating points (the fill itself is exact, so +1 shows), yellow
## up to the rating, green for what the body adds and
## red for what it takes (against the same style at 155 lb / 185 cm), grey room
## up to the cap and a white line at the cap. Columns are grouped under
## PHYSICAL, CLINCH, TAKEDOWN, GROUND TOP, GROUND BOTTOM and SUBMISSION.
## Example: columns.show_ratings(profile.ratings(), profile.ratings(true), caps)

const POINTS_PER_SEGMENT: int = 3
const SEGMENTS: int = 33
const GROUP_GAP: float = 22.0
const BAR_WIDTH: float = 46.0
const NUMBER_TOP: float = 6.0
const BARS_TOP: float = 64.0
const BARS_HEIGHT: float = 290.0
## Hallmark redesign (07/12/2026): desk tokens; the cream scorecard marks
## the chosen column and the points not confirmed yet.
const LEVEL: Color = UiTokens.INK_2
const GAIN: Color = UiTokens.SUCCESS
const LOSS: Color = UiTokens.ERROR
const PENDING: Color = UiTokens.ACCENT
const ROOM: Color = Color(UiTokens.INK, 0.24)
const EMPTY: Color = Color(UiTokens.INK, 0.06)
const MUTED: Color = UiTokens.MUTED
const BACKDROP: Color = Color(UiTokens.PAPER_2, 0.92)
const GAP_PX: float = 3.0
const GAP_COLOR: Color = UiTokens.PAPER_2
const GROUP_NAMES: Dictionary = {
	"physical": "PHYSICAL", "clinch": "CLINCH", "takedown": "TAKEDOWN",
	"top": "GROUND TOP", "bottom": "GROUND BOTTOM", "submission": "SUBMISSION",
}

var ratings: Dictionary = {}
var neutral: Dictionary = {}
var caps: Dictionary = {}
## Rating key -> the highest cap the body allows (the build screen); a dashed line.
var body_max: Dictionary = {}
## Rating key -> points bought but not confirmed yet (career spend screen),
## drawn in PENDING on top of the rating.
var pending: Dictionary = {}
## Rating key framed in cyan (the career's spend screen); "" frames none.
var selected: String = ""


static func groups() -> Array:
	## [[group id, [rating keys]], ...] left to right.
	var out: Array = [["physical", CafArchetype.PHYSICAL]]
	for area: String in CafArchetype.SKILL_AREAS:
		out.append([area, PackedStringArray([area + "_offense", area + "_defense"])])
	return out


static func column_label(key: String) -> String:
	if CafArchetype.PHYSICAL_LABELS.has(key):
		return String(CafArchetype.PHYSICAL_LABELS[key])
	return key.get_slice("_", 1).to_upper()


func show_ratings(current: Dictionary, body_neutral: Dictionary, ceilings: Dictionary) -> void:
	ratings = current
	neutral = body_neutral
	caps = ceilings
	queue_redraw()


func column_width() -> float:
	var count: int = CafArchetype.PHYSICAL.size() + CafArchetype.SKILL_AREAS.size() * 2
	return (size.x - GROUP_GAP * (groups().size() - 1)) / count


func column_centers() -> Dictionary:
	## Rating key -> x of its column centre.
	var out: Dictionary = {}
	var x: float = 0.0
	var width: float = column_width()
	for group: Array in groups():
		for key: String in group[1]:
			out[key] = x + width * 0.5
			x += width
		x += GROUP_GAP
	return out


func point_color(point: int, key: String) -> Color:
	## Colour of the bar at rating `point` (0 = bottom) of a column.
	var rating: int = int(ratings.get(key, 0))
	var base: int = int(neutral.get(key, rating))
	if point < rating and point >= rating - int(pending.get(key, 0)):
		return PENDING
	if point < mini(rating, base):
		return LEVEL
	if point < rating:
		return GAIN
	if point < base:
		return LOSS
	return ROOM if point < int(caps.get(key, 0)) else EMPTY


func value_y(value: float) -> float:
	return BARS_TOP + BARS_HEIGHT - value / (SEGMENTS * POINTS_PER_SEGMENT) * BARS_HEIGHT


func _draw() -> void:
	var font: Font = UiTokens.display_font(700)
	var body: Font = UiTokens.body_font(600)
	draw_rect(Rect2(Vector2.ZERO, size), BACKDROP)
	var centers: Dictionary = column_centers()
	var step: float = BARS_HEIGHT / SEGMENTS
	var bottom: float = BARS_TOP + BARS_HEIGHT
	for key: String in centers:
		var x: float = centers[key]
		var rating: int = int(ratings.get(key, 0))
		var change: int = rating - int(neutral.get(key, rating))
		var number_color: Color = UiTokens.INK if change == 0 else (GAIN if change > 0 else LOSS)
		var held_points: int = int(pending.get(key, 0))
		if held_points > 0:
			number_color = PENDING
		if body_max.has(key):
			# The build: where he starts, then the cap he chose of what the body allows.
			_centered(font, "%d" % rating, Vector2(x, NUMBER_TOP + 24.0), 26, number_color)
			_centered(body, "%d / %d" % [int(caps.get(key, 0)), int(body_max[key])], Vector2(x, NUMBER_TOP + 46.0), 16, UiTokens.MUTED)
		else:
			_centered(font, "%d" % rating, Vector2(x - 14.0, NUMBER_TOP + 24.0), 26, number_color)
			_centered(font, "/ %d" % int(caps.get(key, 0)), Vector2(x + 20.0, NUMBER_TOP + 24.0), 18, UiTokens.MUTED)
		if change != 0:
			_centered(font, "%+d" % change, Vector2(x, NUMBER_TOP + 48.0), 16, number_color)
		var left: float = x - BAR_WIDTH * 0.5
		var base: int = int(neutral.get(key, rating))
		var cap: int = int(caps.get(key, 0))
		var top_point: int = SEGMENTS * POINTS_PER_SEGMENT
		var held: int = rating - int(pending.get(key, 0))
		var marks: Array[int] = [0, mini(rating, base), held, rating, base, cap, top_point]
		marks.sort()
		for index: int in range(marks.size() - 1):
			if marks[index + 1] > marks[index]:
				var y_top: float = value_y(marks[index + 1])
				draw_rect(Rect2(left, y_top, BAR_WIDTH, value_y(marks[index]) - y_top), point_color(marks[index], key))
		for index: int in range(1, SEGMENTS):
			draw_rect(Rect2(left, bottom - index * step - GAP_PX * 0.5, BAR_WIDTH, GAP_PX), GAP_COLOR)
		if held_points > 0:
			_frame_pending(left, held, rating)
		var cap_y: float = value_y(cap)
		draw_line(Vector2(x - BAR_WIDTH * 0.5 - 6.0, cap_y), Vector2(x + BAR_WIDTH * 0.5 + 6.0, cap_y), UiTokens.INK, 2.0)
		if body_max.has(key):
			var max_y: float = value_y(int(body_max[key]))
			draw_dashed_line(Vector2(x - BAR_WIDTH * 0.5 - 6.0, max_y), Vector2(x + BAR_WIDTH * 0.5 + 6.0, max_y), UiTokens.MUTED, 1.0, 4.0)
		var chosen: bool = key == selected
		_centered(body, LocalText.label(column_label(key)), Vector2(x, bottom + 26.0), 15, UiFocus.COLOR if chosen else UiTokens.INK)
		if chosen:
			var half: float = column_width() * 0.5 - 2.0
			draw_rect(Rect2(x - half, 2.0, half * 2.0, bottom + 34.0), UiFocus.COLOR, false, 3.0)
	var width: float = column_width()
	for group: Array in groups():
		var keys: PackedStringArray = group[1]
		var left: float = float(centers[keys[0]]) - width * 0.5 + 6.0
		var right: float = float(centers[keys[keys.size() - 1]]) + width * 0.5 - 6.0
		draw_rect(Rect2(left, bottom + 40.0, right - left, 1.0), UiTokens.RULE)
		_centered(body, LocalText.label(String(GROUP_NAMES[group[0]])), Vector2((left + right) * 0.5, bottom + 66.0), 17, MUTED)


func _frame_pending(left: float, from_point: int, to_point: int) -> void:
	## A cyan frame around the unconfirmed points, at least 10 px tall so +1 shows.
	var y_top: float = value_y(to_point)
	var height: float = maxf(value_y(from_point) - y_top, 10.0)
	draw_rect(Rect2(left - 4.0, y_top - 2.0, BAR_WIDTH + 8.0, height + 4.0), PENDING, false, 3.0)


func _centered(font: Font, text: String, baseline: Vector2, font_size: int, color: Color) -> void:
	var width: float = font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size).x
	draw_string(font, Vector2(baseline.x - width * 0.5, baseline.y), text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size, color)
