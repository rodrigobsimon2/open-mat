class_name AdccAreaExit
extends RefCounted
## Square 8 × 8 m active area. The same paired pose and submission contest
## move together to the middle, without a fresh entry.


static func check(arena: GrapplingArena) -> void:
	var state: String = arena.state_machine.current_state
	var blue: Vector3 = arena.fighter_a.get_pelvis_world_position()
	var red: Vector3 = arena.fighter_b.get_pelvis_world_position()
	var free_standing: bool = state == "NEUTRAL" and not arena.is_transitioning
	var center: Vector2 = IbjjfAreaExit.pair_center(arena._pair_landmarks())
	var limit: float = arena.bout.rules.mat_half_m
	if not crossed(blue, red, center, free_standing, limit):
		return
	var who: int = offender(blue, red, limit) if free_standing else -1
	arena.bout.adcc.restart_for_exit(who, state.begins_with("SUBMIT_"))
	arena.restart_in_center(not free_standing)


static func crossed(blue: Vector3, red: Vector3, center: Vector2, free_standing: bool, limit: float = AdccMatch.EXIT_REACH_M) -> bool:
	## Disengaged fighters leave independently. Paired clips cross as a unit.
	var reach: float = IbjjfAreaExit.reach(center)
	if free_standing:
		reach = maxf(_reach(blue), _reach(red))
	return reach > limit


static func offender(blue: Vector3, red: Vector3, limit: float = AdccMatch.EXIT_REACH_M) -> int:
	## Only blame a clearly separated corner when the other stayed inside.
	var reaches: Vector2 = Vector2(_reach(blue), _reach(red))
	if minf(reaches.x, reaches.y) >= limit or absf(reaches.x - reaches.y) < 0.5:
		return -1
	return 0 if reaches.x > reaches.y else 1


static func _reach(point: Vector3) -> float:
	return IbjjfAreaExit.reach(Vector2(point.x, point.z))
