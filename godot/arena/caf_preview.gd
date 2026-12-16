class_name CafPreview
extends SubViewportContainer
## The fighter in the middle of the Create A Fighter screen. It no longer spins
## on its own (operator 28/11/2026: "a prévia gira sem parar"): RS ◀ ▶ turns
## it. The shot closes on the head while a face or hair row is edited (the
## original CAF frames the head for HEAD and HAIR) and opens on the whole body
## otherwise.
## Example:
##   var preview: CafPreview = CafPreview.create(self, profile, Rect2(700, 90, 620, 900))
##   preview.turn(rs_x * delta); preview.close_up = true; preview.advance(delta)

const PREVIEW_CLIP: String = "AA000_00_A"
const TURN_RAD_PER_SEC: float = 2.6
## The fighter stands about three quarters of the screen high, as in the original.
const BODY_FOV: float = 32.0


static func live_stick(value: Vector2, deadzone: float) -> Vector2:
	## Zero while the stick rests inside its dead zone.
	return value if value.length() > deadzone else Vector2.ZERO
const HEAD_FOV: float = 22.0
const BODY_DISTANCE_M: float = 3.7
const HEAD_DISTANCE_M: float = 1.9
const FRAMING_RESPONSE: float = 6.0
const FIGHTER_TINT: Color = Color(0.18, 0.42, 0.82)

var rig: FighterRig
var camera: Camera3D
var close_up: bool = false
var _zoom: float = 0.0


static func create(parent: Control, profile: CafProfile, rect: Rect2) -> CafPreview:
	var preview: CafPreview = CafPreview.new()
	preview.name = "Preview"
	preview.stretch = true
	preview.position = rect.position
	preview.size = rect.size
	preview.mouse_filter = Control.MOUSE_FILTER_IGNORE
	parent.add_child(preview)
	preview._build(profile)
	return preview


func _build(profile: CafProfile) -> void:
	var viewport: SubViewport = SubViewport.new()
	viewport.own_world_3d = true
	viewport.transparent_bg = true
	viewport.msaa_3d = Viewport.MSAA_4X
	add_child(viewport)
	var world: Node3D = Node3D.new()
	viewport.add_child(world)
	camera = Camera3D.new()
	world.add_child(camera)
	_add_lights(world)
	rig = FighterRig.new()
	rig.name = "PreviewFighter"
	world.add_child(rig)
	rig.setup(FIGHTER_TINT, profile.character(), profile.appearance())
	rig.play_clip(PREVIEW_CLIP)
	_place_camera(1.0)


static func _add_lights(world: Node3D) -> void:
	## A warm key from the front left, a cool rim from behind, soft ambient.
	var key: DirectionalLight3D = DirectionalLight3D.new()
	key.rotation_degrees = Vector3(-25.0, 35.0, 0.0)
	key.light_energy = 1.1
	world.add_child(key)
	var rim: DirectionalLight3D = DirectionalLight3D.new()
	rim.rotation_degrees = Vector3(-20.0, 200.0, 0.0)
	rim.light_color = Color(0.75, 0.82, 1.0)
	rim.light_energy = 0.7
	world.add_child(rim)
	var environment: WorldEnvironment = WorldEnvironment.new()
	environment.environment = Environment.new()
	environment.environment.background_mode = Environment.BG_CLEAR_COLOR
	environment.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.environment.ambient_light_color = Color(0.55, 0.55, 0.6)
	environment.environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	world.add_child(environment)


func turn(radians: float) -> void:
	rig.rotation.y += radians


func frame(zoom: float) -> void:
	## A fixed shot between the whole body (0) and the head (1), for a still picture
	## (MagazineCover). Example: preview.frame(0.3)
	_zoom = clampf(zoom, 0.0, 1.0)
	_place_camera(0.0)


func advance(delta: float) -> void:
	rig.advance_pose(delta)
	_place_camera(1.0 - exp(-FRAMING_RESPONSE * maxf(delta, 0.0)))


func _place_camera(weight: float) -> void:
	_zoom = lerpf(_zoom, 1.0 if close_up else 0.0, weight)
	var head: Vector3 = rig.get_head_world_position() if rig.skeleton != null and rig.is_inside_tree() else Vector3(0, 1.6, 0)
	var body_aim: Vector3 = Vector3(0.0, head.y * 0.55, 0.0)
	var aim: Vector3 = body_aim.lerp(Vector3(0.0, head.y - 0.02, 0.0), _zoom)
	var distance: float = lerpf(BODY_DISTANCE_M, HEAD_DISTANCE_M, _zoom)
	camera.fov = lerpf(BODY_FOV, HEAD_FOV, _zoom)
	# Works before the preview enters the tree too (MagazineCover builds it detached).
	camera.look_at_from_position(aim + Vector3(0.0, 0.05, distance), aim, Vector3.UP)
