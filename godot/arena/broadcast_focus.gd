class_name BroadcastFocus
extends Node
## A broadcast lens on the fight camera (operator 17/12/2026, in place of the motion blur,
## which he saw no reason for: "não tem giros de câmera abruptos"): the pair stays sharp and
## what is behind it, the crowd and the stands, goes soft, more on the ground and at the
## finish. Only the far blur is used. Amounts and distances are my calibration.
## The cameras of the scenes after the bout wear the same lens (soften_behind, focus_at).
## Example: BroadcastFocus.install(fight_camera)

## Sharp up to this far behind the focus, fully soft TRANSITION_M further.
const SHARP_BEHIND_M: float = 1.5
const BODY_MARGIN_M: float = 0.15
const TRANSITION_M: float = 6.0
const AMOUNT_STANDING: float = 0.04
const AMOUNT_GROUND: float = 0.07
const AMOUNT_RESPONSE: float = 2.0

var _camera: GrapplingCamera
var _lens: CameraAttributesPractical = CameraAttributesPractical.new()


static func install(camera: GrapplingCamera) -> BroadcastFocus:
	var focus: BroadcastFocus = BroadcastFocus.new()
	focus.name = "BroadcastFocus"
	focus._camera = camera
	if not soften_behind(camera):
		return focus
	focus._lens = camera.attributes
	camera.add_child(focus)
	focus._process(0.0)
	return focus


static func soften_behind(camera: Camera3D) -> bool:
	## Puts the lens on a camera, unless the quality level leaves it out.
	# The cheapest blur the engine has (operator 18/12/2026, on the frame drops of the M4:
	# "acho que foram as modificações que fizemos na camera, mas ficou muito bom e eu não
	# quero abrir mão"). At these amounts the box reads like the default hexagon. Not
	# measured on a Mac; OPEN_MAT_FOCUS=0 leaves the lens out, to compare.
	RenderingServer.camera_attributes_set_dof_blur_bokeh_shape(RenderingServer.DOF_BOKEH_BOX)
	RenderingServer.camera_attributes_set_dof_blur_quality(RenderingServer.DOF_BLUR_QUALITY_LOW, false)
	if OS.get_environment("OPEN_MAT_FOCUS") == "0" or not GraphicsQuality.knob("focus"):
		return false
	var lens: CameraAttributesPractical = CameraAttributesPractical.new()
	lens.dof_blur_far_enabled = true
	lens.dof_blur_far_transition = TRANSITION_M
	lens.dof_blur_amount = AMOUNT_STANDING
	camera.attributes = lens
	return true


static func focus_at(camera: Camera3D, distance_m: float) -> void:
	## Sharp up to a little behind something this far. Example: focus_at(scene_camera, 2.4)
	var lens: CameraAttributesPractical = camera.attributes as CameraAttributesPractical
	if lens != null:
		lens.dof_blur_far_distance = distance_m + SHARP_BEHIND_M


static func amount_for(kind: String) -> float:
	## How soft the background is for a shot. Example: amount_for("ground") -> 0.07
	return AMOUNT_GROUND if kind in ["ground", "submission", "finish"] else AMOUNT_STANDING


func _process(delta: float) -> void:
	var background_start: float = _camera.global_position.distance_to(_camera.focus_world) + SHARP_BEHIND_M
	_lens.dof_blur_far_distance = maxf(background_start, _camera.farthest_fighter_depth + BODY_MARGIN_M)
	_lens.dof_blur_amount = lerpf(_lens.dof_blur_amount, amount_for(_camera.shot_kind), GrapplingCamera.blend_weight(AMOUNT_RESPONSE, delta))
