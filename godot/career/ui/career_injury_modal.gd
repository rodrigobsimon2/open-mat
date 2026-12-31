class_name CareerInjuryModal
extends CareerModal
## A new injury (CareerInjury, operator 30/12/2026): what it is, what it takes from the
## athlete and the one decision about it, the clinic and its price against resting at home.
## Opens once, on the first quiet moment of the hub (CareerHub.announce_injury).
## Example: hub.open_modal(CareerInjuryModal.create(hub))

const WIDTH: float = 820.0
const ROW_WIDTH: float = WIDTH - 44.0

var clinic_button: Button
var rest_button: Button


static func create(owner_hub: CareerHub) -> CareerInjuryModal:
	var modal: CareerInjuryModal = CareerInjuryModal.new()
	var level: int = CareerInjury.grade(owner_hub.session.state)
	modal.setup(owner_hub, CareerInjury.GRADES[level], WIDTH, CareerStyle.ALERT, "legion-leg-entanglement.jpg", Vector2(0.5, 0.4))
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	state.injury["seen"] = true
	body.add_child(CareerFifa.text(CareerInjury.title(state), 40, CareerStyle.TEXT, true))
	for line: String in effects(state):
		body.add_child(CareerFifa.wrap(line, 20, CareerStyle.TEXT, ROW_WIDTH))
	var price: int = CareerInjury.clinic_price(state)
	if price > 0:
		clinic_button = _answer(LocalText.message("CLINIC: %s, BACK IN %s") % [CareerStyle.money(-price), LocalText.weeks(CareerInjury.clinic_weeks(state))], _treat)
		clinic_button.disabled = state.cash < price
		if clinic_button.disabled:
			body.add_child(CareerFifa.text("NOT ENOUGH MAT COINS", 17, CareerStyle.ALERT, true))
	rest_button = _answer(LocalText.message("REST: FREE, BACK IN %s") % LocalText.weeks(CareerInjury.weeks(state)), close)
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT"], 17))


static func effects(state: CareerState) -> PackedStringArray:
	## What the injury does, one line each.
	var lines: PackedStringArray = []
	if CareerInjury.out_weeks(state) > 0:
		lines.append(LocalText.message("No bouts and no sparring until it heals. The entries inside that time were given back."))
	else:
		lines.append(LocalText.message("You can fight, with %d%% less stamina and %d%% risk per bout of making it worse.") % [roundi(CareerInjury.ceiling_loss(state) * 100.0), roundi(CareerInjury.bout_risk(state) * 100.0)])
	if CareerInjury.training_share(state) < 1.0:
		lines.append(LocalText.message("Training pays half while it lasts."))
	lines.append(LocalText.message("Each PHYSIO block takes a week off."))
	return lines


static func warning(state: CareerState) -> String:
	## The line of the screens where he enters an event, "" when healthy.
	## Example: "⚠ KNEE · 3 WEEKS: -20% STAMINA, 30% RISK PER BOUT OF MAKING IT WORSE"
	if not state.injured:
		return ""
	return LocalText.message("⚠ %s: -%d%% STAMINA, %d%% RISK PER BOUT OF MAKING IT WORSE") % [
		CareerInjury.title(state), roundi(CareerInjury.ceiling_loss(state) * 100.0), roundi(CareerInjury.bout_risk(state) * 100.0)]


func _answer(text: String, pressed: Callable) -> Button:
	var button: Button = CareerFifa.option("✕  " + text, CareerFifa.CYAN, ROW_WIDTH)
	button.pressed.connect(pressed)
	body.add_child(button)
	return button


func focus_default() -> void:
	(rest_button if clinic_button == null or clinic_button.disabled else clinic_button).grab_focus()


func _treat() -> void:
	if CareerInjury.go_to_clinic(hub.session.state):
		hub.session.save()
		close()
