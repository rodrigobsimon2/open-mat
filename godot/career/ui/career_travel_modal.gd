class_name CareerTravelModal
extends CareerModal
## "EVENT REGISTRATION · SELECT TRAVEL LOGISTICS" (spec "composicao" §3.2):
## BUDGET TRAVEL $180 (economy travel + shared room, -15% starting stamina
## ceiling) or PRO TRAVEL $650 (flight + hotel, full ceiling), side by side.
## A home-city event shows one LOCAL card: the entry fee is still paid here, so
## every registration shows its cost (operator 30/11/2026: "se eu me inscrever
## em um open da ibjjf tem que ter gasto"). The wear line says what the event
## takes: its own weekend entry, its energy and the fatigue of each bout.
## Example: hub.open_modal(CareerTravelModal.create(hub, event))

var event: CareerCalendar.CareerEvent
var options: Array[Button] = []
## ADCC Open and Worlds: the Absolute is entered with the registration (operator
## 13/12/2026), at the Worlds even after losing the division.
var with_absolute: bool = false
var absolute_button: Button


static func create(owner_hub: CareerHub, target: CareerCalendar.CareerEvent) -> CareerTravelModal:
	var modal: CareerTravelModal = CareerTravelModal.new()
	modal.event = target
	var title: String = "EVENT REGISTRATION · CONFIRM ENTRY" if owner_hub.session.is_local_event(target) else "EVENT REGISTRATION · SELECT TRAVEL LOGISTICS"
	modal.setup(owner_hub, title, 900.0, CareerFifa.CYAN, "modal-airport.jpg")
	return modal


func build() -> void:
	body.add_child(CareerFifa.text(LocalText.message("%s · %s · ENTRY %s") % [event.name, event.city, CareerStyle.money(event.fee)], 20, CareerStyle.TEXT, true))
	body.add_child(CareerFifa.text(LocalText.message("GYM BASE · %s") % str(hub.session.state.gym()["city"]), 18, CareerStyle.MUTED, true))
	body.add_child(CareerFifa.text(wear_line(), 18, CareerStyle.AMBER, true))
	var fatigue: int = hub.session.state.monthly_fatigue
	if fatigue >= 50:
		body.add_child(CareerFifa.text(LocalText.message("⚠ FATIGUE %d: STAMINA STARTS LOWER ON FIGHT DAY") % fatigue, 18, CareerStyle.ALERT, true))
	if event.absolute_kind() == "signup":
		absolute_button = CareerFifa.option(_absolute_text(), CareerFifa.CYAN, 860.0)
		absolute_button.pressed.connect(_toggle_absolute)
		body.add_child(absolute_button)
	var row: HBoxContainer = CareerStyle.hbox(18)
	if hub.session.is_local_event(event):
		row.add_child(_option("local", "LOCAL EVENT", 0, "Near your gym · Sleep at home", "100% Initial Stamina Ceiling (Fully Rested)", CareerStyle.GREEN))
	else:
		row.add_child(_option("budget", "BUDGET TRAVEL", CareerSession.BUDGET_TRAVEL, "Economy Travel + Shared Room", "-15% Initial Stamina Ceiling on Fight Day", CareerStyle.AMBER))
		row.add_child(_option("pro", "PRO TRAVEL", CareerSession.PRO_TRAVEL, "Direct Flight + Hotel Near Venue", "100% Initial Stamina Ceiling (Fully Rested)", CareerStyle.GREEN))
	body.add_child(row)
	body.add_child(CareerFifa.pad_prompt(["✕ CONFIRM ENTRY" if hub.session.is_local_event(event) else "✕ CONFIRM TRAVEL", "○ CANCEL"], 17))


func focus_default() -> void:
	## Starts on the first package. With the wide Absolute button above the
	## cards, Godot's own neighbour search went down to PRO and left from PRO
	## back to the button, so BUDGET could not be reached (operator 13/12/2026:
	## "fica travado só em pro travel").
	for index: int in options.size():
		var card: Button = options[index]
		card.focus_neighbor_left = card.get_path_to(options[maxi(index - 1, 0)])
		card.focus_neighbor_right = card.get_path_to(options[mini(index + 1, options.size() - 1)])
		if absolute_button != null:
			card.focus_neighbor_top = card.get_path_to(absolute_button)
	if absolute_button != null:
		absolute_button.focus_neighbor_bottom = absolute_button.get_path_to(options[0])
	options[0].grab_focus()


func _absolute_text() -> String:
	var answer: String = LocalText.label("YES" if with_absolute else "NO")
	var fee: int = CareerSession.absolute_fee(event)
	if fee == 0:  # the Worlds' Absolute is free
		return LocalText.message("ENTER THE ABSOLUTE TOO · FREE · %s") % answer
	return LocalText.message("ENTER THE ABSOLUTE TOO · +%s · %s") % [CareerStyle.money(fee), answer]


func _toggle_absolute() -> void:
	with_absolute = not with_absolute
	absolute_button.text = _absolute_text()


static func wear_line() -> String:
	return LocalText.message("EVENT WEEKEND (EXTRA SLOT 04) · -%d ENERGY · +%d FATIGUE PER BOUT") % [CareerWeek.EVENT_ENERGY, CareerWeek.BOUT_FATIGUE]


func _option(travel: String, title: String, cost: int, detail: String, effect: String, accent: Color) -> Button:
	var button: Button = CareerFifa.card(Vector2(414.0, 236.0))
	var stack: VBoxContainer = CareerStyle.vbox(6)
	stack.position = Vector2(20.0, 14.0)
	stack.size = Vector2(374.0, 208.0)
	button.add_child(stack)
	stack.add_child(CareerFifa.fine(title, 24, CareerStyle.TEXT, 374.0, true))
	stack.add_child(CareerFifa.fine(CareerStyle.money(cost), 34, accent, 374.0, true))
	stack.add_child(CareerFifa.fine(detail, 16, CareerStyle.MUTED, 374.0))
	stack.add_child(CareerFifa.fine(effect, 16, accent, 374.0))
	var total: int = event.fee + cost
	stack.add_child(CareerFifa.fine(LocalText.message("TOTAL WITH ENTRY: %s") % CareerStyle.money(total), 18, CareerStyle.TEXT, 374.0, true))
	if hub.session.state.cash < total:
		stack.add_child(CareerFifa.fine(LocalText.message("NOT ENOUGH CASH (%s)") % CareerStyle.money(total), 16, CareerStyle.ALERT, 374.0, true))
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(_preview.bind(total))
	button.pressed.connect(_choose.bind(travel))
	options.append(button)
	return button


func _preview(total: int) -> void:
	var delta: CareerWeek.Delta = CareerWeek.Delta.new()
	delta.cash = -total
	hub.header.preview(delta)


func _choose(travel: String) -> void:
	if not hub.session.register(event, travel, with_absolute):
		return
	close()
