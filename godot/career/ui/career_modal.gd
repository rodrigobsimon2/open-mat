class_name CareerModal
extends Control
## Centred modal over a dimmed hub (event entry, gym directory, all ratings,
## Creonte warning, invite decision, month-end report), in the career UI v2
## look: a square graphite panel with a cyan top line, the title in Barlow
## Condensed, and an optional photo strip on top (modal-airport for the entry,
## modal-phone for invites and the month report). The hub disables focus
## behind it; ○ closes it (closable) and □ calls secondary().
## Example: hub.open_modal(CareerEntryModal.create(hub, event))

signal closed

const PANEL_FILL: Color = Color(UiTokens.PAPER, 0.98)
const PHOTO_HEIGHT: float = 170.0

var hub: CareerHub
var panel: PanelContainer
var body: VBoxContainer
var closable: bool = true


func setup(
	owner_hub: CareerHub,
	title: String,
	width: float,
	accent: Color = CareerFifa.CYAN,
	photo: String = "",
	photo_focal: Vector2 = Vector2(0.5, 0.45)
) -> void:
	hub = owner_hub
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var dim: ColorRect = ColorRect.new()
	dim.color = Color(UiTokens.PAPER, 0.7)
	dim.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(dim)
	var center: CenterContainer = CenterContainer.new()
	center.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(center)
	panel = CareerFifa.box(Vector2(width, 0.0), PANEL_FILL)
	var style: StyleBoxFlat = panel.get_theme_stylebox("panel") as StyleBoxFlat
	style.border_width_top = 5
	style.border_color = UiTokens.INK  # cyan is only the focused answer
	center.add_child(panel)
	body = CareerStyle.vbox(14)
	panel.add_child(body)
	if not photo.is_empty():
		body.add_child(_photo_strip(photo, width - 44.0, photo_focal))
	body.add_child(CareerFifa.section(title, accent if accent != CareerFifa.CYAN else CareerFifa.RED, width - 44.0))
	build()


static func _photo_strip(file: String, width: float, focal: Vector2) -> Control:
	var strip: Control = Control.new()
	strip.custom_minimum_size = Vector2(width, PHOTO_HEIGHT)
	strip.clip_contents = true
	strip.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var rect: Rect2 = Rect2(0.0, 0.0, width, PHOTO_HEIGHT)
	CareerFifa.photo(strip, file, rect, focal)
	CareerFifa.gradient(strip, Rect2(0.0, PHOTO_HEIGHT * 0.45, width, PHOTO_HEIGHT * 0.55), Color(PANEL_FILL, 0.0), PANEL_FILL, 180.0)
	return strip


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
