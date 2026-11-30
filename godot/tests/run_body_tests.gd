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
	_test_trunk_contact()
	_test_segment_contact()
	_test_twist_restore()
	_test_shadow_budget()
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
	_expect(
		absf(twist_roll.get_angle() - 0.6) < 0.01,
		"the forearm twist bone takes half of the hand roll (%.2f rad)" % twist_roll.get_angle()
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
	# Exemptions read from the clip events (original 253 on / 254 off).
	var events: Array = [
		{"kind": 253, "frame": 0, "a": 30, "b": 27, "c": 0},
		{"kind": 253, "frame": 10, "a": 17, "b": 0, "c": 0},
		{"kind": 254, "frame": 20, "a": 30, "b": 0, "c": 0},
	]
	_expect(
		LimbDepenetration.exempt_limbs(events, 5.0) == Vector2i(0, 1),
		"a leg group exempts the legs"
	)
	_expect(
		LimbDepenetration.exempt_limbs(events, 12.0) == Vector2i(1, 1),
		"an arm part exempts the arms too"
	)
	_expect(
		LimbDepenetration.exempt_limbs(events, 25.0) == Vector2i(1, 0),
		"event 254 restores the legs"
	)
	_expect(
		LimbDepenetration.exempt_limbs([], 0.0) == Vector2i.ZERO, "no events: every limb collides"
	)
	_expect(
		LimbDepenetration.exempt_mask([{"kind": 253, "frame": 0, "a": 28}], 1.0) == 1,
		"group 28 exempts only the left arm (0x83334158), not both"
	)
	_expect(
		LimbDepenetration.exempt_mask([{"kind": 253, "frame": 0, "a": 28}], 1.0, true) == 2,
		"a mirrored clip moves the exemption to the right arm (0x821502c0)"
	)
	_expect(
		LimbDepenetration.exempt_mask([{"kind": 253, "frame": 0, "a": 13}], 1.0) == 8,
		"single right-leg part 13 exempts only the right leg"
	)
	var pairs: Array[Vector2i] = ContactPairs.active_pairs(
		[
			{"kind": 253, "frame": 0, "a": 31, "b": 27},
			{"kind": 253, "frame": 0, "a": 17, "b": 0},
			{"kind": 254, "frame": 10, "a": 17},
		],
		12.0
	)
	_expect(pairs == [Vector2i(31, 27)], "event 253 keeps its second group; 254 restores only its own (%s)" % str(pairs))
	_expect(ContactPairs.group_kind(31, false) == 3 and ContactPairs.group_kind(31, true) == 2, "group 31 is the right leg, left when mirrored")
	_expect(ContactPairs.group_kind(27, false) == ContactPairs.TRUNK and ContactPairs.group_kind(5, false) == ContactPairs.TRUNK, "27 and the single trunk parts are the trunk")
	var exempt: Dictionary = {3: {ContactPairs.TRUNK: true}}
	_expect(ContactPairs.frees(exempt, 3, ContactPairs.TRUNK) and not ContactPairs.frees(exempt, 3, 0), "a leg freed from the trunk still collides with the arms")
	var base: Dictionary = CafPhysique.contact_scales(50.0, 50.0, 185)
	_expect(
		is_equal_approx(float(base.get("Bip L Thigh", 0.0)), 1.0),
		"the default CAF body keeps the calibrated contact radii"
	)
	var tall: Dictionary = CafPhysique.contact_scales(50.0, 50.0, 200)
	_expect(float(tall["Bip L Thigh"]) > 1.05, "a taller body gets thicker capsules (height scale)")
	var spread: Array[float] = []
	for corner: Vector2 in [Vector2(0, 0), Vector2(100, 0), Vector2(0, 100), Vector2(100, 100)]:
		spread.append(float(CafPhysique.contact_scales(corner.x, corner.y, 185)["Bip L Thigh"]))
	_expect(spread.max() - spread.min() > 0.03, "the physique grid changes the thigh capsule (about ±2.5%%: %s)" % str(spread))
	var capsule: Array = [[Vector3.ZERO, Vector3.UP, 0.1]]
	_expect(
		LimbDepenetration.push_out(Vector3(0.1, 0.5, 0.0), 0.05, capsule).is_equal_approx(
			Vector3(0.05, 0.0, 0.0)
		),
		"a joint inside a capsule is pushed to its surface"
	)
	_expect(
		LimbDepenetration.push_out(Vector3(0.4, 0.5, 0.0), 0.05, capsule) == Vector3.ZERO,
		"a joint outside is left alone"
	)
	_expect(
		LimbDepenetration.push_out(Vector3(0.0, 0.5, 0.0), 0.05, capsule).length() > 0.14,
		"a joint dead on the axis still gets out"
	)
	_expect(
		(
			(
				LimbDepenetration
				. push_out(Vector3(0.01, 0.5, 0.0), 0.05, [[Vector3.ZERO, Vector3.UP, 0.5]])
				. length()
			)
			<= LimbDepenetration.MAX_PUSH_M + 0.0001
		),
		"a joint is never pushed further than the limit"
	)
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
	# On the rigs: put the second fighter's trunk on the first one's left wrist.
	var mover: FighterRig = FighterRig.new()
	var other: FighterRig = FighterRig.new()
	for rig: FighterRig in [mover, other]:
		root.add_child(rig)
		rig.setup(Color.WHITE)
		rig.play_clip("AA000_00_A", true, 0.0)
		rig.advance_pose(0.1)
	var wrist_before: Vector3 = mover.get_bone_world_position("Bip L Hand")
	var forearm_m: float = mover.get_bone_world_position("Bip L Forearm").distance_to(wrist_before)
	# The other fighter's flank overlaps the wrist by a few centimetres.
	other.global_position += (
		wrist_before - other.get_bone_world_position("Bip Spine1") + Vector3(0.14, 0.0, 0.0)
	)
	var contact: LimbDepenetration = LimbDepenetration.new()
	for _frame: int in range(30):
		contact.restore()
		contact.apply(mover, other, 1.0 / 60.0)
	var wrist_after: Vector3 = mover.get_bone_world_position("Bip L Hand")
	var left: Array[Vector3] = SegmentContact.limb_pushes(
		mover.get_bone_world_position("Bip L UpperArm"),
		mover.get_bone_world_position("Bip L Forearm"),
		wrist_after,
		true,
		SegmentContact.capsules_of(other)
	)
	_expect(
		# The push is capped at 0.12 m and the rig starts 0.14 m deep.
		left[0].length() + left[1].length() < 0.04,
		(
			"the arm ends outside the other body (%.3f m still asked, wrist moved %.2f m)"
			% [left[0].length() + left[1].length(), wrist_after.distance_to(wrist_before)]
		)
	)
	_expect(wrist_after.distance_to(wrist_before) > 0.02, "it really was inside before")
	_expect(
		(
			absf(
				mover.get_bone_world_position("Bip L Forearm").distance_to(wrist_after) - forearm_m
			)
			< 0.002
		),
		"the forearm keeps its length"
	)
	# Regression (29/11/2026): with both the trunk pin and the limb push turning
	# the same bones, restore must give back the clip's pose exactly.
	other.global_position = mover.global_position + Vector3(0.22, 0.0, 0.0)
	for _frame: int in range(10):
		contact.restore()
		contact.apply(mover, other, 1.0 / 60.0)
	_expect(
		contact.trunk_push.length() > 0.01,
		(
			"two trunks standing inside each other are moved apart (%.3f m)"
			% contact.trunk_push.length()
		)
	)
	contact.restore()
	_expect(
		mover.get_bone_world_position("Bip L Hand").distance_to(wrist_before) < 0.001,
		"restore gives back the clip's pose"
	)
	mover.free()
	other.free()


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
	holder.free()


func _test_trunk_contact() -> void:
	var one: Array[Vector4] = [Vector4(0.0, 0.0, 0.0, 0.1)]
	var near: Array[Vector4] = [Vector4(-0.1, 0.0, 0.0, 0.1)]
	var push: Vector3 = TrunkContact.separation(one, near)
	_expect(
		push.is_equal_approx(Vector3(0.2 * TrunkContact.SQUEEZE - 0.1, 0.0, 0.0)),
		"two overlapping trunk spheres ask for the missing distance (%s)" % push
	)
	var far: Array[Vector4] = [Vector4(-0.5, 0.0, 0.0, 0.1)]
	_expect(TrunkContact.separation(one, far) == Vector3.ZERO, "trunks apart are left alone")
	var deep: Array[Vector4] = [Vector4(-0.001, 0.0, 0.0, 0.3)]
	_expect(
		TrunkContact.separation(one, deep).length() <= TrunkContact.MAX_SEPARATION_M + 0.0001,
		"the separation is capped"
	)
	var parts: Array[Vector3] = TrunkContact.shares(Vector3(0.0, 0.1, 0.0), 0.6, 0.2)
	_expect(
		parts[0].is_equal_approx(Vector3(0.0, 0.1, 0.0)) and parts[1] == Vector3.ZERO,
		"the fighter lying on the mat is not pushed down into it"
	)
	parts = TrunkContact.shares(Vector3(0.1, 0.0, 0.0), 0.3, 0.3)
	_expect(
		(
			parts[0].is_equal_approx(Vector3(0.05, 0.0, 0.0))
			and parts[1].is_equal_approx(Vector3(-0.05, 0.0, 0.0))
		),
		"sideways each takes half"
	)
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	var spheres: Array[Vector4] = TrunkContact.spheres_of(rig)
	var with_thighs: Array[Vector4] = TrunkContact.with_limb_roots(rig)
	var hip: Vector3 = rig.get_bone_world_position("Bip R Thigh")
	var knee: Vector3 = rig.get_bone_world_position("Bip R Calf")
	var last: Vector4 = with_thighs[with_thighs.size() - 1]
	_expect(
		with_thighs.size() == spheres.size() + 2,
		"trunk separation also sees the start of both thighs"
	)
	_expect(
		Vector3(last.x, last.y, last.z).is_equal_approx(
			hip.lerp(knee, TrunkContact.THIGH_ROOT_SHARE)
		),
		"the thigh sphere sits a third of the way to the knee"
	)
	_expect(
		spheres.size() == 12,
		"hips, waist, chest, shoulders, neck and head (%d spheres)" % spheres.size()
	)
	var widest: float = 0.0
	for sphere: Vector4 in spheres:
		widest = maxf(widest, absf(sphere.x - rig.global_position.x) + sphere.w)
	_expect(
		widest > 0.2 and widest < 0.3,
		"the row is as wide as the dressed trunk (%.2f m half width)" % widest
	)
	rig.free()


func _test_segment_contact() -> void:
	var calf: Array = [Vector3(0.0, 0.0, -0.3), Vector3(0.0, 0.0, 0.3), 0.045, true, 0.045]
	var crossing: Array = SegmentContact.segment_push(
		Vector3(-0.2, 0.02, 0.0), Vector3(0.2, 0.02, 0.0), 0.035, 0.035, calf
	)
	var wanted: float = (
		((0.035 + 0.045) * SegmentContact.SQUEEZE - 0.02) * SegmentContact.LIMB_SHARE
	)
	_expect(
		(crossing[0] as Vector3).is_equal_approx(Vector3(0.0, wanted, 0.0)),
		(
			"a forearm crossing a calf takes half of the way out, straight off its axis (%s)"
			% crossing[0]
		)
	)
	_expect(
		is_equal_approx(float(crossing[1]), 0.5),
		"the contact is found in the middle of the forearm"
	)
	var trunk: Array = [Vector3(0.0, 0.0, -0.3), Vector3(0.0, 0.0, 0.3), 0.11, false, 0.11]
	var against_trunk: Array = SegmentContact.segment_push(
		Vector3(-0.2, 0.05, 0.0), Vector3(0.2, 0.05, 0.0), 0.035, 0.035, trunk
	)
	_expect(
		is_equal_approx(
			(against_trunk[0] as Vector3).y, (0.035 + 0.11) * SegmentContact.SQUEEZE - 0.05
		),
		"a trunk does not give way: the limb takes the whole push"
	)
	var tapered: Array = SegmentContact.segment_push(
		Vector3(-0.2, 0.05, 0.0), Vector3(0.2, 0.05, 0.0), 0.08, 0.04, trunk
	)
	_expect(
		is_equal_approx((tapered[0] as Vector3).y, (0.06 + 0.11) * SegmentContact.SQUEEZE - 0.05),
		"a tapering limb uses its thickness at the place of contact"
	)
	var apart: Array = SegmentContact.segment_push(
		Vector3(-0.2, 0.3, 0.0), Vector3(0.2, 0.3, 0.0), 0.035, 0.035, calf
	)
	_expect(apart[0] == Vector3.ZERO, "segments that do not touch are left alone")
	var root_joint: Vector3 = Vector3(-0.3, 0.02, 0.0)
	var pushes: Array[Vector3] = SegmentContact.limb_pushes(
		root_joint, Vector3(0.0, 0.02, 0.0), Vector3(0.3, 0.02, 0.0), true, [calf]
	)
	_expect(
		pushes[0].y > 0.0 and pushes[1].y >= 0.0, "elbow and wrist move away from the crossed limb"
	)
	_expect(
		(
			pushes[0].length() <= SegmentContact.MAX_PUSH_M + 0.0001
			and pushes[1].length() <= SegmentContact.MAX_PUSH_M + 0.0001
		),
		"no joint is pushed further than the limit"
	)
	_expect(
		(
			SegmentContact.limb_pushes(
				root_joint, Vector3(0.0, 0.5, 0.0), Vector3(0.3, 0.5, 0.0), true, [calf]
			)
			== ([Vector3.ZERO, Vector3.ZERO] as Array[Vector3])
		),
		"a limb away from every segment gets no push"
	)
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	var capsules: Array = SegmentContact.capsules_of(rig)
	var trunk_parts: int = TrunkContact.spheres_of(rig).size()
	_expect(
		capsules.size() == trunk_parts + 8,
		"the trunk spheres plus eight limb segments (%d)" % capsules.size()
	)
	_expect(
		not bool(capsules[0][3]) and bool(capsules[trunk_parts][3]),
		"trunk and limb parts are told apart"
	)
	rig.free()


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


func _test_arena() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	for _i: int in range(30):
		await physics_frame
	_expect(arena.fighter_a.pose_blend.bones.size() < 40, "pose blend limited to keyed bones")
	await _test_hold_loop_is_steady(arena)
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
