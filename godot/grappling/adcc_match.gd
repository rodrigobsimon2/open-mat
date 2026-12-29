class_name AdccMatch
extends RefCounted
## ADCC bout state. Fighter 0 is blue, 1 is red. Clock phases are timed by
## BoutDirector. The three-second holds and inactivity windows use gameplay time.

enum Stage { SUBMISSION_ONLY, NEGATIVES_ONLY, POINTS, OVERTIME }

const STALL_INTERVAL: float = 15.0
const REAL_ATTACK: float = 0.2
const EXIT_REACH_M: float = 4.0
const HARD_LIMIT_M: float = 5.4
const RESTART_SECONDS: float = 0.75


class Card:
	var points: int = 0
	var penalties: int = 0
	var warnings: int = 0
	var queued_minus: bool = false
	var idle_seconds: float = 0.0
	var exits: int = 0
	var submission_exits: int = 0
	var attempts: int = 0
	var initiative: int = 0
	var control_seconds: float = 0.0

	func net() -> int:
		return points - penalties


var cards: Array[Card] = [Card.new(), Card.new()]
var stage: Stage = Stage.SUBMISSION_ONLY
var pending_move: AdccScoring.Move = AdccScoring.Move.NONE
var pending_fighter: int = -1
var pending_seconds: float = 0.0
## Points of the moves that led to the pending one and were not confirmed yet (a pass he
## turned into a mount before the three seconds): paid with it, lost with it.
var pending_banked: int = 0
var disqualified: int = -1
## Referee call for the broadcast strip; the HUD puts the fighter's name in
## front of it (last_call_fighter: 0 blue, 1 red, -1 nobody).
var last_call: String = ""
var last_call_fighter: int = -1
var call_serial: int = 0
var stoppage_left: float = 0.0
var _state: String = "NEUTRAL"
var _top: int = 0
var _serial: int = 0
var _attacker: int = -1
var _credited: bool = false
var _puller: int = -1
var _free_pull_serial: int = -1
var _pull_seconds: float = 0.0
var _shot_seconds: PackedFloat32Array = PackedFloat32Array([0.0, 0.0])
var _kneeling_seconds: PackedFloat32Array = PackedFloat32Array([0.0, 0.0])
var _kneeling_called: PackedByteArray = PackedByteArray([0, 0])
var _back_off: PackedFloat32Array = PackedFloat32Array([3.0, 3.0])
var _knee_off: PackedFloat32Array = PackedFloat32Array([3.0, 3.0])
var _back_scored: PackedByteArray = PackedByteArray([0, 0])
var _knee_scored: PackedByteArray = PackedByteArray([0, 0])
var _shot: StuffedShot = StuffedShot.new()


func set_stage(next: Stage) -> void:
	## Apply warnings that matured in the first half once negatives count.
	stage = next
	if stage < Stage.POINTS:
		return
	for who: int in range(2):
		if cards[who].queued_minus:
			cards[who].queued_minus = false
			_minus(who, "PASSIVITY")


func begin_overtime() -> void:
	# Keep the cards and the last action serial. No hold spans the horn.
	set_stage(Stage.OVERTIME)
	stoppage_left = RESTART_SECONDS
	_clear_pending()
	_state = "NEUTRAL"
	_top = 0
	_attacker = -1
	_credited = false
	_puller = -1
	_pull_seconds = 0.0
	_shot = StuffedShot.new()
	_shot_seconds.fill(0.0)
	_kneeling_seconds.fill(0.0)
	_kneeling_called.fill(0)
	_back_off.fill(AdccScoring.HOLD_SECONDS)
	_knee_off.fill(AdccScoring.HOLD_SECONDS)
	_back_scored.fill(0)
	_knee_scored.fill(0)
	for card: Card in cards:
		card.idle_seconds = 0.0


func observe(sample: IbjjfMatch.Sample, seconds: float, guard_pull: bool = false) -> void:
	# The first half permits pulling even in finals. A pull already in motion
	# at the horn keeps its exemption through the landing and three-second hold.
	if guard_pull and sample.transitioning and stage < Stage.POINTS:
		_free_pull_serial = sample.serial
	_count_action(sample)
	_track_shot(sample, seconds)
	if sample.attacker >= 0:
		_observe_submission(sample)
		return
	if not sample.transitioning:
		if sample.state != _state or _top != _side(sample):
			_position_change(sample, guard_pull and sample.serial != _free_pull_serial, _attacker)
		_attacker = -1
	_advance_pull(sample, seconds)
	_advance_control(sample, seconds)
	if not sample.transitioning:
		_advance_passivity(sample, seconds)


func _count_action(sample: IbjjfMatch.Sample) -> void:
	if sample.serial == _serial:
		return
	_serial = sample.serial
	cards[sample.initiator].initiative += 1
	cards[sample.initiator].idle_seconds = 0.0


func _track_shot(sample: IbjjfMatch.Sample, seconds: float) -> void:
	if sample.state == "CLINCH_SINGLELEG":
		if not sample.transitioning:
			_shot_seconds[_side(sample)] += seconds
	elif not sample.state.begins_with("GROUND_"):
		_shot_seconds.fill(0.0)


func _observe_submission(sample: IbjjfMatch.Sample) -> void:
	if _attacker != sample.attacker:
		_attacker = sample.attacker
		_credited = false
	if not _credited and sample.progress >= REAL_ATTACK:
		_credited = true
		cards[_attacker].attempts += 1
	cards[_attacker].idle_seconds = 0.0
	cards[1 - _attacker].idle_seconds = 0.0
	pending_seconds = 0.0
	_pull_seconds = 0.0


func _position_change(sample: IbjjfMatch.Sample, guard_pull: bool, attacker: int) -> void:
	var previous: String = _state
	var old_top: int = _top
	_state = sample.state
	_top = _side(sample)
	var finished_shot: bool = _shot.lands(previous, _state, sample.initiator, _top)
	_shot.note(previous, _state, sample.initiator, _top)
	if guard_pull and stage >= Stage.POINTS and not previous.begins_with("GROUND_") and IbjjfScoring.is_guard(_state):
		_puller = sample.initiator if _shot_seconds[sample.initiator] < AdccScoring.HOLD_SECONDS else -1
		_pull_seconds = 0.0
	if not _state.begins_with("GROUND_") or _top != old_top or AdccScoring.is_turtle(_state):
		_clear_pending()
	# HG251_00 -> LC070_00: the defender can trigger the release, but
	# the same top athlete advances from side control to a new mount.
	var mounted := attacker == old_top and _top == old_top and previous == "GROUND_SIDECTRL" and IbjjfScoring.is_mount(_state)
	if attacker >= 0 and not mounted:
		_clear_pending()
		return
	if stage < Stage.POINTS:
		return
	var move: AdccScoring.Move = AdccScoring.classify(
		"NEUTRAL" if finished_shot else previous, _state, old_top != _top, mounted or sample.initiator == _top
	)
	if pending_fighter == _top and AdccScoring.holds(pending_move, _state):
		# Operator 25/12/2026: "os pontos no adcc não estão sendo contabilizados". What he
		# earned is still his in the new position. His own next move restarts the count
		# (the landing that is actually held sets 2 or 4); the other one changing guard
		# underneath does not, or a restless guard never let three seconds pass.
		if sample.initiator == _top:
			pending_seconds = 0.0
		var chained: bool = pending_move not in [AdccScoring.Move.TAKEDOWN, AdccScoring.Move.REVERSAL]
		if chained and move not in [AdccScoring.Move.NONE, pending_move] and _eligible(move):
			# "eu passei a guarda e depois montei, não recebi os pontos": the pass is banked
			# and the mount becomes what he has to hold.
			pending_banked += AdccScoring.points(pending_move, previous)
			pending_move = move
	elif move != AdccScoring.Move.NONE and _eligible(move):
		pending_move = move
		pending_fighter = _top
		pending_seconds = 0.0
		pending_banked = 0
	elif previous != _state:
		_clear_pending()


func _eligible(move: AdccScoring.Move) -> bool:
	if move == AdccScoring.Move.BACK:
		return _back_scored[_top] == 0
	if move == AdccScoring.Move.KNEE:
		return _knee_scored[_top] == 0
	return true


func _advance_pull(sample: IbjjfMatch.Sample, seconds: float) -> void:
	if _puller < 0:
		return
	if not sample.state.begins_with("GROUND_"):
		_puller = -1
		return
	_pull_seconds += seconds
	if _pull_seconds >= AdccScoring.HOLD_SECONDS:
		_minus(_puller, "GUARD PULL")
		_puller = -1


func _advance_control(sample: IbjjfMatch.Sample, seconds: float) -> void:
	if not _state.begins_with("GROUND_"):
		_clear_pending()
	else:
		cards[_top].control_seconds += seconds
	for who: int in range(2):
		_back_off[who] = _away_time(_back_off[who], who == _top and AdccScoring.is_back(_state), seconds)
		_knee_off[who] = _away_time(_knee_off[who], who == _top and AdccScoring.is_knee(_state), seconds)
		if _back_off[who] >= AdccScoring.HOLD_SECONDS:
			_back_scored[who] = 0
		if _knee_off[who] >= AdccScoring.HOLD_SECONDS:
			_knee_scored[who] = 0
	# His own move pauses the count; the other one bucking underneath does not (with a
	# restless CPU the three seconds never ran: "nem abriu contagem").
	if pending_fighter < 0 or (sample.transitioning and sample.initiator == pending_fighter):
		return
	pending_seconds += seconds
	if pending_seconds >= AdccScoring.HOLD_SECONDS:
		_confirm_score()


func _confirm_score() -> void:
	var value: int = AdccScoring.points(pending_move, _state)
	if value > 0:
		value += pending_banked
	if value == 0:
		_clear_pending()
		return
	cards[pending_fighter].points += value
	cards[pending_fighter].idle_seconds = 0.0
	if pending_move == AdccScoring.Move.BACK:
		_back_scored[pending_fighter] = 1
	if pending_move == AdccScoring.Move.KNEE:
		_knee_scored[pending_fighter] = 1
	_call("+%d  ·  %s" % [value, AdccScoring.caption(pending_move)], pending_fighter)
	_clear_pending()


static func _away_time(previous: float, holding: bool, seconds: float) -> float:
	return 0.0 if holding else minf(AdccScoring.HOLD_SECONDS, previous + seconds)


func _advance_passivity(sample: IbjjfMatch.Sample, seconds: float) -> void:
	for who: int in range(2):
		if not IbjjfScoring.can_stall(sample.state, who == _top):
			cards[who].idle_seconds = 0.0
			continue
		if sample.guard_waits and who != _top:
			continue  # the guard is open: it is the other who has to pass or stand up
		var card: Card = cards[who]
		card.idle_seconds += seconds
		if card.idle_seconds >= STALL_INTERVAL:
			card.idle_seconds = 0.0
			_passivity_call(who, card)


func _passivity_call(who: int, card: Card) -> void:
	if card.warnings < 2 and card.penalties == 0:
		card.warnings += 1
		_call("WARNING  ·  PASSIVITY", who)
	elif stage == Stage.SUBMISSION_ONLY:
		card.queued_minus = true
	else:
		_minus(who, "PASSIVITY")


func restart_for_exit(who: int, in_submission: bool) -> void:
	## Preserve the active contest and positions. Blame requires an identified mover.
	stoppage_left = RESTART_SECONDS
	_call("OUT OF BOUNDS")
	if who < 0:
		return
	var card: Card = cards[who]
	card.exits += 1
	if in_submission:
		card.submission_exits += 1
	var repeated: bool = card.submission_exits > 1 if in_submission else card.exits > 1
	if repeated and stage != Stage.SUBMISSION_ONLY:
		_minus(who, "FLEEING THE MAT")


func report_foul(who: int, foul: String, escaping_submission: bool) -> void:
	if not AdccScoring.legal(foul, escaping_submission):
		disqualified = who
		_call("DISQUALIFICATION", who)


func observe_kneeling(who: int, is_kneeling: bool, delta: float) -> void:
	if not is_kneeling:
		_kneeling_seconds[who] = 0.0
		_kneeling_called[who] = 0
		return
	_kneeling_seconds[who] += delta
	if stage != Stage.SUBMISSION_ONLY and _kneeling_called[who] == 0:
		if _kneeling_seconds[who] >= AdccScoring.HOLD_SECONDS:
			_kneeling_called[who] = 1
			_minus(who, "KNEELING")


func points_winner() -> int:
	var margin: int = cards[0].net() - cards[1].net()
	return -1 if margin == 0 else (0 if margin > 0 else 1)


func referee_winner() -> int:
	if cards[0].attempts != cards[1].attempts:
		return 0 if cards[0].attempts > cards[1].attempts else 1
	if cards[0].initiative != cards[1].initiative:
		return 0 if cards[0].initiative > cards[1].initiative else 1
	return 0 if cards[0].control_seconds >= cards[1].control_seconds else 1


func _clear_pending() -> void:
	pending_move = AdccScoring.Move.NONE
	pending_seconds = 0.0
	pending_fighter = -1
	pending_banked = 0


func _minus(who: int, reason: String) -> void:
	cards[who].penalties += 1
	_call("−1  ·  %s" % reason, who)


func _call(text: String, who: int = -1) -> void:
	last_call = text
	last_call_fighter = who
	call_serial += 1


static func _side(sample: IbjjfMatch.Sample) -> int:
	return 0 if sample.blue_top else 1
