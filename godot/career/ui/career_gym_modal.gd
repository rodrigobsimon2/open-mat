class_name CareerGymModal
extends CareerModal
## NO-GI GYM DIRECTORY (spec "composicao" §3.3): a grid of the gym cards
## (logo, city, fee, overall and hype needed; no training bonus since
## 01/12/2026). While the focused move would tag
## the athlete, a red banner blinks: WARNING: LEAVING NOW WILL TRIGGER THE
## "CREONTE" TAG. ✕ on such a card asks again (CareerCreonteModal).
## Example: hub.open_modal(CareerGymModal.create(hub))

const COLUMNS: int = 4
const CARD_SIZE: Vector2 = Vector2(330.0, 150.0)

var warning: Label
var gym_buttons: Array[Button] = []
var teach_button: Button
var teaching_forecast: Label
var _time: float = 0.0


static func create(owner_hub: CareerHub) -> CareerGymModal:
	var modal: CareerGymModal = CareerGymModal.new()
	modal.setup(owner_hub, LocalText.message("NO-GI GYM DIRECTORY (%d ACADEMIES) · SWITCH TEAM BANNER") % CareerCatalog.GYMS.size(), 1440.0)
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	warning = CareerFifa.text("", 20, CareerStyle.ALERT, true)
	body.add_child(warning)
	body.add_child(CareerFifa.text(LocalText.message("YOU: OVR %d · %d HYPE  ·  LOYALTY: %d / 12 MO  ·  SWITCHES: %d (%d IN 24 MO)") % [hub.session.overall(), state.hype, state.months_at_current_gym, state.team_switches, CareerLoyalty.recent_switches(state)], 17, CareerStyle.MUTED, true))
	_build_teaching(state)
	var grid: GridContainer = GridContainer.new()
	grid.columns = COLUMNS
	grid.add_theme_constant_override("h_separation", 12)
	grid.add_theme_constant_override("v_separation", 12)
	body.add_child(grid)
	for gym: Dictionary in CareerCatalog.GYMS:
		grid.add_child(_card(gym))
	body.add_child(CareerFifa.pad_prompt(["✕ JOIN / TOGGLE TEACHING", "○ CLOSE"], 17))


func _build_teaching(state: CareerState) -> void:
	var terms: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.TEACHING)
	var details: String = LocalText.message("%s / 4 WEEKS · GYM FEE DISCOUNT PER WEEK TAUGHT · BLOCK 01 · %s") % [
		CareerStyle.money(CareerWeek.COACHING_MONTHLY), CareerTrainingTab.delta_text(terms, true),
	]
	body.add_child(CareerFifa.text(details, 19, CareerStyle.TEXT, true))
	teaching_forecast = CareerFifa.text("", 18, CareerStyle.MUTED, true)
	body.add_child(teaching_forecast)
	teach_button = CareerFifa.option("", CareerStyle.BLUE, 640.0)
	teach_button.pressed.connect(_toggle_teaching)
	body.add_child(teach_button)
	_refresh_teaching(state)


func _refresh_teaching(state: CareerState) -> void:
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state, true)
	var pay: String = CareerStyle.money(int(report.income.get(CareerWeek.COACHING_LINE, 0)))
	var fee: String = CareerStyle.money(int(report.expenses.get("GYM FEE", 0)))
	var forecast_text: String = "THIS MONTH · %s FROM CLASSES · %s GYM FEE" if state.teaching_at_gym else "IF YOU OPT IN THIS MONTH · %s FROM CLASSES · %s GYM FEE"
	teaching_forecast.text = LocalText.label(forecast_text) % [pay, fee]
	var reason: String = CareerLoyalty.teaching_change_reason(state, not state.teaching_at_gym)
	var action: String = "STOP TEACHING" if state.teaching_at_gym else "START TEACHING"
	if not state.teaching_at_gym and not state.slots[0].is_empty():
		action = "START TEACHING · REPLACE BLOCK 01"
	teach_button.text = LocalText.label(action if reason.is_empty() else reason)
	teach_button.disabled = not reason.is_empty()


func _toggle_teaching() -> void:
	var state: CareerState = hub.session.state
	if not CareerLoyalty.teach(state, not state.teaching_at_gym):
		return
	hub.session.save()
	_refresh_teaching(state)
	hub.refresh_all()
	teach_button.grab_focus()


func _card(gym: Dictionary) -> Button:
	var state: CareerState = hub.session.state
	var gym_id: String = str(gym["id"])
	var button: Button = CareerFifa.card(CARD_SIZE)
	var row: HBoxContainer = CareerStyle.hbox(12)
	row.position = Vector2(12.0, 10.0)
	row.size = CARD_SIZE - Vector2(24.0, 20.0)
	button.add_child(row)
	row.add_child(CareerStyle.gym_mark(gym_id, 84.0))
	var text: VBoxContainer = CareerStyle.vbox(2)
	var width: float = CARD_SIZE.x - 24.0 - 84.0 - 12.0
	text.add_child(CareerFifa.fine(str(gym["name"]), 19, CareerStyle.TEXT, width, true))
	text.add_child(CareerFifa.fine("%s · %s/mo" % [gym["city"], CareerStyle.money(int(gym["cost"]))], 13, CareerStyle.MUTED, width))
	text.add_child(CareerFifa.fine(LocalText.message("REQUIRES OVR %d · %d HYPE") % [CareerLoyalty.entry_overall(gym_id), CareerLoyalty.entry_hype(state, gym_id)], 13, CareerStyle.BLUE.lightened(0.35), width))
	var reason: String = CareerLoyalty.switch_block_reason(state, gym_id, hub.session.overall())
	if not reason.is_empty():
		text.add_child(CareerFifa.fine(reason, 14, CareerStyle.AMBER if reason != "CURRENT GYM" else CareerStyle.GREEN, width, true))
		button.modulate = Color(1.0, 1.0, 1.0, 0.85)  # locked: faded, still readable (4.5:1)
	row.add_child(text)
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(_on_focus.bind(gym_id))
	button.pressed.connect(_on_pick.bind(gym_id))
	gym_buttons.append(button)
	return button


func _on_focus(gym_id: String) -> void:
	var tags: bool = CareerLoyalty.would_trigger_creonte(hub.session.state, gym_id)
	warning.text = "⚠ WARNING: LEAVING NOW WILL TRIGGER THE \"CREONTE\" TAG" if tags else ""


func _process(delta: float) -> void:
	_time += delta
	if warning != null:
		warning.modulate.a = 0.55 + 0.45 * sin(_time * 8.0)


func _on_pick(gym_id: String) -> void:
	var reason: String = CareerLoyalty.switch_block_reason(hub.session.state, gym_id, hub.session.overall())
	if not reason.is_empty():
		return
	if CareerLoyalty.would_trigger_creonte(hub.session.state, gym_id):
		hub.open_modal(CareerCreonteModal.create(hub, gym_id, self))
		return
	join(gym_id)


func join(gym_id: String) -> void:
	CareerLoyalty.switch_gym(hub.session.state, gym_id, hub.session.overall())
	hub.session.save()
	close()
