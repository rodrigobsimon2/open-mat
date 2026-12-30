extends SceneTree
## Films what closes a bout, as the game plays it: 30 pictures a second, only the ones it saves are
## drawn. A whole ending, or a reel of the scenes one after the other.
## Usage (offscreen, see AGENTS.md): godot … --fixed-fps 60 -s tools/capture_post_bout.gd --
##   <folder> <ruleset> <submission|points|unanimous|draw|dq> <winner 0|1> <seed> [ticks a picture]
##   <folder> <ruleset> <scene>,<scene>… <winner 0|1> <seed> [ticks a picture]
## Prints "CUT <picture> <scene>" at every cut, for the captions.

const ARENA: String = "res://arena/grappling_arena.tscn"
const LONGEST_TICKS: int = 60 * 600
const LAST_TICKS: int = 120

var _folder: String
var _every: int = 2
var _pictures: int = 0


func _initialize() -> void:
	_run()


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 5:
		push_error(
			(
				"capture_post_bout: %s; expected folder, ruleset, ending or scenes, winner, seed"
				% [args]
			)
		)
		quit(1)
		return
	_folder = args[0]
	_every = int(args[5]) if args.size() > 5 else 2
	DirAccess.make_dir_recursive_absolute(_folder)
	RenderingServer.render_loop_enabled = false
	seed(int(args[4]))
	var arena: GrapplingArena = (load(ARENA) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = args[1]
	arena.event_uniform = true  # the blue and the red of the event: a black kit is lost next to the referee
	arena.opponent_ai = false
	root.add_child(arena)
	for _tick: int in 40:
		await physics_frame
	arena.ceremony._rng.seed = int(args[4])
	var scenes: PackedStringArray = (
		args[2].split(",") if args[2].is_valid_int() or "," in args[2] else PackedStringArray()
	)
	await _end(arena, "points" if scenes.size() else args[2], int(args[3]))
	if scenes.size():
		while arena.ceremony.phase == BoutCeremony.Phase.IDLE:  # it draws its own scenes as it sees the end
			await physics_frame
		arena.ceremony.playlist = _reel(scenes, PostBoutScenes.closes_plainly(arena.ruleset))
		for still: String in ["Crowd", "Corners"]:  # moving, they are most of the time a picture takes
			var people: Node = arena.get_node_or_null(still)
			if people != null:
				people.process_mode = Node.PROCESS_MODE_DISABLED
	await _film(arena)
	quit()


func _end(arena: GrapplingArena, method: String, winner: int) -> void:
	if method != "submission":
		arena.bout._finish(-1 if method == "draw" else winner, method)
		return
	arena._enter_idle_state("SUBMIT_ARMBAR_MOUNT")
	arena.submission_by_red = winner == 1
	for _tick: int in 20:
		await physics_frame
	ArenaBoutFlow.finish_submission(arena)


static func _reel(scenes: PackedStringArray, from_afar: bool) -> Array[Dictionary]:
	## Each scene with the people it films, as PostBoutScenes would cast it; `from_afar`, the arm raises as
	## the IBJJF and the ADCC see them.
	var reel: Array[Dictionary] = []
	for scene: String in scenes:
		var id: int = int(scene)
		var cast: Dictionary = PostBoutScenes.LINED_UP
		if id in PostBoutScenes.ROAMS or id in PostBoutScenes.STAYS:
			cast = PostBoutScenes.ALONE
		elif PostBoutScenes.BELTS.has(id):
			cast = PostBoutScenes.BELT
		elif id in PostBoutScenes.ARM_RAISES:
			cast = PostBoutScenes.ARM
		elif PostBoutScenes.SURE_AT_HORN.has(id):
			cast = {PostBoutScenes.SURE_AT_HORN[id]: PostBoutScenes.WINNER}
		ResourceLoader.load_threaded_request(CutsceneShot.path_of(id))
		if from_afar and cast == PostBoutScenes.ARM:
			reel.append(PostBoutScenes.far_raise(id, reel[-1]["line"] if reel.size() else 0))
			ResourceLoader.load_threaded_request(CutsceneShot.path_of(reel[-1]["line"]))
			continue
		reel.append({"scene": id, "cast": cast})
	return reel


func _film(arena: GrapplingArena) -> void:
	var ceremony: BoutCeremony = arena.ceremony
	var shown: int = 0
	var rest: int = 0
	for tick: int in LONGEST_TICKS:
		await physics_frame
		for child: Node in ceremony.get_children():
			if child is SubmissionReplay:
				child.queue_free()
				paused = false
		var scene: int = ceremony.playing.get("scene", 0)
		if scene != shown:
			shown = scene
			print("CUT %d %d" % [_pictures, scene])
		if tick % _every == 0:
			await process_frame
			RenderingServer.force_draw(false)
			root.get_texture().get_image().save_jpg("%s/%05d.jpg" % [_folder, _pictures], 0.88)
			_pictures += 1
		rest += int(ceremony.phase == BoutCeremony.Phase.DONE and ceremony.closed())
		if rest > LAST_TICKS:
			return
