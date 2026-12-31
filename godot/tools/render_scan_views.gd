extends SceneTree
## Renders the head of a known person turning in front of a pinhole camera: the
## video the capture page reads in its end-to-end test and views with ground
## truth; processor/anchors.py reads the front view of the neutral head.
## Needs a window: use xvfb.
## Usage: godot --path godot --rendering-driver opengl3 -s tools/render_scan_views.gd \
##   -- <out dir> <video|targets> [sliders.json]

const HEAD_CENTRE: Vector3 = Vector3(0.0, 1.66, 0.02)
const DISTANCE_M: float = 0.78
const FOV_DEG: float = 32.0
## Portrait, as a phone held upright.
const SIZE: Vector2i = Vector2i(720, 960)
const PARTS: PackedStringArray = ["eyes", "eyebrows", "eyelashes"]

var head: Node3D
var skin: Array[MeshInstance3D] = []
var look: HumanAppearance
var view: SubViewport
var camera: Camera3D
var poses: Array[Vector2] = []
var out_dir: String
var frame: int = -6


static func video_poses() -> Array[Vector2]:
	## (yaw, pitch) in degrees at 10 fps: still at the centre, left, back, right,
	## back, chin up, chin down. Yaw is negative to the player's left.
	var path: Array[Vector2] = [Vector2.ZERO, Vector2.ZERO, Vector2(-53, 0), Vector2.ZERO, Vector2(53, 0), Vector2.ZERO, Vector2(0, 26), Vector2(0, -26), Vector2.ZERO]
	var frames: PackedInt32Array = [25, 30, 110, 60, 110, 60, 70, 110, 50]
	var out: Array[Vector2] = []
	for leg: int in frames.size():
		var from: Vector2 = path[maxi(leg - 1, 0)]
		for step: int in frames[leg]:
			out.append(from.lerp(path[leg], float(step + 1) / frames[leg]))
	return out


static func target_poses() -> Array[Vector2]:
	## The 21 capture angles, in upload index order.
	var out: Array[Vector2] = [Vector2.ZERO]
	for side: int in [-1, 1]:
		for step: int in range(1, 9):
			out.append(Vector2(side * step * 45.0 / 8.0, 0))
	for pitch: float in [-20.0, -10.0, 10.0, 20.0]:
		out.append(Vector2(0, pitch))
	return out


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 2:
		push_error("usage: render_scan_views.gd -- <out dir> <video|targets> [sliders.json], got %s" % [args])
		quit(1)
		return
	out_dir = args[0]
	DirAccess.make_dir_recursive_absolute(out_dir)
	look = HumanAppearance.new()
	var extra: Variant = JSON.parse_string(FileAccess.get_file_as_string(args[2])) if args.size() > 2 else null
	poses = video_poses() if args[1] == "video" else target_poses()
	if extra != null:
		look.face = extra
	_build_scene()


func _build_scene() -> void:
	view = SubViewport.new()
	view.size = SIZE
	view.own_world_3d = true
	view.msaa_3d = Viewport.MSAA_4X
	view.render_target_update_mode = SubViewport.UPDATE_ALWAYS
	root.add_child(view)
	var world: Node3D = Node3D.new()
	view.add_child(world)
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = Color(0.45, 0.47, 0.5)
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color(0.75, 0.75, 0.75)
	var surroundings: WorldEnvironment = WorldEnvironment.new()
	surroundings.environment = environment
	world.add_child(surroundings)
	var light: DirectionalLight3D = DirectionalLight3D.new()
	light.light_energy = 0.6
	light.rotation_degrees = Vector3(-20, 10, 0)
	world.add_child(light)
	head = Node3D.new()
	head.position = HEAD_CENTRE
	world.add_child(head)
	_wear(look.morph_weights())
	camera = Camera3D.new()
	camera.fov = FOV_DEG
	camera.position = HEAD_CENTRE + Vector3(0, 0, DISTANCE_M)
	world.add_child(camera)


func _wear(weights: Dictionary) -> void:
	for old: MeshInstance3D in skin:
		old.queue_free()
	skin.clear()
	_mesh("body", ["head"], weights, HumanMaterials.skin(look))
	var materials: Dictionary = {"eyes": HumanMaterials.eyes(look), "eyebrows": HumanMaterials.eyebrows(look), "eyelashes": HumanMaterials.eyelashes()}
	for part: String in PARTS:
		_mesh(part, [], weights, materials[part])


func _mesh(id: String, slots: PackedStringArray, weights: Dictionary, material: Material) -> void:
	if id == "eyebrows" and look != null and not look.eye_file.is_empty():
		return  # a photo's face has them in its skin
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.mesh = HumanAssembler.mixed_mesh(id, slots, weights, HumanAssembler.residual_of(id, look) if look != null else "")
	instance.material_override = material
	instance.position = -HEAD_CENTRE
	head.add_child(instance)
	skin.append(instance)


func _process(_delta: float) -> bool:
	if frame >= poses.size():
		return true
	# The picture read now shows the pose set on the frame before.
	if frame >= 0:
		view.get_texture().get_image().save_png("%s/%04d.png" % [out_dir, frame])
	frame += 1
	if frame < poses.size():
		var pose: Vector2 = poses[maxi(frame, 0)]
		# Turning to the player's left moves the nose to the right of the picture.
		head.rotation = Vector3(deg_to_rad(-pose.y), deg_to_rad(-pose.x), 0)
	return false
