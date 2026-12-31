extends SceneTree
## The ground clips of EA Sports UFC (mobile, 2014) driven through the real arena: takes, new
## trades, blocks, holds by stages, escapes and fingers (UfcGround, StagedHold, ClipFingers).

const SEAM_LIMIT_M: float = 0.25
const TICK: float = 1.0 / 60.0
var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_every_clip_is_in_the_bank()
	_test_stages_follow_the_meter()
	_test_draw()
	_test_shown_as_converted()
	_test_simulated_bout_gets_out_alike()
	_test_lessons_keep_the_games_clips()
	_test_camera_follows_the_banks_idles()
	_test_fingers()
	for key: String in UfcGround.data()["takes"]:
		for take: Dictionary in UfcGround.data()["takes"][key]:
			for side: int in [1, -1]:
				_test_take(key, take, side, false)
			_test_take(key, take, 1, true)
	_test_waits_as_it_landed()
	_test_own_block()
	_test_guard_lock_after_block()
	_test_game_block()
	for hold: String in UfcGround.data()["holds"]:
		_test_hold(hold, 1)
		_test_hold(hold, -1)
	_test_denied()
	print("Godot UFC ground tests: %d passed, %d failed" % [_passed, _failed])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_every_clip_is_in_the_bank() -> void:
	var clips: PackedStringArray = []
	for takes: Array in UfcGround.data()["takes"].values():
		for take: Dictionary in takes:
			clips.append_array([take["clip"], take.get("block", take["clip"]), take.get("idle", take["clip"])])
	for hold: String in UfcGround.data()["holds"]:
		for part: String in ["ATTEMPT_00", "ATTEMPT_01", "STAGE_0", "BREAK", "WIN_%d" % UfcGround.data()["holds"][hold]["wins"]]:
			clips.append("%s_%s" % [hold, part])
		for stage: int in range(1, StagedHold.STAGES + 1):
			clips.append_array(["%s_ENTER_%d" % [hold, stage], "%s_STAGE_%d" % [hold, stage]])
	for clip: String in clips:
		_expect(clip == "" or _arena._has_paired_clip(clip), clip + " exists as a pair")


func _test_stages_follow_the_meter() -> void:
	_expect(StagedHold.stage_for(0.0, 0) == 0 and StagedHold.stage_for(0.5, 0) == 3 and StagedHold.stage_for(1.0, 0) == 5, "a meter from empty to full spans the stages")
	_expect(StagedHold.stage_for(0.48, 3) == 3, "a small drop keeps the stage")
	_expect(StagedHold.stage_for(0.30, 3) == 2 and StagedHold.stage_for(0.0, 4) == 0, "a real drop leaves it")


func _test_draw() -> void:
	var ground: UfcGround = UfcGround.new()
	var entry: Dictionary = GrapplingArena._routes_for_track("GROUND_HALFGUARD", "A")["minor"]
	var seen: Dictionary = {}
	for _roll: int in 60:
		seen[str(ground.begin("GROUND_HALFGUARD", "A", entry, str(entry["clip"]), 1).get("clip", "own"))] = true
	_expect(seen.size() == 2 and seen.has("own"), "a move is drawn between the game's clip and the takes: %s" % [seen.keys()])
	ground.enabled = false
	_expect(ground.begin("GROUND_HALFGUARD", "A", entry, str(entry["clip"]), 1).is_empty(), "switched off, the game keeps its clip")
	var pass_to_mount: Dictionary = {"clip": "UG_TRANS_DOM_GUARD_MOUNT_LEFT_00", "next": "GROUND_MOUNT", "then": "A"}
	_expect(not ground.begin("GROUND_OPENGUARD", "A", pass_to_mount, str(pass_to_mount["clip"]), 1).is_empty(), "a trade only this bank has always plays its clip")


## The bank's pairs come out of each other already: the ragdoll would press them back in.
func _test_shown_as_converted() -> void:
	var ground: UfcGround = UfcGround.new()
	_expect(not ground.needs_ragdoll("UG_IDLE_MOUNT_DOWN") and not ground.needs_ragdoll("mirror/UG_IDLE_MOUNT_DOWN"), "a clip of the bank is shown as it is")
	_expect(ground.needs_ragdoll("HD201_00") and ground.needs_ragdoll("mirror/HD201_00"), "the original's clips keep the ragdoll")
	ground.simulate = true
	_expect(ground.needs_ragdoll("UG_IDLE_MOUNT_DOWN"), "unless a measurement asks for it")


## BoutSim ends a hold like the arena, though it shows none.
func _test_simulated_bout_gets_out_alike() -> void:
	var ground: UfcGround = UfcGround.new()
	var entry: Dictionary = GrapplingArena._routes_for_track("GROUND_SIDECTRL", "A")["sub_page2_alt"]
	ground.begin("GROUND_SIDECTRL", "A", entry, str(entry["clip"]), 1)
	ground.follow(0.1)
	var early: Dictionary = ground.escape_entry(str(entry["next"]), "GROUND_SIDECTRL", 1)
	_expect(early.get("next", "") == "GROUND_SIDECTRL", "an attempt stopped at once leaves the pair where it was")
	ground.follow(0.9)
	_expect(ground.hold.stage == StagedHold.STAGES and ground.peak == 0.9, "the stage follows the meter with no pair to show")
	_expect(ground.escape_entry(str(entry["next"]), "GROUND_SIDECTRL", 1).get("next", "") == "NEUTRAL", "out of the last stage both stand up")
	var lengths: Dictionary = JSON.parse_string(FileAccess.get_file_as_string("res://assets/clip_lengths.json")) as Dictionary
	for clip: String in UfcGround.ways_out():
		if not BejjMoves.is_own(clip):  # the player alone has those: BoutSim never plays them
			_expect(lengths.has(clip), clip + " has its length in the simulation")


func _test_lessons_keep_the_games_clips() -> void:
	var coach: PracticeCoach = PracticeCoach.new()
	coach.arena = _arena
	root.add_child(coach)
	coach.select(0)
	_expect(not _arena.ground.enabled, "a lesson shows the clip it talks about")
	coach.select(PracticeLessons.index(PracticeLessons.FREE))
	_expect(_arena.ground.enabled, "free practice has every take")
	coach.free()


func _test_camera_follows_the_banks_idles() -> void:
	# The original's ground cameras were placed around its own idles; the bank's have another origin
	# and face the other way (seen 26/12/2026: the mount waited at the edge of the picture).
	for pair: Array in [["GROUND_MOUNT", "UG_IDLE_MOUNT_DOWN"], ["GROUND_SIDECTRL", "mirror/UG_IDLE_SIDECONTROL_DOWN"], ["GROUND_HALFGUARD", "mirror/UG_IDLE_HALFGUARD_DOWN"], ["GROUND_OPENGUARD", "UG_IDLE_GUARD_DOWN"]]:
		for side: int in [1, -1]:
			_arena.ground._idle = {}
			_arena.turtle_side.side = side
			_arena._enter_idle_state(pair[0])
			_advance(1.0)
			var home: Vector3 = _pair_in_camera_space()
			_expect(_arena.camera_space.transform == Transform3D.IDENTITY, pair[0] + " of the game keeps its cameras")
			var shown: String = UfcGround.oriented(str(pair[1]).trim_prefix("mirror/"), str(pair[1]).begins_with("mirror/") != (side < 0))
			_arena.ground._idle = {"state": pair[0], "clip": shown}
			_arena._enter_idle_state(pair[0])
			_advance(1.0)
			var off: float = _pair_in_camera_space().distance_to(home)
			_expect(_arena.active_clip == shown and off < 0.15, "%s side %d stays where the cameras look (%.2f m)" % [shown, side, off])
	_arena.ground._idle = {}


func _pair_in_camera_space() -> Vector3:
	var middle: Vector3 = (_arena.fighter_a.get_pelvis_world_position() + _arena.fighter_b.get_pelvis_world_position()) * 0.5
	var seen: Vector3 = _arena.camera_space.global_transform.affine_inverse() * middle
	return Vector3(seen.x, 0.0, seen.z)


func _test_fingers() -> void:
	var rig: FighterRig = _arena.fighter_a
	var turn: Quaternion = Quaternion(Vector3(1.0, 2.0, 3.0).normalized(), 0.7)
	_expect(ClipFingers.mirror(ClipFingers.mirror(turn, Vector3.UP), Vector3.UP).is_equal_approx(turn), "mirrored twice, a turn is itself")
	var bones: Array[String] = ["Bip L Finger1"]
	var other: Array[String] = ["Bip R Finger1"]
	var fingers: ClipFingers = ClipFingers.new(rig.skeleton)
	var clip: Animation = rig.anim_player.get_animation("UG_IDLE_MOUNT_DOWN_A")
	var straight: Quaternion = fingers.at(clip, other, 0.3, false)[0]
	_expect(fingers.at(clip, bones, 0.3, true)[0].is_equal_approx(ClipFingers.mirror(straight, Vector3.UP)), "mirrored, the left hand shows the right one")
	_expect(fingers.at(rig.anim_player.get_animation("HD201_00_A"), bones, 0.0, false).is_empty(), "the original's clips key no finger")
	rig.pose_clip_at("UG_IDLE_MOUNT_DOWN_A", true, 0.0)
	for _tick: int in 30:
		rig.advance_pose(TICK)
	var shown: Quaternion = rig.skeleton.get_bone_pose_rotation(rig.skeleton.find_bone("Bip L Finger1"))
	_expect(shown.angle_to(fingers.at(clip, bones, rig.current_position(), false)[0]) < 0.01, "the hand follows the clip's own fingers")


func _place(state: String, track: String, side: int, by_red: bool) -> void:
	_arena.bout_finished = false
	_arena.turtle_side.side = side
	_arena.blue_track = GrapplingArena._other_track(track) if by_red else track
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena.submission_minigame.active = false
	_arena.state_machine.stamina_a = StaminaPool.new()
	_arena.state_machine.stamina_b = StaminaPool.new()
	_arena.ground = UfcGround.new()
	_arena._enter_idle_state(state)
	if state == "NEUTRAL":
		_advance(1.0)  # out of the blend: a shot is measured from where the two stand


func _route_playing(state: String, track: String, clip: String) -> Dictionary:
	for entry: Dictionary in GrapplingArena._routes_for_track(state, track).values():
		if str(entry["clip"]) == clip:
			return entry.duplicate()
	return {}


func _advance(seconds: float) -> void:
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(seconds)


func _start(key: String, take: Dictionary, side: int, by_red: bool, locked: bool = false) -> Dictionary:
	var where: PackedStringArray = key.split("|")
	_place(where[0], where[1], side, by_red)
	if locked:
		PositionHold.hold(_arena, not by_red, TICK)
		_advance(PositionHold.BLEND_SEC + TICK)
		_expect(PositionHold.is_playing(_arena, not by_red), "guard locked before pass")
	var entry: Dictionary = _route_playing(where[0], where[1], where[2])
	_expect(not entry.is_empty(), key + " is a move of the position")
	if entry.is_empty():
		return {}
	entry["take"] = take
	ArenaActions.perform(_arena, "minor" if not take.has("hold") else "sub", entry, by_red)
	return entry


func _test_take(key: String, take: Dictionary, side: int, by_red: bool) -> void:
	var label: String = "%s %s side %d%s" % [key, take["clip"], side, " by Red" if by_red else ""]
	var entry: Dictionary = _start(key, take, side, by_red)
	if entry.is_empty():
		return
	_expect(_arena.is_transitioning and _arena.active_clip.trim_prefix("mirror/") == take["clip"], label + " plays the take")
	_expect(_arena.active_clip.begins_with("mirror/") == (side * int(take["clip_side"]) < 0), label + " is on the measured side")
	var actor: FighterRig = _arena.fighter_b if by_red else _arena.fighter_a
	_expect(actor.current_clip().ends_with("_" + str(take["blue"])), label + " has the actor on his own track")
	_advance(actor.anim_player.current_animation_length - 0.02)
	var before: Array[Vector3] = _pelvises()
	_advance(0.03)
	_expect(_arena.state_machine.current_state == str(entry["next"]), label + " arrives")
	var then: String = str(entry.get("then", "A"))
	_expect(_arena.blue_track == (GrapplingArena._other_track(then) if by_red and entry["next"] != "NEUTRAL" else then), label + " leaves Blue on the route's track")
	var kept: int = side * ControlScheme.end_side(entry) if TurtleSide.keeps_side(str(entry["next"])) else 1
	_expect(_arena.turtle_side.side == kept, label + " settles on the route's side")
	if str(take.get("idle", "")) == "" and not take.has("hold"):
		return
	_expect(UfcGround.is_own(_arena.active_clip.trim_prefix("mirror/")), label + " waits in the bank's own idle")
	_advance(0.3)
	var after: Array[Vector3] = _pelvises()
	_expect(maxf(before[0].distance_to(after[0]), before[1].distance_to(after[1])) < SEAM_LIMIT_M, label + " does not jump into the idle")
	_submission_off()


func _pelvises() -> Array[Vector3]:
	return [_arena.fighter_a.get_pelvis_world_position(), _arena.fighter_b.get_pelvis_world_position()]


func _submission_off() -> void:
	if _arena.contest != null:
		_arena.contest.cancel()


## The idle stays while the position does, and goes with it.
func _test_waits_as_it_landed() -> void:
	var key: String = "GROUND_HALFGUARD|A|HD201_00"
	_start(key, UfcGround.data()["takes"][key][0], 1, false)
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	var landed: String = _arena.active_clip
	_arena._enter_idle_state("GROUND_SIDECTRL")
	_expect(_arena.active_clip == landed, "settling again in the position keeps how they wait (%s)" % landed)
	_arena._enter_idle_state("GROUND_MOUNT")
	_expect(_arena.active_clip.trim_prefix("mirror/") == GrapplingArena.idle_clip("GROUND_MOUNT"), "another position has the game's own idle")


func _test_own_block() -> void:
	var key: String = "GROUND_HALFGUARD|A|HD201_00"
	for side: int in [1, -1]:
		_start(key, UfcGround.data()["takes"][key][0], side, false)
		_arena.transition_frames = 6
		TransitionDefense.defend(_arena)
		_expect(_arena.active_clip.trim_prefix("mirror/") == "UG_TRANS_DOM_HALFGUARD_SIDECONTROL_RIGHT_01", "the bank's block answers its take (%s)" % _arena.active_clip)
		_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
		_expect(_arena.state_machine.current_state == "GROUND_HALFGUARD" and _arena.blue_track == "A" and _arena.turtle_side.side == side, "blocked, everything is as before (side %d)" % side)


func _test_guard_lock_after_block() -> void:
	for key: String in ["GROUND_OPENGUARDCLINCH|A|HB200_00", "GROUND_OPENGUARDCLINCH|A|HB201_00"]:
		for take: Dictionary in UfcGround.data()["takes"][key]:
			_check_locked_pass(key, take)


func _check_locked_pass(key: String, take: Dictionary) -> void:
	for side: int in [1, -1]:
		for red: bool in [true, false]:
			_start(key, take, side, red, true)
			_advance(6 * TICK)
			_arena.transition_frames = 6
			TransitionDefense.defend(_arena)
			_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
			_expect(_arena.active_clip.ends_with("UG_IDLE_GUARD_DOWN"), "Mobile block landed")
			_check_pair_distance(not red, "%s %s side %d red %s" % [key, take.clip, side, red])
			var idle: String = GrapplingArena.idle_clip("GROUND_OPENGUARDCLINCH")
			_expect(PositionHold.is_playing(_arena, not red), "bottom keeps the lock")
			_expect(PositionHold.rig_of(_arena, red).current_clip().ends_with(idle + "_A"), "top shares the original guard")
			_expect(PositionHold.release(_arena, not red), "R2 releases the lock")
			_expect(PositionHold.rig_of(_arena, not red).current_clip().ends_with(idle + "_B"), "bottom returns to original guard")


func _check_pair_distance(holder_red: bool, label: String) -> void:
	# Calibration, 31/12/2026: with Ethan, peak pelvis distance across 90 ticks
	# was 0.797–0.851 m mixing the two banks and 0.410–0.439 m realigning the pair.
	var peak: float = 0.0
	for tick: int in 90:
		PositionHold.hold(_arena, holder_red, TICK)
		_advance(TICK)
		var hips: Array[Vector3] = _pelvises()
		peak = maxf(peak, hips[0].distance_to(hips[1]))
	_expect(peak < 0.60, "%s: hips separated by %.3f m with R2 held" % [label, peak])


func _test_game_block() -> void:
	## A take without a block of its own is answered by the game's, on the game's tracks.
	var key: String = "GROUND_OPENGUARD|A|HA202_00"
	var answer: Dictionary = TransitionDefense.answer_for("GROUND_OPENGUARD", "A", "HA202_00")
	_start(key, UfcGround.data()["takes"][key][0], 1, false)
	_arena.transition_frames = 6
	TransitionDefense.defend(_arena)
	_expect(answer.has("block") and _arena.active_clip.trim_prefix("mirror/") == str(answer.get("block")), "the game's block answers a take without one (%s)" % _arena.active_clip)
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	_expect(_arena.state_machine.current_state == "GROUND_OPENGUARD" and _arena.active_clip.trim_prefix("mirror/") == GrapplingArena.idle_clip("GROUND_OPENGUARD"), "and the pair is back in the game's guard")


func _hold_key(hold: String) -> Array:
	for key: String in UfcGround.data()["takes"]:
		for take: Dictionary in UfcGround.data()["takes"][key]:
			if take.get("hold", "") == hold:
				return [key, take]
	return []


func _lock(hold: String, side: int) -> String:
	## Blue locks the hold; returns the position it came from.
	var found: Array = _hold_key(hold)
	_start(found[0], found[1], side, false)
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	return str(found[0]).get_slice("|", 0)


func _chase_step() -> float:
	return TICK


func _chase(progress: float, seconds: float) -> void:
	for _tick: int in int(seconds / _chase_step()):
		_arena.ground.advance_hold(_arena, progress)
		_advance(_chase_step())


func _test_hold(hold: String, side: int) -> void:
	var label: String = "%s side %d" % [hold, side]
	var origin: String = _lock(hold, side)
	var track: String = str(UfcGround.data()["holds"][hold]["track"])
	_expect(_arena.ground.hold != null and _arena.ground.hold.stage == 0 and _arena.active_clip.ends_with(hold + "_STAGE_0"), label + " starts at the first stage (%s)" % _arena.active_clip)
	_expect(_arena.fighter_a.current_clip().ends_with("_" + track), label + " keeps the attacker on his track")
	_chase(0.55, 9.0)
	_expect(_arena.active_clip.ends_with(hold + "_STAGE_3"), label + " waits in the stage of the meter (%s)" % _arena.active_clip)
	_chase(1.0, 9.0)
	_expect(_arena.active_clip.ends_with(hold + "_STAGE_5"), label + " reaches the last (%s)" % _arena.active_clip)
	var escape: Dictionary = _arena.ground.hold._leave("BREAK", "NEUTRAL", false, _arena.turtle_side.side)
	_test_way_out(escape, true, "NEUTRAL", 1, label + " broken")
	_lock(hold, side)
	_chase(0.1, 0.2)
	_test_way_out(_arena.ground.escape_entry(_arena.state_machine.current_state, origin, _arena.turtle_side.side), true, origin, side, label + " denied")
	_lock(hold, side)
	_arena._trigger_action("escape")
	_finish_way_out(origin, side, label + " let go")
	_lock(hold, side)
	ArenaBoutFlow.finish_submission(_arena)
	_walk_out()
	_expect((hold + "_WIN_") in _arena.active_clip and _arena.fighter_a.current_clip().ends_with("_" + track), label + " ends in its tap (%s)" % _arena.active_clip)
	_arena._physics_process(TICK)
	_expect(_arena.fight_camera.finish_clip == "", label + " keeps the camera out of the original's finish shot")


func _test_way_out(entry: Dictionary, by_red: bool, to: String, side: int, label: String) -> void:
	_submission_off()
	_expect(not entry.is_empty(), label + " has a way out")
	ArenaActions.perform(_arena, OriginalRoutes.COUNTER_SLOT, entry, by_red)
	_finish_way_out(to, side, label)


func _walk_out() -> void:
	## Through the stages on the way to the clip that ends the hold (run_hold_exit_tests).
	for _step: int in 60:
		if _arena.hold_exit != null:
			_advance(0.05)


func _finish_way_out(to: String, side: int, label: String) -> void:
	_expect(_arena.is_transitioning, label + " plays a clip")
	var attacker_track: String = _arena.fighter_a.current_clip().right(1)
	_walk_out()
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	_expect(_arena.state_machine.current_state == to, "%s ends in %s (%s)" % [label, to, _arena.state_machine.current_state])
	_expect(_arena.turtle_side.side == side, label + " ends on the side it came from")
	if to != "NEUTRAL":
		_expect(_arena.blue_track == attacker_track, label + " gives the attacker his position back")


func _test_denied() -> void:
	var denied: Dictionary = UfcGround.data()["denied"]
	for state: String in denied:
		for origin: String in denied[state]:
			for side: int in [1, -1]:
				_place(state, "A", side, false)
				var entry: Dictionary = _arena.ground.escape_entry(state, origin, side)
				_test_way_out(entry, true, origin, side * int(entry["side_rel"]), "%s from %s denied" % [state, origin])
			_arena.ground.peak = 0.6
			_expect(_arena.ground.escape_entry(state, origin, 1).is_empty(), state + " once deep, is escaped the game's way")
