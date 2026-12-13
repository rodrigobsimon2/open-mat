class_name EventVenue
extends RefCounted
## Picks the venue of a ruleset (BoutRules.venue): the UFC BJJ bowl or the
## IBJJF convention hall, the ADCC gym and stadium, the UFC BJJ Opens floor. Example: EventVenue.install(arena, BoutRules.named("ibjjf_open"))


static func install(parent: Node3D, rules: BoutRules) -> Node3D:
	var venue: Node3D = _build(parent, rules)
	if venue != null:
		install_broadcast_lights(venue, rules.venue)
		for node: Node in venue.find_children("*", "Node3D", true, false):
			if node.is_in_group(AwardsPodium.GROUP):
				AwardsPodium.dress(node as Node3D, rules)
		var way: VenueWalkway = VenueWalkway.for_rules(rules)
		if way != null:
			WarmupArea.build(venue, way)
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
	var steel: StandardMaterial3D = IbjjfPavilion.material(Color("#303338"), 0.42)
	var diffuser: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.65)
	diffuser.emission_enabled = true
	diffuser.emission = Color("#fff2db")
	var frame: Node3D = AdccArenaVenue.section(venue, "BroadcastTruss")
	frame.position = Vector3(0, span.y + 0.32, -0.6 * span.x)
	for chord: float in [-0.16, 0.16]:
		IbjjfPavilion.box(
			frame, "Chord", Vector3.UP * chord, Vector3(span.x * 2.0, 0.04, 0.04), steel
		)
	var braces: Array[Transform3D] = []
	var pitch: float = span.x / 12.0
	for panel: int in range(24):
		var tilt: float = atan2(0.32, pitch) * (1 if panel % 2 == 0 else -1)
		braces.append(
			Transform3D(Basis(Vector3.BACK, tilt), Vector3(-span.x + (panel + 0.5) * pitch, 0, 0))
		)
	IbjjfPavilion.multi(
		frame,
		"Braces",
		IbjjfPavilion.box_mesh(Vector3(Vector2(pitch, 0.32).length(), 0.025, 0.025), steel),
		braces
	)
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
		IbjjfPavilion.box(bank, "Housing", Vector3.ZERO, Vector3(1.24, 0.28, 0.26), steel)
		for cell: int in range(4):
			var center: Vector3 = Vector3((cell - 1.5) * 0.3, 0, -0.14)
			IbjjfPavilion.box(bank, "Panel%d" % cell, center, Vector3(0.26, 0.21, 0.025), diffuser)
