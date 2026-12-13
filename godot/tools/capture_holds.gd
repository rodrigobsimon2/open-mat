extends SceneTree
## Pictures of single holds from several sides (operador 11/12/2026: "tire
## capturas dessas posições e corrija elas"): each state in the arguments is
## entered, both sides (normal and mirrored), settled like
## measure_skin_crossing.gd and drawn from four cameras round the pair. The
## picture is the arena's own, with the separation pass on, in a plain studio
## (PlainStudio, no venue: ~2 s a picture after ~1 min of start, the venue took ~50 s).
## Writes <out_dir>/<STATE>.png, a sheet of 4 x 2 views; SHOTS=1 also saves each.
## Usage (Linux, software Vulkan):
##   VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json xvfb-run -a godot
##     --fixed-fps 60 --path godot --resolution 1280x720 -s tools/capture_holds.gd
##     -- <out_dir> STATE [STATE ...]
## SKIN_SEPARATION=0 in the environment draws the ragdoll as it is; FOCUS="Bip Head"
## looks at the middle of that bone of the two fighters, ZOOM=0.5 comes half as near.

const BLEND_FRAMES: int = 24
const SETTLE_FRAMES: int = 45
## One sheet per state: the four views of the normal side on top, the mirrored below.
const SHEET_CELL: Vector2i = Vector2i(640, 360)
## [yaw degrees round the pair, pitch degrees above the mat, distance m].
const VIEWS: Array[Vector3] = [Vector3(0, 38, 2.0), Vector3(90, 32, 2.0), Vector3(180, 38, 2.0), Vector3(270, 32, 2.0)]


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var out_dir: String = args[0]
	DirAccess.make_dir_recursive_absolute(out_dir)
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.opponent_ai = false
	arena.practice = true
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	await physics_frame
	arena.get_node("RenderBudget").process_mode = Node.PROCESS_MODE_DISABLED
	var camera: Camera3D = Camera3D.new()
	camera.fov = 40.0
	root.add_child(camera)
	PlainStudio.install(root, arena)
	RenderingServer.render_loop_enabled = false  # drawn only for the pictures, as capture_bout.gd
	for state: String in args.slice(1):
		var sheet: Image = Image.create(VIEWS.size() * SHEET_CELL.x, 2 * SHEET_CELL.y, false, Image.FORMAT_RGB8)
		for row: int in 2:
			await _enter(arena, state, 1 if row == 0 else -1)
			for view: int in VIEWS.size():
				var picture: Image = await _shot(arena, camera, VIEWS[view])
				if OS.has_environment("SHOTS"):
					picture.save_png(out_dir.path_join("%s_%s_%d.png" % [state, "n" if row == 0 else "m", view]))
				picture.resize(SHEET_CELL.x, SHEET_CELL.y)
				sheet.blit_rect(picture, Rect2i(Vector2i.ZERO, SHEET_CELL), Vector2i(view * SHEET_CELL.x, row * SHEET_CELL.y))
		sheet.save_png(out_dir.path_join(state + ".png"))
		print("sheet ", state)
	quit()


func _enter(arena: GrapplingArena, state: String, side: int) -> void:
	arena.turtle_side.side = side
	arena._enter_idle_state(state)
	for _frame: int in range(BLEND_FRAMES):
		await physics_frame
	arena.transition_serial += 1
	for _frame: int in range(SETTLE_FRAMES):
		await physics_frame


func _shot(arena: GrapplingArena, camera: Camera3D, view: Vector3) -> Image:
	var focus: String = OS.get_environment("FOCUS") if OS.has_environment("FOCUS") else "Bip Pelvis"
	var middle: Vector3 = (arena.fighter_a.get_bone_world_position(focus) + arena.fighter_b.get_bone_world_position(focus)) * 0.5
	middle.y = maxf(middle.y, 0.3)
	var around: Basis = Basis(Vector3.UP, deg_to_rad(view.x)) * Basis(Vector3.RIGHT, -deg_to_rad(view.y))
	var zoom: float = float(OS.get_environment("ZOOM")) if OS.has_environment("ZOOM") else 1.0
	camera.global_transform = Transform3D(around, middle + around * Vector3(0.0, 0.0, view.z * zoom)).looking_at(middle, Vector3.UP)
	camera.make_current()
	RenderingServer.render_loop_enabled = true
	for _frame: int in 2:
		await process_frame
	await RenderingServer.frame_post_draw
	var picture: Image = root.get_texture().get_image()
	RenderingServer.render_loop_enabled = false
	return picture
