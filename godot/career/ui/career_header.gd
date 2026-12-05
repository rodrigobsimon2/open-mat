class_name CareerHeader
extends Control
## Persistent shell of the career UI v2 (spec §2): the athlete plate top left
## (OPEN MAT crest with a cyan base line, name, academy · division, grey OVR
## block, right edge cut on the diagonal), the resource plate top right (only
## cash, ENERGY and HYPE, left edge cut) and the contiguous tab strip (58% of
## the width, 40 px, the active tab cyan with dark text, OFFICE with its unread
## badge). Tabs change with L1 / R1 only, so the strip takes no focus.
## Example: header.session = session; header.refresh(session.state, 0)

const TABS: PackedStringArray = ["CENTRAL", "TRAINING", "CALENDAR", "OFFICE", "RANKING", "STORE", "MY FIGHTER"]
const OFFICE_TAB: int = 3
## The plate ends just past the OVR block, cut on the diagonal (spec §2).
const OVR_X: float = 446.0
const OVR_WIDTH: float = 76.0
const PLATE_CUT_PX: float = 44.0
const ATHLETE_WIDTH: float = OVR_X + OVR_WIDTH + PLATE_CUT_PX
const RESOURCE_WIDTH: float = 560.0
const TAB_STRIP_SHARE: float = 0.58

var session: CareerSession
var name_label: Label
var gym_label: Label
var ovr_label: Label
var cash_label: Label
var energy_label: Label
var hype_label: Label
var cash_ghost: Label
var energy_ghost: Label
var tab_plates: Array[ColorRect] = []
var tab_labels: Array[Label] = []
var office_badge: PanelContainer
var office_badge_label: Label


class SlantPlate:
	extends Control
	## A flat plate whose right (or left) edge is cut on the diagonal (CSS
	## clip-path polygon(0 0, 100% 0, 92% 100%, 0 100%) and its mirror).
	var fill: Color = CareerFifa.PLATE
	var cut_right: bool = true
	var cut_px: float = 44.0

	func _draw() -> void:
		var w: float = size.x
		var h: float = size.y
		var inset: float = cut_px
		var points: PackedVector2Array = (
			PackedVector2Array([Vector2(0, 0), Vector2(w, 0), Vector2(w - inset, h), Vector2(0, h)])
			if cut_right
			else PackedVector2Array([Vector2(inset, 0), Vector2(w, 0), Vector2(w, h), Vector2(0, h)])
		)
		draw_colored_polygon(points, fill)


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	_build_athlete_plate()
	_build_resource_plate()
	_build_tabs()


func _build_athlete_plate() -> void:
	var plate: SlantPlate = SlantPlate.new()
	plate.position = Vector2(CareerFifa.LEFT, CareerFifa.HEADER_Y)
	plate.size = Vector2(ATHLETE_WIDTH, CareerFifa.PLATE_HEIGHT)
	plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(plate)
	var crest: Control = CareerFifa.panel(Vector2(44.0, 44.0), CareerFifa.GRAPHITE)
	CareerFifa.place(plate, crest, Vector2(10.0, 7.0))
	var mark: Label = CareerFifa.title("OPEN\nMAT", 13, Color.WHITE, 800)
	mark.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	mark.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	CareerFifa.place(crest, mark, Vector2.ZERO, Vector2(44.0, 40.0))
	var line: ColorRect = ColorRect.new()
	line.color = CareerFifa.RED
	CareerFifa.place(crest, line, Vector2(0.0, 40.0), Vector2(44.0, 4.0))
	name_label = CareerFifa.title("", 30, CareerFifa.GRAPHITE, 800)
	name_label.clip_text = true
	CareerFifa.place(plate, name_label, Vector2(66.0, 2.0), Vector2(OVR_X - 76.0, 34.0))
	gym_label = CareerFifa.body("", 13, CareerFifa.MUTED_DARK, 500)
	gym_label.clip_text = true
	CareerFifa.place(plate, gym_label, Vector2(66.0, 34.0), Vector2(OVR_X - 76.0, 18.0))
	var ovr: Control = CareerFifa.panel(Vector2(OVR_WIDTH, CareerFifa.PLATE_HEIGHT), CareerFifa.OVR_GREY)
	CareerFifa.place(plate, ovr, Vector2(OVR_X, 0.0))
	var caption: Label = CareerFifa.title("OVR", 13, Color(1, 1, 1, 0.8), 700)
	caption.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(ovr, caption, Vector2(0.0, 4.0), Vector2(76.0, 16.0))
	ovr_label = CareerFifa.title("", 34, Color.WHITE, 800)
	ovr_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(ovr, ovr_label, Vector2(0.0, 16.0), Vector2(76.0, 38.0))


func _build_resource_plate() -> void:
	var plate: SlantPlate = SlantPlate.new()
	plate.cut_right = false
	plate.position = Vector2(CareerFifa.LEFT + CareerFifa.SAFE_WIDTH - RESOURCE_WIDTH, CareerFifa.HEADER_Y)
	plate.size = Vector2(RESOURCE_WIDTH, CareerFifa.PLATE_HEIGHT)
	plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(plate)
	var items: HBoxContainer = CareerFifa.row(18)
	items.alignment = BoxContainer.ALIGNMENT_END
	CareerFifa.place(plate, items, Vector2(60.0, 0.0), Vector2(RESOURCE_WIDTH - 80.0, CareerFifa.PLATE_HEIGHT))
	var dollar: PanelContainer = CareerFifa.tag("$", CareerFifa.GRAPHITE, Color.WHITE, 18)
	dollar.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	items.add_child(dollar)
	cash_label = _resource(items, "")
	cash_ghost = _ghost(items)
	items.add_child(_divider())
	_resource(items, "ENERGY:", CareerFifa.MUTED_DARK)
	energy_label = _resource(items, "")
	energy_ghost = _ghost(items)
	items.add_child(_divider())
	_resource(items, "HYPE:", CareerFifa.MUTED_DARK)
	hype_label = _resource(items, "")


static func _resource(parent: Control, text: String, color: Color = CareerFifa.GRAPHITE) -> Label:
	var label: Label = CareerFifa.title(text, 26, color, 800 if color == CareerFifa.GRAPHITE else 700)
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	label.size_flags_vertical = Control.SIZE_FILL
	parent.add_child(label)
	return label


static func _ghost(parent: Control) -> Label:
	## What the focused option would change (travel choice), shown in red/green.
	var label: Label = CareerFifa.title("", 18, CareerFifa.CRIMSON, 700)
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	label.size_flags_vertical = Control.SIZE_FILL
	parent.add_child(label)
	return label


static func _divider() -> Control:
	var line: ColorRect = ColorRect.new()
	line.color = Color(0, 0, 0, 0.18)
	line.custom_minimum_size = Vector2(2.0, 28.0)
	line.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	line.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return line


func _build_tabs() -> void:
	var width: float = floorf(CareerFifa.SAFE_WIDTH * TAB_STRIP_SHARE / TABS.size())
	for index: int in range(TABS.size()):
		var plate: ColorRect = ColorRect.new()
		plate.position = Vector2(roundf(CareerFifa.LEFT) + width * index, CareerFifa.TABS_Y)
		plate.size = Vector2(width, CareerFifa.TAB_HEIGHT)
		plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
		add_child(plate)
		var caption: Label = CareerFifa.title(TABS[index], 22, CareerFifa.GRAPHITE, 700)
		caption.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		caption.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		CareerFifa.place(plate, caption, Vector2.ZERO, plate.size)
		tab_plates.append(plate)
		tab_labels.append(caption)
	office_badge = CareerFifa.tag("", CareerFifa.CRIMSON, Color.WHITE, 15)
	add_child(office_badge)
	office_badge.position = Vector2(CareerFifa.LEFT + width * (OFFICE_TAB + 0.78), CareerFifa.TABS_Y + 9.0)
	office_badge_label = office_badge.get_child(0) as Label


func refresh(state: CareerState, active_tab: int) -> void:
	if session != null:
		name_label.text = _short_name(session.athlete_name())
		gym_label.text = "%s · %s" % [str(state.gym()["name"]), LocalText.division(session.profile.weight_class())]
		ovr_label.text = str(session.overall())
	cash_label.text = CareerStyle.money(state.cash) if state.debt <= 0 else "-%s" % CareerStyle.money(state.debt)
	cash_label.add_theme_color_override("font_color", CareerFifa.GRAPHITE if state.debt <= 0 else CareerFifa.CRIMSON)
	energy_label.text = str(CareerWeek.planned_energy(state))  # what the planned blocks leave
	hype_label.text = _thousands(state.hype)
	for index: int in range(tab_plates.size()):
		var on: bool = index == active_tab
		# The open tab is graphite with white text: cyan is only the D-pad focus,
		# and a cyan tab read as a second selection next to the focused tile.
		tab_plates[index].color = CareerFifa.GRAPHITE if on else CareerFifa.LIGHT
		tab_labels[index].add_theme_color_override("font_color", Color.WHITE if on else CareerFifa.GRAPHITE)
	var unread: int = CareerOfficeTab.unread_count(state)
	office_badge.visible = unread > 0
	office_badge_label.text = str(unread)


static func _short_name(full: String) -> String:
	## "Ana Silva" -> "A. SILVA" (the prototype's plate); one word stays whole.
	var parts: PackedStringArray = full.strip_edges().split(" ", false)
	if parts.size() < 2:
		return full.to_upper()
	return ("%s. %s" % [parts[0].left(1), " ".join(parts.slice(1))]).to_upper()


static func _thousands(value: int) -> String:
	## 1450 -> "1,450".
	var digits: String = str(absi(value))
	var out: String = ""
	while digits.length() > 3:
		out = "," + digits.right(3) + out
		digits = digits.left(digits.length() - 3)
	return ("-" if value < 0 else "") + digits + out


func preview(delta: CareerWeek.Delta) -> void:
	## Ghost values of a focused option (CareerTravelModal), cleared by clear_preview().
	cash_ghost.text = CareerStyle.signed(delta.cash) if delta.cash != 0 else ""
	energy_ghost.text = CareerStyle.signed(delta.energy) if delta.energy != 0 else ""


func clear_preview() -> void:
	cash_ghost.text = ""
	energy_ghost.text = ""
