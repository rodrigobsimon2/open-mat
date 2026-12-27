extends SceneTree
## Writes res://assets/clip_lengths.json: seconds of every paired clip the
## routes use (A track), for BoutSim (headless AI vs AI bouts without rigs).
## Run: godot --headless --path godot -s tools/dump_clip_lengths.gd


const LENGTHS_PATH: String = "res://assets/clip_lengths.json"


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	root.add_child(arena)
	arena.set_physics_process(false)
	var clips: Dictionary = {}
	var states: Dictionary = {}
	for state: String in GrapplingArena.STATE_TRANSITIONS:
		states[state] = true
	for state: String in GrapplingArena.BOTTOM_TRANSITIONS:
		states[state] = true
	for route: Dictionary in OriginalRoutes.data()["routes"]:
		states[route["state"]] = true
	for state: String in states:
		for track: String in ["A", "B"]:
			var table: Dictionary = GrapplingArena._routes_for_track(state, track)
			for slot: String in table:
				var clip: String = str((table[slot] as Dictionary).get("clip", ""))
				if clip != "":
					clips[clip] = true
	clips["MC101_00"] = true  # sprawl
	for clip: String in UfcGround.ways_out():
		clips[clip] = true
	var out: Dictionary = {}
	for clip: String in clips:
		MirrorBaker.ensure([arena.fighter_a, arena.fighter_b], clip)
		if arena.fighter_a.has_clip(clip + "_A"):
			out[clip] = snappedf(arena.fighter_a.anim_player.get_animation(clip + "_A").length, 0.001)
	var file: FileAccess = FileAccess.open(LENGTHS_PATH, FileAccess.WRITE)
	file.store_string(JSON.stringify(out, "\t", true))
	print("clips: %d" % out.size())
	arena.free()
	quit(0)
