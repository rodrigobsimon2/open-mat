class_name BejjMoves
extends RefCounted
## Techniques of BeJJ that need no grip on cloth, as moves of the game (operator 28/12/2026, picking
## from the film: "ENTRA NO JOGO: 18, 81, 84, ..."). They are the player's: BoutSim keeps the moves it
## had ("não mude carreiras que já estão funcionais"), and the CPU meets them in the places these moves
## lead to, the De La Riva, the deep half guard and three holds, and has the ones that open the guard on
## its feet (RIVAL_CLIPS). MoveCatalog says which command
## does each and what it costs. Table in tools/bejj_table.gd, fits by tools/measure_bejj_motion.gd.
## Example: BejjMoves.routes("GROUND_OPENGUARDCLINCH", "B")[0]["next"] -> "GROUND_MOUNT"

const DATA_PATH: String = "res://assets/bejj_moves.json"
const PREFIX: String = "BJ_"
const DEEP_HALF: String = "GROUND_DEEPHALFGUARD"
const DE_LA_RIVA: String = "GROUND_DELARIVAGUARD"
const SPRAWL: String = "BJ_24"
## Techniques that take the other down: whoever sees them coming sprawls (TransitionDefense).
const TAKEDOWNS: PackedStringArray = ["BJ_1", "BJ_2", "BJ_8", "BJ_9", "BJ_10", "BJ_11", "BJ_13"]
## Least and greatest distance of the shots, metres: where the clip has them when it starts to where
## they already touch. The pulls use the reach of a grip. Calibration.
const RANGES: Dictionary = {"BJ_1": [0.95, 1.8], "BJ_2": [1.0, 1.8]}
## BeJJ has no clip of a technique blocked or turned around: the game's own answer to a move that
## starts from the same position is played instead.
const ANSWERED_AS: Dictionary = {
	"BJ_61": "HB226_00",
	"BJ_79": "HB226_00",
	"BJ_65": "HB226_00",
	"BJ_66": "HB226_00",
	"BJ_78": "HB202_00",
	"BJ_77_UP": "HA202_00",
	"BJ_95": "HD224_00",
	"BJ_111": "HD224_00"
}
## What the CPU also does from positions the game had: on top it stands up and opens the guard on its
## feet, or nobody could sweep it from the De La Riva.
const RIVAL_CLIPS: PackedStringArray = ["BJ_78", "BJ_77_UP"]
static var _data: Dictionary = {}


static func data() -> Dictionary:
	if _data.is_empty() and FileAccess.file_exists(DATA_PATH):
		_data = JSON.parse_string(FileAccess.get_file_as_string(DATA_PATH)) as Dictionary
	return _data


static func is_own(clip: String) -> bool:
	## Example: BejjMoves.is_own("BJ_61") -> true
	return clip.begins_with(PREFIX)


static func has_place(state: String) -> bool:
	## A position or hold the game did not have. Example: has_place("GROUND_DEEPHALFGUARD") -> true
	return (data().get("states", {}) as Dictionary).has(state)


static func routes(state: String, role: String) -> Array:
	## The player's moves from a position the game already had, in the format of OriginalRoutes.
	return data().get("routes", []).filter(
		func(route: Dictionary) -> bool:
			return route["state"] == state and route["role"] == role and not has_place(state)
	)


static func with_rival_moves(
	table: Dictionary, state: String, role: String, event: String = ""
) -> Dictionary:
	## A position's table as the CPU has it. with_rival_moves(table, "GROUND_OPENGUARD", "A")
	for route: Dictionary in routes(state, role):
		if str(route["clip"]) in RIVAL_CLIPS and not IbjjfScoring.prohibited(event, route):
			table[slot_of(route)] = entry_of(route)
	return table


static func shared_routes() -> Array:
	## The moves in the places only these clips lead to: there both fighters use them.
	return data().get("routes", []).filter(
		func(route: Dictionary) -> bool: return has_place(str(route["state"]))
	)


static func takes_for(state: String, role: String, clip: String) -> Array:
	## The clips measured in place of the route's own.
	return data().get("takes", {}).get(TransitionDefense.key(state, role, clip), [])


static func state_clip(state: String, field: String) -> String:
	return str((data().get("states", {}).get(state, {}) as Dictionary).get(field, ""))


static func like(state: String) -> String:
	## The position of the game whose cameras and names fit a new one, itself elsewhere.
	## Example: BejjMoves.like("GROUND_DEEPHALFGUARD") -> "GROUND_HALFGUARD"
	var known: String = state_clip(state, "like")
	return state if known == "" else known


static func slot_of(route: Dictionary) -> String:
	## Name of the route in a position's table. A submission's starts with "sub" (ArenaActions).
	return ("sub_%d" if str(route["next"]).begins_with("SUBMIT_") else "cmd%d") % int(route["cmd"])


static func entry_of(route: Dictionary) -> Dictionary:
	var entry: Dictionary = OriginalRoutes.to_entry(route)
	var clip: String = str(route["clip"])
	if RANGES.has(clip):
		entry.merge({"min_range_m": RANGES[clip][0], "max_range_m": RANGES[clip][1]})
	if ANSWERED_AS.has(clip):
		entry["answered_as"] = ANSWERED_AS[clip]
	return entry
