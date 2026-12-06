extends SceneTree
## Flying armbar (CB800) and armbar-from-guard chains (LH/LF/LS, HA26x) in the real scene.
## Roles measured 24/11/2026 (pelvis heights): the armbar attacker is track A and
## underneath; LH040/LF040/LK040 leave the attacker underneath in open guard.

var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_flying_armbar_puts_blue_underneath()
	_test_armbar_release_to_bottom_open_guard()
	_test_open_guard_bottom_attacks()
	_test_armbar_triangle_chain()
	_test_armbar_has_original_tapout()
	_test_escape_link()
	_test_expired_or_defended_link()
	_test_chain_cuts_the_settle()
	_arena.free()
	print("Godot guard attack tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _enter(state: String, blue: String = "A") -> void:
	_arena.turtle_side.side = 1
	_arena.blue_track = blue
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena.submission_minigame.active = false
	_arena._enter_idle_state(state)


func _run_route(slot: String, destination: String) -> void:
	_arena.submission_minigame.active = false
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, "%s starts toward %s" % [slot, destination])
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	_arena.fighter_b.advance_pose(duration + 0.01)
	_arena.fighter_a.advance_pose(duration + 0.01)
	_expect(_arena.state_machine.current_state == destination, "%s reaches %s, got %s" % [slot, destination, _arena.state_machine.current_state])


func _blue_below_red(context: String, bone: String = "Bip Pelvis") -> void:
	## Triangle pelvises sit level (LF000: 0.35 vs 0.32 m), so it compares heads.
	var blue: float = _arena.fighter_a.get_bone_world_position(bone).y
	var red: float = _arena.fighter_b.get_bone_world_position(bone).y
	_expect(blue + 0.05 < red, "%s: Blue %s below Red (%.2f vs %.2f)" % [context, bone, blue, red])


func _test_flying_armbar_puts_blue_underneath() -> void:
	_enter("CLINCH_L_SCT")
	_expect(_arena.routes_for("CLINCH_L_SCT").get("sub", {}).get("clip", "") == "CB800_00", "L1+X in single collar tie is the original flying armbar")
	_run_route("sub", "SUBMIT_ARMBAR_GUARD")
	_expect(_arena.blue_track == "A", "flying armbar attacker keeps track A in LH000")
	_expect(_arena.fighter_a.current_clip() == "LH000_00_A", "armbar hold idle plays for Blue")
	_blue_below_red("armbar hold")


func _test_armbar_release_to_bottom_open_guard() -> void:
	_enter("SUBMIT_ARMBAR_GUARD")
	_run_route("escape", "GROUND_OPENGUARD")
	_expect(_arena.blue_track == "B", "LH040 inverts roles: Blue underneath in open guard")
	_blue_below_red("open guard after armbar release")
	# ○ underneath is the bottom's own stand-up (HA224, 05/12/2026), not a top route.
	var escape: Dictionary = _arena.routes_for("GROUND_OPENGUARD").get("escape", {})
	_expect(str(escape.get("clip", "")) == "HA224_00", "bottom open guard hides top-only routes")


func _test_open_guard_bottom_attacks() -> void:
	var expected: Dictionary = {"sub": "SUBMIT_TRIANGLE_GUARD", "sub_alt": "SUBMIT_KIMURA_GUARD", "sub_third": "SUBMIT_OMOPLATA", "sub_fourth": "SUBMIT_ARMBAR_GUARD"}
	for slot: String in expected:
		_enter("GROUND_OPENGUARD", "B")
		_run_route(slot, str(expected[slot]))
		_expect(_arena.blue_track == "A", "%s from bottom open guard: attacker on track A" % slot)
		_blue_below_red(str(expected[slot]), "Bip Head" if slot == "sub" else "Bip Pelvis")
	_enter("GROUND_OPENGUARD", "B")
	_run_route("minor", "GROUND_OPENGUARDCLINCH")
	_expect(_arena.blue_track == "B", "HA264 closes the guard with Blue still underneath")


func _test_armbar_triangle_chain() -> void:
	_enter("SUBMIT_ARMBAR_GUARD")
	_run_route("sub", "SUBMIT_TRIANGLE_GUARD")
	_run_route("sub_fourth", "SUBMIT_ARMBAR_GUARD")
	_enter("SUBMIT_OMOPLATA")
	_run_route("sub_fourth", "SUBMIT_ARMBAR_GUARD")
	_expect(_arena.blue_track == "A", "chains keep the attacker on track A")


func _test_armbar_has_original_tapout() -> void:
	_expect(SubmissionFinish.clip_for_state("SUBMIT_ARMBAR_GUARD") == "LH020_00", "armbar from guard finishes with original LH020")
	_expect(_arena.fighter_a.has_clip("LH020_00_A") and _arena.fighter_b.has_clip("LH020_00_B"), "LH020 pair installed from guard_attacks.res")

func _test_escape_link() -> void:
	_enter("SUBMIT_ARMBAR_GUARD")
	_arena._trigger_action("escape")
	Input.action_press("grapple_major_mod")
	Input.action_press("submission_cross")
	ArenaControls.poll(_arena, 1.0 / 60.0)
	Input.action_release("submission_cross")
	Input.action_release("grapple_major_mod")
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	_arena.fighter_b.advance_pose(duration + 0.01)
	_arena.fighter_a.advance_pose(duration + 0.01)
	_expect(_arena.state_machine.current_state == "GROUND_OPENGUARD" and _arena.blue_track == "B", "scoring sees the release land with the armbar attacker underneath")
	_expect(_arena.follow_up_ready and _arena.active_clip.get_file() == "LH040_00", "hold the release's final pose instead of starting the guard idle")
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.pending_state == "SUBMIT_TRIANGLE_GUARD" and _arena.is_transitioning, "the saved face press uses the bottom fighter's guard attack")
	_expect(_arena.follow_up == null, "one press chains only once")


func _test_expired_or_defended_link() -> void:
	_enter("SUBMIT_KATAGATAME_MOUNT")
	_arena.submission_by_red = false
	ArenaActions.defender_escapes(_arena)
	ArenaControls.buffer_follow_up(_arena, "", Vector2.UP)
	_expect(ArenaControls.can_link(_arena), "the real defender escape accepts the next RS move before landing")
	_arena.pending_slot = "reversal"
	_expect(not ArenaControls.can_link(_arena), "a changed outcome invalidates the earlier command")
	_arena.pending_slot = OriginalRoutes.COUNTER_SLOT
	_arena.frame_counter += _arena.input_buffer.tolerance_frames + 1
	_expect(not ArenaControls.can_link(_arena), "a gesture older than the input window expires")
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	_arena.fighter_b.advance_pose(duration + 0.01)
	_arena.fighter_a.advance_pose(duration + 0.01)
	_expect(_arena.active_clip.get_file() == GrapplingArena.idle_clip("GROUND_HALFGUARD"), "an expired command settles the completed escape in half guard")


func _advance_to_chain_frame() -> float:
	var chain: float = ChainWindow.seconds(_arena.active_clip + "_" + _arena._clip_track)
	_arena.fighter_b.advance_pose(chain + 0.02)
	_arena.fighter_a.advance_pose(chain + 0.02)
	return chain


func _test_chain_cuts_the_settle() -> void:
	# Original 0xf4: HA202 settles at frame 50 of 60; a buffered move starts there.
	_expect(is_equal_approx(ChainWindow.seconds("mirror/HG203_00_A"), 1.0), "HG203 chains at frame 60, mirrored or not")
	_expect(ChainWindow.seconds("HG000_00_A") < 0.0, "an idle has no chain frame")
	_enter("GROUND_OPENGUARD")
	_arena._trigger_action("major")
	var chain: float = _advance_to_chain_frame()
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(chain > 0.0 and _arena.is_transitioning and _arena.pending_state == "GROUND_SIDECTRL", "with nothing buffered the pass plays to its end")
	_enter("GROUND_OPENGUARD")
	_arena._trigger_action("major")
	ArenaControls.buffer_follow_up(_arena, "", Vector2.UP)
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.pending_state == "GROUND_SIDECTRL", "before the chain frame the pass keeps playing")
	_advance_to_chain_frame()
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.state_machine.current_state == "GROUND_SIDECTRL" and _arena.follow_up_ready, "the pass lands at its chain frame")
	_expect(_arena.active_clip.get_file() != GrapplingArena.idle_clip("GROUND_SIDECTRL"), "and the side control idle never starts")
	ArenaControls.poll(_arena, 1.0 / 60.0)
	# RS ↑ in side control is HG200 to north-south (original 1001, 8 directions).
	_expect(_arena.is_transitioning and _arena.pending_state == "GROUND_NORTHSOUTHNORMAL", "RS up buffered during the pass goes straight on to north-south")
