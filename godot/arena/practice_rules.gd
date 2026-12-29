class_name PracticeRules
extends RefCounted
## What ends a repetition of a Learn to Play lesson when it is not arriving somewhere (the "rule" of
## PracticeLessons.TABLE), and what the card says meanwhile.
## Example: PracticeRules.met("walk", coach, delta)

const WALK_M: float = 0.6
## The T has to stay green this long: walking past it is not reading it.
const GREEN_SEC: float = 0.6


static func met(rule: String, coach: PracticeCoach, delta: float) -> bool:
	var arena: GrapplingArena = coach.arena
	match rule:
		"walk":
			return arena.fighter_a.global_position.distance_to(coach.start_position) > WALK_M
		"range":
			return _in_range(coach, delta)
		"takedown":
			if arena.state_machine.current_state == "NEUTRAL" and not arena.is_transitioning:
				_say_range(coach)
			return arena.bout_stats.count(0, "takedown_far") > 0
		"tap":
			return arena.bout_finished and not arena.winner_red
		"slip":
			return slipped_away(arena)
	return false


static func slipped_away(arena: GrapplingArena) -> bool:
	return arena.contest != null and arena.contest.outcome == "escape"


static func _crowded(arena: GrapplingArena) -> bool:
	## Nearer than the green, where the shot still reaches but he must step back to be measured well.
	var shot: Dictionary = arena.routes_for("NEUTRAL").get("takedown", {})
	return arena.stand_dist_m < StandingRange.sweet_spot("takedown", shot).x


static func quality(arena: GrapplingArena) -> StandingRange.Quality:
	return StandingRange.quality(
		"takedown", arena.routes_for("NEUTRAL").get("takedown", {}), arena.stand_dist_m
	)


static func _in_range(coach: PracticeCoach, delta: float) -> bool:
	_say_range(coach)
	coach.held = coach.held + delta if quality(coach.arena) == StandingRange.Quality.GOOD else 0.0
	return coach.held >= GREEN_SEC


static func _say_range(coach: PracticeCoach) -> void:
	## Live reading of the meter for the takedown.
	match quality(coach.arena):
		StandingRange.Quality.TOO_FAR:
			coach.card.say("Too far: step closer")
		StandingRange.Quality.TOO_CLOSE:
			coach.card.say("Too close: step back")
		StandingRange.Quality.EDGE:
			coach.card.say(
				"Too close: step back" if _crowded(coach.arena) else "It reaches, but not yet green"
			)
		_:
			coach.card.say("Green: now!", PracticeCard.DONE)
