class_name GymHud
extends CanvasLayer
## What a strength session shows (GymSession), with no text (operator 17/12/2026: "muita
## poluição visual"): marks for the session's exercises done and, during an exercise, one
## bar with the repetitions as marks over it. The marker and the cream zone are GymReps'
## (where the repetition is and where the command is pressed); for the plank the marker is the
## body's sway and the zone the middle. DESIGN.md: graphite, cream for the target only.
## Example: hud.show_reps(reps)

const BAR: Rect2 = Rect2(560.0, 900.0, 800.0, 14.0)
const DONE_AT: Vector2 = Vector2(80.0, 70.0)

var bar: Bar
## The repetitions of the exercise under way, over the bar; the session's exercises done.
var rep_pips: TrainingPips
var done_pips: TrainingPips
## "○ STOP", under the bar while an exercise runs.
var stop_hint: RichTextLabel


class Bar:
	extends Control
	## Marker and zone along the bar, 0..1 (zone: its middle and half width).
	var marker: float = 0.0
	var zone: Vector2 = Vector2(0.5, 0.1)
	## A press just made: 1 = it counted (the zone lights), -1 = missed (the bar dims).
	var flash: int = 0

	func _draw() -> void:
		draw_rect(Rect2(Vector2.ZERO, size), UiTokens.ACCENT_MUTED.darkened(0.5) if flash < 0 else UiTokens.ACCENT_MUTED)
		var from: float = clampf(zone.x - zone.y, 0.0, 1.0)
		var to: float = clampf(zone.x + zone.y, 0.0, 1.0)
		var lit: Rect2 = Rect2(Vector2(from * size.x, 0.0), Vector2((to - from) * size.x, size.y))
		draw_rect(lit, UiTokens.INK if flash > 0 else UiTokens.ACCENT.darkened(0.5) if flash < 0 else UiTokens.ACCENT)
		if flash > 0:
			draw_rect(lit.grow(6.0), UiTokens.INK, false, 2.0)
		draw_rect(Rect2(Vector2(clampf(marker, 0.0, 1.0) * size.x - 3.0, -8.0), Vector2(6.0, size.y + 16.0)), UiTokens.INK)


func _ready() -> void:
	bar = Bar.new()
	bar.position = BAR.position
	bar.size = BAR.size
	bar.visible = false
	add_child(bar)
	rep_pips = TrainingPips.new()
	rep_pips.total = GymReps.REPS
	rep_pips.position = BAR.position + Vector2(0.0, -30.0)
	rep_pips.visible = false
	add_child(rep_pips)
	stop_hint = PadGlyphs.rich(LocalText.prompt("○  STOP"), 20, UiTokens.INK_2, BroadcastStyle.font(true), HORIZONTAL_ALIGNMENT_RIGHT)
	stop_hint.position = BAR.position + Vector2(BAR.size.x - 300.0, 28.0)
	stop_hint.size = Vector2(300.0, 36.0)
	stop_hint.visible = false
	add_child(stop_hint)
	done_pips = TrainingPips.new()
	done_pips.total = CareerTraining.SESSION_EXERCISES
	done_pips.position = DONE_AT
	add_child(done_pips)


func show_done(count: int) -> void:
	## Between exercises: only how many of the session's three are done.
	bar.visible = false
	rep_pips.visible = false
	stop_hint.visible = false
	done_pips.show_done(count)


func show_reps(reps: GymReps) -> void:
	bar.visible = true
	stop_hint.visible = true
	bar.marker = reps.marker
	bar.zone = reps.zone
	bar.flash = 0 if reps.flash_sec <= 0.0 else 1 if reps.flash_hit else -1
	bar.queue_redraw()
	rep_pips.visible = true
	# One mark a repetition that counted: the exercise ends at the sixth (operator
	# 18/12/2026: "normalmente para em 6, se for isso, deixe 6 quadradinhos só"). A miss
	# dims the bar and costs grade, with no mark of its own.
	rep_pips.total = GymReps.REPS
	rep_pips.show_marks(PackedInt32Array())
	rep_pips.show_done(reps.scores.size())


func show_balance(balance: GymBalance) -> void:
	bar.visible = true
	stop_hint.visible = true
	bar.marker = 0.5 + balance.offset * 0.5
	bar.zone = Vector2(0.5, GymBalance.SAFE * 0.5)
	bar.flash = 0
	bar.queue_redraw()
	rep_pips.visible = true
	rep_pips.total = int(GymBalance.HOLD_SEC / GymBalance.MARK_SEC)
	rep_pips.show_marks(balance.marks)
