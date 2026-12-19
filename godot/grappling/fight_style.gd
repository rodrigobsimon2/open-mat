class_name FightStyle
extends RefCounted
## One athlete's way of fighting on top of his archetype (operator 19/12/2026: "vamos
## montar um estilo com base nisso, tem que ser detalhista nesse ponto"). The numbers come
## from his bouts one by one (tools/roster_scrape, style.rs) or, for whom no page tells
## about, from a draw around his archetype:
##   {"profiled", "finish" (wins by submission, of 100), "attack": [arm, choke, leg],
##    "subbed" (losses by submission, of 100), "weak": [arm, choke, leg], "back",
##    "signature": [two submissions], "temper"}
## They change his game plan (0.5x to 2x of the archetype's), move his ratings without
## changing the overall, and choose his traits. Every factor is Open Mat's calibration.
## Example: FightStyle.plan(GamePlan.for_archetype("leg_locker"), style).weight("sub_leg")

const LOW: float = 0.5
const HIGH: float = 2.0
## The finishing rate of a pro field (AGENTS.md): a style at it changes nothing.
const USUAL_FINISH: float = 0.45
const USUAL_SUBBED: float = 0.30
const FAMILY_TAGS: PackedStringArray = ["sub_arm", "sub_choke", "sub_leg"]
const POINT_TAGS: PackedStringArray = ["pass", "advance", "sweep"]
const RATING_SWING: int = 5
## [trait, key of the style, least value]: what his fights say he is.
const TRAIT_SIGNS: Array[Array] = [
	["leg_locker", "leg", 50], ["choke_artist", "choke", 55], ["arm_hunter", "arm", 45],
	["back_taker", "back", 40], ["chain_attacker", "finish", 60], ["escape_artist", "kept", 85],
]


static func factors(style: Dictionary) -> Dictionary:
	## Tag -> multiplier of the archetype's weight; "pace" is the think-time one.
	## Example: a 70% leg finisher -> {"sub_leg": 1.9, "entry": 1.45, ...}
	if style.is_empty():
		return {}
	var finish: float = float(style["finish"]) / 100.0
	var hunts: float = 1.0 + (finish - USUAL_FINISH) * 1.2
	var out: Dictionary = {}
	for index: int in range(FAMILY_TAGS.size()):
		# A third each changes nothing; all on one family doubles it.
		out[FAMILY_TAGS[index]] = hunts * (0.5 + 1.5 * float(style["attack"][index]) / 100.0)
	out["sub_chain"] = hunts
	out["entry"] = 0.55 + 1.35 * float(style["attack"][2]) / 100.0
	out["back_take"] = 0.8 + float(style["back"]) / 100.0
	for tag: String in POINT_TAGS:
		out[tag] = 1.0 - (finish - USUAL_FINISH) * 0.9
	for tag: String in out:
		out[tag] = clampf(float(out[tag]), LOW, HIGH)
	out["pace"] = clampf(1.0 - (finish - USUAL_FINISH) * 0.25, 0.9, 1.1)  # finishers act sooner
	return out


static func plan(base: GamePlan, style: Dictionary) -> GamePlan:
	## The archetype's plan as this athlete plays it.
	var change: Dictionary = factors(style)
	for tag: String in change:
		if tag == "pace":
			base.pace *= float(change[tag])
		else:
			base.weights[tag] = base.weight(tag) * float(change[tag])
	return base


static func tuned(ratings: Dictionary, style: Dictionary) -> Dictionary:
	## The same overall, moved: a finisher trades top control for submission offense, and
	## one who is rarely submitted trades takedown defense for submission defense.
	if style.is_empty():
		return ratings
	_trade(ratings, "submission_offense", "top_offense", roundi((float(style["finish"]) - USUAL_FINISH * 100.0) / 8.0))
	_trade(ratings, "submission_defense", "takedown_defense", roundi((USUAL_SUBBED * 100.0 - float(style["subbed"])) / 6.0))
	return ratings


static func _trade(ratings: Dictionary, gains: String, pays: String, points: int) -> void:
	points = clampi(points, -RATING_SWING, RATING_SWING)
	points = clampi(points, 1 - int(ratings[gains]), CafArchetype.RATING_MAX - int(ratings[gains]))
	points = clampi(points, int(ratings[pays]) - CafArchetype.RATING_MAX, int(ratings[pays]) - 1)
	ratings[gains] = int(ratings[gains]) + points
	ratings[pays] = int(ratings[pays]) - points


static func signs(style: Dictionary) -> PackedStringArray:
	## The traits his fights point to, most telling first. Example: ["leg_locker"]
	var out: PackedStringArray = []
	if style.is_empty():
		return out
	var read: Dictionary = {
		"arm": style["attack"][0], "choke": style["attack"][1], "leg": style["attack"][2],
		"back": style["back"], "finish": style["finish"], "kept": 100 - int(style["subbed"]),
	}
	for sign: Array in TRAIT_SIGNS:
		if int(read[sign[1]]) >= int(sign[2]):
			out.append(str(sign[0]))
	return out


static func scouting(style: Dictionary) -> String:
	## What the fight day screen says of him: "REAR NAKED, HEEL HOOK · 62% FINISHES".
	if style.is_empty():
		return ""
	var names: PackedStringArray = []
	for technique: String in style["signature"]:
		names.append(LocalText.label(technique.to_upper()))
	return LocalText.message("%s · %d%% FINISHES") % [", ".join(names), int(style["finish"])]
