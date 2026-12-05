extends SceneTree
## Native completion library and defender tap trajectories, without visual approval.

const FINISH: Script = preload("res://arena/submission_finish.gd")
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	FINISH.install(rig)
	FINISH.install(rig)
	# Leg lock and guard submission completions ship in the extra libraries.
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(rig, library)
	_expect(FINISH.clip_for_state("NEUTRAL") == "", "no fake completion for unsupported state")
	_test_paired_library(rig)
	_test_defender_taps(rig)
	rig.free()
	_test_live_bout_finish()
	print("Godot submission finish tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _source_length(clip: String) -> float:
	## Manifest lengths come from the original YANM frame counts at 60 Hz.
	for path: String in [FINISH.LIBRARY_PATH] + ExtraMotion.LIBRARY_PATHS:
		var manifest: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(path.get_basename() + ".json")) as Dictionary
		for entry: Dictionary in manifest["clips"]:
			if entry["name"] == clip:
				return float(entry["length"])
	return -1.0


func _test_paired_library(rig: FighterRig) -> void:
	for state: String in FINISH.COMPLETION_CLIPS:
		var base: String = FINISH.clip_for_state(state)
		for role: String in ["A", "B"]:
			var clip: String = base + "_" + role
			_expect(rig.has_clip(clip), "completion pair available: " + clip)
			var animation: Animation = rig.anim_player.get_animation(clip)
			_expect(animation.loop_mode == Animation.LOOP_NONE, "completion does not loop")
			_expect(is_equal_approx(animation.length, _source_length(clip)), "full source timeline retained: %s %.2f s" % [clip, animation.length])
			rig.pose_clip_at(clip, false, animation.length)
			_expect(rig.get_pelvis_world_position().is_finite(), "terminal pose is finite")


func _test_defender_taps(rig: FighterRig) -> void:
	## Hand heights with the residual rotation layer decoded (29/11/2026): one
	## clear slap at frame 36 (26.7 cm, from 57.7 cm at frame 28, back to 35 cm)
	## and small pats afterwards. The three even 6 cm "taps" measured before were
	## the 1.4 degree steps of the coarse rotation keys, not the motion.
	var pelvis_start: Vector3
	for frame: int in [36, 68, 100]:
		rig.pose_clip_at("LD020_00_B", false, frame / 60.0)
		var pelvis: Vector3 = rig.get_pelvis_world_position()
		if frame == 36:
			pelvis_start = pelvis
		_expect(pelvis.distance_to(pelvis_start) < 0.04, "defender remains in armbar during tap")
	var heights: Dictionary = {}
	for frame: int in [28, 36, 48]:
		rig.pose_clip_at("LD020_00_B", false, frame / 60.0)
		heights[frame] = rig.get_bone_world_position("Bip L Hand").y
	_expect(heights[36] < heights[28] - 0.2, "defender slaps down (%.2f -> %.2f m)" % [heights[28], heights[36]])
	_expect(heights[48] > heights[36] + 0.05, "and lifts the hand again (%.2f m)" % heights[48])


func _test_live_bout_finish() -> void:
	var arena: GrapplingArena = load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	root.add_child(arena)
	arena.set_physics_process(false)
	for state: String in FINISH.COMPLETION_CLIPS:
		arena.reset_bout()
		arena._enter_idle_state(state)
		arena.contest = SubmissionContest.new(arena.submission_minigame, arena.attributes_a, arena.attributes_b, arena.state_machine.stamina_a, arena.state_machine.stamina_b)
		arena.contest.begin()
		arena.submission_minigame.attack_total = 99.9  # meter = int(attack - defense totals), 0x82cf45c0
		arena.submission_minigame.attacker_angle_deg = 0.0
		arena.submission_minigame.defender_angle_deg = 0.0
		arena._advance_submission(0.1)
		_test_live_terminal_pair(arena, state)
	arena.reset_bout()
	_expect(not arena.bout_finished and arena.fighter_b.current_clip() == "AA000_00_B", "Menu reset leaves terminal pose")
	arena.free()


func _test_live_terminal_pair(arena: GrapplingArena, state: String) -> void:
	var expected: String = FINISH.clip_for_state(state)
	_expect(arena.bout_finished and arena.active_clip == expected, "tapout starts completion: " + state)
	_expect(arena.fighter_b.current_clip() == expected + "_B", "defender plays tapping role")
	_expect(not arena.submission_minigame.active, "contest stops after tapout")
	arena.fighter_a.advance_pose(0.7)
	arena.fighter_b.advance_pose(0.7)
	_expect(arena.fighter_b.current_position() > 0.6, "tap animation advances after bout ends")
	arena.fighter_a.advance_pose(20.0)
	arena.fighter_b.advance_pose(20.0)
	ArenaControls.poll(arena, 0.1)
	_expect(arena.fighter_b.current_clip() == expected + "_B", "completion retains final pose instead of escape or idle")
	_expect(arena.pending_state == "" and not arena.is_transitioning, "completion cannot resolve into a gameplay transition")
