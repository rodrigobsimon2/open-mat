extends SceneTree
## How SkinSeparation trades sinks for gaps, per hold (operator 11/12/2026:
## piggyback and toe hold "muito longe, dá pra ver gaps": remove gaps and
## crossings, "nesse equilíbrio"). For each state and side the ragdoll's own pose
## and the pose after the pass are compared on the capsules (the simulated ones):
##   sink   sum of squared sink past the tolerance, cm^2 (before -> after)
##   gaps   pairs that touched (within GAP_TOL) and are now open past 1.5 cm,
##          and the widest gap in cm
##   moved  the farthest any joint went from the ragdoll's pose, cm
## Run: godot --headless --fixed-fps 60 --path godot -s tools/measure_separation_balance.gd -- STATE ...

const BLEND_FRAMES: int = 24
const SETTLE_FRAMES: int = 45
const OPENED_M: float = 0.015


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.opponent_ai = false
	arena.practice = true
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	await physics_frame
	print("state\tside\tsink before\tsink after\topened\twidest gap\tmoved")
	var totals: PackedFloat32Array = PackedFloat32Array([0.0, 0.0, 0.0])
	for state: String in OS.get_cmdline_user_args():
		for side: int in [1, -1]:
			await _settle(arena, state, side)
			var row: PackedFloat32Array = _measure(arena)
			for at: int in 3:
				totals[at] += row[[0, 1, 2][at]] if at < 2 else row[2]
			print("%s\t%d\t%.1f\t%.1f\t%d\t%.1f\t%.1f" % [state, side, row[0], row[1], int(row[2]), row[3], row[4]])
	print("TOTAL sink %.1f -> %.1f, pairs opened %d" % [totals[0], totals[1], int(totals[2])])
	quit()


func _settle(arena: GrapplingArena, state: String, side: int) -> void:
	arena.turtle_side.side = side
	arena._enter_idle_state(state)
	for _frame: int in range(BLEND_FRAMES):
		await physics_frame
	arena.transition_serial += 1
	for _frame: int in range(SETTLE_FRAMES):
		await physics_frame


func _measure(arena: GrapplingArena) -> PackedFloat32Array:
	## [sink before, sink after, pairs opened, widest gap, farthest joint], cm.
	var rigs: Array[FighterRig] = [arena.fighter_a, arena.fighter_b]
	arena.skin_separation.restore()
	var separation: SkinSeparation = SkinSeparation.new()
	var raw: Array[SkinSeparation.Contact] = separation.contacts_between(rigs)
	var tracked: PackedInt32Array = SkinSeparation.tracked_of(raw)
	var before: Dictionary = _joints(rigs)
	separation.apply(rigs[0], rigs[1])
	var now: Array[SkinSeparation.Contact] = separation.contacts_between(rigs)
	var gaps: Vector2 = _gaps(now, tracked)
	var moved: float = _farthest(before, _joints(rigs))
	var row: PackedFloat32Array = PackedFloat32Array([
		SkinSeparation.excess(raw) * 10000.0, SkinSeparation.excess(now) * 10000.0, gaps.x, gaps.y * 100.0, moved * 100.0
	])
	separation.restore()
	return row


static func _gaps(now: Array[SkinSeparation.Contact], tracked: PackedInt32Array) -> Vector2:
	## [pairs of `tracked` open more than OPENED_M, widest gap in m]; a pair out of
	## sight counts as GAP_RANGE.
	var depth: Dictionary = {}
	for contact: SkinSeparation.Contact in now:
		if SkinSeparation.counts(contact):
			depth[SkinSeparation.key_of(contact)] = contact.depth
	var opened: int = 0
	var widest: float = 0.0
	for key: int in tracked:
		var gap: float = -float(depth.get(key, -SkinSeparation.GAP_RANGE))
		if gap > OPENED_M:
			opened += 1
		widest = maxf(widest, gap)
	return Vector2(opened, widest)


static func _joints(rigs: Array[FighterRig]) -> Dictionary:
	var where: Dictionary = {}
	for rig: FighterRig in rigs:
		for bone: String in RagdollShapes.PART_BONES:
			where["%d%s" % [rig.get_instance_id(), bone]] = rig.get_bone_world_position(bone)
	return where


static func _farthest(before: Dictionary, after: Dictionary) -> float:
	var far: float = 0.0
	for key: String in before:
		far = maxf(far, (before[key] as Vector3).distance_to(after[key]))
	return far
