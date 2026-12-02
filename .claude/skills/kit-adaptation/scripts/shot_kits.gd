extends SceneTree
## Offscreen Create A Fighter captures of a fighter wearing kits.
## Run from the repo root (see SKILL.md, step 7):
##   xvfb-run -a -s "-screen 0 1920x1080x24" godot --path godot --rendering-driver opengl3 \
##     --resolution 1920x1080 -s ../.claude/skills/kit-adaptation/scripts/shot_kits.gd -- RASH_ID TRUNKS_ID OUT_DIR
## RASH_ID / TRUNKS_ID: kit ids from the JSON catalogs, "-" for the plain colour.
## Writes OUT_DIR/kit_000.png ... kit_270.png (front, 45, side, back, other side).


func _initialize() -> void:
	_run.call_deferred()


func _wait(frames: int) -> void:
	for i: int in range(frames):
		await process_frame


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 3:
		push_error("usage: -- RASH_ID TRUNKS_ID OUT_DIR")
		quit(1)
		return
	var screen: CreateAFighter = CreateAFighter.new()
	root.add_child(screen)
	await _wait(5)
	screen.open_category(CafEditRows.CATEGORIES.find("GEAR"))
	screen.profile.rashguard_kit = "" if args[0] == "-" else args[0]
	screen.profile.trunks_kit = "" if args[1] == "-" else args[1]
	screen._refresh()
	screen._process(0.016)
	await _wait(30)
	for angle: int in [0, 45, 90, 180, 270]:
		screen.preview.rig.rotation.y = deg_to_rad(angle)
		await _wait(8)
		root.get_texture().get_image().save_png(args[2].path_join("kit_%03d.png" % angle))
	print("shots done")
	quit()
