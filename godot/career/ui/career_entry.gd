class_name CareerEntry
extends Control
## CAREER MODE entry (spec "UX e fluxo" §1):
##   NEW CAREER -> [CREATE A FIGHTER] -> [FIGHTER BUILD] -> [ORIGIN GYM SELECT] -> [CAREER HUB]
##   CONTINUE ----------------------------------------------> [CAREER HUB]
## Create a Fighter opens first when no fighter is saved (the career fighter
## is the CafProfile). The origin gym is the neighborhood academy (spec v1.5
## §5): the screen explains the verbal bond and the Creonte rule before the
## first week. Career UI v2 look: the empty academy behind the menu and the
## class lining up behind the origin gym (photos career-entry-gym and
## origin-gym-lineup), square cyan-focus options.
## Example: get_tree().root.add_child(CareerEntry.new())

signal back_requested

var menu_buttons: Array[Button] = []
var origin_page: Control
var menu_page: Control
var create_a_fighter: CreateAFighter
var draft: CafProfile
var start_button: Button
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
	CareerFifa.backdrop(page, photo, focal, Color(0.02, 0.03, 0.06, 0.92), 90.0)
	return page


func _build_menu() -> void:
	menu_page = _page("career-entry-gym.jpg", Vector2(0.5, 0.6))
	var column: VBoxContainer = CareerStyle.vbox(16)
	column.position = Vector2(140.0, 280.0)
	menu_page.add_child(column)
	column.add_child(CareerFifa.title("CAREER MODE", 96, Color.WHITE, 800))
	column.add_child(CareerFifa.section("OPEN MAT 26 · BLACK BELT CAREER", CareerFifa.CYAN, 560.0))
	_menu_column = column
	var has_save: bool = CareerState.has_save(save_path)
	if has_save:
		_menu_button("✕  CONTINUE", _continue)
	_menu_button("✕  NEW CAREER" + ("  (OVERWRITES SAVE)" if has_save else ""), _new_career)
	_menu_button("○  BACK", _back)
	column.add_child(CareerFifa.wrap("Your Create A Fighter black belt, $600 in the bank, three blocks a week. IBJJF Opens and Grand Slams, and invite-only UFC BJJ Fight Nights. Every choice shows its cost before you confirm.", 20, CareerFifa.MUTED_LIGHT, 560.0))
	column.add_child(CareerFifa.pad_prompt(["✕ SELECT", "○ BACK TO MAIN MENU"], 17))


func _menu_button(text: String, action: Callable) -> void:
	var button: Button = CareerFifa.option(text, CareerFifa.CYAN, 560.0)
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.pressed.connect(action)
	_menu_column.add_child(button)
	menu_buttons.append(button)


func _build_origin() -> void:
	origin_page = _page("origin-gym-lineup.jpg", Vector2(0.5, 0.5))
	var column: VBoxContainer = CareerStyle.vbox(18)
	column.position = Vector2(140.0, 180.0)
	origin_page.add_child(column)
	column.add_child(CareerFifa.title("ORIGIN GYM SELECT", 72, Color.WHITE, 800))
	var row: HBoxContainer = CareerStyle.hbox(26)
	var gym: Dictionary = CareerCatalog.gym(CareerCatalog.ORIGIN_GYM)
	row.add_child(CareerBadge.crest(str(gym["id"]), str(gym["abbr"]), gym["color"], 160.0))
	var text: VBoxContainer = CareerStyle.vbox(6)
	text.add_child(CareerFifa.text(str(gym["name"]).to_upper(), 40, CareerStyle.TEXT, true))
	text.add_child(CareerFifa.text("%s · %s/mo · %s" % [gym["city"], CareerStyle.money(int(gym["cost"])), gym["bonus_text"]], 20, CareerStyle.MUTED, true))
	row.add_child(text)
	column.add_child(row)
	for line: String in [
		"The academy that made you a black belt. Teaching classes here waives the fee but locks one weekly block.",
		"Verbal bond: leaving after 6+ months for a bigger team is natural. Leaving before 12 months, or twice in 24 months, tags you CREONTE.",
		"IBJJF ranking points are yours: they follow you through every team switch.",
	]:
		column.add_child(CareerFifa.wrap("•  " + line, 20, CareerStyle.TEXT, 1100.0))
	start_button = CareerFifa.option("✕  START CAREER", CareerFifa.CYAN, 420.0)
	start_button.pressed.connect(start_career)
	column.add_child(start_button)
	column.add_child(CareerFifa.pad_prompt(["✕ START CAREER", "○ BACK"], 17))


func show_menu() -> void:
	menu_page.visible = true
	origin_page.visible = false
	menu_buttons[0].grab_focus()


func show_origin() -> void:
	menu_page.visible = false
	origin_page.visible = true
	start_button.grab_focus()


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
	## Work on the in-memory profile until START CAREER confirms it.
	draft.career_build = true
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
	var session: CareerSession = CareerSession.start_new(draft)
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
