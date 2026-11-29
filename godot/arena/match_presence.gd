class_name MatchPresence
extends RefCounted
## Everything around the two fighters that the original game adds to a bout:
## the referee (Referee), the animation-driven fight SFX (FightSfx) and the
## crowd in the bowl seats (Crowd, docs/torcida.md) and each fighter's corner
## team on the bowl rim (CornerTeam, docs/cerimonia_pos_luta.md).
## Example: MatchPresence.install(arena) in GrapplingArena._ready().


static func install(arena: GrapplingArena) -> void:
	Referee.create(arena)
	var sfx: FightSfx = FightSfx.new()
	sfx.name = "FightSfx"
	arena.add_child(sfx)
	sfx.track(arena.fighter_a)
	sfx.track(arena.fighter_b)
	ShadowBudget.stop_casting(Crowd.create(arena))
	ShadowBudget.stop_casting(CornerTeam.create(arena))
