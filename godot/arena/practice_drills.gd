class_name PracticeDrills
extends RefCounted
## The way a Learn to Play lesson is put on the mat (the lessons themselves
## are PracticeLessons.TABLE). Since 03/12/2026 (operator: "os
## modelos 3d só caem na posição... faça uma transição de tela limpa e que eles
## comecem sempre do centro da arena") a lesson starts as a broadcast cut:
## the pair is posed in the lesson's position with no blend from the previous
## one, moved to the centre of the arena and shown from behind a black card
## with the lesson's name (the arena's round cut).
## Example: PracticeDrills.stage(arena, "GROUND_MOUNT", false, 1.0, "Mount")

static func stage(
	arena: GrapplingArena, state: String, blue_bottom: bool, distance_m: float, caption: String, cut: bool = true
) -> void:
	## Fresh bout in `state` at the centre of the arena, as a cut. `cut` false sets the
	## position again with no black card, the bodies blending into place (the academy's
	## drill, operator 17/12/2026: "não entre em tela preta dizendo rep 1/3").
	arena.reset_bout()
	arena.grapple_anchor.global_transform = Transform3D.IDENTITY
	arena.blue_track = "B" if blue_bottom else "A"
	if state != "NEUTRAL":
		arena._enter_idle_state(state)
	else:
		set_distance(arena, distance_m)
	if not cut:
		return
	cut_pose(arena)
	center_pair(arena)
	ArenaHud.round_cut(arena, caption.to_upper())


static func set_distance(arena: GrapplingArena, distance_m: float) -> void:
	## Standing apart: Red's stance (track B) is authored 1 m ahead of Blue.
	arena.fighter_b.position.z += distance_m - StandingEntry.DEFENDER_IDLE_GAP_M
	arena.stand_dist_m = distance_m


static func cut_pose(arena: GrapplingArena) -> void:
	## No blend from the previous lesson: the bodies do not travel into place.
	for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
		fighter.pose_blend.duration = 0.0
		fighter.advance_pose(0.0)


static func center_pair(arena: GrapplingArena) -> Vector2:
	## Moves the pair so its middle is the centre of the arena; returns the shift.
	var middle: Vector2 = IbjjfAreaExit.pair_center(arena._pair_landmarks())
	arena.grapple_anchor.global_position -= Vector3(middle.x, 0.0, middle.y)
	return middle
