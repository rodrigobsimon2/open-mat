class_name FighterSeparation
extends RefCounted
## Original character-to-character cylinder collision recovered via REA/Ghidra:
## - Action starter `0x82ba8618` queries participant count (`vtable+0x18`):
##   - Single-fighter action (`count == 1`): enables body collision via
##     `0x82754e60(fighter->0xbf4, 1, ...)` (`model+0xd4 = 1`, `fighter+0x6c38 = 0`).
##   - Paired grappling action (`count >= 2`): disables body collision on both
##     fighters via `0x82754e60(fighter->0xbf4, 0, ...)` (`model+0xd4 = 0`) and
##     links them via `0x82ba15d0` (`fighter+0x6c38 = 1`, `fighter+0x6c40 = 16.0`
##     frames) so paired YANM tracks never push each other apart.
## - Per-frame solver `0x82d6bc68` (lines 763-872):
##   - Skips any pair sharing an active link (`fighter+0x6c38 != 0` and matching
##     link group `fighter+0x6c6c`).
##   - Otherwise resolves a single horizontal 2D cylinder overlap between the
##     characters' root/pelvis centers (`0x82d68ef0`) using radius `vtable+0x1c8`
##     (`0x82d691a8`, `DAT_8333aa0c = 40.0 cm` = 0.40 m), vertical gate `100.0 cm`
##     (`1.0 m`), and priority share `0x82d671b0` (`0.5` for equal-priority
##     fighters, `1.0` for lower-priority referee against fighters).
## Example: FighterSeparation.resolve(arena.fighter_a, arena.fighter_b, standing)

## Default standing cylinder radius from `0x82d691a8` (`DAT_8333aa0c = 40.0 cm`).
const BODY_RADIUS_M: float = 0.40
## Vertical gate from `0x82d6bc68` (`dVar35 = 100.0 cm`).
const VERTICAL_LIMIT_M: float = 1.00
## Equal priority share (`dVar43 = 0.5` in `0x82d6bc68` when `prio_a == prio_b`).
const EQUAL_PRIORITY_SHARE: float = 0.5
## Lower priority share (`local_440 = 1.0` in `0x82d6bc68` when `prio_ref < prio_fighter`).
const LOWER_PRIORITY_SHARE: float = 1.0


static func center_for(rig: FighterRig) -> Vector3:
	## Character collision center (`0x82d68ef0`: root/pelvis world position).
	return rig.get_pelvis_world_position()


static func cylinder_push(
	first_center: Vector3, second_center: Vector3, radius_sum: float = BODY_RADIUS_M * 2.0
) -> Vector3:
	## Horizontal 2D push vector from `0x82d6bc68` lines 843-854:
	## `((radius_sum - dist) / dist) * (first_xz - second_xz)` when `dist < radius_sum`
	## and `abs(first_y - second_y) < VERTICAL_LIMIT_M`.
	if absf(first_center.y - second_center.y) >= VERTICAL_LIMIT_M:
		return Vector3.ZERO
	var dx: float = first_center.x - second_center.x
	var dz: float = first_center.z - second_center.z
	var dist: float = Vector2(dx, dz).length()
	if dist >= radius_sum:
		return Vector3.ZERO
	if dist < 0.0001:
		return Vector3(radius_sum, 0.0, 0.0)
	var factor: float = (radius_sum - dist) / dist
	return Vector3(dx * factor, 0.0, dz * factor)


static func resolve(
	first: FighterRig, second: FighterRig, unlinked: bool, max_step_m: float = INF
) -> float:
	## Push unlinked fighters apart with equal priority share (0.5 each);
	## when linked in a paired grappling move (`unlinked == false`), collision is
	## disabled (`0x82ba8618` -> `0x82754e60(model, 0)` and `0x82d6bc68` line 798).
	if not unlinked:
		return 0.0
	## max_step_m caps the move of one frame (prototype: after the bout the
	## winner stands up inside the loser's cylinder and was shoved 28 cm in one
	## frame, measured 29/11/2026; the original's own easing there is not read).
	var push: Vector3 = cylinder_push(center_for(first), center_for(second)).limit_length(
		max_step_m
	)
	if push == Vector3.ZERO:
		return 0.0
	var half: Vector3 = push * EQUAL_PRIORITY_SHARE
	first.global_position += half
	second.global_position -= half
	return push.length()


static func push_referee(
	referee: Node3D, referee_rig: FighterRig, fighters: Array[FighterRig]
) -> float:
	## Lower-priority character (`0x82d671b0`, share = 1.0): only the referee is
	## displaced out of each fighter's cylinder (`0x82d6bc68` lines 805-854).
	var moved: float = 0.0
	var own: Vector3 = center_for(referee_rig)
	for fighter: FighterRig in fighters:
		for point: Vector3 in [
			fighter.get_pelvis_world_position(), fighter.get_head_world_position()
		]:
			var push: Vector3 = cylinder_push(own, point) * LOWER_PRIORITY_SHARE
			if push != Vector3.ZERO:
				referee.global_position += push
				own += push
				moved += push.length()
	return moved
