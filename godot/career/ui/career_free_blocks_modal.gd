class_name CareerFreeBlocksModal
extends CareerModal
## Confirmation alert when the player presses ADVANCE with unplanned weekly
## camp blocks: warns how many blocks are free and lets the player jump to
## TRAINING (✕) or advance anyway (□).
## Example: hub.open_modal(CareerFreeBlocksModal.create(hub))

var plan_button: Button
var advance_button: Button


static func create(owner_hub: CareerHub) -> CareerFreeBlocksModal:
	var modal: CareerFreeBlocksModal = CareerFreeBlocksModal.new()
	modal.setup(owner_hub, "⚠ FREE CAMP BLOCKS REMAINING", 820.0, CareerStyle.AMBER)
	return modal


static func free_count(state: CareerState) -> int:
	var count: int = 0
	for index: int in range(CareerState.SLOT_COUNT):
		if state.slots[index].is_empty() and not CareerWeek.reserved(state, index):
			count += 1
	return count


const ONE_FREE: String = "You still have 1 free weekly camp block. Advancing now leaves it unused (no skill points, money, or recovery earned)."
const MANY_FREE: String = "You still have %d free weekly camp blocks. Advancing now leaves them unused (no skill points, money, or recovery earned)."


func build() -> void:
	var count: int = free_count(hub.session.state)
	body.add_child(
		CareerFifa.wrap(
			LocalText.message(ONE_FREE if count == 1 else MANY_FREE).replace("%d", str(count)),
			21,
			CareerStyle.TEXT,
			760.0
		)
	)
	var row: HBoxContainer = CareerStyle.hbox(16)
	plan_button = CareerFifa.option("✕  PLAN TRAINING CAMP", CareerFifa.CYAN, 380.0)
	plan_button.pressed.connect(_plan)
	row.add_child(plan_button)
	advance_button = CareerFifa.option("□  ADVANCE WEEK ANYWAY", CareerStyle.AMBER, 380.0)
	advance_button.pressed.connect(_advance_anyway)
	row.add_child(advance_button)
	body.add_child(row)
	body.add_child(CareerFifa.pad_prompt(["✕ PLAN TRAINING", "□ ADVANCE ANYWAY", "○ CANCEL"], 17))


func secondary() -> void:
	_advance_anyway()


func _plan() -> void:
	close()
	hub.switch_tab(1)


func _advance_anyway() -> void:
	close()
	hub.advance_or_fight(true)
