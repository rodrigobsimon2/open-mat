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
## Teaching at the current gym (moved here from the old GYM & SKILLS tab, career
## UI v2): fee waived, block 01 locked to the classes.
var teach_button: Button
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
	teach_button = CareerFifa.option(_teach_text(state), CareerStyle.BLUE, 640.0)
	teach_button.pressed.connect(_toggle_teaching)
	body.add_child(teach_button)
	var grid: GridContainer = GridContainer.new()
	grid.columns = COLUMNS
	grid.add_theme_constant_override("h_separation", 12)
	grid.add_theme_constant_override("v_separation", 12)
	body.add_child(grid)
	for gym: Dictionary in CareerCatalog.GYMS:
		grid.add_child(_card(gym))
	body.add_child(CareerFifa.pad_prompt(["✕ JOIN / TOGGLE TEACHING", "○ CLOSE"], 17))


static func _teach_text(state: CareerState) -> String:
	return LocalText.message("TEACH CLASSES AT %s: %s  (FEE WAIVED · BLOCK 01 LOCKED)") % [
		str(state.gym()["name"]).to_upper(), "ON" if state.teaching_at_gym else "OFF"
	]


func _toggle_teaching() -> void:
	CareerLoyalty.teach(hub.session.state, not hub.session.state.teaching_at_gym)
	hub.session.save()
	teach_button.text = _teach_text(hub.session.state)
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
	text.add_child(CareerFifa.fine(str(gym["name"]).to_upper(), 19, CareerStyle.TEXT, width, true))
	text.add_child(CareerFifa.fine("%s · %s/mo" % [gym["city"], CareerStyle.money(int(gym["cost"]))], 13, CareerStyle.MUTED, width))
	text.add_child(CareerFifa.fine(LocalText.message("REQUIRES OVR %d · %d HYPE") % [CareerLoyalty.entry_overall(gym_id), CareerLoyalty.entry_hype(state, gym_id)], 13, CareerStyle.BLUE.lightened(0.35), width))
	var reason: String = CareerLoyalty.switch_block_reason(state, gym_id, hub.session.overall())
	if not reason.is_empty():
		text.add_child(CareerFifa.fine(reason, 14, CareerStyle.AMBER if reason != "CURRENT GYM" else CareerStyle.GREEN, width, true))
		button.modulate = Color(1, 1, 1, 0.75)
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
