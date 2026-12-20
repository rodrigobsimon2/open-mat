class_name Tendencies
extends RefCounted
## What one athlete tends to do, 0..100 per action, 50 = no lean (operator 19/12/2026:
## "vamos montar nosso proprio algoritmo de tendências para o estilo de jogo e tomada de
## decisões da CPU"). The shape is NBA 2K's (one 0..100 field per action,
## analysis/nba2k_hq/README.md); how the numbers are found is Open Mat's own: the ready
## build he is closest to gives the base, and his fights one by one move it
## (tools/roster_scrape, style.rs `tendencies`), as far as there are fights to trust.
## One per RouteTags tag, plus four that are not a move:
##   pace  how often he acts          hold  how much he holds a position from underneath
##   risk  hunts with the score his   lead  sits on a lead late in the bout
## Every number is calibration.
## Example: Tendencies.of("leg_locker", {})["sub_leg"] -> 68

const NEUTRAL: int = 50
const MOVES: PackedStringArray = [
	"grip", "takedown", "guard_pull", "pass", "advance", "back_take", "sweep", "guard_recovery",
	"escape", "sub_arm", "sub_choke", "sub_leg", "sub_chain", "entry", "reset",
]
const MANNERS: PackedStringArray = ["pace", "hold", "risk", "lead"]
## The roulette weight of a move goes from 1/WEIGHT_SPAN at 0 to WEIGHT_SPAN at 100: a
## wrestler pulls guard one time in twenty of a neutral athlete's.
const WEIGHT_SPAN: float = 20.0
## The manners move their rule from half to double.
const LEAN_SPAN: float = 2.0
## Think time: 0.8x at 100 (acts more often), 1.2x at 0.
const PACE_SPAN: float = 0.2
## A move at or above this is always in his repertoire.
const CORE: int = 57
## Share of what was read of an athlete that moves him off his build's tendencies: fully
## believed, the strongest reading takes a move to a little over twice its weight.
const READ_SHARE: float = 0.5
## The ready builds (CafBuild.TEMPLATES): the wrestler shoots, rides and stands up to shoot
## again; the guard player pulls and sweeps; the passer grinds and sits on the lead; the
## leg locker dives on the legs whatever the score.
const TEMPLATES: Dictionary = {
	"wrestler": {
		"grip": 58, "takedown": 68, "guard_pull": 0, "pass": 54, "advance": 55, "back_take": 56, "sweep": 46,
		"guard_recovery": 52, "escape": 59, "sub_arm": 43, "sub_choke": 50, "sub_leg": 23, "sub_chain": 38,
		"entry": 16, "reset": 57, "pace": 78, "hold": 55, "risk": 42, "lead": 60,
	},
	"judoka": {
		"grip": 58, "takedown": 66, "guard_pull": 23, "pass": 52, "advance": 53, "back_take": 62, "sweep": 48,
		"guard_recovery": 50, "escape": 54, "sub_arm": 58, "sub_choke": 50, "sub_leg": 30, "sub_chain": 46,
		"entry": 35, "reset": 58, "pace": 50, "hold": 50, "risk": 55, "lead": 50,
	},
	"guard_player": {
		"grip": 46, "takedown": 30, "guard_pull": 68, "pass": 46, "advance": 48, "back_take": 53, "sweep": 65,
		"guard_recovery": 62, "escape": 53, "sub_arm": 60, "sub_choke": 60, "sub_leg": 38, "sub_chain": 62,
		"entry": 41, "reset": 12, "pace": 38, "hold": 55, "risk": 60, "lead": 45,
	},
	"pressure_passer": {
		"grip": 50, "takedown": 57, "guard_pull": 17, "pass": 66, "advance": 62, "back_take": 53, "sweep": 46,
		"guard_recovery": 48, "escape": 54, "sub_arm": 58, "sub_choke": 58, "sub_leg": 23, "sub_chain": 44,
		"entry": 12, "reset": 30, "pace": 37, "hold": 60, "risk": 40, "lead": 65,
	},
	"leg_locker": {
		"grip": 46, "takedown": 35, "guard_pull": 66, "pass": 44, "advance": 46, "back_take": 46, "sweep": 53,
		"guard_recovery": 57, "escape": 53, "sub_arm": 46, "sub_choke": 46, "sub_leg": 68, "sub_chain": 62,
		"entry": 65, "reset": 35, "pace": 50, "hold": 45, "risk": 70, "lead": 35,
	},
}

static func keys() -> PackedStringArray:
	return MOVES + MANNERS


static func of(build_id: String, style: Dictionary) -> Dictionary:
	## His tendencies: the ready build's, moved by what was read of him. `style` is the
	## roster's: {"tendencies": {key: 0..100, 50 = like anyone}, "trust": 0..100}.
	## Example: Tendencies.of("wrestler", {"tendencies": {"sub_leg": 90}, "trust": 50})["sub_leg"] -> 33
	var base: Dictionary = TEMPLATES.get(build_id, {})
	var read: Dictionary = style.get("tendencies", {})
	var trust: float = clampf(float(style.get("trust", 0)) / 100.0, 0.0, 1.0)
	var out: Dictionary = {}
	for key: String in keys():
		var value: float = float(base.get(key, NEUTRAL))
		value += (float(read.get(key, NEUTRAL)) - NEUTRAL) * trust * READ_SHARE
		out[key] = clampi(roundi(value), 0, 100)
	return out


static func drawn(rng: RandomNumberGenerator) -> Dictionary:
	## The style of someone no page tells about (a rookie of the circuit): every tendency
	## 40 to 60, so two athletes of one build do not fight alike.
	var read: Dictionary = {}
	for key: String in keys():
		read[key] = rng.randi_range(40, 60)
	return {"tendencies": read, "trust": 100}


static func weight(value: float) -> float:
	## Roulette multiplier of a move. Example: weight(50) -> 1.0, weight(100) -> 20.0
	return pow(WEIGHT_SPAN, (value - NEUTRAL) / 50.0)


static func lean(value: float) -> float:
	## Multiplier of a manner's rule. Example: lean(100) -> 2.0, lean(0) -> 0.5
	return pow(LEAN_SPAN, (value - NEUTRAL) / 50.0)


static func pace(value: float) -> float:
	## Think-time multiplier. Example: pace(88) -> 0.85
	return 1.0 - (value - NEUTRAL) / 50.0 * PACE_SPAN


static func top(tendencies: Dictionary, count: int = 3) -> PackedStringArray:
	## His strongest moves, for the scouting line. Example: ["sub_leg", "entry", "guard_pull"]
	var ranked: Array = []
	for key: String in MOVES:
		ranked.append([int(tendencies.get(key, NEUTRAL)), key])
	ranked.sort_custom(func(a: Array, b: Array) -> bool: return a[0] > b[0] or (a[0] == b[0] and a[1] < b[1]))
	var out: PackedStringArray = []
	for row: Array in ranked.slice(0, count):
		out.append(str(row[1]))
	return out
