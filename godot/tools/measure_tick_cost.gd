extends SceneTree
## What one tick of an arena costs outside the drawing: scripts, poses and physics, with
## each group of people switched off in turn, the physics tick apart from the step that runs
## once a drawn frame (operator 24/12/2026: on his laptop a frame
## took twice its drawing time, measure_quality_cost.gd). Interleaved rounds, median.
##   godot --headless --fixed-fps 60 --path godot -s tools/measure_tick_cost.gd -- [ruleset…]

const ARENA: PackedScene = preload("res://arena/grappling_arena.tscn")
const WARM_UP_TICKS: int = 240
const SAMPLE_TICKS: int = 180
const ROUNDS: int = 3
## Node classes that pose the people around the fight.
const PEOPLE: PackedStringArray = ["VenueStaff", "Crowd", "CornerCoaches", "IbjjfBackgroundBouts"]

var _arena: GrapplingArena


func _initialize() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	print("ruleset\tvariant\tboth_ms\tphysics_tick_ms\tframe_step_ms")
	for ruleset: String in (args if not args.is_empty() else PackedStringArray(["ibjjf_open"])):
		await _measure(ruleset)
	quit(0)


func _measure(ruleset: String) -> void:
	_arena = ARENA.instantiate()
	_arena.ruleset = ruleset
	root.add_child(_arena)
	for tick: int in WARM_UP_TICKS:
		await process_frame
	var variants: PackedStringArray = PackedStringArray(["all"]) + PEOPLE + PackedStringArray(["no people", "no physics server"])
	var samples: Dictionary = {}
	for round_index: int in ROUNDS:
		for variant: String in variants:
			_switch(variant, false)
			samples[variant] = (samples.get(variant, []) as Array) + [await _sample()]
			_switch(variant, true)
	for variant: String in variants:
		var rows: Array = samples[variant]
		rows.sort_custom(func(a: PackedFloat64Array, b: PackedFloat64Array) -> bool: return a[0] < b[0])
		var row: PackedFloat64Array = rows[rows.size() >> 1]
		print("%s\t%s\t%.2f\t%.2f\t%.2f" % [ruleset, variant if variant in ["all", "no people", "no physics server"] else "no " + variant, row[0], row[1], row[2]])
	_arena.free()
	await process_frame


func _switch(variant: String, on: bool) -> void:
	if variant == "no physics server":
		PhysicsServer3D.set_active(on)
	for type: String in PEOPLE:
		if variant == type or variant == "no people":
			for node: Node in _arena.find_children("*", type, true, false):
				node.process_mode = Node.PROCESS_MODE_INHERIT if on else Node.PROCESS_MODE_DISABLED


func _sample() -> PackedFloat64Array:
	## Median ms of a physics tick (scripts and the physics server) and of the step that
	## runs once a drawn frame, told apart by the tree's two signals.
	var ticks: Array[float] = []
	var steps: Array[float] = []
	for tick: int in SAMPLE_TICKS:
		await physics_frame
		var tick_started: int = Time.get_ticks_usec()
		await process_frame
		var step_started: int = Time.get_ticks_usec()
		ticks.append((step_started - tick_started) / 1000.0)
		await physics_frame
		steps.append((Time.get_ticks_usec() - step_started) / 1000.0)
	ticks.sort()
	steps.sort()
	return [ticks[ticks.size() >> 1] + steps[steps.size() >> 1], ticks[ticks.size() >> 1], steps[steps.size() >> 1]]
