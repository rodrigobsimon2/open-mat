extends SceneTree
## R2 with RS against Red's move, tick by tick in real time (operator 29/12/2026, on the lesson of it:
## "tá bem difícil de completar essa aula, eu mesmo consegui fazer 1x há muito tempo"): the lesson
## with the reaction of a person, and the two buttons a little apart in a bout.
## Run with: ./tools/godot_test run_reversal_tests

const PRACTICE_PAD: Script = preload("res://tests/practice_pad.gd")
const BLOCK: String = "grapple_block"
const NEVER: int = -1000

var _arena: GrapplingArena
var _coach: PracticeCoach
var _pad: PRACTICE_PAD
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	Engine.max_physics_steps_per_frame = 1  # a busy computer runs it slower, never two ticks at once
	_arena = (
		(load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	)
	_arena.practice = true
	_arena.opponent_ai = false
	root.add_child(_arena)
	_coach = _arena.coach
	_coach.progress = PracticeProgress.new("")
	_pad = PRACTICE_PAD.new(_arena, _coach)
	await physics_frame
	await _test_the_lesson()
	_coach.select(PracticeLessons.index(PracticeLessons.FREE))
	await _test_at_full_speed()
	_arena.free()
	_expect(Engine.time_scale == 1.0, "leaving the lesson leaves nothing in slow motion")
	print("Godot reversal tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _red_moves(block_tick: int, stick_tick: int, ticks: int) -> Dictionary:
	## Red tries the mount; R2 goes down and RS up at those ticks after it starts, RS for four of
	## them. What came of it, and the slowest the game ran.
	_arena.trigger_red_action("major")
	var seen: Dictionary = {"slot": "", "slowest": 1.0, "said": ""}
	for tick: int in ticks:
		await process_frame  # as from a real pad, between two ticks
		if tick == block_tick:
			_pad.press(BLOCK, true)
		if tick == block_tick + 6:
			_pad.press(BLOCK, false)
		PhonePad.right = Vector2.UP if tick in range(stick_tick, stick_tick + 4) else Vector2.ZERO
		await physics_frame
		seen["slowest"] = minf(seen["slowest"], Engine.time_scale)
		if _arena.pending_slot in [TransitionDefense.BLOCK_SLOT, TransitionDefense.REVERSAL_SLOT]:
			seen["slot"] = _arena.pending_slot
			seen["said"] = _coach.card.status.text
	_pad.press(BLOCK, false)
	PhonePad.right = Vector2.ZERO
	return seen


func _test_the_lesson() -> void:
	## People take from 0.25 to 0.7 s to see it and press, and never both at the same tick.
	for reaction: Array in [[15, 15], [24, 28], [36, 31], [44, 44]]:
		_coach.select(PracticeLessons.index("reverse"))
		await physics_frame
		var seen: Dictionary = await _red_moves(reaction[0], reaction[1], 60)
		_expect(
			seen["slot"] == TransitionDefense.REVERSAL_SLOT,
			"R2 %d and RS %d ticks after the start reverse it (%s)" % (reaction + [seen["slot"]])
		)
		_expect(seen["slowest"] == PracticeCoach.SLOW, "in slow motion")
		_expect(Engine.time_scale == 1.0, "and at full speed again after the answer")
	await _wait_for_the_count()
	_expect(_coach.reps == 1 and _arena.blue_track == "A", "it counts, with Blue on top")
	_coach.select(PracticeLessons.index("reverse"))
	await physics_frame
	var blocked: Dictionary = await _red_moves(24, NEVER, 60)
	_expect(
		(
			blocked["slot"] == TransitionDefense.BLOCK_SLOT
			and "only blocked" in _coach.card.status.text
			and _coach.reps == 0
		),
		"R2 alone is told apart: %s" % _coach.card.status.text
	)


func _wait_for_the_count() -> void:
	for _tick: int in 240:
		if _coach.reps > 0:
			return
		await physics_frame


func _test_at_full_speed() -> void:
	## A bout keeps its short window; the two buttons may come a tenth of a second apart, and as
	## much before it.
	for each: Array in [
		[6, 6, "reversal"],
		[6, 10, "reversal"],
		[9, 4, "reversal"],
		[1, 1, "reversal"],
		[1, 6, "reversal"],
		[6, NEVER, "block"],
		[6, 14, "block"],
		[17, 17, "block"],
		[NEVER, 6, ""],
	]:
		PracticeDrills.stage(_arena, "GROUND_SIDECTRL", true, 1.0, "", false)
		await physics_frame
		var seen: Dictionary = await _red_moves(each[0], each[1], 26)
		_expect(
			seen["slot"] == each[2],
			"R2 at %d and RS at %d: '%s' (%s)" % [each[0], each[1], each[2], seen["slot"]]
		)
		_expect(seen["slowest"] == 1.0, "a bout has no slow motion")
