class_name OriginalRoutes
extends RefCounted
## Routes recovered from the original command tables (AGENTS.md),
## measured by tools/measure_original_routes.gd. Curated routes keep priority;
## ControlScheme reads these routes when assigning the Amateur inputs.
## Example: OriginalRoutes.merge(curated, "GROUND_SIDECTRL", "A").has("cmd1001")

const ROUTES_PATH: String = "res://assets/original_routes.json"
## Original controller table 0x821504e8: RS direction k (0 = up, clockwise).
const DIRECTION_COMMANDS: Array[int] = [1001, 1005, 1004, 1006, 1002, 1008, 1003, 1007]
const ARROWS: Dictionary = {1: "↑", 5: "↗", 4: "→", 6: "↘", 2: "↓", 8: "↙", 3: "←", 7: "↖"}
const SUB_SLOTS: Array[String] = ["sub", "sub_alt", "sub_third", "sub_fourth", "sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth"]  # = ControlScheme.SUB_SLOTS
## The hold's defender winning the chase (0x82e32af8: L?031/030/032/070/072),
## not a button: ArenaActions plays it instead of the attacker's release.
const COUNTER_SLOT: String = "counter"
## Routes whose end pose misses every destination idle we ship would snap; they
## stay listed in AGENTS.md until idle variants exist.
## Up to 0.30 m the standard 16-frame blend hides the seam; beyond it, up to
## MAX_START_ERROR_M, the blend lengthens with the error (blend_sec, operator
## 05/12/2026: "pode implementar todas" — clinch takedowns 0.30-0.44 m, leg
## locks, back armbars). Stand-ups end in NEUTRAL, whose footwork settles any
## distance, so they get the same allowance at the end.
const SMOOTH_ERROR_M: float = 0.30
const MAX_END_ERROR_M: float = 0.30
const MAX_START_ERROR_M: float = 0.50
const MAX_STANDING_END_ERROR_M: float = 0.50
## Positions taken out of the game: nothing attacks or advances from the
## crucifix (operator 03/12/2026: "podemos tirar do game já que não tem como
## evoluir de lá"), so no route leads there any more.
const REMOVED_STATES: PackedStringArray = ["GROUND_CRUCIFIX"]
## Readable names of the positions the original routes lead to.
const TITLES: Dictionary = {
	"GROUND_MOUNTCLINCH": "Low Mount (Chest to Chest)",
	"GROUND_SALLAVERYCLINCH": "S-Mount (Elbow Trapped)",
	"GROUND_BACKMOUNTFACEUP": "Back Control, Face Up",
	"GROUND_BACKMOUNTFACEUPBODYTRIANGLE": "Back Control with Body Triangle",
	"GROUND_SPRAWLNORMAL": "Front Headlock",
	"GROUND_BACKSIDECTRL": "Top of the Turtle",
	"GROUND_SIDECTRL": "Side Control",
	"GROUND_NORTHSOUTHNORMAL": "North-South",
	"GROUND_HALFGUARDCLINCH": "Half Guard, Head Controlled",
	"GROUND_OPENGUARDCLINCH": "Closed Guard",
	"GROUND_BUTTERFLYGUARDCLINCH": "Butterfly Guard",
	"GROUND_RUBBERGUARDCLINCH": "Rubber Guard",
	"CLINCH_MUE": "Double Collar Tie",
	"CLINCH_OVERUNDER": "Over-Under",
	"CLINCH_D_UNDER": "Double Underhooks",
	"CLINCH_L_SCT": "Single Collar Tie",
	"CLINCH_BACK": "Behind the Opponent, Standing",
	"GROUND_OPENGUARD": "Open Guard",
	"GROUND_HALFGUARD": "Half Guard",
	"GROUND_SPIDERGUARD": "Spider Guard",
	"GROUND_RIVASPIDERGUARD": "Spider and De La Riva",
	"GROUND_DEEPHALFGUARD": "Deep Half Guard",
	"GROUND_BACKMOUNTNORMAL": "Back Control",
	"GROUND_MOUNT": "Full Mount",
	"SUBMIT_LINEAR_KIMURA_FROM_HALF_GUALD_B": "Kimura from Half Guard",
	"SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD": "Rear Naked Choke",
	"SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE": "Arm-Trap Rear Naked Choke",
	"SUBMIT_LINEAR_PIGGYBACKCHOKE": "Standing Rear Naked Choke",
	"SUBMIT_LINEAR_GUILLOTINECHOKE": "Guillotine",
	"SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE": "Arm-In Guillotine",
	"SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A": "Americana",
	"SUBMIT_LINEAR_AMERICANA_FROM_HALFGUARD_A": "Americana",
	"SUBMIT_LINEAR_GOGOPLATA_FROM_B": "Gogoplata",
	"SUBMIT_RNC": "Rear Naked Choke",
	"SUBMIT_GUILLOTINE_SPRAWL": "Guillotine",
	"SUBMIT_CHOKENORTHSOUTH": "North-South Choke",
	"SUBMIT_ARMBAR_GUARD": "Armbar",
	"SUBMIT_ARMBAR_MOUNT": "Armbar",
	"SUBMIT_KATAGATAME_MOUNT": "Arm Triangle",
	"SUBMIT_KIMURA_SIDE": "Kimura",
	"SUBMIT_KIMURA_HALF": "Kimura from Half Guard",
	"SUBMIT_KIMURA_GUARD": "Kimura",
	"SUBMIT_OMOPLATA": "Omoplata",
	"SUBMIT_TRIANGLE_GUARD": "Triangle",
	"SUBMIT_KNEEBAR": "Kneebar",
	"SUBMIT_INVERTED_TRIANGLE_SIDE": "Inverted Triangle",
	"SUBMIT_GI_COLLARCHOKE_GUARD": "Collar Choke",
	"SUBMIT_GI_COLLARCHOKE_HALF": "Collar Choke",
	"SUBMIT_GI_COLLARCHOKE_SIDE": "Collar Choke",
	"SUBMIT_GI_COLLARCHOKE_MOUNT": "Collar Choke",
	"SUBMIT_GI_COLLARCHOKE_BACK": "Collar Choke",
	"SUBMIT_GI_EZEKIELCHOKE_GUARD": "Ezekiel Choke",
	"SUBMIT_GI_EZEKIELCHOKE_HALF": "Ezekiel Choke",
	"SUBMIT_GI_EZEKIELCHOKE_SIDE": "Ezekiel Choke",
	"SUBMIT_GI_EZEKIELCHOKE_MOUNT": "Ezekiel Choke",
	"SUBMIT_GI_WRISTLOCK_GUARD": "Wrist Lock",
	"SUBMIT_GI_WRISTLOCK_HALF": "Wrist Lock",
	"SUBMIT_GI_WRISTLOCK_MOUNT": "Wrist Lock",
	"SUBMIT_GI_INVERTED_ARMLOCK_GUARD": "Inverted Armlock",
	"SUBMIT_GI_BASEBALLCHOKE_HALF": "Baseball Choke",
	"SUBMIT_GI_BASEBALLCHOKE_BOTTOM": "Baseball Choke",
	"SUBMIT_GI_BANANASPLIT_HALF": "Banana Split",
	"SUBMIT_GI_ELECTRICCHAIR_DEEPHALF": "Electric Chair",
	"SUBMIT_GI_CLOCKCHOKE_TURTLE": "Clock Choke",
	"SUBMIT_GI_CRUCIFIXCHOKE_TURTLE": "Crucifix Choke",
	"SUBMIT_GI_TRIANGLE_MOUNT": "Mounted Triangle",
	"SUBMIT_GI_BOWANDARROWCHOKE_BACK": "Bow and Arrow Choke",
	"SUBMIT_GI_TRIANGLE_BACK": "Triangle from the Back",
	"SUBMIT_HEELHOOK": "Heel Hook",
	"SUBMIT_INSIDE_HEELHOOK": "Inside Heel Hook",
	"SUBMIT_ACHILLES": "Achilles Lock",
	"SUBMIT_TOEHOLD": "Toe Hold",
	"SUBMIT_LINEAR_DARCECHORKE": "D'Arce Choke",
	"SUBMIT_LINEAR_GOGOPLATA_FROM_A": "Gogoplata from Mount",
	"SUBMIT_LINEAR_PERUVIANNECKTIE": "Peruvian Necktie",
}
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


static func merge(curated: Dictionary, state: String, role: String, ruleset: String = "") -> Dictionary:
	## Curated table plus original routes for Blue's role; curated slots keep
	## their names, and ControlScheme places the original commands first. In the gi, the
	## submissions go where GiSubmissions wants them.
	var in_gi: bool = BoutRules.is_gi(ruleset)
	var spare: Array[Dictionary] = []
	var merged: Dictionary = curated.duplicate()
	for slot: String in curated:
		if IbjjfScoring.prohibited(ruleset, curated[slot]):
			merged.erase(slot)
	var free_subs: Array[String] = SUB_SLOTS.filter(func(s: String) -> bool: return not merged.has(s))
	for route: Dictionary in data().get("routes", []) + UfcGround.routes(in_gi):
		if route["state"] != state or route["role"] != role or not playable(route):
			continue
		if IbjjfScoring.prohibited(ruleset, route):
			continue
		var answers: bool = str(route["clip"]).ends_with("_01") and str(route["kind"]) != "R"
		if str(route["kind"]) == "D" or answers:
			continue  # Defender responses are played by the contest or TransitionDefense.
		if str(route["next"]) in REMOVED_STATES:
			continue
		if _repeats_hold(route, merged):
			continue
		var same_clip: String = _curated_slot_playing(route, curated)
		if same_clip != "":
			_tag_original_command(merged, same_clip, route)
			continue
		var slot: String = _slot_for(route, merged, free_subs)
		if slot != "":
			merged[slot] = to_entry(route, in_gi)
		elif in_gi and str(route["next"]).begins_with("SUBMIT_"):
			spare.append(to_entry(route, in_gi))
	if in_gi:
		GiSubmissions.arrange(merged, spare, state, role)
		_make_room(merged, state)
		GiNames.rename(merged)
	return merged


static func _make_room(merged: Dictionary, state: String) -> void:
	## The closed guard of the gi has more moves than the stick has flicks: one that only differs from
	## another by the side it ends on gives its place up.
	for binding: ControlScheme.Binding in ControlScheme.layout(merged, state):
		if binding.input != "":
			continue
		var twins: Array = merged.keys().filter(func(slot: String) -> bool: return _has_twin(merged, slot))
		if not twins.is_empty():
			merged.erase(twins.back())


static func _has_twin(merged: Dictionary, slot: String) -> bool:
	## An original's move with an earlier one from the same place to the same place.
	if not slot.begins_with("cmd") or UfcGround.is_own(str(merged[slot]["clip"])):
		return false
	return merged.keys().any(func(other: String) -> bool:
		return other != slot and merged[other]["next"] == merged[slot]["next"] and merged[other].get("then", "A") == merged[slot].get("then", "A"))


static func counter(state: String, role: String, ruleset: String = "") -> Dictionary:
	## Defender's winning escape of a hold for the defender's idle track, the
	## original's preferred one first (lowest cmd); {} = only the release.
	## Example: counter("SUBMIT_ARMBAR_GUARD", "B").next -> "GROUND_SIDECTRL"
	var best: Dictionary = {}
	for route: Dictionary in data().get("routes", []) + UfcGround.routes(BoutRules.is_gi(ruleset)):
		if route["state"] != state or route["role"] != role or str(route["kind"]) != "D":
			continue
		if IbjjfScoring.prohibited(ruleset, route):
			continue
		if playable(route) and (best.is_empty() or int(route["cmd"]) < int(best["cmd"])):
			best = route
	return {} if best.is_empty() else to_entry(best)


static func _curated_slot_playing(route: Dictionary, curated: Dictionary) -> String:
	## Curated slot that already plays this original clip (10601 is the
	## curated reap), "" when none does.
	for slot: String in curated:
		if str((curated[slot] as Dictionary).get("clip", "")) == str(route["clip"]):
			return slot
	return ""


static func _tag_original_command(merged: Dictionary, slot: String, route: Dictionary) -> void:
	## The curated twin of an original stick route answers on the original's
	## command (ControlScheme.original_spot), not on a leftover direction.
	var entry: Dictionary = merged[slot]
	if entry.has("original_cmd") or not str(route["kind"]) in ["T", "U", "V"]:
		return
	entry = entry.duplicate()
	entry["original_cmd"] = int(route["cmd"])
	merged[slot] = entry


static func _repeats_hold(route: Dictionary, merged: Dictionary) -> bool:
	## A submission into a hold some L1 + face already locks keeps that face
	## free for a hold the position does not have yet (only four faces).
	if str(route["kind"]) != "S":
		return false
	for slot: String in SUB_SLOTS:
		if merged.has(slot) and str((merged[slot] as Dictionary).get("next", "")) == str(route["next"]):
			return true
	return false


static func playable(route: Dictionary) -> bool:
	## Mirrored ends are fine since MirrorBaker; unmatched end poses snap, and a
	## clip that does not start in the state's pose (e.g. DB25x from standing
	## starts with a fighter already down) is not that state's move.
	if route.has("playable"):
		return bool(route["playable"])  # UfcGround: judged where it was measured
	var end_limit: float = MAX_STANDING_END_ERROR_M if str(route["next"]) == "NEUTRAL" else MAX_END_ERROR_M
	return float(route["end_error_m"]) <= end_limit and float(route.get("start_error_m", 0.0)) <= MAX_START_ERROR_M


static func blend_sec(error_m: float) -> float:
	## Blend into or out of a clip: 16 frames up to 0.30 m, longer in proportion
	## beyond. blend_sec(0.45) -> 0.4 (24 frames)
	return GrapplingArena.TRANSITION_BLEND_SEC * maxf(1.0, error_m / SMOOTH_ERROR_M)


static func _slot_for(route: Dictionary, merged: Dictionary, free_subs: Array[String]) -> String:
	var kind: String = str(route["kind"])
	if kind in ["T", "U", "V"] and stands_up(route) and not merged.has("escape"):
		return "escape"  # ○ = leave (ControlScheme): getting up off the mat
	if kind in ["T", "U", "V"] or (kind == "S" and not str(route["next"]).begins_with("SUBMIT_")):
		var slot: String = "cmd%d" % int(route["cmd"])
		return "" if merged.has(slot) else slot
	if kind in ["E", "R"]:
		return "" if merged.has("escape") else "escape"
	return free_subs.pop_front() if not free_subs.is_empty() else ""


static func stands_up(route: Dictionary) -> bool:
	## HA224 / HG226 / HJ226: the fighter underneath gets up to standing.
	return str(route["state"]).begins_with("GROUND_") and str(route["next"]) == "NEUTRAL"


static func to_entry(route: Dictionary, in_gi: bool = false) -> Dictionary:
	return {
		"clip": route["clip"], "next": route["next"], "blue": route["blue"], "then": route["then"],
		"clip_side": int(route.get("clip_side", 1)), "side_rel": int(route["side"]), "label": label(route, in_gi), "role": route["role"],
		"original_cmd": int(route["cmd"]),
		"blend_sec": blend_sec(float(route.get("start_error_m", 0.0))),
		"settle_sec": blend_sec(float(route.get("end_error_m", 0.0))),
	}


static func label(route: Dictionary, in_gi: bool = false) -> String:
	## What the move gives: a hold by name, a reversal ("Reverse -> Side Control,
	## on Top"), a guard pass ("Pass the Guard -> Side Control") or the position reached, in the
	## player's language.
	var next: String = str(route["next"])
	if next.begins_with("SUBMIT_"):
		return title(next)
	var named: String = LocalText.message(GiNames.title(next) if in_gi else title(next))
	return LocalText.message(_sentence(route)) % named


static func _sentence(route: Dictionary) -> String:
	var next: String = str(route["next"])
	if str(route["role"]) == "B" and str(route["then"]) == "A":
		return "Reverse -> %s, on Top"
	if str(route["then"]) == "B":
		return "-> %s, Underneath"
	if IbjjfScoring.is_guard(str(route["state"])) and next.begins_with("GROUND_") and not IbjjfScoring.is_guard(next):
		return "Pass the Guard -> %s"  # top fighter clears the legs
	return "-> %s"


static func idle(state: String) -> String:
	var own: Dictionary = data().get("states", {}).get(state, {})
	return str(own.get("idle", UfcGround.state_clip(state, "idle")))


static func finish(state: String) -> String:
	var own: Dictionary = data().get("states", {}).get(state, {})
	return str(own.get("finish", UfcGround.state_clip(state, "finish")))


static func title(state: String) -> String:
	## "GROUND_MOUNTCLINCH" -> "Mountclinch"; curated titles are preferred by callers.
	if TITLES.has(state):
		return str(TITLES[state])
	var words: PackedStringArray = state.trim_prefix("GROUND_").trim_prefix("SUBMIT_LINEAR_").trim_prefix("CLINCH_").split("_")
	return " ".join(Array(words).map(func(w: String) -> String: return w.capitalize()))


static func button(command: int) -> String:
	## 1015 -> "L1 + RS ↗".
	var mods: Dictionary = {0: "RS", 10: "L1 + RS", 20: "L2 + RS", 30: "R1 + RS", 50: "L1 + L2 + RS"}
	return "%s %s" % [mods.get((command - 1000) / 10 * 10, "RS"), ARROWS.get((command - 1000) % 10, "")]
