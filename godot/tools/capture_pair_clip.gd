extends SceneTree
## Films a pair of clips on two fighters of the project, without arena, ragdoll or mat contact:
## what is seen is the clip itself. For judging converted clips.
## The library has <clip>_A and <clip>_B. Writes <output folder>/<clip>.png with six moments of each
## clip, two views side by side, and with FILM=1 every picture, 30 a second, in <clip>/%04d.png.
## Usage (Linux, offscreen):
##   xvfb-run -a -s "-screen 0 64x64x24" godot --path godot --rendering-driver opengl3
##     --resolution 64x64 -s tools/capture_pair_clip.gd -- <library.res> <output folder> <clip…>

const FPS: float = 30.0
const VIEW: Vector2i = Vector2i(480, 360)
const MOMENTS: int = 6
## Yaw round the pair of the two cameras, and how high they look from, in degrees.
const YAWS: PackedFloat32Array = [35.0, 125.0]
const PITCH: float = 24.0
const DISTANCE_M: float = 2.9
const FOLLOWED: String = "Bip Pelvis"

var _fighters: Array[FighterRig] = []
var _cameras: Array[Camera3D] = []
## Where the clips are in the fighters' player.
var _from: String = "pair/"


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 3:
		push_error("expected <library.res> <output folder> <clip…>, got %s" % args)
		quit(1)
		return
	var library: AnimationLibrary = load(args[0])
	_add_fighter(Color(0.75, 0.12, 0.1), "face_00", library)
	_add_fighter(Color(0.1, 0.25, 0.8), "face_01", library)
	_add_studio()
	DirAccess.make_dir_recursive_absolute(args[1])
	await _shot(args[2], 0.0)  # the first picture of a run comes out empty
	for clip: String in args.slice(2):
		var length: float = library.get_animation(clip + "_A").length
		(await _sheet(clip, length)).save_png(args[1].path_join(clip + ".png"))
		if OS.has_environment("FILM"):
			await _film(clip, length, args[1].path_join(clip))
	quit()


func _film(clip: String, length: float, folder: String) -> void:
	DirAccess.make_dir_recursive_absolute(folder)
	for frame: int in int(length * FPS) + 1:
		(await _shot(clip, frame / FPS)).save_png(folder.path_join("%04d.png" % frame))


func _add_fighter(tint: Color, face: String, library: AnimationLibrary) -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(tint, face)
	rig.anim_player.add_animation_library("pair", library)
	_fighters.append(rig)


func _add_studio() -> void:
	for yaw: float in YAWS:
		var view: SubViewport = SubViewport.new()
		view.size = VIEW
		view.render_target_update_mode = SubViewport.UPDATE_ALWAYS
		root.add_child(view)
		var camera: Camera3D = Camera3D.new()
		camera.fov = 40.0
		view.add_child(camera)
		_cameras.append(camera)
	root.add_child(PlainStudio._mat())
	var sun: DirectionalLight3D = DirectionalLight3D.new()
	sun.rotation_degrees = Vector3(-50.0, 30.0, 0.0)
	sun.shadow_enabled = true
	sun.light_energy = 0.6
	root.add_child(sun)
	var world: WorldEnvironment = WorldEnvironment.new()
	world.environment = Environment.new()
	world.environment.background_mode = Environment.BG_COLOR
	world.environment.background_color = Color(0.55, 0.57, 0.62)
	world.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	world.environment.ambient_light_color = Color.WHITE
	world.environment.ambient_light_energy = 0.55
	root.add_child(world)


func _shot(clip: String, seconds: float) -> Image:
	var middle: Vector3 = Vector3.ZERO
	for index: int in _fighters.size():
		var rig: FighterRig = _fighters[index]
		rig.pose_clip_at(_from + "%s_%s" % [clip, "AB"[index]], false, seconds)
		rig.twist_bones.apply()
		middle += rig.get_bone_world_position(FOLLOWED) / _fighters.size()
	middle.y = 0.45
	var aim: Array = _aim(middle)
	for index: int in _cameras.size():
		var around: Basis = Basis(Vector3.UP, deg_to_rad(YAWS[index])) * Basis(Vector3.RIGHT, -deg_to_rad(PITCH))
		_cameras[index].look_at_from_position(aim[0] + around * Vector3(0.0, 0.0, aim[1]), aim[0])
	await process_frame
	await RenderingServer.frame_post_draw
	var picture: Image = Image.create(VIEW.x * _cameras.size(), VIEW.y, false, Image.FORMAT_RGB8)
	for index: int in _cameras.size():
		var seen: Image = _cameras[index].get_viewport().get_texture().get_image()
		seen.convert(Image.FORMAT_RGB8)
		picture.blit_rect(seen, Rect2i(Vector2i.ZERO, VIEW), Vector2i(index * VIEW.x, 0))
	return picture


## [where the cameras look, from how far] for a pair whose middle is known.
func _aim(middle: Vector3) -> Array:
	return [middle, DISTANCE_M]


## Six moments of the clip, from the first to the last, two to a row.
func _sheet(clip: String, length: float) -> Image:
	var cell: Vector2i = Vector2i(VIEW.x * YAWS.size(), VIEW.y)
	var sheet: Image = Image.create(cell.x * 2, cell.y * MOMENTS / 2, false, Image.FORMAT_RGB8)
	for moment: int in MOMENTS:
		var shot: Image = await _shot(clip, length * moment / (MOMENTS - 1))
		sheet.blit_rect(shot, Rect2i(Vector2i.ZERO, cell), Vector2i(moment % 2 * cell.x, moment / 2 * cell.y))
	return sheet
