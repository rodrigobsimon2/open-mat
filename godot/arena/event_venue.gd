class_name EventVenue
extends RefCounted
## Picks the venue of a ruleset (BoutRules.venue): the UFC BJJ bowl or the
## IBJJF convention hall, the ADCC gym and stadium, the UFC BJJ Opens floor. Example: EventVenue.install(arena, BoutRules.named("ibjjf_open"))


static func install(parent: Node3D, rules: BoutRules) -> Node3D:
	if rules.venue == BoutRules.VENUE_ACADEMY:
		var academy: DojoRoom = DojoRoom.install(parent, str(parent.get("blue_gym_id")))
		FullQualityLook.apply(parent)
		return academy
	var mat: Vector2 = mat_center(rules)
	IbjjfBackgroundBouts.in_play = mat
	VenueStaff.gi_event = BoutRules.is_gi(rules.id)
	var venue: Node3D = _build(parent, rules)
	IbjjfBackgroundBouts.in_play = Vector2.ZERO
	if venue != null:
		install_broadcast_lights(venue, rules.venue)
		for node: Node in venue.find_children("*", "Node3D", true, false):
			if node.is_in_group(AwardsPodium.GROUP):
				AwardsPodium.dress(node as Node3D, rules)
		var way: VenueWalkway = VenueWalkway.for_hall(rules)
		if way != null:
			WarmupArea.build(venue, way)
			VenueLife.build(venue, rules, way)
			if rules.venue == BoutRules.VENUE_IBJJF_MAT:
				WarmupArea.add_registrar(venue, way)
		play_on(venue, mat)
	VenueStaff.gi_event = false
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


## What hangs over the bout, by node path in the venue: it stays over the mat in play.
const OVER_THE_BOUT: PackedStringArray = ["BroadcastTruss", "BroadcastBankLeft", "BroadcastBankRight", "Lighting/Key", "Lighting/Rim", "Lighting/Fill-1", "Lighting/Fill1"]


static func mat_center(rules: BoutRules) -> Vector2:
	## Where the mat this bout is called to lies in its hall, from the hall's default mat
	## (zero for that one, for a label the hall does not have and at the Worlds, which
	## builds itself round its mat).
	## Example: mat_center(rules with mat_label "OCTAGON 1") -> (-12, 0)
	var centers: Array[Vector2] = []
	match rules.venue:
		BoutRules.VENUE_UFC_OPENS:
			centers = UfcOpensVenue.centers()
		BoutRules.VENUE_IBJJF_MAT:
			centers = IbjjfMatDetails.mat_centers()
		BoutRules.VENUE_ADCC_MAT:
			for center: Vector2 in AdccArenaVenue.centers():
				centers.append(center - AdccArenaVenue.ACTIVE_CENTER)
	var number: int = rules.mat_label.right(2).to_int()
	return centers[number - 1] if number >= 1 and number <= centers.size() else Vector2.ZERO


static func play_on(hall: Node3D, mat: Vector2) -> void:
	## The bout is fought on the mat at `mat` of the hall, with its own number (operator
	## 18/12/2026: "o octagon muda mas continua no mesmo lugar", "é só manter como está e a
	## luta vai pra aquele espaço"; until then the prints traded numbers). The bout is built
	## at the origin everywhere, so the hall is what moves under it: nothing in it changes
	## but the lights over the bout, and the pool of light of that mat goes to the default.
	## Example: play_on(hall, Vector2(-12, 0))
	if mat.is_zero_approx():
		return
	var by: Vector3 = Vector3(mat.x, 0.0, mat.y)
	hall.position -= by
	for path: String in OVER_THE_BOUT:
		var node: Node3D = hall.get_node_or_null(path) as Node3D
		if node != null:
			node.position += by
	for seat: Node in hall.find_children("AssentoFixo*", "", true, false):
		if seat.has_meta("face"):  # the mat a corner chair looks at, kept in arena space
			seat.set_meta("face", (seat.get_meta("face") as Vector2) - mat)
	for node: Node in hall.find_children("Pool*", "SpotLight3D", true, false):
		var pool: SpotLight3D = node as SpotLight3D
		if Vector2(pool.position.x, pool.position.z).is_equal_approx(mat):
			pool.position -= by
