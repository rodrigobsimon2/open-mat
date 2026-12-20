class_name CareerEntryModal
extends CareerModal
## Confirms an event's entry: what it costs, in money and in the athlete's week, and
## the Absolute where it is entered with the registration (ADCC Open and Worlds,
## operator 13/12/2026). There is no trip to choose (operator 15/12/2026: "deixe
## somente o custo do evento"). The price is the batch of the day, and the modal says
## when it rises (operator 16/12/2026).
## Example: hub.open_modal(CareerEntryModal.create(hub, event))

const WIDTH: float = 720.0
const ROW_WIDTH: float = WIDTH - 44.0

var event: CareerCalendar.CareerEvent
var with_absolute: bool = false
var absolute_button: Button
## Only at ADCC events: with or without the rash guard (CareerState.adcc_shirtless).
var shirt_button: Button
## Every event but a UFC BJJ card: leggings under the shorts, black or white.
var leggings_button: Button
var confirm_button: Button


static func create(owner_hub: CareerHub, target: CareerCalendar.CareerEvent) -> CareerEntryModal:
	var modal: CareerEntryModal = CareerEntryModal.new()
	modal.event = target
	modal.setup(owner_hub, "EVENT REGISTRATION", WIDTH, CareerFifa.CYAN)
	return modal


func build() -> void:
	body.add_child(CareerFifa.wrap(LocalText.proper(event.name), 30, CareerStyle.TEXT, ROW_WIDTH))
	if event.fee > 0:
		body.add_child(CareerFifa.text(batch_line(), 18, CareerStyle.TEXT, true))
	body.add_child(CareerFifa.text(wear_line(), 18, CareerStyle.MUTED, true))
	var fatigue: int = hub.session.state.monthly_fatigue
	if fatigue >= 50:
		body.add_child(CareerFifa.text(LocalText.message("⚠ FATIGUE %d: STAMINA STARTS LOWER ON FIGHT DAY") % fatigue, 18, CareerStyle.ALERT, true))
	if event.org == "ADCC":
		shirt_button = CareerFifa.option("", CareerFifa.CYAN, ROW_WIDTH)
		shirt_button.pressed.connect(_toggle_shirt)
		body.add_child(shirt_button)
	if not event.invite_only:
		leggings_button = CareerFifa.option("", CareerFifa.CYAN, ROW_WIDTH)
		leggings_button.pressed.connect(_toggle_leggings)
		body.add_child(leggings_button)
	if event.absolute_kind() == "signup":
		absolute_button = CareerFifa.option("", CareerFifa.CYAN, ROW_WIDTH)
		absolute_button.pressed.connect(_toggle_absolute)
		body.add_child(absolute_button)
	confirm_button = CareerFifa.option("", CareerFifa.CYAN, ROW_WIDTH)
	confirm_button.focus_entered.connect(_preview)
	confirm_button.pressed.connect(_confirm)
	body.add_child(confirm_button)
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ CANCEL"], 17))
	_refresh()


func focus_default() -> void:
	confirm_button.grab_focus()


func _refresh() -> void:
	var cost: int = hub.session.entry_cost(event, with_absolute)
	confirm_button.disabled = hub.session.state.cash < cost
	confirm_button.text = LocalText.label("NOT ENOUGH MAT COINS (%s)" if confirm_button.disabled else "CONFIRM ENTRY: %s") % CareerStyle.money(cost)
	if shirt_button != null:
		shirt_button.text = LocalText.label("RASH GUARD: %s") % LocalText.label("NO, SHIRTLESS" if hub.session.state.adcc_shirtless else "YES")
	if leggings_button != null:
		leggings_button.text = LocalText.label("LEGGINGS: %s") % LocalText.label({"": "NO", "black": "BLACK", "white": "WHITE"}[hub.session.state.ibjjf_leggings])
	if absolute_button == null:
		return
	var fee: int = CareerSession.absolute_fee(event)
	var price: String = LocalText.label("FREE") if fee == 0 else "+" + CareerStyle.money(fee)  # free at the Worlds
	absolute_button.text = LocalText.label("ABSOLUTE TOO (%s): %s") % [price, LocalText.label("YES" if with_absolute else "NO")]


func _toggle_shirt() -> void:
	hub.session.state.adcc_shirtless = not hub.session.state.adcc_shirtless
	_refresh()


func _toggle_leggings() -> void:
	var colours: PackedStringArray = HumanClothes.LEGGING_COLOURS
	hub.session.state.ibjjf_leggings = colours[(colours.find(hub.session.state.ibjjf_leggings) + 1) % colours.size()]
	_refresh()


func _toggle_absolute() -> void:
	with_absolute = not with_absolute
	_refresh()


func batch_line() -> String:
	## "EARLY BATCH: $120 (REGULAR $150) · PRICE RISES IN 2 WEEKS"
	var weeks: int = hub.session.weeks_until(event)
	var left: int = CareerCalendar.weeks_to_next_batch(weeks)
	var line: String = LocalText.message("%s: %s (REGULAR %s)") % [LocalText.message(CareerCalendar.BATCHES[CareerCalendar.batch(weeks)]), CareerStyle.money(CareerCalendar.entry_fee(event, weeks)), CareerStyle.money(event.fee)]
	if left <= 0:
		return line
	return line + " · " + (LocalText.message("PRICE RISES NEXT WEEK") if left == 1 else LocalText.message("PRICE RISES IN %d WEEKS") % left)


static func wear_line() -> String:
	return LocalText.message("-%d ENERGY · +%d FATIGUE / BOUT") % [CareerWeek.EVENT_ENERGY, CareerWeek.BOUT_FATIGUE]


func _preview() -> void:
	var delta: CareerWeek.Delta = CareerWeek.Delta.new()
	delta.cash = -hub.session.entry_cost(event, with_absolute)
	hub.header.preview(delta)


func _confirm() -> void:
	if hub.session.register(event, with_absolute):
		close()
