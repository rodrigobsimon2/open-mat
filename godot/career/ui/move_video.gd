class_name MoveVideo
extends SubViewportContainer
## The move under the cursor of the STORE, played over and over by the athlete himself on a partner,
## beside the list, as NBA 2K sells its animations (operator 29/12/2026: "igual ao 2K, a foto ou a
## lista categorizada e ao lado o vídeo"). The game's own clips, live: no film to keep. RS turns it.
## Both have the clips' own height, so the grips are where the clip puts them.
## Example: video.show_move(PackedStringArray(["BJ_8"]), "A")

signal started

const LIBRARIES: PackedStringArray = [
	ExtraMotion.BEJJ_PATH, ExtraMotion.UFC1_GROUND_PATH, ExtraMotion.LEG_LOCKS_PATH
]
const PARTNER: String = "face_00"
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
## Calibration of the shot: yaw and height of the camera, the lens, and how far it stands for each
## metre from the middle of the pair to its furthest joint. It opens faster than it closes.
const YAW_DEG: float = 35.0
const PITCH_DEG: float = 24.0
const FOV: float = 34.0
const REACH: float = 2.9
const LEAST_REACH_M: float = 0.8
const OPEN: float = 7.0
const CLOSE: float = 1.8
const FOLLOW: float = 6.0
## The last pose stays this long, then the film starts again behind a short fade.
const REST_SEC: float = 0.8
const FADE_SEC: float = 0.18
## The rim light leaves the floor alone.
const FLOOR_LAYER: int = 2
const STICK_DEADZONE: float = 0.2

var camera: Camera3D
var athlete: FighterRig
var partner: FighterRig
var parts: PackedStringArray = []
var part: int = 0
var _role: String = "A"
var _yaw: float = deg_to_rad(YAW_DEG)
var _distance: float = 3.0
var _middle: Vector3 = Vector3.ZERO
var _rest: float = -1.0
var _fade: float = 0.0


static func create(profile: CafProfile) -> MoveVideo:
	var video: MoveVideo = MoveVideo.new()
	video.name = "MoveVideo"
	video.stretch = true
	video.mouse_filter = Control.MOUSE_FILTER_IGNORE
	video._build(profile)
	return video


static func parts_of(play: Dictionary) -> PackedStringArray:
	## The clips of one command, in order: a hold of BejjMoves goes through its stages to the tap.
	## parts_of({"clip": "BJ_56_ATTEMPT_00"}) -> ["BJ_56_ATTEMPT_00", "BJ_56_ENTER_1", …, "BJ_56_WIN_1"]
	var shown: Dictionary = play.get("clean", play.get("take", {}))
	var clip: String = str(shown.get("clip", play["clip"]))
	var list: PackedStringArray = [clip]
	if BejjMoves.is_own(clip) and clip.ends_with("_ATTEMPT_00"):
		var hold: String = clip.trim_suffix("ATTEMPT_00")
		for stage: int in range(1, StagedHold.STAGES + 1):
			list.append("%sENTER_%d" % [hold, stage])
		list.append(hold + "WIN_1")
	return list


static func parts_for(row: Dictionary) -> PackedStringArray:
	## The film of a row of MoveCatalog.on_sale().
	for option: MoveOption in MoveCatalog.commands(row["state"], row["role"]).get(row["input"], []):
		if option.id == row["id"]:
			return parts_of(option.plays[0])
	return []


func _build(profile: CafProfile) -> void:
	var viewport: SubViewport = SubViewport.new()
	viewport.own_world_3d = true
	viewport.msaa_3d = Viewport.MSAA_4X
	add_child(viewport)
	camera = Camera3D.new()
	camera.fov = FOV
	viewport.add_child(camera)
	add_studio(viewport)
	var look: Dictionary = profile.appearance().duplicate()
	look.erase("height_cm")
	athlete = _fighter(viewport, ArenaSetup.BLUE_COLOR, profile.character(), look)
	partner = _fighter(viewport, ArenaSetup.RED_COLOR, PARTNER, {})
	athlete.clip_finished.connect(func(_clip: String) -> void: _next_part())


static func _fighter(
	viewport: SubViewport, tint: Color, character: String, look: Dictionary
) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	viewport.add_child(rig)
	rig.setup(tint, character, look)
	for path: String in LIBRARIES:
		ExtraMotion.install(rig, path)
	return rig


static func add_studio(world: Node) -> void:
	## One plain floor in the screen's own colour; only the pair and their shadow stand out.
	var floor_mesh: MeshInstance3D = MeshInstance3D.new()
	var plane: PlaneMesh = PlaneMesh.new()
	plane.size = Vector2(60.0, 60.0)
	var paint: StandardMaterial3D = StandardMaterial3D.new()
	paint.albedo_color = UiTokens.PAPER_3
	paint.roughness = 1.0
	plane.material = paint
	floor_mesh.mesh = plane
	floor_mesh.layers = FLOOR_LAYER
	world.add_child(floor_mesh)
	_add_lights(world)
	_add_air(world)


static func _add_lights(world: Node) -> void:
	var key: DirectionalLight3D = DirectionalLight3D.new()
	key.rotation_degrees = Vector3(-55.0, 20.0, 0.0)
	key.light_energy = 1.15
	key.shadow_enabled = true
	key.directional_shadow_max_distance = 12.0
	world.add_child(key)
	var rim: DirectionalLight3D = DirectionalLight3D.new()
	rim.rotation_degrees = Vector3(-25.0, 200.0, 0.0)
	rim.light_color = UiTokens.CORNER_BLUE
	rim.light_energy = 0.5
	rim.light_cull_mask = ~FLOOR_LAYER
	world.add_child(rim)


static func _add_air(world: Node) -> void:
	var air: WorldEnvironment = WorldEnvironment.new()
	air.environment = Environment.new()
	air.environment.background_mode = Environment.BG_COLOR
	air.environment.background_color = UiTokens.PAPER_2
	air.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	air.environment.ambient_light_color = UiTokens.INK_2
	air.environment.ambient_light_energy = 0.55
	air.environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	world.add_child(air)


func show_move(clips: PackedStringArray, role: String) -> void:
	## Plays the clips one after the other, the athlete as `role`, from the start and for ever.
	parts = clips
	_role = role
	_yaw = deg_to_rad(YAW_DEG)
	_start()


func _start() -> void:
	part = 0
	_rest = -1.0
	_fade = 0.0
	_play_part()
	_middle = _box().get_center()
	_distance = _wanted_distance()
	_place_camera()
	started.emit()


func _play_part() -> void:
	## Snaps to the first frame: the next clip starts where this one ended.
	for rig: FighterRig in [athlete, partner]:
		rig.pose_clip_at(_clip(rig, parts[part]), false, 0.0)


func _clip(rig: FighterRig, clip: String) -> String:
	return "%s_%s" % [clip, _role if rig == athlete else GrapplingArena._other_track(_role)]


func _next_part() -> void:
	if part + 1 < parts.size():
		part += 1
		_play_part()
	elif _rest < 0.0:
		_rest = REST_SEC


func _process(delta: float) -> void:
	if parts.is_empty() or not is_visible_in_tree():
		return
	_yaw += (
		(
			CafPreview
			. live_stick(Vector2(Input.get_joy_axis(0, JOY_AXIS_RIGHT_X), 0.0), STICK_DEADZONE)
			. x
		)
		* CafPreview.TURN_RAD_PER_SEC
		* delta
	)
	_fade += delta
	if _rest >= 0.0:
		_rest -= delta
		if _rest < 0.0:
			_start()
	else:
		partner.advance_pose(delta)
		athlete.advance_pose(delta)
	modulate.a = clampf(minf(_fade, _rest if _rest >= 0.0 else FADE_SEC) / FADE_SEC, 0.0, 1.0)
	_middle = _middle.lerp(_box().get_center(), 1.0 - exp(-FOLLOW * delta))
	var wanted: float = _wanted_distance()
	_distance = lerpf(
		_distance, wanted, 1.0 - exp(-(OPEN if wanted > _distance else CLOSE) * delta)
	)
	_place_camera()


func _place_camera() -> void:
	var around: Basis = Basis(Vector3.UP, _yaw) * Basis(Vector3.RIGHT, -deg_to_rad(PITCH_DEG))
	camera.look_at_from_position(_middle + around * Vector3(0.0, 0.0, _distance), _middle)


func _wanted_distance() -> float:
	return maxf(_box().size.length() * 0.5, LEAST_REACH_M) * REACH


func _box() -> AABB:
	var box: AABB = AABB(athlete.get_bone_world_position(JOINTS[0]), Vector3.ZERO)
	for rig: FighterRig in [athlete, partner]:
		for joint: String in JOINTS:
			box = box.expand(rig.get_bone_world_position(joint))
	return box
