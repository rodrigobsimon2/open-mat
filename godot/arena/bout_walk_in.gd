class_name BoutWalkIn
extends RefCounted
## Career walk-in before the bout presentation (operator, 09/12/2026): the
## blue athlete starts a few steps from the mat (VenueWalkway.near_start; until 18/12/2026
## in the warm-up area: "estou tendo que andar muito para lutar") and walks with LS to his
## corner of the mat in play; ✕ in the ring (or ○ anywhere) hands over to
## BoutIntro. The fighter himself walks: in FighterRig.Mode.WALK the arena
## does not hold him inside the mat.
## Example: BoutWalkIn.start(arena, blue_spot, intro._after_walk_in)


static func start(arena: GrapplingArena, corner: Vector2, done: Callable) -> VenueStroll:
	## The stroll, or null where the venue has no walkway (the UFC BJJ bowl).
	var way: VenueWalkway = VenueWalkway.for_rules(arena.event_rules())
	if way == null:
		return null
	var walker: FighterRig = arena.fighter_a
	var on_mat: Transform3D = walker.transform
	var from: Vector2 = way.near_start(corner)  # a few steps from the mat, not the warm-up area
	var facing: Vector2 = (corner - from).normalized() if from != way.warmup_start else way.warmup_facing
	var stroll: VenueStroll = VenueStroll.create(
		arena, walker, way, from, facing, corner, "✕  STEP ON THE MAT"
	)
	stroll.bow_area = way.areas.get(VenueWalkway.MAT, Rect2()) as Rect2
	stroll.target_area = stroll.bow_area  # no ring on the floor: the prompt shows once he is on the mat
	var mat: String = arena.event_rules().mat_label
	var errand: String = LocalText.message("FIGHT ON %s") % mat if not mat.is_empty() else LocalText.label("STEP ON THE MAT")
	ArenaQuests.install(stroll, stroll).add(errand, func() -> Vector2: return corner, Callable(), stroll.skip)  # which mat, and the way to it
	var finish: Callable = func() -> void:
		walker.mode = FighterRig.Mode.GRAPPLE
		walker.transform = on_mat
		walker.anim_player.speed_scale = 1.0
		stroll.queue_free()
		done.call()
	stroll.arrived.connect(finish, CONNECT_ONE_SHOT)
	stroll.skipped.connect(finish, CONNECT_ONE_SHOT)
	return stroll
