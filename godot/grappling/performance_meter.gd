class_name PerformanceMeter
extends RefCounted
## The grade of one fighter in one bout, read live from how the bout went (operator
## 24/12/2026: "crie uma maneira de avaliar a performance baseado nas movimentações").
## A pure reading of BoutStats, so the bar on the screen and the grade that pays are the
## same number.
## What it values is what wins a grappling bout (operator 24/12/2026: "analise melhor em
## como deixar isso único para o grappling [...] o que faz uma luta de grappling ser ganha
## ou não quais são bons movimentos ou não"), in this order:
## - position: every change of position is judged by the rungs of PositionLadder it
##   climbed or fell and by who caused it, never by the name of the route. Bucked off
##   the mount into his own guard, a fighter lost the mount; it is no sweep;
## - control: bout-clock time from side control up, and time spent under it;
## - submissions: holds that got far enough to count, his and the ones he suffered;
## - defense: moves stopped, holds escaped.
## The score runs 0..100 from START. The n-th time of the same thing is worth FADE of the
## one before, so a release and re-entry loop buys no grade. The result comes on top at
## the end (final_score). Sizes are prototype calibration.
## Example: PerformanceMeter.letter(PerformanceMeter.score(stats, 0)) -> "B"

const START: float = 30.0
const FADE: float = 0.6
## A position won: BASE and STEP for every rung climbed, MOST at the top.
const GAIN_BASE: float = 3.0
const GAIN_STEP: float = 3.0
const GAIN_MOST: float = 15.0
const LOSS_BASE: float = 1.0
const LOSS_STEP: float = 2.0
const LOSS_MOST: float = 10.0
## On the feet a rung is a better grip, worth less than a position.
const GRIP_STEP: float = 2.0
const GRIP_LOSS: float = 1.0
## Bout-clock seconds of control for one point, and the most it gives; the same for the
## time spent under the other one.
const CONTROL_SEC: float = 10.0
const CONTROL_MOST: float = 12.0
const HELD_SEC: float = 15.0
const HELD_MOST: float = 8.0
const BLOCK: float = 3.0
const SUB_ESCAPED: float = 5.0
const THREAT: float = 7.0
const THREATENED: float = 4.0
const STOPPED: float = 1.5
const PENALTY: float = 6.0
const WIN: float = 15.0
const SUBMISSION_WIN: float = 20.0
const LOST: float = 6.0
const TAPPED: float = 15.0
## The least score of each letter, best first (CareerResults.GRADE_BONUS pays by letter).
const LETTERS: Array = [["A+", 85.0], ["A", 65.0], ["B", 45.0], ["C", 25.0], ["D", 0.0]]
## Names of ledger() that are a defense, for the bar's count.
const DEFENSES: PackedStringArray = ["BLOCKED", "ESCAPED THE HOLD", "ESCAPED", "GUARD RECOVERY", "REVERSAL"]


static func ledger(stats: BoutStats, fighter: int) -> Array[Dictionary]:
	## Everything that moved the grade, as {"name", "worth"}: the changes of position in
	## the order they happened, then what is counted. Example: ledger(stats, 0)[0] ->
	## {"name": "TAKEDOWN", "worth": 6.0}
	var out: Array[Dictionary] = []
	var other: int = 1 - fighter
	var before_state: String = "NEUTRAL"
	var before: int = 0
	var times: Dictionary = {}
	for step: Dictionary in stats.path:
		var blue: int = PositionLadder.rung(str(step["state"]), str(step["track"]))
		var now: int = blue if fighter == 0 else -blue
		var by: int = int(step["by"])
		# Nobody's move: only the end of a hold is judged, and only as a position lost.
		if by >= 0 or (bool(step["hold"]) and now < before):
			_judge(out, times, fighter, by, before_state, before, str(step["state"]), now)
		before_state = str(step["state"])
		before = now
	_count(out, "BLOCKED", BLOCK, stats.count(fighter, "blocks"))
	_count(out, "STOPPED", -STOPPED, stats.count(other, "blocks"))
	_count(out, "ESCAPED THE HOLD", SUB_ESCAPED, stats.count(fighter, "sub_escaped"))
	_count(out, "SUBMISSION THREAT", THREAT, threats(stats, fighter))
	_count(out, "UNDER THREAT", -THREATENED, threats(stats, other))
	for penalty: int in stats.penalties[fighter]:
		out.append({"name": "PENALTY", "worth": -PENALTY})
	return out


static func _judge(out: Array[Dictionary], times: Dictionary, fighter: int, by: int, before_state: String, before: int, state: String, now: int) -> void:
	## One change of position: his gain when he caused it, his loss when the other did.
	## What a fighter gives away himself (a guard pull, letting go) is neither. With
	## nobody's move behind it (by -1) it is how a hold ended: the one who had the better
	## position loses it, and the escape is paid as an escape (ESCAPED THE HOLD), not as a
	## position. The referee's restart and a staged position are nobody's (ledger).
	var change: int = now - before
	if change == 0:
		return
	if by >= 0 and (change > 0) != (by == fighter):
		return
	var standing: bool = not PositionLadder.on_ground(state) and not PositionLadder.on_ground(before_state)
	var name: String = gain_name(before_state, before, state, now) if change > 0 else loss_name(before_state, before, state, now)
	var worth: float
	if change > 0:
		worth = GRIP_STEP * change if standing else minf(GAIN_MOST, GAIN_BASE + GAIN_STEP * change)
	else:
		worth = GRIP_LOSS * change if standing else -minf(LOSS_MOST, LOSS_BASE - LOSS_STEP * change)
	out.append({"name": name, "worth": worth * pow(FADE, int(times.get(name, 0)))})
	times[name] = int(times.get(name, 0)) + 1


static func _count(out: Array[Dictionary], name: String, worth: float, times: int) -> void:
	for index: int in times:
		out.append({"name": name, "worth": worth * pow(FADE, index)})


static func gain_name(before_state: String, before: int, state: String, now: int) -> String:
	## What he did, by where he was and where he got to.
	## Example: gain_name("GROUND_MOUNT", -4, "GROUND_OPENGUARD", 1) -> "REVERSAL"
	if not PositionLadder.on_ground(state):
		return "ESCAPED" if PositionLadder.on_ground(before_state) else "GRIP WON"
	if not PositionLadder.on_ground(before_state):
		return "TAKEDOWN" if now > 0 else "ESCAPED"
	if before < 0 and now > 0:
		return "SWEEP" if IbjjfScoring.is_guard(before_state) else "REVERSAL"
	if before < 0:
		return "GUARD RECOVERY" if IbjjfScoring.is_guard(state) else "ESCAPED"
	if now == PositionLadder.BACK:
		return "BACK TAKE"
	if now == PositionLadder.MOUNT:
		return "MOUNT"
	return "GUARD PASS" if IbjjfScoring.is_guard(before_state) and now >= PositionLadder.SIDE else "TOP ADVANCE"


static func loss_name(before_state: String, before: int, state: String, now: int) -> String:
	## What was done to him. Example: loss_name("GROUND_MOUNT", 4, "GROUND_OPENGUARD", -1) -> "LOST THE MOUNT"
	if not PositionLadder.on_ground(state):
		return "HE ESCAPED" if PositionLadder.on_ground(before_state) else "LOST THE GRIP"
	if not PositionLadder.on_ground(before_state):
		return "TAKEN DOWN" if now < 0 else "LOST THE GRIP"
	if before == PositionLadder.MOUNT:
		return "LOST THE MOUNT"
	if before == PositionLadder.BACK:
		return "LOST THE BACK"
	if before > 0 and now < 0:
		return "SWEPT" if IbjjfScoring.is_guard(before_state) else "REVERSED"
	if before > 0:
		return "HE RECOVERED GUARD" if IbjjfScoring.is_guard(state) else "LOST GROUND"
	if now == -PositionLadder.BACK:
		return "BACK TAKEN"
	if now == -PositionLadder.MOUNT:
		return "MOUNTED"
	return "GUARD PASSED" if IbjjfScoring.is_guard(before_state) else "LOST GROUND"


static func score(stats: BoutStats, fighter: int) -> float:
	## The running grade, 0..100. Example: score(BoutStats.new(), 0) -> 30.0
	return total(ledger(stats, fighter), stats, fighter)


static func total(entries: Array[Dictionary], stats: BoutStats, fighter: int) -> float:
	## The grade of a ledger already read (the bar reads it once a tick).
	var sum: float = START
	for entry: Dictionary in entries:
		sum += float(entry["worth"])
	sum += minf(CONTROL_MOST, stats.control[fighter] / CONTROL_SEC)
	sum -= minf(HELD_MOST, stats.control[1 - fighter] / HELD_SEC)
	return clampf(sum, 0.0, 100.0)


static func threats(stats: BoutStats, fighter: int) -> int:
	## Submission chases that got far enough to count (an advantage in the IBJJF).
	var real: int = 0
	for chase: Dictionary in stats.chases[fighter]:
		real += int(float(chase["peak"]) >= IbjjfScoring.ADVANTAGE_PROGRESS or chase["result"] == "tapout")
	return real


static func final_score(stats: BoutStats, fighter: int, won: bool, method: String) -> float:
	## The grade that pays: the running one and the result.
	## Example: final_score(BoutStats.new(), 0, true, "submission") -> 65.0; lost on points -> 24.0
	return with_result(score(stats, fighter), won, method)


static func with_result(running: float, won: bool, method: String) -> float:
	## Example: with_result(30.0, true, "points") -> 45.0
	if won:
		return clampf(running + WIN + (SUBMISSION_WIN if method == "submission" else 0.0), 0.0, 100.0)
	return clampf(running - (TAPPED if method == "submission" else LOST), 0.0, 100.0)


static func letter(value: float) -> String:
	## Example: letter(64.9) -> "B"; letter(85.0) -> "A+"
	for row: Array in LETTERS:
		if value >= float(row[1]):
			return str(row[0])
	return "D"


static func defenses(entries: Array[Dictionary]) -> int:
	## Moves stopped, holds escaped and bad positions he got out of, in a ledger.
	var found: int = 0
	for entry: Dictionary in entries:
		found += int(entry["name"] in DEFENSES)
	return found


static func rung_of(stats: BoutStats, fighter: int) -> int:
	## The rung he is on, 0 before the two engage. Example: rung_of(stats, 0) -> 4
	if stats.path.is_empty():
		return 0
	var blue: int = PositionLadder.rung(str(stats.path[-1]["state"]), str(stats.path[-1]["track"]))
	return blue if fighter == 0 else -blue
