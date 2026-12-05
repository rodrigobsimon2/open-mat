class_name CareerMyFighterTab
extends CareerTab
## Career profile and wardrobe. Each garment cycles through owned kits and the standard uniform.


func refresh() -> void:
	clear()
	var column: VBoxContainer = CareerFifa.column(16)
	CareerFifa.place(self, column, Vector2(36, 28))
	column.add_child(CareerFifa.title(hub.session.profile.display_name(), 54, Color.WHITE))
	var edit: Button = CareerFifa.option("EDIT FIGHTER", CareerFifa.RED, 640)
	edit.pressed.connect(_edit)
	column.add_child(edit)
	for garment: String in CareerStore.GARMENTS:
		var current: String = str(hub.session.profile.get(garment + "_kit"))
		var item: Dictionary = CareerStore.item(garment + "/" + current)
		var label: String = LocalText.message(CareerStore.TYPES[garment]) + "  ·  " + str(item.get("name", LocalText.message("STANDARD")))
		var button: Button = CareerFifa.option(label, CareerFifa.ROYAL, 640)
		button.pressed.connect(_cycle.bind(garment))
		column.add_child(button)


func _cycle(garment: String) -> void:
	var ids: PackedStringArray = [""]
	for entry: Dictionary in CareerStore.items():
		if entry["garment"] == garment and CareerStore.owns(hub.session.state, entry):
			ids.append(entry["id"])
	var field: String = garment + "_kit"
	var index: int = ids.find(str(hub.session.profile.get(field)))
	hub.session.profile.set(field, ids[posmod(index + 1, ids.size())])
	hub.session.save()
	refresh()
	var button: Button = get_child(0).get_child(2 + CareerStore.GARMENTS.find(garment))
	button.grab_focus()


func _edit() -> void:
	var editor: CreateAFighter = CreateAFighter.new()
	editor.profile = CafProfile.from_dict(hub.session.profile.to_dict())
	editor.profile_path = hub.session.profile_path
	editor.closed.connect(_finish_edit.bind(editor))
	hub.hide()
	hub.add_sibling(editor)


func _finish_edit(saved: bool, editor: CreateAFighter) -> void:
	if saved:
		hub.session.profile = editor.profile
		hub.session.state.athlete = editor.profile.display_name()
		hub.session.save()
	hub.show()
	hub.refresh_all()
	focus_default()
