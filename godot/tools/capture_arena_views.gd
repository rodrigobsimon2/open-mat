extends SceneTree
## Pictures of one walkable arena: each exit door seen from the floor, and the two
## blue fighter wearing the podium medals (gold over bronze, then silver alone).
## One arena for each run, so a software renderer stays within a few minutes.
## Usage (Linux, offscreen):
##   xvfb-run -a -s "-screen 0 1280x720x24" godot --fixed-fps 60 --path godot
##     --rendering-driver opengl3 --resolution 1280x720 -s tools/capture_arena_views.gd
##     -- <out_dir> <ruleset>   (ibjjf_open, ufc_bjj_opens, adcc_open, adcc_worlds)

const SETTLE_FRAMES: int = 60
const EYE_BACK_M: float = 7.0
const EYE_HEIGHT_M: float = 2.3
const MEDAL_EYE_M: float = 1.3


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() != 2:
		push_error("Expected an output directory and a ruleset, e.g. /tmp/views ibjjf_open; got %s" % [args])
		quit(2)
		return
	DirAccess.make_dir_recursive_absolute(args[0])
	var arena: GrapplingArena = await _arena(args[1])
	var camera: Camera3D = Camera3D.new()
	camera.fov = 65.0
	root.add_child(camera)
	await _exits(camera, args[0], args[1])
	await _medals(camera, arena, args[0], args[1])
	quit()


func _arena(ruleset: String) -> GrapplingArena:
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.ruleset = ruleset
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	await physics_frame
	arena.get_node("RenderBudget").process_mode = Node.PROCESS_MODE_DISABLED
	for canvas: Node in arena.get_children():
		if canvas is CanvasLayer:
			(canvas as CanvasLayer).visible = false
	RenderingServer.render_loop_enabled = false
	for _frame: int in range(SETTLE_FRAMES):
		await physics_frame
	return arena


func _exits(camera: Camera3D, out_dir: String, ruleset: String) -> void:
	var rules: BoutRules = BoutRules.named(ruleset)
	var way: VenueWalkway = VenueWalkway.for_rules(rules)
	var marks: Array[Vector2] = VenueLife.exit_marks(rules)
	for index: int in marks.size():
		var mark: Vector2 = marks[index]
		var eye: Vector2 = mark + (Vector2.ZERO - mark).normalized() * EYE_BACK_M
		var floor_y: float = way.floor_y(mark)
		var path: String = out_dir.path_join("%s_exit_%d.png" % [ruleset, index + 1])
		await _shot(camera, Vector3(eye.x, floor_y + EYE_HEIGHT_M, eye.y), Vector3(mark.x, floor_y + 1.4, mark.y), path)


func _medals(camera: Camera3D, arena: GrapplingArena, out_dir: String, ruleset: String) -> void:
	# Only blue wears them: PodiumMedal turns with the rig's rotation, which the
	# podium sets and a bout does not (red would carry his on the back). He is
	# shot from where red stands, with red hidden.
	var chest: Vector3 = arena.fighter_a.get_pelvis_world_position() + Vector3(0, 0.3, 0)
	var eye: Vector3 = chest + (arena.fighter_b.get_pelvis_world_position() - chest).normalized() * MEDAL_EYE_M
	arena.fighter_b.visible = false
	var worn: Array[PodiumMedal] = [PodiumMedal.hang(arena.fighter_a, 1), PodiumMedal.hang(arena.fighter_a, 3, 1)]
	await _shot(camera, eye, chest, out_dir.path_join("%s_medals_gold_bronze.png" % ruleset))
	for medal: PodiumMedal in worn:
		medal.free()
	PodiumMedal.hang(arena.fighter_a, 2)
	await _shot(camera, eye, chest, out_dir.path_join("%s_medals_silver.png" % ruleset))


func _shot(camera: Camera3D, from: Vector3, at: Vector3, path: String) -> void:
	camera.global_position = from
	camera.look_at(at)
	camera.make_current()
	RenderingServer.render_loop_enabled = true
	for _frame: int in 3:
		await process_frame
	await RenderingServer.frame_post_draw
	root.get_texture().get_image().save_png(path)
	RenderingServer.render_loop_enabled = false
	print("shot ", path)
