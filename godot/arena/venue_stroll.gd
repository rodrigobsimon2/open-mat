class_name VenueStroll
extends Node3D
## The athlete walks a career venue with LS (operator, 09/12/2026: arenas
## "caminháveis": warm-up area, the way to the mat, the way to the podium).
## His own rig walks (FighterRig.Mode.WALK) the Mixamo cycle retargeted to the CAF skeleton
## (MixamoMotion, inputs/mixamo); the walkway keeps him inside its areas and
## gives the floor height. Nothing on the floor marks where to go (operator 13/12/2026:
## "remova esses anéis no chão dizendo onde tem que estar"): the prompt shows once he is
## within `reach` of the target (or inside `target_area`), where ✕ emits `arrived`; ○
## anywhere emits `skipped`. RS turns the follow camera. With a
## `bow_area` he stops and bows once at its edge before stepping in (operator,
## 09/12/2026: "o bow pode ser antes de entrar no tatame").
## Example:
##   var stroll: VenueStroll = VenueStroll.create(arena, rig, way, way.warmup_start,
##       way.warmup_facing, Vector2.ZERO, "✕  STEP ON THE MAT")
##   stroll.arrived.connect(_on_mat)

signal arrived
signal skipped

const WALK_CLIP: String = "MX_WALK"
const IDLE_CLIP: String = "MX_IDLE"
const BOW_CLIPS: PackedStringArray = ["MX_BOW_FORMAL", "MX_BOW_INFORMAL"]
const DEADZONE: float = 0.2
const TURN_RAD_PER_SEC: float = 9.0
## How near the target its prompt shows and ✕ counts.
const REACH_M: float = 1.4
const CAMERA_BACK_M: float = 3.6
const CAMERA_HEIGHT_M: float = 1.9
const CAMERA_TURN_RAD_PER_SEC: float = 2.2
const CAMERA_FOLLOW: float = 5.0
## Walking into a room (face_camera): how long he is shown from the front, and how fast
## the camera then comes round. Calibration.
const ENTRANCE_SEC: float = 0.8
const ENTRANCE_TURN_RAD_PER_SEC: float = 3.5

var rig: FighterRig
var way: VenueWalkway
var target: Vector2
var reach: float = REACH_M
## With an area, standing anywhere in it is being at the target (the mat of the walk-in).
var target_area: Rect2 = Rect2()
## False while he lingers (the interview): no prompt and no ✕ / ○.
var active: bool = true
var camera: Camera3D
var camera_yaw: float = 0.0
## A closed room: the camera never leaves it (empty = no walls). Behind the wall the
## picture was black (operator 17/12/2026: "aparece uma tela preta").
var camera_room: Rect2 = Rect2()
var prompt_text: String
var _contact: MatContact
var _walk_speed: float = MixamoMotion.WALK_SPEED_M_S
var _prompt: RichTextLabel
var _done: bool = false
## The mat: he bows once before stepping onto it (empty: no bow).
var bow_area: Rect2 = Rect2()
var bowed: bool = false
var bowing: bool = false
## LS does not move him (he stretches or sits); the camera and the ring go on.
var hold: bool = false
var _entrance_sec: float = 0.0
var _swing: float = 0.0


static func create(
	parent: Node, walker: FighterRig, walkway: VenueWalkway, start: Vector2, facing: Vector2,
	goal: Vector2, prompt: String
) -> VenueStroll:
	var stroll: VenueStroll = VenueStroll.new()
	stroll.name = "VenueStroll"
	stroll.rig = walker
	stroll.way = walkway
	stroll.target = goal
	stroll.prompt_text = prompt
	walker.mode = FighterRig.Mode.WALK
	parent.add_child(stroll)
	stroll.place(start, facing)
	return stroll


func _ready() -> void:
	add_to_group(PhonePad.FULL_CONTROLS)
	MixamoMotion.install(rig)
	_contact = MatContact.new(rig)
	_walk_speed = MixamoMotion.speed(WALK_CLIP)
	rig.play_clip(IDLE_CLIP, true, 0.0)
	camera = Camera3D.new()
	camera.name = "StrollCamera"
	camera.fov = 55.0
	add_child(camera)
	camera.make_current()
	_prompt = _prompt_label()


func place(at: Vector2, facing: Vector2) -> void:
	## Stand him at a floor point facing a direction, the camera behind him.
	rig.global_rotation = Vector3(0, atan2(facing.x, facing.y), 0)
	_set_ground(at)
	camera_yaw = rig.global_rotation.y
	if camera != null:
		_follow(1.0)


func retarget(goal: Vector2, prompt: String, within: float = REACH_M) -> void:
	## Another target for the same walk, without touching him or the camera (the warm-up
	## area: an exit, the bench, the registrar). Also after `arrived` or `skipped`: the
	## walk goes on.
	## Example: stroll.retarget(way.exit_marks[0], "✕  LEAVE THE EVENT")
	target = goal
	reach = within
	_done = false
	active = true
	if prompt != prompt_text:
		prompt_text = prompt
		PadGlyphs.set_text(_prompt, LocalText.prompt(prompt))


func face_camera(room: Rect2) -> void:
	## A room he walks into: the camera inside it, in front of him (operator 17/12/2026:
	## "tem que focar na frente nessa hora se não a gente acha que travou o jogo").
	## It shows him for ENTRANCE_SEC and comes round behind him; LS waits for it.
	camera_room = room
	camera_yaw = rig.global_rotation.y + PI
	_entrance_sec = ENTRANCE_SEC
	_swing = PI
	_follow(1.0)


func entering() -> bool:
	return _swing > 0.0


func _enter(delta: float) -> void:
	_entrance_sec -= delta
	if _entrance_sec > 0.0:
		return
	var turn: float = minf(_swing, ENTRANCE_TURN_RAD_PER_SEC * delta)
	camera_yaw += turn
	_swing -= turn


func linger() -> void:
	## After `arrived`: he stays posed and followed by the camera, standing where he is,
	## with no prompt (the interview at the reporter).
	_done = false
	hold = true
	active = false
	_prompt.hide()


func stand_on(at: Vector2) -> void:
	## Puts him on a floor point as he is posed now (a step the caller walks for him).
	_set_ground(at)


func ground_point() -> Vector2:
	return Vector2(rig.global_position.x, rig.global_position.z)


func at_target() -> bool:
	if target_area.has_area():
		return target_area.has_point(ground_point())
	return ground_point().distance_to(target) <= reach


func walk(stick: Vector2, delta: float) -> void:
	## One frame of LS: camera-relative direction, speed by tilt, slide on edges.
	var strength: float = clampf((stick.length() - DEADZONE) / (1.0 - DEADZONE), 0.0, 1.0)
	rig.play_clip(WALK_CLIP if strength > 0.0 else IDLE_CLIP, true, 0.25)
	rig.anim_player.speed_scale = lerpf(0.6, 1.0, strength) if strength > 0.0 else 1.0
	if strength <= 0.0:
		return
	var forward: Vector2 = Vector2(sin(camera_yaw), cos(camera_yaw))
	var right: Vector2 = Vector2(-forward.y, forward.x)
	var direction: Vector2 = (right * stick.x - forward * stick.y).normalized()
	var wanted_yaw: float = atan2(direction.x, direction.y)
	var yaw: float = rotate_toward(rig.global_rotation.y, wanted_yaw, TURN_RAD_PER_SEC * delta)
	rig.global_rotation = Vector3(0, yaw, 0)
	var speed: float = _walk_speed * lerpf(0.6, 1.0, strength)
	var next: Vector2 = way.step(ground_point(), ground_point() + direction * speed * delta)
	if _bows_at(next):
		return
	_set_ground(next)


func _bows_at(next: Vector2) -> bool:
	## The first step onto the mat becomes a bow at its edge.
	if bowed or not bow_area.has_area() or bow_area.has_point(ground_point()) or not bow_area.has_point(next):
		return false
	bowed = true
	bowing = true
	rig.anim_player.speed_scale = 1.0
	rig.play_clip(BOW_CLIPS[randi() % BOW_CLIPS.size()], false, 0.25)
	return true


func _set_ground(at: Vector2) -> void:
	rig.global_position = Vector3(at.x, 0.0, at.y)
	var lift: float = _contact.lift() if _contact != null else 0.0
	rig.global_position.y = way.floor_y(at) + lift


func _physics_process(delta: float) -> void:
	if _done:
		return
	if bowing:
		bowing = rig.current_position() < rig.anim_player.current_animation_length - 0.05
	elif entering():
		_enter(delta)
	elif not hold:
		walk(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y), delta)
	var look: Vector2 = PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y)
	if absf(look.x) > DEADZONE:
		camera_yaw -= look.x * CAMERA_TURN_RAD_PER_SEC * delta
	rig.advance_pose(delta)
	_set_ground(ground_point())
	_follow(delta)
	_prompt.visible = active and not prompt_text.is_empty() and not bowing and at_target()


func _follow(delta: float) -> void:
	var focus: Vector3 = rig.global_position + Vector3.UP * 1.25
	var behind: Vector3 = Vector3(-sin(camera_yaw), 0, -cos(camera_yaw)) * CAMERA_BACK_M
	var wanted: Vector3 = rig.global_position + behind + Vector3.UP * CAMERA_HEIGHT_M
	if camera_room.has_area():
		wanted.x = clampf(wanted.x, camera_room.position.x, camera_room.end.x)
		wanted.z = clampf(wanted.z, camera_room.position.y, camera_room.end.y)
	camera.global_position = camera.global_position.lerp(wanted, clampf(CAMERA_FOLLOW * delta, 0.0, 1.0))
	camera.look_at(focus)


func _unhandled_input(event: InputEvent) -> void:
	if _done or not event is InputEventJoypadButton:
		return
	if not active:
		return  # lingering: the walk is over
	if event.is_action_pressed(&"ui_accept") and at_target():
		_finish(arrived)
	elif event.is_action_pressed(&"ui_cancel"):
		_finish(skipped)


func skip() -> void:
	## Ends the walk as ○ does (the board's ▶ on the way to the mat).
	## Example: board.add(errand, where, Callable(), stroll.skip)
	if not _done:
		_finish(skipped)


func _finish(outcome: Signal) -> void:
	_done = true
	get_viewport().set_input_as_handled()
	_prompt.hide()
	outcome.emit()


func _prompt_label() -> RichTextLabel:
	var layer: CanvasLayer = CanvasLayer.new()
	add_child(layer)
	var label: RichTextLabel = PadGlyphs.rich(
		LocalText.prompt(prompt_text), 26, Color.WHITE, BroadcastStyle.font(true)
	)
	label.position = Vector2(80, 980)
	label.size = Vector2(900, 60)
	label.visible = false
	layer.add_child(label)
	return label
