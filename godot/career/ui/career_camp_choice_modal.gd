class_name CareerCampChoiceModal
extends CareerModal
## Asked once when the camp runs with a block that can be played (operator 17/12/2026:
## "ele escolhe se vamos simular ou jogar"): two options and nothing else.
## Example: hub.open_modal(CareerCampChoiceModal.create(hub))

var play_button: Button
var simulate_button: Button


static func create(owner_hub: CareerHub) -> CareerCampChoiceModal:
	var modal: CareerCampChoiceModal = CareerCampChoiceModal.new()
	modal.setup(owner_hub, LocalText.message("WEEKLY CAMP"), 760.0)
	return modal


func build() -> void:
	# One block at a time (operator 18/12/2026: "daí eu escolho se vou pro outro gym ou
	# simulo"): the block that would be played now, then the two answers.
	var state: CareerState = hub.session.state
	var slot: int = CampPlay.pending(state)
	var block: String = "%s · %s" % [LocalText.message(CareerState.SLOT_TITLES[slot]), LocalText.message(str(CareerCatalog.action(state.slots[slot])["name"]))]
	body.add_child(CareerFifa.text(LocalText.label(block), 20, CareerStyle.TEXT, true))
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", 16)
	body.add_child(row)
	play_button = CareerFifa.option(LocalText.label("Play this block"), CareerFifa.RED, 350.0)
	simulate_button = CareerFifa.option(LocalText.label("Simulate" if state.session_grades.is_empty() else "Simulate the rest"), CareerFifa.RED, 350.0)
	for button: Button in [play_button, simulate_button]:
		button.custom_minimum_size.y = 84.0
		row.add_child(button)
	play_button.pressed.connect(_play)
	simulate_button.pressed.connect(_simulate)
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ CANCEL"], 17))


func focus_default() -> void:
	play_button.grab_focus()


func _play() -> void:
	var career_hub: CareerHub = hub
	close()
	CampPlay.go(career_hub.session, career_hub)


func _simulate() -> void:
	var career_hub: CareerHub = hub
	close()
	career_hub.run_week()
