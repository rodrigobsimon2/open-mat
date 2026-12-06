extends SceneTree
## Measures the simulated ragdolls as the original was measured running
## (docs/desempenho_corpos.md, "Quinta passada"), through the arena's own
## _physics_process: per hold, summed capsule overlap between the fighters on
## the pose the ragdolls chase (target) and on the bodies, and the grip gaps on
## both; then, per body group, median and p90 of the root-aligned distance (cm)
## and turn (deg) of the bodies from the target (RagdollTracking). "shown" is
## the overlap of the skeletons as drawn (bones take the bodies' place and
## rotation; unmapped helper bones follow their parents).
## Run: godot --headless --fixed-fps 60 --path godot -s tools/measure_ragdoll_tracking.gd -- [options]
## Options (key=value): ik=1 grip IK stage before the ragdoll, gravity=<scale>, floor=off|<metres over the mat>,
## hz=<physics ticks>, few=1 (four holds), quiet=1 (totals only), parts=1 (per hold: the three
## bodies furthest from their target, frames with a group relieved, frames teleported),
## friction=<value> (instead of the file's), cut=0 (no 5-frame snap once a hold's pose blended in;
## the tool jumps between unrelated holds, which the game only does through a technique),
## transitions=<n> (instead of the holds: the first n routes of each ground and clinch hold,
## sampled while the transition clip plays and for the first half second of the hold it ends on).
## measure_body_overlap.gd runs its own loop (always with IK) instead.

const BLEND_SEC: float = 0.4  # over GrapplingArena.TRANSITION_BLEND_SEC
const SETTLE_SEC: float = 0.5
const SAMPLE_SEC: float = 1.5
const FEW: PackedStringArray = ["GROUND_SIDECTRL", "GROUND_MOUNT", "SUBMIT_RNC", "CLINCH_OVERUNDER"]

var options: Dictionary = {}
var tracking: RagdollTracking = RagdollTracking.new()
var target_cm: PackedFloat32Array = PackedFloat32Array()  # every sampled frame
var bodies_cm: PackedFloat32Array = PackedFloat32Array()
var grip_target_cm: PackedFloat32Array = PackedFloat32Array()
var grip_bodies_cm: PackedFloat32Array = PackedFloat32Array()
var own_target_cm: PackedFloat32Array = PackedFloat32Array()  # grips on the fighter's own body
var own_bodies_cm: PackedFloat32Array = PackedFloat32Array()
var shown_cm: PackedFloat32Array = PackedFloat32Array()  # the skeletons as drawn
var lowest_cm: PackedFloat32Array = PackedFloat32Array()  # lowest target capsule over the mat
var stretch_cm: PackedFloat32Array = PackedFloat32Array()  # body to its drawn bone: joints giving
var hold_tracking: RagdollTracking = null
var part_cm: PackedFloat32Array = PackedFloat32Array()  # per hold: summed error of [fighter * 27 + body]
var part_deg: PackedFloat32Array = PackedFloat32Array()
var relieved_frames: int = 0
var teleported_frames: int = 0


func _init() -> void:
	for argument: String in OS.get_cmdline_user_args():
		options[argument.get_slice("=", 0)] = argument.get_slice("=", 1)
	Engine.physics_ticks_per_second = int(options.get("hz", "60"))
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.opponent_ai = false
	root.add_child(arena)
	arena.limb_contact.before_ragdoll = options.get("ik", "0") == "1"
	await physics_frame
	var totals: Vector3 = Vector3.ZERO
	if options.has("transitions"):
		await _run_transitions(arena, int(options["transitions"]))
		_print_totals(Vector3(_mean(target_cm), _mean(bodies_cm), _mean(shown_cm)) * target_cm.size())
		arena.free()
		quit()
		return
	print("state\ttarget_cm\tbodies_cm\tshown_cm\tgrip_target_cm\tgrip_bodies_cm\tlowest_cm\ttrunk cm/deg\thand cm/deg")
	for state: String in (FEW if options.has("few") else GrapplingArena.STATE_TRANSITIONS.keys()):
		if state == "NEUTRAL":
			continue
		var row: PackedFloat32Array = await _measure(arena, state)
		totals += Vector3(row[0], row[1], row[2])
		if not options.has("quiet"):
			var trunk: PackedFloat32Array = hold_tracking.row(0)
			var hand: PackedFloat32Array = hold_tracking.row(8)
			print("%s\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f/%.0f\t%.1f/%.0f" % [state, row[0], row[1], row[2], row[3], row[4], row[5], trunk[0], trunk[2], hand[0], hand[2]])
			if options.has("parts"):
				print("\t" + worst_parts(part_cm, part_deg, int(SAMPLE_SEC * Engine.physics_ticks_per_second), 3) + " relieved %d teleported %d" % [relieved_frames, teleported_frames])
	_print_totals(totals)
	arena.free()
	quit()


func _print_totals(totals: Vector3) -> void:
	print("TOTAL\t%.1f\t%.1f\t%.1f\tratio bodies %.2f shown %.2f" % [totals.x, totals.y, totals.z, totals.y / maxf(totals.x, 0.001), totals.z / maxf(totals.x, 0.001)])
	print(
		"frames: overlap median target %.1f bodies %.1f shown %.1f cm; p90 %.1f / %.1f / %.1f; grips mean target %.1f bodies %.1f cm; lowest target capsule %.1f cm from the mat"
		% [
			RagdollTracking.percentile(target_cm, 0.5), RagdollTracking.percentile(bodies_cm, 0.5), RagdollTracking.percentile(shown_cm, 0.5),
			RagdollTracking.percentile(target_cm, 0.9), RagdollTracking.percentile(bodies_cm, 0.9), RagdollTracking.percentile(shown_cm, 0.9),
			_mean(grip_target_cm), _mean(grip_bodies_cm), RagdollTracking.percentile(lowest_cm, 0.0),
		]
	)
	print("grips on the own body (%d of %d samples): mean target %.1f bodies %.1f cm" % [own_target_cm.size(), grip_target_cm.size(), _mean(own_target_cm), _mean(own_bodies_cm)])
	print("body to drawn bone (joint stretch): median %.1f p90 %.1f cm" % [RagdollTracking.percentile(stretch_cm, 0.5), RagdollTracking.percentile(stretch_cm, 0.9)])
	print("group\tcm_median\tcm_p90\tdeg_median\tdeg_p90")
	for group: int in range(RagdollTracking.GROUP_NAMES.size()):
		var row: PackedFloat32Array = tracking.row(group)
		print("%s\t%.1f\t%.1f\t%.1f\t%.1f" % [RagdollTracking.GROUP_NAMES[group], row[0], row[1], row[2], row[3]])


func _measure(arena: GrapplingArena, state: String) -> PackedFloat32Array:
	## Per-hold means over the sampled frames: overlap on [target, bodies, shown
	## skeletons], grip gap on [target, bodies], then the lowest target capsule; cm.
	await _enter_hold(arena, state)
	var from: int = target_cm.size()
	_begin_hold()
	var grips_from: int = grip_target_cm.size()
	for _frame: int in range(int(SAMPLE_SEC * Engine.physics_ticks_per_second)):
		await physics_frame  # the bodies were stepped towards the poses of the last drive()
		_sample(arena)
	return PackedFloat32Array([
		_mean(target_cm.slice(from)), _mean(bodies_cm.slice(from)), _mean(shown_cm.slice(from)),
		_mean(grip_target_cm.slice(grips_from)), _mean(grip_bodies_cm.slice(grips_from)),
		RagdollTracking.percentile(lowest_cm.slice(from), 0.0),
	])


func _enter_hold(arena: GrapplingArena, state: String) -> void:
	## Jump to a hold as the game reaches one: the pose blends in from the hold
	## before (BLEND_SEC), the bodies are snapped onto it (the 5 frames of a new
	## technique; cut=0 leaves them as the blend dragged them) and settle.
	arena._enter_idle_state(state)
	for _frame: int in range(int(BLEND_SEC * Engine.physics_ticks_per_second)):
		await physics_frame
	if options.get("cut", "1") == "1":
		arena.transition_serial += 1
	for _frame: int in range(int(SETTLE_SEC * Engine.physics_ticks_per_second)):
		await physics_frame
		_override_world(arena.ragdolls)


func _begin_hold() -> void:
	hold_tracking = RagdollTracking.new()
	part_cm = PackedFloat32Array()
	part_cm.resize(2 * RagdollShapes.PART_COUNT)
	part_deg = part_cm.duplicate()
	relieved_frames = 0
	teleported_frames = 0


func _run_transitions(arena: GrapplingArena, per_hold: int) -> void:
	## Play the first `per_hold` clip routes of each ground and clinch hold and
	## sample every frame of the transition.
	print("from\tslot\tclip\tframes\ttarget_cm\tbodies_cm\tshown_cm\ttrunk cm/deg\thand cm/deg")
	for state: String in GrapplingArena.STATE_TRANSITIONS.keys():
		if state == "NEUTRAL" or state.begins_with("SUBMIT_"):
			continue
		for index: int in range(per_hold):
			arena.blue_track = "A"  # the transition before may have swapped the roles
			await _enter_hold(arena, state)
			var slots: PackedStringArray = transition_slots(arena.routes_for(state), per_hold)
			if index < slots.size():
				await _measure_transition(arena, state, slots[index])


static func transition_slots(routes: Dictionary, count: int) -> PackedStringArray:
	## The first `count` slots of a route table that play a clip and are not a
	## submission (those start the chase and can end the bout).
	## Example: transition_slots({"a": {"clip": "X"}, "sub1": {"clip": "Y"}, "b": {}}, 2) -> ["a"].
	var slots: PackedStringArray = PackedStringArray()
	for slot: String in routes:
		var entry: Dictionary = routes[slot]
		if slots.size() < count and not slot.begins_with("sub") and str(entry.get("clip", "")) != "":
			slots.append(slot)
	return slots


func _measure_transition(arena: GrapplingArena, state: String, slot: String) -> void:
	arena.state_machine.stamina_a.current = arena.state_machine.stamina_a.current_max
	var from: int = target_cm.size()
	_begin_hold()
	var clip: String = str((arena.routes_for(state)[slot] as Dictionary).get("clip", ""))
	ArenaActions.trigger(arena, slot)
	var landed: int = 0  # frames sampled in the hold the transition ends on
	while landed < int(SETTLE_SEC * Engine.physics_ticks_per_second) and target_cm.size() - from < 600:
		await physics_frame
		_sample(arena)
		landed += int(not arena.is_transitioning)
	var trunk: PackedFloat32Array = hold_tracking.row(0)
	var hand: PackedFloat32Array = hold_tracking.row(8)
	print("%s\t%s\t%s\t%d\t%.1f\t%.1f\t%.1f\t%.1f/%.0f\t%.1f/%.0f" % [state, slot, clip, target_cm.size() - from, _mean(target_cm.slice(from)), _mean(bodies_cm.slice(from)), _mean(shown_cm.slice(from)), trunk[1], trunk[3], hand[1], hand[3]])
	if options.has("parts"):
		print("\t" + worst_parts(part_cm, part_deg, maxi(target_cm.size() - from, 1), 3) + " relieved %d teleported %d" % [relieved_frames, teleported_frames])


static func worst_parts(cm: PackedFloat32Array, deg: PackedFloat32Array, frames: int, count: int) -> String:
	## The `count` bodies with the largest mean turn, as "fighter:bone cm/deg".
	## `cm` and `deg` hold sums over `frames` at [fighter * 27 + body part].
	var order: Array = range(deg.size())
	order.sort_custom(func(a: int, b: int) -> bool: return deg[a] > deg[b])
	var found: PackedStringArray = PackedStringArray()
	for at: int in order.slice(0, count):
		var bone: String = RagdollShapes.PART_BONES[at % RagdollShapes.PART_COUNT]
		found.append("%d:%s %.1f/%.0f" % [at / RagdollShapes.PART_COUNT, bone.trim_prefix("Bip "), cm[at] / frames, deg[at] / frames])
	return ", ".join(found)


func _sample_parts(ragdoll: RagdollBodies, fighter: int) -> void:
	var parts: PackedInt32Array = ragdoll.parts()
	var found: Array[Transform3D] = ragdoll.body_poses()
	var relieved: bool = false
	for index: int in range(parts.size()):
		var off: Vector2 = RagdollTracking.offset(ragdoll.poses[0], ragdoll.poses[index], found[0], found[index])
		part_cm[fighter * RagdollShapes.PART_COUNT + parts[index]] += off.x
		part_deg[fighter * RagdollShapes.PART_COUNT + parts[index]] += off.y
		relieved = relieved or ragdoll.bodies[index].collision_layer == 0
	relieved_frames += int(relieved)
	teleported_frames += int(not ragdoll._stepped)


func _override_world(ragdolls: Array[RagdollBodies]) -> void:
	for ragdoll: RagdollBodies in ragdolls:
		if options.has("floor"):
			ragdoll.floor_body.collision_layer = 0 if options["floor"] == "off" else RagdollBodies.FLOOR_LAYER
			ragdoll.floor_offset_m = float(options["floor"])
		for body: RigidBody3D in ragdoll.bodies:
			body.gravity_scale = float(options.get("gravity", str(RagdollBodies.GRAVITY_SCALE)))
			if options.has("friction"):
				body.physics_material_override.friction = float(options["friction"])


func _sample(arena: GrapplingArena) -> void:
	var first: RagdollBodies = arena.ragdolls[0]
	var second: RagdollBodies = arena.ragdolls[1]
	var free: PackedByteArray = ContactPairs.free_parts(arena.fighter_a, arena.fighter_b)
	var target_a: Array = RagdollShapes.capsules_at(first.parts(), first.poses, first._size)
	var target_b: Array = RagdollShapes.capsules_at(second.parts(), second.poses, second._size)
	target_cm.append(RagdollShapes.overlap_m(target_a, target_b, free) * 100.0)
	bodies_cm.append(
		RagdollShapes.overlap_m(
			RagdollShapes.capsules_at(first.parts(), first.body_poses(), first._size),
			RagdollShapes.capsules_at(second.parts(), second.body_poses(), second._size), free
		) * 100.0
	)
	# One tick late: the skeletons still show the bodies of the previous step.
	shown_cm.append(
		RagdollShapes.overlap_m(RagdollShapes.world_capsules(arena.fighter_a), RagdollShapes.world_capsules(arena.fighter_b), free) * 100.0
	)
	lowest_cm.append((_lowest_m(target_a + target_b) - arena.fighter_a.global_position.y) * 100.0)
	for ragdoll: RagdollBodies in arena.ragdolls:
		_sample_parts(ragdoll, arena.ragdolls.find(ragdoll))
		if ragdoll._stepped:  # a snapped frame is on its target by construction
			tracking.sample(ragdoll)
			hold_tracking.sample(ragdoll)
		for index: int in range(ragdoll.bodies.size()):
			stretch_cm.append(ragdoll.bodies[index].global_position.distance_to(ragdoll.bone_pose(index).origin) * 100.0)
	_sample_grips(first, second)
	_sample_grips(second, first)


static func _lowest_m(capsules: Array) -> float:
	## Height of the lowest point of world capsules [part, from, to, radius].
	var low: float = INF
	for capsule: Array in capsules:
		low = minf(low, minf((capsule[1] as Vector3).y, (capsule[2] as Vector3).y) - float(capsule[3]))
	return low


func _sample_grips(ragdoll: RagdollBodies, partner: RagdollBodies) -> void:
	## Gap of each fully blended grip of `ragdoll`'s rig, on targets and on bodies.
	for grip: GripPoints.Grip in GripPoints.active(ragdoll.rig.current_clip(), ragdoll.rig.current_position() * 60.0):
		if grip.weight < 1.0:
			continue
		var other: RagdollBodies = ragdoll if grip.on_self else partner
		var wanted: float = _point(ragdoll, ragdoll.poses, grip.own_point).distance_to(_point(other, other.poses, grip.target_point))
		var found: float = _point(ragdoll, ragdoll.body_poses(), grip.own_point).distance_to(
			_point(other, other.body_poses(), grip.target_point)
		)
		if is_finite(wanted) and is_finite(found) and wanted < LimbDepenetration.MAX_GRIP_M:
			grip_target_cm.append(wanted * 100.0)
			grip_bodies_cm.append(found * 100.0)
			if grip.on_self:  # what was measured on the original: a fighter's own hands
				own_target_cm.append(wanted * 100.0)
				own_bodies_cm.append(found * 100.0)


static func _point(ragdoll: RagdollBodies, poses: Array[Transform3D], id: int) -> Vector3:
	## GripPoints.world_point on a set of body poses instead of the skeleton.
	var entry: Dictionary = GripPoints.point(id)
	var at: int = ragdoll.parts().find(RagdollShapes.PART_BONES.find(str(entry.get("bone", ""))))
	if at < 0:
		return Vector3.INF
	var offset: Array = entry["offset_m"]
	return poses[at] * (Vector3(float(offset[0]), -float(offset[1]), -float(offset[2])) * ragdoll._size)


static func _mean(values: PackedFloat32Array) -> float:
	var total: float = 0.0
	for value: float in values:
		total += value
	return total / maxf(values.size(), 1.0)
