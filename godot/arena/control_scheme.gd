class_name ControlScheme
extends RefCounted
## The one place that says which pad input does what in a position (operator
## 03/12/2026: "revise, crie novamente todos os controles, tá tudo muito
## confuso... controles pra todo lado"). Four rules, the same everywhere:
##   RS direction        -> move the position (transition, grip change, sweep)
##   L2 + RS direction   -> take the opponent down (standing and clinch)
##   L1 + ✕ △ ○ □        -> submission
##   ○                   -> let go / back out
## Standing apart, □ and △ take the two grips and only L2 + RS ↑ shoots.
## L1 + RS is the second page of moves, only where a position has more than
## four. The arena's input, the Moves list of the Start menu and the Learn to
## Play cues all read layout(), so a prompt can never name a
## different move from the one the button does. Before, a curated "major"
## (L1 + RS) lost to the original direction command on the same gesture:
## L1 + RS ↑ from the turtle went to the crucifix instead of the back.
## References: the original maps moves to RS directions with L1 / L2 layers
## (docs/comandos_originais.md); EA UFC 5 shows the destination of each stick
## direction on screen; NBA 2K keeps one gesture per intention.
## The original's 8 directions became 4 (prototype choice): diagonals were the
## main source of wrong moves on the pad.
## Example: ControlScheme.glyph(arena.routes_for("GROUND_SIDECTRL"), "GROUND_SIDECTRL", "major") -> "RS ↑"

const MOVE: String = "move"
const TAKEDOWN: String = "takedown"
const SUBMISSION: String = "submission"
const RELEASE: String = "release"
const GRIP: String = "grip"
const ARROWS: PackedStringArray = ["↑", "→", "←", "↓"]
const DOWN: int = 3
const FACES: PackedStringArray = ["✕", "△", "○", "□"]
## L1 + face, then L1 + L2 + face: the second page, like L1 + L2 + RS for
## takedowns, only where a position has more than four holds (05/12/2026).
const SUB_SLOTS: PackedStringArray = [
	"sub", "sub_alt", "sub_third", "sub_fourth",
	"sub_page2", "sub_page2_alt", "sub_page2_third", "sub_page2_fourth",
]
## Standing apart: which face button takes which grip.
const GRIPS: Dictionary = {"minor": "□", "major": "△"}
## Curated slots first (the position's main moves), then the original's.
const SLOT_ORDER: PackedStringArray = ["major", "minor", "takedown", "r1"]
const PAGE_SIZE: int = 4


class Binding:
	## One input of the current position.
	var group: String
	var input: String
	var slot: String
	var label: String
	var page: int = 0
	var direction: int = -1

	func _init(kind: String, keys: String, route_slot: String, text: String) -> void:
		group = kind
		input = keys
		slot = route_slot
		label = text


static func quantize(stick: Vector2) -> int:
	## Index into ARROWS of the stick's dominant axis. quantize(Vector2.UP) -> 0
	if absf(stick.x) > absf(stick.y):
		return 1 if stick.x > 0.0 else 2
	return DOWN if stick.y > 0.0 else 0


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
	## Curated slots in SLOT_ORDER, then the rest by name (cmd1001, cmd1005...).
	var out: PackedStringArray = PackedStringArray()
	var first: PackedStringArray = SLOT_ORDER + SUB_SLOTS
	for slot: String in first:
		if routes.has(slot):
			out.append(slot)
	var rest: Array = routes.keys().filter(func(slot: String) -> bool: return slot not in first)
	rest.sort()
	out.append_array(PackedStringArray(rest))
	return out


static func layout(routes: Dictionary, state: String) -> Array[Binding]:
	## Every input of a position. Two routes to the same place share one input
	## (the curated one wins); the guard pull is always RS ↓.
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
	_place(moves, "RS", "L1 + RS", state == "NEUTRAL")
	_place(takedowns, "L2 + RS", "L1 + L2 + RS", false)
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
	if next == state and (kind == RELEASE or route.get("role", "?") == route.get("then", "")):
		return true
	var release: Dictionary = routes.get("escape", {})
	var same_role: bool = release.get("then", "A") == route.get("then", "A")
	return kind == MOVE and slot != "escape" and release.get("next", "") == next and next != state and same_role


static func _place(entries: Array[Binding], keys: String, second_page_keys: String, hidden: bool) -> void:
	## Gives each entry a direction: ↑ → ← ↓, then the second page. "pull" is
	## pinned to ↓ and the others skip it. Standing apart RS moves nothing.
	var free: Array[int] = []
	var has_pull: bool = entries.any(func(entry: Binding) -> bool: return entry.slot == "pull")
	for index: int in range(PAGE_SIZE * 2):
		if not (has_pull and index == DOWN):
			free.append(index)
	for entry: Binding in entries:
		var spot: int = DOWN if entry.slot == "pull" else (free.pop_front() if not free.is_empty() else -1)
		if spot < 0 or hidden:
			entry.input = ""
			continue
		entry.page = spot / PAGE_SIZE
		entry.direction = spot % PAGE_SIZE
		entry.input = "%s %s" % [keys if entry.page == 0 else second_page_keys, ARROWS[entry.direction]]


static func slot_for(bindings: Array[Binding], group: String, page: int, direction: int) -> String:
	## Route slot of a stick gesture, "" when that direction is empty.
	for entry: Binding in bindings:
		if entry.group == group and entry.page == page and entry.direction == direction and entry.input != "":
			return entry.slot
	return ""


static func glyph(routes: Dictionary, state: String, slot: String) -> String:
	## Input that performs `slot` in this position ("" = not reachable). A route
	## that shares its destination with an earlier one answers with that input.
	var route: Dictionary = routes.get(slot, {})
	for entry: Binding in layout(routes, state):
		if entry.slot == slot:
			return entry.input
	for entry: Binding in layout(routes, state):
		var other: Dictionary = routes.get(entry.slot, {})
		if not route.is_empty() and other.get("next", "") == route.get("next", "") and entry.group == group_of(state, slot, route):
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
