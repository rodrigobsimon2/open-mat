extends SceneTree
## Print of a venue built in the game, used as the showcase picture of an event
## that has no photograph (operator 07/12/2026: "UFC bjj open está sem print
## por trás"). Mounts the arena of the ruleset, hides the HUD and saves the
## 1080p frame.
## godot --path godot --resolution 1920x1080 -s tools/capture_venue_art.gd -- ufc_bjj_opens <out.png>
## On Linux: xvfb + VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json.

const SETTLE_FRAMES: int = 120


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 2:
		push_error("usage: -- <ruleset> <out.png>, got %s" % [args])
		quit(2)
		return
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.practice = true
	arena.opponent_ai = false
	arena.play_pre_fight_intro = false
	arena.ruleset = args[0]
	root.add_child(arena)
	current_scene = arena
	_shoot(arena, args[1])


func _shoot(arena: GrapplingArena, out_path: String) -> void:
	for frame: int in SETTLE_FRAMES:
		await process_frame
	for layer: Node in arena.find_children("*", "CanvasLayer", true, false):
		layer.set("visible", false)
	if arena.range_arc != null:
		arena.range_arc.visible = false  # the standing-range guide is HUD, not venue
	await process_frame
	await RenderingServer.frame_post_draw
	var error: Error = root.get_texture().get_image().save_png(out_path)
	print("venue art %s -> %s (%s)" % [arena.ruleset, out_path, error_string(error)])
	quit(0 if error == OK else 1)
