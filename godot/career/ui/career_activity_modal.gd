class_name CareerActivityModal
extends CareerModal
## Choose a camp block with the pad. Opening or cancelling preserves the plan.

## The rules of the week in one paragraph (CareerCondition).
const WEEK_RULES: String = "Two training blocks in a row cost +%d fatigue. Every %d energy left unspent eases 1 fatigue at the end of the week, and above %d fatigue the next week starts with less energy."

## The option that plays the planned session instead of leaving it to the simulation.
const PLAY: String = "play"
const PLAY_OFFER: String = "Play this session and choose there: up to +%d%% training"
## The second step of an activity that can be played: where its PLAY option goes, and
## the option that leaves a session with nothing to choose (sparring) to the simulation.
const PLAY_PLACE: Dictionary = {"weights": "Go to the gym", "drill": "Go to the academy", "sparring": "Go to the academy"}
const SIMULATE: String = "simulate"
const PLAY_DETAIL: String = "Played: this block is worth %d%%. Play it again"

var slot: int
var options: Dictionary[String, Button] = {}
## The activity whose drill or exercises are being chosen ("" = choosing the activity).
var choosing: String = ""
var picked: PackedStringArray = []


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
	if CareerTraining.playable(session.state.slots[slot]) and not CareerWeek.camp_done(session.state):
		# Operator 16/12/2026: playing the session is a treat, never an obligation.
		_add_option(grid, PLAY, "Train now", LocalText.message(PLAY_DETAIL) % roundi(CareerTraining.block_worth(session.state, slot) * 100.0) if CareerTraining.played(session.state, slot) else LocalText.message(PLAY_OFFER) % roundi(CareerTraining.PLAYED_BONUS * 100.0), true)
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


func _select(id: String) -> void:
	if id == PLAY:
		_play()
	elif id == SIMULATE:
		_assign(choosing)
	elif not choosing.is_empty():
		_pick(id)
	elif PLAY_PLACE.has(id):
		_ask(id)
	else:
		_assign(id)


func _play() -> void:
	## Operator 17/12/2026 ("está simulando direto eu não encontro nada para acessar gym
	## de fato"): the session is played now. Chosen in the second step, the block is
	## planned first, and what it trains is chosen there, in the gym.
	var session: CareerSession = hub.session
	if not choosing.is_empty() and not str(session.state.slots[slot]).begins_with(choosing):
		if not CareerWeek.assign(session.state, slot, choosing):
			return
		session.save()
	var career_hub: CareerHub = hub
	close()
	if str(session.state.slots[slot]).begins_with("weights"):
		GymSession.start(career_hub, slot)
	else:
		DojoSession.start(career_hub, slot)


func _assign(block: String) -> void:
	var session: CareerSession = hub.session
	if not CareerWeek.assign(session.state, slot, block):
		return
	session.save()
	close()


func _ask(activity: String) -> void:
	## Second step (operator 16/12/2026): the drill of a technical session, or the three
	## exercises of a strength one.
	choosing = activity
	picked = CareerTraining.chosen(hub.session.state.slots[slot]) if hub.session.state.slots[slot].begins_with(activity) else PackedStringArray()
	for child: Node in body.get_children():
		body.remove_child(child)
		child.queue_free()
	options.clear()
	var count: int = CareerTraining.picks(activity)
	var heading: String = LocalText.message("PLAY IT OR SIMULATE IT") if count == 0 else LocalText.message("CHOOSE THE DRILL") if count == 1 else LocalText.message("CHOOSE %d EXERCISES") % count
	body.add_child(CareerFifa.title(heading, 24, UiTokens.INK))
	var grid: GridContainer = GridContainer.new()
	grid.columns = 2
	body.add_child(grid)
	if not CareerWeek.camp_done(hub.session.state):
		_add_option(grid, PLAY, PLAY_PLACE[activity], LocalText.message(PLAY_OFFER) % roundi(CareerTraining.PLAYED_BONUS * 100.0), true)
	if count == 0:
		_add_option(grid, SIMULATE, "Simulate", "The week runs this block for you", true)
	var table: Dictionary = CareerTraining.options(activity)
	for id: String in table:
		_add_option(grid, id, _choice_title(id), _trains(CareerTraining.targets(CareerTraining.block_id(activity, [id]))), true)
	body.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ CANCEL"], 17))
	(options.values()[0] as Button).grab_focus()


func _choice_title(id: String) -> String:
	var name: String = LocalText.label(str(CareerTraining.options(choosing)[id][0]))
	return name + " · " + LocalText.label("CHOSEN") if id in picked else name


static func _trains(keys: PackedStringArray) -> String:
	## "TRAINS GROUND GRAPPLE BOTTOM OFFENSE, GROUND GRAPPLE BOTTOM DEFENSE"
	var names: PackedStringArray = []
	for key: String in keys:
		names.append(CareerTraining.rating_name(key))
	return LocalText.message("TRAINS %s") % ", ".join(names)


func _pick(id: String) -> void:
	## A drill is chosen at once; an exercise toggles until the session has its three.
	if id in picked:
		picked.remove_at(picked.find(id))
	else:
		picked.append(id)
	if picked.size() >= CareerTraining.picks(choosing):
		_assign(CareerTraining.block_id(choosing, picked))
		return
	var detail: String = options[id].text.get_slice("\n", 1)
	options[id].text = _choice_title(id) + "\n" + detail
