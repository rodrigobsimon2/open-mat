class_name PostBoutScenes
extends RefCounted
## Which of the original's cutscenes close a bout, and who is in each. Read from its code
## (analysis/motion_assets/cutscene_flow_probe/README.md): a finish goes from the winner's celebration
## (group 410) to the announcement (430) and the arm raise (440); a bout that went the distance shows
## the fighters at the horn (411) first.
## Ours (operator 29/12/2026): the winner goes about the whole mat ("aproveitar todo tatame/espaço para
## andar comemorando"), after a finish and once his arm was raised; and nobody films the one who
## lost ("não mostre a câmera focando em quem perdeu"), so group 420 and the beaten ones of 411 are out.
## The IBJJF and the ADCC do not celebrate (operator 30/12/2026: "nesses dois eventos não precisa ter
## comemoração pois temos aquelas ações pós luta"): the line, the arm raise from afar and the gestures.
## Example: PostBoutScenes.playlist("submission", false, false, rng)[1] -> {"scene": 306400, "cast": {1: "winner"}}

const WINNER: String = "winner"
const LOSER: String = "loser"
const REFEREE: String = "referee"
const PRESENTER: String = "presenter"
const ALONE: Dictionary = {1: WINNER}
const LINED_UP: Dictionary = {0: LOSER, 1: WINNER, 2: REFEREE}
const ARM: Dictionary = {1: WINNER, 2: REFEREE}
const BELT: Dictionary = {1: WINNER, 2: REFEREE, 12: PRESENTER}

## Group 410 without the ones that use the cage ("remova todos os clipes que tiverem grade envolvida"):
## those carry the two points his hands hold on it (dmy(0) and dmy(1)) or end more than 4.3 m from the
## middle, where it stands: 300600, 300601, 300700, 300701, 301000, 302000, 302001, 304500, 305200,
## 305900, 306000, 306300, 306700, 307700, 307800, 308000, 310600, 311200, 311800, 316800, 316900,
## 317100, 317200, 317300 and 317500.
## He crosses the mat in these: two spots of his way are 2.7 to 5.9 m apart, on a mat of 9 m where the
## original had its cage (measured on the clips).
const ROAMS: PackedInt32Array = [
	301600,
	301800,
	302100,
	302700,
	303000,
	303400,
	303500,
	303600,
	303700,
	303800,
	304400,
	305300,
	305500,
	306200,
	306800,
	306900,
	307000,
	307100,
	307200,
	307300,
	307400,
	307500,
	308100,
	308200,
	310300,
	310400,
	311300,
	315500,
	315600,
	315700,
	316200,
]
## And these are nearer the spot where he starts.
const STAYS: PackedInt32Array = [
	300000,
	300200,
	300300,
	300400,
	300500,
	300800,
	300900,
	301100,
	301200,
	301300,
	301400,
	301500,
	301700,
	301900,
	302200,
	302300,
	302400,
	302500,
	302600,
	302800,
	302900,
	303100,
	303200,
	303300,
	304000,
	304100,
	304200,
	304600,
	305000,
	305100,
	305400,
	305700,
	305800,
	306100,
	306400,
	306500,
	307600,
	307900,
	310000,
	310100,
	310500,
	310700,
	310900,
	311400,
	311500,
	315000,
	315100,
	315200,
	315300,
	315400,
	315800,
	315900,
	316000,
	316100,
	316300,
	316400,
	316500,
	316600,
	316700,
]
## Group 411: the fighter who thinks he won, by the cast it films.
const SURE_AT_HORN: Dictionary = {320200: 0, 320300: 0, 320600: 1, 320700: 1}
## Group 430, with the winner on the referee's left: he knows it, or waits for the judges.
const KNOWN_LINES: PackedInt32Array = [350000, 350100, 350400, 351300]
const JUDGED_LINES: PackedInt32Array = [351400, 351500]
const TITLE_LINES: PackedInt32Array = [350600, 350700, 351000]
## Group 440. Left out: 362900, the only one with the winner on the other side, and 362800, where the arm
## never goes up.
const ARM_RAISES: PackedInt32Array = [
	360000,
	360100,
	360200,
	360300,
	360400,
	360500,
	360600,
	360700,
	360800,
	360900,
	361100,
	361200,
	361300,
	361500,
	361600,
	361700,
	361800,
	361900,
	362100,
	362200,
	362300,
	362400,
	362600,
	362700,
	363200,
	363300,
	363400,
	363500,
	363600,
]
## The ones to film from afar: the winner stays near the referee, who neither turns his back on the picture
## nor gets to the one who lost (360800 and 361700 do, within 0.4 m); in 363400 the winner walks out of it.
const FAR_RAISES: PackedInt32Array = [
	360600,
	360700,
	360900,
	361100,
	361200,
	361300,
	361500,
	361600,
	361900,
	362100,
	363200,
	363300,
]
## The announcements that last as long as an arm raise: who lost waits as in them.
const WAITS: PackedInt32Array = [350000, 350100, 350400]
## The two arms of a draw, and the two fighters after it.
const DRAW_RAISE: PackedInt32Array = [369500, 369501]
## The title scenes (3650 to 3674) where the champion walks off with the belt on the picture, and the frame
## the hands that bring it get to his waist (within half a metre of it, both).
const BELTS: Dictionary = {365500: 75, 367000: 85, 367200: 125, 367300: 80}

## Last one drawn from each list, so the next bout does not repeat it.
static var _last: Dictionary[PackedInt32Array, int] = {}


static func all() -> PackedInt32Array:
	## Every scene the game plays: what tools/pms_scene has to export.
	var ids: PackedInt32Array = ROAMS + STAYS + KNOWN_LINES + JUDGED_LINES + TITLE_LINES
	ids.append_array(
		(
			ARM_RAISES
			+ DRAW_RAISE
			+ PackedInt32Array(SURE_AT_HORN.keys())
			+ PackedInt32Array(BELTS.keys())
		)
	)
	return ids


static func playlist(
	method: String, judged: bool, title: bool, rng: RandomNumberGenerator
) -> Array[Dictionary]:
	## The shots of a bout that ended by `method` (GrapplingArena.finish_method). A title bout goes
	## from the announcement to the belt (BeltHandover).
	var shots: Array[Dictionary] = _opening(method, rng)
	var lines: PackedInt32Array = JUDGED_LINES if judged or method == "draw" else KNOWN_LINES
	shots.append(_shot(draw(TITLE_LINES if title else lines, rng), LINED_UP))
	if method == "draw":
		for scene: int in DRAW_RAISE:
			shots.append(_shot(scene, LINED_UP))
	elif title:
		shots.append(_shot(draw(PackedInt32Array(BELTS.keys()), rng), BELT))
	else:
		shots.append(_shot(draw(ARM_RAISES, rng), ARM))
		if method != "dq":
			shots.append(_shot(draw(ROAMS, rng), ALONE))
	return shots


static func closes_plainly(ruleset: String) -> bool:
	## Example: closes_plainly("adcc_worlds") -> true
	return ruleset in BoutRules.IBJJF_RULESETS or BoutRules.named(ruleset).is_adcc()


static func plain_playlist(
	method: String, judged: bool, rng: RandomNumberGenerator
) -> Array[Dictionary]:
	## The shots of a bout of the IBJJF or of the ADCC.
	var lines: PackedInt32Array = JUDGED_LINES if judged or method == "draw" else KNOWN_LINES
	var line: int = draw(lines, rng)
	var shots: Array[Dictionary] = [_shot(line, LINED_UP)]
	if method == "draw":
		for scene: int in DRAW_RAISE:
			shots.append(_shot(scene, LINED_UP))
	else:
		shots.append(far_raise(draw(FAR_RAISES, rng), line))
	return shots


static func far_raise(scene: int, line: int) -> Dictionary:
	## An arm raise seen from afar, after the announcement `line`: who lost waits as in another one.
	## Example: far_raise(360600, 350000) -> {"scene": 360600, "cast": ARM, "line": 350100}
	return _shot(scene, ARM).merged({"line": WAITS[(WAITS.find(line) + 1) % WAITS.size()]})


static func _opening(method: String, rng: RandomNumberGenerator) -> Array[Dictionary]:
	## From the end of the bout to the announcement: the joy of the finish and then the mat, or the
	## horn. A disqualification has neither.
	if method == "submission":
		return [_shot(draw(STAYS, rng), ALONE), _shot(draw(ROAMS, rng), ALONE)]
	if method == "dq":
		return []
	var shots: Array[Dictionary] = [_at_horn(WINNER, rng)]
	if method == "draw":
		shots.append(_at_horn(LOSER, rng))
	return shots


static func draw(pool: PackedInt32Array, rng: RandomNumberGenerator) -> int:
	## One of the pool, not the one it gave last time.
	var index: int = rng.randi_range(0, pool.size() - 1)
	if pool.size() > 1 and pool[index] == _last.get(pool, 0):
		index = (index + 1) % pool.size()
	_last[pool] = pool[index]
	return pool[index]


static func _at_horn(who: String, rng: RandomNumberGenerator) -> Dictionary:
	var scene: int = draw(PackedInt32Array(SURE_AT_HORN.keys()), rng)
	return _shot(scene, {SURE_AT_HORN[scene]: who})


static func _shot(scene: int, cast: Dictionary) -> Dictionary:
	return {"scene": scene, "cast": cast}
