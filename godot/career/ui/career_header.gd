class_name CareerHeader
extends Control
## Persistent two-row top bar of the career hub (spec "composicao" §2):
##   [L1] HUB  CALENDAR  GYM & SKILLS  BUSINESS  MATFEED(n) [R1]   2026 · ADCC YEAR
##   2026 · M03 W2 | CASH $1,240 | ENERGY [bar] 80 | FATIGUE [bar] 30 | HYPE 1,450
## Cash turns red in debt, FATIGUE pulses red from 75, and the focused action's
## change shows as ghost segments and blinking deltas (preview / clear_preview).
## Example: header.refresh(state, 0); header.preview(CareerWeek.preview(state, action))

const TABS: PackedStringArray = ["HUB", "CALENDAR", "GYM & SKILLS", "BUSINESS", "MATFEED"]
const ROW1_Y: float = CareerStyle.MARGIN_Y
const ROW2_Y: float = CareerStyle.MARGIN_Y + 58.0
const ROW_HEIGHT: float = 48.0

var tab_labels: Array[Label] = []
var tab_plates: Array[ColorRect] = []
var feed_badge: Label
var year_label: Label
var date_label: Label
var cash_label: Label
var cash_ghost: Label
var energy_meter: CareerMeter
var energy_label: Label
var fatigue_meter: CareerMeter
var fatigue_label: Label
var hype_label: Label
var hype_ghost: Label
var _time: float = 0.0


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	_build_tabs()
	_build_resources()


func _build_tabs() -> void:
	var strip: ColorRect = _strip(ROW1_Y)
	var row: HBoxContainer = CareerStyle.hbox(6)
	row.position = Vector2(14.0, 0.0)
	row.size = Vector2(1300.0, ROW_HEIGHT)
	strip.add_child(row)
	var brand: Label = CareerStyle.label("OPEN MAT 26", 20, CareerStyle.TEXT, true)
	brand.custom_minimum_size = Vector2(150.0, ROW_HEIGHT)
	row.add_child(brand)
	row.add_child(_chip("L1"))
	for index: int in range(TABS.size()):
		var plate: ColorRect = ColorRect.new()
		plate.custom_minimum_size = Vector2(_tab_width(TABS[index]), ROW_HEIGHT - 10.0)
		plate.size_flags_vertical = Control.SIZE_SHRINK_CENTER
		var caption: Label = BroadcastStyle.label(TABS[index], 20, CareerStyle.MUTED, true)
		caption.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		plate.add_child(caption)
		row.add_child(plate)
		tab_plates.append(plate)
		tab_labels.append(caption)
	feed_badge = BroadcastStyle.label("", 14, Color.WHITE, true)
	feed_badge.size = Vector2(22.0, 18.0)
	feed_badge.position = Vector2(tab_plates[4].custom_minimum_size.x - 20.0, -2.0)
	tab_plates[4].add_child(feed_badge)
	row.add_child(_chip("R1"))
	year_label = CareerStyle.label("", 20, CareerStyle.AMBER, true)
	year_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	year_label.position = Vector2(strip.size.x - 420.0, 0.0)
	year_label.size = Vector2(400.0, ROW_HEIGHT)
	strip.add_child(year_label)


static func _tab_width(text: String) -> float:
	return 40.0 + text.length() * 11.0


func _chip(text: String) -> Control:
	var chip: ColorRect = ColorRect.new()
	chip.color = Color(0.2, 0.23, 0.29)
	chip.custom_minimum_size = Vector2(38.0, 26.0)
	chip.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	var caption: Label = BroadcastStyle.label(text, 15, CareerStyle.TEXT, true)
	caption.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	chip.add_child(caption)
	return chip


func _strip(y: float) -> ColorRect:
	var strip: ColorRect = ColorRect.new()
	strip.color = Color(0.055, 0.067, 0.086, 0.95)
	strip.position = Vector2(CareerStyle.MARGIN_X, y)
	strip.size = Vector2(CareerStyle.WIDTH - CareerStyle.MARGIN_X * 2.0, ROW_HEIGHT)
	strip.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(strip)
	return strip


func _build_resources() -> void:
	var strip: ColorRect = _strip(ROW2_Y)
	strip.color = Color(0.094, 0.114, 0.149, 0.95)
	var row: HBoxContainer = CareerStyle.hbox(26)
	row.position = Vector2(20.0, 0.0)
	row.size = Vector2(strip.size.x - 40.0, ROW_HEIGHT)
	strip.add_child(row)
	date_label = _value(row, "", 22, CareerStyle.TEXT)
	date_label.custom_minimum_size.x = 190.0
	row.add_child(_caption("CASH"))
	cash_label = _value(row, "", 24, CareerStyle.GREEN)
	cash_ghost = _value(row, "", 18, CareerStyle.GREEN)
	cash_ghost.custom_minimum_size.x = 70.0
	row.add_child(_caption("ENERGY"))
	energy_meter = CareerMeter.create(CareerStyle.BLUE, Vector2(240.0, 16.0))
	energy_meter.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	row.add_child(energy_meter)
	energy_label = _value(row, "", 22, CareerStyle.TEXT)
	row.add_child(_caption("FATIGUE"))
	fatigue_meter = CareerMeter.create(CareerStyle.AMBER, Vector2(240.0, 16.0))
	fatigue_meter.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	fatigue_meter.pulse_from = CareerWeek.HIGH_FATIGUE
	row.add_child(fatigue_meter)
	fatigue_label = _value(row, "", 22, CareerStyle.TEXT)
	row.add_child(_caption("HYPE"))
	hype_label = _value(row, "", 24, CareerStyle.TEXT)
	hype_ghost = _value(row, "", 18, CareerStyle.BLUE)


func _caption(text: String) -> Label:
	var caption: Label = CareerStyle.label(text, 16, CareerStyle.MUTED, true)
	caption.custom_minimum_size.y = ROW_HEIGHT
	return caption


func _value(row: HBoxContainer, text: String, size_px: int, color: Color) -> Label:
	var value: Label = CareerStyle.label(text, size_px, color, true)
	value.custom_minimum_size.y = ROW_HEIGHT
	row.add_child(value)
	return value


func refresh(state: CareerState, active_tab: int) -> void:
	for index: int in range(tab_labels.size()):
		var active: bool = index == active_tab
		tab_plates[index].color = CareerStyle.FOCUS if active else Color(0, 0, 0, 0)
		tab_labels[index].add_theme_color_override("font_color", CareerStyle.TEXT if active else CareerStyle.MUTED)
	var unread: int = state.invites.size()
	feed_badge.text = str(unread) if unread > 0 else ""
	year_label.text = "%d · %s" % [state.year, "ADCC YEAR" if state.adcc_year() else "ADCC TRIALS YEAR"]
	date_label.text = state.date_text()
	cash_label.text = CareerStyle.money(state.cash)
	cash_label.add_theme_color_override("font_color", CareerStyle.ALERT if state.cash < 0 else CareerStyle.GREEN)
	var energy: int = CareerWeek.planned_energy(state)
	energy_meter.set_value(energy)
	energy_label.text = str(energy)
	fatigue_meter.set_value(state.monthly_fatigue)
	fatigue_label.text = str(state.monthly_fatigue)
	hype_label.text = CareerStyle.money(state.hype).trim_prefix("$")


func preview(delta: CareerWeek.Delta) -> void:
	energy_meter.preview(delta.energy if delta != null else 0)
	fatigue_meter.preview(delta.fatigue if delta != null else 0)
	if delta == null:
		cash_ghost.text = ""
		hype_ghost.text = ""
		return
	cash_ghost.text = "" if delta.cash == 0 else ("+" if delta.cash > 0 else "") + CareerStyle.money(delta.cash)
	cash_ghost.add_theme_color_override("font_color", CareerStyle.GREEN if delta.cash > 0 else CareerStyle.ALERT)
	hype_ghost.text = "" if delta.hype == 0 else CareerStyle.signed(delta.hype)


func clear_preview() -> void:
	preview(null)


func _process(delta: float) -> void:
	_time += delta
	var blink: float = 0.6 + 0.4 * sin(_time * 7.0)
	cash_ghost.modulate.a = blink
	hype_ghost.modulate.a = blink
