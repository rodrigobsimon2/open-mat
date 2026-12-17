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


static func next(session: CareerSession, from: Node) -> Node:
	## Leaves `from` (the hub, or the room of the session just ended) for the room of the
	## next block; with none left, for the hub with the week running.
	var slot: int = pending(session.state)
	var tree: SceneTree = from.get_tree()
	dip(tree)
	if slot >= 0:
		var gym: bool = str(session.state.slots[slot]).begins_with("weights")
		return GymSession.start(session, slot, from) if gym else DojoSession.start(session, slot, from)
	var hub: CareerHub = from as CareerHub
	if hub == null:
		hub = CareerHub.create(session)
		tree.root.add_child(hub)
		tree.current_scene = hub
		from.queue_free()
	hub.switch_tab(1)
	hub.run_week()
	return hub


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
