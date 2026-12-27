extends SceneTree
## Writes res://assets/clip_lengths.json: seconds of every paired clip the
## routes use (A track), for BoutSim (headless AI vs AI bouts without rigs).
## Run: godot --headless --path godot -s tools/dump_clip_lengths.gd
## With `-- gi` it only adds the clips of the gi's own routes and leaves every other length as it is.


const LENGTHS_PATH: String = "res://assets/clip_lengths.json"


func _init() -> void:
	call_deferred("_add_gi" if "gi" in OS.get_cmdline_user_args() else "_run")


func _add_gi() -> void:
	var lengths: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(LENGTHS_PATH)) as Dictionary
	for clip: String in lengths.keys().filter(func(name: String) -> bool: return name.begins_with(UfcGround.GI_PREFIX)):
		lengths.erase(clip)
	var library: AnimationLibrary = load(ExtraMotion.GI_GROUND_PATH) as AnimationLibrary
	var clips: Array = UfcGround.gi_data()["routes"].map(func(route: Dictionary) -> String: return route["clip"])
	for clip: String in clips + Array(UfcGround.ways_out()):
		if clip.begins_with(UfcGround.GI_PREFIX):
			lengths[clip] = snappedf(library.get_animation(clip + "_A").length, 0.001)
	_write(lengths)
	quit(0)


static func _write(lengths: Dictionary) -> void:
	var file: FileAccess = FileAccess.open(LENGTHS_PATH, FileAccess.WRITE)
	file.store_string(JSON.stringify(lengths, "\t", true))
	print("clips: %d" % lengths.size())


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
	_write(out)
	arena.free()
	quit(0)
