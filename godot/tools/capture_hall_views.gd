extends SceneTree
## Pictures of the IBJJF hall from a few fixed places (operator 11/12/2026: the
## technical and media corridor). The arena is the real one, the venue and its
## lights are drawn, so each picture takes tens of seconds on software Vulkan.
## Usage (Linux):
##   VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json xvfb-run -a godot
##     --fixed-fps 60 --path godot --resolution 1280x720 -s tools/capture_hall_views.gd
##     -- <out_dir> [view ...]   (views: corridor, public, along, press, operator, coaches)

## name -> [camera position, look-at point]
const VIEWS: Dictionary = {
	"corridor": [Vector3(0.0, 1.7, 3.0), Vector3(0.0, 1.0, 6.8)],
	"public": [Vector3(2.0, 1.9, 9.6), Vector3(-1.0, 1.0, 6.7)],
	"along": [Vector3(-16.5, 1.9, 6.9), Vector3(4.0, 1.0, 6.7)],
	"press": [Vector3(-3.4, 1.5, 4.9), Vector3(-5.6, 1.15, 6.3)],
	"operator": [Vector3(5.2, 1.5, 4.7), Vector3(7.9, 1.2, 6.4)],
	"coaches": [Vector3(-8.0, 1.5, 4.8), Vector3(-10.0, 1.2, 6.35)],
}
const SETTLE_FRAMES: int = 90


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var out_dir: String = args[0]
	DirAccess.make_dir_recursive_absolute(out_dir)
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	arena.ruleset = "ibjjf_grand_slam"
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	root.add_child(arena)
	await physics_frame
	arena.get_node("RenderBudget").process_mode = Node.PROCESS_MODE_DISABLED
	for canvas: Node in arena.get_children():
		if canvas is CanvasLayer:
			(canvas as CanvasLayer).visible = false
	var camera: Camera3D = Camera3D.new()
	camera.fov = 70.0
	root.add_child(camera)
	RenderingServer.render_loop_enabled = false
	for _frame: int in range(SETTLE_FRAMES):
		await physics_frame
	var names: PackedStringArray = args.slice(1) if args.size() > 1 else PackedStringArray(VIEWS.keys())
	for view: String in names:
		var row: Array = VIEWS[view]
		camera.global_position = row[0]
		camera.look_at(row[1])
		camera.make_current()
		RenderingServer.render_loop_enabled = true
		for _frame: int in 3:
			await process_frame
		await RenderingServer.frame_post_draw
		root.get_texture().get_image().save_png(out_dir.path_join(view + ".png"))
		RenderingServer.render_loop_enabled = false
		print("view ", view)
	quit()
