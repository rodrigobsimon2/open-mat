class_name CareerEntry
extends Control
## CAREER MODE entry (spec "UX e fluxo" §1):
##   NEW CAREER -> [CREATE A FIGHTER] -> [FIGHTER BUILD] -> [ORIGIN GYM SELECT] -> [CAREER HUB]
##   CONTINUE ----------------------------------------------> [CAREER HUB]
## Create a Fighter opens first when no fighter is saved (the career fighter
## is the CafProfile). The origin gym is any team of the catalog, picked on
## a grid of its cards (01/12/2026; before, a fixed neighbourhood academy);
## the screen explains the switch requirements, the verbal bond and the
## Creonte rule (spec v1.5 §5) before the first week. Career UI v2 look: the empty academy behind the menu and the
## class lining up behind the origin gym (photos career-entry-gym and
## origin-gym-lineup), square cyan-focus options.
## Example: get_tree().root.add_child(CareerEntry.new())

signal back_requested

const ORIGIN_COLUMNS: int = 4
const ORIGIN_CARD: Vector2 = Vector2(340.0, 112.0)

var menu_buttons: Array[Button] = []
var origin_page: Control
var menu_page: Control
var create_a_fighter: CreateAFighter
var draft: CafProfile
var start_button: Button
## Origin gym picked on ORIGIN GYM SELECT (id -> card in origin_buttons).
var origin_gym_id: String = CareerCatalog.ORIGIN_GYM
var origin_buttons: Dictionary = {}
var _menu_column: VBoxContainer
var profile_path: String = CafProfile.SAVE_PATH
var save_path: String = CareerState.SAVE_PATH


func _ready() -> void:
	CareerHub.ensure_pad_actions()
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	_build_menu()
	_build_origin()
	show_menu()


func _page(photo: String, focal: Vector2) -> Control:
	## A full-screen page: the photo under a wash darker on the left.
	var page: Control = Control.new()
	page.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	page.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(page)
	CareerFifa.backdrop(page, photo, focal, Color(UiTokens.PAPER, 0.92), 90.0)
	return page


func _build_menu() -> void:
	## Same grammar as the main menu (UiKit): display head, one lead line,
	## typographic rows with hairlines, the DualSense prompts at the foot.
	menu_page = _page("career-entry-gym.jpg", Vector2(0.5, 0.6))
	var column: VBoxContainer = CareerStyle.vbox(int(UiTokens.SPACE_LG))
	column.position = Vector2(UiTokens.SAFE_X * 2.0, 300.0)
	menu_page.add_child(column)
	column.add_child(UiKit.screen_title(LocalText.label("CAREER MODE"), UiTokens.HERO))
	column.add_child(UiTokens.text(LocalText.label("OPEN MAT 26 · BLACK BELT CAREER"), UiTokens.LEAD, UiTokens.INK_2, 600))
	var has_save: bool = CareerState.has_save(save_path)
	var captions: PackedStringArray = []
	var actions: Array[Callable] = []
	if has_save:
		captions.append(LocalText.label("CONTINUE"))
		actions.append(_continue)
	captions.append(LocalText.label("NEW CAREER (OVERWRITES SAVE)" if has_save else "NEW CAREER"))
	actions.append(_new_career)
	captions.append(LocalText.label("BACK"))
	actions.append(_back)
	_menu_column = UiKit.menu_list(captions, 560.0)
	column.add_child(_menu_column)
	for index: int in range(captions.size()):
		var button: Button = UiKit.buttons_of(_menu_column)[index]
		button.pressed.connect(actions[index])
		menu_buttons.append(button)
	column.add_child(UiTokens.wrapped(LocalText.message("Your black belt, $600 in the bank, five blocks a week. IBJJF Opens and Grand Slams, and invite-only UFC BJJ Fight Nights. Every choice shows its cost before you confirm."), UiTokens.BODY, UiTokens.INK_2, 560.0))
	column.add_child(UiKit.prompt_bar([["✕", "Select"], ["○", "Back to main menu"]]))


func _build_origin() -> void:
	## The 12 teams of the catalog (operator 01/12/2026: "ao invés de começar
	## numa academia de bairro já deixe a gente escolher uma academia mesmo").
	## ✕ on a card picks it and moves to START CAREER; no entry requirement
	## here, those apply to switching later (CareerLoyalty).
	origin_page = _page("origin-gym-lineup.jpg", Vector2(0.5, 0.5))
	var column: VBoxContainer = CareerStyle.vbox(14)
	column.position = Vector2(140.0, 110.0)
	origin_page.add_child(column)
	column.add_child(CareerFifa.title("ORIGIN GYM SELECT", 72, UiTokens.INK, 800))
	column.add_child(CareerFifa.text("The academy that made you a black belt. No training bonus: teams differ by fee, prestige and who trains there.", 20, CareerStyle.MUTED, false))
	var grid: GridContainer = GridContainer.new()
	grid.columns = ORIGIN_COLUMNS
	grid.add_theme_constant_override("h_separation", 12)
	grid.add_theme_constant_override("v_separation", 12)
	column.add_child(grid)
	for gym: Dictionary in CareerCatalog.GYMS:
		grid.add_child(_origin_card(gym))
	for line: String in [
		"Switching teams later needs overall and hype: each team lists its demand in the gym directory.",
		"Verbal bond: leaving after 6+ months for a bigger team is natural. Leaving before 12 months, or twice in 24 months, tags you CREONTE.",
		"Teaching classes waives the fee but locks one weekly block. IBJJF ranking points follow you through every team switch.",
	]:
		column.add_child(CareerFifa.wrap("•  " + LocalText.message(line), 18, CareerStyle.TEXT, 1400.0))
	start_button = CareerFifa.option("", CareerFifa.CYAN, 640.0)
	start_button.pressed.connect(start_career)
	column.add_child(start_button)
	column.add_child(CareerFifa.pad_prompt(["✕ PICK TEAM · CONFIRM", "○ BACK"], 17))
	select_origin(origin_gym_id)


func _origin_card(gym: Dictionary) -> Button:
	var gym_id: String = str(gym["id"])
	var button: Button = CareerFifa.card(ORIGIN_CARD)
	var row: HBoxContainer = CareerStyle.hbox(12)
	row.position = Vector2(12.0, 10.0)
	row.size = ORIGIN_CARD - Vector2(24.0, 20.0)
	button.add_child(row)
	row.add_child(CareerStyle.gym_mark(gym_id, 80.0))
	var text: VBoxContainer = CareerStyle.vbox(2)
	var width: float = ORIGIN_CARD.x - 24.0 - 80.0 - 12.0
	text.add_child(CareerFifa.fine(str(gym["name"]), 19, CareerStyle.TEXT, width, true))
	text.add_child(CareerFifa.fine("%s · %s/mo" % [gym["city"], CareerStyle.money(int(gym["cost"]))], 13, CareerStyle.MUTED, width))
	var picked: Label = CareerFifa.fine("✓ ORIGIN GYM", 14, CareerStyle.GREEN, width, true)
	picked.name = "Picked"
	text.add_child(picked)
	row.add_child(text)
	CareerStyle.ignore_mouse(button)
	button.pressed.connect(_on_origin_pressed.bind(gym_id))
	origin_buttons[gym_id] = button
	return button


func _on_origin_pressed(gym_id: String) -> void:
	select_origin(gym_id)
	start_button.grab_focus()


func select_origin(gym_id: String) -> void:
	if CareerCatalog.gym(gym_id).is_empty():
		return
	origin_gym_id = gym_id
	for id: String in origin_buttons:
		(origin_buttons[id] as Button).find_child("Picked", true, false).visible = id == gym_id
	start_button.text = LocalText.message("✕  Start career at %s") % str(CareerCatalog.gym(gym_id)["name"])


func show_menu() -> void:
	menu_page.visible = true
	origin_page.visible = false
	menu_buttons[0].grab_focus()


func show_origin() -> void:
	menu_page.visible = false
	origin_page.visible = true
	(origin_buttons[origin_gym_id] as Button).grab_focus()


func _continue() -> void:
	var session: CareerSession = CareerSession.continue_saved(save_path, profile_path)
	if session != null:
		_open_hub(session)


func _new_career() -> void:
	draft = CafProfile.load_saved(profile_path)
	if draft != null:
		_show_build()
		return
	menu_page.visible = false
	create_a_fighter = CreateAFighter.new()
	create_a_fighter.profile_path = profile_path
	create_a_fighter.closed.connect(_on_fighter_created)
	add_child(create_a_fighter)


func _on_fighter_created(saved: bool) -> void:
	create_a_fighter = null
	if saved:
		draft = CafProfile.load_saved(profile_path)
		_show_build()
	else:
		show_menu()


func _show_build() -> void:
	## Work on the in-memory profile until START CAREER confirms it. A new
	## career starts from the build alone: no points, purchases or record from
	## an earlier career (operator 30/11/2026).
	draft.career_build = true
	draft.reset_progression()
	menu_page.hide()
	origin_page.hide()
	create_a_fighter = CreateAFighter.new()
	create_a_fighter.profile_path = profile_path
	create_a_fighter.profile = draft
	create_a_fighter.build_setup = true
	create_a_fighter.closed.connect(_on_build_closed)
	add_child(create_a_fighter)


func _on_build_closed(accepted: bool) -> void:
	create_a_fighter = null
	if accepted:
		show_origin()
	else:
		draft = null
		show_menu()


func start_career() -> CareerHub:
	var session: CareerSession = CareerSession.start_new(draft, origin_gym_id)
	session.save_path = save_path
	session.profile_path = profile_path
	session.save()
	return _open_hub(session)


func _open_hub(session: CareerSession) -> CareerHub:
	var hub: CareerHub = CareerHub.create(session)
	var tree: SceneTree = get_tree()
	if tree != null:
		var previous: Node = tree.current_scene
		tree.root.add_child(hub)
		tree.current_scene = hub
		if previous != null and previous != self and previous.is_ancestor_of(self):
			previous.queue_free()  # the title screen that opened the career
	queue_free()
	return hub


func _back() -> void:
	back_requested.emit()


func _unhandled_input(event: InputEvent) -> void:
	if create_a_fighter != null or not event.is_action_pressed(&"ui_cancel"):
		return
	get_viewport().set_input_as_handled()
	if origin_page.visible:
		_show_build()
	else:
		_back()
