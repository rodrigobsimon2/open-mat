class_name RagdollAssembly
extends RefCounted
## Builds the rigid bodies and constraints of one fighter's ragdoll from the
## records of ragdoll_bodies.json (tools/export_ragdoll.py, the original's
## sys/ragd). RagdollBodies owns and drives what is built here.
## Example:
##   var body: RigidBody3D = RagdollAssembly.make_body(record, 1.0, 1 << 10, 1 << 11)
##   RagdollAssembly.join(holder, body, parent_body, record["joint"], 1.0)

static func make_body(record: Dictionary, scale: float, layer: int, mask: int) -> RigidBody3D:
	## A body with the file's mass, inertia, friction and capsules.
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
		body.add_child(make_shape(Vector3(c[0], c[1], c[2]) * scale, Vector3(c[3], c[4], c[5]) * scale, float(c[6]) * scale))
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
	var joint: Joint3D = hinge(record) if hinged else PinJoint3D.new()
	holder.add_child(joint)
	# A hinge turns about its own Z; the file's axis is the frame's first column.
	var turned: Basis = Basis(Vector3.UP, Vector3.BACK, Vector3.RIGHT) if hinged else Basis.IDENTITY
	joint.global_transform = anchor * Transform3D(turned, Vector3.ZERO)
	joint.node_a = joint.get_path_to(parent)
	joint.node_b = joint.get_path_to(child)
	return joint


static func hinge(record: Dictionary) -> HingeJoint3D:
	var joint: HingeJoint3D = HingeJoint3D.new()
	joint.set_flag(HingeJoint3D.FLAG_USE_LIMIT, true)
	joint.set_param(HingeJoint3D.PARAM_LIMIT_LOWER, float(record["min"]))
	joint.set_param(HingeJoint3D.PARAM_LIMIT_UPPER, float(record["max"]))
	return joint

