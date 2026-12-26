class_name BoutStats
extends RefCounted
## What each fighter did in one bout, by RouteTags tag (operator 01/12/2026,
## AGENTS.md): attempts, completions, blocks, submission chases and the
## counters that raise trait levels (FighterTraits.CATALOG "counter"). The
## arena and BoutSim feed it; the career reads it after official bouts
## (CareerResults.apply_trait_progress) and the post-fight summary shows it.
## Fighter 0 = blue (the player in the arena), 1 = red.
## Example: stats.completed(0, "sweep", "GROUND_OPENGUARDCLINCH")

const SUBMISSIONS_TRIED: String = "subs_tried"

## counters[fighter]: BoutStats / FighterTraits counter key -> int.
var counters: Array[Dictionary] = [{}, {}]
## attempts[fighter][tag] / done[fighter][tag] / stopped[fighter][tag]
## (stopped = the fighter blocked the opponent's tag).
var attempts: Array[Dictionary] = [{}, {}]
var done: Array[Dictionary] = [{}, {}]
var stopped: Array[Dictionary] = [{}, {}]
## One decision of memory per attacker, separate from the bout-wide tag counts.
var _denied: Array[Dictionary] = [{}, {}]
## Submission chases: [fighter] -> Array of {"kind", "peak" 0..1, "result"}.
var chases: Array[Array] = [[], []]
var hold_seconds: PackedFloat32Array = PackedFloat32Array([0.0, 0.0])
## Penalties on each one's card so far (the arena copies them from the match every tick).
var penalties: PackedInt32Array = PackedInt32Array([0, 0])
## The positions the bout settled in, in order (the grade reads the ladder from it,
## PerformanceMeter): {"state", "track" (blue's), "by" (who moved, -1 = nobody), "tag",
## "hold" (reached out of a submission hold)}.
var path: Array[Dictionary] = []
## Bout-clock seconds each one spent from PositionLadder.DOMINANT up.
var control: PackedFloat32Array = PackedFloat32Array([0.0, 0.0])
## Bout-clock seconds fought, and whether the winner had been behind on points: what
## makes a finish a candidate to Submission of the Year (FloAward).
var elapsed: float = 0.0
var came_back: bool = false
var _moved_by: int = -1
var _moved_tag: String = ""
var _in_hold: bool = false
## Running chase (attacker index, kind, peak meter), -1 = none.
var _chase_attacker: int = -1
var _chase_kind: String = ""
var _chase_peak: float = 0.0


func tally(fighter: int) -> Dictionary:
	## What the fighter got done, for the career record (CareerRecordStats.ACTIONS).
	## Example: stats.tally(0) -> {"takedown": 1, "pass": 2, "sweep": 0, "back_take": 1, "subs_tried": 3}
	var side: int = clampi(fighter, 0, 1)
	var out: Dictionary = {SUBMISSIONS_TRIED: chases[side].size()}
	for tag: String in [RouteTags.TAKEDOWN, RouteTags.PASS, RouteTags.SWEEP, RouteTags.BACK_TAKE]:
		out[tag] = int(done[side].get(tag, 0))
	return out


func add(fighter: int, key: String, amount: int = 1) -> void:
	var side: Dictionary = counters[clampi(fighter, 0, 1)]
	side[key] = int(side.get(key, 0)) + amount


func count(fighter: int, key: String) -> int:
	return int(counters[clampi(fighter, 0, 1)].get(key, 0))


func attempted(fighter: int, tag: String) -> void:
	_denied[fighter].clear()
	_bump(attempts, fighter, tag)


func completed(fighter: int, tag: String, from_state: String) -> void:
	## A transition the fighter started reached its end.
	_bump(done, fighter, tag)
	_moved_by = fighter
	_moved_tag = tag
	if tag != RouteTags.RELEASE and tag != RouteTags.RESET:
		add(fighter, "transitions_done")
	match tag:
		RouteTags.GRIP:
			add(fighter, "grip_won")
		RouteTags.TAKEDOWN:
			add(fighter, "takedown_far" if from_state == "NEUTRAL" else "takedown_clinch")
		RouteTags.GUARD_PULL:
			add(fighter, "guard_pull")
		RouteTags.PASS:
			add(fighter, "pass_" + RouteTags.pass_style(from_state))
		RouteTags.BACK_TAKE:
			add(fighter, "back_take")
		RouteTags.SWEEP:
			add(fighter, "sweep")
		RouteTags.GUARD_RECOVERY:
			add(fighter, "guard_retained")
		RouteTags.ESCAPE:
			add(fighter, "escape")
		RouteTags.SUB_CHAIN:
			add(fighter, "sub_chain")
		RouteTags.ENTRY:
			add(fighter, "entry")


func just_denied(fighter: int, state: String, track: String, slot: String) -> bool:
	var route: Dictionary = _denied[fighter]
	return not route.is_empty() and route.state == state and route.track == track and route.slot == slot


func blocked(defender: int, tag: String, state: String = "", track: String = "", slot: String = "") -> void:
	## The defender stopped the opponent's tagged transition.
	if not slot.is_empty():
		_denied[1 - defender] = {"state": state, "track": track, "slot": slot}
	_bump(stopped, defender, tag)
	add(defender, "blocks")
	match tag:
		RouteTags.TAKEDOWN:
			add(defender, "takedown_stuffed")
		RouteTags.PASS:
			add(defender, "guard_retained")
		RouteTags.SWEEP, RouteTags.ESCAPE, RouteTags.GUARD_RECOVERY:
			add(defender, "escape_blocked")


func settled(state: String, blue_track: String) -> void:
	## The two came to rest in a position. A hold is not one (the chase tells its story),
	## and whoever leaves it did so by the hold's own end, not by the route that entered.
	## Example: stats.settled("GROUND_SIDECTRL", "A")
	var by: int = _moved_by
	var tag: String = _moved_tag
	_moved_by = -1
	_moved_tag = ""
	var hold: bool = _in_hold
	_in_hold = state.begins_with("SUBMIT_")
	if _in_hold:
		return
	if not path.is_empty() and path[-1]["state"] == state and path[-1]["track"] == blue_track:
		return
	path.append({"state": state, "track": blue_track, "by": by, "tag": tag, "hold": hold})


func clock(seconds: float) -> void:
	## Bout-clock time passing where the two are: control for whoever is dominant.
	## Example: stats.clock(delta * rules.clock_scale)
	elapsed += seconds
	if path.is_empty():
		return
	var blue: int = PositionLadder.rung(str(path[-1]["state"]), str(path[-1]["track"]))
	if absi(blue) >= PositionLadder.DOMINANT:
		control[0 if blue > 0 else 1] += seconds


func position_scored(fighter: int) -> void:
	add(fighter, "positions_scored")


func chase_started(attacker: int, kind: String) -> void:
	_close_chase("cancelled")
	_chase_attacker = attacker
	_chase_kind = kind
	_chase_peak = 0.0


func chase_tick(meter_share: float, delta: float) -> void:
	if _chase_attacker < 0:
		return
	_chase_peak = maxf(_chase_peak, meter_share)
	hold_seconds[_chase_attacker] += delta


func chase_ended(result: String) -> void:
	## "tapout", "escape" or "cancelled" (released / switched).
	_close_chase(result)


func _close_chase(result: String) -> void:
	if _chase_attacker < 0:
		return
	var attacker: int = _chase_attacker
	chases[attacker].append({"kind": _chase_kind, "peak": _chase_peak, "result": result})
	var real: bool = _chase_peak >= IbjjfScoring.ADVANTAGE_PROGRESS or result == "tapout"
	var key: String = _chase_kind.trim_prefix("sub_") + "_scored"
	if real:
		add(attacker, key)
	if result == "tapout":
		add(attacker, key, 2)  # a finish counts 3
	if result == "escape":
		add(1 - attacker, "sub_escaped")
		_bump(stopped, 1 - attacker, _chase_kind)  # the CPU adapts to escaped holds too
	_chase_attacker = -1
	_chase_kind = ""
	_chase_peak = 0.0


func finish(winner: int, method: String, went_distance: bool, trailed: PackedInt32Array) -> void:
	## Bout over: per-fighter result counters. `trailed[i]` = 1 when fighter i
	## was behind on points at some point. method: submission, points,
	## advantages, penalties, referee, decision, dq, draw.
	_close_chase("cancelled")
	for fighter: int in range(2):
		add(fighter, "hold_seconds", int(hold_seconds[fighter]))
		if went_distance:
			add(fighter, "full_time_bouts")
	if winner < 0 or winner > 1:
		return
	came_back = trailed[winner] == 1
	if method == "submission":
		add(winner, "sub_wins")
	elif method in ["points", "advantages", "penalties", "referee", "decision"]:
		add(winner, "points_wins")
	if trailed.size() > winner and trailed[winner] > 0:
		add(winner, "comeback_wins")


func success_rate(fighter: int, tag: String) -> float:
	## Completed / attempted for one tag (0 with no attempts).
	var tries: int = int(attempts[fighter].get(tag, 0))
	return float(done[fighter].get(tag, 0)) / tries if tries > 0 else 0.0


func lines(fighter: int) -> Array[String]:
	## Post-fight rows: "SWEEPS  2 / 3" for every tag the fighter tried.
	var out: Array[String] = []
	for tag: String in RouteTags.ALL:
		if tag in [RouteTags.RELEASE, RouteTags.RESET]:
			continue
		var tries: int = int(attempts[fighter].get(tag, 0))
		if tries > 0:
			out.append("%s  %d / %d" % [RouteTags.title(tag), int(done[fighter].get(tag, 0)), tries])
	return out


static func _bump(table: Array[Dictionary], fighter: int, tag: String) -> void:
	var side: Dictionary = table[clampi(fighter, 0, 1)]
	side[tag] = int(side.get(tag, 0)) + 1
