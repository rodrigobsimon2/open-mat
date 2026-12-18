class_name EventVenue
extends RefCounted
## Picks the venue of a ruleset (BoutRules.venue): the UFC BJJ bowl or the
## IBJJF convention hall, the ADCC gym and stadium, the UFC BJJ Opens floor. Example: EventVenue.install(arena, BoutRules.named("ibjjf_open"))


static func install(parent: Node3D, rules: BoutRules) -> Node3D:
	if rules.venue == BoutRules.VENUE_ACADEMY:
		var academy: DojoRoom = DojoRoom.install(parent, str(parent.get("blue_gym_id")))
		FullQualityLook.apply(parent)
		return academy
	var venue: Node3D = _build(parent, rules)
	if venue != null:
		install_broadcast_lights(venue, rules.venue)
		for node: Node in venue.find_children("*", "Node3D", true, false):
			if node.is_in_group(AwardsPodium.GROUP):
				AwardsPodium.dress(node as Node3D, rules)
		var way: VenueWalkway = VenueWalkway.for_rules(rules)
		if way != null:
			WarmupArea.build(venue, way)
			VenueLife.build(venue, rules, way)
			if rules.venue == BoutRules.VENUE_IBJJF_MAT:
				WarmupArea.add_registrar(venue, way)
	FullQualityLook.apply(parent)  # M4 picture on every arena (06/12/2026)
	return venue


static func _build(parent: Node3D, rules: BoutRules) -> Node3D:
	if rules.venue == BoutRules.VENUE_ADCC_WORLDS:
		return AdccWorldsVenue.install(parent, rules)
	if rules.venue == BoutRules.VENUE_ADCC_MAT:
		return AdccArenaVenue.install(
			parent, rules.event_title, DisplayServer.get_name() == "headless"
		)
	if rules.venue == BoutRules.VENUE_UFC_OPENS:
		return UfcOpensVenue.install(
			parent, rules.event_title, DisplayServer.get_name() == "headless"
		)
	if rules.venue == BoutRules.VENUE_IBJJF_MAT:
		return IbjjfArenaVenue.install(parent, rules.event_title, rules.event_art)
	return BowlArenaVenue.install(parent)


## Suspended banks cross-light the athletes from behind each corner.
## Example: install_broadcast_lights(bowl, BoutRules.VENUE_BOWL)
static func install_broadcast_lights(venue: Node3D, layout: String) -> void:
	var span: Vector2 = {
		BoutRules.VENUE_BOWL: Vector2(5.4, 6.4),
		BoutRules.VENUE_IBJJF_MAT: Vector2(4.8, 5.6),
		BoutRules.VENUE_UFC_OPENS: Vector2(4.4, 6.2),
		BoutRules.VENUE_ADCC_MAT: Vector2(4.5, 5.8),
		BoutRules.VENUE_ADCC_WORLDS: Vector2(6.5, 9.5),
	}[layout]
	var diffuser: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.65)
	diffuser.emission_enabled = true
	diffuser.emission = Color("#fff2db")
	var frame: Node3D = AdccArenaVenue.section(venue, "BroadcastTruss")
	frame.position = Vector3(0, span.y + 0.32, -0.6 * span.x)
	VenueProps.truss(frame, "Truss", Vector3.LEFT * span.x, Vector3.RIGHT * span.x)
	for side: float in [-1.0, 1.0]:
		var bank: SpotLight3D = SpotLight3D.new()
		bank.name = "BroadcastBankLeft" if side < 0 else "BroadcastBankRight"
		venue.add_child(bank)
		bank.position = Vector3(side * span.x, span.y, -0.6 * span.x)
		bank.look_at_from_position(bank.position, Vector3.UP, Vector3.UP, false)
		bank.light_color = Color("#fff2db") if side < 0 else Color("#e3edff")
		bank.light_energy = 0.55
		bank.spot_range = bank.position.length() + 6.0
		bank.spot_angle = 38.0
		# The lamps face the beam (-Z of the light), hung by the yoke.
		var drop: Vector3 = Vector3.DOWN * VenueProps.size("led-light-bank").y * 0.5
		VenueProps.put(bank, "led-light-bank", drop, PI)
		var glow: MeshInstance3D = IbjjfPavilion.box(
			bank, "Glow", Vector3(0, 0, -0.37), Vector3(1.0, 0.3, 0.01), diffuser
		)
		glow.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF


static func renumber(hall: Node3D, from: String, to: String) -> void:
	## The mat in play is called `to` in this bout: its prints and the ones of the mat that
	## had that number trade places (the bout is always fought at the middle of the scene).
	## Example: renumber(hall, "MAT 08", "MAT 03")
	if hall == null or to.is_empty() or to == from:
		return
	for node: Node in hall.find_children("*", "Label3D", true, false):
		var label: Label3D = node as Label3D
		if label.text == from:
			label.text = to
		elif label.text == to:
			label.text = from
