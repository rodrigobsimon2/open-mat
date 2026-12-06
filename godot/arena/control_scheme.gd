class_name ControlScheme
extends RefCounted
## The one place that says which pad input does what in a position (operator
## 03/12/2026: "revise, crie novamente todos os controles, tá tudo muito
## confuso... controles pra todo lado"). The rules, the same everywhere:
##   RS in 8 directions, alone or with L1 / L2 / L1 + L2 -> the position's moves
##   L1 + ✕ △ ○ □ (L1 + L2 + face: second page)        -> submission
##   ○                                                  -> let go / back out
## Standing apart, □ and △ take the two grips and RS alone does nothing. The
## arena's input, the Moves list of the Start menu and the Learn to Play cues
## all read layout(), so a prompt can never name a different move from the
## one the button does.
## Directions and layers are the original's (operator 06/12/2026: "8 ao
## invés de 4", original routes ahead of the curated ones): every original
## route sits on the command its wazatbl row gives (cmd = 1000 + layer +
## direction, controller table 0x821504e8: +10 L1, +20 L2, +50 L1 + L2;
## directions 1 ↑ 5 ↗ 4 → 6 ↘ 2 ↓ 8 ↙ 3 ← 7 ↖). Curated moves take the
## directions the original leaves free, main axes first, on RS for moves and
## L2 + RS for takedowns, spilling to the L1 layer of each when it is full.
## Example: ControlScheme.glyph(arena.routes_for("GROUND_SIDECTRL"), "GROUND_SIDECTRL", "major") -> "RS ↑"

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
## Free directions handed to curated moves: the four axes, then the diagonals.
const FILL_ORDER: Array[int] = [UP, RIGHT, LEFT, DOWN, 1, 7, 3, 5]
const FACES: PackedStringArray = ["✕", "△", "○", "□"]
## L1 + face, then L1 + L2 + face: the second page, only where a position has
## more than four holds (05/12/2026).
const SUB_SLOTS: PackedStringArray = [
	"sub", "sub_alt", "sub_third", "sub_fourth",
	"sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth",
]
## Standing apart: which face button takes which grip.
const GRIPS: Dictionary = {"minor": "□", "major": "△"}
## Curated slots in priority order, after the original routes.
const SLOT_ORDER: PackedStringArray = ["major", "minor", "takedown", "r1"]
## Holds per face page.
const PAGE_SIZE: int = 4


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
	## Routes on a real original command first (by command), then the curated
	## slots in SLOT_ORDER, then the rest by name (catalog routes with a
	## synthetic 11xx command). The first route to a destination keeps the
	## input, so the original wins a shared one.
	var out: PackedStringArray = PackedStringArray()
	var original: Array = routes.keys().filter(
		func(slot: String) -> bool: return slot not in SUB_SLOTS and original_spot(routes[slot]) >= 0
	)
	original.sort()
	out.append_array(PackedStringArray(original))
	for slot: String in SLOT_ORDER + SUB_SLOTS:
		if routes.has(slot) and slot not in out:
			out.append(slot)
	var rest: Array = routes.keys().filter(func(slot: String) -> bool: return slot not in out)
	rest.sort()
	out.append_array(PackedStringArray(rest))
	return out


static func layout(routes: Dictionary, state: String, side: int = 1) -> Array[Binding]:
	## Every input of a position. Two routes to the same place share one input
	## (the original one wins). Original routes keep their own command; on a
	## mirrored position (`side` -1, TurtleSide) the stick mirrors left-right,
	## as the original mirrors its stick commands by side (0x82e98138,
	## 0x82d70ff8; AGENTS.md).
	var out: Array[Binding] = []
	var seen: Dictionary = {}
	var moves: Array[Binding] = []
	var takedowns: Array[Binding] = []
	for slot: String in ordered_slots(routes):
		var route: Dictionary = routes[slot]
		var kind: String = group_of(state, slot, route)
		var entry: Binding = Binding.new(kind, "", slot, str(route.get("label", slot)))
		var key: String = "%s|%s|%s|%d" % [kind, route.get("next", ""), route.get("then", "A"), end_side(route)]
		if _goes_nowhere(routes, state, slot, kind):
			continue
		if kind != RELEASE and seen.has(key):
			continue
		seen[key] = true
		match kind:
			RELEASE:
				entry.input = "○"
			SUBMISSION:
				entry.input = submission_input(SUB_SLOTS.find(slot))
			GRIP:
				entry.input = str(GRIPS[slot])
			_:
				(takedowns if kind == TAKEDOWN else moves).append(entry)
				continue
		out.append(entry)
	_place(moves + takedowns, routes, side)
	_write_inputs(moves + takedowns, state == "NEUTRAL")
	out.append_array(moves)
	out.append_array(takedowns)
	return out


static func end_side(route: Dictionary) -> int:
	## Side the move ends on relative to the start: curated "side", original
	## "side_rel" (the same field GrapplingArena multiplies TurtleSide by).
	return int(route.get("side", route.get("side_rel", 1)))


static func submission_input(index: int) -> String:
	## submission_input(1) -> "L1 + △"; submission_input(5) -> "L1 + L2 + △".
	return ("L1 + " if index < PAGE_SIZE else "L1 + L2 + ") + FACES[index % PAGE_SIZE]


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


static func _place(entries: Array[Binding], routes: Dictionary, side: int) -> void:
	## Gives each entry a layer and a direction: its original command if free,
	## else (curated moves) the guard pull on RS ↓, mirror twins on → and ←,
	## and the first free direction of FILL_ORDER on its home layer, then on
	## that layer with L1 held.
	var taken: Dictionary[int, bool] = {}
	var spots: Dictionary[String, int] = {}
	for entry: Binding in entries:
		var spot: int = original_spot(routes[entry.slot])
		if spot >= 0 and not taken.has(spot):
			spots[entry.slot] = spot
			taken[spot] = true
	for entry: Binding in entries:
		if spots.has(entry.slot):
			continue
		var home: int = LAYER_L2 if entry.group == TAKEDOWN else LAYER_RS
		if entry.slot == "pull" and not taken.has(home * 8 + DOWN):
			spots[entry.slot] = home * 8 + DOWN
			taken[home * 8 + DOWN] = true
			continue
		_place_twins(entry, entries, routes, home, spots, taken)
		if not spots.has(entry.slot):
			_place_free(entry.slot, home, spots, taken)
	for entry: Binding in entries:
		if spots.has(entry.slot):
			entry.layer = spots[entry.slot] / 8
			entry.direction = _facing(spots[entry.slot] % 8, side)


static func _place_free(slot: String, home: int, spots: Dictionary[String, int], taken: Dictionary[int, bool]) -> void:
	for layer: int in [home, home + LAYER_L1]:
		for direction: int in FILL_ORDER:
			if not taken.has(layer * 8 + direction):
				spots[slot] = layer * 8 + direction
				taken[layer * 8 + direction] = true
				return


static func _place_twins(entry: Binding, entries: Array[Binding], routes: Dictionary, home: int, spots: Dictionary[String, int], taken: Dictionary[int, bool]) -> void:
	## A curated move and its mirror twin take → (ends on the position's side)
	## and ← (crosses) of the first layer where both are free.
	var twin: Binding = _twin(entries, routes, entry, spots)
	if twin == null:
		return
	for layer: int in [home, home + LAYER_L1]:
		var right: int = layer * 8 + RIGHT
		var left: int = layer * 8 + LEFT
		if taken.has(right) or taken.has(left):
			continue
		var keeps_side: bool = end_side(routes[entry.slot]) > 0
		spots[entry.slot] = right if keeps_side else left
		spots[twin.slot] = left if keeps_side else right
		taken[right] = true
		taken[left] = true
		return


static func _twin(entries: Array[Binding], routes: Dictionary, entry: Binding, taken: Dictionary[String, int]) -> Binding:
	## The same move ending on the other side (the original's T/U pairs, e.g.
	## HA202 / HA203 pass the open guard to either side); null when it has none.
	var route: Dictionary = routes[entry.slot]
	if entry.slot == "pull" or taken.has(entry.slot):
		return null
	for other: Binding in entries:
		var mirrored: Dictionary = routes[other.slot]
		if other == entry or other.slot == "pull" or taken.has(other.slot) or end_side(mirrored) != -end_side(route):
			continue
		if mirrored.get("next") == route.get("next") and mirrored.get("then", "A") == route.get("then", "A"):
			return other
	return null


static func _facing(direction: int, side: int) -> int:
	## Left and right trade places on a mirrored position. _facing(1, -1) -> 7 (↗ -> ↖)
	return (8 - direction) % 8 if side < 0 else direction


static func _write_inputs(entries: Array[Binding], standing_apart: bool) -> void:
	## "RS ↑", "L1 + RS ↗"… Standing apart RS alone moves nothing.
	for entry: Binding in entries:
		if entry.direction < 0 or (standing_apart and entry.layer == LAYER_RS):
			entry.input = ""
			entry.direction = -1
			continue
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
