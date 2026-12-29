class_name MoveOption
extends RefCounted
## One animation the player can put on a command: what it is called, what it costs in the STORE and
## the routes that play it (the same technique to the left and to the right; the game chooses).

## Clip of the technique with its side left out, or the id of a special.
var id: String = ""
var title: String = ""
## Route entries of ArenaActions.perform; each may name the exact clip to show in "take".
var plays: Array[Dictionary] = []
## Slot of the first of them in the position's table.
var slot: String = ""
## Everyone has it from the start.
var basic: bool = false
var special: bool = false


func _init(option_id: String, name: String, lead: String) -> void:
	id = option_id
	title = name
	slot = lead
