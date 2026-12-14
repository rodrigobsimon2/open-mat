class_name InterviewWheel
extends Control
## The answers of an interview around a countdown dial (operator 13/12/2026: the Push Press
## interviews in the arena "precisam ter a hud semelhante ao nba2k": answers on plates beside a
## ring that runs out, the seconds in its middle). Two answers, left and right; the chosen
## plate is the cream one and the dial points at it. Under each plate, what the answer does.
## Example:
##   var wheel: InterviewWheel = InterviewWheel.new()
##   wheel.options = ["HUMBLE / RESPECTFUL", "CALLOUT / TRASH TALK"]
##   wheel.share = 0.5  # half of the time is left

const DIAL_RADIUS: float = 58.0
const RING_WIDTH: float = 10.0
const PLATE_SIZE: Vector2 = Vector2(430.0, 64.0)
const PLATE_GAP: float = 26.0
const NOTE_GAP: float = 10.0
## Lines of a note: the answer's words (up to three) and what its tone does.
const NOTE_LINES: int = 7
const WHEEL_SIZE: Vector2 = Vector2(2.0 * (PLATE_SIZE.x + PLATE_GAP + DIAL_RADIUS), 240.0)

## Left and right answers, already translated.
var options: PackedStringArray = []
## What each answer does, one line each.
var notes: PackedStringArray = []
var selected: int = 0
## 1 with all the time left, 0 when it ran out.
var share: float = 1.0
var seconds_left: float = 0.0


func _init() -> void:
	custom_minimum_size = WHEEL_SIZE
	size = WHEEL_SIZE
	mouse_filter = Control.MOUSE_FILTER_IGNORE


func plate_rect(index: int) -> Rect2:
	## The plate of an answer: 0 left of the dial, 1 right of it.
	var centre: Vector2 = Vector2(size.x * 0.5, DIAL_RADIUS + RING_WIDTH)
	var x: float = centre.x - DIAL_RADIUS - PLATE_GAP - PLATE_SIZE.x if index == 0 else centre.x + DIAL_RADIUS + PLATE_GAP
	return Rect2(Vector2(x, centre.y - PLATE_SIZE.y * 0.5), PLATE_SIZE)


func _draw() -> void:
	var centre: Vector2 = Vector2(size.x * 0.5, DIAL_RADIUS + RING_WIDTH)
	for index: int in range(mini(options.size(), 2)):
		_draw_plate(index)
	_draw_dial(centre)


func _draw_dial(centre: Vector2) -> void:
	draw_circle(centre, DIAL_RADIUS + RING_WIDTH * 0.5, UiTokens.PAPER)
	var ring: float = DIAL_RADIUS - RING_WIDTH * 0.5
	draw_arc(centre, ring, 0.0, TAU, 64, UiTokens.RULE, RING_WIDTH, true)
	var left: float = clampf(share, 0.0, 1.0)
	if left > 0.0:
		draw_arc(centre, ring, -PI * 0.5, -PI * 0.5 + TAU * left, 64, UiTokens.ACCENT, RING_WIDTH, true)
	# The dial points at the chosen answer.
	var toward: float = -1.0 if selected == 0 else 1.0
	var tip: Vector2 = centre + Vector2(toward * (DIAL_RADIUS + PLATE_GAP), 0.0)
	var base: Vector2 = centre + Vector2(toward * (DIAL_RADIUS + RING_WIDTH * 0.5), 0.0)
	draw_colored_polygon(PackedVector2Array([tip, base + Vector2(0.0, -12.0), base + Vector2(0.0, 12.0)]), UiTokens.ACCENT)
	var font: Font = UiTokens.figure_font(700)
	var figure: String = ":%02d" % ceili(maxf(seconds_left, 0.0))
	var width: float = font.get_string_size(figure, HORIZONTAL_ALIGNMENT_LEFT, -1, UiTokens.TITLE).x
	draw_string(font, centre + Vector2(-width * 0.5, UiTokens.TITLE * 0.35), figure, HORIZONTAL_ALIGNMENT_LEFT, -1, UiTokens.TITLE, UiTokens.INK)


func _draw_plate(index: int) -> void:
	var rect: Rect2 = plate_rect(index)
	var chosen: bool = index == selected
	draw_rect(rect, UiTokens.ACCENT if chosen else UiTokens.PAPER_2)
	if not chosen:
		draw_rect(rect, UiTokens.RULE, false, UiTokens.RULE_WIDTH)
	var font: Font = UiTokens.display_font(700)
	var baseline: Vector2 = rect.position + Vector2(0.0, rect.size.y * 0.5 + UiTokens.LEAD * 0.35)
	draw_string(font, baseline, options[index], HORIZONTAL_ALIGNMENT_CENTER, rect.size.x, UiTokens.LEAD, UiTokens.ACCENT_INK if chosen else UiTokens.INK)
	if index >= notes.size():
		return
	var note_at: Vector2 = Vector2(rect.position.x, rect.end.y + NOTE_GAP + UiTokens.CAPTION)
	draw_multiline_string(
		UiTokens.body_font(500), note_at, notes[index], HORIZONTAL_ALIGNMENT_CENTER, rect.size.x, UiTokens.CAPTION, NOTE_LINES,
		UiTokens.INK if chosen else UiTokens.INK_2
	)
