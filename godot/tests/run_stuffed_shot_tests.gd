extends SceneTree
## A takedown finished after the sprawl scores, a fall out of a standing submission does not
## (operator 29/12/2026), on the three boards and in the judges' count.
## Run with: ./tools/godot_test run_stuffed_shot_tests

const FRAME: float = 1.0 / 60.0
const SPRAWL: String = "GROUND_SPRAWLNORMAL"

var _passed: int = 0
var _failures: int = 0
var _serial: int = 0


func _init() -> void:
	_test_who_is_owed()
	for board: String in ["ibjjf", "opens", "adcc"]:
		_test_finished_shot(board)
		_test_only_the_shooter(board)
		_test_standing_submission(board)
	print("Godot stuffed shot tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: " + message)


func _board(kind: String) -> RefCounted:
	if kind == "adcc":
		var match_card: AdccMatch = AdccMatch.new()
		match_card.set_stage(AdccMatch.Stage.POINTS)
		return match_card
	return IbjjfMatch.new() if kind == "ibjjf" else OpensMatch.new()


func _go(
	board: RefCounted, state: String, top: int, initiator: int, seconds: float, attacker: int = -1
) -> void:
	## A position held for a while; every call is a new move of `initiator`.
	_serial += 1
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = state
	sample.blue_top = top == 0
	sample.initiator = initiator
	sample.serial = _serial
	sample.attacker = attacker
	for _frame: int in roundi(seconds / FRAME):
		board.observe(sample, FRAME)


func _points(board: RefCounted, fighter: int) -> int:
	return int(board.cards[fighter].points)


func _test_who_is_owed() -> void:
	var shot: StuffedShot = StuffedShot.new()
	shot.note("NEUTRAL", SPRAWL, 0, 1)
	_expect(
		shot.shooter == 0 and shot.lands(SPRAWL, "GROUND_SIDECTRL", 0, 0),
		"blue shot, red sprawled, blue turns it: his takedown"
	)
	_expect(not shot.lands(SPRAWL, "GROUND_BACKSIDECTRL", 1, 1), "red going behind is not blue's")
	_expect(not shot.lands(SPRAWL, "NEUTRAL", 0, 0), "standing up is no takedown")
	shot.note(SPRAWL, "GROUND_SIDECTRL", 0, 0)
	_expect(shot.shooter == -1, "once somebody leaves the front headlock the shot is over")
	shot.note("CLINCH_L_SCT", SPRAWL, 0, 0)
	_expect(shot.shooter == -1, "whoever snaps the other down shot nothing")
	shot.note("NEUTRAL", SPRAWL, 1, 0)
	shot.note("SUBMIT_GUILLOTINE", SPRAWL, 0, 0)
	_expect(shot.shooter == 1, "a choke that failed leaves things as they were")


func _test_finished_shot(kind: String) -> void:
	var worth: Array = {"ibjjf": [2, 2], "opens": [2, 2], "adcc": [2, 4]}[kind]  # into guard, past it
	for case: Array in [["GROUND_OPENGUARD", worth[0]], ["GROUND_SIDECTRL", worth[1]]]:
		for shooter: int in [0, 1]:
			var board: RefCounted = _board(kind)
			_go(board, "NEUTRAL", 0, 1 - shooter, 0.5)
			_go(board, SPRAWL, 1 - shooter, shooter, 1.0)
			_expect(
				_points(board, 0) + _points(board, 1) == 0,
				"%s: the sprawl itself scores nothing" % kind
			)
			_go(board, case[0], shooter, shooter, 3.2)
			var got: int = _points(board, shooter)
			_expect(
				got == int(case[1]) and _points(board, 1 - shooter) == 0,
				"%s: the shot finished in %s gives %d points (%d)" % [kind, case[0], case[1], got]
			)
			_expect(
				"TAKEDOWN" in str(board.last_call),
				"%s: and it is called a takedown (%s)" % [kind, board.last_call]
			)


func _test_only_the_shooter(kind: String) -> void:
	var board: RefCounted = _board(kind)
	_go(board, "CLINCH_L_SCT", 0, 0, 0.5)
	_go(board, SPRAWL, 0, 0, 1.0)  # blue snapped red down
	_go(board, "GROUND_SIDECTRL", 1, 1, 3.2)
	_expect(
		_points(board, 1) == 0,
		"%s: reversing a snap down is still an escape (%d)" % [kind, _points(board, 1)]
	)


func _test_standing_submission(kind: String) -> void:
	for landing: String in ["GROUND_OPENGUARDCLINCH", "GROUND_SIDECTRL"]:
		var board: RefCounted = _board(kind)
		_go(board, "NEUTRAL", 0, 0, 0.5)
		_go(board, "SUBMIT_ARMBAR", 0, 0, 1.0, 0)
		_go(board, landing, 1, 1, 3.2)
		_expect(
			_points(board, 1) == 0,
			(
				"%s: defending a standing submission into %s is no takedown (%d)"
				% [kind, landing, _points(board, 1)]
			)
		)
	var later: RefCounted = _board(kind)
	_go(later, "CLINCH_L_SCT", 0, 0, 0.5)
	_go(later, "SUBMIT_ARMBAR", 0, 0, 1.0, 0)
	_go(later, "CLINCH_L_SCT", 0, 1, 0.5)
	_go(later, "GROUND_OPENGUARDCLINCH", 1, 1, 3.2)
	_expect(
		_points(later, 1) == 2,
		"%s: a takedown after both are back on their feet counts (%d)" % [kind, _points(later, 1)]
	)
