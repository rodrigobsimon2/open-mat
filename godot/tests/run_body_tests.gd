extends SceneTree
## Original cylinder collision (`0x82d6bc68`, `0x82d691a8`), paired link disable
## (`0x82ba8618` -> `0x82754e60`), 16-frame link blend window (`+0x6c40`), and
## pose-blend cost.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_cylinder_collision()
	_test_referee_paths()
	_test_twist_split()
	_test_twist_bones_on_rig()
	_test_hand_poses()
	_test_limb_depenetration()
	_test_original_shapes()
	_test_ragdoll_controller()
	_test_twist_restore()
	_test_shadow_budget()
	_test_mat_give()
	_test_contact_shade()
	_test_render_budget()
	_test_pose_blend_keeps_its_side()
	await _test_arena()
	print("Godot body tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_twist_split() -> void:
	var axis: Vector3 = Vector3.RIGHT
	var roll: Quaternion = Quaternion(axis, 0.6)
	var swing: Quaternion = Quaternion(Vector3.UP, 0.4)
	_expect(TwistBones.twist_about(roll, axis).is_equal_approx(roll), "a pure roll is all twist")
	_expect(
		TwistBones.twist_about(swing, axis).is_equal_approx(Quaternion.IDENTITY),
		"a pure swing has no twist"
	)
	_expect(
		TwistBones.twist_about(swing * roll, axis).is_equal_approx(roll),
		"swing then roll: the roll is recovered"
	)


func _test_twist_bones_on_rig() -> void:
	# The twist bones take half of the limb roll and nothing keyed moves in the world.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	var skeleton: Skeleton3D = rig.skeleton
	_expect(rig.twist_bones != null and rig.twist_bones.link_count() == 9, "nine twist links found")
	var hand: int = skeleton.find_bone("Bip L Hand")
	var twist: int = skeleton.find_bone("Bip L ForeTwist")
	var upper: int = skeleton.find_bone("Bip L UpperArm")
	var forearm: int = skeleton.find_bone("Bip L Forearm")
	var hand_rest: Quaternion = skeleton.get_bone_rest(hand).basis.get_rotation_quaternion()
	var axis: Vector3 = skeleton.get_bone_rest(hand).origin.normalized()
	var upper_axis: Vector3 = (
		skeleton.get_bone_rest(skeleton.find_bone("Bip L UpArmTwis")).origin.normalized()
	)
	skeleton.set_bone_pose_rotation(hand, Quaternion(axis, 1.2) * hand_rest)
	skeleton.set_bone_pose_rotation(
		upper,
		skeleton.get_bone_rest(upper).basis.get_rotation_quaternion() * Quaternion(upper_axis, 0.8)
	)
	var hand_before: Transform3D = skeleton.get_bone_global_pose(hand)
	var forearm_before: Transform3D = skeleton.get_bone_global_pose(forearm)
	for _frame: int in range(4):
		rig.twist_bones.apply()  # a held pose must not be twisted again
	var hand_after: Transform3D = skeleton.get_bone_global_pose(hand)
	var forearm_after: Transform3D = skeleton.get_bone_global_pose(forearm)
	_expect(
		hand_after.origin.distance_to(hand_before.origin) < 0.0005,
		"the hand stays where the clip put it"
	)
	_expect(
		(
			hand_after.basis.get_rotation_quaternion().angle_to(
				hand_before.basis.get_rotation_quaternion()
			)
			< 0.002
		),
		"and keeps its orientation, also after repeated frames"
	)
	_expect(
		(
			forearm_after.origin.distance_to(forearm_before.origin) < 0.0005
			and (
				forearm_after.basis.get_rotation_quaternion().angle_to(
					forearm_before.basis.get_rotation_quaternion()
				)
				< 0.002
			)
		),
		"the forearm stays put when the upper arm roll is shared"
	)
	var twist_roll: Quaternion = (
		skeleton.get_bone_rest(twist).basis.get_rotation_quaternion().inverse()
		* skeleton.get_bone_pose_rotation(twist)
	)
	# The original's target (+0xfc, session3): the wrist carries all of the hand's roll.
	_expect(
		absf(twist_roll.get_angle() - 1.2) < 0.01,
		"the forearm twist bone takes all of the hand roll (%.2f rad)" % twist_roll.get_angle()
	)
	var upper_twist: int = skeleton.find_bone("Bip L UpArmTwis")
	var upper_roll: Quaternion = (
		skeleton.get_bone_pose_rotation(upper_twist)
		* skeleton.get_bone_rest(upper_twist).basis.get_rotation_quaternion().inverse()
	)
	_expect(
		absf(upper_roll.get_angle() - 0.4) < 0.01,
		"the upper arm twist bone takes half of the arm roll (%.2f rad)" % upper_roll.get_angle()
	)
	# The ragdoll's order: wrist and ankle before it steps, the others after.
	rig.twist_bones.restore()
	rig.twist_bones.apply(true, false)
	var upper_rest: Quaternion = skeleton.get_bone_rest(upper_twist).basis.get_rotation_quaternion()
	_expect(
		skeleton.get_bone_pose_rotation(upper_twist).is_equal_approx(upper_rest)
		and not skeleton.get_bone_pose_rotation(twist).is_equal_approx(skeleton.get_bone_rest(twist).basis.get_rotation_quaternion()),
		"apply(true, false) rolls the wrist and leaves the upper arm's twist bone"
	)
	var wrist_rolled: Quaternion = skeleton.get_bone_pose_rotation(twist)
	skeleton.set_bone_pose_rotation(hand, hand_rest)  # as when the ragdoll puts the bone on its body
	rig.twist_bones.apply(false, true)
	_expect(
		skeleton.get_bone_pose_rotation(twist).is_equal_approx(wrist_rolled)
		and not skeleton.get_bone_pose_rotation(upper_twist).is_equal_approx(upper_rest),
		"apply(false, true) spreads the others and keeps the wrist where the ragdoll left it"
	)
	rig.free()


func _test_hand_poses() -> void:
	_expect(
		HandPoses.event_side("L", false) == 1 and HandPoses.event_side("R", false) == 0,
		"event side 1 is the left hand"
	)
	_expect(HandPoses.event_side("L", true) == 0, "mirrored clips swap the hands")
	var events: Array = [
		{"kind": 52, "frame": 0, "a": 1, "b": 10, "c": 12},
		{"kind": 52, "frame": 25, "a": 1, "b": 25, "c": 13},
		{"kind": 52, "frame": 0, "a": 0, "b": 2, "c": 12},
		{"kind": 18, "frame": 0, "a": 1, "b": 99, "c": 0},
	]
	_expect(
		int(HandPoses.pose_event(events, 10.0, 1)["b"]) == 10, "before the second event: first pose"
	)
	_expect(int(HandPoses.pose_event(events, 30.0, 1)["b"]) == 25, "after it: the later pose")
	_expect(HandPoses.pose_event(events, 30.0, 3).is_empty(), "no event for another side value")
	_expect(
		HandPoses.pose("L", 25).size() == 15 and HandPoses.pose("R", 2).size() == 15,
		"poses key the 15 finger bones"
	)
	_expect(HandPoses.pose("L", 999).is_empty(), "unknown pose id: nothing")
	_expect(
		HandPoses.grappling_pose(2) == 1 and HandPoses.grappling_pose(21) == 21,
		"the striking fist becomes the open hand; grips stay"
	)
	# LD000_00_A (armbar hold): right hand pose 2 (shown as 1), left hand pose 21, 10 frames.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	var finger: int = rig.skeleton.find_bone("Bip L Finger11")
	var rest: Quaternion = rig.skeleton.get_bone_rest(finger).basis.get_rotation_quaternion()
	rig.play_clip("LD000_00_A", true, 0.0)
	for _frame: int in range(20):
		rig.advance_pose(1.0 / 60.0)
	var wanted: Quaternion = HandPoses.pose("L", 21)["Bip L Finger11"]
	var shown: Quaternion = rig.skeleton.get_bone_pose_rotation(finger)
	_expect(shown.angle_to(wanted) < 0.03, "armbar hold: left fingers reach original pose 21")
	_expect(
		shown.angle_to(rest) > 0.2,
		"and are no longer the open rest hand (%.2f rad)" % shown.angle_to(rest)
	)
	var right_finger: int = rig.skeleton.find_bone("Bip R Finger11")
	_expect(
		(
			rig.skeleton.get_bone_pose_rotation(right_finger).angle_to(
				HandPoses.pose("R", 1)["Bip R Finger11"]
			)
			< 0.03
		),
		"right hand shows the open hand instead of the fist"
	)
	rig.free()


func _test_limb_depenetration() -> void:
	var pairs: Array[Vector2i] = ContactPairs.active_pairs(
		[
			{"kind": 253, "frame": 0, "a": 31, "b": 27},
			{"kind": 253, "frame": 0, "a": 17, "b": 0},
			{"kind": 254, "frame": 10, "a": 17},
		],
		12.0
	)
	_expect(pairs == [Vector2i(31, 27)], "event 253 keeps its second group; 254 restores only its own (%s)" % str(pairs))
	var elbow: Vector3 = LimbDepenetration.bend(
		Vector3.ZERO, Vector3(0.3, 0.1, 0.0), Vector3(0.5, 0.0, 0.0), 0.3, 0.3
	)
	_expect(
		(
			is_equal_approx(elbow.length(), 0.3)
			and is_equal_approx(elbow.distance_to(Vector3(0.5, 0.0, 0.0)), 0.3)
			and elbow.y > 0.0
		),
		"two-bone bend keeps both lengths and the hinted side (%s)" % elbow
	)

func _test_original_shapes() -> void:
	# Groups of events 253/254 name body parts (tables 0x83334158, 0x83333f18).
	_expect(ContactPairs.parts_of(28, false) == PackedInt32Array([2, 4, 23, 6, 8]), "group 28 is the left leg: thigh, calf, ankle, foot, toe")
	_expect(ContactPairs.parts_of(28, true) == PackedInt32Array([3, 5, 24, 7, 9]), "mirrored, group 28 is the right leg (0x821502c0)")
	_expect(ContactPairs.parts_of(30, false) == PackedInt32Array([15, 17, 19, 25, 21]), "group 30 is the left arm")
	_expect(ContactPairs.parts_of(9, false) == PackedInt32Array([19]) and RagdollShapes.PART_BONES[19] == "Bip L Forearm", "single group 9 is the left forearm")
	_expect(ContactPairs.parts_of(0, false).size() == 27 and ContactPairs.parts_of(40, false).is_empty(), "group 0 is every part; unknown groups name none")
	var capsules: Array = RagdollShapes.local_capsules()
	_expect(capsules.size() == 65, "sys/ragd: 65 capsules and spheres on 27 bodies (%d)" % capsules.size())
	var near: Array = [0, Vector3.ZERO, Vector3.ZERO, 0.1]
	var far: Array = [1, Vector3(0.15, 0.0, 0.0), Vector3(0.15, 1.0, 0.0), 0.1]
	_expect(is_equal_approx(RagdollShapes.depth_m(near, far), 0.05), "two 0.1 m shapes 0.15 m apart sink 5 cm")
	var free: PackedByteArray = PackedByteArray()
	free.resize(RagdollShapes.PART_COUNT * RagdollShapes.PART_COUNT)
	_expect(is_equal_approx(RagdollShapes.overlap_m([near], [far], free), 0.05), "a colliding pair counts")
	free[0 * RagdollShapes.PART_COUNT + 1] = 1
	_expect(RagdollShapes.overlap_m([near], [far], free) == 0.0, "a pair the clip frees does not")


func _test_ragdoll_controller() -> void:
	# hkaKeyFrameHierarchyUtility::applyKeyFrame as read at 0x82648fe8.
	var still: Vector3 = RagdollBodies.chase(Vector3.ZERO, Vector3.ZERO, Vector3.ZERO, Vector3(1.8, 0, 0), Vector3(1.8, 0, 0), 1.4, 0.3, 0.18)
	_expect(is_equal_approx(still.x, 0.09 + 0.171), "3 cm off a still target at 60 Hz: position 0.09 then snap 0.171 m/s (%.3f)" % still.x)
	var moving: Vector3 = RagdollBodies.chase(Vector3.ZERO, Vector3(1, 0, 0), Vector3(1, 0, 0), Vector3(1, 0, 0), Vector3(1, 0, 0), 1.4, 0.3, 0.18)
	_expect(is_equal_approx(moving.x, 0.6 + 0.02 + 0.038), "a body at rest takes 60%% of the clip's speed, then the gains on what is left (%.3f)" % moving.x)
	var far: Vector3 = RagdollBodies.chase(Vector3.ZERO, Vector3.ZERO, Vector3.ZERO, Vector3(60, 0, 0), Vector3(60, 0, 0), 1.4, 0.3, 0.18)
	_expect(is_equal_approx(far.x, 1.4 + 0.3 * 0.18 / 5.86), "a metre away: position clamped to 1.4, snap fades as 1/length (%.4f)" % far.x)
	var quarter: Vector3 = RagdollBodies.turn_between(Basis.IDENTITY, Basis(Vector3.UP, PI * 0.5))
	_expect(quarter.is_equal_approx(Vector3.UP * 2.0 * sin(PI * 0.25)), "rotation error is axis * 2 sin(angle / 2) (%s)" % quarter)
	var faded: Vector3 = RagdollBodies.limit_snap(Vector3(6, 0, 0), 0.3, 0.18)
	_expect(is_equal_approx(faded.x, 0.009), "a snap far past its reach fades as 1/length (%.4f)" % faded.x)
	var knee: HingeJoint3D = RagdollAssembly.hinge({"min": -1.1868, "max": 1.3963})
	_expect(is_equal_approx(knee.get_param(HingeJoint3D.PARAM_LIMIT_UPPER), 1.3963), "the knee keeps the file's hinge limits")
	knee.free()
	_test_ragdoll_assembly()
	var seam: RagdollBodies = RagdollBodies.new()
	seam.settle_for(7, true)
	for _i: int in range(12):  # longer than SETTLE_FRAMES: the technique's first pose is still blending in
		seam.settle_for(7, true)
		seam.drive(1.0 / 60.0)
	_expect(seam._settle >= 1, "the snap of a new technique lasts while its pose blends in (%d)" % seam._settle)
	seam.settle_for(7, false)
	seam.drive(1.0 / 60.0)
	seam.settle_for(7, true)  # a later blend of the same technique (into the hold) does not snap
	seam.drive(1.0 / 60.0)
	_expect(seam._settle == 0, "and ends with the blend; the blend into the hold does not snap again (%d)" % seam._settle)
	seam.free()
	var ragdoll: RagdollBodies = RagdollBodies.new()
	ragdoll._settle = RagdollBodies.SETTLE_FRAMES
	ragdoll.drive(1.0 / 60.0)
	_expect(ragdoll._settle == 4 and not ragdoll._stepped, "a new technique snaps the bodies to the clip for 5 frames")
	ragdoll.free()


func _test_ragdoll_assembly() -> void:
	# sys/ragd as exported by tools/export_ragdoll.py: hkpMaterial friction 0.3 on every body.
	var records: Array = JSON.parse_string(FileAccess.get_file_as_string(RagdollShapes.BODIES_PATH))
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	var thigh: RigidBody3D = RagdollAssembly.make_body(records[2], 1.0, 1 << 10, 1 << 11)
	var calf: RigidBody3D = RagdollAssembly.make_body(records[5], 1.0, 1 << 10, 1 << 11)
	holder.add_child(thigh)
	holder.add_child(calf)
	_expect(is_equal_approx(thigh.physics_material_override.friction, 0.3) and is_equal_approx(thigh.mass, 10.0), "a body takes the file's friction and mass (%.2f)" % thigh.physics_material_override.friction)
	_expect(thigh.get_child_count() == 3 and int(thigh.get_meta("part")) == RagdollShapes.PART_BONES.find("Bip L Thigh"), "and its capsules and part number")
	var knee: Joint3D = RagdollAssembly.join(holder, calf, thigh, records[5]["joint"], 1.0)
	_expect(knee is HingeJoint3D and is_equal_approx(calf.global_position.x, 0.4087), "the knee is the file's hinge at the end of the thigh (%.3f)" % calf.global_position.x)
	var hip: Joint3D = RagdollAssembly.join(holder, thigh, calf, records[2]["joint"], 1.0)
	_expect(hip is PinJoint3D, "a ragdoll constraint is a ball socket")
	# The running game's tensor (tools/export_ragdoll.py RUNNING_INERTIA), not the file's 0.036.
	_expect(is_equal_approx(thigh.inertia.x, 0.570177), "a body takes the running game's inertia (%.4f)" % thigh.inertia.x)
	var wrist_socket: Joint3D = RagdollAssembly.socket(RagdollShapes.PART_BONES.find("Bip L Hand"))
	var hip_socket: Joint3D = RagdollAssembly.socket(RagdollShapes.PART_BONES.find("Bip L Thigh"))
	_expect(
		wrist_socket is ConeTwistJoint3D and is_zero_approx((wrist_socket as ConeTwistJoint3D).get_param(ConeTwistJoint3D.PARAM_TWIST_SPAN))
		and is_equal_approx((wrist_socket as ConeTwistJoint3D).get_param(ConeTwistJoint3D.PARAM_SWING_SPAN), PI) and hip_socket is PinJoint3D,
		"the hand's socket bends freely and does not twist; the others are ball sockets"
	)
	wrist_socket.free()
	hip_socket.free()
	var ball: CollisionShape3D = RagdollAssembly.make_shape(Vector3.ZERO, Vector3.ZERO, 0.05)
	var capsule: CollisionShape3D = RagdollAssembly.make_shape(Vector3.ZERO, Vector3(0.2, 0, 0), 0.05)
	_expect(ball.shape is SphereShape3D and is_equal_approx((capsule.shape as CapsuleShape3D).height, 0.3) and capsule.position.is_equal_approx(Vector3(0.1, 0, 0)), "coincident ends make a sphere, others a capsule between them")
	_expect(RagdollAssembly.frame([[0, 1, 0], [1, 0, 0], [0, 0, 1]]).x == Vector3(0, 1, 0), "frame() reads columns")
	ball.free()
	capsule.free()
	holder.free()


func _test_shadow_budget() -> void:
	var scenery: Node3D = Node3D.new()
	var mesh: MeshInstance3D = MeshInstance3D.new()
	var nested: MeshInstance3D = MeshInstance3D.new()
	scenery.add_child(mesh)
	mesh.add_child(nested)
	_expect(ShadowBudget.stop_casting(scenery) == 2, "every mesh under the root is counted")
	_expect(
		(
			mesh.cast_shadow == GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
			and nested.cast_shadow == GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		),
		"scenery casts no shadow"
	)
	_expect(ShadowBudget.stop_casting(null) == 0, "a missing node is ignored")
	scenery.free()


func _test_cylinder_collision() -> void:
	var push: Vector3 = FighterSeparation.cylinder_push(
		Vector3(0.0, 1.0, 0.0), Vector3(0.5, 1.0, 0.0), 0.8
	)
	_expect(
		is_equal_approx(push.length(), 0.3) and push.x < 0.0,
		"overlapping cylinders push apart on the floor plane (0x82d6bc68)"
	)
	_expect(
		(
			FighterSeparation.cylinder_push(Vector3(0.0, 1.0, 0.0), Vector3(0.85, 1.0, 0.0), 0.8)
			== Vector3.ZERO
		),
		"cylinders outside combined radius do not push"
	)
	_expect(
		(
			FighterSeparation.cylinder_push(Vector3(0.0, 2.1, 0.0), Vector3(0.1, 1.0, 0.0), 0.8)
			== Vector3.ZERO
		),
		"vertical gate of 1.0 m (100 cm in 0x82d6bc68) ignores separated heights"
	)
	_expect(
		is_equal_approx(GrapplingArena.TRANSITION_BLEND_SEC, 16.0 / 60.0),
		"original 16-frame link blend window (+0x6c40 = 16.0f at 60 fps)"
	)
	# Regression (29/11/2026): the post-bout separation shoved the winner 28 cm in a frame.
	var slow_a: FighterRig = FighterRig.new()
	var slow_b: FighterRig = FighterRig.new()
	for rig: FighterRig in [slow_a, slow_b]:
		root.add_child(rig)
		rig.setup(Color.WHITE)
	slow_b.global_position = Vector3(0.14, 0.0, 0.0)
	var before: float = slow_a.global_position.distance_to(slow_b.global_position)
	var moved: float = FighterSeparation.resolve(slow_a, slow_b, true, 0.02)
	_expect(
		is_equal_approx(moved, 0.02),
		"a capped separation moves the pair 2 cm in the frame (%.3f m)" % moved
	)
	_expect(
		is_equal_approx(slow_a.global_position.distance_to(slow_b.global_position), before + 0.02),
		"each fighter takes half of the capped step"
	)
	_expect(
		FighterSeparation.resolve(slow_a, slow_b, true) > 0.3,
		"without a cap the overlap is solved at once"
	)
	slow_a.free()
	slow_b.free()


func _test_referee_paths() -> void:
	var a: Vector2 = Vector2(-0.5, 0.0)
	var b: Vector2 = Vector2(0.5, 0.0)
	_expect(
		RefereePositioning.crosses_axis(Vector2(0.0, 2.0), Vector2(0.0, -2.0), a, b),
		"a spot across the fighters' axis is a crossing"
	)
	_expect(
		not RefereePositioning.crosses_axis(Vector2(0.0, 2.0), Vector2(1.5, 1.0), a, b),
		"a spot on the same side is not"
	)
	var heading: Vector2 = RefereePositioning.steer(
		Vector2(-3.0, 0.1), Vector2(3.0, 0.1), [Vector2(0.0, 0.0)], 0.75
	)
	_expect(absf(heading.y) > 0.15, "walking through a fighter detours around him (%s)" % heading)
	var clear: Vector2 = RefereePositioning.steer(
		Vector2(-3.0, 2.0), Vector2(3.0, 2.0), [Vector2(0.0, 0.0)], 0.75
	)
	_expect(clear.is_equal_approx(Vector2(1.0, 0.0)), "a clear path goes straight")


func _test_pose_blend_keeps_its_side() -> void:
	# Regression (29/11/2026): the blend took the shorter way again each frame
	# and swapped sides when the target crossed 180 degrees from the start pose.
	var flipped: Quaternion = Quaternion(0.0, 0.0, 0.0, -1.0)
	_expect(
		FighterPoseBlend.continuous(flipped, Quaternion.IDENTITY).is_equal_approx(
			Quaternion.IDENTITY
		),
		"a rotation is rewritten on the reference's side"
	)
	var skeleton: Skeleton3D = Skeleton3D.new()
	root.add_child(skeleton)
	skeleton.add_bone("arm")
	skeleton.add_bone("hand")
	skeleton.set_bone_parent(1, 0)
	skeleton.set_bone_rest(1, Transform3D(Basis.IDENTITY, Vector3(0.0, 0.4, 0.0)))
	skeleton.reset_bone_poses()
	var blend: FighterPoseBlend = FighterPoseBlend.new()
	blend.start(FighterPoseBlend.snapshot(skeleton), 100.0)
	blend.apply(skeleton, 50.0)  # half way; the weight then barely moves
	var last: Vector3 = Vector3.ZERO
	var widest: float = 0.0
	for step: int in range(41):
		# The target arm swings from 160 to 200 degrees, through the opposite of the start.
		skeleton.reset_bone_poses()  # as the player does: a fresh sample every frame
		skeleton.set_bone_pose_rotation(0, Quaternion(Vector3.FORWARD, deg_to_rad(160.0 + step)))
		blend.apply(skeleton, 0.001)
		var hand: Vector3 = skeleton.get_bone_global_pose(1).origin
		if step > 0:
			widest = maxf(widest, hand.distance_to(last))
		last = hand
	_expect(
		widest < 0.02,
		(
			"the blended hand moves smoothly while the target crosses 180 degrees (%.3f m in one frame)"
			% widest
		)
	)
	var scaled: Transform3D = Transform3D(Basis.IDENTITY.scaled(Vector3.ONE * 1.03), Vector3.ZERO)
	var kept: Transform3D = FighterPoseBlend.mix(scaled, scaled, Quaternion.IDENTITY, 0.5)
	_expect(
		kept.basis.get_scale().is_equal_approx(Vector3.ONE * 1.03),
		"the model's scale survives the blend"
	)
	skeleton.free()


func _test_render_budget() -> void:
	_expect(
		RenderBudget.refresh_divisor(60.0) == 1 and RenderBudget.refresh_divisor(120.0) == 2,
		"one frame per refresh at 60 Hz, every second one at 120 Hz"
	)
	_expect(
		is_equal_approx(RenderBudget.frame_budget_ms(120.0), 1000.0 / 60.0),
		"120 Hz screen: 16.7 ms per frame"
	)
	_expect(
		is_equal_approx(RenderBudget.frame_budget_ms(144.0), 1000.0 / 72.0),
		"144 Hz screen: 13.9 ms per frame"
	)
	_expect(
		is_equal_approx(RenderBudget.frame_budget_ms(0.0), 1000.0 / 60.0),
		"unknown refresh rate counts as 60 Hz"
	)
	_expect(
		is_equal_approx(RenderBudget.next_scale(1.0, 16.0, 16.7), 0.9),
		"frames that do not fit lower the 3D resolution"
	)
	_expect(
		is_equal_approx(RenderBudget.next_scale(0.9, 9.0, 16.7), 0.95),
		"light frames raise it again"
	)
	_expect(is_equal_approx(RenderBudget.next_scale(0.9, 12.0, 16.7), 0.9), "in between it stays")
	_expect(
		is_equal_approx(
			RenderBudget.next_scale(RenderBudget.MIN_SCALE, 30.0, 16.7), RenderBudget.MIN_SCALE
		),
		"never below the floor"
	)
	_expect(
		is_equal_approx(RenderBudget.next_scale(1.0, 5.0, 16.7), 1.0),
		"never above native resolution"
	)
	var holder: Node = Node.new()
	root.add_child(holder)
	var budget: RenderBudget = RenderBudget.install(holder)
	_expect(
		budget.get_parent() == holder and budget.budget_ms > 0.0,
		"installs under the arena with a frame budget"
	)
	_expect(
		RenderBudget.frame_cost_ms(root) >= RenderBudget.SCRIPT_ALLOWANCE_MS,
		"frame cost counts the script allowance"
	)
	# Operator 18/12/2026 (Mac M4): the frames were late and the resolution stayed.
	budget.budget_ms = 1000.0 / 60.0
	_expect(RenderBudget.late(22.0, 16.7) and not RenderBudget.late(16.9, 16.7), "a window of late frames is told from one on time")
	_expect(is_equal_approx(budget.review(1.0, 24.0), 0.9), "late frames lower the resolution, whatever the GPU clock says")
	_expect(is_equal_approx(budget.review(0.9, 16.7), 0.9), "and it does not rise on the next window")
	for _window: int in range(RenderBudget.CALM_WINDOWS):
		budget.review(0.9, 16.7)
	_expect(is_equal_approx(budget.review(0.9, 16.7), 0.95), "only after a calm spell")
	var previous_level: String = GraphicsQuality.level
	GraphicsQuality.level = GraphicsQuality.HIGH
	budget.last_cost_ms = 18.0
	_expect(is_equal_approx(budget.review(1.0, 16.7), 1.0), "high keeps native resolution when busy frames arrive on time")
	_expect(is_equal_approx(budget.review(1.0, 18.0), 0.9), "high still reacts to a busy window slipping behind")
	GraphicsQuality.level = GraphicsQuality.MEDIUM
	_expect(is_equal_approx(budget.review(1.0, 16.7), 0.9), "medium keeps its preventive reduction")
	GraphicsQuality.level = previous_level
	holder.free()


func _test_twist_restore() -> void:
	# Regression (29/11/2026): a blend started from a twisted pose took the limb
	# roll off twice; the foot jumped 30 cm at every loop seam and clip change.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(rig, library)
	rig.play_clip("LE000_00_A", true, 0.0)
	rig.advance_pose(0.2)
	var foot: Vector3 = rig.get_bone_world_position("Bip L Foot")
	var thigh: int = rig.skeleton.find_bone("Bip L Thigh")
	var twisted: Quaternion = rig.skeleton.get_bone_pose_rotation(thigh)
	var captured: Array[Transform3D] = rig.snapshot_world_pose()
	_expect(
		rig.skeleton.get_bone_pose_rotation(thigh).is_equal_approx(twisted),
		"capturing the pose leaves the visible pose as it was"
	)
	rig.blend_from_world(captured, 0.2)
	rig.advance_pose(0.0)
	_expect(
		rig.get_bone_world_position("Bip L Foot").distance_to(foot) < 0.01,
		(
			"a blend that starts from the captured pose keeps the foot in place (%.3f m)"
			% rig.get_bone_world_position("Bip L Foot").distance_to(foot)
		)
	)
	rig.twist_bones.restore()
	var authored: Quaternion = rig.skeleton.get_bone_pose_rotation(thigh)
	rig.twist_bones.restore()
	_expect(
		rig.skeleton.get_bone_pose_rotation(thigh).is_equal_approx(authored),
		"restoring twice changes nothing"
	)
	_expect(
		(
			rig
			. skeleton
			. get_bone_pose_rotation(rig.skeleton.find_bone("Bip L ThighTwis"))
			. is_equal_approx(
				(
					rig
					. skeleton
					. get_bone_rest(rig.skeleton.find_bone("Bip L ThighTwis"))
					. basis
					. get_rotation_quaternion()
				)
			)
		),
		"restore puts the twist bone back at rest"
	)
	rig.free()


func _test_hold_loop_is_steady(arena: GrapplingArena) -> void:
	# Regression (operator 29/11/2026: rear naked choke "fica com posição estranha"):
	# through two loops of the hold no joint jumps and both roles stay in step.
	arena._enter_idle_state("SUBMIT_RNC")
	for _settle: int in range(30):  # the cut into the hold is not part of its loop
		await physics_frame
	var fastest: float = 0.0
	var last: Vector3 = arena.fighter_a.get_bone_world_position("Bip L Foot")
	for _frame: int in range(170):
		await physics_frame
		var now: Vector3 = arena.fighter_a.get_bone_world_position("Bip L Foot")
		fastest = maxf(fastest, now.distance_to(last))
		last = now
	_expect(
		fastest < 0.05,
		"rear naked choke hold: the attacker's foot never jumps (%.3f m in one frame)" % fastest
	)
	_expect(
		absf(arena.fighter_a.current_position() - arena.fighter_b.current_position()) < 0.02,
		(
			"both roles of the hold loop in step (%.2f s against %.2f s)"
			% [arena.fighter_a.current_position(), arena.fighter_b.current_position()]
		)
	)


func _test_ragdolls_keep_bodies_apart(arena: GrapplingArena) -> void:
	# Operator 05/12/2026: "muitas posições ainda geram atravessamento". The
	# mount clip alone sinks the original shapes 120 cm in all (measure_body_overlap).
	arena._enter_idle_state("GROUND_MOUNT")
	for _frame: int in range(90):
		await physics_frame
	var overlap: float = RagdollShapes.overlap_m(
		RagdollShapes.world_capsules(arena.fighter_a),
		RagdollShapes.world_capsules(arena.fighter_b),
		ContactPairs.free_parts(arena.fighter_a, arena.fighter_b)
	)
	_expect(overlap < 0.45, "mount: the simulated bodies keep out of each other (%.2f m of overlap left)" % overlap)
	_expect(arena.ragdolls.size() == 2 and arena.ragdolls[0].bodies.size() == 27, "one ragdoll of 27 bodies per fighter")
	_expect(arena.ragdolls[0].lag_m() < 0.2, "the bodies stay with the clip (%.2f m)" % arena.ragdolls[0].lag_m())
	_test_ragdoll_world(arena.ragdolls[0])
	_expect(absf(MatContact.pair_lift(arena._mat_a, arena._mat_b)) < 0.005, "the drawn mount reaches the mat after the ragdoll step")
	_test_wrist_follows_its_body(arena.ragdolls[0])
	# The original has no grip IK between the clip and the ragdoll's target.
	arena._enter_idle_state("SUBMIT_RNC")
	for _frame: int in range(40):
		await physics_frame
	_expect(not arena.limb_contact.before_ragdoll and arena.limb_contact._turned.is_empty(), "engaged, the grip IK turns no bone before the ragdoll")
	arena.limb_contact.before_ragdoll = true
	for _frame: int in range(2):
		await physics_frame
	_expect(not arena.limb_contact._turned.is_empty(), "switched on (the measuring tool's ik=1), it does")
	arena.limb_contact.before_ragdoll = false


func _test_wrist_follows_its_body(ragdoll: RagdollBodies) -> void:
	# Regression: spreading the roll again after the ragdoll turned the drawn
	# wrist back to the forearm and the hand with it. Original, session3: the
	# hand twists 0.0 (p90 0.9-1.6) degrees against its wrist body.
	var parts: PackedInt32Array = ragdoll.parts()
	var wrist: int = parts.find(RagdollShapes.PART_BONES.find("Bip L ForeTwist"))
	var hand: int = parts.find(RagdollShapes.PART_BONES.find("Bip L Hand"))
	var drawn: Basis = ragdoll.bone_pose(wrist).basis
	var off: float = drawn.get_rotation_quaternion().angle_to(ragdoll.bodies[wrist].global_basis.get_rotation_quaternion())
	# The body has stepped once since it was drawn: a degree or so, not the wrist's roll.
	_expect(ragdoll._stepped and off < 0.05, "the drawn wrist is the wrist body after the twist bones were spread (%.3f rad)" % off)
	var rest: Basis = ragdoll.rig.skeleton.get_bone_rest(ragdoll._bones[hand]).basis.orthonormalized()
	var against: Basis = ragdoll.bodies[wrist].global_basis.inverse() * ragdoll.bodies[hand].global_basis * rest.inverse()
	var roll: float = TwistBones.twist_about(against.get_rotation_quaternion(), Vector3.RIGHT).get_angle()
	_expect(roll < 0.09, "the hand does not twist against its wrist body (%.3f rad)" % roll)
	var target: Basis = ragdoll.poses[wrist].basis.inverse() * ragdoll.poses[hand].basis * rest.inverse()
	_expect(TwistBones.twist_about(target.get_rotation_quaternion(), Vector3.RIGHT).get_angle() < 0.01, "nor in the pose the bodies chase")


func _test_ragdoll_world(ragdoll: RagdollBodies) -> void:
	# The original's Havok world has gravity (0, -9.81, 0) (session3, 06/12/2026).
	var calf: RigidBody3D = ragdoll.bodies[5]
	_expect(is_equal_approx(calf.gravity_scale, RagdollBodies.GRAVITY_SCALE) and RagdollBodies.GRAVITY_SCALE > 0.0, "the bodies have weight")
	_expect(
		ragdoll.floor_body.collision_layer == RagdollBodies.FLOOR_LAYER and calf.collision_mask & RagdollBodies.FLOOR_LAYER != 0,
		"the bodies rest on a mat of their own"
	)
	_expect(is_equal_approx(ragdoll.floor_body.global_position.y, RagdollBodies.FLOOR_OFFSET_M), "the physical mat stays at its world height")
	_expect(ragdoll.parts().size() == 27 and ragdoll.parts()[0] == 0 and ragdoll.parts()[5] == RagdollShapes.PART_BONES.find("Bip L Calf"), "parts() numbers the bodies as RagdollShapes does")
	_expect(ragdoll.body_poses().size() == 27 and ragdoll.body_poses()[5] == calf.global_transform, "body_poses() are the simulated bodies")
	var tracking: RagdollTracking = RagdollTracking.new()
	tracking.sample(ragdoll)
	var thigh: PackedFloat32Array = tracking.row(RagdollTracking.GROUP_NAMES.find("thigh"))
	# Regression for sagging under gravity: the mount's thighs sat 0.4-1.2 cm off.
	_expect(ragdoll.poses.size() == 27 and thigh[0] > 0.0 and thigh[0] < 6.0, "with weight the thighs stay on the clip (%.1f cm)" % thigh[0])


func _test_arena() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	for _i: int in range(30):
		await physics_frame
	_expect(arena.fighter_a.pose_blend.bones.size() < 40, "pose blend limited to keyed bones")
	var blue: FighterRig = arena.fighter_a
	var red: FighterRig = arena.fighter_b
	var effort := StaminaPool.new(100.0)
	effort.start_at_ceiling(0.7)
	blue.update_sweat(effort)
	_expect(is_equal_approx(blue._bout_skin.roughness, HumanMaterials.SKIN_ROUGHNESS), "career fatigue starts dry")
	effort.apply_drain(60.0, 0.6)
	for sample: int in 60:
		blue.update_sweat(effort)
	_expect(is_equal_approx(blue._bout_skin.roughness, FighterRig.SWEAT_ROUGHNESS), "sweat reaches a bounded sheen")
	_expect(is_equal_approx(red._bout_skin.roughness, HumanMaterials.SKIN_ROUGHNESS), "each athlete has independent skin")
	blue.reset_sweat()
	_expect(is_equal_approx(blue._bout_skin.roughness, HumanMaterials.SKIN_ROUGHNESS), "new bout clears sweat")
	for rig: FighterRig in [blue, red]:
		for part: String in [HumanAssembler.BODY_NODE, "HumanRashGuard", "HumanShorts"]:
			var mesh := rig.skeleton.get_node(part) as MeshInstance3D
			var material := mesh.material_override as StandardMaterial3D
			_expect(material.texture_filter == BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC, "high uses anisotropic filtering on " + part)
	await _test_hold_loop_is_steady(arena)
	await _test_ragdolls_keep_bodies_apart(arena)
	arena._enter_idle_state("NEUTRAL")
	_expect(
		ShadowBudget.stop_casting(null) == 0 and _casts_no_shadow(arena.get_node("Crowd")),
		"the crowd is kept out of the shadow map"
	)
	_expect(
		arena.fighter_a.find_children("*", "Area3D", true, false).is_empty(),
		"no physics sensors per bone (contact spheres are bone-space data)"
	)
	# Standing apart (unlinked): cylinder collision enforces 2 * BODY_RADIUS_M (0.80 m).
	arena.fighter_b.global_position = arena.fighter_a.global_position + Vector3(0.14, 0.0, 0.0)
	for _i: int in range(5):
		await physics_frame
	var stand_dist: float = FighterSeparation.center_for(arena.fighter_a).distance_to(
		FighterSeparation.center_for(arena.fighter_b)
	)
	_expect(
		stand_dist >= FighterSeparation.BODY_RADIUS_M * 2.0 - 0.02,
		"unlinked standing cylinders separate to >= 0.80 m (got %.3f m)" % stand_dist
	)
	# Linked in a paired grappling move: 0x82ba8618 disables body push (+0xd4 = 0).
	var moved_linked: float = FighterSeparation.resolve(arena.fighter_a, arena.fighter_b, false)
	_expect(
		is_zero_approx(moved_linked),
		"linked fighters never push each other apart during paired moves (0x82ba8618)"
	)
	arena.restart_bout()
	_expect(not arena.fighter_a.pose_blend.active(), "a reset snaps instead of morphing through")
	var referee: Referee = arena.get_node("Referee") as Referee
	referee.global_position = arena.fighter_a.global_position
	for _i: int in range(5):
		await physics_frame
	var ref_dist: float = FighterSeparation.center_for(referee.rig).distance_to(
		FighterSeparation.center_for(arena.fighter_a)
	)
	_expect(
		ref_dist >= FighterSeparation.BODY_RADIUS_M * 2.0 - 0.02,
		"the referee is pushed out of a fighter's cylinder (%.3f m)" % ref_dist
	)
	arena.queue_free()
	await physics_frame


func _casts_no_shadow(root: Node) -> bool:
	# A plain loop: gdformat breaks a multi-line lambda into text Godot cannot parse.
	for mesh: Node in root.find_children("*", "GeometryInstance3D", true, false):
		if (
			(mesh as GeometryInstance3D).cast_shadow
			!= GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		):
			return false
	return true


func _test_mat_give() -> void:
	# Operator 08/12/2026: "parece que estamos flutuando nos tatames". Lifted to
	# the deepest skin of the two, the top fighter hung 3-4 cm over the mat.
	_expect(is_equal_approx(MatContact.shared_lift(0.05, 0.03, 0.03), 0.03), "the pair comes down until the other fighter touches")
	_expect(is_equal_approx(MatContact.shared_lift(0.0, 0.09, 0.03), 0.06), "the lying body never sinks more than the mat gives")
	_expect(is_equal_approx(MatContact.shared_lift(0.05, 0.03, 0.0), 0.05), "standing feet do not sink")
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE, ArenaSetup.BLUE_CHARACTER)
	var mat: MatContact = MatContact.new(rig)
	_expect(not mat.lying(), "a fighter at rest stands")
	rig.position.y = -0.7
	_expect(not mat.lying(), "standing is read from the body, not from where the pair is")
	rig.pose_clip_at("HG000_00_B", true, 0.5)
	_expect(mat.lying(), "under side control the pelvis is near the lowest skin")
	rig.free()


func _test_contact_shade() -> void:
	# The soles were on the mat and still looked afloat: nothing darkened under them.
	_expect(is_equal_approx(ContactShade.strength_at(0.0), ContactShade.STRENGTH), "a part on the mat gets the full patch")
	_expect(ContactShade.strength_at(ContactShade.REACH_M * 0.5) < ContactShade.STRENGTH * 0.51, "the patch fades as the part rises")
	_expect(ContactShade.strength_at(ContactShade.REACH_M) == 0.0, "no patch under a part far over the mat")
	_expect(ContactShade.patch_alpha(0.0) == 1.0 and ContactShade.patch_alpha(1.0) == 0.0, "the patch is dark at the centre and clear at the rim")
	_expect(ContactShade.patch_alpha(0.5) > 0.7, "the patch stays dark past the part's own outline")
	_expect(ContactShade.patch_texture().get_image().get_pixel(ContactShade.PATCH_PX / 2, 0).a < 0.1, "the patch texture fades out at its edge")
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE, ArenaSetup.BLUE_CHARACTER)
	var shade: ContactShade = ContactShade.install(root, rig)
	var foot: Decal = shade.get_child(ContactShade.BONES.find("Bip L Foot")) as Decal
	var head: Decal = shade.get_child(ContactShade.BONES.find("Bip Head")) as Decal
	_expect(foot.visible and foot.albedo_mix > 0.4, "standing: a patch under the foot (%.2f)" % foot.albedo_mix)
	_expect(not head.visible, "standing: no patch under the head")
	var ankle: Vector3 = rig.get_bone_world_position("Bip L Foot")
	_expect(Vector2(foot.global_position.x - ankle.x, foot.global_position.z - ankle.z).length() < 0.001, "the patch lies under its bone")
	rig.position.y = 0.5
	shade.follow()
	_expect(not foot.visible, "a fighter in the air leaves no patch")
	shade.free()
	rig.free()
