class_name CampPlay
extends RefCounted
## Playing the week's camp instead of simulating it (operator 17/12/2026: "assim que
## escolhemos o camp da semana e vamos simular ele escolhe se vamos simular ou jogar",
## "assim que eu termino ainda fica no dia"). The choice is asked once, when the camp
## runs (CareerCampChoiceModal); playing goes through every playable block in order, each
## in its room, and then the week runs as always, with the grades of what was played.
## Example: CampPlay.next(session, hub)

const DIP_SEC: float = 0.5


static func pending(state: CareerState) -> int:
	## The first block that can be played and was not yet this week (-1 = none).
	if CareerWeek.camp_done(state):
		return -1
	for slot: int in CareerState.SLOT_COUNT:
		if CareerTraining.playable(state.slots[slot]) and not CareerTraining.played(state, slot):
			return slot
	return -1


static func next(session: CareerSession, from: CareerHub) -> Node:
	## Leaves the hub for the room of the first block still to play; with none, the week
	## runs.
	var slot: int = pending(session.state)
	if slot < 0:
		from.switch_tab(1)
		from.run_week()
		return from
	dip(from.get_tree())
	var gym: bool = str(session.state.slots[slot]).begins_with("weights")
	return GymSession.start(session, slot, from) if gym else DojoSession.start(session, slot, from)


static func back(session: CareerSession, from: Node) -> CareerHub:
	## Leaves a room for the camp's tab, the block played and the week not run (operator
	## 18/12/2026: "quando eu saio do gym de força ele vai direto para o outro gym, tem que
	## voltar pro career menu [...] daí eu escolho se vou pro outro gym ou simulo"). □
	## there asks again for the next block, or runs the week.
	var tree: SceneTree = from.get_tree()
	dip(tree)
	var hub: CareerHub = CareerHub.create(session)
	tree.root.add_child(hub)
	tree.current_scene = hub
	from.queue_free()
	hub.switch_tab(1)
	return hub


static func go(session: CareerSession, from: Node) -> void:
	## next() from the hub, back() from a room, behind a black cover that says LOADING:
	## what comes is built with the cover already on screen, so nothing looks frozen or cut
	## (operator 17/12/2026: "vai direto para o gym sem carregar nada", "abruptamente
	## mudamos"). Nothing keeps the focus under the cover (operator 18/12/2026: "uma tela
	## de loading com o onhover ainda ligado").
	var tree: SceneTree = from.get_tree()
	var hub: CareerHub = from as CareerHub
	if hub != null:
		hub.content.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_DISABLED
	tree.root.gui_release_focus()
	var cover: CanvasLayer = _cover(tree)
	await tree.process_frame
	await tree.process_frame
	if is_instance_valid(from):
		if hub != null:
			next(session, hub)
		else:
			back(session, from)
	cover.queue_free()


static func _cover(tree: SceneTree) -> CanvasLayer:
	var layer: CanvasLayer = CanvasLayer.new()
	layer.name = "CampLoading"
	layer.layer = 101
	var black: ColorRect = ColorRect.new()
	black.color = Color.BLACK
	black.set_anchors_preset(Control.PRESET_FULL_RECT)
	layer.add_child(black)
	var row: HBoxContainer = HBoxContainer.new()
	row.add_theme_constant_override("separation", UiTokens.SPACE_SM)
	row.alignment = BoxContainer.ALIGNMENT_CENTER
	row.set_anchors_preset(Control.PRESET_FULL_RECT)
	row.add_child(UiSpinner.new(36.0))
	var word: Label = CareerFifa.text(LocalText.label("LOADING"), 22, CareerStyle.TEXT, true)
	word.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	row.add_child(word)
	(row.get_child(0) as Control).size_flags_vertical = Control.SIZE_SHRINK_CENTER
	layer.add_child(row)
	tree.root.add_child(layer)
	return layer


static func dip(tree: SceneTree) -> void:
	## The picture comes back from black, so no room is cut to (operator: "muda
	## abruptamente").
	var layer: CanvasLayer = CanvasLayer.new()
	layer.name = "CampDip"
	layer.layer = 100
	var black: ColorRect = ColorRect.new()
	black.color = Color.BLACK
	black.set_anchors_preset(Control.PRESET_FULL_RECT)
	black.mouse_filter = Control.MOUSE_FILTER_IGNORE
	layer.add_child(black)
	tree.root.add_child(layer)
	var tween: Tween = layer.create_tween()
	tween.tween_property(black, "modulate:a", 0.0, DIP_SEC)
	tween.tween_callback(layer.queue_free)
