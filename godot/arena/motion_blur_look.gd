class_name MotionBlurLook
extends Node
## Per-pixel motion blur on the fight camera (operator 07/12/2026: "Pode
## implementar"), from Godot's own motion vectors through the community
## addon godot-motion-blur (sphynx-owner, MIT; needs easy-compositor, both in
## godot/addons). Bodies blur in a fast scramble, the slow broadcast camera
## barely does. Off under Reduce motion. The addon glitches when the camera
## jumps (a cut, a reset): the guard drops the effect for a few frames then.
## Example: MotionBlurLook.install(fight_camera)

## Half the frame's motion: a 180° shutter, the broadcast look.
const INTENSITY: float = 0.5
const CAMERA_ROTATION: float = 0.1
const CAMERA_MOVEMENT: float = 0.5
const OBJECT_MOVEMENT: float = 1.0
const SAMPLES: int = 6
## A camera step larger than this in one frame is a cut, not a move.
const JUMP_M: float = 1.0
const JUMP_DEG: float = 20.0
const HOLD_FRAMES: int = 2

var effect: CompositorEffect
var _camera: Camera3D
var _last: Transform3D
var _hold: int = 0


static func install(camera: Camera3D) -> MotionBlurLook:
	## Puts the effect on the camera's compositor and the cut guard under it;
	## returns null when Reduce motion is on.
	if GamePreferences.reduce_motion:
		return null
	var look: MotionBlurLook = MotionBlurLook.new()
	look.name = "MotionBlurLook"
	look.effect = make_effect()
	look._camera = camera
	var compositor: Compositor = camera.compositor if camera.compositor != null else Compositor.new()
	var effects: Array[CompositorEffect] = compositor.compositor_effects
	effects.append(look.effect)
	compositor.compositor_effects = effects
	camera.compositor = compositor
	camera.add_child(look)
	return look


static func make_effect() -> CompositorEffect:
	## The addon's GuertinSphynxMotionBlur with the Open Mat strengths.
	var blur: CompositorEffect = (load("res://addons/godot-motion-blur/guertin/guertin_motion_blur.gd") as GDScript).new()
	blur.set("intensity", INTENSITY)
	blur.set("multiplier_camera_rotation", CAMERA_ROTATION)
	blur.set("multiplier_camera_movement", CAMERA_MOVEMENT)
	blur.set("multiplier_object_movement", OBJECT_MOVEMENT)
	blur.set("samples", SAMPLES)
	return blur


static func is_jump(before: Transform3D, after: Transform3D) -> bool:
	## True when the camera moved like a cut. Example: is_jump(a, a.translated(Vector3(3, 0, 0))) -> true
	var turned: float = rad_to_deg(before.basis.get_rotation_quaternion().angle_to(after.basis.get_rotation_quaternion()))
	return before.origin.distance_to(after.origin) > JUMP_M or turned > JUMP_DEG


func _ready() -> void:
	_last = _camera.global_transform


func _process(_delta: float) -> void:
	var now: Transform3D = _camera.global_transform
	if is_jump(_last, now):
		_hold = HOLD_FRAMES
	_last = now
	# Reduce motion switched on in the pause menu takes the blur off at once.
	effect.enabled = _hold == 0 and not GamePreferences.reduce_motion
	_hold = maxi(0, _hold - 1)
