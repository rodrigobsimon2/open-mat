extends SceneTree
## Out of every stage of every staged hold, by every way there is, no body turns over (HoldExit,
## StagedHold.leaves_from). Regression of 30/12/2026: a break, a tap or a denied attempt played from
## a middle stage turned one body up to 165 degrees in the blend ("de ponta cabeça um pro outro").

## Most a trunk or a pair of hips turns between two clips. A hold's own first and last clips are at
## 2 to 14 degrees; the worst way kept is the trade of the heel hook for the Achilles, 63. Calibration.
const MOST_TURN_DEG: float = 65.0
## Longest way before the clip that ends the hold: a tap caught in the first stage of the mounted
## armbar, seven seconds of its own clips. A meter that fills has the pair further on by then.
const LONGEST_WALK_SEC: float = 2.6
const STEP: float = 0.05
## Position -> slot of the trade for another submission, which plays a clip of the game.
const TRADES: Dictionary = {
	"SUBMIT_ARMBAR_GUARD": "sub", "SUBMIT_TRIANGLE_GUARD": "sub_fourth", "SUBMIT_OMOPLATA": "sub_fourth",
	"SUBMIT_HEELHOOK": "sub_third", "SUBMIT_KNEEBAR": "sub_fourth", "SUBMIT_KIMURA_SIDE": "sub",
}


## The arena, writing down how far each body has to turn at every change of clip.
class TurnArena:
	extends GrapplingArena
	var worst: float = 0.0
	var worst_at: String = ""

	func _axes() -> Array[Vector3]:
		var out: Array[Vector3] = []
		for rig: FighterRig in [fighter_a, fighter_b]:
			out.append((rig.get_head_world_position() - rig.get_pelvis_world_position()).normalized())
			out.append((rig.get_bone_world_position("Bip R Thigh") - rig.get_bone_world_position("Bip L Thigh")).normalized())
		return out

	func _compute_aligned_anchor(clip_base: String, looped: bool, backwards: bool = false) -> void:
		var before: Array[Vector3] = _axes()
		var from: String = fighter_a.current_clip()
		super._compute_aligned_anchor(clip_base, looped, backwards)
		var after: Array[Vector3] = _axes()
		for axis: int in before.size():
			var turn: float = rad_to_deg(before[axis].angle_to(after[axis]))
			if turn > worst:
				worst = turn
				worst_at = "%s -> %s" % [from, clip_base]


var _arena: TurnArena
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var scene: Node = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	scene.set_script(TurnArena)
	_arena = scene as TurnArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_expect(HoldExit.pace_for(0.4) == HoldExit.LEAST_PACE and HoldExit.pace_for(2.0) == 2.0 and HoldExit.pace_for(9.0) == HoldExit.TOP_PACE, "the longer the way, the faster")
	for bank: Dictionary in [UfcGround.data(), BejjMoves.data()]:
		for hold: String in bank["holds"]:
			_test_hold(hold, bank)
	_test_half_way("UG_KNEEBAR_HALF")
	_test_reset_forgets_the_way()
	_test_nothing_cuts_the_way()
	_test_time_to_stand_up()
	_test_practice_rests_after_the_tap()
	print("Godot hold exit tests: %d passed, %d failed" % [_passed, _failed])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_hold(hold: String, bank: Dictionary) -> void:
	for stage: int in StagedHold.STAGES + 1:
		var side: int = 1 if stage % 2 == 0 else -1
		for way: String in ["denied", "let go", "tap", "break", "trade"]:
			if way == "break" and stage < StagedHold.DEEP_STAGE:
				continue
			var state: String = _place(hold, bank, stage, side)
			if way == "trade" and not TRADES.has(state):
				continue
			_leave(way, state)
			_expect_clean_way("%s stage %d side %d, %s" % [hold, stage, side, way], "" if way == "tap" else _arena.pending_state)


## Blue holds `hold`, waiting in `stage`. Returns the position.
func _place(hold: String, bank: Dictionary, stage: int, side: int) -> String:
	var found: Array = _take_of(hold, bank)
	var where: PackedStringArray = str(found[0]).split("|")
	var entry: Dictionary = _route(where)
	_arena.bout_finished = false
	_arena.submission_minigame.active = false
	_arena.state_machine.stamina_a = StaminaPool.new()
	_arena.state_machine.stamina_b = StaminaPool.new()
	_arena.ground = UfcGround.new()
	_arena.turtle_side.side = side
	_arena.blue_track = where[1]
	_arena._enter_idle_state(where[0])
	entry["take"] = found[1]
	ArenaActions.perform(_arena, "sub", entry, false)
	_until(func() -> bool: return not _arena.is_transitioning)
	_arena.ground.hold.stage = stage
	_arena._enter_idle_state(_arena.state_machine.current_state)
	_advance(1.0)
	_arena.worst = 0.0
	return _arena.state_machine.current_state


func _take_of(hold: String, bank: Dictionary) -> Array:
	for key: String in bank["takes"]:
		for take: Dictionary in bank["takes"][key]:
			if take.get("hold", "") == hold:
				return [key, take]
	return []


func _route(where: PackedStringArray) -> Dictionary:
	for entry: Dictionary in GrapplingArena._routes_for_track(where[0], where[1]).values():
		if str(entry["clip"]) == where[2]:
			return entry.duplicate()
	for route: Dictionary in BejjMoves.routes(where[0], where[1]):
		if str(route["clip"]) == where[2]:
			return BejjMoves.entry_of(route)
	return {}


func _leave(way: String, state: String) -> void:
	var hold: StagedHold = _arena.ground.hold
	match way:
		"tap":
			ArenaBoutFlow.finish_submission(_arena)
		"let go":
			_arena._trigger_action("escape")
		"trade":
			_arena._trigger_action(TRADES[state])
		"break":
			_defend(hold._leave("BREAK", "NEUTRAL", false, _arena.turtle_side.side))
		_:
			_defend(hold._leave("ATTEMPT_01", hold._origin, false, _arena.turtle_side.side))


func _defend(entry: Dictionary) -> void:
	if _arena.contest != null:
		_arena.contest.cancel()
	ArenaActions.perform(_arena, OriginalRoutes.COUNTER_SLOT, entry, true)


func _expect_clean_way(label: String, next: String) -> void:
	var walked: float = _until(func() -> bool: return _arena.hold_exit == null)
	_expect(walked <= LONGEST_WALK_SEC, "%s: on the way for %.2f s" % [label, walked])
	_expect(_arena.worst <= MOST_TURN_DEG, "%s: a body turns %d degrees, %s" % [label, _arena.worst, _arena.worst_at])
	if next == "":
		_expect("_WIN_" in _arena.active_clip, label + " gets to the tap (%s)" % _arena.active_clip)
		return
	_until(func() -> bool: return not _arena.is_transitioning)
	_expect(_arena.state_machine.current_state == next, "%s ends in %s (%s)" % [label, next, _arena.state_machine.current_state])


## Caught between two stages, the pair goes on from there or turns back.
func _test_half_way(hold: String) -> void:
	for way: String in ["denied", "tap"]:
		_place(hold, UfcGround.data(), 2, 1)
		_arena.ground.advance_hold(_arena, 0.6)
		_advance(0.4)
		var clip: String = _arena.active_clip
		var at: float = _arena.fighter_a.current_position()
		_leave(way, "")
		_expect(_arena.active_clip == clip and is_equal_approx(_arena.fighter_a.current_position(), at), way + " half way starts from where they are")
		_expect((_arena.fighter_a.anim_player.get_playing_speed() < 0.0) == (way == "denied"), way + " half way takes the right direction")
		_expect_clean_way("%s half way, %s" % [hold, way], "" if way == "tap" else _arena.pending_state)


func _test_reset_forgets_the_way() -> void:
	_place("UG_OMOPLATA_GUARD", UfcGround.data(), 3, 1)
	_leave("denied", "")
	_expect(_arena.hold_exit != null, "a deep omoplata goes back through its stages")
	_arena._enter_idle_state("NEUTRAL")
	_expect(_arena.hold_exit == null and not _arena.is_transitioning, "put somewhere else, the pair forgets the way out")


## Blue may ask for the next move before a clip ends, not while they are still on the way to it.
func _test_nothing_cuts_the_way() -> void:
	_place("UG_OMOPLATA_GUARD", UfcGround.data(), 1, 1)
	_arena._trigger_action("sub_fourth")
	var cut: bool = false
	for _step: int in 60:
		if _arena.hold_exit == null:
			break
		cut = cut or ChainWindow.reached(_arena)
		_advance(STEP)
	_expect(not cut, "no command cuts the way out of a hold")


## The guillotine broken ends with both still on the mat; the other breaks, on their feet.
func _test_time_to_stand_up() -> void:
	for row: Array in [["UG_GUILLOTINE_GUARD", 0.7, 0.9], ["UG_KNEEBAR_HALF", 0.2, 0.3]]:
		_place(row[0], UfcGround.data(), 5, 1)
		_leave("break", "")
		_expect(_arena.settle_sec > row[1] and _arena.settle_sec < row[2], "%s broken stands up in %.2f s" % [row[0], _arena.settle_sec])
		_until(func() -> bool: return not _arena.is_transitioning)


## Free practice puts the pair up again some time after the tap: the way there is not that time.
func _test_practice_rests_after_the_tap() -> void:
	var coach: PracticeCoach = PracticeCoach.new()
	coach.arena = _arena
	root.add_child(coach)
	coach.set_physics_process(false)
	coach.select(PracticeLessons.index(PracticeLessons.FREE))
	_place("UG_ARMBAR_MOUNT", UfcGround.data(), 0, 1)
	_leave("tap", "")
	_expect(_arena.hold_exit != null, "the tap from the first stage has a way to go")
	coach._physics_process(1.0)
	_expect(coach.elapsed == 0.0, "the rest does not count on the way")
	_until(func() -> bool: return _arena.hold_exit == null)
	coach._physics_process(1.0)
	_expect(coach.elapsed == 1.0, "and does from the tap on")
	coach.free()


func _until(done: Callable) -> float:
	var seconds: float = 0.0
	while not done.call() and seconds < 12.0:
		_advance(STEP)
		seconds += STEP
	return seconds


func _advance(seconds: float) -> void:
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(seconds)
