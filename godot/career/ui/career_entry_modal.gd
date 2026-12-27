class_name CareerEntryModal
extends CareerModal
## Confirms free registration, wear and the optional ADCC Open / Worlds Absolute.
## Example: hub.open_modal(CareerEntryModal.create(hub, event))

const WIDTH: float = 720.0
const ROW_WIDTH: float = WIDTH - 44.0

var event: CareerCalendar.CareerEvent
var with_absolute: bool = false
var absolute_button: Button
## Only at ADCC events: with or without the rash guard (CareerState.adcc_shirtless).
var shirt_button: Button
## Every no-gi event but a UFC BJJ card: leggings under the shorts, black or white.
var leggings_button: Button
## Only at gi events: the colour of the gi (CareerState.gi_colour).
var gi_button: Button
var confirm_button: Button


static func create(owner_hub: CareerHub, target: CareerCalendar.CareerEvent) -> CareerEntryModal:
	var modal: CareerEntryModal = CareerEntryModal.new()
	modal.event = target
	modal.setup(owner_hub, "EVENT REGISTRATION", WIDTH, CareerFifa.CYAN)
	return modal


func build() -> void:
	body.add_child(CareerFifa.wrap(LocalText.proper(event.name), 30, CareerStyle.TEXT, ROW_WIDTH))
	body.add_child(CareerFifa.text(wear_line(), 18, CareerStyle.MUTED, true))
	var fatigue: int = hub.session.state.monthly_fatigue
	if fatigue >= 50:
		body.add_child(CareerFifa.text(LocalText.message("⚠ FATIGUE %d: STAMINA STARTS LOWER ON FIGHT DAY") % fatigue, 18, CareerStyle.ALERT, true))
	if event.org == "ADCC":
		shirt_button = _row(_toggle_shirt)
	if event.is_gi():
		gi_button = _row(_change_gi)
	elif not event.invite_only:
		leggings_button = _row(_toggle_leggings)
	if event.absolute_kind() == "signup":
		absolute_button = _row(_toggle_absolute)
	confirm_button = _row(_confirm)
	confirm_button.focus_entered.connect(_preview)
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ CANCEL"], 17))
	_refresh()


func _row(pressed: Callable) -> Button:
	var button: Button = CareerFifa.option("", CareerFifa.CYAN, ROW_WIDTH)
	button.pressed.connect(pressed)
	body.add_child(button)
	return button


func focus_default() -> void:
	confirm_button.grab_focus()


func _refresh() -> void:
	confirm_button.text = LocalText.label("CONFIRM ENTRY: %s") % LocalText.label("FREE")
	if shirt_button != null:
		shirt_button.text = LocalText.label("RASH GUARD: %s") % LocalText.label("NO, SHIRTLESS" if hub.session.state.adcc_shirtless else "YES")
	if leggings_button != null:
		leggings_button.text = LocalText.label("LEGGINGS: %s") % LocalText.label({"": "NO", "black": "BLACK", "white": "WHITE"}[hub.session.state.ibjjf_leggings])
	if gi_button != null:
		gi_button.text = LocalText.label("GI: %s") % LocalText.label(GiWear.NAMES[GiWear.valid(hub.session.state.gi_colour)])
	if absolute_button == null:
		return
	var price: String = LocalText.label("FREE")
	absolute_button.text = LocalText.label("ABSOLUTE TOO (%s): %s") % [price, LocalText.label("YES" if with_absolute else "NO")]


func _toggle_shirt() -> void:
	hub.session.state.adcc_shirtless = not hub.session.state.adcc_shirtless
	_refresh()


func _toggle_leggings() -> void:
	var colours: PackedStringArray = HumanClothes.LEGGING_COLOURS
	hub.session.state.ibjjf_leggings = colours[(colours.find(hub.session.state.ibjjf_leggings) + 1) % colours.size()]
	_refresh()


func _change_gi() -> void:
	hub.session.state.gi_colour = GiWear.next_colour(hub.session.state.gi_colour)
	_refresh()


func _toggle_absolute() -> void:
	with_absolute = not with_absolute
	_refresh()


static func wear_line() -> String:
	return LocalText.message("-%d ENERGY · +%d FATIGUE / BOUT") % [CareerWeek.EVENT_ENERGY, CareerWeek.BOUT_FATIGUE]


func _preview() -> void:
	var delta: CareerWeek.Delta = CareerWeek.Delta.new()
	delta.cash = -hub.session.entry_cost(event, with_absolute)
	hub.header.preview(delta)


func _confirm() -> void:
	if hub.session.register(event, with_absolute):
		close()
