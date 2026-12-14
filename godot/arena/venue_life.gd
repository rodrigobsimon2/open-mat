class_name VenueLife
extends RefCounted
## People and clutter around the walkable arenas (operator 13/12/2026: "adicionar
## mais detalhismo", "os npcs de cada arena"): crew by the flight cases, a medic at
## his station, the weigh-in scale with an official and athletes, photographers,
## bins, coolers and PA speakers. Everything stands on floor that the occupancy
## map of the venue shows free; each footprint blocks the walkway under it.
## Example: VenueLife.build(venue, rules, VenueWalkway.for_rules(rules))

const NODE: String = "VenueLife"
## The standing people, skipped by the walkway's furniture check.
const STAFF_NODE: String = "VenueLifeStaff"
const PERSON_HALF_M: float = 0.4
const TALK: String = "UA_TALK"
const FIX: String = "UA_KNEEL_FIX"
## Per venue: [person, x, z, facing x, facing z, clip, carried prop].
## Worlds rows are relative to the middle mat (AdccWorldsVenue.PITCH shifts them).
const PEOPLE: Dictionary = {
	BoutRules.VENUE_IBJJF_MAT: [
		["crew_1", -25.4, 8.6, 1, 0, TALK, ""], ["crew_2", -24.1, 8.6, -1, 0, TALK, ""],
		["crew_3", -27.0, 7.6, 0, 1, FIX, ""], ["medic_1", -27.4, -18.0, 1, 0, "UA_IDLE", ""],
		["table_1", -22.4, -18.0, 1, 0, "MX_BRIEFCASE_IDLE", "clipboard"], ["athlete_4", -20.6, -18.0, -1, 0, "UA_TALK", ""],
		["athlete_5", -19.6, -17.4, -1, 0, "MX_NECK_STRETCH", ""], ["athlete_6", -19.3, -18.8, -1, 0, "MX_ARM_STRETCH", ""],
	],
	# Nobody stands on the white mat (operator 13/12/2026: "tinha torcida até dentro do
	# tatame"): the two coaches and the photographer watch from outside the barricades.
	BoutRules.VENUE_UFC_OPENS: [
		["crew_1", -27.4, -9.6, 0, 1, TALK, ""], ["crew_2", -27.4, -8.3, 0, -1, TALK, ""],
		["crew_3", -26.8, -5.0, -1, 0, FIX, ""], ["medic_1", 27.9, -2.0, -1, 0, "UA_IDLE", ""],
		["table_1", 27.9, -10.0, -1, 0, "MX_BRIEFCASE_IDLE", "clipboard"], ["athlete_4", 26.2, -10.0, 1, 0, "UA_TALK", ""],
		["athlete_5", 26.3, -11.3, 1, 0, "MX_ARM_STRETCH", ""], ["athlete_6", 10.0, 11.0, 1, 0, TALK, ""],
		["coach_9", 11.3, 11.0, -1, 0, TALK, ""], ["coach_7", -22.2, -3.0, 0, 1, TALK, ""],
		["coach_8", -22.2, -1.7, 0, -1, TALK, ""], ["press_1", 22.2, -3.0, -1, 0, "MX_IDLE", "dslr"],
	],
	BoutRules.VENUE_ADCC_MAT: [
		["crew_1", -9.6, -15.6, 1, 0, TALK, ""], ["crew_2", -8.3, -15.6, -1, 0, TALK, ""],
		["crew_3", 20.2, 4.8, 1, 0, FIX, ""], ["medic_1", -10.7, -7.0, 1, 0, "UA_IDLE", ""],
		["table_1", -6.8, 39.2, 1, 0, "MX_BRIEFCASE_IDLE", "clipboard"], ["athlete_4", -5.1, 39.2, -1, 0, "UA_TALK", ""],
		["athlete_5", -4.6, 38.3, -1, 0, "MX_NECK_STRETCH", ""], ["athlete_6", 20.4, 16.0, 1, 0, TALK, ""],
		["coach_9", 21.7, 16.0, -1, 0, TALK, ""], ["press_1", -9.0, -27.0, 0.6, 0.8, "MX_IDLE", "dslr"],
	],
	BoutRules.VENUE_ADCC_WORLDS: [
		["crew_1", -11.0, -26.5, 1, 0, TALK, ""], ["crew_2", -9.7, -26.5, -1, 0, TALK, ""],
		["crew_3", -4.8, -25.0, 1, 0, FIX, ""], ["medic_1", -6.9, -31.0, 1, 0, "UA_IDLE", ""],
		["table_1", -10.4, -31.0, 1, 0, "MX_BRIEFCASE_IDLE", "clipboard"], ["athlete_4", -8.7, -31.0, -1, 0, "UA_TALK", ""],
		["athlete_5", -10.0, -42.5, 1, 0, "MX_ARM_STRETCH", ""], ["athlete_6", 9.1, -42.5, 1, 0, TALK, ""],
		["coach_9", 10.4, -42.5, -1, 0, TALK, ""], ["press_1", -7.6, -20.9, 0.6, 0.8, "MX_IDLE", "dslr"],
		["press_4", 12.9, -6.5, -1, 0, "MX_IDLE", ""],
	],
}
## Per venue: [VenueProps asset, x, z, yaw in degrees].
const PROPS: Dictionary = {
	BoutRules.VENUE_IBJJF_MAT: [
		["flight-case", -27.0, 8.4, 0], ["flight-case", -28.3, 8.5, 0], ["speaker-tripod", -28.3, 6.9, 0],
		["trash-bin", -23.2, 9.2, 0], ["trash-bin", -16.6, -17.4, 0], ["trash-bin", 26.0, -16.0, 0],
		["drinks-cooler", -23.6, -19.0, 0], ["medic-station", -26.5, -18.0, 0], ["weigh-scale", -21.5, -18.0, 0],
	],
	BoutRules.VENUE_UFC_OPENS: [
		["flight-case", -27.6, -5.0, 90], ["flight-case", -27.6, -3.6, 90], ["speaker-tripod", -27.2, 2.5, 0],
		["speaker-tripod", -27.2, -15.0, 0], ["speaker-tripod", 27.2, 5.0, 180], ["trash-bin", -26.2, 7.0, 0],
		["trash-bin", 26.1, -16.0, 0], ["trash-bin", 13.0, 10.6, 0], ["drinks-cooler", 12.0, 10.6, 90],
		["drinks-cooler", 27.6, -12.4, 180], ["medic-station", 27.0, -2.0, 180], ["weigh-scale", 27.0, -10.0, 180],
	],
	BoutRules.VENUE_ADCC_MAT: [
		["flight-case", 21.0, 4.8, 90], ["flight-case", 21.6, -6.8, 90], ["speaker-tripod", 20.5, -18.0, 180],
		["speaker-tripod", -10.0, 4.8, 0], ["trash-bin", -10.2, -17.8, 0], ["trash-bin", 19.8, 27.8, 0],
		["trash-bin", -3.6, 39.8, 0], ["drinks-cooler", 20.6, -7.0, 180], ["medic-station", -9.8, -7.0, 0],
		["weigh-scale", -6.0, 39.2, 0],
	],
	BoutRules.VENUE_ADCC_WORLDS: [
		["flight-case", -4.0, -25.0, 90], ["flight-case", -4.0, -23.7, 90], ["speaker-tripod", -13.5, -27.5, 0],
		["speaker-tripod", 13.5, -22.5, 180], ["trash-bin", -12.5, -31.5, 0], ["drinks-cooler", -8.0, -32.2, 90],
		["medic-station", -6.0, -31.0, 0], ["weigh-scale", -9.5, -31.0, 0], ["studio-camera", 12.0, -6.5, 180],
	],
}

## Where the athlete leaves the event (operator 14/12/2026: "a interação para sair do
## evento é só lá"), one way out at each end of the arena (operator 13/12/2026: "deve ter
## um exit ali também, nas duas pontas de cada arena"): rows of [mark x, mark z, portal x,
## portal z, portal yaw in degrees]. A row with the mark only is a door the hall already has.
const EXITS: Dictionary = {
	BoutRules.VENUE_IBJJF_MAT: [[28.6, 7.5], [-15.4, 8.3, -15.4, 9.7, 180]],
	BoutRules.VENUE_ADCC_MAT: [[-10.0, 39.6], [18.2, -27.6, 20.5, -27.6, -90]],
	BoutRules.VENUE_UFC_OPENS: [[23.5, -21.3, 23.5, -23.6, 0], [-25.0, -19.0, -27.3, -19.0, 90]],
	BoutRules.VENUE_ADCC_WORLDS: [[13.0, -30.0, 14.6, -30.0, -90], [0.0, 20.4, 0.0, 22.5, 180]],
}


static func build(venue: Node3D, rules: BoutRules, way: VenueWalkway) -> Node3D:
	## Stands the venue's people and props on its floor (way.floor_y).
	var root: Node3D = Node3D.new()
	root.name = NODE
	venue.add_child(root)
	var shift: Vector2 = offset(rules)
	for row: Array in PROPS.get(rules.venue, []):
		var at: Vector2 = Vector2(row[1], row[2]) + shift
		VenueProps.put(root, row[0], Vector3(at.x, way.floor_y(at), at.y), deg_to_rad(row[3]))
	var staff: VenueStaff = VenueStaff.create(root)
	staff.name = STAFF_NODE
	for row: Array in PEOPLE.get(rules.venue, []):
		var at: Vector2 = Vector2(row[1], row[2]) + shift
		staff.post(row[0], Vector3(at.x, way.floor_y(at), at.y), Vector2(row[3], row[4]).normalized(), row[6], row[5])
	_exit_portals(venue, rules, way)
	return root


static func exit_marks(rules: BoutRules) -> Array[Vector2]:
	## Floor points in front of the venue's exit doors. Example: way.exit_marks = VenueLife.exit_marks(rules)
	var marks: Array[Vector2] = []
	for row: Array in EXITS[rules.venue]:
		marks.append(Vector2(row[0], row[1]) + offset(rules))
	return marks


static func _exit_portals(venue: Node3D, rules: BoutRules, way: VenueWalkway) -> void:
	for row: Array in EXITS[rules.venue]:
		if row.size() >= 5:
			_exit_portal(venue, rules, way, row)


static func _exit_portal(venue: Node3D, rules: BoutRules, way: VenueWalkway, row: Array) -> void:
	## A lit door frame against the stand, where the hall has no door of its own.
	var at: Vector2 = Vector2(row[2], row[3]) + offset(rules)
	var portal: Node3D = Node3D.new()
	portal.name = "ExitPortal"
	var mark: Vector2 = Vector2(row[0], row[1]) + offset(rules)
	portal.transform = VenueProps.spot(Vector3(at.x, way.floor_y(mark), at.y), deg_to_rad(row[4]))
	venue.add_child(portal, true)
	# The frame goes 1 m into the ground: the one past the end of the Worlds deck stands on the arena floor.
	IbjjfPavilion.box(portal, "Frame", Vector3(0, 1.15, 0), Vector3(3.1, 4.3, 0.9), IbjjfPavilion.material(Color("#15161a"), 0.8))
	VenueProps.put(portal, "exit-door", Vector3(0, 0, 0.42), 0.0, Vector3(1.3, 1.0, 1.0))
	# Above the door model's own sign: the two overlapped into an unreadable one.
	AdccHallProps.venue_label(portal, "EXIT", Vector3(0, 2.97, 0.52), 0.35, Color(0.5, 1.6, 0.7))


static func offset(rules: BoutRules) -> Vector2:
	## The Worlds venue slides so the mat in play sits at the origin.
	if rules.venue != BoutRules.VENUE_ADCC_WORLDS:
		return Vector2.ZERO
	return Vector2(0.0, (2 - rules.mat_label.right(2).to_int()) * AdccWorldsVenue.PITCH)


static func footprints(rules: BoutRules) -> Array[Rect2]:
	## Floor each person and prop takes, grown by a step (VenueWalkway.blocked).
	var out: Array[Rect2] = []
	var shift: Vector2 = offset(rules)
	for row: Array in PEOPLE.get(rules.venue, []):
		out.append(Rect2(Vector2(row[1], row[2]) + shift, Vector2.ZERO).grow(PERSON_HALF_M))
	for row: Array in PROPS.get(rules.venue, []):
		var size: Vector3 = VenueProps.size(row[0])
		var half: Vector3 = (Basis(Vector3.UP, deg_to_rad(row[3])) * Vector3(size.x, 0, size.z)).abs() * 0.5
		out.append(Rect2(Vector2(row[1], row[2]) + shift, Vector2.ZERO).grow_individual(half.x, half.z, half.x, half.z).grow(0.25))
	return out
