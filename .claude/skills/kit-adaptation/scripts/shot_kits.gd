extends SceneTree
## Offscreen captures of the created fighter wearing kits, many pairs per run.
## Run from the repo root (see SKILL.md, step 7):
##   xvfb-run -a -s "-screen 0 1920x1080x24" godot --path godot --rendering-driver opengl3 \
##     --resolution 1920x1080 -s ../.claude/skills/kit-adaptation/scripts/shot_kits.gd -- OUT_DIR RASH_ID:TRUNKS_ID ...
## RASH_ID / TRUNKS_ID: kit ids from the JSON catalogs, "-" for the plain garment.
## Writes OUT_DIR/RASH_ID__TRUNKS_ID.png: front, 45°, side, back, other side.
## (The editor has no GEAR rows since 13/12/2026, so this builds a CafPreview.)

const ANGLES: Array[int] = [0, 45, 90, 180, 270]
const SHOT: Vector2i = Vector2i(380, 1000)


func _initialize() -> void:
	_run.call_deferred()


func _wait(frames: int) -> void:
	for i: int in range(frames):
		await process_frame


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 2:
		push_error("usage: -- OUT_DIR RASH_ID:TRUNKS_ID ...")
		quit(1)
		return
	var stage: Control = Control.new()
	root.add_child(stage)
	for pair: String in args.slice(1):
		await _shoot(stage, pair.get_slice(":", 0), pair.get_slice(":", 1), args[0])
	print("shots done")
	quit()


func _shoot(stage: Control, rash: String, trunks: String, out_dir: String) -> void:
	var profile: CafProfile = CafProfile.new()
	profile.rashguard_kit = "" if rash == "-" else rash
	profile.trunks_kit = "" if trunks == "-" else trunks
	var backdrop: ColorRect = ColorRect.new()
	backdrop.color = Color(0.45, 0.45, 0.48)
	backdrop.size = Vector2(SHOT)
	stage.add_child(backdrop)
	var preview: CafPreview = CafPreview.create(stage, profile, Rect2(Vector2.ZERO, Vector2(SHOT)))
	await _wait(20)
	var strip: Image = Image.create(SHOT.x * ANGLES.size(), SHOT.y, false, Image.FORMAT_RGBA8)
	for index: int in range(ANGLES.size()):
		preview.rig.rotation.y = deg_to_rad(ANGLES[index])
		await _wait(6)
		var frame: Image = root.get_texture().get_image()
		frame.convert(Image.FORMAT_RGBA8)
		strip.blit_rect(frame, Rect2i(Vector2i.ZERO, SHOT), Vector2i(SHOT.x * index, 0))
	strip.save_png(out_dir.path_join("%s__%s.png" % [rash, trunks]))
	preview.queue_free()
	backdrop.queue_free()
	await _wait(2)
