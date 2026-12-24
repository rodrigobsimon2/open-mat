class_name PerformanceMeter
extends RefCounted
## The grade of one fighter in one bout, read live from what he did (operator
## 24/12/2026: "crie uma maneira de avaliar a performance baseado nas movimentações",
## the bar being "um resumo tipo no 2K"). A pure reading of BoutStats, so the bar on the
## screen and the grade that pays are the same number.
## The score runs 0..100 from START. Up: positions won, defenses, escapes, real
## submission threats. Down: positions given up, his own moves stopped, real threats
## suffered, penalties. The n-th time of the same thing is worth FADE of the one before
## (at most 2.5 times the first), so a release and re-entry loop buys no grade. The result
## comes on top at the end (final_score). Sizes are prototype calibration.
## Example: PerformanceMeter.letter(PerformanceMeter.score(stats, 0)) -> "B"

const START: float = 30.0
const FADE: float = 0.6
## What a finished move of each tag is worth to who did it, and costs who suffered it.
const GAINS: Dictionary = {
	RouteTags.TAKEDOWN: 8.0, RouteTags.PASS: 8.0, RouteTags.SWEEP: 8.0, RouteTags.BACK_TAKE: 10.0,
	RouteTags.ADVANCE: 6.0, RouteTags.ESCAPE: 6.0, RouteTags.GUARD_RECOVERY: 5.0,
	RouteTags.SUB_CHAIN: 3.0, RouteTags.GUARD_PULL: 2.0, RouteTags.GRIP: 1.0,
}
const GIVEN_UP: Dictionary = {
	RouteTags.TAKEDOWN: 4.0, RouteTags.PASS: 4.0, RouteTags.SWEEP: 4.0, RouteTags.BACK_TAKE: 5.0,
	RouteTags.ADVANCE: 3.0,
}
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
## The four numbers beside the grade.
const POSITIONS: PackedStringArray = [
	RouteTags.TAKEDOWN, RouteTags.PASS, RouteTags.SWEEP, RouteTags.BACK_TAKE, RouteTags.ADVANCE
]


static func repeated(worth: float, times: int) -> float:
	## `times` of the same thing, each worth FADE of the one before.
	## Example: repeated(8.0, 2) -> 12.8
	return worth * (1.0 - pow(FADE, times)) / (1.0 - FADE)


static func score(stats: BoutStats, fighter: int) -> float:
	## The running grade, 0..100. Example: score(BoutStats.new(), 0) -> 30.0
	var other: int = 1 - fighter
	var total: float = START
	for tag: String in GAINS:
		total += repeated(GAINS[tag], int(stats.done[fighter].get(tag, 0)))
	for tag: String in GIVEN_UP:
		total -= repeated(GIVEN_UP[tag], int(stats.done[other].get(tag, 0)))
	total += repeated(BLOCK, stats.count(fighter, "blocks")) - repeated(STOPPED, stats.count(other, "blocks"))
	total += repeated(SUB_ESCAPED, stats.count(fighter, "sub_escaped"))
	total += repeated(THREAT, threats(stats, fighter)) - repeated(THREATENED, threats(stats, other))
	total -= PENALTY * stats.penalties[fighter]
	return clampf(total, 0.0, 100.0)


static func threats(stats: BoutStats, fighter: int) -> int:
	## Submission chases that got far enough to count (an advantage in the IBJJF).
	var real: int = 0
	for chase: Dictionary in stats.chases[fighter]:
		real += int(float(chase["peak"]) >= IbjjfScoring.ADVANTAGE_PROGRESS or chase["result"] == "tapout")
	return real


static func final_score(stats: BoutStats, fighter: int, won: bool, method: String) -> float:
	## The grade that pays: the running one and the result.
	## Example: final_score(BoutStats.new(), 0, true, "submission") -> 65.0; lost on points -> 24.0
	var total: float = score(stats, fighter)
	if won:
		total += WIN + (SUBMISSION_WIN if method == "submission" else 0.0)
	else:
		total -= TAPPED if method == "submission" else LOST
	return clampf(total, 0.0, 100.0)


static func letter(value: float) -> String:
	## Example: letter(64.9) -> "B"; letter(85.0) -> "A+"
	for row: Array in LETTERS:
		if value >= float(row[1]):
			return str(row[0])
	return "D"


static func figures(stats: BoutStats, fighter: int) -> PackedInt32Array:
	## Positions won, submissions tried, defenses, and the share of his moves that
	## landed (0..100). Example: figures(stats, 0) -> [3, 1, 2, 60]
	var positions: int = 0
	var tried: int = 0
	var landed: int = 0
	for tag: String in POSITIONS:
		positions += int(stats.done[fighter].get(tag, 0))
	for tag: String in stats.attempts[fighter]:
		if tag not in [RouteTags.RELEASE, RouteTags.RESET]:
			tried += int(stats.attempts[fighter][tag])
			landed += int(stats.done[fighter].get(tag, 0))
	var defenses: int = stats.count(fighter, "blocks") + stats.count(fighter, "sub_escaped")
	return [positions, stats.chases[fighter].size(), defenses, roundi(100.0 * landed / tried) if tried > 0 else 0]


static func last_move(stats: BoutStats, seen: Dictionary) -> String:
	## The tag of whatever the two did since `seen` (which this updates), "" for nothing:
	## the bar says it as the grade moves. Example: last_move(stats, {}) -> "pass"
	var found: String = ""
	for fighter: int in range(2):
		for stopped: bool in [false, true]:
			var table: Dictionary = (stats.stopped if stopped else stats.done)[fighter]
			for tag: String in table:
				var key: String = "%d%s%s" % [fighter, "s" if stopped else "d", tag]
				if int(table[tag]) > int(seen.get(key, 0)):
					found = "block" if stopped else tag
				seen[key] = int(table[tag])
	return found
