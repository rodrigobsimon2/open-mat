class_name FightStyle
extends RefCounted
## One athlete's way of fighting on top of his archetype (operator 19/12/2026: "vamos
## montar um estilo com base nisso, tem que ser detalhista nesse ponto"). The numbers come
## from his bouts one by one (tools/roster_scrape, style.rs) or, for whom no page tells
## about, from a draw around his archetype:
##   {"profiled", "finish" (wins by submission, of 100), "attack": [arm, choke, leg],
##    "subbed" (losses by submission, of 100), "weak": [arm, choke, leg], "back",
##    "signature": [two submissions], "temper", "tendencies", "trust"}
## The tendencies move his game plan (Tendencies.of); the rest chooses his traits and
## what the fight day screen says of him.
## Example: FightStyle.signs(style) -> ["leg_locker"]

## [trait, key of the style, least value]: what his fights say he is.
const TRAIT_SIGNS: Array[Array] = [
	["leg_locker", "leg", 50], ["choke_artist", "choke", 55], ["arm_hunter", "arm", 45],
	["back_taker", "back", 40], ["chain_attacker", "finish", 60], ["escape_artist", "kept", 85],
]


static func signs(style: Dictionary) -> PackedStringArray:
	## The traits his fights point to, most telling first. Example: ["leg_locker"]
	var out: PackedStringArray = []
	if not style.has("attack"):
		return out
	var read: Dictionary = {
		"arm": style["attack"][0], "choke": style["attack"][1], "leg": style["attack"][2],
		"back": style["back"], "finish": style["finish"], "kept": 100 - int(style["subbed"]),
	}
	for sign: Array in TRAIT_SIGNS:
		if int(read[sign[1]]) >= int(sign[2]):
			out.append(str(sign[0]))
	return out


static func scouting(style: Dictionary, build_id: String = "") -> String:
	## What the fight day screen says of him: his three strongest tendencies, and with a
	## style his submissions: "LIKES: LEG LOCKS, GUARD PULL, ENTRIES\nHEEL HOOK · 62% FINISHES".
	var likes: PackedStringArray = []
	for tag: String in Tendencies.top(Tendencies.of(build_id, style)):
		likes.append(LocalText.label(RouteTags.title(tag)))
	var out: String = LocalText.message("LIKES: %s") % ", ".join(likes)
	if not style.has("signature"):
		return out
	var names: PackedStringArray = []
	for technique: String in style["signature"]:
		names.append(LocalText.label(technique.to_upper()))
	return out + "\n" + LocalText.message("%s · %d%% FINISHES") % [", ".join(names), int(style["finish"])]
