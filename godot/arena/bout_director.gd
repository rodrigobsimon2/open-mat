class_name BoutDirector
extends Node
## Runs a bout under a BoutRules ruleset: round clock, rests, what each fighter
## does per round (RoundJudging.FighterRound), the judges' 10-Point Must cards,
## the decision and, for championship bouts, the extra round after a draw.
## Stats come from the arena state: entering a SUBMIT_ state is a submission
## attempt (best contest meter kept), standing -> ground with the initiator on
## top is a takedown (a guard pull is not), bottom -> top on the ground is a
## sweep, top -> new top position is a pass, and the top fighter (the attacker
## in a hold) accrues control time. These mappings are prototype choices.
## Rulesets with open points scoring (IBJJF, BoutRules.uses_points) skip the
## judges: IbjjfMatch keeps points, advantages and penalties, a 4th penalty
## disqualifies, and time-up goes to IbjjfScoring.decision.
## Example: BoutDirector.create(arena, BoutRules.named("ufc_bjj"))

enum Phase { ROUND, REST, CHAMPIONSHIP_REST, CHAMPIONSHIP, OVER, ADCC_OVERTIME }

const KIND_TITLES: Dictionary = {
	"unanimous": "unanimous decision",
	"split": "split decision",
	"majority": "majority decision",
	"championship": "decision in the championship round",
	"points": "points",
	"advantages": "advantages",
	"penalties": "fewer penalties",
	"referee": "referee decision",
	"dq": "disqualification",
	"last_point": "last point scored",
	"last_negative": "opponent's most recent negative point",
}

var arena: GrapplingArena
var rules: BoutRules
var phase: Phase = Phase.ROUND
var round_number: int = 1
var time_left: float = 0.0
var stats: Array[RoundJudging.FighterRound] = []
## Per judge: running totals [blue, red]; per round: each judge's [blue, red].
var totals: Array[PackedInt32Array] = []
var round_cards: Array = []
var result: Dictionary = {}
## Open IBJJF scoreboard (null under judges' scoring).
var points: IbjjfMatch = null
var adcc: AdccMatch = null
var _previous_state: String = "NEUTRAL"
var _previous_blue_top: bool = true
var _shot: StuffedShot = StuffedShot.new()
var _attempt_owner: int = -1
## UFC BJJ: "pulling of the guard position that does not result in immediate
## initiation of action" is illegal (ufc.com.br, 23/06/2025). The puller has
## PULL_ACTION_SECONDS (real) to start an action; the first time is a caution,
## each later one a point off that round on every card (prototype values: the
## page leaves cautions and negative points to the referee).
const PULL_ACTION_SECONDS: float = 4.0
var cautions: PackedInt32Array = PackedInt32Array([0, 0])
var _puller: int = -1
var _pull_seconds: float = 0.0
var _pull_serial: int = -1


static func create(owner_arena: GrapplingArena, bout_rules: BoutRules) -> BoutDirector:
	var director: BoutDirector = BoutDirector.new()
	director.name = "BoutDirector"
	director.arena = owner_arena
	director.rules = bout_rules
	owner_arena.add_child(director)
	director.reset()
	return director


func reset() -> void:
	phase = Phase.ROUND
	round_number = 1
	time_left = rules.round_seconds
	totals.clear()
	for judge: int in range(rules.judges):
		totals.append(PackedInt32Array([0, 0]))
	round_cards.clear()
	result = {}
	points = OpensMatch.for_rules(rules) if rules.uses_points() else null
	adcc = AdccMatch.new() if rules.is_adcc() else null
	if adcc != null and rules.opening_negatives:
		adcc.set_stage(AdccMatch.Stage.NEGATIVES_ONLY)
	cautions = PackedInt32Array([0, 0])
	_puller = -1
	if points != null and arena != null:
		points.reset(
			arena.state_machine.current_state, arena.blue_track == "A", arena.transition_serial
		)
		IbjjfMatch.apply_traits(points, arena.attributes_a, arena.attributes_b)
	_new_round_stats()


func _new_round_stats() -> void:
	stats = [RoundJudging.FighterRound.new(), RoundJudging.FighterRound.new()]
	_previous_state = arena.state_machine.current_state if arena != null else "NEUTRAL"
	_previous_blue_top = arena.blue_track == "A" if arena != null else true
	_attempt_owner = -1


func is_fighting() -> bool:
	return phase in [Phase.ROUND, Phase.CHAMPIONSHIP, Phase.ADCC_OVERTIME]


func advance(delta: float) -> void:
	if phase == Phase.OVER:
		return
	if arena.bout_finished:
		_finish_by_submission()
		return
	if adcc != null:
		_advance_adcc(delta)
		return
	if points != null and points.disqualified >= 0:
		_finish(1 - points.disqualified, "dq")
		return
	if is_fighting():
		_observe(delta)
	time_left = maxf(0.0, time_left - delta * rules.clock_scale)
	if time_left > 0.0:
		return
	match phase:
		Phase.ROUND:
			_end_round()
		Phase.REST:
			_start_round(round_number + 1, rules.round_seconds, Phase.ROUND)
		Phase.CHAMPIONSHIP_REST:
			_start_round(round_number + 1, rules.championship_seconds, Phase.CHAMPIONSHIP)
			if points is OpensMatch:
				(points as OpensMatch).open_scoring_period()
		Phase.CHAMPIONSHIP:
			_end_championship()


func _advance_adcc(delta: float) -> void:
	if adcc.disqualified >= 0:
		_finish(1 - adcc.disqualified, "dq")
		return
	var sample: IbjjfMatch.Sample = _points_sample()
	adcc.observe(sample, delta, arena.adcc_guard_pull)
	_adcc_standing_knees(sample, delta)
	_observe(delta)
	time_left = maxf(0.0, time_left - delta * rules.clock_scale)
	if adcc.stage < AdccMatch.Stage.POINTS and time_left <= rules.round_seconds * 0.5:
		adcc.set_stage(AdccMatch.Stage.POINTS)
	if time_left <= 0.0:
		_end_adcc()


func _adcc_standing_knees(sample: IbjjfMatch.Sample, delta: float) -> void:
	var standing: bool = sample.state == "NEUTRAL" or sample.state.begins_with("CLINCH_")
	standing = standing and not sample.transitioning and sample.state != "CLINCH_SINGLELEG"
	for side: int in range(2):
		var fighter: FighterRig = arena.fighter_a if side == 0 else arena.fighter_b
		var knee_height: float = minf(fighter.get_bone_world_position("Bip L Calf").y,
			fighter.get_bone_world_position("Bip R Calf").y)
		adcc.observe_kneeling(side, standing and knee_height < 0.16, delta)


func _end_adcc() -> void:
	var winner: int = adcc.points_winner()
	if winner >= 0:
		_finish(winner, "points")
	elif round_number <= rules.max_overtimes:
		phase = Phase.ADCC_OVERTIME
		round_number += 1
		time_left = rules.championship_seconds
		adcc.begin_overtime()
		ArenaBoutFlow.start_adcc_overtime(arena)
		_previous_state = arena.state_machine.current_state
		_previous_blue_top = true
		_attempt_owner = -1
	else:
		_finish(adcc.referee_winner(), "referee")


func _start_round(number: int, seconds: float, next: Phase) -> void:
	round_number = number
	time_left = seconds
	phase = next
	arena.start_round()
	_new_round_stats()


func _rest(seconds: float, next: Phase) -> void:
	phase = next
	time_left = seconds
	arena.begin_interval()


func _end_round() -> void:
	if points != null and rules.submission_only_regulation:
		_rest(rules.championship_rest_seconds, Phase.CHAMPIONSHIP_REST)  # nobody tapped: overtime
		return
	if points != null:
		_finish_on_points()
		return
	var cards: Array[PackedInt32Array] = []
	for judge: int in range(rules.judges):
		var card: PackedInt32Array = RoundJudging.score_round(
			stats[0], stats[1], RoundJudging.JUDGES[judge % RoundJudging.JUDGES.size()]
		)
		cards.append(card)
		totals[judge][0] += card[0]
		totals[judge][1] += card[1]
	round_cards.append(cards)
	if round_number < rules.rounds:
		_rest(rules.rest_seconds, Phase.REST)
		return
	var verdict: Dictionary = RoundJudging.decision(totals)
	if int(verdict["winner"]) < 0 and rules.championship:
		_rest(rules.championship_rest_seconds, Phase.CHAMPIONSHIP_REST)
		return
	_finish(int(verdict["winner"]), str(verdict["kind"]))


func _finish_on_points() -> void:
	var verdict: Dictionary = points.decision()
	_finish(int(verdict["winner"]), str(verdict["kind"]))


func _end_championship() -> void:
	## Judges pick the winner solely on the championship round; an Opens final
	## ends on the points of its overtime.
	if points != null:
		_finish_on_points()
		return
	var votes: PackedInt32Array = PackedInt32Array([0, 0])
	for judge: int in range(rules.judges):
		var pick: int = RoundJudging.round_winner(
			stats[0], stats[1], RoundJudging.JUDGES[judge % RoundJudging.JUDGES.size()]
		)
		if pick >= 0:
			votes[pick] += 1
	var winner: int = -1
	if votes[0] != votes[1]:
		winner = 0 if votes[0] > votes[1] else 1
	_finish(winner, "championship" if winner >= 0 else "draw")


func _finish(winner: int, kind: String) -> void:
	phase = Phase.OVER
	result = {"winner": winner, "kind": kind, "round": round_number}
	arena.end_by_decision(winner, kind)


func _finish_by_submission() -> void:
	phase = Phase.OVER
	var winner: int = 1 if arena.winner_red else 0
	result = {
		"winner": winner,
		"kind": "submission",
		"round": round_number,
		"time":
		(
			(rules.round_seconds if round_number <= rules.rounds else rules.championship_seconds)
			- time_left
		),
	}


func _observe(delta: float) -> void:
	if points != null:
		points.observe(_points_sample(), delta)
	var state: String = arena.state_machine.current_state
	var blue_top: bool = arena.blue_track == "A"
	if state.begins_with("SUBMIT_"):
		var attacker: int = 1 if arena.submission_by_red else 0
		if not _previous_state.begins_with("SUBMIT_") or _attempt_owner != attacker:
			stats[attacker].attempts.append(0.0)
			_attempt_owner = attacker
		var meter: float = arena.submission_minigame.meter / SubmissionOctagon.METER_LIMIT
		var last: int = stats[attacker].attempts.size() - 1
		stats[attacker].attempts[last] = maxf(
			stats[attacker].attempts[last], clampf(meter, 0.0, 1.0)
		)
		stats[attacker].control_seconds += delta
	else:
		_attempt_owner = -1
		if state != _previous_state and not arena.is_transitioning:
			_credit_action(_previous_state, state, _previous_blue_top, blue_top)
		if dominant_control(state) and not arena.is_transitioning:
			stats[0 if blue_top else 1].control_seconds += delta
	if adcc == null and (points == null or points is OpensMatch):
		_watch_guard_pull(state, delta)
	if not arena.is_transitioning:
		_previous_state = state
		_previous_blue_top = blue_top


static func dominant_control(state: String) -> bool:
	## Control the judges credit: on top past the guard (side, north-south,
	## mount, back, turtle ride, front headlock). Sitting in a guard is not
	## controlling the pace.
	return state.begins_with("GROUND_") and not IbjjfScoring.is_guard(state)


func _watch_guard_pull(state: String, delta: float) -> void:
	## UFC BJJ illegal guard pull: no action right after pulling.
	if _puller < 0:
		return
	if arena.is_transitioning:
		if arena.transition_serial != _pull_serial and (1 if arena.transition_by_red else 0) == _puller:
			_puller = -1  # the puller attacked: legal
		return
	if not state.begins_with("GROUND_"):
		_puller = -1
		return
	_pull_seconds += delta
	if _pull_seconds < PULL_ACTION_SECONDS:
		return
	var who: int = _puller
	_puller = -1
	cautions[who] += 1
	var name: String = "BLUE" if who == 0 else "RED"
	if cautions[who] > 1 and points is OpensMatch:
		(points as OpensMatch).negative_point(who, "ILLEGAL GUARD PULL")
	elif cautions[who] > 1:
		stats[who].deductions += 1
		arena.last_defense_msg = "POINT DEDUCTED · %s PULLED GUARD WITHOUT ACTION" % name
	else:
		arena.last_defense_msg = "CAUTION · %s PULLED GUARD WITHOUT ACTION" % name


func _points_sample() -> IbjjfMatch.Sample:
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = arena.state_machine.current_state
	sample.blue_top = arena.blue_track == "A"
	sample.transitioning = arena.is_transitioning
	sample.initiator = 1 if arena.transition_by_red else 0
	sample.serial = arena.transition_serial
	sample.guard_waits = PositionHold.leaves_guard_open(arena)
	if sample.state.begins_with("SUBMIT_"):
		sample.attacker = 1 if arena.submission_by_red else 0
		sample.progress = clampf(
			arena.submission_minigame.meter / SubmissionOctagon.METER_LIMIT, 0.0, 1.0
		)
	return sample


func _credit_action(
	previous: String, current: String, blue_top_before: bool, blue_top_after: bool
) -> void:
	## Offense the UFC BJJ judges count: takedowns, sweeps from guard, guard
	## passes, and the advances toward a finish (mount, back).
	var initiator: int = 1 if arena.transition_by_red else 0
	var top_after: int = 0 if blue_top_after else 1
	var finished_shot: bool = _shot.lands(previous, current, initiator, top_after)
	_shot.note(previous, current, initiator, top_after)
	if not current.begins_with("GROUND_") or previous.begins_with("SUBMIT_"):
		return
	if finished_shot:
		stats[initiator].takedowns += 1
		return
	if not previous.begins_with("GROUND_"):
		if initiator == top_after:
			stats[initiator].takedowns += 1
		elif IbjjfScoring.is_guard(current):
			_puller = initiator  # pulled guard: must start an action now
			_pull_seconds = 0.0
			_pull_serial = arena.transition_serial
		return
	var top_before: int = 0 if blue_top_before else 1
	if initiator != top_before and initiator == top_after:
		if IbjjfScoring.is_guard(previous):
			stats[initiator].sweeps += 1
	elif initiator == top_before and initiator == top_after:
		if IbjjfScoring.is_guard(previous) and not IbjjfScoring.is_guard(current):
			stats[initiator].passes += 1
		elif (
			(IbjjfScoring.is_mount(current) and not IbjjfScoring.is_mount(previous))
			or (IbjjfScoring.is_back_family(current) and not IbjjfScoring.is_back_family(previous))
		):
			stats[initiator].advances += 1


func clock_text() -> String:
	var seconds: int = ceili(time_left)
	return "%d:%02d" % [seconds / 60, seconds % 60]


func headline() -> String:
	## One line for the scoreboard.
	match phase:
		Phase.ROUND:
			return "%s · ROUND %d/%d  %s" % [rules.title, round_number, rules.rounds, clock_text()]
		Phase.CHAMPIONSHIP:
			return "%s · CHAMPIONSHIP ROUND  %s" % [rules.title, clock_text()]
		Phase.REST, Phase.CHAMPIONSHIP_REST:
			return "REST  %s" % clock_text()
	return result_text()


func last_cards_text() -> String:
	if round_cards.is_empty():
		return ""
	var parts: PackedStringArray = PackedStringArray()
	for card: PackedInt32Array in round_cards[round_cards.size() - 1]:
		parts.append("%d-%d" % [card[0], card[1]])
	return "Round %d (Blue-Red): %s" % [round_cards.size(), " · ".join(parts)]


func result_text() -> String:
	if result.is_empty():
		return ""
	var winner: int = int(result["winner"])
	var kind: String = str(result["kind"])
	if winner < 0:
		return LocalText.message("DRAW  (%s)") % _totals_text()
	var name: String = "BLUE" if winner == 0 else "RED"
	if kind == "submission":
		var at: int = int(result.get("time", 0.0))
		return (
			LocalText.message("%s WINS BY SUBMISSION  (R%d %d:%02d)") % [name, int(result["round"]), at / 60, at % 60]
		)
	var detail: String = "" if kind == "championship" else "  (%s)" % _totals_text()
	return LocalText.message("%s WINS BY %s%s") % [name, LocalText.message(str(KIND_TITLES.get(kind, kind)).to_upper()), detail]


func how_it_ended() -> String:
	## The result under the winner's name. Example: "BY SUBMISSION  ·  1:12"
	var kind: String = str(result.get("kind", ""))
	if kind == "submission":
		var at: int = int(result.get("time", 0.0))
		return LocalText.message("BY SUBMISSION  ·  %d:%02d") % [at / 60, at % 60]
	var way: String = LocalText.message("BY %s") % LocalText.message(str(KIND_TITLES.get(kind, kind)).to_upper())
	return way if kind in ["dq", "referee", "championship"] else "%s  ·  %s" % [way, _totals_text()]


func _totals_text() -> String:
	if adcc != null:
		return "%d–%d PTS" % [adcc.cards[0].net(), adcc.cards[1].net()]
	if points is OpensMatch:
		return "%d-%d PTS" % [points.cards[0].points, points.cards[1].points]
	if points != null:
		var blue: IbjjfScoring.Card = points.cards[0]
		var red: IbjjfScoring.Card = points.cards[1]
		return "%d-%d PTS · %d-%d ADV · %d-%d PEN" % [
			blue.points, red.points, blue.advantages, red.advantages, blue.penalties, red.penalties
		]
	var parts: PackedStringArray = PackedStringArray()
	for total: PackedInt32Array in totals:
		parts.append("%d-%d" % [total[0], total[1]])
	return ", ".join(parts)
