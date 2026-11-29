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
## Example: IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(4.8, 0)) -> KEEP_POSITION

enum Restart { NONE, KEEP_POSITION, STANDING }

## Outer edge of the yellow band, square distance from the mat centre.
const EXIT_REACH_M: float = 4.5
## Bodies cannot go past this (neighbouring mat's band, front barricades).
const HARD_LIMIT_M: float = 5.5
const CAPTION: String = "OUT OF BOUNDS"


static func reach(point: Vector2) -> float:
	## Square distance from the mat centre: the larger of |x| and |z|.
	return maxf(absf(point.x), absf(point.y))


static func pair_center(points: PackedVector3Array) -> Vector2:
	## Middle of the fighters' landmarks on the floor plane.
	if points.is_empty():
		return Vector2.ZERO
	var sum: Vector2 = Vector2.ZERO
	for point: Vector3 in points:
		sum += Vector2(point.x, point.z)
	return sum / float(points.size())


static func left_area(center: Vector2) -> bool:
	return reach(center) > EXIT_REACH_M


static func restart_for(state: String, transitioning: bool, center: Vector2) -> Restart:
	if not left_area(center) or transitioning or state.begins_with("SUBMIT_"):
		return Restart.NONE
	if state.begins_with("GROUND_"):
		return Restart.KEEP_POSITION
	return Restart.STANDING
