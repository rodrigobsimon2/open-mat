class_name CareerTab
extends Control
## One of the hub's five screens (and the fight-day view). The hub owns the
## shell and routes the DualSense: ✕ through Godot focus (ui_accept), □ to
## primary() (ADVANCE WEEK / FIGHT DAY), △ to tertiary() (the messages), ○ back to CENTRAL,
## L2 / R2 to month_step().
## Content area: 1824 x 840 px under the header (CareerHub.CONTENT_RECT).
## Example: class_name CareerCalendarTab extends CareerTab

var hub: CareerHub


func setup(owner_hub: CareerHub) -> void:
	hub = owner_hub
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	position = CareerHub.CONTENT_RECT.position
	size = CareerHub.CONTENT_RECT.size
	build()


func build() -> void:
	pass


func refresh() -> void:
	pass


func entered() -> void:
	## The hub switched to this tab (before refresh and focus_default).
	pass


func focus_default() -> void:
	var first: Control = _first_focusable(self)
	if first != null:
		first.grab_focus()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action())


func primary() -> void:
	hub.advance_or_fight()


func tertiary() -> void:
	hub.switch_tab(CareerHeader.OFFICE_TAB)


func secondary() -> void:
	pass


func month_step(_step: int) -> void:
	pass


func clear() -> void:
	for child: Node in get_children():
		remove_child(child)
		child.queue_free()


static func _first_focusable(root: Node) -> Control:
	for child: Node in root.get_children():
		if child is Control and (child as Control).focus_mode == Control.FOCUS_ALL and (child as Control).is_visible_in_tree():
			return child as Control
		var nested: Control = _first_focusable(child)
		if nested != null:
			return nested
	return null
