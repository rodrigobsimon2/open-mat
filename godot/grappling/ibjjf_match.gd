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


var cards: Array[IbjjfScoring.Card] = [IbjjfScoring.Card.new(), IbjjfScoring.Card.new()]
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
var stall_seconds: float = 0.0
## True once the referee called "LUTE!" in the current stalling window.
var stall_warned: bool = false
var _window_initiations: PackedInt32Array = PackedInt32Array([0, 0])
var _stable_state: String = "NEUTRAL"
var _stable_blue_top: bool = true
var _serial: int = 0
var _attack_owner: int = -1
var _attack_credited: bool = false


func reset(state: String = "NEUTRAL", blue_top: bool = true, serial: int = 0) -> void:
	cards = [IbjjfScoring.Card.new(), IbjjfScoring.Card.new()]
	disqualified = -1
	last_call = ""
	last_call_fighter = -1
	_clear_pending()
	_restart_stall_window()
	_stable_state = state
	_stable_blue_top = blue_top
	_serial = serial
	_attack_owner = -1


func observe(sample: Sample, delta: float) -> void:
	if disqualified >= 0:
		return
	_count_initiative(sample)
	if sample.attacker >= 0:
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
	_advance_pending(sample, delta)
	_advance_stall(sample, delta)


func _count_initiative(sample: Sample) -> void:
	if sample.serial == _serial:
		return
	_serial = sample.serial
	var who: int = clampi(sample.initiator, 0, 1)
	_window_initiations[who] += 1
	cards[who].initiative += 1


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
	var points: int = transition_points(sample)
	var label: String = segment_name(sample, points)
	if pending_fighter >= 0 and not _keeps_control(sample, top_after):
		## Reached but not held for 3 s: a near-score is an advantage.
		cards[pending_fighter].advantages += 1
		_call("ADVANTAGE  ·  NEAR SCORE", pending_fighter)
		_clear_pending()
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
	_stable_state = sample.state
	_stable_blue_top = sample.blue_top
	_restart_stall_window()


func _keeps_control(sample: Sample, top_after: int) -> bool:
	## The top fighter's own progression; a guard recovery by the bottom breaks it.
	return (
		top_after == pending_fighter
		and sample.initiator == pending_fighter
		and sample.state.begins_with("GROUND_")
	)


func segment_name(sample: Sample, points: int) -> String:
	if points <= 0:
		return ""
	if not _stable_state.begins_with("GROUND_"):
		return "TAKEDOWN"
	var position: int = IbjjfScoring.position_points(_stable_state, sample.state)
	var name: String = score_name(position, sample.state) if position > 0 else ""
	if position > IbjjfScoring.MOUNT_POINTS:
		name = "GUARD PASS + " + name  # passed straight into the mount
	if points > position:
		return "SWEEP" if name.is_empty() else "SWEEP + " + name
	return name


func stabilizing_share() -> float:
	## 0..1 of the 3-s count of the pending points (0 = nothing pending).
	if pending_fighter < 0:
		return 0.0
	return clampf(pending_seconds / IbjjfScoring.STABILIZE_SECONDS, 0.0, 1.0)


func transition_points(sample: Sample) -> int:
	## Points the fighter on top earns for the change from the last stable position.
	var top_after: int = 0 if sample.blue_top else 1
	var top_before: int = 0 if _stable_blue_top else 1
	var initiator_on_top: bool = sample.initiator == top_after
	if not _stable_state.begins_with("GROUND_") or not sample.state.begins_with("GROUND_"):
		return IbjjfScoring.score_for(_stable_state, sample.state, initiator_on_top)
	var points: int = IbjjfScoring.position_points(_stable_state, sample.state)
	if top_before != top_after and initiator_on_top and IbjjfScoring.is_guard(_stable_state):
		points += IbjjfScoring.SWEEP_POINTS  # a sweep starts from guard
	return points


func _advance_pending(sample: Sample, delta: float) -> void:
	if pending_fighter < 0 or sample.state != pending_state:
		return
	pending_seconds += delta
	if pending_seconds < IbjjfScoring.STABILIZE_SECONDS:
		return
	cards[pending_fighter].points += pending_points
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
	if not stall_warned and stall_seconds >= IbjjfScoring.STALL_WARNING_SECONDS:
		stall_warned = true
		_call("LUTE!  ·  ACTION", passive[0] if passive.size() == 1 else -1)
	if stall_seconds < IbjjfScoring.STALL_SECONDS:
		return
	for fighter: int in passive:
		if disqualified < 0:
			_penalize(fighter)
	_restart_stall_window()


func stalling_fighters(sample: Sample) -> PackedInt32Array:
	## Who the referee is watching: the fighter with fewer initiated actions in
	## the window (both on a tie), minus whoever the position exempts.
	var passive: PackedInt32Array = PackedInt32Array()
	var top: int = 0 if sample.blue_top else 1
	for fighter: int in range(2):
		var on_top: bool = fighter == top or not sample.state.begins_with("GROUND_")
		var behind: bool = _window_initiations[fighter] <= _window_initiations[1 - fighter]
		if behind and IbjjfScoring.can_stall(sample.state, on_top):
			passive.append(fighter)
	return passive


func _penalize(fighter: int) -> void:
	if IbjjfScoring.apply_penalty(cards[fighter], cards[1 - fighter]):
		disqualified = fighter
	_call("PENALTY  ·  STALLING", fighter)


func _restart_stall_window() -> void:
	stall_seconds = 0.0
	stall_warned = false
	_window_initiations = PackedInt32Array([0, 0])


func _clear_pending() -> void:
	pending_fighter = -1
	pending_points = 0
	pending_state = ""
	pending_seconds = 0.0
	pending_label = ""


func _call(text: String, fighter: int) -> void:
	last_call = text
	last_call_fighter = fighter


func decision() -> Dictionary:
	return IbjjfScoring.decision(cards[0], cards[1])
