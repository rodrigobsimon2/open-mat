class_name PushPressReporter
extends RefCounted
## The Push Press BJJ reporter waiting beside the awards podium (operator,
## 10/12/2026: "ao final do evento deixe um cara da push press bjj para a
## gente dar entrevista"): a HumanStaff person in front of a press board
## with the outlet's mark. The medallist walks to `mark` (VenueStroll) and
## the post-event interview opens (CareerFightDayView).
## Example:
##   var mark: Vector2 = PushPressReporter.install(venue, way)

const PERSON: String = "coach_6"
const LOGO_PATH: String = CareerCatalog.MEDIA_DIR + "push_press_bjj.png"
## Along the front of the podium, from where the medallist waits.
const MARK_AWAY_M: float = 1.7
## The reporter stands this far past the mark, the board behind him.
const REPORTER_AWAY_M: float = 1.2
const BOARD_AWAY_M: float = 0.7
const BOARD_SIZE: Vector2 = Vector2(1.5, 2.1)
const PROMPT: String = "✕  TALK TO PUSH PRESS BJJ"


static func mark(way: VenueWalkway) -> Vector2:
	## Where the athlete stops to talk: beside the podium mark, on whichever
	## side of the podium area has floor to walk on (the left if both). A hall may set
	## the place aside (VenueWalkway.press_mark: at the ADCC that side is the mat).
	return way.press_mark if way.press_mark.is_finite() else beside_podium(way)


static func beside_podium(way: VenueWalkway) -> Vector2:
	## The place beside the podium mark (the staff with the clipboard takes the other side).
	for side: float in [-1.0, 1.0]:
		var spot: Vector2 = way.podium_mark + Vector2(side * MARK_AWAY_M, 0.0)
		if way.in_areas(spot):
			return spot
	return way.podium_mark


static func away_of(way: VenueWalkway) -> Vector2:
	var away: Vector2 = (mark(way) - way.podium_mark).normalized()
	return Vector2.RIGHT if away == Vector2.ZERO else away


static func footprints(way: VenueWalkway) -> Array[Rect2]:
	## The floor the reporter and the board take (VenueWalkway.blocked: the board could be
	## walked through, operator 19/12/2026 "está atravessável também").
	## Example: way.blocked.append_array(PushPressReporter.footprints(way))
	var away: Vector2 = away_of(way)
	var stand: Vector2 = mark(way) + away * REPORTER_AWAY_M
	var across: Vector2 = Vector2(absf(away.y), absf(away.x)) * BOARD_SIZE.x * 0.5 + Vector2(0.15, 0.15)
	var board: Vector2 = stand + away * BOARD_AWAY_M
	return [Rect2(stand, Vector2.ZERO).grow(0.3), Rect2(board - across, across * 2.0)]


static func install(venue: Node3D, way: VenueWalkway) -> Vector2:
	## Puts the reporter and his board in the venue; returns the mark.
	var spot: Vector2 = mark(way)
	var away: Vector2 = away_of(way)
	var floor_y: float = way.floor_y(spot)
	var stand: Vector2 = spot + away * REPORTER_AWAY_M
	var staff: VenueStaff = VenueStaff.create(venue)
	staff.name = "PushPressReporter"
	staff.post(PERSON, Vector3(stand.x, floor_y, stand.y), -away)
	var behind: Vector2 = stand + away * BOARD_AWAY_M
	_board(venue, Vector3(behind.x, floor_y, behind.y), -away)
	return spot


static func _board(venue: Node3D, at: Vector3, facing: Vector2) -> void:
	var board: Node3D = Node3D.new()
	board.name = "PushPressBoard"
	venue.add_child(board, true)
	board.position = at
	board.rotation.y = atan2(facing.x, facing.y)
	var panel: Vector3 = Vector3(BOARD_SIZE.x, BOARD_SIZE.y, 0.04)
	IbjjfPavilion.box(board, "Panel", Vector3(0, BOARD_SIZE.y * 0.5, 0), panel, IbjjfPavilion.material(UiTokens.LOGO_PLATE, 0.8))  # the mark is dark
	var logo: Texture2D = load(LOGO_PATH) as Texture2D
	var aspect: float = float(logo.get_width()) / float(logo.get_height())
	var quad: QuadMesh = QuadMesh.new()
	quad.size = Vector2(BOARD_SIZE.x * 0.8, BOARD_SIZE.x * 0.8 / aspect)
	var print_surface: StandardMaterial3D = StandardMaterial3D.new()
	print_surface.albedo_texture = logo
	print_surface.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	quad.material = print_surface
	var mark_print: MeshInstance3D = MeshInstance3D.new()
	mark_print.name = "Logo"
	mark_print.mesh = quad
	mark_print.position = Vector3(0, BOARD_SIZE.y - 0.45, 0.025)
	board.add_child(mark_print)
