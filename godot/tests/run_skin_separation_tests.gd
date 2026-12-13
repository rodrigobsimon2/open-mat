extends SceneTree
## SkinSeparation: a limb sunk into the other fighter's body swings out, the
## trunk never moves, and restore() gives the pose back (operator 11/12/2026:
## "nos 100kg também tem atravessamentos e nas finalizações").

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	await process_frame
	_test_hand_leaves_the_trunk()
	_test_restore_gives_the_pose_back()
	_test_trunks_slide_apart()
	_test_gap_costs()
	_test_shares()
	print("Godot skin separation tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _pair(hand_offset: Vector3) -> Array[FighterRig]:
	## Two fighters in the rest pose, the second one moved so its left hand lies
	## by `hand_offset` from the first one's chest.
	var first: FighterRig = FighterRig.new()
	var second: FighterRig = FighterRig.new()
	root.add_child(first)
	root.add_child(second)
	first.setup(Color.BLUE, "face_01", {})
	second.setup(Color.RED, "face_02", {})
	var chest: Vector3 = first.get_bone_world_position("Bip Spine2")
	second.position = chest + hand_offset - second.get_bone_world_position("Bip L Hand") + second.position
	return [first, second]


func _sink_m(rigs: Array[FighterRig]) -> float:
	## How deep the second fighter's left hand sits in the first one's chest.
	var hand: int = RagdollShapes.PART_BONES.find("Bip L Hand")
	var chest: int = RagdollShapes.PART_BONES.find("Bip Spine2")
	for contact: SkinSeparation.Contact in SkinSeparation.new().contacts_between(rigs):
		if contact.rig == 1 and contact.part == hand and contact.other == chest:
			return contact.depth
	return 0.0


func _test_hand_leaves_the_trunk() -> void:
	var rigs: Array[FighterRig] = _pair(Vector3(0.0, 0.0, 0.08))
	var before: float = _sink_m(rigs)
	_expect(before > 0.06, "the hand starts %.3f m inside the chest (needs > 0.06)" % before)
	var chest_before: Vector3 = rigs[0].get_bone_world_position("Bip Spine2")
	SkinSeparation.new().apply(rigs[0], rigs[1])
	var after: float = _sink_m(rigs)
	_expect(after < before * 0.6, "the hand came out from %.3f m to %.3f m (needs under 60%%)" % [before, after])
	_expect(rigs[0].get_bone_world_position("Bip Spine2").distance_to(chest_before) <= SkinSeparation.MAX_SHIFT_M + 0.001, "the trunk slides at most MAX_SHIFT_M")
	for rig: FighterRig in rigs:
		rig.queue_free()


func _test_restore_gives_the_pose_back() -> void:
	var rigs: Array[FighterRig] = _pair(Vector3(0.0, 0.0, 0.08))
	var hand: Vector3 = rigs[1].get_bone_world_position("Bip L Hand")
	var separation: SkinSeparation = SkinSeparation.new()
	separation.apply(rigs[0], rigs[1])
	_expect(not rigs[1].get_bone_world_position("Bip L Hand").is_equal_approx(hand), "the hand moved")
	separation.restore()
	_expect(rigs[1].get_bone_world_position("Bip L Hand").distance_to(hand) < 0.0005, "restore() puts the hand back (%s -> %s)" % [hand, rigs[1].get_bone_world_position("Bip L Hand")])
	for rig: FighterRig in rigs:
		rig.queue_free()


func _test_trunks_slide_apart() -> void:
	## No limb can swing a chest out of a chest: the pair slides apart, flat, by a
	## fraction of the typical sink (the whole bodies overlap here, so the full
	## evaluation would keep them touching; the slide itself is what is tested).
	var first: FighterRig = FighterRig.new()
	var second: FighterRig = FighterRig.new()
	root.add_child(first)
	root.add_child(second)
	first.setup(Color.BLUE, "face_01", {})
	second.setup(Color.RED, "face_02", {})
	second.position = first.position + Vector3(0.0, 0.0, 0.15)  # chests inside each other
	var rigs: Array[FighterRig] = [first, second]
	var separation: SkinSeparation = SkinSeparation.new()
	var apart: float = first.get_bone_world_position("Bip Pelvis").distance_to(second.get_bone_world_position("Bip Pelvis"))
	var height: float = second.get_bone_world_position("Bip Pelvis").y
	var contacts: Array[SkinSeparation.Contact] = separation.contacts_between(rigs)
	_expect(separation._spread(rigs, contacts, 1.0), "a pair that sinks has something to slide")
	var full: float = first.get_bone_world_position("Bip Pelvis").distance_to(second.get_bone_world_position("Bip Pelvis"))
	_expect(full > apart + 0.02, "the pelvises went from %.3f m to %.3f m apart" % [apart, full])
	_expect(full < apart + 2.0 * SkinSeparation.MAX_SHIFT_M + 0.001, "each fighter slid no more than MAX_SHIFT_M")
	_expect(second.get_bone_world_position("Bip Pelvis").y >= height - 0.001, "nobody was pushed into the mat")
	separation.restore()
	_expect(separation._spread(rigs, contacts, 0.5), "the half slide")
	var half: float = first.get_bone_world_position("Bip Pelvis").distance_to(second.get_bone_world_position("Bip Pelvis"))
	_expect(half < full - 0.005 and half > apart, "half the slide moves less (%.3f against %.3f)" % [half, full])
	first.queue_free()
	second.queue_free()


func _test_gap_costs() -> void:
	## A pair that was touching and is now far apart costs; one still touching does not.
	var touching: SkinSeparation.Contact = SkinSeparation.Contact.new()
	touching.part = 21
	touching.other = 12
	touching.depth = 0.0
	var tracked: PackedInt32Array = SkinSeparation.tracked_of([touching])
	_expect(tracked == PackedInt32Array([SkinSeparation.key_of(touching)]), "the touching pair is tracked")
	_expect(SkinSeparation.score([touching], tracked) == 0.0, "still touching: no cost")
	var apart: SkinSeparation.Contact = SkinSeparation.Contact.new()
	apart.part = 21
	apart.other = 12
	apart.depth = -0.025
	_expect(SkinSeparation.score([apart], tracked) > 0.0, "2.5 cm apart: a cost")
	_expect(SkinSeparation.score([] as Array[SkinSeparation.Contact], tracked) > SkinSeparation.score([apart], tracked), "gone from view costs more")


func _test_shares() -> void:
	var against_trunk: SkinSeparation.Contact = SkinSeparation.Contact.new()
	against_trunk.part = RagdollShapes.PART_BONES.find("Bip L Hand")
	against_trunk.other = RagdollShapes.PART_BONES.find("Bip Spine2")
	against_trunk.normal = Vector3.RIGHT
	_expect(SkinSeparation._share(against_trunk) == 1.0, "a limb against the trunk takes all of it")
	var against_limb: SkinSeparation.Contact = SkinSeparation.Contact.new()
	against_limb.part = RagdollShapes.PART_BONES.find("Bip L Thigh")
	against_limb.other = RagdollShapes.PART_BONES.find("Bip R Thigh")
	against_limb.normal = Vector3.RIGHT
	_expect(SkinSeparation._share(against_limb) == 0.5, "two limbs go half each")
	against_limb.normal = Vector3.DOWN
	_expect(SkinSeparation._share(against_limb) == 0.0, "the one pushed into the mat stays")
	against_limb.normal = Vector3.UP
	_expect(SkinSeparation._share(against_limb) == 1.0, "the one pushed up takes the other's share")
