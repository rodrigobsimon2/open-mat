extends SceneTree
## Prints, per arena hold, how far the original collision shapes (RagdollShapes)
## of the two fighters sink into each other where the clip does not let them
## touch: the clip alone, with the grip IK, and with the simulated ragdolls
## (RagdollBodies); last, how far the ragdoll moved a body off the clip's pose.
## Centimetres. Run: godot --headless --path godot -s tools/measure_body_overlap.gd
## Optional: `-- <frames> [nomask] [few]` (no collision; four holds only).
## This tool runs its own loop (the arena's _physics_process is switched off,
## the grip IK is applied here and the twist bones are never taken back), so a
## change in GrapplingArena does not show in its numbers; for the arena's real
## loop and the with/without-IK comparison use measure_ragdoll_tracking.gd.

const FRAMES: int = 40
var sim_frames: int = 60
var mask_on: bool = true


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	root.add_child(arena)
	arena.set_physics_process(false)
	await process_frame
	var totals: Vector2 = Vector2.ZERO
	var ragdolls: Array[RagdollBodies] = [RagdollBodies.new(), RagdollBodies.new()]
	root.add_child(ragdolls[0])
	root.add_child(ragdolls[1])
	var args: PackedStringArray = OS.get_cmdline_user_args()
	sim_frames = int(args[0]) if args.size() > 0 else 60
	mask_on = args.size() < 2 or args[1] != "nomask"
	ragdolls[0].setup(arena.fighter_a, 1 << 10, (1 << 11) if mask_on else 0)
	ragdolls[1].setup(arena.fighter_b, 1 << 11, (1 << 10) if mask_on else 0)
	var simulated_total: float = 0.0
	print("state\tclip_cm\tgrips_cm\tragdoll_cm\tmoved_cm")
	for state: String in (GrapplingArena.STATE_TRANSITIONS.keys() if args.size() < 3 else ["GROUND_SIDECTRL", "GROUND_MOUNT", "SUBMIT_RNC", "CLINCH_OVERUNDER"]):
		if state == "NEUTRAL":
			continue
		var row: Vector2 = Vector2(_measure(arena, state, false), _measure(arena, state, true))
		totals += row
		var simulated: Vector2 = await _simulate(arena, ragdolls, state)
		simulated_total += simulated.x
		print("%s\t%.1f\t%.1f\t%.1f\t%.1f" % [state, row.x * 100.0, row.y * 100.0, simulated.x * 100.0, simulated.y * 100.0])
	print("TOTAL\t%.1f\t%.1f\t%.1f" % [totals.x * 100.0, totals.y * 100.0, simulated_total * 100.0])
	arena.free()
	quit()


func _measure(arena: GrapplingArena, state: String, with_contact: bool) -> float:
	arena.grapple_anchor.transform = Transform3D.IDENTITY
	arena.fighter_a.position = Vector3.ZERO
	arena.fighter_b.position = Vector3.ZERO
	arena._enter_idle_state(state)
	for _frame: int in range(FRAMES):
		arena.limb_contact.restore()
		arena.fighter_b.advance_pose(1.0 / 60.0)
		arena.fighter_a.advance_pose(1.0 / 60.0)
		if with_contact:
			arena.limb_contact.apply(arena.fighter_a, arena.fighter_b, 1.0 / 60.0)
	return RagdollShapes.overlap_m(
		RagdollShapes.world_capsules(arena.fighter_a),
		RagdollShapes.world_capsules(arena.fighter_b),
		ContactPairs.free_parts(arena.fighter_a, arena.fighter_b)
	)


func _simulate(arena: GrapplingArena, ragdolls: Array[RagdollBodies], state: String) -> Vector2:
	## (overlap, how far the furthest body sits from the clip's pose) with the simulated ragdolls.
	arena.grapple_anchor.transform = Transform3D.IDENTITY
	arena.fighter_a.position = Vector3.ZERO
	arena.fighter_b.position = Vector3.ZERO
	arena._enter_idle_state(state)
	var lag: float = 0.0
	for _frame: int in range(sim_frames):
		ragdolls[0].restore()
		ragdolls[1].restore()
		arena.limb_contact.restore()
		arena.fighter_b.advance_pose(1.0 / 60.0)
		arena.fighter_a.advance_pose(1.0 / 60.0)
		for _pass: int in range(LimbDepenetration.GRIP_PASSES):
			arena.limb_contact.hold_grips(arena.fighter_a, arena.fighter_b)
			arena.limb_contact.hold_grips(arena.fighter_b, arena.fighter_a)
		ragdolls[0].set_free_parts(ragdolls[1], ContactPairs.free_parts(arena.fighter_a, arena.fighter_b))
		ragdolls[0].drive(1.0 / 60.0)
		ragdolls[1].drive(1.0 / 60.0)
		lag = maxf(ragdolls[0].lag_m(), ragdolls[1].lag_m())  # before the bones take the bodies
		ragdolls[0].show_bodies()
		ragdolls[1].show_bodies()
		await physics_frame
	return Vector2(
		RagdollShapes.overlap_m(
			RagdollShapes.world_capsules(arena.fighter_a),
			RagdollShapes.world_capsules(arena.fighter_b),
			ContactPairs.free_parts(arena.fighter_a, arena.fighter_b)
		),
		lag
	)
