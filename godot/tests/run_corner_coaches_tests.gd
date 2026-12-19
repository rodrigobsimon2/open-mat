extends SceneTree
## Corner coaches (CornerCoaches, operator 09/12/2026): the coach chairs by the
## mat in play hold seated coaches, not cheering fans; they shout now and
## then and the winner's coaches stand at the end.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	for id: String in ["ibjjf_open", "ufc_bjj_opens", "adcc_open", "adcc_worlds"]:
		await _test_venue(id)
	print("Godot corner coaches tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_venue(id: String) -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = id
	root.add_child(arena)
	await process_frame
	var node: CornerCoaches = arena.get_node_or_null("CornerCoaches") as CornerCoaches
	_expect(node != null and node.coaches.size() >= 2 and node.coaches.size() <= CornerCoaches.MAX_COACHES, "%s seats coaches by the mat in play" % id)
	if node == null or node.coaches.is_empty():
		arena.queue_free()
		return
	var seats: Array[Node3D] = CornerCoaches.nearest_seats(arena, CornerCoaches.MAX_COACHES)
	var blues: int = 0
	for index: int in range(node.coaches.size()):
		var coach: CornerCoaches.Coach = node.coaches[index]
		var pelvis: Vector3 = coach.rig.get_pelvis_world_position()
		var seat: Vector3 = seats[index].global_position
		var look: HumanAppearance = HumanAssembler.look_of(coach.rig)
		_expect(look != null and HumanOutfits.exists(look.outfit), "%s coach %d is a base human in street clothes" % [id, index])
		_expect(coach.rig.current_clip() == CornerCoaches.SIT_CLIP, "%s coach %d sits" % [id, index])
		_expect(Vector2(pelvis.x - seat.x, pelvis.z - seat.z).length() < 0.15 and absf(pelvis.y - seat.y - 0.15) < 0.1, "%s coach %d sits on his chair (pelvis %s, seat %s)" % [id, index, pelvis, seat])
		_expect(_feet_above(coach.rig, seat.y - 0.6), "%s coach %d keeps his feet on the floor, not under it" % [id, index])
		blues += 1 if coach.blue else 0
	# Operator 09/12/2026: "os coaches estão se atravessando".
	var closest: float = INF
	for i: int in range(node.coaches.size()):
		for j: int in range(i + 1, node.coaches.size()):
			closest = minf(closest, node.coaches[i].rig.get_pelvis_world_position().distance_to(node.coaches[j].rig.get_pelvis_world_position()))
	_expect(closest >= CornerCoaches.MIN_SPACING_M, "%s coaches sit apart (closest %.2f m)" % [id, closest])
	_expect(blues > 0 and blues < node.coaches.size(), "%s both corners have coaches (%d blue of %d)" % [id, blues, node.coaches.size()])
	_expect(_fans_on(arena, seats) == 0, "%s no crowd fan sits in a coach chair" % id)
	node._physics_process(CornerCoaches.SHOUT_EVERY_SEC.y + 0.1)
	var shouting: int = 0
	for coach: CornerCoaches.Coach in node.coaches:
		shouting += 1 if coach.rig.current_clip() in CornerCoaches.SHOUTS else 0
	_expect(shouting == node.coaches.size(), "%s coaches shout instructions in turn" % id)
	arena.winner_red = false
	arena.finish_method = "points"
	arena.bout_finished = true
	node._physics_process(0.016)
	for coach: CornerCoaches.Coach in node.coaches:
		var wanted: String = CornerCoaches.CHEER_CLIP if coach.blue else CornerCoaches.SIT_CLIP
		_expect(coach.rig.current_clip() == wanted, "%s %s coach reacts with %s" % [id, "blue" if coach.blue else "red", wanted])
		if coach.blue:
			# Operator 19/12/2026: the corners stood up through their chairs.
			for _tick: int in range(60):
				node._physics_process(0.016)
			var pelvis: Vector3 = coach.rig.get_pelvis_world_position()
			var seat: Vector3 = coach.stand
			var chair: float = Vector2(pelvis.x - seat.x, pelvis.z - seat.z).length()
			_expect(chair < 0.35 and pelvis.y - seat.y > 0.75, "%s the winner's coach stands on the floor a step in front of his chair (%.2f m from the spot, pelvis %.2f m up)" % [id, chair, pelvis.y - seat.y])
	arena.queue_free()
	await process_frame


func _feet_above(rig: FighterRig, floor_y: float) -> bool:
	return rig.get_bone_world_position("Bip L Foot").y > floor_y and rig.get_bone_world_position("Bip R Foot").y > floor_y


func _fans_on(arena: GrapplingArena, seats: Array[Node3D]) -> int:
	var crowd: Crowd = arena.get_node_or_null("Crowd") as Crowd
	if crowd == null:
		return 0
	var count: int = 0
	for fan: Crowd.Fan in crowd.fans:
		for seat: Node3D in seats:
			if fan.root.global_position.distance_to(seat.global_position) < 0.6:
				count += 1
	return count
