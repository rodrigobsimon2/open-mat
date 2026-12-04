class_name ArenaHints
extends RefCounted
## Available actions only; shared by presentation and integration tests. The
## inputs come from ControlScheme, the same table the arena's input reads.


static func for_state(routes: Dictionary, state: String) -> PackedStringArray:
	## for_state(arena.routes_for("GROUND_MOUNT"), "GROUND_MOUNT") -> ["  • [RS ↑] ...", ...]
	return ControlScheme.lines(ControlScheme.layout(routes, state))
