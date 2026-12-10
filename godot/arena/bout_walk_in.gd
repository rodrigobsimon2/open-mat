class_name BoutWalkIn
extends RefCounted
## Career walk-in before the bout presentation (operator, 09/12/2026): the
## blue athlete starts in the venue's warm-up area and walks with LS to his
## corner of the mat in play; ✕ in the ring (or ○ anywhere) hands over to
## BoutIntro. A rig of his own walks while the bout rigs wait in place: the
## arena keeps fighter_a inside the mat boundary every physics frame.
## Example: BoutWalkIn.start(arena, blue_spot, intro._after_walk_in)


static func start(arena: GrapplingArena, corner: Vector2, done: Callable) -> VenueStroll:
	## The stroll, or null where the venue has no walkway (the UFC BJJ bowl).
	var way: VenueWalkway = VenueWalkway.for_rules(arena.event_rules())
	if way == null:
		return null
	var walker: FighterRig = FighterRig.new()
	walker.name = "WalkInAthlete"
	arena.add_child(walker)
	ArenaSetup.dress_like_blue(arena, walker)
	var stroll: VenueStroll = VenueStroll.create(
		arena, walker, way, way.warmup_start, way.warmup_facing, corner, "✕  STEP ON THE MAT"
	)
	stroll.bow_area = way.areas.get(VenueWalkway.MAT, Rect2()) as Rect2
	arena.fighter_a.hide()
	var finish: Callable = func() -> void:
		arena.fighter_a.show()
		walker.queue_free()
		stroll.queue_free()
		done.call()
	stroll.arrived.connect(finish, CONNECT_ONE_SHOT)
	stroll.skipped.connect(finish, CONNECT_ONE_SHOT)
	return stroll
