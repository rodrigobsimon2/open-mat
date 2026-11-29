class_name CareerActionModal
extends CareerModal
## "ASSIGN WEEKLY ACTION BLOCK" (spec "composicao" §3.1): four categories
## (TRAIN, SIDE HUSTLE, MEDIA, RECOVERY) switched with L1 / R1, the actions of
## the category as cards, and a live preview strip. Focusing a card projects
## its change on the header bars (ghost segments) before ✕ confirms.
## Example: hub.open_modal(CareerActionModal.create(hub, 2))

const WIDTH: float = 900.0

var slot: int = 0
var category: int = 0
var category_labels: Array[Label] = []
var action_buttons: Array[Button] = []
var preview_label: Label
var reason_label: Label
var _list: VBoxContainer


static func create(owner_hub: CareerHub, slot_index: int) -> CareerActionModal:
	var modal: CareerActionModal = CareerActionModal.new()
	modal.slot = slot_index
	modal.setup(owner_hub, "ASSIGN WEEKLY ACTION BLOCK · %s" % CareerState.SLOT_TITLES[slot_index], WIDTH)
	return modal


func build() -> void:
	var tabs: HBoxContainer = CareerStyle.hbox(8)
	tabs.add_child(CareerStyle.label("L1", 16, CareerStyle.MUTED, true))
	for name: String in CareerCatalog.CATEGORIES:
		var caption: Label = BroadcastStyle.label(name, 20, CareerStyle.MUTED, true)
		caption.custom_minimum_size = Vector2(190.0, 36.0)
		tabs.add_child(caption)
		category_labels.append(caption)
	tabs.add_child(CareerStyle.label("R1", 16, CareerStyle.MUTED, true))
	body.add_child(tabs)
	var strip: PanelContainer = CareerStyle.panel(Vector2(WIDTH - 36.0, 0.0), Color(0.05, 0.06, 0.08, 0.95))
	var strip_row: VBoxContainer = CareerStyle.vbox(2)
	strip.add_child(strip_row)
	strip_row.add_child(CareerStyle.label("FOCUS AN ACTION TO PREVIEW ITS IMPACT:", 15, CareerStyle.MUTED, true))
	preview_label = CareerStyle.label("—", 22, CareerStyle.TEXT, true)
	strip_row.add_child(preview_label)
	reason_label = CareerStyle.label("", 17, CareerStyle.ALERT, true)
	strip_row.add_child(reason_label)
	body.add_child(strip)
	_list = CareerStyle.vbox(8)
	body.add_child(_list)
	body.add_child(CareerStyle.label("✕ ASSIGN    ○ CANCEL    L1 / R1 CATEGORY", 16, CareerStyle.MUTED, true))
	show_category(0)


func show_category(index: int) -> void:
	category = posmod(index, CareerCatalog.CATEGORIES.size())
	for label_index: int in range(category_labels.size()):
		var active: bool = label_index == category
		category_labels[label_index].add_theme_color_override("font_color", CareerStyle.FOCUS if active else CareerStyle.MUTED)
	for child: Node in _list.get_children():
		_list.remove_child(child)
		child.queue_free()
	action_buttons.clear()
	for entry: Dictionary in CareerCatalog.actions_in(CareerCatalog.CATEGORIES[category]):
		_list.add_child(_action_card(entry))
	if is_inside_tree() and not action_buttons.is_empty():
		action_buttons[0].grab_focus()


func _action_card(entry: Dictionary) -> Button:
	var state: CareerState = hub.session.state
	var button: Button = CareerStyle.card_button(Vector2(WIDTH - 36.0, 74.0))
	var row: HBoxContainer = CareerStyle.hbox(16)
	row.position = Vector2(16.0, 10.0)
	row.size = Vector2(WIDTH - 70.0, 54.0)
	button.add_child(row)
	row.add_child(CareerBadge.icon(str(entry["icon"]), 50.0))
	var text: VBoxContainer = CareerStyle.vbox(0)
	text.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	text.add_child(CareerStyle.label(str(entry["name"]).to_upper(), 22, CareerStyle.TEXT, true))
	text.add_child(CareerStyle.label(CareerHubTab.delta_text(CareerWeek.preview(state, entry)), 16, CareerStyle.MUTED, true))
	row.add_child(text)
	var reason: String = CareerWeek.block_reason(state, slot, entry)
	if not reason.is_empty():
		button.modulate = Color(1, 1, 1, 0.55)
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(_on_focus.bind(entry))
	button.pressed.connect(_on_pick.bind(str(entry["id"])))
	action_buttons.append(button)
	return button


func _on_focus(entry: Dictionary) -> void:
	var delta: CareerWeek.Delta = CareerWeek.preview(hub.session.state, entry)
	hub.header.preview(delta)
	preview_label.text = CareerHubTab.delta_text(delta)
	reason_label.text = CareerWeek.block_reason(hub.session.state, slot, entry)


func _on_pick(action_id: String) -> void:
	if not CareerWeek.assign(hub.session.state, slot, action_id):
		hub.toast(CareerWeek.block_reason(hub.session.state, slot, CareerCatalog.action(action_id)))
		return
	close()


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(CareerHub.TAB_PREV):
		show_category(category - 1)
	elif event.is_action_pressed(CareerHub.TAB_NEXT):
		show_category(category + 1)
	else:
		return
	get_viewport().set_input_as_handled()
