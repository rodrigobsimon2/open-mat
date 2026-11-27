class_name MirrorPrebake
extends RefCounted
## Bakes the mirrored clips a settled position can reach, one role per physics
## frame, so neither fighter's first mirrored technique stalls mid-fight
## (pending since 24/11/2026: a lazy bake costs ~25 ms per second of animation).
## Example: prebake.plan([arena.routes_for(s), arena.routes_for_red(s)], arena.turtle_side)

var _queue: Array[String] = []


func plan(route_tables: Array[Dictionary], turtle_side: TurtleSide) -> void:
	## Queue "mirror/<clip>_<role>" for every route clip while the side is mirrored.
	_queue.clear()
	if turtle_side.side >= 0:
		return
	for routes: Dictionary in route_tables:
		for slot: String in routes:
			var clip: String = str((routes[slot] as Dictionary).get("clip", ""))
			for role: String in ["A", "B"]:
				var key: String = MirrorBaker.PREFIX + clip + "_" + role
				if clip != "" and not clip.begins_with(MirrorBaker.PREFIX) and key not in _queue:
					_queue.append(key)


func pending() -> int:
	return _queue.size()


func step(rigs: Array[FighterRig]) -> void:
	## Bake at most one missing clip role; already baked entries are skipped for free.
	while not _queue.is_empty():
		var key: String = _queue.pop_front()
		if MirrorBaker.ensure_role(rigs, key.left(-2), key.right(1)):
			return
