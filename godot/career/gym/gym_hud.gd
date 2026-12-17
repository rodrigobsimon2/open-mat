class_name GymHud
extends CanvasLayer
## What a strength session shows (GymSession): the block's three exercises with the grade
## of each one done, and, during an exercise, one bar. For repetitions the marker runs
## with the clip and the cream zone is the top, where R2 is let go; for the plank the
## marker is the body's sway and the zone the middle. DESIGN.md: graphite, cream for the
## target only.
## Example: hud.show_reps(reps, rig.current_position())

const BAR: Rect2 = Rect2(560.0, 930.0, 800.0, 14.0)
const PLAN_AT: Vector2 = Vector2(80.0, 70.0)
const LINE_M: float = 40.0
const FLASH_SEC: float = 0.7

var plan: VBoxContainer
var counter: Label
var verdict: Label
var bar: Bar
var _flash_left: float = 0.0


class Bar:
	extends Control
	## Marker and zone along the bar, 0..1 (zone: its middle and half width).
	var marker: float = 0.0
	var zone: Vector2 = Vector2(0.5, 0.1)

	func _draw() -> void:
		draw_rect(Rect2(Vector2.ZERO, size), UiTokens.ACCENT_MUTED)
		var from: float = clampf(zone.x - zone.y, 0.0, 1.0)
		var to: float = clampf(zone.x + zone.y, 0.0, 1.0)
		draw_rect(Rect2(Vector2(from * size.x, 0.0), Vector2((to - from) * size.x, size.y)), UiTokens.ACCENT)
		draw_rect(Rect2(Vector2(clampf(marker, 0.0, 1.0) * size.x - 3.0, -8.0), Vector2(6.0, size.y + 16.0)), UiTokens.INK)


func _ready() -> void:
	plan = VBoxContainer.new()
	plan.position = PLAN_AT
	add_child(plan)
	bar = Bar.new()
	bar.position = BAR.position
	bar.size = BAR.size
	bar.visible = false
	add_child(bar)
	counter = UiTokens.head("", UiTokens.TITLE, UiTokens.INK)
	counter.position = BAR.position + Vector2(0.0, -64.0)
	add_child(counter)
	verdict = UiTokens.head("", UiTokens.TITLE, UiTokens.ACCENT)
	verdict.position = BAR.position + Vector2(BAR.size.x - 220.0, -64.0)
	verdict.size.x = 220.0
	verdict.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	add_child(verdict)


func _process(delta: float) -> void:
	_flash_left = maxf(_flash_left - delta, 0.0)
	verdict.visible = _flash_left > 0.0


func show_plan(exercises: PackedStringArray, grades: Dictionary) -> void:
	## The session's exercises, each with its grade once done.
	bar.visible = false
	counter.text = ""
	for child: Node in plan.get_children():
		plan.remove_child(child)
		child.queue_free()
	plan.add_child(UiTokens.head(LocalText.label("STRENGTH SESSION"), UiTokens.TITLE, UiTokens.INK))
	for id: String in exercises:
		plan.add_child(UiTokens.text(plan_line(id, grades), UiTokens.LEAD, UiTokens.INK if not grades.has(id) else UiTokens.INK_2))
	if grades.size() < CareerTraining.SESSION_EXERCISES:
		plan.add_child(UiTokens.text(LocalText.message("CHOOSE %d EXERCISES") % (CareerTraining.SESSION_EXERCISES - grades.size()), UiTokens.LEAD, UiTokens.INK_2))


static func plan_line(id: String, grades: Dictionary) -> String:
	## plan_line("squat", {"squat": 0.82}) -> "BACK SQUAT · 82%"; not done yet -> "BACK SQUAT"
	var name: String = LocalText.label(str(CareerTraining.EXERCISES[id][0]))
	return name if not grades.has(id) else "%s · %d%%" % [name, roundi(float(grades[id]) * 100.0)]


func show_exercise(id: String) -> void:
	counter.text = LocalText.label(str(CareerTraining.EXERCISES[id][0]))


func show_reps(reps: GymReps, position_sec: float) -> void:
	bar.visible = true
	bar.marker = position_sec / reps.length_sec
	bar.zone = Vector2(reps.peak, GymReps.WINDOW_SEC / reps.length_sec)
	bar.queue_redraw()
	counter.text = LocalText.message("REP %d / %d") % [mini(reps.scores.size() + 1, GymReps.REPS), GymReps.REPS]


func show_balance(balance: GymBalance) -> void:
	bar.visible = true
	bar.marker = 0.5 + balance.offset * 0.5
	bar.zone = Vector2(0.5, GymBalance.SAFE * 0.5)
	bar.queue_redraw()
	counter.text = LocalText.message("%d S") % ceili(GymBalance.HOLD_SEC - balance.elapsed)


func flash(score: float) -> void:
	## The repetition just scored, for FLASH_SEC.
	verdict.text = "%d%%" % roundi(score * 100.0)
	_flash_left = FLASH_SEC
