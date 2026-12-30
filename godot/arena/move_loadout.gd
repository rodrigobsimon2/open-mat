class_name MoveLoadout
extends RefCounted
## The animation the player keeps on each command (operator 28/12/2026: slots "assim como no 2K").
## Out of the career everything is there (`open`). In it, the athlete has the basic moves and the
## ones he bought, by id of MoveCatalog. A command with nothing chosen plays any of the ones he has,
## as the game always did, so a career from before the STORE goes on the same.
## Example: arena.loadout.routes("GROUND_MOUNT", "A")["sub"]["input"] -> "R3"

const SAVE_PATH: String = "user://moves.cfg"
const SAVE_SECTION: String = "moves"

var open: bool = true
var owned: PackedStringArray = []
## "STATE|ROLE|INPUT" -> id of the option.
var chosen: Dictionary = {}
## File the choices go to, "" for none: a career keeps them with itself.
var save_path: String = ""
var _routes: Dictionary = {}


static func of_career(owned_moves: PackedStringArray, chosen_moves: Dictionary) -> MoveLoadout:
	var loadout: MoveLoadout = MoveLoadout.new()
	loadout.open = false
	loadout.owned = owned_moves
	loadout.chosen = chosen_moves
	loadout._follow_moved()
	return loadout


static func of_player(path: String = SAVE_PATH) -> MoveLoadout:
	## Out of the career: everything open, with the animations he chose in the pause menu last time.
	var loadout: MoveLoadout = MoveLoadout.new()
	loadout.save_path = path
	var kept: ConfigFile = ConfigFile.new()
	if kept.load(path) == OK:
		loadout.chosen = kept.get_value(SAVE_SECTION, "chosen", {})
		loadout._follow_moved()
	return loadout


func _follow_moved() -> void:
	## A choice kept from before a technique went to another command goes with it: the old school sweep
	## left L1 + RS ↑ for L1 + RS ↓ on 29/12/2026. A command that already has a choice keeps it.
	for place: String in chosen.keys():
		var at: PackedStringArray = place.split("|")
		var id: String = str(chosen[place])
		if at.size() != 3 or at[2] in MoveTable.HOLD_INPUTS or _fits(at[0], at[1], at[2], id):
			continue
		chosen.erase(place)
		for now: String in _commands_of(id):
			if not chosen.has(now):
				chosen[now] = id


static func _fits(state: String, role: String, input: String, id: String) -> bool:
	return (MoveCatalog.commands(state, role).get(input, []) as Array).any(
		func(option: MoveOption) -> bool: return option.id == id
	)


static func _commands_of(id: String) -> PackedStringArray:
	## Every command a move fits: ["GROUND_HALFGUARD|B|L1 + RS ↓"] for "BJ_94".
	var found: PackedStringArray = []
	for place: String in MoveTable.COMMANDS:
		var state: String = place.get_slice("|", 0)
		var role: String = place.get_slice("|", 1)
		for input: String in MoveCatalog.commands(state, role):
			if _fits(state, role, input, id):
				found.append(key(state, role, input))
	return found


func _keep() -> void:
	if save_path == "":
		return
	var kept: ConfigFile = ConfigFile.new()
	kept.set_value(SAVE_SECTION, "chosen", chosen)
	var error: Error = kept.save(save_path)
	if error != OK:
		push_warning("The chosen moves were not saved to %s: %s" % [save_path, error_string(error)])


func has(option: MoveOption) -> bool:
	return open or option.basic or option.id in owned


func options(state: String, role: String, input: String, event: String = "") -> Array[MoveOption]:
	## What he can put on a command, the basic one first.
	if input in MoveTable.HOLD_INPUTS:
		return MoveCatalog.holds(state, role, event)
	var found: Array[MoveOption] = []
	found.assign((MoveCatalog.commands(state, role, event).get(input, []) as Array).filter(has))
	return found


func active(state: String, role: String, input: String, event: String = "") -> Array[MoveOption]:
	## What the command plays now: the chosen one, or all he has (one is drawn each time).
	if input in MoveTable.HOLD_INPUTS:
		return _only(_holds(state, role, event)[MoveTable.HOLD_INPUTS.find(input)])
	var found: Array[MoveOption] = options(state, role, input, event)
	var id: String = str(chosen.get(key(state, role, input), ""))
	for option: MoveOption in found:
		if option.id == id:
			return _only(option)
	return found


static func _only(option: MoveOption) -> Array[MoveOption]:
	var one: Array[MoveOption] = []
	if option != null:
		one.append(option)
	return one


func choose(state: String, role: String, input: String, id: String) -> void:
	## Puts an animation on a command ("" = any of them). A submission that was on another command
	## trades places with the one that was here.
	if input in MoveTable.HOLD_INPUTS:
		_trade_hold(state, role, input, id)
	elif id == "":
		chosen.erase(key(state, role, input))
	else:
		chosen[key(state, role, input)] = id
	_routes.clear()
	_keep()


func cycle(state: String, role: String, input: String, event: String = "") -> void:
	## The next animation for the command, then back to any of them.
	var ids: Array = options(state, role, input, event).map(
		func(option: MoveOption) -> String: return option.id
	)
	if ids.size() < 2:
		return
	var playing: Array[MoveOption] = active(state, role, input, event)
	if input not in MoveTable.HOLD_INPUTS:
		ids.push_front("")
	var now: String = playing[0].id if playing.size() == 1 else ""
	choose(state, role, input, str(ids[(ids.find(now) + 1) % ids.size()]))


func buy(id: String) -> void:
	## A move just bought goes on every command it fits.
	if id not in owned:
		owned.append(id)
	put(id)


func put(id: String, on: bool = true) -> void:
	## An owned move alone on the commands it fits, or back among the others.
	for command: String in _commands_of(id):
		var at: PackedStringArray = command.split("|")
		choose(at[0], at[1], at[2], id if on else "")


func routes(state: String, role: String, event: String = "") -> Dictionary:
	## The position's moves as the player has them: every route the game has there, by slot. The one
	## that answers to a command says which ("input") and what it may play ("variants").
	var key: String = "%s|%s|%s" % [state, role, event]
	if not _routes.has(key):
		_routes[key] = _build(state, role, event)
	return _routes[key]


static func drawn(entry: Dictionary, ground: UfcGround) -> Dictionary:
	## What a command plays this time: one of its animations, to either side.
	var variants: Array = entry.get("variants", [])
	if variants.is_empty():
		return entry
	if not ground.enabled:
		return variants[0][0]
	var plays: Array = variants[ground.rng.randi_range(0, variants.size() - 1)]
	return plays[ground.rng.randi_range(0, plays.size() - 1)]


func _build(state: String, role: String, event: String) -> Dictionary:
	var table: Dictionary = MoveCatalog._table(state, role, event)
	var commands: Dictionary = MoveCatalog.commands(state, role, event)
	for input: String in commands:
		for option: MoveOption in commands[input]:
			if option.special and not has(option):
				table.erase(option.slot)
	for input: String in MoveTable.ORDER:
		var playing: Array[MoveOption] = active(state, role, input, event)
		if not playing.is_empty():
			_bind(table, input, playing)
	return table


func _bind(table: Dictionary, input: String, playing: Array[MoveOption]) -> void:
	var lead: Dictionary = playing[0].plays[0].duplicate()
	lead["input"] = input
	lead["variants"] = playing.map(func(option: MoveOption) -> Array: return option.plays)
	lead["label"] = (
		" / ".join(
			playing.map(func(option: MoveOption) -> String: return LocalText.message(option.title))
		)
		if playing[0].special
		else playing[0].title
	)
	table[playing[0].slot] = lead


func _holds(state: String, role: String, event: String) -> Array[MoveOption]:
	## The submissions on R3, L1 + R3 and L2 + R3. One the event forbids leaves its place to
	## another that has none; the rest stay where they always are.
	var usual: Array[MoveOption] = MoveCatalog.holds(state, role)
	var allowed: Array[MoveOption] = MoveCatalog.holds(state, role, event)
	var ids: PackedStringArray = _hold_ids(state, role, usual)
	var placed: Array[MoveOption] = []
	for id: String in ids:
		var at: int = allowed.find_custom(func(option: MoveOption) -> bool: return option.id == id)
		placed.append(allowed[at] if at >= 0 else null)
	for option: MoveOption in allowed:
		if option.id not in ids and placed.has(null):
			placed[placed.find(null)] = option
	return placed


func _hold_ids(state: String, role: String, usual: Array[MoveOption]) -> PackedStringArray:
	var ids: PackedStringArray = []
	for at: int in MoveTable.HOLD_INPUTS.size():
		var id: String = str(chosen.get(key(state, role, MoveTable.HOLD_INPUTS[at]), ""))
		var known: bool = usual.any(func(option: MoveOption) -> bool: return option.id == id)
		ids.append(id if known else (usual[at].id if at < usual.size() else ""))
	return ids


func _trade_hold(state: String, role: String, input: String, id: String) -> void:
	var ids: PackedStringArray = _hold_ids(state, role, MoveCatalog.holds(state, role))
	var here: int = MoveTable.HOLD_INPUTS.find(input)
	var there: int = ids.find(id)
	if there >= 0:
		chosen[key(state, role, MoveTable.HOLD_INPUTS[there])] = ids[here]
	chosen[key(state, role, input)] = id


static func key(state: String, role: String, input: String) -> String:
	return "%s|%s|%s" % [state, role, input]
