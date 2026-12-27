extends SceneTree
## AnimationCycle: original YATR repeat windows (kind 0/1) and seam blending.
## Evidence: analysis/motion_assets/motion_cycle_events_probe (24/11/2026).

const FOOT_BONE: String = "Bip R Foot"
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var rig: FighterRig = _make_rig(Color.BLUE)
	var opponent: FighterRig = _make_rig(Color.RED)
	_test_native_window(rig)
	_test_partner_window(opponent)
	_test_one_shot_clip(rig)
	_test_finished_one_shot_holds_its_pose(rig)
	_test_end_keeps_the_caches(rig)
	_test_wrap_inside_window(rig)
	_test_step_seam_is_blended(rig)
	_test_invalid_delta_ignored(rig)
	rig.free()
	opponent.free()
	print("Godot animation cycle tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _make_rig(tint: Color) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(tint)
	return rig


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_native_window(rig: FighterRig) -> void:
	rig.play_clip("HA000_00_A", true, 0.0)
	var cycle: AnimationCycle = rig.animation_cycle
	_expect(cycle.native_window, "HA000 idle reads YATR repeat window")
	_expect(is_equal_approx(cycle.start_seconds, 15.0 / 60.0), "window starts at frame 15, got %f" % cycle.start_seconds)
	_expect(is_equal_approx(cycle.end_seconds, 215.0 / 60.0), "window ends at frame 215, got %f" % cycle.end_seconds)


func _test_partner_window(rig: FighterRig) -> void:
	# Regression (29/11/2026): LE000_00_A marks its loop (frames 0-75 of 117) and
	# LE000_00_B does not; the pair drifted out of step after the first loop.
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(rig, library)
	_expect(AnimationCycle.window_events("LE000_00_B") == AnimationCycle.events_for("LE000_00_A"), "a role without loop markers reads its partner's")
	_expect(AnimationCycle.window_events("LE000_00_A") == AnimationCycle.events_for("LE000_00_A"), "a role with markers keeps its own")
	_expect(AnimationCycle.window_events("no_such_clip").is_empty(), "an unknown clip has no window events")
	rig.play_clip("LE000_00_B", true, 0.0)
	_expect(rig.animation_cycle.native_window, "the unmarked role loops inside the pair's window")
	_expect(is_equal_approx(rig.animation_cycle.end_seconds, 75.0 / 60.0), "its window ends at frame 75, got %f" % rig.animation_cycle.end_seconds)


func _test_one_shot_clip(rig: FighterRig) -> void:
	rig.play_clip("HA000_00_A", false, 0.0)
	var cycle: AnimationCycle = rig.animation_cycle
	_expect(not cycle.enabled, "non-repeated request disables cycling")
	_expect(not cycle.native_window, "one-shot keeps full clip range")
	rig.play_clip("AA220_00_A", true, 0.0)
	_expect(not cycle.native_window, "step ending in event 2 has no authored loop window")
	_expect(cycle.enabled, "step repetition is a prototype adaptation")


func _test_finished_one_shot_holds_its_pose(rig: FighterRig) -> void:
	# Regression (29/11/2026): a stopped player was still advanced every frame,
	# 1.3 to 1.8 ms per rig; the held pose must stay exactly as the clip left it.
	rig.play_clip("HA000_00_A", false, 0.0)
	var length: float = rig.anim_player.get_animation("HA000_00_A").length
	for _step: int in range(8):
		rig.advance_pose(length / 6.0)
	_expect(not rig.animation_cycle.running(rig.anim_player), "the one-shot has finished")
	var hand: Vector3 = rig.get_bone_world_position("Bip L Hand")
	var pelvis: Vector3 = rig.get_bone_world_position("Bip Pelvis")
	for _step: int in range(5):
		rig.advance_pose(1.0 / 60.0)
	_expect(
		rig.get_bone_world_position("Bip L Hand").distance_to(hand) < 0.0005
		and rig.get_bone_world_position("Bip Pelvis").distance_to(pelvis) < 0.0005,
		"a finished one-shot keeps its last pose while nothing else plays"
	)
	rig.play_clip("HA000_00_A", true, 0.0)
	rig.advance_pose(0.2)
	_expect(rig.anim_player.is_playing(), "the next clip plays normally afterwards")


func _test_end_keeps_the_caches(rig: FighterRig) -> void:
	# Regression (27/12/2026, "a finalização trava/buga o game"): a clip that finished cleared the
	# player's caches, and the next one took 30 ms a fighter to start.
	var seen: Dictionary = {"cleared": 0, "ended": []}
	var count: Callable = func() -> void: seen["cleared"] += 1
	var ended: Callable = func(clip: String) -> void: (seen["ended"] as Array).append(clip)
	rig.pose_clip_at("HA000_00_A", false, 0.0)
	rig.anim_player.caches_cleared.connect(count)
	rig.clip_finished.connect(ended)
	var length: float = rig.anim_player.get_animation("HG201_00_A").length
	for backwards: bool in [false, true]:
		rig.pose_clip_at("HG201_00_A", false, length if backwards else 0.0)
		rig.crossfade_to("HG201_00_A", false, 0.0, backwards)
		rig.advance_pose(length * 0.5)
		_expect(absf(rig.current_position() - length * 0.5) < 0.01, "halfway, backwards %s (%.2f)" % [backwards, rig.current_position()])
		for _step: int in 3:
			rig.advance_pose(length * 0.3)
		_expect(absf(rig.current_position() - (0.0 if backwards else length)) < 0.001, "it rests on its last pose, backwards %s (%.4f)" % [backwards, rig.current_position()])
	_expect(seen["ended"] == ["HG201_00_A", "HG201_00_A"], "each end is told once (%s)" % [seen["ended"]])
	rig.crossfade_to("HG201_00_A", false, 0.0)
	rig.crossfade_to("HG201_00_A", false, 0.0)
	rig.advance_pose(0.2)
	_expect(absf(rig.current_position() - 0.2) < 0.001, "asked again after its end it starts over (%.2f)" % rig.current_position())
	rig.advance_pose(length)
	rig.play_clip("HG201_00_A", false, 0.0)
	rig.advance_pose(0.1)
	_expect(absf(rig.current_position() - 0.1) < 0.001, "and so by play_clip (%.2f)" % rig.current_position())
	_expect(seen["cleared"] == 0, "the caches were cleared %d times" % seen["cleared"])
	rig.anim_player.caches_cleared.disconnect(count)
	rig.clip_finished.disconnect(ended)


func _test_wrap_inside_window(rig: FighterRig) -> void:
	rig.pose_clip_at("HA000_00_A", true, 215.0 / 60.0 - 0.005)
	var cycle: AnimationCycle = rig.animation_cycle
	var before: int = cycle.completed_cycles
	rig.advance_pose(1.0 / 60.0)
	var position: float = rig.current_position()
	_expect(cycle.completed_cycles == before + 1, "crossing window end counts one cycle")
	_expect(position >= cycle.start_seconds and position < cycle.start_seconds + 1.0 / 60.0, "wrap lands after frame 15, got %f" % position)
	_expect(rig.pose_blend.active(), "seam starts a pose blend")
	rig.play_clip("HA000_00_A", true, 0.0)
	_expect(cycle.completed_cycles == before + 1, "repeated play request preserves cycle progress")


func _test_step_seam_is_blended(rig: FighterRig) -> void:
	var clip: String = "AA220_00_A"
	var length: float = rig.anim_player.get_animation(clip).length
	rig.pose_clip_at(clip, true, length - 1.0 / 60.0)
	for _frame: int in range(3):
		rig.advance_pose(1.0 / 180.0)
	var before: Vector3 = rig.get_bone_world_position(FOOT_BONE)
	rig.advance_pose(1.0 / 60.0)
	var jump: float = rig.get_bone_world_position(FOOT_BONE).distance_to(before)
	_expect(rig.animation_cycle.completed_cycles >= 1, "step wrapped during sampled frame")
	_expect(rig.anim_player.is_playing(), "float-rounded end does not stop the repeated clip")
	_expect(jump < 0.08, "foot does not snap across the step seam, moved %.3f m" % jump)


func _test_invalid_delta_ignored(rig: FighterRig) -> void:
	rig.pose_clip_at("HA000_00_A", true, 1.0)
	var position: float = rig.current_position()
	rig.animation_cycle.advance(rig, NAN)
	rig.animation_cycle.advance(rig, -1.0)
	_expect(is_equal_approx(rig.current_position(), position), "NaN or negative delta leaves position unchanged")
