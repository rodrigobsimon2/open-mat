class_name CareerModal
extends Control
## Centred modal over a dimmed hub (action picker, travel, gym directory,
## Creonte warning, invite decision, month-end report, ranking). The hub
## disables focus behind it; ○ closes it (closable) and □ calls secondary().
## Example: hub.open_modal(CareerTravelModal.create(event))

signal closed

var hub: CareerHub
var panel: PanelContainer
var body: VBoxContainer
var closable: bool = true


func setup(owner_hub: CareerHub, title: String, width: float, accent: Color = CareerStyle.FOCUS) -> void:
	hub = owner_hub
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var dim: ColorRect = ColorRect.new()
	dim.color = Color(0.0, 0.0, 0.0, 0.66)
	dim.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(dim)
	var center: CenterContainer = CenterContainer.new()
	center.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(center)
	panel = CareerStyle.panel(Vector2(width, 0.0), CareerStyle.PANEL_SOLID)
	(panel.get_theme_stylebox("panel") as StyleBoxFlat).border_color = accent
	center.add_child(panel)
	body = CareerStyle.vbox(14)
	panel.add_child(body)
	var bar: BroadcastPanel = CareerStyle.header(title, accent, width - 36.0)
	body.add_child(bar)
	build()


func build() -> void:
	pass


func secondary() -> void:
	pass


func focus_default() -> void:
	var first: Control = CareerTab._first_focusable(body)
	if first != null:
		first.grab_focus()


func close() -> void:
	if hub != null:
		hub.close_modal(self)
	closed.emit()
