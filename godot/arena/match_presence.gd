class_name MatchPresence
extends RefCounted
## Everything around the two fighters that the original game adds to a bout:
## the referee (Referee), the animation-driven fight SFX (FightSfx) and the
## crowd in the bowl seats (Crowd, AGENTS.md) and each fighter's corner
## team on the bowl rim (CornerTeam, AGENTS.md).
## Example: MatchPresence.install(arena) in GrapplingArena._ready().


static func install(arena: GrapplingArena) -> void:
	Referee.create(arena)
	sounds(arena)
	ShadowBudget.stop_casting(Crowd.create(arena))
	# Corner teams lean on the bowl rim; IBJJF bouts are one round, no corners.
	if BoutRules.named(arena.ruleset).venue == BoutRules.VENUE_BOWL:
		ShadowBudget.stop_casting(CornerTeam.create(arena))
	else:
		ShadowBudget.stop_casting(CornerCoaches.create(arena))


static func sounds(arena: GrapplingArena) -> void:
	## The fight SFX alone, for a roll with nobody around (GrapplingArena.training).
	var sfx: FightSfx = FightSfx.new()
	sfx.venue_layout = BoutRules.named(arena.ruleset).venue
	sfx.name = "FightSfx"
	arena.add_child(sfx)
	sfx.track(arena.fighter_a)
	sfx.track(arena.fighter_b)
	sfx.soften(arena.submission_cue)
	if arena.submission_cue != null:
		arena.submission_cue.volume_db = -80.0  # no alarm in a training room
