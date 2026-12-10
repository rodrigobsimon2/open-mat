class_name RagdollBodies
extends Node3D
## One fighter's original ragdoll, simulated: the 27 rigid bodies of sys/ragd
## (RagdollShapes, masses from the file, inertia as the game runs it) chase the animated pose and
## collide with the other fighter's bodies; the skeleton then shows the bodies.
## What the original does (REA ragdoll_drive_probe, 05/12/2026): 0x82ca64b0
## samples the clip, applies the grip IK (static reading; the running game
## showed no such stage, see LimbDepenetration.before_ragdoll), drives a dynamic Havok ragdoll with
## the rigid-body controller (0x82bedf60 -> 0x82648fe8; 0x82be1e48 fills the
## Havok default gains below) and 0x82bec6e0 copies the ragdoll pose back to
## every mapped bone, with no blend weight. Clip events 253/254 switch collision
## off between part groups (ContactPairs).
## Here Jolt stands in for Havok's solver. Hinges and their limits come from
## the file, as does friction (RagdollAssembly; cone limits: see its join());
## the relief of 0x82be4080 is relieve(). Gravity and the mat are on as in the
## original's Havok world (GRAVITY_SCALE, _lay_floor). Not from the original
## yet: self-collision.
## Calibrated 06/12/2026 (tools/measure_ragdoll_tracking.gd) against the
## running original's overlap, 44.8 -> 9.3 cm: Jolt's defaults gave 46.7 ->
## 7.6-7.9 cm, speculative_contact_distance = 0 (project.godot) 9.3-9.9 cm.
## Solver steps, Baumgarte, slop and 120 Hz did not bring the bodies nearer.
## Example:
##   ragdoll.setup(rig, 1 << 10, 1 << 11)
##   ragdoll.drive(delta)   # after the rig was posed, each physics tick
##   ragdoll.show_bodies()  # the skeleton takes the simulated pose
##   ragdoll.restore()      # before the rig samples its clip again

const HIERARCHY_GAIN: float = 0.17
const VELOCITY_DAMPING: float = 0.0
const ACCELERATION_GAIN: float = 1.0
const VELOCITY_GAIN: float = 0.6
const POSITION_GAIN: float = 0.05
const POSITION_MAX_LINEAR: float = 1.4
const POSITION_MAX_ANGULAR: float = 1.8
const SNAP_GAIN: float = 0.1
const SNAP_MAX_LINEAR: float = 0.3
const SNAP_MAX_ANGULAR: float = 0.3
const SNAP_MAX_LINEAR_DISTANCE: float = 0.03
const SNAP_MAX_ANGULAR_DISTANCE: float = 0.1
## A body further than this from its bone was left behind by a cut (new bout,
## re-anchored pair): it is put back on the pose instead of flying there.
const TELEPORT_M: float = 0.4
## 0x82e7744c: a paired technique (action number >= 900098) starts a timer of
## 5 frames during which the gate 0x82b97648 snaps the bodies onto the clip
## with zero velocity (0x82649688) and the clip is shown as sampled.
const SETTLE_FRAMES: int = 5
## Relief of 0x82be4080. Parts of each group (table 0x83333f88: trunk with
## neck and head, left arm, right arm, left leg, right leg), the strain past
## which a group gives way (sys/hkpenet: 7000 and 4000 for every position) and
## for how many frames (counter > 4). Strain is the controller's own output,
## |snap|^2 / snapMax^2 linear plus angular, eased by 10% a frame.
const STRAIN_GROUPS: Array = [
	[1, 10, 11, 12, 13, 14], [15, 17, 19, 21, 25], [16, 18, 20, 22, 26],
	[2, 4, 23, 6, 8], [3, 5, 24, 7, 9],
]
const STRAIN_LIMITS: PackedFloat32Array = [7000.0, 4000.0, 4000.0, 4000.0, 4000.0]
const STRAIN_FRAMES: int = 4
const STRAIN_EASE: float = 0.1
## A limb caught on the wrong side of the other fighter, by distance: a body of
## the group further than CAUGHT_M from its target for more than STRAIN_FRAMES
## frames lets the group through, until every body of it is back within
## FREED_M. Prototype, not read from the original: there a body stays 3-4 cm
## from the target (session3), while here the strain above never reaches
## 4000 on a caught leg (HG221, side control bottom to half guard: summed
## strain 500-1000 with the calf 22-31 cm off, operator 06/12/2026 "a perna
## não está entrando, tá ficando pra fora").
const CAUGHT_M: float = 0.12
const FREED_M: float = 0.04
## The pass also ends once the limb has not come NEARER_M nearer for
## PASS_STALL_FRAMES: on the mat it can stay more than FREED_M off its target
## for good, and the top's leg lay inside the bottom's thigh, 9 cm deep, for
## the whole mount (10/12/2026).
const PASS_STALL_FRAMES: int = 20
const NEARER_M: float = 0.005
## The original's hkpWorld has gravity (0, -9.81, 0) (session3, 06/12/2026).
# ponytail: Godot's default 9.8 stands in for 9.81 (0.1%).
const GRAVITY_SCALE: float = 1.0
## Every playable mat is flat at world y = 0. The plane supports ragdolls
## independently of animation root height and of the visual skin correction.
const FLOOR_LAYER: int = 1 << 12
const FLOOR_OFFSET_M: float = 0.0
## Friction of a body on the mat. The file gives 0.3 to every body; the
## mat's own material in the original was not read. Operator 06/12/2026 on
## the Mac: "ajuste o atrito no solo, parece que eles estão flutuando".
const MAT_FRICTION: float = 1.0
## Bones that keep the clip's own rotation against their parent when the
## skeleton is put on the bodies; their place still comes from the body.
## Operator 06/12/2026 on the Mac: "as mãos parecem muito soltas e moles".
## The hand bodies swing off the clip by 19-25 degrees p90 in holds (the
## original too: 5-6 / 19-25, cone up to 97) and 73-94 p90 in transitions
## here; drawn, the wrist read as limp. The bodies still collide as before.
## Cost, measure_ragdoll_tracking.gd over the 31 holds, median overlap of the
## skeletons as drawn: 14.4 cm on the bodies, 16.2 at half, 18.0 all clip (the
## hands sink further into the other fighter).
const CLIP_ROTATION_BONES: PackedStringArray = ["Bip L Hand", "Bip R Hand"]
## Share of the clip's rotation in those bones; the rest is the body's.
const CLIP_ROTATION_WEIGHT: float = 1.0

var rig: FighterRig = null
var bodies: Array[RigidBody3D] = []
var poses: Array[Transform3D] = []  # the bone pose each body chased in the last drive()
var floor_body: StaticBody3D = null
var floor_offset_m: float = FLOOR_OFFSET_M  # world height of the plane
var _bones: PackedInt32Array = PackedInt32Array()
var _parents: PackedInt32Array = PackedInt32Array()
var _targets: Array[Transform3D] = []
var _target_speeds: Array[Vector3] = []  # linear, angular per body
var _shown: Array = []  # [bone, rotation] restored before the next sample
var _driven_frame: int = -1
var _skeleton: Skeleton3D = null
var _size: float = 0.0
var _stepped: bool = false
var _stress: PackedFloat32Array = PackedFloat32Array()  # eased strain per body
var _strained: PackedInt32Array = [0, 0, 0, 0, 0]  # frames over the limit, per group
var _caught: PackedInt32Array = [0, 0, 0, 0, 0]  # frames a body of the group was CAUGHT_M off
var _passing: PackedByteArray = [0, 0, 0, 0, 0]  # the group is going through by distance
var _nearest: PackedFloat32Array = [0.0, 0.0, 0.0, 0.0, 0.0]  # nearest to its target while passing
var _stalled: PackedInt32Array = [0, 0, 0, 0, 0]  # frames passing without getting nearer
var _layer: int = 0
var _mask: int = 0
var _settle: int = 0
var _technique: int = -1
var _seam: bool = false  # the technique's first pose is still blending in
var _free: PackedByteArray = PackedByteArray()  # pairs excepted so far


static func step_fighters(
	parent: Node, ragdolls: Array[RagdollBodies], first: FighterRig, second: FighterRig, delta: float,
	technique: int = 0
) -> void:
	## Build (once, into `ragdolls`) and step the two fighters' ragdolls.
	## `technique` numbers the paired technique being played: a new one snaps
	## both ragdolls to the clip for SETTLE_FRAMES.
	if ragdolls.is_empty():
		ragdolls.append_array([RagdollBodies.new(), RagdollBodies.new()])
		parent.add_child(ragdolls[0])
		parent.add_child(ragdolls[1])
	for fighter: FighterRig in [first, second]:
		if fighter.twist_bones != null:  # the wrist and ankle bodies chase the rolled bones
			fighter.twist_bones.apply(true, false)
	ragdolls[0].setup(first, 1 << 10, 1 << 11)
	if ragdolls[1].setup(second, 1 << 11, 1 << 10):
		ragdolls[0]._free.clear()  # its exceptions named the bodies just replaced
	for ragdoll: RagdollBodies in ragdolls:
		ragdoll.settle_for(technique, ragdoll.rig.pose_blend.active())
	step_pair(ragdolls[0], ragdolls[1], delta)


func settle_for(technique: int, blending: bool) -> void:
	## Arm the snap of a new technique (SETTLE_FRAMES) and hold it while the
	## technique's first pose is still `blending` in. How the original joins a
	## technique's clip to the hold was not read (inference: no blend, hence
	## its snap); here the seam (median 12 cm, p90 28) closes over a 16-frame pose
	## blend that dragged dynamic bodies through the partner and left them on
	## the wrong side for the rest of the transition. Measured 06/12/2026 over
	## 44 transitions (measure_ragdoll_tracking.gd transitions=3), stepped
	## frames, p90 degrees: forearm 31 -> 20, upper arm 22 -> 13, hand 94 -> 73;
	## overlap as drawn median 5.1 -> 5.1 cm, p90 16 -> 20. Snapping through
	## the blend into the hold as well drew p90 37 cm of overlap: not kept.
	## Example: settle_for(serial, rig.pose_blend.active()) before each drive().
	if _technique != technique:
		_technique = technique
		_settle = SETTLE_FRAMES
		_seam = true
	_seam = _seam and blending
	if _seam:
		_settle = maxi(_settle, 2)  # drive() counts one down before it looks


static func set_twist(rigs: Array[FighterRig], spread: bool, shown: bool = false) -> void:
	## The ragdoll and the grip IK work on the clip's own limb rotations: take
	## the roll back from the twist bones before them (false) and spread it
	## again after (true). Hinges read the roll as the knee leaving its axis.
	## `shown`: the ragdolls stepped this tick, the wrist and ankle bones are
	## where step_fighters() left them (on the bodies) and keep that.
	for fighter: FighterRig in rigs:
		if fighter.twist_bones != null and spread:
			fighter.twist_bones.apply(not shown)
		elif fighter.twist_bones != null:
			fighter.twist_bones.restore()


static func restore_all(ragdolls: Array[RagdollBodies]) -> void:
	for ragdoll: RagdollBodies in ragdolls:
		ragdoll.restore()


static func step_pair(first: RagdollBodies, second: RagdollBodies, delta: float) -> void:
	## One physics tick for both fighters, after both rigs were posed.
	first.set_free_parts(second, ContactPairs.free_parts(first.rig, second.rig))
	first.drive(delta)
	second.drive(delta)
	first.show_bodies()
	second.show_bodies()


func setup(fighter: FighterRig, layer: int, mask: int) -> bool:
	## Build the bodies on the rig's current pose. `layer`/`mask`: this
	## fighter's collision bit and the other fighter's. Safe to call every
	## tick: it rebuilds only when the rig got another skeleton or size, and
	## then returns true.
	var size: float = fighter.skeleton.global_basis.get_scale().x
	if _skeleton == fighter.skeleton and is_equal_approx(size, _size):
		return false
	_clear()
	_skeleton = fighter.skeleton
	_size = size
	rig = fighter
	_layer = layer
	_mask = mask | FLOOR_LAYER
	top_level = true
	global_transform = Transform3D.IDENTITY
	var records: Array = JSON.parse_string(FileAccess.get_file_as_string(RagdollShapes.BODIES_PATH))
	var scale: float = size
	for record: Dictionary in records:
		_bones.append(rig.skeleton.find_bone(str(record["bone"])))
		_parents.append(_index_of(records, str(record["parent"])))
		bodies.append(RagdollAssembly.make_body(record, scale, layer, _mask, HumanColliders.margin_m(rig, RagdollShapes.PART_BONES.find(str(record["bone"])))))
		add_child(bodies.back())
	_lay_floor()
	poses.resize(bodies.size())
	_targets.resize(bodies.size())
	_target_speeds.resize(bodies.size() * 2)
	_stress.resize(bodies.size())
	_stress.fill(0.0)
	for index: int in range(bodies.size()):
		if _parents[index] >= 0:
			RagdollAssembly.join(self, bodies[index], bodies[_parents[index]], (records[index] as Dictionary)["joint"], scale)
	teleport()
	return true


func _clear() -> void:
	restore()
	for child: Node in get_children():
		remove_child(child)
		child.queue_free()
	bodies.clear()
	poses.clear()
	_free.clear()
	_bones.clear()
	_parents.clear()
	_shown.clear()


static func _index_of(records: Array, bone: String) -> int:
	for index: int in range(records.size()):
		if str((records[index] as Dictionary)["bone"]) == bone:
			return index
	return -1


func _lay_floor() -> void:
	## The mat under this fighter's bodies. Gravity alone moved no group by more
	## than 1.5 cm (hand 2.9 -> 4.4): the joints to the keyframed root carry it.
	floor_body = StaticBody3D.new()
	floor_body.collision_layer = FLOOR_LAYER
	floor_body.collision_mask = 0
	floor_body.physics_material_override = mat_material()
	var plane: CollisionShape3D = CollisionShape3D.new()
	plane.shape = WorldBoundaryShape3D.new()
	floor_body.add_child(plane)
	add_child(floor_body)


static func mat_material() -> PhysicsMaterial:
	## The mat's grip on skin and cloth (MAT_FRICTION). `rough`: Godot takes
	## the larger of the two frictions instead of the smaller, so the mat's
	## wins over the bodies' 0.3. Example: floor.physics_material_override = mat_material()
	var material: PhysicsMaterial = PhysicsMaterial.new()
	material.friction = MAT_FRICTION
	material.rough = true
	return material


func parts() -> PackedInt32Array:
	## RagdollShapes part number of each body, in `bodies` order.
	var numbers: PackedInt32Array = PackedInt32Array()
	for body: RigidBody3D in bodies:
		numbers.append(int(body.get_meta("part")))
	return numbers


func body_poses() -> Array[Transform3D]:
	## World pose of each body as simulated, in `bodies` order.
	var found: Array[Transform3D] = []
	for body: RigidBody3D in bodies:
		found.append(body.global_transform)
	return found


func bone_pose(index: int) -> Transform3D:
	## World pose of body `index`'s bone on the rig, without scale.
	var pose: Transform3D = rig.skeleton.global_transform * rig.skeleton.get_bone_global_pose(_bones[index])
	return Transform3D(pose.basis.orthonormalized(), pose.origin)


func teleport() -> void:
	## Put every body on its bone, at rest.
	for index: int in range(bodies.size()):
		var pose: Transform3D = bone_pose(index)
		var rid: RID = bodies[index].get_rid()
		PhysicsServer3D.body_set_state(rid, PhysicsServer3D.BODY_STATE_TRANSFORM, pose)
		PhysicsServer3D.body_set_state(rid, PhysicsServer3D.BODY_STATE_LINEAR_VELOCITY, Vector3.ZERO)
		PhysicsServer3D.body_set_state(rid, PhysicsServer3D.BODY_STATE_ANGULAR_VELOCITY, Vector3.ZERO)
		bodies[index].global_transform = pose
		_targets[index] = Transform3D()  # filled by the first drive
		_target_speeds[index * 2] = Vector3.ZERO
		_target_speeds[index * 2 + 1] = Vector3.ZERO
	_stress.fill(0.0)
	_driven_frame = -1


func drive(delta: float) -> void:
	## Set each body's velocity so it chases the rig's pose (rigid-body
	## controller with the original gains). Call once per physics tick.
	if delta <= 0.0:
		return
	_settle = maxi(_settle - 1, 0)
	_stepped = _settle == 0 and _driven_frame == Engine.get_physics_frames() - 1 and lag_m() <= TELEPORT_M
	if not _stepped:
		teleport()
	if floor_body != null and not is_equal_approx(floor_body.global_position.y, floor_offset_m):
		floor_body.global_position = Vector3(0.0, floor_offset_m, 0.0)
	for index: int in range(bodies.size()):  # parents first: _goal() reads the parent's pose
		poses[index] = bone_pose(index)
		_drive_body(index, poses[index], delta)
	relieve()
	_driven_frame = Engine.get_physics_frames()


func lag_m() -> float:
	## Furthest any body is from its bone.
	var worst: float = 0.0
	for index: int in range(bodies.size()):
		worst = maxf(worst, bodies[index].global_position.distance_to(bone_pose(index).origin))
	return worst


func _drive_body(index: int, pose: Transform3D, delta: float) -> void:
	## hkaKeyFrameHierarchyUtility::applyKeyFrame as the game runs it
	## (0x82648fe8, read from the instructions 05/12/2026): the centre of mass
	## is driven; the position term chases the hierarchy-blended pose
	## (0x82648c10), the snap term the pure animated one.
	var body: RigidBody3D = bodies[index]
	var centre: Vector3 = PhysicsServer3D.body_get_direct_state(body.get_rid()).center_of_mass_local
	var goal: Transform3D = _goal(index, pose)
	if not _stepped:  # just teleported: the clip has no velocity yet
		_targets[index] = Transform3D(goal.basis, goal * centre)
	var speed: Vector3 = (goal * centre - _targets[index].origin) / delta
	var spin: Vector3 = turn_between(_targets[index].basis, goal.basis) / delta
	var at: Vector3 = body.global_transform * centre
	if index == 0:  # 0x82bedf60: drive mask 1, the root alone is keyframed hard (0x82605398)
		body.linear_velocity = (pose * centre - at) / delta
		body.angular_velocity = turn_between(body.global_basis, pose.basis) / delta
		return
	var linear: Vector3 = chase_position(
		body.linear_velocity, speed, _target_speeds[index * 2], (goal * centre - at) / delta, POSITION_MAX_LINEAR
	)
	var angular: Vector3 = chase_position(
		body.angular_velocity, spin, _target_speeds[index * 2 + 1],
		turn_between(body.global_basis, goal.basis) / delta, POSITION_MAX_ANGULAR
	)
	var snap: Vector3 = ((pose * centre - at) / delta - linear) * SNAP_GAIN
	var turn: Vector3 = (turn_between(body.global_basis, pose.basis) / delta - angular) * SNAP_GAIN
	var strain: float = snap.length_squared() / (SNAP_MAX_LINEAR * SNAP_MAX_LINEAR)
	strain += turn.length_squared() / (SNAP_MAX_ANGULAR * SNAP_MAX_ANGULAR)
	_stress[index] += (strain - _stress[index]) * STRAIN_EASE
	body.linear_velocity = linear + limit_snap(snap, SNAP_MAX_LINEAR, SNAP_MAX_LINEAR_DISTANCE * SNAP_GAIN / delta)
	body.angular_velocity = angular + limit_snap(turn, SNAP_MAX_ANGULAR, SNAP_MAX_ANGULAR_DISTANCE * SNAP_GAIN / delta)
	_targets[index] = Transform3D(goal.basis, goal * centre)
	_target_speeds[index * 2] = speed
	_target_speeds[index * 2 + 1] = spin


func _goal(index: int, pose: Transform3D) -> Transform3D:
	## The pose to reach: HIERARCHY_GAIN of the way from the model-space pose to
	## the pose carried by the parent's actual body.
	var parent: int = _parents[index]
	if parent < 0:
		return pose
	var carried: Transform3D = bodies[parent].global_transform * (poses[parent].affine_inverse() * pose)
	return pose.interpolate_with(carried, HIERARCHY_GAIN)


static func chase_position(
	velocity: Vector3, target_speed: Vector3, previous_target_speed: Vector3, closing: Vector3,
	position_max: float
) -> Vector3:
	## A body's velocity after the acceleration, velocity and position gains.
	## `closing` is the error to the blended pose over the step.
	## Example: at rest, 3 cm from a still target at 60 Hz -> 0.05 * 1.8 = 0.09 m/s.
	var result: Vector3 = velocity * (1.0 - VELOCITY_DAMPING)
	result += (target_speed - previous_target_speed) * ACCELERATION_GAIN
	result += (target_speed - result) * VELOCITY_GAIN
	return result + ((closing - result) * POSITION_GAIN).limit_length(position_max)


static func limit_snap(snap: Vector3, snap_max: float, snap_reach: float) -> Vector3:
	## The snap term as applied: capped at `snap_max` and, past `snap_reach`
	## (snapMaxDistance * snapGain / dt), fading as 1/length.
	## Example: limit_snap(Vector3(6, 0, 0), 0.3, 0.18) -> (0.009, 0, 0).
	if snap.length() <= snap_max:
		return snap
	if snap.length() < snap_reach:
		return snap * (snap_max / snap.length())
	return snap * (snap_max * snap_reach / snap.length_squared())


static func chase(
	velocity: Vector3, target_speed: Vector3, previous_target_speed: Vector3, closing: Vector3,
	snap_closing: Vector3, position_max: float, snap_max: float, snap_reach: float
) -> Vector3:
	## New velocity of a body: chase_position() plus the limited snap towards
	## the animated pose (`snap_closing`, its error over the step).
	## Example: at rest, 3 cm from a still target at 60 Hz -> 0.09 + 0.171 m/s.
	var base: Vector3 = chase_position(velocity, target_speed, previous_target_speed, closing, position_max)
	return base + limit_snap((snap_closing - base) * SNAP_GAIN, snap_max, snap_reach)


func relieve() -> void:
	## 0x82be4080: a group whose summed strain stays over its limit for more
	## than STRAIN_FRAMES frames stops colliding until the strain is back
	## under it (the game flips bit 30 of the bodies' filter word; that this
	## means "no collision with the other fighter" is inference). It is what
	## frees a limb caught on the wrong side of the other body.
	for group: int in range(STRAIN_GROUPS.size()):
		var total: float = 0.0
		for body: RigidBody3D in bodies:
			if int(body.get_meta("part")) in (STRAIN_GROUPS[group] as Array):
				total += _stress[bodies.find(body)]
		_strained[group] = _strained[group] + 1 if total > STRAIN_LIMITS[group] else 0
		var gives_way: bool = _strained[group] > STRAIN_FRAMES or _passes_through(group)
		for body: RigidBody3D in bodies:
			if int(body.get_meta("part")) in (STRAIN_GROUPS[group] as Array):
				body.collision_layer = 0 if gives_way else _layer
				body.collision_mask = FLOOR_LAYER if gives_way else _mask


func _passes_through(group: int) -> bool:
	## CAUGHT_M / FREED_M: a limb held off its target goes through the other fighter.
	var farthest: float = group_distance(group)
	_caught[group] = _caught[group] + 1 if farthest > CAUGHT_M else 0
	if _passing[group] == 0:
		if _caught[group] > STRAIN_FRAMES:
			_passing[group] = 1
			_nearest[group] = farthest
			_stalled[group] = 0
	elif farthest < FREED_M or _pass_stalled(group, farthest):
		_passing[group] = 0
		_caught[group] = 0
	return _passing[group] == 1


func _pass_stalled(group: int, farthest: float) -> bool:
	if farthest < _nearest[group] - NEARER_M:
		_nearest[group] = farthest
		_stalled[group] = 0
		return false
	_stalled[group] += 1
	return _stalled[group] > PASS_STALL_FRAMES


func group_distance(group: int) -> float:
	## Largest distance, in metres, of a body of the group from the pose it chases.
	var farthest: float = 0.0
	for index: int in range(mini(bodies.size(), poses.size())):
		if int(bodies[index].get_meta("part")) in (STRAIN_GROUPS[group] as Array):
			farthest = maxf(farthest, bodies[index].global_position.distance_to(poses[index].origin))
	return farthest


static func turn_between(from: Basis, to: Basis) -> Vector3:
	## The game's rotation error (0x82648848): axis times 2 sin(angle / 2) of
	## the shortest turn from `from` to `to`, world axes.
	var turn: Quaternion = (to.get_rotation_quaternion() * from.get_rotation_quaternion().inverse()).normalized()
	if turn.w < 0.0:
		turn = -turn
	return Vector3(turn.x, turn.y, turn.z) * 2.0


func set_free_parts(other: RagdollBodies, free: PackedByteArray) -> void:
	## Let the part pairs flagged in `free[own part * 27 + other part]` pass
	## through each other (ContactPairs.free_parts) and restore the rest.
	if free == _free:
		return  # the usual tick: the clips' events did not change
	for body: RigidBody3D in bodies:
		for partner: RigidBody3D in other.bodies:
			var pair: int = int(body.get_meta("part")) * RagdollShapes.PART_COUNT + int(partner.get_meta("part"))
			var was_free: bool = pair < _free.size() and _free[pair] == 1
			if free[pair] == 1 and not was_free:
				body.add_collision_exception_with(partner)
			elif free[pair] == 0 and was_free:
				body.remove_collision_exception_with(partner)
	_free = free


func show_bodies() -> void:
	## Put every mapped bone on its body, place and rotation (0x82bec6e0: no
	## blend; the game's read-back buffer +0xf8 holds a position per bone and
	## the bodies match it to 0.3-1.7 cm). Turning the bones only drew a
	## skeleton with twice the bodies' overlap (817 against 413 cm, 06/12/2026).
	## Call after drive(); skipped on a tick that began with a teleport.
	if not _stepped:
		return
	var skeleton: Skeleton3D = rig.skeleton
	var to_skeleton: Transform3D = skeleton.global_transform.affine_inverse()
	for index: int in range(bodies.size()):
		var bone: int = _bones[index]
		var parent: int = skeleton.get_bone_parent(bone)
		var frame: Transform3D = to_skeleton
		if parent >= 0:
			frame = skeleton.get_bone_global_pose(parent).affine_inverse() * to_skeleton
		_shown.append([bone, skeleton.get_bone_pose_rotation(bone), skeleton.get_bone_pose_position(bone)])
		var basis: Basis = (frame.basis.orthonormalized() * bodies[index].global_basis).orthonormalized()
		var turned: Quaternion = basis.get_rotation_quaternion()
		if keeps_clip_rotation(skeleton.get_bone_name(bone)):
			turned = turned.slerp(skeleton.get_bone_pose_rotation(bone), CLIP_ROTATION_WEIGHT)
		skeleton.set_bone_pose_rotation(bone, turned)
		skeleton.set_bone_pose_position(bone, frame * bodies[index].global_position)


static func keeps_clip_rotation(bone_name: String) -> bool:
	## True for the bones drawn with the clip's wrist (CLIP_ROTATION_BONES).
	## Example: keeps_clip_rotation("Bip L Hand") -> true
	return CLIP_ROTATION_BONES.has(bone_name)


func restore() -> void:
	## Give the bones back the clip's own pose (a held pose is not sampled again).
	if _shown.is_empty():
		return
	for at: int in range(_shown.size() - 1, -1, -1):
		rig.skeleton.set_bone_pose_rotation(_shown[at][0], _shown[at][1])
		rig.skeleton.set_bone_pose_position(_shown[at][0], _shown[at][2])
	_shown.clear()

