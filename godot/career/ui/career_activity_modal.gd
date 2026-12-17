class_name CareerActivityModal
extends CareerModal
## Choose a camp block with the pad. Opening or cancelling preserves the plan.

## The rules of the week in one paragraph (CareerCondition).
const WEEK_RULES: String = "Two training blocks in a row cost +%d fatigue. Every %d energy left unspent eases 1 fatigue at the end of the week, and above %d fatigue the next week starts with less energy."

var slot: int
var options: Dictionary[String, Button] = {}

static func create(owner_hub: CareerHub, block: int) -> CareerActivityModal:
	var modal: CareerActivityModal = CareerActivityModal.new()
	modal.slot = block
	modal.setup(owner_hub, LocalText.message("WEEKLY CAMP") + " · " + LocalText.message(CareerState.SLOT_TITLES[block]), 1420.0)
	return modal


func build() -> void:
	var session: CareerSession = hub.session
	body.add_child(
		CareerFifa.title(
			(
				LocalText.message("%d FOLLOWERS   ·   %d OVR   ·   %d WINS")
				% [session.state.followers, session.overall(), session.career_wins()]
			),
			24,
			UiTokens.INK
		)
	)
	var grid: GridContainer = GridContainer.new()
	grid.columns = 2
	body.add_child(grid)
	for entry: Dictionary in CareerCatalog.ACTIONS:
		var reason: String = CareerWeek.block_reason(session.state, slot, entry)
		var delta: CareerWeek.Delta = CareerCondition.block_delta(session.state, slot, entry)
		var detail: String = "%s, %s" % [CareerTrainingTab.delta_text(delta), LocalText.message("%s FATIGUE") % CareerStyle.signed(delta.fatigue)]
		var purpose: String = CareerCondition.purpose_text(entry["id"])
		if not purpose.is_empty():
			detail += "\n" + purpose
		_add_option(
			grid,
			entry["id"],
			entry["name"],
			detail if reason.is_empty() else CareerWeek.reason_text(reason),
			reason.is_empty()
		)
	_add_option(grid, "", "Free Block", "Leave this block open", true)
	body.add_child(CareerFifa.wrap(LocalText.message(WEEK_RULES) % [CareerCondition.STREAK_FATIGUE, CareerCondition.ENERGY_PER_POINT, CareerCondition.TIRED_FATIGUE], 18, UiTokens.INK_2, 1360.0))
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ CANCEL"], 17))


func _add_option(
	grid: GridContainer, id: String, title: String, detail: String, available: bool
) -> void:
	## Name and detail are sentence-cased one by one (LocalText.label).
	var button: Button = CareerFifa.option(LocalText.label(title) + "\n" + LocalText.label(detail), CareerFifa.RED, 678.0)
	button.custom_minimum_size.y = 96.0
	button.disabled = not available
	grid.add_child(button)
	options[id] = button
	button.pressed.connect(_select.bind(id))


func focus_default() -> void:
	var current: String = hub.session.state.slots[slot]
	var button: Button = options.get(current.get_slice(CareerTraining.CHOICE_MARK, 0), options[""])
	if current.is_empty() or button.disabled:
		for choice: Button in options.values():
			if not choice.disabled:
				button = choice
				break
	button.grab_focus()


func _select(block: String) -> void:
	## One step (operator 17/12/2026: "muitas escolhas... sistema bancário"): the block
	## is planned; playing or simulating is asked when the camp runs (CampPlay), and the
	## drill or the exercises are chosen in the room.
	var session: CareerSession = hub.session
	if not CareerWeek.assign(session.state, slot, block):
		return
	session.save()
	close()
