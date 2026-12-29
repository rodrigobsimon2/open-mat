extends "res://tools/capture_pair_clip.gd"
## Takes the picture of every move the STORE sells (MoveCatalog.on_sale): the pair at the moment of
## the clip that says what it is. Writes assets/caf/shop/moves/<id>.png; with a folder as argument,
## writes there a strip of moments of each move instead, to choose MOMENT and VIEWS from.
## Usage: xvfb-run -a -s "-screen 0 64x64x24" godot --path godot --rendering-driver opengl3
##   --resolution 64x64 -s tools/capture_move_stills.gd [-- <folder of the strips>]

const STILL: Vector2i = Vector2i(384, 288)
const STRIP: PackedFloat32Array = [0.2, 0.35, 0.5, 0.65, 0.8]
## [share of the clip, which of the two cameras], where the middle seen from the first says little.
const MOMENTS_OF: Dictionary = {
	"back_triangle": [0.65, 0],
	"banana_split": [0.5, 1],
	"BJ_1": [0.35, 0],
	"BJ_10": [0.6, 1],
	"BJ_49": [0.65, 1],
	"BJ_50": [0.65, 1],
	"BJ_51": [0.5, 1],
	"BJ_54": [0.35, 1],
	"BJ_55": [0.5, 1],
	"BJ_60": [0.5, 1],
	"BJ_62": [0.65, 0],
	"BJ_63": [0.65, 1],
	"BJ_64": [0.5, 1],
	"BJ_67": [0.5, 1],
	"BJ_77": [0.65, 1],
	"BJ_84": [0.65, 0],
	"BJ_85": [0.65, 0],
	"BJ_94": [0.65, 0],
	"BJ_98": [0.65, 0],
	"BJ_107": [0.65, 0],
	"BJ_108": [0.5, 1],
	"berimbolo": [0.65, 1],
	"flying_heel_hook": [0.65, 0],
	"jumping_armbar": [0.8, 1],
	"jumping_triangle": [0.8, 0],
	"kani_basami": [0.5, 1],
	"o_goshi": [0.3, 1],
	"omoplata_sweep": [0.5, 1],
	"tai_otoshi": [0.5, 1],
	"uchi_mata": [0.35, 0],
	"UG_TRANS_DOM_GUARD_HALFGUARD": [0.8, 1],
	"UG_TRANS_DOM_GUARD_SIDECONTROL": [0.8, 0],
	"UG_TRANS_DOM_HALFGUARD_MOUNT": [0.65, 1],
	"UG_TRANS_DOM_HALFGUARD_SIDECONTROL": [0.65, 1],
	"UG_TRANS_HALFGUARD_GUARD": [0.65, 1],
	"UG_TRANS_SIDECONTROL_GUARD": [0.65, 0],
	"UG_TRANS_SUB_HALFGUARD_GUARD": [0.8, 1],
	"UG_TRANS_SUB_MOUNT_HALFGUARD": [0.65, 0],
	"UG_TRANS_SUB_SIDECONTROL_HALFGUARD": [0.65, 1],
}
## The pair fills the picture: distance for each metre from its middle to its furthest joint.
const REACH: float = 2.75
const JOINTS: PackedStringArray = [
	"Bip Head",
	"Bip Pelvis",
	"Bip L Hand",
	"Bip R Hand",
	"Bip L Foot",
	"Bip R Foot",
	"Bip L Calf",
	"Bip R Calf"
]


func _run() -> void:
	_from = ""
	_add_fighter(Color(0.1, 0.25, 0.8), "face_01", null)
	_add_fighter(Color(0.75, 0.12, 0.1), "face_00", null)
	_add_studio()
	await _shot("AA000_00", 0.0)  # the first picture of a run comes out empty
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var folder: String = (
		args[0] if not args.is_empty() else ProjectSettings.globalize_path(CareerMovesShelf.STILLS)
	)
	DirAccess.make_dir_recursive_absolute(folder)
	for row: Dictionary in MoveCatalog.on_sale():
		var file: String = folder.path_join("%s.png" % str(row["id"]).to_lower())
		(await _still(row) if args.is_empty() else await _strip(row)).save_png(file)
	quit()


func _add_fighter(tint: Color, face: String, _library: AnimationLibrary) -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(tint, face)
	for path: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(rig, path)
	_fighters.append(rig)


func _aim(_middle: Vector3) -> Array:
	var points: Array[Vector3] = []
	for rig: FighterRig in _fighters:
		for joint: String in JOINTS:
			points.append(rig.get_bone_world_position(joint))
	var box: AABB = AABB(points[0], Vector3.ZERO)
	for point: Vector3 in points:
		box = box.expand(point)
	var centre: Vector3 = box.get_center()
	var far: float = (
		points.map(func(point: Vector3) -> float: return point.distance_to(centre)).max()
	)
	return [centre, maxf(far, 0.6) * REACH]


static func clip_of(row: Dictionary) -> String:
	## The clip that shows a move best: a submission's own attempt, else what its command plays.
	for option: MoveOption in MoveCatalog.commands(row["state"], row["role"])[row["input"]]:
		if option.id == row["id"]:
			var play: Dictionary = option.plays[0]
			var shown: Dictionary = play.get("clean", play.get("take", {}))
			return str(shown.get("clip", play["clip"]))
	return ""


func _add_studio() -> void:
	## The studio of the film they stand beside in the STORE.
	super._add_studio()
	for child: Node in root.get_children():
		if child is VisualInstance3D or child is WorldEnvironment:
			child.free()
	MoveVideo.add_studio(root)


func _still(row: Dictionary) -> Image:
	var chosen: Array = MOMENTS_OF.get(row["id"], [0.5, 0])
	var shot: Image = _camera(await _at(row, chosen[0]), chosen[1])
	shot.resize(STILL.x, STILL.y, Image.INTERPOLATE_LANCZOS)
	return shot


func _strip(row: Dictionary) -> Image:
	var strip: Image = Image.create(
		VIEW.x * STRIP.size(), VIEW.y * YAWS.size(), false, Image.FORMAT_RGB8
	)
	for moment: int in STRIP.size():
		var shot: Image = await _at(row, STRIP[moment])
		for camera: int in YAWS.size():
			strip.blit_rect(
				_camera(shot, camera), Rect2i(Vector2i.ZERO, VIEW), Vector2i(moment, camera) * VIEW
			)
	strip.resize(strip.get_width() / 2, strip.get_height() / 2)
	return strip


func _at(row: Dictionary, share: float) -> Image:
	var clip: String = clip_of(row)
	return await _shot(clip, _fighters[0].anim_player.get_animation(clip + "_A").length * share)


static func _camera(shot: Image, index: int) -> Image:
	return shot.get_region(Rect2i(Vector2i(index * VIEW.x, 0), VIEW))
