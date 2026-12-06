extends SceneTree
## Original grip IK (GripPoints + LimbDepenetration.hold_grips): events 225/226,
## sys/cost points. Operator 30/11/2026: entangled bodies slip and go through.

const HOLDS: Array[String] = [
	"SUBMIT_RNC", "SUBMIT_ARMBAR_GUARD", "CLINCH_L_SCT", "SUBMIT_CHOKENORTHSOUTH",
	"SUBMIT_KIMURA_HALF", "SUBMIT_ARMBAR_MOUNT",
]

var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_ids_and_points()
	_test_events()
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	await process_frame
	for state: String in HOLDS:
		_test_hold_grips(state)
	_test_grip_ik_switch()
	_arena.free()
	print("Godot grip tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_ids_and_points() -> void:
	_expect(GripPoints.mirror_id(860) == 861 and GripPoints.mirror_id(861) == 860, "ids ending 0/1 swap sides (0x82e16eb0)")
	_expect(GripPoints.mirror_id(832) == 832 and GripPoints.mirror_id(-1) == -1, "centre points keep their id")
	_expect(str(GripPoints.point(40)["bone"]) == "Bip R Hand", "point 40 is on the right hand (sys/cost)")
	_expect(str(GripPoints.point(860)["bone"]) == "Bip Neck", "point 860 is on the neck")
	_expect(str(GripPoints.point(100)["bone"]) == "Bip R Hand", "ragdoll wrist points map to the hand bone")
	_expect(GripPoints.point(123456).is_empty(), "unknown ids give no point")


func _test_events() -> void:
	# LE000_00_A (rear naked choke) holds the left hand on the partner's left
	# upper arm from frame 0: event 225 {a = 1, b = 41, c = 251}.
	var grips: Array[GripPoints.Grip] = GripPoints.active("LE000_00_A", 20.0)
	var found: bool = false
	for grip: GripPoints.Grip in grips:
		found = found or (grip.limb == 1 and grip.own_point == 41 and grip.target_point == 251)
	_expect(found, "rear naked choke grips left hand 41 -> upper arm 251")
	var start: Array[GripPoints.Grip] = GripPoints.active("LE000_00_A", 0.0)
	_expect(start.is_empty() or start[0].weight < 0.1, "a grip blends in over 15 frames")
	var mirrored: Array[GripPoints.Grip] = GripPoints.active("mirror/LE000_00_A", 20.0)
	var swapped: bool = false
	for grip: GripPoints.Grip in mirrored:
		swapped = swapped or (grip.limb == 0 and grip.own_point == 40 and grip.target_point == 250)
	_expect(swapped, "a mirrored clip moves the grip to the right hand and the other arm")


func _test_grip_ik_switch() -> void:
	# The original has no IK stage: the measuring tool runs the pure clip (ik=0).
	_arena._enter_idle_state("SUBMIT_RNC")
	_arena.limb_contact.restore()
	for _i: int in range(40):  # past the grips' 15-frame blend
		_arena.fighter_b.advance_pose(1.0 / 60.0)
		_arena.fighter_a.advance_pose(1.0 / 60.0)
	_arena.limb_contact.enabled = false
	_arena.limb_contact.apply(_arena.fighter_a, _arena.fighter_b, 1.0 / 60.0)
	_expect(_arena.limb_contact._turned.is_empty(), "switched off, the grip IK turns no bone")
	_arena.limb_contact.enabled = true
	_arena.limb_contact.apply(_arena.fighter_a, _arena.fighter_b, 1.0 / 60.0)
	_expect(not _arena.limb_contact._turned.is_empty(), "switched on, it reaches for the choke's grips")
	_arena.limb_contact.restore()


func _test_hold_grips(state: String) -> void:
	_arena.turtle_side.side = 1
	_arena.blue_track = "A"
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena._enter_idle_state(state)
	for _i: int in range(40):
		_arena.limb_contact.restore()
		_arena.fighter_b.advance_pose(1.0 / 60.0)
		_arena.fighter_a.advance_pose(1.0 / 60.0)
		_arena.limb_contact.apply(_arena.fighter_a, _arena.fighter_b, 1.0 / 60.0)
	var pairs: Array = [[_arena.fighter_a, _arena.fighter_b], [_arena.fighter_b, _arena.fighter_a]]
	for pair: Array in pairs:
		var rig: FighterRig = pair[0]
		for grip: GripPoints.Grip in GripPoints.active(rig.current_clip(), rig.current_position() * 60.0):
			if grip.weight < 1.0:
				continue
			var target_rig: FighterRig = rig if grip.on_self else pair[1]
			var gap: float = GripPoints.world_point(rig, grip.own_point).distance_to(
				GripPoints.world_point(target_rig, grip.target_point)
			)
			if gap > LimbDepenetration.MAX_GRIP_M:
				continue
			# 4 cm: an arm already near full stretch (north-south choke wrist) cannot close more.
			_expect(gap < 0.04, "%s: %s point %d stays on %d (%.3f m)" % [state, rig.current_clip(), grip.own_point, grip.target_point, gap])
