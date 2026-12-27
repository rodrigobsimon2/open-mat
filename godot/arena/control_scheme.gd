class_name ControlScheme
extends RefCounted
## Shared table for Amateur input, the Moves list and PracticeLessons.
## Minor ↑, major ↓, with L1 and L2 opening technique and takedown layers.
## Original command IDs still identify routes in wazatbl and its evidence.

const MOVE: String = "move"
const TAKEDOWN: String = "takedown"
const SUBMISSION: String = "submission"
const RELEASE: String = "release"
const GRIP: String = "grip"
## The eight stick directions, clockwise from up (OriginalRoutes.flick_command).
const ARROWS: PackedStringArray = ["↑", "↗", "→", "↘", "↓", "↙", "←", "↖"]
const UP: int = 0
const RIGHT: int = 2
const DOWN: int = 4
const LEFT: int = 6
## Original direction code (cmd % 10) -> index into ARROWS.
const ORIGINAL_DIRECTIONS: Dictionary = {1: 0, 5: 1, 4: 2, 6: 3, 2: 4, 8: 5, 3: 6, 7: 7}
## Stick layers: what is held with RS. Original offsets +0 / +10 / +20 / +50.
const LAYER_KEYS: PackedStringArray = ["RS", "L1 + RS", "L2 + RS", "L1 + L2 + RS"]
const ORIGINAL_LAYERS: Dictionary = {0: 0, 10: 1, 20: 2, 50: 3}
const LAYER_RS: int = 0
const LAYER_L1: int = 1
const LAYER_L2: int = 2
const SUB_SLOTS: PackedStringArray = [
	"sub", "sub_alt", "sub_third", "sub_fourth",
	"sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth",
]
const GRIPS: Dictionary = {"major": LAYER_RS, "minor": LAYER_L1}
const SLOT_ORDER: PackedStringArray = ["pull", "minor", "major", "takedown", "r1", "trip"]


class Binding:
	## One input of the current position.
	var group: String
	var input: String
	var slot: String
	var label: String
	var layer: int = 0
	var direction: int = -1

	func _init(kind: String, keys: String, route_slot: String, text: String) -> void:
		group = kind
		input = keys
		slot = route_slot
		label = text


static func quantize(stick: Vector2) -> int:
	## Index into ARROWS: eight 45° sectors from up, clockwise, as the
	## original's 0x82bc3fb0 (OriginalRoutes.flick_command).
	## Example: quantize(Vector2.UP) -> 0, quantize(Vector2(0.7, -0.7)) -> 1
	var angle: float = fposmod(atan2(stick.x, -stick.y) + PI / 8.0, TAU)
	return int(angle / (TAU / 8.0)) % 8


static func upright(state: String) -> bool:
	return state == "NEUTRAL" or state.begins_with("CLINCH_")


static func group_of(state: String, slot: String, route: Dictionary) -> String:
	## What kind of action a route is, from where it starts and where it ends.
	if slot == "escape":
		return RELEASE
	if slot in SUB_SLOTS and str(route.get("next", "")).begins_with("SUBMIT_"):
		return SUBMISSION
	if state == "NEUTRAL" and GRIPS.has(slot):
		return GRIP
	var lands_on_top: bool = (
		str(route.get("next", "")).begins_with("GROUND_") and str(route.get("then", "A")) != "B"
	)
	if slot == "takedown" or (upright(state) and slot != "pull" and lands_on_top):
		return TAKEDOWN
	return MOVE


static func ordered_slots(routes: Dictionary) -> PackedStringArray:
	## Keep the two named transitions and the no-gi additions on predictable inputs.
	var out: PackedStringArray = PackedStringArray()
	for slot: String in SLOT_ORDER + SUB_SLOTS:
		if routes.has(slot):
			out.append(slot)
	var rest: Array = routes.keys().filter(func(slot: String) -> bool: return slot not in out)
	rest.sort_custom(func(left: String, right: String) -> bool:
		var left_native: bool = original_spot(routes[left]) >= 0
		var right_native: bool = original_spot(routes[right]) >= 0
		return left_native if left_native != right_native else left < right
	)
	out.append_array(PackedStringArray(rest))
	return out


static func layout(routes: Dictionary, state: String, _side: int = 1) -> Array[Binding]:
	## Routes with the same landing, role and relative side share one input.
	## Mirroring a clip keeps its vertical input on both sides.
	var out: Array[Binding] = []
	var seen: Dictionary = {}
	var submission_count: int = 0
	var moves: Array[Binding] = []
	var takedowns: Array[Binding] = []
	for slot: String in ordered_slots(routes):
		var route: Dictionary = routes[slot]
		var kind: String = group_of(state, slot, route)
		var entry: Binding = Binding.new(kind, "", slot, GiSubmissions.label(route) if route.has("variants") else str(route.get("label", slot)))
		var key: String = "%s|%s|%s|%d" % [kind, route.get("next", ""), route.get("then", "A"), end_side(route)]
		if _goes_nowhere(routes, state, slot, kind):
			continue
		if kind != RELEASE and seen.has(key):
			continue
		seen[key] = true
		match kind:
			RELEASE:
				entry.input = "L3 / ○" if can_stand_up(routes, state) else "○"
			SUBMISSION:
				var index: int = SUB_SLOTS.find(slot)
				if state.begins_with("SUBMIT_") or (submission_count == 0 and state != "NEUTRAL"):
					index = submission_count
				entry.input = submission_input(index)
				submission_count += 1
			GRIP:
				entry.layer = GRIPS[slot]
				entry.direction = UP
				entry.input = "%s ↑" % LAYER_KEYS[entry.layer]
			_:
				(takedowns if kind == TAKEDOWN else moves).append(entry)
				continue
		out.append(entry)
	_place(moves + takedowns, routes, state)
	out.append_array(moves)
	out.append_array(takedowns)
	return out


static func end_side(route: Dictionary) -> int:
	## Side the move ends on relative to the start: curated "side", original
	## "side_rel" (the same field GrapplingArena multiplies TurtleSide by).
	return int(route.get("side", route.get("side_rel", 1)))


static func can_stand_up(routes: Dictionary, state: String) -> bool:
	var release: Dictionary = routes.get("escape", {})
	return state.begins_with("GROUND_") and release.get("next") == "NEUTRAL"


static func submission_input(index: int) -> String:
	var modifiers: String = ["", "L1 + ", "L2 + ", "L1 + L2 + "][index % 4]
	return modifiers + ("RS → + R3" if index >= 4 else "R3")


static func submission_slot(routes: Dictionary, state: String, layer: int, stick_right: bool) -> String:
	var bindings: Array[Binding] = layout(routes, state)
	if stick_right:
		var side_slot: String = _submission_for_input(bindings, submission_input(layer + 4))
		if not side_slot.is_empty():
			return side_slot
	return _submission_for_input(bindings, submission_input(layer))


static func _submission_for_input(bindings: Array[Binding], input: String) -> String:
	for binding: Binding in bindings:
		if binding.group == SUBMISSION and binding.input == input:
			return binding.slot
	return ""


static func _goes_nowhere(routes: Dictionary, state: String, slot: String, kind: String) -> bool:
	## The original's "settle" commands (same position, same role) and moves
	## that only repeat what ○ already does. A sweep that lands on top in the
	## place ○ escapes to underneath (HK225, HQ225, HR222…) is a different move.
	var route: Dictionary = routes[slot]
	var next: String = str(route.get("next", ""))
	if next == state and end_side(route) == 1 and (kind == RELEASE or route.get("role", "?") == route.get("then", "")):
		return true
	var release: Dictionary = routes.get("escape", {})
	var same_role: bool = release.get("then", "A") == route.get("then", "A")
	return kind == MOVE and slot != "escape" and release.get("next", "") == next and next != state and same_role and end_side(route) == end_side(release)


static func original_spot(route: Dictionary) -> int:
	## layer * 8 + direction of a route's original command, -1 when it has none
	## (submission entries, synthetic 11xx catalog commands, R1).
	## Example: original_spot({"original_cmd": 1015}) -> 9 (L1 + RS ↗)
	var command: int = int(route.get("original_cmd", 0)) - 1000
	if command < 0 or not ORIGINAL_LAYERS.has(command / 10 * 10) or not ORIGINAL_DIRECTIONS.has(command % 10):
		return -1
	return int(ORIGINAL_LAYERS[command / 10 * 10]) * 8 + int(ORIGINAL_DIRECTIONS[command % 10])


static func _place(entries: Array[Binding], routes: Dictionary, state: String) -> void:
	var taken: Dictionary[int, bool] = {}
	for entry: Binding in entries:
		var spot: int = _primary_spot(entry)
		if spot >= 0 and not taken.has(spot):
			_bind_stick(entry, spot, taken)
	for entry: Binding in entries:
		if entry.direction >= 0:
			continue
		var layers: Array[int] = []
		layers.assign([LAYER_L2, 3] if entry.group == TAKEDOWN else [0, 1, 2, 3])
		if entry.group == TAKEDOWN and state.begins_with("CLINCH_"):
			# Extra throws from an established grip can use free technique and plain flicks.
			layers.append_array([LAYER_L1, LAYER_RS])
		if state == "NEUTRAL" and entry.group != TAKEDOWN:
			continue
		var original: int = original_spot(routes[entry.slot])
		var direction: int = UP
		if original >= 0:
			var native_layer: int = original / 8
			if native_layer in layers and (entry.group != TAKEDOWN or native_layer >= LAYER_L2):
				layers.erase(native_layer)
				layers.push_front(native_layer)
			direction = DOWN if original % 8 in [3, 4, 5] else UP
		for layer: int in layers:
			var first: int = layer * 8 + direction
			var second: int = layer * 8 + (DOWN if direction == UP else UP)
			if not taken.has(first) or not taken.has(second):
				_bind_stick(entry, second if taken.has(first) else first, taken)
				break


static func _primary_spot(entry: Binding) -> int:
	if entry.group == TAKEDOWN:
		match entry.slot:
			"takedown", "minor": return LAYER_L2 * 8 + UP
			"major", "trip": return LAYER_L2 * 8 + DOWN
		return -1
	match entry.slot:
		"minor": return UP
		"major", "pull": return DOWN
		"r1": return LAYER_L1 * 8 + UP
	return -1


static func _bind_stick(entry: Binding, spot: int, taken: Dictionary[int, bool]) -> void:
	taken[spot] = true
	entry.layer = spot / 8
	entry.direction = spot % 8
	entry.input = "%s %s" % [LAYER_KEYS[entry.layer], ARROWS[entry.direction]]


static func layer_of(l1: bool, l2: bool) -> int:
	## Stick layer from the held shoulder buttons. layer_of(true, true) -> 3
	return (LAYER_L1 if l1 else 0) + (LAYER_L2 if l2 else 0)


static func slot_for(bindings: Array[Binding], layer: int, direction: int) -> String:
	## Route slot of a stick gesture, "" when that direction is empty.
	for entry: Binding in bindings:
		if entry.layer == layer and entry.direction == direction and entry.input != "":
			return entry.slot
	return ""


static func glyph(routes: Dictionary, state: String, slot: String, side: int = 1) -> String:
	## Input that performs `slot` in this position ("" = not reachable). A route
	## that shares its destination with an earlier one answers with that input.
	var route: Dictionary = routes.get(slot, {})
	if route.is_empty():
		return ""
	var kind: String = group_of(state, slot, route)
	for entry: Binding in layout(routes, state, side):
		if entry.slot == slot:
			return entry.input
		var other: Dictionary = routes[entry.slot]
		if other.get("next") != route.get("next") or other.get("then", "A") != route.get("then", "A"):
			continue
		if entry.group == kind and end_side(route) == end_side(other):
			return entry.input
	return ""


static func lines(bindings: Array[Binding]) -> PackedStringArray:
	## "  • [RS ↑] Slide the Knee -> Full Mount", grouped: moves, takedowns,
	## grips, submissions, release.
	var out: PackedStringArray = PackedStringArray()
	for group: String in [GRIP, MOVE, TAKEDOWN, SUBMISSION, RELEASE]:
		for entry: Binding in bindings:
			if entry.group == group and entry.input != "":
				out.append("  • [%s] %s" % [entry.input, LocalText.message(entry.label)])
	return out
