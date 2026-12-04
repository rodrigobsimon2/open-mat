class_name IbjjfArenaVenue
extends RefCounted
## Installs the IBJJF convention hall (IbjjfPavilion) for IBJJF rulesets and
## sets the limits of MAT 08. Leaving the area is logical at the IBJJF (no
## wall, docs/arena_ibjjf.md): the fighters can cross the outer edge of the
## yellow band, and the referee then restarts the bout in the centre
## (IbjjfAreaExit). The hard limit only keeps bodies and camera off the
## neighbouring mats and the barricades: a square IbjjfAreaExit.HARD_LIMIT_M
## from the centre. The mat is flat: BowlGeometry's flat centre covers the
## combat area, so the floor lift stays 0.
## Example: IbjjfArenaVenue.install(arena, "IBJJF RIO NO-GI OPEN") -> the hall Node3D.


## Camera room past the hard limit (5.5 m): still short of the next mat.
const CAMERA_ROOM_M: float = 1.0


static func install(
	parent: Node3D, event_title: String = IbjjfPavilion.DEFAULT_EVENT_TITLE, event_art: String = ""
) -> Node3D:
	var hall: Node3D = IbjjfPavilion.build(event_title, event_art)
	parent.add_child(hall)
	ShadowBudget.stop_casting(hall)  # only fighters and referee cast shadows
	IbjjfBackgroundBouts.create(hall)  # simulated bouts on the neighbouring mats
	OctagonBoundary.apothem_m = IbjjfAreaExit.HARD_LIMIT_M + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = OctagonBoundary.SQUARE_DIAGONAL_SCALE
	IbjjfAreaExit.use_area(IbjjfAreaExit.EXIT_REACH_M, false)  # back to the square after an Opens bout
	# Flat floor: the camera may stand over the band past the hard limit.
	OctagonBoundary.camera_room_m = CAMERA_ROOM_M
	OctagonBoundary.camera_over_ramps = false
	return hall
