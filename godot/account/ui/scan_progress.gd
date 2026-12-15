class_name ScanProgress
extends Control
## The wait for a scan (operator 15/12/2026: "melhore a tela de espera do scan do jogo
## colocando uma barra de progresso"): the stage, its clock, one bar over the four stages
## and the list of them. Photos are counted by the server. Queue and processing have no
## count, so there the bar follows the usual time and slows down when it runs out: it
## never reaches the end before the scan does.
## Example: progress.enter("processing", started); progress.photos(12, 21)

## Stage -> [share of the bar when it begins, usual seconds].
const STAGES: Dictionary = {
	"uploading": [0.0, 45.0], "queued": [0.28, 8.0], "processing": [0.34, 50.0], "downloading": [0.95, 4.0],
}
const ORDER: PackedStringArray = ["uploading", "queued", "processing", "downloading"]
const TITLES: Dictionary = {
	"uploading": "Receiving photos", "queued": "In the queue", "processing": "Building the face", "downloading": "Downloading",
}
const WIDTH: float = 760.0
const HEIGHT: float = 312.0
const BAR: Rect2 = Rect2(0.0, 56.0, WIDTH, 12.0)
const ROW_TOP: float = 106.0
const ROW_STEP: float = 46.0
const MARK: float = 14.0
## The share of a stage the usual time fills; the rest is for a slow one.
const USUAL_SHARE: float = 0.85

var stage: String = ""
## Unix time the stage began.
var since: float = 0.0
var received: int = -1
var required: int = 21
var shown: float = 0.0
## The clock, replaced in tests.
var now: Callable = Time.get_unix_time_from_system


func _init() -> void:
	custom_minimum_size = Vector2(WIDTH, HEIGHT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE


func restart() -> void:
	## Another scan on the same screen.
	stage = ""
	received = -1
	shown = 0.0
	queue_redraw()


func enter(next: String, started: float = -1.0) -> void:
	## A stage already on screen keeps its clock. Example: enter("queued")
	if next == stage or not STAGES.has(next):
		return
	stage = next
	since = started if started >= 0.0 else float(now.call())
	queue_redraw()


func photos(count: int, total: int) -> void:
	received = count
	required = maxi(total, 1)
	queue_redraw()


func elapsed() -> float:
	return maxf(float(now.call()) - since, 0.0)


func target() -> float:
	## Where the bar is going, 0..1.
	if stage.is_empty():
		return 0.0
	var index: int = ORDER.find(stage)
	var from: float = STAGES[stage][0]
	var to: float = STAGES[ORDER[index + 1]][0] if index + 1 < ORDER.size() else 1.0
	var inside: float = timed(elapsed(), STAGES[stage][1])
	if stage == "uploading" and received >= 0:
		inside = clampf(float(received) / required, 0.0, 1.0)
	return lerpf(from, to, inside)


static func timed(seconds: float, usual: float) -> float:
	## Even pace up to the usual time, then ever slower. Example: timed(50.0, 50.0) -> 0.85
	if seconds <= usual:
		return USUAL_SHARE * seconds / usual
	return USUAL_SHARE + (1.0 - USUAL_SHARE) * (1.0 - exp(-(seconds - usual) / usual)) * 0.95


func left_text() -> String:
	## What is still to wait, in steps of 5 s: an estimate, never a countdown to the second.
	if stage == "uploading":
		return LocalText.message("%d of %d") % [mini(received, required), required] if received >= 0 else ""
	if stage == "downloading":
		return ""
	var left: float = float(STAGES[stage][1]) - elapsed()
	if stage == "queued":
		left += float(STAGES["processing"][1])
	if left <= 2.5:
		return LocalText.message("Taking longer than usual")
	return LocalText.message("About %d s left") % (ceili(left / 5.0) * 5)


static func clock(seconds: float) -> String:
	## Example: clock(75.0) -> "1:15"
	return "%d:%02d" % [int(seconds) / 60, int(seconds) % 60]


func _process(delta: float) -> void:
	var goal: float = target()
	# The bar only goes forward, and glides: polls arrive seconds apart.
	shown = goal if UiTokens.reduce_motion() else maxf(shown, CafSliderTrack.glide(shown, goal, delta * 0.2))
	queue_redraw()


func _draw() -> void:
	if stage.is_empty():
		return
	var head: Font = UiTokens.display_font()
	var figures: Font = UiTokens.figure_font()
	draw_string(head, Vector2(0.0, 34.0), LocalText.label(TITLES[stage]), HORIZONTAL_ALIGNMENT_LEFT, WIDTH * 0.7, UiTokens.TITLE, UiTokens.INK)
	draw_string(figures, Vector2(WIDTH - 200.0, 34.0), clock(elapsed()), HORIZONTAL_ALIGNMENT_RIGHT, 200.0, UiTokens.LEAD, UiTokens.INK_2)
	_draw_bar()
	var current: int = ORDER.find(stage)
	for index: int in ORDER.size():
		_draw_row(index, current)


func _draw_bar() -> void:
	draw_rect(BAR, UiTokens.PAPER_3)
	draw_rect(Rect2(BAR.position, Vector2(BAR.size.x * clampf(shown, 0.0, 1.0), BAR.size.y)), UiTokens.INK)
	for name: String in ORDER.slice(1):
		draw_rect(Rect2(BAR.size.x * float(STAGES[name][0]) - 1.0, BAR.position.y, 2.0, BAR.size.y), UiTokens.PAPER)


func _draw_row(index: int, current: int) -> void:
	var name: String = ORDER[index]
	var base: float = ROW_TOP + index * ROW_STEP + 22.0
	var done: bool = index < current
	var ink: Color = UiTokens.INK if index == current else UiTokens.INK_2 if done else UiTokens.MUTED
	var mark: Rect2 = Rect2(0.0, base - MARK - 1.0, MARK, MARK)
	if done:
		draw_polyline(PackedVector2Array([mark.position + Vector2(0.0, 7.0), mark.position + Vector2(5.0, 13.0), mark.position + Vector2(15.0, 1.0)]), ink, 3.0, true)
	elif index == current:
		draw_rect(mark, ink)
	else:
		draw_rect(mark, ink, false, 2.0)
	draw_string(UiTokens.body_font(), Vector2(34.0, base), LocalText.label(TITLES[name]), HORIZONTAL_ALIGNMENT_LEFT, WIDTH * 0.6, UiTokens.BODY, ink)
	var note: String = left_text() if index == current else ""
	if not note.is_empty():
		draw_string(UiTokens.figure_font(), Vector2(WIDTH - 360.0, base), note, HORIZONTAL_ALIGNMENT_RIGHT, 360.0, UiTokens.BODY, ink)
