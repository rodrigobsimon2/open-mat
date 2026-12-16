class_name CareerGymModal
extends CareerModal
## THE ACADEMY: the athlete's gym, its fee and the classes. The gym is the one
## picked at the start of the career and the fee is the same for every gym
## (operator 16/12/2026: "não me deixe trocar de academia", "valor das
## mensalidades é sempre o mesmo"). Teaching is a switch of the week: it takes no
## camp block, costs a little energy and pays at month end.
## Example: hub.open_modal(CareerGymModal.create(hub))

const MARK_PX: float = 96.0

var teach_button: Button
var teaching_forecast: Label


static func create(owner_hub: CareerHub) -> CareerGymModal:
	var modal: CareerGymModal = CareerGymModal.new()
	modal.setup(owner_hub, "ACADEMY", 860.0)
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	var row: HBoxContainer = CareerStyle.hbox(18)
	row.add_child(CareerStyle.gym_mark(state.active_gym_id, MARK_PX))
	var text: VBoxContainer = CareerStyle.vbox(4)
	text.add_child(CareerFifa.title(str(state.gym()["name"]), 34, UiTokens.INK))
	text.add_child(CareerFifa.text(LocalText.label("%s / MONTH") % CareerStyle.money(CareerCatalog.GYM_FEE), 19, CareerStyle.MUTED, true))
	row.add_child(text)
	body.add_child(row)
	var terms: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.TEACHING)
	var details: String = LocalText.message("CLASSES TAKE NO CAMP BLOCK · EVERY WEEK: %s") % CareerTrainingTab.delta_text(terms, true)
	body.add_child(CareerFifa.text(details, 19, CareerStyle.TEXT, true))
	teaching_forecast = CareerFifa.text("", 18, CareerStyle.MUTED, true)
	body.add_child(teaching_forecast)
	teach_button = CareerFifa.option("", CareerStyle.BLUE, 640.0)
	teach_button.pressed.connect(_toggle_teaching)
	body.add_child(teach_button)
	_refresh_teaching(state)
	body.add_child(CareerFifa.pad_prompt(["✕ TOGGLE TEACHING", "○ CLOSE"], 17))


func _refresh_teaching(state: CareerState) -> void:
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state, true)
	var pay: String = CareerStyle.money(int(report.income.get(CareerWeek.COACHING_LINE, 0)))
	var forecast_text: String = "THIS MONTH · %s FROM CLASSES" if state.teaching_at_gym else "IF YOU OPT IN THIS MONTH · %s FROM CLASSES"
	teaching_forecast.text = LocalText.label(forecast_text) % pay
	var reason: String = CareerTeaching.change_reason(state, not state.teaching_at_gym)
	var action: String = "STOP TEACHING" if state.teaching_at_gym else "START TEACHING"
	teach_button.text = LocalText.label(action if reason.is_empty() else reason)
	teach_button.disabled = not reason.is_empty()


func _toggle_teaching() -> void:
	var state: CareerState = hub.session.state
	if not CareerTeaching.teach(state, not state.teaching_at_gym):
		return
	hub.session.save()
	_refresh_teaching(state)
	hub.refresh_all()
	teach_button.grab_focus()
