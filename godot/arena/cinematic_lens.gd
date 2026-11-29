class_name CinematicLens
extends RefCounted
## Depth of field for the presentation cameras (intro, replay, announcement).
## The original post chain carries depth-of-field constants (g_f4DOFParam,
## g_f4DOFParam2 in DAT/shader/fxl.pac, docs/render_original.md); their values
## and which cameras use them are not decoded, so the amounts here are
## prototype choices. The fight camera stays sharp.
## Off since 29/11/2026 (ENABLED): on the operator's Iris Xe the blur costs
## about 10 ms of GPU with MSAA 4x (announcement 19-26 ms against 9.8 ms
## without it, replay 21-24 against 12.7, same run sequence in the bowl), so
## RenderBudget dropped the 3D resolution to 60% for the whole post-bout
## sequence, in both venues. A sharp picture at full resolution wins over a
## blurred background at 60%; the lowest bokeh quality did not change it.
## Example: CinematicLens.apply(announce_camera, 4.4)

const FAR_START_BEYOND_FOCUS_M: float = 2.0
const FAR_TRANSITION_M: float = 7.0
const BLUR_AMOUNT: float = 0.06
## Whether apply() attaches the lens (see the measurement above).
const ENABLED: bool = false


static func apply(camera: Camera3D, focus_m: float) -> CameraAttributesPractical:
	## Keep everything up to `focus_m` + 2 m sharp and soften what lies behind.
	## Returns the lens; it is attached to the camera only when ENABLED.
	var lens: CameraAttributesPractical = CameraAttributesPractical.new()
	lens.dof_blur_far_enabled = true
	lens.dof_blur_far_distance = focus_m + FAR_START_BEYOND_FOCUS_M
	lens.dof_blur_far_transition = FAR_TRANSITION_M
	lens.dof_blur_amount = BLUR_AMOUNT
	camera.attributes = lens if ENABLED else null
	return lens
