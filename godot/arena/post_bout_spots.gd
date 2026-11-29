class_name PostBoutSpots
extends RefCounted
## Where everybody stands on the mat after the bout (prototype placement around
## the original clips; the original's own positions for this are not decoded).
## Example: PostBoutSpots.loser_spot(Vector2(1, 0), Vector2.ZERO) -> (-0.8, 0)

## The winner gets up this far from the fighter on the ground (prototype: clear
## of the two 0.4 m body cylinders).
const STAND_CLEAR_M: float = 1.0
## After the cut the two stand this far apart, facing each other.
const LOSER_APART_M: float = 1.8
## The referee waits this far to the side of the line between the fighters.
const REFEREE_ASIDE_M: float = 1.15


static func clear_spot(standing: Vector2, down: Vector2) -> Vector2:
	## Where the winner stands up: on his side, at least STAND_CLEAR_M from the
	## fighter on the ground. Example: clear_spot(Vector2(0.3, 0), Vector2.ZERO) -> (1, 0)
	var away: Vector2 = standing - down
	if away.length() < 0.05:
		away = Vector2.RIGHT
	return down + away.normalized() * maxf(away.length(), STAND_CLEAR_M)


static func aside_spot(a: Vector2, b: Vector2, referee_floor: Vector2) -> Vector2:
	## REFEREE_ASIDE_M off the middle of the fighters' line, on the side he is
	## already on (he must not cross between them while they step back).
	## Example: aside_spot(Vector2(-1, 0), Vector2(1, 0), Vector2(0, 2)) -> (0, 1.15)
	var axis: Vector2 = (b - a).normalized() if a.distance_to(b) > 0.01 else Vector2.RIGHT
	var perpendicular: Vector2 = Vector2(-axis.y, axis.x)
	var middle: Vector2 = (a + b) * 0.5
	var side: float = 1.0 if (referee_floor - middle).dot(perpendicular) >= 0.0 else -1.0
	return middle + perpendicular * side * REFEREE_ASIDE_M


static func loser_spot(winner: Vector2, down: Vector2) -> Vector2:
	## Where the other fighter stands after the cut: on his side of the winner,
	## LOSER_APART_M away. Example: loser_spot(Vector2(1, 0), Vector2.ZERO) -> (-0.8, 0)
	var away: Vector2 = down - winner
	if away.length() < 0.05:
		away = Vector2.LEFT
	return winner + away.normalized() * LOSER_APART_M
