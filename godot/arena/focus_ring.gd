extends CanvasLayer
## Autoload "FocusRing": a pulsing cyan-and-white frame around whatever the
## D-pad has focused, on every menu (operator, 30/11/2026: "ajuste o contraste
## e a lógica do focus nos menus, eu não sei onde estou clicando"). It glides
## from the old item to the new one so the eye follows the move, frames the
## whole card (not just its label) and sits above modals. Cyan is reserved for
## focus across the UI (UiFocus); nothing at rest uses it as a fill or border.
## A control opts out with set_meta(FocusRing.SKIP_META, true).

const SKIP_META: StringName = &"focus_ring_skip"
const OUTSET: float = 5.0
const GLIDE_PER_SEC: float = 22.0
const PULSE_HZ: float = 1.4

var target: Control = null
var _frame: _Frame


class _Frame:
	extends Control
	var rect: Rect2 = Rect2()
	var strength: float = 1.0

	func _draw() -> void:
		if rect.size.x < 2.0 or rect.size.y < 2.0:
			return
		var outer: Rect2 = rect.grow(3.0)
		draw_rect(outer.grow(3.0), Color(0.0, 0.0, 0.0, 0.35 * strength), false, 3.0)
		draw_rect(outer, Color(UiFocus.COLOR, strength), false, 4.0)
		draw_rect(rect, Color(1.0, 1.0, 1.0, 0.9 * strength), false, 2.0)


func _ready() -> void:
	layer = 120
	process_mode = Node.PROCESS_MODE_ALWAYS
	_frame = _Frame.new()
	_frame.mouse_filter = Control.MOUSE_FILTER_IGNORE
	_frame.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(_frame)


func _process(delta: float) -> void:
	var owner: Control = get_viewport().gui_get_focus_owner()
	if owner != null and (not owner.is_visible_in_tree() or owner.has_meta(SKIP_META) or owner is LineEdit):
		owner = null
	if owner == null:
		target = null
		_frame.visible = false
		return
	var goal: Rect2 = screen_rect(owner).grow(OUTSET)
	if owner != target or not _frame.visible:
		# A new screen (or the first focus) snaps; moving inside a screen glides.
		if target == null or not is_instance_valid(target) or not _frame.visible:
			_frame.rect = goal
		target = owner
	var blend: float = clampf(delta * GLIDE_PER_SEC, 0.0, 1.0)
	_frame.rect = Rect2(_frame.rect.position.lerp(goal.position, blend), _frame.rect.size.lerp(goal.size, blend))
	_frame.strength = 0.72 + 0.28 * (0.5 + 0.5 * sin(Time.get_ticks_msec() * 0.001 * TAU * PULSE_HZ))
	_frame.visible = true
	_frame.queue_redraw()


static func screen_rect(control: Control) -> Rect2:
	## The control's rectangle in viewport (1920 x 1080 canvas) coordinates,
	## through any CanvasLayer it lives in.
	var xform: Transform2D = control.get_global_transform_with_canvas()
	return Rect2(xform.origin, control.size * xform.get_scale())
