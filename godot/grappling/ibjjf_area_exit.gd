class_name IbjjfAreaExit
extends RefCounted
## IBJJF out of bounds (operator spec "regras_ranking_e_hud_ibjjf_no_gi" 2.5:
## "pausa e reinício no centro mantendo a posição se estabilizado no chão, ou
## em pé se em NEUTRAL; nunca interrompe finalização encaixada").
## The match area is the 7 x 7 m combat area plus the 1 m yellow warning band;
## the bout is out when the middle of the pair crosses the band's outer edge
## (about half of the two bodies outside; the rulebook says two thirds of the
## body, a prototype approximation with the pair treated as one). The referee
## waits for a move in progress to end and never stops a locked submission.
## Rules Book v6.1, 1.3.7 (01/12/2026 review): a STABILIZED ground position
## restarts as it was; ground fighting not yet stabilized restarts standing;
## a submission hold in the safety band goes on, but when the defender's
## escape takes the pair past the band the referee restarts standing and the
## attacker gets 2 points (3.1.1).
## Example: IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(4.8, 0)) -> KEEP_POSITION

enum Restart { NONE, KEEP_POSITION, STANDING, SUBMISSION_EXIT }

## Seconds a ground position must have lasted to count as stabilized.
const STABILIZED_SECONDS: float = 3.0

## Outer edge of the yellow band, square distance from the mat centre.
const EXIT_REACH_M: float = 4.5
## Bodies cannot go past this (neighbouring mat's band, front barricades).
const HARD_LIMIT_M: float = 5.5
const CAPTION: String = "OUT OF BOUNDS"
## Active venue's match area (the venues set both, like OctagonBoundary): the
## IBJJF square by default; the UFC BJJ Opens draw an octagon on the mat
## ("any area outside of the octagon boundary is out of bounds").
static var exit_reach_m: float = EXIT_REACH_M
static var octagonal: bool = false
const DIAGONAL: float = 0.70710678


static func use_area(reach_m: float, octagon: bool) -> void:
	## Example: IbjjfAreaExit.use_area(4.0, true)  # Opens octagon, 8 m across
	exit_reach_m = reach_m
	octagonal = octagon


static func reach(point: Vector2) -> float:
	## Distance from the mat centre along the nearest boundary face: the larger
	## of |x| and |z| on a square, the diagonals too on an octagon.
	var square: float = maxf(absf(point.x), absf(point.y))
	if not octagonal:
		return square
	return maxf(square, (absf(point.x) + absf(point.y)) * DIAGONAL)


static func pair_center(points: PackedVector3Array) -> Vector2:
	## Middle of the fighters' landmarks on the floor plane.
	if points.is_empty():
		return Vector2.ZERO
	var sum: Vector2 = Vector2.ZERO
	for point: Vector3 in points:
		sum += Vector2(point.x, point.z)
	return sum / float(points.size())


static func left_area(center: Vector2) -> bool:
	return reach(center) > exit_reach_m


static func restart_for(
	state: String, transitioning: bool, center: Vector2, stable_seconds: float = INF
) -> Restart:
	if not left_area(center) or transitioning:
		return Restart.NONE
	if state.begins_with("SUBMIT_"):
		return Restart.SUBMISSION_EXIT
	if state.begins_with("GROUND_"):
		return Restart.KEEP_POSITION if stable_seconds >= STABILIZED_SECONDS else Restart.STANDING
	return Restart.STANDING
