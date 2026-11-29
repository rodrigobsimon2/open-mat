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
	modal.setup(owner_hub, "EVENT REGISTRATION · SELECT TRAVEL LOGISTICS", 900.0)
	return modal


func build() -> void:
	body.add_child(CareerStyle.label("%s · %s · ENTRY %s" % [event.name, event.city.to_upper(), CareerStyle.money(event.fee)], 20, CareerStyle.TEXT, true))
	var row: HBoxContainer = CareerStyle.hbox(18)
	row.add_child(_option("budget", "BUDGET TRAVEL", CareerSession.BUDGET_TRAVEL, "Overnight Bus + Shared Hostel Room", "-15% Initial Stamina Ceiling on Fight Day", CareerStyle.AMBER))
	row.add_child(_option("pro", "PRO TRAVEL", CareerSession.PRO_TRAVEL, "Direct Flight + Hotel Near Venue", "100% Initial Stamina Ceiling (Fully Rested)", CareerStyle.GREEN))
	body.add_child(row)
	body.add_child(CareerStyle.label("✕ CONFIRM    ○ CANCEL", 16, CareerStyle.MUTED, true))


func _option(travel: String, title: String, cost: int, detail: String, effect: String, accent: Color) -> Button:
	var button: Button = CareerStyle.card_button(Vector2(414.0, 230.0))
	var stack: VBoxContainer = CareerStyle.vbox(10)
	stack.position = Vector2(20.0, 16.0)
	stack.size = Vector2(374.0, 200.0)
	button.add_child(stack)
	stack.add_child(CareerStyle.label(title, 26, CareerStyle.TEXT, true))
	stack.add_child(CareerStyle.label(CareerStyle.money(cost), 40, accent, true))
	stack.add_child(CareerStyle.wrap(detail, 18, CareerStyle.MUTED, 374.0))
	stack.add_child(CareerStyle.wrap(effect, 18, accent, 374.0))
	var total: int = event.fee + cost
	if hub.session.state.cash < total:
		stack.add_child(CareerStyle.label("NOT ENOUGH CASH (%s)" % CareerStyle.money(total), 16, CareerStyle.ALERT, true))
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
		hub.toast("NOT ENOUGH CASH")
		return
	hub.toast("REGISTERED · %s" % event.name)
	close()
