class_name RagdollAssembly
extends RefCounted
## Builds the rigid bodies and constraints of one fighter's ragdoll from the
## records of ragdoll_bodies.json (tools/export_ragdoll.py, the original's
## sys/ragd). RagdollBodies owns and drives what is built here.
## Example:
##   var body: RigidBody3D = RagdollAssembly.make_body(record, 1.0, 1 << 10, 1 << 11)
##   RagdollAssembly.join(holder, body, parent_body, record["joint"], 1.0)

## Parts (RagdollShapes.PART_BONES) whose socket keeps the file's twist limit
## [0, 0]: the hands, on the wrist bodies. Measured on the running original
## (session3, 06/12/2026, 424 hands in contact, bodies against target +0xfc):
## the hand never turns about the forearm against its wrist body (median 0.0,
## p90 0.9-1.6 degrees) while it bends 5-6 / 19-25 degrees away from the target
## and up to 97 degrees in all (file cone: 45): the twist limit holds, the cone
## does not, and the roll goes through the wrist's hinge. Here, after: 0.1 /
## 0.5 degrees. With the running game's inertia (ragdoll_bodies.json) the lock
## moves the tracking table little: hand, transitions, 9.5 / 30 -> 8.6 / 27
## degrees, forearm 3.3 / 11.5 -> 3.5 / 12.3; the 31 holds within 0.5.
## The clavicles also have [0, 0] in the file but the original's own target
## twists them by up to 14 degrees and its bodies follow: not locked.
const TWIST_LOCKED_PARTS: PackedInt32Array = [21, 22]


static func make_body(record: Dictionary, scale: float, layer: int, mask: int, margin: float = RagdollShapes.SKIN_MARGIN_M) -> RigidBody3D:
	## A body with the file's mass, friction and capsules (`margin` metres
	## thicker, HumanColliders) and the inertia the
	## running game gives it (record["inertia"], tools/export_ragdoll.py
	## RUNNING_INERTIA: 2 to 140 times the file's). Measured 06/12/2026 against
	## the file's tensors, 31 holds, hand median / p90: 11.9 / 27 -> 5.7 / 18
	## degrees (original 3.9 / 20), 2.1 / 4.3 -> 2.3 / 4.6 cm; every group turns
	## less; bodies' overlap 13.1 -> 13.9 cm, as drawn 14.8 -> 14.4.
	var body: RigidBody3D = RigidBody3D.new()
	body.name = str(record["bone"]).replace(" ", "_")
	body.mass = float(record["mass"])
	var inertia: Array = record["inertia"]
	body.inertia = Vector3(inertia[0], inertia[1], inertia[2])
	body.gravity_scale = RagdollBodies.GRAVITY_SCALE
	body.physics_material_override = PhysicsMaterial.new()
	# hkpMaterial of the file: 0.3 on all 27 bodies. Havok combines a pair as
	# sqrt(a * b), Godot as min(a, b): the same for equal values.
	# ponytail: restitution not applied. The file has 0 on 26 bodies and 0.8 on
	# Spine2; Havok's sqrt(a * b) gives 0 for every pair but Spine2-Spine2,
	# Godot would add them and bounce Spine2 off everything.
	body.physics_material_override.friction = float(record["friction"])
	body.can_sleep = false
	body.collision_layer = layer
	body.collision_mask = mask
	body.set_meta("part", RagdollShapes.PART_BONES.find(str(record["bone"])))
	for c: Array in record["capsules"]:
		body.add_child(make_shape(Vector3(c[0], c[1], c[2]) * scale, Vector3(c[3], c[4], c[5]) * scale, (float(c[6]) + margin) * scale))
	return body


static func make_shape(from: Vector3, to: Vector3, radius: float) -> CollisionShape3D:
	## A capsule between two points of the body's frame; a sphere when they coincide.
	var node: CollisionShape3D = CollisionShape3D.new()
	node.position = (from + to) * 0.5
	if from.distance_to(to) < 0.0005:
		var sphere: SphereShape3D = SphereShape3D.new()
		sphere.radius = radius
		node.shape = sphere
		return node
	var capsule: CapsuleShape3D = CapsuleShape3D.new()
	capsule.radius = radius
	capsule.height = from.distance_to(to) + radius * 2.0
	node.shape = capsule
	node.quaternion = Quaternion(Vector3.UP, (to - from).normalized())
	return node


static func frame(columns: Array) -> Basis:
	return Basis(
		Vector3(columns[0][0], columns[0][1], columns[0][2]),
		Vector3(columns[1][0], columns[1][1], columns[1][2]),
		Vector3(columns[2][0], columns[2][1], columns[2][2])
	)


static func join(holder: Node, child: RigidBody3D, parent: RigidBody3D, record: Dictionary, scale: float) -> Joint3D:
	## The file's constraint, added to `holder`. A limited hinge (knee, elbow,
	## the twist halves of calf and forearm, toes) keeps its axis and limits; a
	## ragdoll constraint is a ball socket: measured on the running game
	## (06/12/2026, session3) the ragdoll stays 3-4 cm and 5-7 degrees from a
	## target that leaves the file's cones by up to 2x (head p90 13 degrees
	## off), so those limits are not holding the driven pose.
	## Tried again 06/12/2026 with ConeTwistJoint3D (file cone and twist; the
	## wrist's target carrying the hand's roll, since the hand has twist [0, 0]
	## on it), median / p90 degrees over the 31 holds against ball sockets:
	## hands only: hand 14.3/35 (15.3/39) but forearm 7.8/23 (5.7/19) and, over
	## transitions, forearm 9.1/52 (5.6/26); hands and feet: foot 9.9/28
	## (6.4/18); every joint: head 10/26 (4.3/18), foot 11.5/29. None kept.
	var in_parent: Basis = frame(record["frame_in_parent"])
	var pivot: Array = record["pivot_in_parent"]
	var anchor: Transform3D = parent.global_transform * Transform3D(in_parent, Vector3(pivot[0], pivot[1], pivot[2]) * scale)
	# The limits are measured from the pose in which both frames coincide.
	child.global_transform = anchor * Transform3D(frame(record["frame_in_child"]).inverse(), Vector3.ZERO)
	var hinged: bool = record["kind"] == "hinge"
	var joint: Joint3D = hinge(record) if hinged else socket(int(child.get_meta("part", -1)))
	holder.add_child(joint)
	# A hinge turns about its own Z; the file's axis is the frame's first column.
	var turned: Basis = Basis(Vector3.UP, Vector3.BACK, Vector3.RIGHT) if hinged else Basis.IDENTITY
	joint.global_transform = anchor * Transform3D(turned, Vector3.ZERO)
	joint.node_a = joint.get_path_to(parent)
	joint.node_b = joint.get_path_to(child)
	return joint


static func socket(part: int) -> Joint3D:
	## The joint of a ragdoll constraint: a ball socket, or for
	## TWIST_LOCKED_PARTS one that bends freely and does not turn about its own
	## X, the file frame's twist axis. Example: socket(21) is a ConeTwistJoint3D.
	if part not in TWIST_LOCKED_PARTS:
		return PinJoint3D.new()
	var joint: ConeTwistJoint3D = ConeTwistJoint3D.new()
	joint.set_param(ConeTwistJoint3D.PARAM_SWING_SPAN, PI)
	joint.set_param(ConeTwistJoint3D.PARAM_TWIST_SPAN, 0.0)
	return joint


static func hinge(record: Dictionary) -> HingeJoint3D:
	var joint: HingeJoint3D = HingeJoint3D.new()
	joint.set_flag(HingeJoint3D.FLAG_USE_LIMIT, true)
	joint.set_param(HingeJoint3D.PARAM_LIMIT_LOWER, float(record["min"]))
	joint.set_param(HingeJoint3D.PARAM_LIMIT_UPPER, float(record["max"]))
	return joint

