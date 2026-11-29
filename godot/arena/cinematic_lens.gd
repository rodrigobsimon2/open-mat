class_name CinematicLens
extends RefCounted
## Depth of field for the presentation cameras (intro, replay, announcement).
## The original post chain carries depth-of-field constants (g_f4DOFParam,
## g_f4DOFParam2 in DAT/shader/fxl.pac, docs/render_original.md); their values
## and which cameras use them are not decoded, so the amounts here are
## prototype choices. The fight camera stays sharp.
## Example: CinematicLens.apply(announce_camera, 4.4)

const FAR_START_BEYOND_FOCUS_M: float = 2.0
const FAR_TRANSITION_M: float = 7.0
const BLUR_AMOUNT: float = 0.06


static func apply(camera: Camera3D, focus_m: float) -> CameraAttributesPractical:
	## Keep everything up to `focus_m` + 2 m sharp and soften what lies behind.
	var lens: CameraAttributesPractical = CameraAttributesPractical.new()
	lens.dof_blur_far_enabled = true
	lens.dof_blur_far_distance = focus_m + FAR_START_BEYOND_FOCUS_M
	lens.dof_blur_far_transition = FAR_TRANSITION_M
	lens.dof_blur_amount = BLUR_AMOUNT
	camera.attributes = lens
	return lens
