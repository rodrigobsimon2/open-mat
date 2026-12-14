class_name OpensMatch
extends IbjjfMatch
## Live scoreboard of a UFC BJJ Opens match ("UFC BJJ Opens Rulebook" V4,
## AGENTS.md). What changes from the IBJJF board it extends:
## - positive points after 3 s of control: takedown 2, sweep 2, guard pass 2,
##   mount 4, back 4, cumulative (a takedown straight into the mount is 6);
## - no advantages: a near-score or a submission attempt is worth nothing on
##   the board (attempts still count for the referee decision);
## - negative points: each one is taken off the offender's score. Stalling is
##   called anywhere (the top fighter in the mount or on the back included)
##   after 10 s without progress: "STALLING WARNING" first, the negative point
##   if he still does not act; five negative points disqualify;
## - black belt gold medal final: submission-only regulation (negative points
##   only, `scoring_open` off), then an overtime with positive points; the
##   negative points carry over;
## - time up: higher score; tied with both on negative points, whoever got the
##   most recent one loses; else whoever scored the last point wins; 0-0 goes
##   to the referee (submission attempts, then action, then control).
## Prototype choices: the warning comes at 10 s and the negative point at
## NEGATIVE_SECONDS, in real seconds like the IBJJF board; knee on belly (2)
## and the double guard pull have no position in the game.
## Example: var board := OpensMatch.new(); board.observe(sample, 1.0 / 60.0)

const PASS_POINTS: int = 2
const STALL_WARNING_SECONDS: float = 10.0
const NEGATIVE_SECONDS: float = 16.0
const DQ_NEGATIVES: int = 5

## Who received the most recent negative point (-1 = nobody yet).
var last_negative: int = -1
## Seconds each fighter spent on top past the guard (referee decision).
var control_seconds: PackedFloat32Array = PackedFloat32Array([0.0, 0.0])


func _init() -> void:
	pass_points = PASS_POINTS
	stall_warning_seconds = STALL_WARNING_SECONDS
	stall_penalty_seconds = NEGATIVE_SECONDS
	stall_warning_call = "STALLING WARNING"


static func for_rules(rules: BoutRules) -> IbjjfMatch:
	## The points board of a ruleset: the Opens one or the IBJJF one.
	if not rules.is_opens():
		return IbjjfMatch.new()
	var board: OpensMatch = OpensMatch.new()
	board.scoring_open = not rules.submission_only_regulation
	return board


func reset(state: String = "NEUTRAL", blue_top: bool = true, serial: int = 0) -> void:
	super.reset(state, blue_top, serial)
	last_negative = -1
	control_seconds = PackedFloat32Array([0.0, 0.0])


func observe(sample: Sample, delta: float) -> void:
	super.observe(sample, delta)
	if sample.attacker < 0 and BoutDirector.dominant_control(sample.state):
		control_seconds[0 if sample.blue_top else 1] += delta


func open_scoring_period() -> void:
	## Overtime of a gold medal final: positive points start counting.
	scoring_open = true
	_restart_stall_window()
	_call("OVERTIME  ·  POINTS OPEN", -1)


func transition_points(sample: Sample) -> int:
	var points: int = super.transition_points(sample)
	var standing_before: bool = not _stable_state.begins_with("GROUND_")
	if standing_before and points > 0:
		points += IbjjfScoring.position_points("", sample.state, pass_points)
	return points


func segment_name(sample: Sample, points: int) -> String:
	if points <= 0:
		return ""
	var landed: String = position_name(sample.state)
	if not _stable_state.begins_with("GROUND_"):
		return "TAKEDOWN" if points <= IbjjfScoring.TAKEDOWN_POINTS else "TAKEDOWN + " + landed
	var position: int = IbjjfScoring.position_points(_stable_state, sample.state, pass_points)
	var name: String = landed if position > 0 else ""
	if position > IbjjfScoring.MOUNT_POINTS:
		name = "GUARD PASS + " + name
	if points > position:
		return "SWEEP" if name.is_empty() else "SWEEP + " + name
	return name if not name.is_empty() else "TAKEDOWN"


static func position_name(state: String) -> String:
	## position_name("GROUND_SIDECTRL") -> "GUARD PASS"
	if IbjjfScoring.is_mount(state):
		return "MOUNT"
	if IbjjfScoring.is_back_family(state):
		return "BACK CONTROL"
	return "GUARD PASS"


func _interrupt_count(attacker: int) -> void:
	## A submission by the opponent during the 3-s count: the points are lost.
	if pending_fighter >= 0 and attacker != pending_fighter:
		_clear_pending()


func _observe_attack(sample: Sample) -> void:
	## A real attack shows on no board; the referee remembers it.
	if sample.attacker != _attack_owner:
		_attack_owner = sample.attacker
		_attack_credited = false
	if _attack_credited or sample.progress < IbjjfScoring.ADVANTAGE_PROGRESS:
		return
	_attack_credited = true
	cards[sample.attacker].attacks += 1
	_restart_stall_window()


func _near_score() -> void:
	_clear_pending()


func stalling_fighters(sample: Sample) -> PackedInt32Array:
	## Anyone can be called, except in the mount and on the back (operator 13/12/2026: no
	## stalling count for who is mounted or took the back); whoever is pinned under a pass
	## is defending.
	var passive: PackedInt32Array = PackedInt32Array()
	if IbjjfScoring.is_mount(sample.state) or IbjjfScoring.is_back_family(sample.state):
		return passive
	var top: int = 0 if sample.blue_top else 1
	var pinned: bool = sample.state.begins_with("GROUND_") and not IbjjfScoring.is_guard(sample.state)
	for fighter: int in range(2):
		var behind: bool = _window_initiations[fighter] <= _window_initiations[1 - fighter]
		var defending: bool = pinned and fighter != top
		if behind and not defending:
			passive.append(fighter)
	return passive


func _penalize(fighter: int) -> void:
	negative_point(fighter, "STALLING")


func negative_point(fighter: int, reason: String) -> void:
	## One point off `fighter`'s score; the fifth disqualifies.
	## Example: board.negative_point(1, "ILLEGAL GUARD PULL")
	cards[fighter].points -= 1
	cards[fighter].penalties += 1
	last_negative = fighter
	if cards[fighter].penalties >= DQ_NEGATIVES:
		disqualified = fighter
	_call("-1  ·  NEGATIVE POINT (%s)" % reason, fighter)


func last_scorer() -> int:
	## Who scored the last positive point (-1 = nobody scored).
	for index: int in range(history.size() - 1, -1, -1):
		if int(history[index][1]) > 0:
			return int(history[index][0])
	return -1


func decision() -> Dictionary:
	var blue: IbjjfScoring.Card = cards[0]
	var red: IbjjfScoring.Card = cards[1]
	if blue.points != red.points:
		return {"winner": 0 if blue.points > red.points else 1, "kind": "points"}
	if blue.penalties > 0 and red.penalties > 0:
		return {"winner": 1 - last_negative, "kind": "last_negative"}
	if last_scorer() >= 0:
		return {"winner": last_scorer(), "kind": "last_point"}
	return {"winner": referee_pick(), "kind": "referee"}


func referee_pick() -> int:
	## Referee decision criteria in order: submission attempts, action, control.
	## A perfect tie goes to the blue corner (prototype choice: no draws).
	var blue: IbjjfScoring.Card = cards[0]
	var red: IbjjfScoring.Card = cards[1]
	if blue.attacks != red.attacks:
		return 0 if blue.attacks > red.attacks else 1
	if blue.initiative != red.initiative:
		return 0 if blue.initiative > red.initiative else 1
	return 1 if control_seconds[1] > control_seconds[0] else 0
