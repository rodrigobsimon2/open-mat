class_name CareerEntry
extends Control
## CAREER MODE entry (spec "UX e fluxo" §1):
##   NEW CAREER -> [CREATE A FIGHTER] -> [ORIGIN GYM SELECT] -> [CAREER HUB]
##   CONTINUE ----------------------------------------------> [CAREER HUB]
## Create a Fighter opens first when no fighter is saved (the career fighter
## is the CafProfile). The origin gym is the neighborhood academy (spec v1.5
## §5): the screen explains the verbal bond and the Creonte rule before the
## first week.
## Example: get_tree().root.add_child(CareerEntry.new())

signal back_requested

var menu_buttons: Array[Button] = []
var origin_page: Control
var menu_page: Control
var create_a_fighter: CreateAFighter
var start_button: Button
var save_path: String = CareerState.SAVE_PATH


func _ready() -> void:
	CareerHub.ensure_pad_actions()
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var back: ColorRect = ColorRect.new()
	back.color = CareerStyle.CANVAS
	back.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(back)
	_build_menu()
	_build_origin()
	show_menu()


func _build_menu() -> void:
	menu_page = CareerStyle.vbox(16)
	menu_page.position = Vector2(140.0, 300.0)
	add_child(menu_page)
	menu_page.add_child(CareerStyle.header("OPEN MAT 26 · CAREER MODE", CareerStyle.FOCUS, 560.0))
	var has_save: bool = CareerState.has_save(save_path)
	if has_save:
		_menu_button("CONTINUE", _continue)
	_menu_button("NEW CAREER" + ("  (OVERWRITES SAVE)" if has_save else ""), _new_career)
	_menu_button("BACK", _back)
	menu_page.add_child(CareerStyle.wrap("Free Agent black belt, $600 in the bank, three blocks a week. IBJJF Opens and Grand Slams, UFC BJJ Opens, ADCC and invite-only cards. Every choice shows its cost before you confirm.", 20, CareerStyle.MUTED, 560.0))


func _menu_button(text: String, action: Callable) -> void:
	var button: Button = Button.new()
	button.text = text
	button.custom_minimum_size = Vector2(560.0, 56.0)
	PauseMenu._style_button(button)
	button.pressed.connect(action)
	menu_page.add_child(button)
	menu_buttons.append(button)


func _build_origin() -> void:
	origin_page = CareerStyle.vbox(18)
	origin_page.position = Vector2(140.0, 180.0)
	add_child(origin_page)
	origin_page.add_child(CareerStyle.header("ORIGIN GYM SELECT", CareerStyle.BLUE, 1100.0))
	var row: HBoxContainer = CareerStyle.hbox(26)
	var gym: Dictionary = CareerCatalog.gym(CareerCatalog.ORIGIN_GYM)
	row.add_child(CareerBadge.crest(str(gym["id"]), str(gym["abbr"]), gym["color"], 160.0))
	var text: VBoxContainer = CareerStyle.vbox(6)
	text.add_child(CareerStyle.label(str(gym["name"]).to_upper(), 40, CareerStyle.TEXT, true))
	text.add_child(CareerStyle.label("%s · %s/mo · %s" % [gym["city"], CareerStyle.money(int(gym["cost"])), gym["bonus_text"]], 20, CareerStyle.MUTED, true))
	row.add_child(text)
	origin_page.add_child(row)
	for line: String in [
		"The academy that made you a black belt. Teaching classes here waives the fee but locks one weekly block.",
		"Verbal bond: leaving after 6+ months for a bigger team is natural. Leaving before 12 months, or twice in 24 months, tags you CREONTE.",
		"IBJJF ranking points are yours: they follow you through every team switch.",
	]:
		origin_page.add_child(CareerStyle.wrap("•  " + line, 20, CareerStyle.TEXT, 1100.0))
	start_button = CareerStyle.action_button("✕  START CAREER", CareerStyle.FOCUS, 420.0)
	start_button.pressed.connect(start_career)
	origin_page.add_child(start_button)
	origin_page.add_child(CareerStyle.label("○ BACK", 18, CareerStyle.MUTED, true))


func show_menu() -> void:
	menu_page.visible = true
	origin_page.visible = false
	menu_buttons[0].grab_focus()


func show_origin() -> void:
	menu_page.visible = false
	origin_page.visible = true
	start_button.grab_focus()


func _continue() -> void:
	var session: CareerSession = CareerSession.continue_saved(save_path)
	if session != null:
		_open_hub(session)


func _new_career() -> void:
	if CafProfile.load_saved() != null:
		show_origin()
		return
	menu_page.visible = false
	create_a_fighter = CreateAFighter.new()
	create_a_fighter.closed.connect(_on_fighter_created)
	add_child(create_a_fighter)


func _on_fighter_created(saved: bool) -> void:
	create_a_fighter = null
	if saved or CafProfile.load_saved() != null:
		show_origin()
	else:
		show_menu()


func start_career() -> CareerHub:
	var profile: CafProfile = CafProfile.load_saved()
	var session: CareerSession = CareerSession.start_new(profile)
	session.save_path = save_path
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
		show_menu()
	else:
		_back()
