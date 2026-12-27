extends "res://tools/measure_skin_crossing.gd"
## How much of one body is inside the other while the ground clips of EA Sports UFC (mobile, 2014)
## play in the arena, ragdoll and mat contact included (operator 26/12/2026: "sem atravessamentos
## visiveis"). Prints, per clip, the worst moment: vertices inside, the deepest and where.
## Run: godot --headless --fixed-fps 60 --path godot -s tools/measure_ufc1_crossing.gd -- [part/parts] [clip…]
## SIMULATE=1 lets the ragdoll move them, as it does the game's own clips.
## BUILD=0.95,0.85 gives both that muscle and weight. GI=1 measures the techniques of the gi (BeJJ).
## `2/3` measures the second third of the bank, to run the parts side by side. The game's own clips can be named too.

const EVERY_SEC: float = 0.30
## Every STRIDE-th vertex is tested and the count scaled.
const STRIDE: int = 4
const WARM_FRAMES: int = 20


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.opponent_ai = false
	arena.practice = true
	arena.play_pre_fight_intro = false
	arena.ground.simulate = OS.has_environment("SIMULATE")
	root.add_child(arena)
	await physics_frame
	for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
		ExtraMotion.install(rig, _bank())
		if OS.has_environment("BUILD"):
			var build: PackedStringArray = OS.get_environment("BUILD").split(",")
			HumanAssembler.reshape(rig, float(build[0]), float(build[1]))
		bodies[rig] = HumanAssembler.part("body").mixed(HumanAssembler.look_of(rig).morph_weights())
	print("clip\tmoments\tmean_inside\tworst_inside\tdeepest_cm\tat_sec\twhere")
	for clip: String in _asked():
		await _measure_clip(arena, clip)
	arena.free()
	quit()


func _bank() -> String:
	return ExtraMotion.GI_GROUND_PATH if OS.has_environment("GI") else ExtraMotion.UFC1_GROUND_PATH


func _asked() -> PackedStringArray:
	var clips: PackedStringArray = OS.get_cmdline_user_args()
	var part: PackedInt32Array = [1, 1]
	if not clips.is_empty() and "/" in clips[0]:
		part = [int(clips[0].get_slice("/", 0)), int(clips[0].get_slice("/", 1))]
		clips = clips.slice(1)
	if clips.is_empty():
		for name: String in (load(_bank()) as AnimationLibrary).get_animation_list():
			if name.ends_with("_A"):
				clips.append(name.trim_suffix("_A"))
	var mine: PackedStringArray = []
	for index: int in clips.size():
		if index % part[1] == part[0] - 1:
			mine.append(clips[index])
	return mine


func _measure_clip(arena: GrapplingArena, clip: String) -> void:
	arena.state_machine.current_state = "GROUND_MOUNT"
	arena.is_transitioning = true
	arena.pending_state = ""
	arena._play_paired_aligned(clip, false, false, "A", 0.0)
	arena.transition_serial += 1
	for rig: FighterRig in bodies:
		rig.anim_player.speed_scale = 0.0
	for _frame: int in WARM_FRAMES:  # the bodies settle on the first pose
		await physics_frame
	for rig: FighterRig in bodies:
		rig.anim_player.speed_scale = 1.0
	var length: float = arena.fighter_a.anim_player.current_animation_length
	var moments: int = maxi(2, int(length / EVERY_SEC) + 1)
	var total: float = 0.0
	var worst: Array = [-1, 0.0, 0.0, ""]
	for moment: int in moments:
		var at: float = arena.fighter_a.current_position()
		var seen: Array = await _inside(arena)
		total += seen[0]
		worst[1] = maxf(worst[1], seen[1])
		if seen[0] > worst[0]:
			worst = [seen[0], worst[1], at, seen[2]]
		for _frame: int in roundi(length / (moments - 1) * 60.0) - 2:
			await physics_frame
	print("%s\t%d\t%d\t%d\t%.1f\t%.2f\t%s" % [clip, moments, total / moments, worst[0], float(worst[1]) * 100.0, worst[2], worst[3]])


## [vertices inside, deepest, the pair of regions with most of them] as the arena draws them now.
func _inside(arena: GrapplingArena) -> Array:
	var rigs: Array[FighterRig] = [arena.fighter_a, arena.fighter_b]
	var posed: Array[PackedVector3Array] = [body_points(rigs[0]), body_points(rigs[1])]
	var walls: Array[StaticBody3D] = []
	for side: int in 2:
		walls.append(solid(rigs[side], posed[side]))
		walls[side].collision_layer = BODY_LAYER
		root.add_child(walls[side])
		walls[side].position.y = 100.0 * side
	await physics_frame
	var space: PhysicsDirectSpaceState3D = root.get_world_3d().direct_space_state
	var found: Dictionary = {}
	var inside: int = 0
	var deepest: float = 0.0
	for side: int in 2:
		var lift: Vector3 = walls[1 - side].position
		var box: AABB = _box(posed[1 - side])
		var names: PackedStringArray = _names(rigs[side])
		for vertex: int in range(0, posed[side].size(), STRIDE):
			if not box.has_point(posed[side][vertex]):
				continue
			var depth: float = depth_inside(space, posed[side][vertex] + lift)
			if depth > 0.0:
				inside += STRIDE
				deepest = maxf(deepest, depth)
				var key: String = "%s.%s em %s" % ["AB"[side], names[vertex], nearest_region(rigs[1 - side], posed[side][vertex])]
				found[key] = int(found.get(key, 0)) + STRIDE
	for wall: StaticBody3D in walls:
		wall.free()
	var keys: Array = found.keys()
	keys.sort_custom(func(a: String, b: String) -> bool: return found[a] > found[b])
	return [inside, deepest, "; ".join(keys.slice(0, 3).map(func(key: String) -> String: return "%s %d" % [key, found[key]]))]


var _region_names: Dictionary = {}


func _names(rig: FighterRig) -> PackedStringArray:
	if not _region_names.has(rig):
		_region_names[rig] = regions_of(rig)
	return _region_names[rig]


static func _box(points: PackedVector3Array) -> AABB:
	var box: AABB = AABB(points[0], Vector3.ZERO)
	for point: Vector3 in points:
		box = box.expand(point)
	return box
