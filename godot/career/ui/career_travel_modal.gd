class_name CareerTravelModal
extends CareerModal
## "EVENT REGISTRATION · SELECT TRAVEL LOGISTICS" (spec "composicao" §3.2):
## BUDGET TRAVEL $180 (overnight bus + shared room, -15% starting stamina
## ceiling) or PRO TRAVEL $650 (flight + hotel, full ceiling), side by side.
## Example: hub.open_modal(CareerTravelModal.create(hub, event))

var event: CareerCalendar.CareerEvent
var options: Array[Button] = []


static func create(owner_hub: CareerHub, target: CareerCalendar.CareerEvent) -> CareerTravelModal:
	var modal: CareerTravelModal = CareerTravelModal.new()
	modal.event = target
	modal.setup(owner_hub, "EVENT REGISTRATION · SELECT TRAVEL LOGISTICS", 900.0, CareerFifa.CYAN, "modal-airport.jpg")
	return modal


func build() -> void:
	body.add_child(CareerFifa.text("%s · %s · ENTRY %s" % [event.name, event.city.to_upper(), CareerStyle.money(event.fee)], 20, CareerStyle.TEXT, true))
	var row: HBoxContainer = CareerStyle.hbox(18)
	row.add_child(_option("budget", "BUDGET TRAVEL", CareerSession.BUDGET_TRAVEL, "Overnight Bus + Shared Hostel Room", "-15% Initial Stamina Ceiling on Fight Day", CareerStyle.AMBER))
	row.add_child(_option("pro", "PRO TRAVEL", CareerSession.PRO_TRAVEL, "Direct Flight + Hotel Near Venue", "100% Initial Stamina Ceiling (Fully Rested)", CareerStyle.GREEN))
	body.add_child(row)
	body.add_child(CareerFifa.pad_prompt(["✕ CONFIRM TRAVEL", "○ CANCEL"], 17))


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
	if hub.session.state.cash < total:
		stack.add_child(CareerFifa.fine("NOT ENOUGH CASH (%s)" % CareerStyle.money(total), 16, CareerStyle.ALERT, 374.0, true))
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
	if not hub.session.register(event, travel):
		return
	close()
