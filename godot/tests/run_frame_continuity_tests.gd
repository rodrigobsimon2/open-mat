extends SceneTree
## Frame-to-frame continuity over a real gameplay sequence (walk, clinch, the
## original transitions, submissions, escapes). Regression for the operator's
## 24/11/2026 report of jumps/broken frames: resetting every bone each frame let
## finished one-shots and loop seams fall to the rest pose for a frame.

const MAX_STEP_M: float = 0.30  # per 1/60 s; authored flying moves peak ~0.18 m
const DT: float = 1.0 / 60.0
const BONES: Array[String] = ["Bip Head", "Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip Pelvis"]
var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0
var _previous: Dictionary = {}
var _worst: float = 0.0
var _worst_at: String = ""


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.ground.enabled = false  # this suite names the original's clips
	_arena.set_physics_process(false)
	for frame: int in range(60):
		_frame("idle", Vector2.ZERO)
	for frame: int in range(150):
		_frame("walk", Vector2(cos(frame * 0.06), sin(frame * 0.06)))
	_engage()
	for slot: String in ["minor", "sub", "escape", "major", "minor", "major", "minor", "sub"]:
		_run_action(slot)
	_expect(_worst < MAX_STEP_M, "no bone jumps more than %.2f m in a frame (worst %.3f m at %s)" % [MAX_STEP_M, _worst, _worst_at])
	print("Godot frame continuity tests: %d passed, %d failed" % [_passed, _failed])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _engage() -> void:
	## Put Red in clinch range (a placement, not gameplay: continuity restarts after it).
	_arena.fighter_b.global_position = _arena.fighter_a.global_position + _arena.fighter_a.global_basis.z
	_arena._enter_idle_state("NEUTRAL")
	for frame: int in range(30):
		_frame("settle", Vector2.ZERO)
	_previous.clear()
	_worst = 0.0


func _run_action(slot: String) -> void:
	_arena._trigger_action(slot)
	for frame: int in range(200):
		_frame("%s/%s" % [_arena.state_machine.current_state, slot], Vector2.ZERO)
		if not _arena.is_transitioning and frame > 40:
			return


func _frame(tag: String, stick: Vector2) -> void:
	if _arena.state_machine.current_state == "NEUTRAL" and not _arena.is_transitioning:
		ArenaControls.apply_footwork(_arena, stick, DT)
	_arena.fighter_b.advance_pose(DT)
	_arena.fighter_a.advance_pose(DT)
	_arena._clamp_fighters_above_tatame()
	for rig: FighterRig in [_arena.fighter_a, _arena.fighter_b]:
		_measure(tag, rig)
	var separation: float = _arena.fighter_a.get_pelvis_world_position().distance_to(_arena.fighter_b.get_pelvis_world_position())
	if separation < 0.12:
		_expect(false, "%s: fighters collapsed onto each other (%.2f m)" % [tag, separation])


func _measure(tag: String, rig: FighterRig) -> void:
	var now: PackedVector3Array = PackedVector3Array()
	for bone: String in BONES:
		now.append(rig.get_bone_world_position(bone))
	if _previous.has(rig.name):
		var before: PackedVector3Array = _previous[rig.name]
		for index: int in range(now.size()):
			var moved: float = now[index].distance_to(before[index])
			if moved > _worst:
				_worst = moved
				_worst_at = "%s %s %s (%s)" % [tag, rig.name, BONES[index], rig.current_clip()]
	_previous[rig.name] = now
