class_name CafBuild
extends RefCounted
## The free build of the career athlete (operator 19/12/2026: "extrair como é a lógica da
## criação do myplayer e como podemos aplicar no nosso caso", "deixe equilibrado"). The
## rules have the shape read from NBA 2K HQ (analysis/nba2k_hq/README.md), over Open Mat's
## 13 ratings:
##   - the body gives the highest ceiling of each rating (body_max): a multiplier by weight
##     and by how tall he is for it, over (TOP - FLOOR);
##   - the player chooses a ceiling ("cap") per rating, and every cap point costs budget,
##     more from 80 up (price), like 2K's weight of a rating growing with the rating;
##   - attack and defense of one area stay within LINK of each other;
##   - he starts at overall 60 with the shape of his caps and grows up to them.
## The six old archetypes are ready builds (SHAPES), fitted to the body and the budget.
## Every number is calibration, kept even by tools/sim_matchups.gd and
## tools/sim_build_space.gd.
## Example: CafBuild.fitted("wrestler", 170, 180)["takedown_offense"] -> 97

const KEYS: PackedStringArray = [
	"clinch_offense", "clinch_defense", "takedown_offense", "takedown_defense", "top_offense",
	"top_defense", "bottom_offense", "bottom_defense", "submission_offense", "submission_defense",
	"strength", "cardio", "explosion",
]
## The columns of the build screen, left to right: the body, then each area.
const COLUMNS: PackedStringArray = [
	"strength", "cardio", "explosion", "clinch_offense", "clinch_defense", "takedown_offense",
	"takedown_defense", "top_offense", "top_defense", "bottom_offense", "bottom_defense",
	"submission_offense", "submission_defense",
]
const FLOOR: int = 65
const TOP: int = 99
## What the caps of one athlete may cost together.
const BUDGET: float = 325.0
## [from this cap point up, cost of each point]; below the first, 1.
const PRICE_STEPS: Array[Array] = [[80, 1.5], [85, 2.0], [90, 3.0], [95, 5.0]]
const LINK: int = 22
const START_OVERALL: int = 60
## The body the ready builds are shown on before the player has one.
const REFERENCE_LBS: int = 170
const REFERENCE_CM: int = 180
const WEIGHT_RANGE_LBS: Vector2 = Vector2(115.0, 300.0)
## Body mass index of someone neither lanky nor stocky, at the lightest and at the
## heaviest weight, and the points from there to fully lanky or fully stocky.
const EVEN_BMI: Vector2 = Vector2(21.0, 31.0)
const BMI_SPAN: float = 5.0
const SKILL_REACH: float = 0.96
## [share at the lightest, change to the heaviest, change for a lanky body].
const BODY: Dictionary = {
	"strength": [0.80, 0.21, -0.06], "cardio": [1.0, -0.20, 0.0], "explosion": [1.0, -0.14, 0.0],
	"bottom_offense": [SKILL_REACH, 0.0, 0.05], "bottom_defense": [SKILL_REACH, 0.0, 0.03],
	"submission_offense": [SKILL_REACH, 0.0, 0.04], "top_offense": [SKILL_REACH, 0.0, -0.05],
	"top_defense": [SKILL_REACH, 0.0, -0.03], "takedown_offense": [SKILL_REACH, 0.0, -0.04],
	"takedown_defense": [SKILL_REACH, 0.0, -0.05], "clinch_offense": [SKILL_REACH, 0.0, -0.03],
}
const LOWEST_MAX: int = 70
## The shape of each ready build, in KEYS order. Only the differences between the
## numbers matter: fitted() moves them all together until the budget is spent.
const SHAPES: Dictionary = {
	"wrestler": [88, 78, 97, 82, 89, 90, 71, 75, 72, 82, 84, 82, 75],
	"judoka": [88, 81, 99, 83, 89, 97, 75, 83, 91, 89, 79, 79, 81],
	"guard_player": [76, 80, 72, 80, 78, 76, 99, 88, 91, 84, 72, 80, 76],
	"pressure_passer": [78, 80, 76, 80, 99, 90, 74, 80, 84, 82, 84, 76, 72],
	"leg_locker": [80, 82, 81, 85, 78, 78, 85, 81, 99, 83, 75, 77, 87],
}
## The worst pairing of each ready build in tools/sim_matchups.gd -- 20 75 (19/12/2026).
const BAD_MATCHUP: Dictionary = {
	"wrestler": "guard_player", "judoka": "pressure_passer",
	"guard_player": "leg_locker", "pressure_passer": "leg_locker", "leg_locker": "wrestler",
}
const TANK_STRENGTH: int = 92
const ESCAPE_EDGE: int = 4
const AREA_TITLES: Dictionary = {
	"clinch": "CLINCH", "takedown": "WRESTLING", "top": "PRESSURE", "bottom": "GUARD",
	"submission": "SUBMISSION",
}

static var _fitted: Dictionary = {}
static var _prices: PackedFloat32Array = []


static func price(cap: int) -> float:
	## Budget one cap takes. Example: price(79) -> 14.0, price(99) -> 71.5
	if _prices.is_empty():
		var total: float = 0.0
		_prices.resize(TOP + 1)
		for point: int in range(FLOOR + 1, TOP + 1):
			var each: float = 1.0
			for step: Array in PRICE_STEPS:
				if point >= int(step[0]):
					each = float(step[1])
			total += each
			_prices[point] = total
	return _prices[clampi(cap, 0, TOP)]


static func cost(caps: Dictionary) -> float:
	var total: float = 0.0
	for key: String in KEYS:
		total += price(int(caps[key]))
	return total


static func body_max(lbs: float, cm: float) -> Dictionary:
	## The highest cap of each rating for this body.
	## Example: body_max(300, 185)["cardio"] -> 89, body_max(130, 185)["strength"] -> 87
	var mass: float = clampf(inverse_lerp(WEIGHT_RANGE_LBS.x, WEIGHT_RANGE_LBS.y, lbs), 0.0, 1.0)
	var even: float = lerpf(EVEN_BMI.x, EVEN_BMI.y, mass)
	var lank: float = clampf((even - CafProfile.body_mass_index(lbs, cm)) / BMI_SPAN, -1.0, 1.0)
	var out: Dictionary = {}
	for key: String in KEYS:
		var row: Array = BODY.get(key, [SKILL_REACH, 0.0, 0.0])
		var share: float = float(row[0]) + float(row[1]) * mass + float(row[2]) * lank
		out[key] = clampi(roundi(FLOOR + (TOP - FLOOR) * share), LOWEST_MAX, TOP)
	return out


static func even_height(lbs: float) -> float:
	## The height at which this weight is neither lanky nor stocky. Example: 170 lb -> 175
	var mass: float = clampf(inverse_lerp(WEIGHT_RANGE_LBS.x, WEIGHT_RANGE_LBS.y, lbs), 0.0, 1.0)
	return sqrt(lbs * CafProfile.LBS_TO_KG / lerpf(EVEN_BMI.x, EVEN_BMI.y, mass)) * 100.0


static func fitted(build_id: String, lbs: float = REFERENCE_LBS, cm: float = REFERENCE_CM) -> Dictionary:
	## The ready build on this body: its shape as high as the budget and the body allow.
	var name: String = "%s/%d/%d" % [build_id, roundi(lbs), roundi(cm)]
	if not _fitted.has(name):
		var shape: Array = SHAPES.get(build_id, SHAPES["wrestler"])
		var caps: Dictionary = {}
		for lift: int in range(30, -60, -1):
			caps = _shaped(shape, lift, body_max(lbs, cm))
			if cost(caps) <= BUDGET:
				break
		_fitted[name] = _topped_up(caps, lbs, cm)
	return (_fitted[name] as Dictionary).duplicate()


static func _shaped(shape: Array, lift: int, highest: Dictionary) -> Dictionary:
	var caps: Dictionary = {}
	for index: int in range(KEYS.size()):
		caps[KEYS[index]] = clampi(int(shape[index]) + lift, FLOOR, int(highest[KEYS[index]]))
	return caps


static func _topped_up(caps: Dictionary, lbs: float, cm: float) -> Dictionary:
	## Spends what the whole-point lift left over, lowest cap first.
	var grew: bool = true
	while grew:
		grew = false
		var order: Array = Array(KEYS)
		order.sort_custom(func(a: String, b: String) -> bool: return int(caps[a]) < int(caps[b]))
		for key: String in order:
			if step(caps, key, 1, lbs, cm):
				grew = true
				break
	return caps


static func ids() -> PackedStringArray:
	return PackedStringArray(SHAPES.keys())


static func partner(key: String) -> String:
	## The other half of an area ("" for the physical ratings).
	if key.ends_with("_offense"):
		return key.trim_suffix("_offense") + "_defense"
	if key.ends_with("_defense"):
		return key.trim_suffix("_defense") + "_offense"
	return ""


static func block_reason(caps: Dictionary, lbs: float, cm: float) -> String:
	## Why these caps are not a legal build ("" = they are).
	var highest: Dictionary = body_max(lbs, cm)
	for key: String in KEYS:
		var cap: int = int(caps.get(key, 0))
		if cap < FLOOR or cap > int(highest[key]):
			return "%s %d is outside %d-%d" % [key, cap, FLOOR, int(highest[key])]
		var other: String = partner(key)
		if other != "" and cap - int(caps.get(other, 0)) > LINK:
			return "%s is more than %d over %s" % [key, LINK, other]
	if cost(caps) > BUDGET + 0.001:
		return "costs %.1f of %.1f" % [cost(caps), BUDGET]
	return ""


static func step(caps: Dictionary, key: String, change: int, lbs: float, cm: float) -> bool:
	## Raises or lowers one cap by a point, dragging its linked half along like 2K's
	## associated attributes. Changes `caps` only when the result is legal.
	var tried: Dictionary = caps.duplicate()
	tried[key] = int(tried[key]) + change
	var other: String = partner(key)
	if other != "":
		tried[other] = clampi(int(tried[other]), int(tried[key]) - LINK, int(tried[key]) + LINK)
	if block_reason(tried, lbs, cm) != "":
		return false
	caps.merge(tried, true)
	return true


static func start(caps: Dictionary) -> Dictionary:
	## The ratings a career begins with: the shape of the caps at overall 60.
	return at_overall(caps, START_OVERALL)


static func at_overall(caps: Dictionary, overall: int) -> Dictionary:
	## The build on its way up: every rating the same distance under its cap, so the
	## mean is `overall`. Past the build's ceiling (roster athletes) they rise together.
	## Example: at_overall(fitted("wrestler"), 75)["takedown_offense"] -> 89
	var shift: float = overall - _mean(caps)
	var out: Dictionary = {}
	for key: String in KEYS:
		out[key] = clampi(roundi(float(caps[key]) + shift), 1, TOP)
	return _evened(out, overall)


static func _evened(ratings: Dictionary, overall: int) -> Dictionary:
	## Rounding and the 1..99 limits leave the total a few points off: hands them out, or
	## takes them back, one per rating from the highest down, until the mean is the overall.
	var order: Array = Array(KEYS)
	order.sort_custom(func(a: String, b: String) -> bool: return int(ratings[a]) > int(ratings[b]))
	var owed: int = overall * KEYS.size() - roundi(_mean(ratings) * KEYS.size())
	for turn: int in range(absi(owed) * 2):
		var key: String = order[turn % order.size()]
		if owed != 0 and int(ratings[key]) + signi(owed) in range(1, TOP + 1):
			ratings[key] = int(ratings[key]) + signi(owed)
			owed -= signi(owed)
	return ratings


static func _mean(ratings: Dictionary) -> float:
	var total: float = 0.0
	for key: String in KEYS:
		total += float(ratings[key])
	return total / KEYS.size()


static func settled(caps: Dictionary, lbs: float, cm: float) -> Dictionary:
	## Caps chosen on another body, brought inside this one: each down to the body's
	## highest, then the higher half of an area down to LINK over the lower.
	var highest: Dictionary = body_max(lbs, cm)
	var out: Dictionary = {}
	for key: String in KEYS:
		out[key] = clampi(int(caps.get(key, FLOOR)), FLOOR, int(highest[key]))
	for key: String in KEYS:
		var other: String = partner(key)
		if other != "":
			out[key] = mini(int(out[key]), int(out[other]) + LINK)
	return out


static func ceiling(caps: Dictionary) -> int:
	## The overall of the build with every cap reached.
	return roundi(_mean(caps))


static func areas(caps: Dictionary) -> Array:
	## The five areas, strongest first, by attack plus defense. Example: ["takedown", "top", ...]
	var ranked: Array = []
	for area: String in CafArchetype.SKILL_AREAS:
		ranked.append([int(caps[area + "_offense"]) * 2 + int(caps[area + "_defense"]), area])
	ranked.sort_custom(func(a: Array, b: Array) -> bool: return a[0] > b[0])
	return ranked.map(func(row: Array) -> String: return str(row[1]))


static func describe(caps: Dictionary) -> String:
	## The build's name, from its two strongest areas. Example: "WRESTLING / PRESSURE"
	## Two builds have a mat nickname instead (operator 19/12/2026: "quando o cara é muito
	## grande e forte pode chamar de BIGORNA, quando ele é bom de sair de posições ruins
	## pode chamar de BORRACHA"): strength as the highest cap, at TANK_STRENGTH or more, and
	## the five defenses ESCAPE_EDGE points over the five attacks on average.
	var defense: int = 0
	for key: String in KEYS:
		defense += int(caps[key]) * (int(key.ends_with("_defense")) - int(key.ends_with("_offense")))
	if int(caps["strength"]) >= TANK_STRENGTH and int(caps["strength"]) >= int(caps.values().max()):
		return LocalText.label("ANVIL")
	if defense >= ESCAPE_EDGE * 5:
		return LocalText.label("RUBBER")
	var best: Array = areas(caps)
	return "%s / %s" % [LocalText.label(AREA_TITLES[best[0]]), LocalText.label(AREA_TITLES[best[1]])]


static func closest(caps: Dictionary) -> String:
	## The ready build these caps are nearest to, counting the highest caps six times
	## (2K's closest match weighs what the build is best at).
	var order: Array = Array(KEYS)
	order.sort_custom(func(a: String, b: String) -> bool: return int(caps[a]) > int(caps[b]))
	var best: String = ""
	var least: float = INF
	for id: String in SHAPES:
		var theirs: Dictionary = fitted(id)
		var distance: float = 0.0
		for index: int in range(order.size()):
			var gap: int = absi(int(caps[order[index]]) - int(theirs[order[index]]))
			distance += gap * (6.0 if index < 5 else 1.0)
		if distance < least:
			least = distance
			best = id
	return best


static func bad_matchup(build_id: String) -> String:
	## The ready build that beats this one most often (BAD_MATCHUP).
	return str(BAD_MATCHUP.get(build_id, build_id))


static func strengths(caps: Dictionary, count: int = 3) -> PackedStringArray:
	return _ends(caps, count, true)


static func weaknesses(caps: Dictionary, count: int = 3) -> PackedStringArray:
	return _ends(caps, count, false)


static func _ends(caps: Dictionary, count: int, highest: bool) -> PackedStringArray:
	var order: Array = Array(KEYS)
	order.sort_custom(func(a: String, b: String) -> bool:
		return int(caps[a]) > int(caps[b]) if highest else int(caps[a]) < int(caps[b]))
	return PackedStringArray(order.slice(0, count))
