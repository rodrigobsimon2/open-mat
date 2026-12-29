class_name ControlScheme
extends RefCounted
## Reads the commands of a position for the input, the Moves list and the lessons. Which command does
## what is MoveTable's; which animation answers it, MoveLoadout's. Both arrive here in the routes:
## the one that answers a command carries it in "input" ("L1 + RS ↑").

const MOVE: String = "move"
const TAKEDOWN: String = "takedown"
const SUBMISSION: String = "submission"
const RELEASE: String = "release"
const GRIP: String = "grip"
const SUB_SLOTS: PackedStringArray = [
	"sub", "sub_alt", "sub_third", "sub_fourth",
	"sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth",
]
const SLOT_ORDER: PackedStringArray = ["pull", "minor", "major", "takedown", "r1", "trip"]
const RELEASE_INPUTS: PackedStringArray = ["○", "L3 / ○"]


class Binding:
	## One input of the current position.
	var group: String
	var input: String
	var slot: String
	var label: String

	func _init(kind: String, keys: String, route_slot: String, text: String) -> void:
		group = kind
		input = keys
		slot = route_slot
		label = text


static func upright(state: String) -> bool:
	return state == "NEUTRAL" or state.begins_with("CLINCH_")


static func group_of(state: String, slot: String, route: Dictionary) -> String:
	## What kind of action a route is, from where it starts and where it ends.
	if slot == "escape":
		return RELEASE
	var next: String = str(route.get("next", ""))
	if next.begins_with("SUBMIT_"):
		return SUBMISSION
	if state == "NEUTRAL" and upright(next):
		return GRIP
	var lands_on_top: bool = next.begins_with("GROUND_") and str(route.get("then", "A")) != "B"
	return TAKEDOWN if upright(state) and lands_on_top else MOVE


static func ordered_slots(routes: Dictionary) -> PackedStringArray:
	## The named routes first, then the original's by command number.
	var out: PackedStringArray = PackedStringArray()
	for slot: String in SLOT_ORDER + SUB_SLOTS:
		if routes.has(slot):
			out.append(slot)
	var rest: Array = routes.keys().filter(func(slot: String) -> bool: return slot not in out)
	rest.sort()
	out.append_array(PackedStringArray(rest))
	return out


static func layout(routes: Dictionary, state: String) -> Array[Binding]:
	## Every command of the position, in the order of the pad (MoveTable.ORDER), the way out last.
	var out: Array[Binding] = []
	for input: String in MoveTable.ORDER:
		var slot: String = slot_on(routes, input)
		if slot != "":
			out.append(Binding.new(group_of(state, slot, routes[slot]), input, slot, str(routes[slot].get("label", slot))))
	if routes.has("escape"):
		var keys: String = RELEASE_INPUTS[int(can_stand_up(routes, state))]
		out.append(Binding.new(RELEASE, keys, "escape", str(routes["escape"].get("label", "escape"))))
	return out


static func slot_on(routes: Dictionary, input: String) -> String:
	## The route that answers a command, "" for none. slot_on(routes, "L1 + R3") -> "sub_alt"
	for slot: String in routes:
		if str(routes[slot].get("input", "")) == input:
			return slot
	return ""


static func end_side(route: Dictionary) -> int:
	## Side the move ends on relative to the start: curated "side", original
	## "side_rel" (the same field GrapplingArena multiplies TurtleSide by).
	return int(route.get("side", route.get("side_rel", 1)))


static func can_stand_up(routes: Dictionary, state: String) -> bool:
	var release: Dictionary = routes.get("escape", {})
	return state.begins_with("GROUND_") and release.get("next") == "NEUTRAL"


static func layer(l1: bool, l2: bool, r1: bool) -> String:
	## What is held with the gesture. Only one counts: R1, then L2, then L1.
	## Example: layer(true, false, false) + "R3" -> "L1 + R3"
	if r1:
		return MoveTable.SPECIAL_LAYER
	return "L2 + " if l2 else ("L1 + " if l1 else "")


static func glyph(routes: Dictionary, state: String, slot: String) -> String:
	## Input that performs `slot` in this position ("" = not reachable). A route that goes to the
	## same place as the one on a command answers with that command.
	var route: Dictionary = routes.get(slot, {})
	if route.is_empty() or slot == "escape":
		return "" if route.is_empty() else RELEASE_INPUTS[int(can_stand_up(routes, state))]
	if route.has("input"):
		return str(route["input"])
	for entry: Binding in layout(routes, state):
		var other: Dictionary = routes[entry.slot]
		var same: bool = other.get("next") == route.get("next") and other.get("then", "A") == route.get("then", "A")
		if same and entry.group == group_of(state, slot, route) and entry.group != SUBMISSION:
			return entry.input
	return ""
