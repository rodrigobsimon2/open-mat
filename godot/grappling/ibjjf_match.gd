class_name IbjjfMatch
extends RefCounted
## Live IBJJF scoreboard of one bout: watches the arena state every tick and
## turns positions into points (after IbjjfScoring.STABILIZE_SECONDS), near
## scores and real submission attempts into advantages, and stalling into the
## penalty ladder. Fighter 0 = blue, 1 = red (BoutDirector convention).
## Prototype choices (the rulebook has no numbers for a video game):
## - stabilization and stalling run on real seconds, not the 2.5x game clock
##   (3 s / 20 s of play, like the 3-second count and 20-second stall call);
## - the stalling penalty goes to whoever initiated fewer actions in the
##   20-s window (both when they tie), and any scoring change or real attack
##   restarts the window;
## - holding a submission pauses the 3-s count instead of cancelling it; a
##   transition in progress does not (the position only changes at its end).
## Progressive scoring (IBJJF: an athlete who goes through several scoring
## positions gets all of them once the last one is held for 3 s): while the
## same fighter stays on top on the ground, a new scoring position adds to the
## pending points and restarts the count, a non-scoring move keeps it running;
## only losing the top (or standing up) turns the pending points into one
## advantage. Before 29/11/2026 every chained position became an advantage,
## so takedown -> pass -> mount scored 4 (operator: "pontos não sendo marcados").
## A sweep is the inversion itself (operator 13/12/2026): once the guard player comes on
## top he scores its 2 points by staying on top for the 3 s, wherever he lands and even if
## the other recovers a guard or half guard meanwhile (it was a near score: an advantage).
## Only the other fighter coming back on top inside the count takes it away, and that
## reversal is then worth 2 to him.
## On both knees in an open guard, whoever is on top passes or stands up (operator 29/12/2026: "o
## oponente se recusa a passar ou não fica em pé, ele leva punição, é um tipo de stalling"): when neither
## did anything, only he is called, unless the other held him there for half the window (Sample.guard_waits).
## BoutSim does not tell, so its bouts are the same.
## Stalling follows IbjjfScoring.can_stall (no call in the mount or on the
## back; the bottom of side control only defends) and the referee warns with
## "LUTE!" before the penalty.
## Example: match.observe(IbjjfMatch.Sample.new(), 1.0 / 60.0)


class Sample:
	## What the arena shows this tick.
	var state: String = "NEUTRAL"
	var blue_top: bool = true
	var transitioning: bool = false
	## Who started the latest transition (0 blue, 1 red) and its serial number.
	var initiator: int = 0
	var serial: int = 0
	## Submission in progress: attacker (-1 = none) and contest meter share (0..1).
	var attacker: int = -1
	var progress: float = 0.0
	## The guard is open, whoever is on top is on both knees in it and the other does not hold him there.
	var guard_waits: bool = false


const SWEEP_LABEL: String = "SWEEP"
const PASS_CALL: String = "PASS OR STAND UP  ·  STALLING COUNT"

var cards: Array[IbjjfScoring.Card] = [IbjjfScoring.Card.new(), IbjjfScoring.Card.new()]
## Per fighter (traits, AGENTS.md): seconds to stabilize a position
## (QUICK STABILIZER) and multiplier of the stalling clock (POINT FIGHTER).
var stabilize_seconds: PackedFloat32Array = PackedFloat32Array(
	[IbjjfScoring.STABILIZE_SECONDS, IbjjfScoring.STABILIZE_SECONDS]
)
var stall_scale: PackedFloat32Array = PackedFloat32Array([1.0, 1.0])
## Scoring positions each fighter banked (BoutStats "positions_scored").
var banked: PackedInt32Array = PackedInt32Array([0, 0])
## Every score of the bout: [fighter, points, label] ("TAKEDOWN", "GUARD PASS"...).
var history: Array[Array] = []
## Fighter disqualified by the 4th penalty (-1 = none).
var disqualified: int = -1
## Latest scoreboard call ("+2 TAKEDOWN", "ADVANTAGE", "PENALTY"), for the HUD.
var last_call: String = ""
var last_call_fighter: int = -1
var pending_fighter: int = -1
var pending_points: int = 0
var pending_state: String = ""
var pending_seconds: float = 0.0
## "TAKEDOWN + PASS + MOUNT" for the call when the chain is confirmed.
var pending_label: String = ""
## The pending points hold a sweep: they need the top, not the position.
var pending_sweep: bool = false
var stall_seconds: float = 0.0
## Event knobs (OpensMatch changes them): value of the guard pass, when the
## referee warns and penalizes stalling, and whether positive points count
## right now (off in the submission-only regulation of an Opens final).
var pass_points: int = IbjjfScoring.PASS_POINTS
var stall_warning_seconds: float = IbjjfScoring.STALL_WARNING_SECONDS
var stall_penalty_seconds: float = IbjjfScoring.STALL_SECONDS
var stall_warning_call: String = "STALLING COUNT"
var scoring_open: bool = true
## True once the stalling count was shown in the current window (the referee's
## "Lute!" comes with the penalty itself, Rules Book 7.3.1).
var stall_warned: bool = false
var _window_initiations: PackedInt32Array = PackedInt32Array([0, 0])
## Seconds of the window whoever is on top was free to pass an open guard and stayed on his knees.
var _waited_seconds: float = 0.0
var _stable_state: String = "NEUTRAL"
var _stable_blue_top: bool = true
var _serial: int = 0
var _attack_owner: int = -1
var _attack_credited: bool = false
## Rules Book v6.1 bookkeeping (01/12/2026 review):
## - positions the top fighter gave up on his own ("mount", "back") do not
##   score again until the progression restarts (3.2);
## - a takedown into the front headlock scores once that fighter controls the
##   back (4.1.2): who is owed it (-1 = nobody).
var _relinquished: Array[Dictionary] = [{}, {}]
## Set when the rules call for a standing restart; the arena clears it.
var restart_standing: bool = false
var _headlock_takedown: int = -1
var _shot: StuffedShot = StuffedShot.new()
## Who attacked a submission from the feet since both stood up (-1 = nobody): the other falling on
## top as he defends it takes nobody down (operator 29/12/2026: "se eu entro numa finalização em pé e
## o oponente acaba defendendo caindo na minha guarda, não tem 2 pontos de queda pra ele não").
var _standing_attacker: int = -1


func reset(state: String = "NEUTRAL", blue_top: bool = true, serial: int = 0) -> void:
	cards = [IbjjfScoring.Card.new(), IbjjfScoring.Card.new()]
	banked = PackedInt32Array([0, 0])
	history.clear()
	disqualified = -1
	last_call = ""
	last_call_fighter = -1
	_clear_pending()
	_restart_stall_window()
	_stable_state = state
	_stable_blue_top = blue_top
	_serial = serial
	_attack_owner = -1
	_relinquished = [{}, {}]
	_headlock_takedown = -1
	_shot = StuffedShot.new()
	_standing_attacker = -1


static func apply_traits(match_card: IbjjfMatch, blue: GrapplingAttributes, red: GrapplingAttributes) -> void:
	## QUICK STABILIZER and POINT FIGHTER of both fighters.
	match_card.stabilize_seconds = PackedFloat32Array(
		[FighterTraits.stabilize_seconds(blue), FighterTraits.stabilize_seconds(red)]
	)
	match_card.stall_scale = PackedFloat32Array(
		[FighterTraits.stall_scale(blue), FighterTraits.stall_scale(red)]
	)


func observe(sample: Sample, delta: float) -> void:
	if disqualified >= 0:
		return
	_count_initiative(sample)
	if sample.attacker >= 0:
		if not _stable_state.begins_with("GROUND_"):
			_standing_attacker = sample.attacker
		_interrupt_count(sample.attacker)
		_observe_attack(sample)
		return
	_attack_owner = -1
	if sample.transitioning:
		## Control holds until the position actually changes: the count keeps
		## running through attempts and escapes still in progress (an AI that
		## kept trying moves from top froze it, Windows captures 29/11/2026).
		_advance_pending(sample, delta)
		return
	if sample.state != _stable_state or sample.blue_top != _stable_blue_top:
		_on_position_change(sample)
	_standing_attacker = -1  # they settled, on the feet or not
	_advance_pending(sample, delta)
	_advance_stall(sample, delta)


func _count_initiative(sample: Sample) -> void:
	if sample.serial == _serial:
		return
	_serial = sample.serial
	var who: int = clampi(sample.initiator, 0, 1)
	_window_initiations[who] += 1
	cards[who].initiative += 1


func _interrupt_count(attacker: int) -> void:
	## The opponent locks a submission during the 3-s count: one advantage for
	## each point-scoring position reached (Rules Book 3.3.2).
	if pending_fighter < 0 or attacker == pending_fighter:
		return
	var positions: int = pending_label.split(" + ").size()
	cards[pending_fighter].advantages += positions
	_call("ADVANTAGE x%d  ·  COUNT STOPPED BY SUBMISSION" % positions if positions > 1 else "ADVANTAGE  ·  COUNT STOPPED BY SUBMISSION", pending_fighter)
	_clear_pending()


func _observe_attack(sample: Sample) -> void:
	## A real attack (meter past 20% without a tap) is worth one advantage.
	if sample.attacker != _attack_owner:
		_attack_owner = sample.attacker
		_attack_credited = false
	if _attack_credited or sample.progress < IbjjfScoring.ADVANTAGE_PROGRESS:
		return
	_attack_credited = true
	cards[sample.attacker].advantages += 1
	cards[sample.attacker].attacks += 1
	_call("ADVANTAGE  ·  SUBMISSION ATTEMPT", sample.attacker)
	_restart_stall_window()


func _on_position_change(sample: Sample) -> void:
	var top_after: int = 0 if sample.blue_top else 1
	var points: int = transition_points(sample) if scoring_open else 0
	var label: String = segment_name(sample, points)
	if scoring_open and _reverses_sweep(sample, top_after) and not label.begins_with(SWEEP_LABEL):
		points += IbjjfScoring.SWEEP_POINTS
		label = SWEEP_LABEL if label.is_empty() else SWEEP_LABEL + " + " + label
	_track_progression(sample, top_after)
	_shot.note(_stable_state, sample.state, sample.initiator, top_after)
	if pending_fighter >= 0 and not _keeps_control(sample, top_after):
		if _sweep_survives(sample, top_after):
			_keep_sweep_only()
			points = 0  # the bottom fighter's own move
		else:
			_near_score()
	if pending_fighter >= 0:
		pending_state = sample.state
		if points > 0:
			pending_points += points
			pending_label += " + " + label
			pending_seconds = 0.0  # the last position must be held 3 s
	elif points > 0:
		pending_fighter = top_after
		pending_points = points
		pending_label = label
		pending_state = sample.state
		pending_seconds = 0.0
		pending_sweep = label.begins_with(SWEEP_LABEL)
	_stable_state = sample.state
	_stable_blue_top = sample.blue_top
	_restart_stall_window()


func _sweep_survives(sample: Sample, top_after: int) -> bool:
	## The sweeper is still on top on the ground: the other only recovered a guard.
	return pending_sweep and top_after == pending_fighter and sample.state.begins_with("GROUND_")


func _keep_sweep_only() -> void:
	## The count of the sweep goes on; what he had chained after it was a near score.
	if pending_points > IbjjfScoring.SWEEP_POINTS:
		cards[pending_fighter].advantages += 1
		_call("ADVANTAGE  ·  NEAR SCORE", pending_fighter)
	pending_points = IbjjfScoring.SWEEP_POINTS
	pending_label = SWEEP_LABEL


func _reverses_sweep(sample: Sample, top_after: int) -> bool:
	## The swept fighter comes back on top, by his own move, before the sweep was held 3 s.
	return (
		pending_sweep and pending_fighter >= 0 and top_after != pending_fighter
		and sample.initiator == top_after and sample.state.begins_with("GROUND_")
	)


func _near_score() -> void:
	## Reached but not held for 3 s: a near-score is an advantage.
	cards[pending_fighter].advantages += 1
	_call("ADVANTAGE  ·  NEAR SCORE", pending_fighter)
	_clear_pending()


func stall_share() -> float:
	## 0..1 of the way to the next stalling penalty (the AI reads it).
	return clampf(stall_seconds / stall_penalty_seconds, 0.0, 1.0)


func _keeps_control(sample: Sample, top_after: int) -> bool:
	## The top fighter's own progression; a guard recovery by the bottom breaks it.
	return (
		top_after == pending_fighter
		and sample.initiator == pending_fighter
		and sample.state.begins_with("GROUND_")
	)


func _track_progression(sample: Sample, top_after: int) -> void:
	## Front-headlock takedowns and positions the top fighter gave up (3.2).
	var top_before: int = 0 if _stable_blue_top else 1
	var standing_before: bool = not _stable_state.begins_with("GROUND_")
	if not sample.state.begins_with("GROUND_") or top_after != top_before and not standing_before:
		_relinquished = [{}, {}]
		_headlock_takedown = -1
	if IbjjfScoring.is_guard(sample.state):
		_relinquished[top_after] = {}  # a new guard: a new progression
	if standing_before and IbjjfScoring.is_front_headlock(sample.state) and sample.initiator == top_after:
		_headlock_takedown = top_after
	elif _headlock_takedown >= 0 and IbjjfScoring.controls_back(sample.state):
		_headlock_takedown = -1  # paid in transition_points
	elif not IbjjfScoring.is_front_headlock(sample.state):
		_headlock_takedown = -1
	if top_after == top_before and sample.initiator == top_after and not standing_before:
		if IbjjfScoring.is_mount(_stable_state) and not IbjjfScoring.is_mount(sample.state) and not IbjjfScoring.is_back_family(sample.state):
			_relinquished[top_after]["mount"] = true
		if IbjjfScoring.is_back_family(_stable_state) and not IbjjfScoring.is_back_family(sample.state) and not IbjjfScoring.is_mount(sample.state):
			_relinquished[top_after]["back"] = true


func segment_name(sample: Sample, points: int) -> String:
	if points <= 0:
		return ""
	if _from_standing(sample):
		return "TAKEDOWN"
	if _headlock_takedown >= 0 and IbjjfScoring.controls_back(sample.state):
		var rest: int = points - IbjjfScoring.TAKEDOWN_POINTS
		return "TAKEDOWN" if rest <= 0 else "TAKEDOWN + " + score_name(rest, sample.state)
	if _is_sweep(sample):
		# Named by what it is: into side control its 2 points read "GUARD PASS" (2 < the pass's 3).
		var landed: int = points - IbjjfScoring.SWEEP_POINTS
		return SWEEP_LABEL if landed <= 0 else SWEEP_LABEL + " + " + score_name(landed, sample.state)
	var position: int = IbjjfScoring.position_points(_stable_state, sample.state, pass_points)
	var name: String = score_name(position, sample.state) if position > 0 else ""
	if position > IbjjfScoring.MOUNT_POINTS:
		name = "GUARD PASS + " + name  # passed straight into the mount
	return name


func _from_standing(sample: Sample) -> bool:
	## The change starts on the feet, or finishes a shot that had been sprawled on.
	return (
		not _stable_state.begins_with("GROUND_")
		or _shot.lands(_stable_state, sample.state, sample.initiator, 0 if sample.blue_top else 1)
	)


func _is_sweep(sample: Sample) -> bool:
	## The guard player comes on top by his own move, on the ground.
	var top_after: int = 0 if sample.blue_top else 1
	var top_before: int = 0 if _stable_blue_top else 1
	return (
		top_before != top_after and sample.initiator == top_after and IbjjfScoring.is_guard(_stable_state)
		and sample.state.begins_with("GROUND_")
	)


func stabilizing_share() -> float:
	## 0..1 of the 3-s count of the pending points (0 = nothing pending).
	if pending_fighter < 0:
		return 0.0
	return clampf(pending_seconds / stabilize_seconds[pending_fighter], 0.0, 1.0)


func transition_points(sample: Sample) -> int:
	## Points the fighter on top earns for the change from the last stable position.
	var top_after: int = 0 if sample.blue_top else 1
	var top_before: int = 0 if _stable_blue_top else 1
	var initiator_on_top: bool = sample.initiator == top_after
	if _standing_attacker >= 0 and top_after != _standing_attacker:
		return 0
	if _from_standing(sample) or not sample.state.begins_with("GROUND_"):
		return IbjjfScoring.score_for("NEUTRAL", sample.state, initiator_on_top)
	var points: int = IbjjfScoring.position_points(_stable_state, sample.state, pass_points)
	if top_before == top_after and points > 0:
		# Given up on his own and taken again: no new points (Rules Book 3.2).
		if IbjjfScoring.is_mount(sample.state) and _relinquished[top_after].has("mount"):
			points -= IbjjfScoring.MOUNT_POINTS
		elif IbjjfScoring.is_back(sample.state) and _relinquished[top_after].has("back"):
			points -= IbjjfScoring.BACK_POINTS
	if (
		top_before == top_after and _headlock_takedown == top_after
		and IbjjfScoring.is_front_headlock(_stable_state) and IbjjfScoring.controls_back(sample.state)
	):
		points += IbjjfScoring.TAKEDOWN_POINTS  # the back is controlled: the takedown counts (4.1.2)
	if _is_sweep(sample):
		# A sweep starts from guard. Landing in side control or north-south is
		# the sweep only: the sweeper never passed a guard (01/12/2026; before
		# it also scored the pass, 2 + 3). Landing in the mount adds the mount and
		# no pass either (operator 13/12/2026: "raspar e cair montado não dá 9
		# pontos, dá 6": it was 2 + 3 + 4).
		if sample.state in IbjjfScoring.PASS_STATES:
			points = 0
		elif IbjjfScoring.is_mount(sample.state):
			points = IbjjfScoring.MOUNT_POINTS
		points += IbjjfScoring.SWEEP_POINTS
	return points


func _advance_pending(sample: Sample, delta: float) -> void:
	if pending_fighter < 0 or sample.state != pending_state:
		return
	pending_seconds += delta
	if pending_seconds < stabilize_seconds[pending_fighter]:
		return
	cards[pending_fighter].points += pending_points
	banked[pending_fighter] += 1
	history.append([pending_fighter, pending_points, pending_label])
	_call("+%d  ·  %s" % [pending_points, pending_label], pending_fighter)
	_clear_pending()


static func score_name(points: int, state: String) -> String:
	if IbjjfScoring.is_mount(state):
		return "MOUNT"
	if IbjjfScoring.is_back(state):
		return "BACK TAKE"
	if points == IbjjfScoring.PASS_POINTS:
		return "GUARD PASS"
	return "TAKEDOWN / SWEEP"


func _advance_stall(sample: Sample, delta: float) -> void:
	var passive: PackedInt32Array = stalling_fighters(sample)
	if passive.is_empty():
		_restart_stall_window()  # mount / back: nobody is stalling
		return
	stall_seconds += delta
	if sample.guard_waits:
		_waited_seconds += delta
	var scale: float = INF
	for fighter: int in passive:
		scale = minf(scale, stall_scale[fighter])
	if not stall_warned and stall_seconds >= stall_warning_seconds * scale:
		stall_warned = true
		var refuses: bool = _refuses_to_pass(0 if sample.blue_top else 1)
		_call(PASS_CALL if refuses else stall_warning_call, passive[0] if passive.size() == 1 else -1)
	var penalized: int = 0
	for fighter: int in passive:
		if disqualified < 0 and stall_seconds >= stall_penalty_seconds * stall_scale[fighter]:
			_penalize(fighter)
			penalized += 1
	if penalized == 2 and cards[0].penalties == 3 and cards[1].penalties == 3:
		restart_standing = true  # both on a third stalling penalty (Rules Book 7.2.1 note)
	if penalized > 0:
		_restart_stall_window()


func stalling_fighters(sample: Sample) -> PackedInt32Array:
	## Who the referee is watching: the fighter with fewer initiated actions in
	## the window (both on a tie, see _is_behind), minus whoever the position exempts.
	var passive: PackedInt32Array = PackedInt32Array()
	var top: int = 0 if sample.blue_top else 1
	for fighter: int in range(2):
		var on_top: bool = fighter == top or not sample.state.begins_with("GROUND_")
		if _is_behind(fighter, top) and IbjjfScoring.can_stall(sample.state, on_top):
			passive.append(fighter)
	return passive


func _refuses_to_pass(top: int) -> bool:
	return _window_initiations[top] == 0 and _waited_seconds > stall_seconds * 0.5


func _is_behind(fighter: int, top: int) -> bool:
	## Did less than the other in the window, or nothing more. On a tie whoever is underneath in an open
	## guard is not called: it is the other who has to pass or stand up.
	var more: int = _window_initiations[fighter] - _window_initiations[1 - fighter]
	return more < 0 or (more == 0 and (fighter == top or not _refuses_to_pass(top)))


func _penalize(fighter: int) -> void:
	if IbjjfScoring.apply_penalty(cards[fighter], cards[1 - fighter]):
		disqualified = fighter
	_call("LUTE!  ·  PENALTY (STALLING)", fighter)


func _restart_stall_window() -> void:
	stall_seconds = 0.0
	stall_warned = false
	_window_initiations = PackedInt32Array([0, 0])
	_waited_seconds = 0.0


func _clear_pending() -> void:
	pending_fighter = -1
	pending_points = 0
	pending_state = ""
	pending_seconds = 0.0
	pending_label = ""
	pending_sweep = false


func _call(text: String, fighter: int) -> void:
	last_call = text
	last_call_fighter = fighter


func award_submission_exit(attacker: int) -> void:
	## The defender escaped a locked hold past the safety band: 2 points to the
	## attacker and a standing restart (Rules Book 1.3.7, 3.1.1).
	_clear_pending()
	_attack_owner = -1
	if not scoring_open:
		return
	cards[attacker].points += IbjjfScoring.TAKEDOWN_POINTS
	history.append([attacker, IbjjfScoring.TAKEDOWN_POINTS, "SUBMISSION ESCAPED OUT OF BOUNDS"])
	_call("+2  ·  SUBMISSION ESCAPED OUT OF BOUNDS", attacker)


func decision() -> Dictionary:
	return IbjjfScoring.decision(cards[0], cards[1])
