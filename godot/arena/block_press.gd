class_name BlockPress
extends RefCounted
## The player's R2, and R2 with RS, against a move of Red's. The reversal asks for both together in
## the first half of the block's window, a sixth of a second: read tick by tick, R2 one tick before RS
## was only a block and the pair a little early was only a hold (operator 29/12/2026, on the lesson of
## it: "tá bem difícil de completar essa aula, eu mesmo consegui fazer 1x há muito tempo").
## So the two may come TOGETHER_TICKS apart, in any order, and that much before the window opens.
## What the reversal costs and when its window shuts stay with TransitionDefense.
## Example, each tick of ArenaControls.poll:
##   arena.block_press.listen(arena, rs.length() >= ArenaControls.REVERSAL_STICK)
##   if arena.block_press.answers(arena): return

## A tenth of a second. Calibration.
const TOGETHER_TICKS: int = 6

## Ticks for which the last press of R2 and the last push of RS still count.
var _pressed: int = 0
var _pushed: int = 0
## Ticks left for RS to join an R2 pressed in time to reverse.
var _waiting: int = 0


func listen(arena: GrapplingArena, pushed: bool) -> void:
	if not arena.is_transitioning:
		_waiting = 0
	var pressed: bool = Input.is_action_just_pressed(PositionHold.BUTTON_ACTION)
	_pressed = TOGETHER_TICKS if pressed else maxi(0, _pressed - 1)
	_pushed = TOGETHER_TICKS if pushed else maxi(0, _pushed - 1)


func answers(arena: GrapplingArena) -> bool:
	## True while the press decides what happens to Red's move: a tap in the window, R2 held from
	## before it, or R2 and RS together.
	if not arena.transition_by_red:
		_waiting = 0
		return false
	if _waiting > 0:
		_wait_for_the_stick(arena)
		return true
	if not TransitionDefense.window_open(arena) or not _asked(arena):
		return false
	if _pushed > 0 or not TransitionDefense.can_reverse(arena):
		_spend(arena, _pushed > 0)
	else:
		_waiting = _pressed
	return true


func _asked(arena: GrapplingArena) -> bool:
	if Input.is_action_just_pressed(PositionHold.BUTTON_ACTION):
		return true
	if _pressed == 0:
		return false
	var held: bool = PositionHold.blocks(PositionHold.pressed(), arena.pending_from, true, true)
	return held or (_pushed > 0 and TransitionDefense.can_reverse(arena))


func _wait_for_the_stick(arena: GrapplingArena) -> void:
	if _pushed > 0:
		_spend(arena, true)
		return
	_waiting -= 1
	if _waiting == 0:
		_spend(arena, false)


func _spend(arena: GrapplingArena, reverse: bool) -> void:
	var in_time: bool = _waiting > 0
	_pressed = 0
	_pushed = 0
	_waiting = 0
	TransitionDefense.press(arena, reverse, in_time)
