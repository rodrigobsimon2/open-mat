extends SceneTree
## Prints, per arena hold, how smoothly the drawn bodies move from one tick to the next
## (operator 13/12/2026: "a maioria delas parece ter um gap e travamentos, pulos de quadro").
## Hands, feet, head and pelvis of both fighters are followed while the hold plays: the
## jump of a tick is the second difference of the position (what the eye reads as a pop),
## p95 and worst in mm; `ms` is the mean time of a physics tick.
## It draws the ragdoll as it is, as the original does; SKIN_SEPARATION=1 in the
## environment turns the separation pass on.
## Run: godot --headless --fixed-fps 60 --path godot -s tools/measure_pose_smoothness.gd -- [STATE ...]

const BLEND_FRAMES: int = 24
const SETTLE_FRAMES: int = 45
const SAMPLE_FRAMES: int = 180
const BONES: PackedStringArray = ["Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip Head", "Bip Pelvis"]


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.opponent_ai = false
	arena.practice = true
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	await physics_frame
	var states: Array = Array(OS.get_cmdline_user_args())
	if states.is_empty():
		states = GrapplingArena.STATE_TRANSITIONS.keys()
	print("state\tp95_mm\tworst_mm\tworst bone\tms")
	var all: PackedFloat32Array = []
	for state: String in states:
		if state != "NEUTRAL":
			all.append_array(await _measure(arena, state))
	all.sort()
	print("ALL HOLDS p95 %.2f mm, worst %.2f mm" % [all[all.size() * 95 / 100], all[all.size() - 1]])
	arena.free()
	quit()


func _positions(arena: GrapplingArena) -> PackedVector3Array:
	var out: PackedVector3Array = []
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		for bone: String in BONES:
			out.append(rig.get_bone_world_position(bone))
	return out


func _measure(arena: GrapplingArena, state: String) -> PackedFloat32Array:
	if OS.has_environment("SIDE"):
		arena.turtle_side.side = int(OS.get_environment("SIDE"))
	arena._enter_idle_state(state)
	for _frame: int in range(BLEND_FRAMES):
		await physics_frame
	arena.transition_serial += 1
	for _frame: int in range(SETTLE_FRAMES):
		await physics_frame
	var before: PackedVector3Array = _positions(arena)
	await physics_frame
	var now: PackedVector3Array = _positions(arena)
	var jumps: PackedFloat32Array = []
	var worst: float = 0.0
	var worst_bone: String = ""
	var began: int = Time.get_ticks_usec()
	for _frame: int in range(SAMPLE_FRAMES):
		await physics_frame
		var next: PackedVector3Array = _positions(arena)
		for index: int in range(next.size()):
			var jump: float = (next[index] - now[index] * 2.0 + before[index]).length() * 1000.0
			jumps.append(jump)
			if jump > worst:
				worst = jump
				worst_bone = "%s.%s" % ["AB"[index / BONES.size()], BONES[index % BONES.size()]]
		before = now
		now = next
	var ms: float = (Time.get_ticks_usec() - began) / 1000.0 / SAMPLE_FRAMES
	var sorted: PackedFloat32Array = jumps.duplicate()
	sorted.sort()
	print("%s\t%.2f\t%.2f\t%s\t%.2f" % [state, sorted[sorted.size() * 95 / 100], worst, worst_bone, ms])
	return jumps
