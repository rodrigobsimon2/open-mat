class_name CareerMyFighterTab
extends CareerTab
## Opens the career fighter editor over the current hub tab.


func open_editor() -> void:
	var editor: CreateAFighter = CreateAFighter.new()
	editor.profile = CafProfile.from_dict(hub.session.profile.to_dict())
	editor.wardrobe = hub.session.state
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
	hub.current_view().focus_default()
