class_name OriginalRoutes
extends RefCounted
## Routes recovered from the original command tables (docs/comandos_originais.md),
## measured by tools/measure_original_routes.gd. Curated routes keep priority;
## these fill RS directions ("cmd1001"…), free face buttons and L3.
## Example: OriginalRoutes.merge(curated, "GROUND_SIDECTRL", "A").has("cmd1001")

const ROUTES_PATH: String = "res://assets/original_routes.json"
## Original controller table 0x821504e8: RS direction k (0 = up, clockwise).
const DIRECTION_COMMANDS: Array[int] = [1001, 1005, 1004, 1006, 1002, 1008, 1003, 1007]
const ARROWS: Dictionary = {1: "↑", 5: "↗", 4: "→", 6: "↘", 2: "↓", 8: "↙", 3: "←", 7: "↖"}
const SUB_SLOTS: Array[String] = ["sub", "sub_alt", "sub_third", "sub_fourth"]
## Routes whose end pose misses every destination idle we ship would snap; they
## stay listed in docs/comandos_originais.md until idle variants exist.
const MAX_END_ERROR_M: float = 0.30
const MAX_START_ERROR_M: float = 0.30
static var _data: Dictionary = {}


static func data() -> Dictionary:
	if _data.is_empty():
		_data = JSON.parse_string(FileAccess.get_file_as_string(ROUTES_PATH)) as Dictionary
	return _data


static func flick_command(stick: Vector2, l1: bool, l2: bool, r1: bool) -> int:
	## 8-way like 0x82bc3fb0: angle from up, clockwise; modifiers as table +10/+20/+30/+50.
	if stick.length() < 0.35:
		return -1
	var angle: float = fposmod(atan2(stick.x, -stick.y) + PI / 8.0, TAU)
	var command: int = DIRECTION_COMMANDS[int(angle / (TAU / 8.0)) % 8]
	return command + (50 if l1 and l2 else 20 if l2 else 10 if l1 else 30 if r1 else 0)


static func merge(curated: Dictionary, state: String, role: String) -> Dictionary:
	## Curated table plus original routes for Blue's role; curated slots win.
	var merged: Dictionary = curated.duplicate()
	var free_subs: Array[String] = SUB_SLOTS.filter(func(s: String) -> bool: return not curated.has(s))
	for route: Dictionary in data().get("routes", []):
		if route["state"] != state or route["role"] != role or not playable(route):
			continue
		var slot: String = _slot_for(route, merged, free_subs)
		if slot != "":
			merged[slot] = to_entry(route)
	return merged


static func playable(route: Dictionary) -> bool:
	## Mirrored ends are fine since MirrorBaker; unmatched end poses snap, and a
	## clip that does not start in the state's pose (e.g. DB25x from standing
	## starts with a fighter already down) is not that state's move.
	return float(route["end_error_m"]) <= MAX_END_ERROR_M and float(route.get("start_error_m", 0.0)) <= MAX_START_ERROR_M


static func _slot_for(route: Dictionary, merged: Dictionary, free_subs: Array[String]) -> String:
	var kind: String = str(route["kind"])
	if kind in ["T", "U", "V"]:
		var slot: String = "cmd%d" % int(route["cmd"])
		return "" if merged.has(slot) else slot
	if kind in ["E", "R"]:
		return "" if merged.has("escape") else "escape"
	return free_subs.pop_front() if not free_subs.is_empty() else ""


static func to_entry(route: Dictionary) -> Dictionary:
	return {
		"clip": route["clip"], "next": route["next"], "blue": route["blue"], "then": route["then"],
		"side_rel": int(route["side"]), "label": "%s (original %s)" % [title(str(route["next"])), route["clip"]],
		"original_cmd": int(route["cmd"]),
	}


static func idle(state: String) -> String:
	return str((data().get("states", {}).get(state, {}) as Dictionary).get("idle", ""))


static func finish(state: String) -> String:
	return str((data().get("states", {}).get(state, {}) as Dictionary).get("finish", ""))


static func title(state: String) -> String:
	## "GROUND_MOUNTCLINCH" -> "Mountclinch"; curated titles are preferred by callers.
	var words: PackedStringArray = state.trim_prefix("GROUND_").trim_prefix("SUBMIT_LINEAR_").trim_prefix("CLINCH_").split("_")
	return " ".join(Array(words).map(func(w: String) -> String: return w.capitalize()))


static func button(command: int) -> String:
	## 1015 -> "L1 + RS ↗".
	var mods: Dictionary = {0: "RS", 10: "L1 + RS", 20: "L2 + RS", 30: "R1 + RS", 50: "L1 + L2 + RS"}
	return "%s %s" % [mods.get((command - 1000) / 10 * 10, "RS"), ARROWS.get((command - 1000) % 10, "")]
