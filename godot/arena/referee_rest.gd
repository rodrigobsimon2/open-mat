class_name RefereeRest
extends RefCounted
## What the referee does in the original's closing scenes when the scene has no more use for him. There
## he is taken off the stage, up and out of the picture, or is not in the scene at all; here he waits on
## the mat (operator 30/12/2026: "o juiz não pode simplesmente sumir, ao acabar coloque ele em idle").
## Example: RefereeRest.stay(referee)  # his clip ended: idle, where he stands

const SETTLE_SEC: float = 0.45
const STANCE: PackedStringArray = ["Bip L Thigh", "Bip R Thigh"]
## His hips never get this high, nor this far from the middle, while he is in a scene.
const OFF_STAGE_HIGH_M: float = 1.3
const OFF_STAGE_FAR_M: float = 9.0
## He goes to his idle this many frames before he is taken off.
const FRAMES_BEFORE: int = 6
## Where to wait in a scene of the winner alone (calibration): out of the winner's way, off the lens and
## not between the two, on one of these rings.
const RINGS_M: PackedFloat32Array = [2.2, 2.9, 3.6]
const PLACES: int = 24
const FROM_WINNER_M: float = 1.3
const FROM_CAMERA_M: float = 1.6
const FROM_SIGHT_M: float = 0.9
const LOOK_EVERY: int = 8


static func leaves_at(shot: CutsceneShot, cast: int) -> float:
	## The second of a shot at which someone is taken off the stage, INF if he stays to the end.
	## Example: leaves_at(CutsceneShot.of(360100), 2) -> 5.63
	var clip: Animation = shot.clips.get_animation(shot.clip(cast))
	var track: int = clip.find_track(NodePath("Skeleton3D:Bip"), Animation.TYPE_POSITION_3D)
	for frame: int in shot.positions.size():
		var hips: Vector3 = clip.position_track_interpolate(track, frame / CutsceneShot.FPS)
		if hips.y > OFF_STAGE_HIGH_M or Vector2(hips.x, hips.z).length() > OFF_STAGE_FAR_M:
			return maxi(frame - FRAMES_BEFORE, 0) / CutsceneShot.FPS
	return INF


static func stay(referee: Referee) -> void:
	## From the scene's clip to his own idle, on the same spot; from there he turns to where the
	## announcement is filmed from.
	var seen: Array[Transform3D] = referee.rig.snapshot_world_pose()
	var hips: Vector3 = referee.rig.get_bip_world_position()
	var side: Vector3 = (
		referee.rig.get_bone_world_position(STANCE[0])
		- referee.rig.get_bone_world_position(STANCE[1])
	)
	var front: Vector3 = side.cross(Vector3.UP)
	wait_at(referee, Vector2(hips.x, hips.z), Vector2(front.x, front.z))
	referee.rig.advance_pose(0.0)
	referee.rig.blend_from_world(seen, SETTLE_SEC)
	referee.stand_facing = Vector2.DOWN


static func wait_at(referee: Referee, spot: Vector2, facing: Vector2) -> void:
	## In idle on a spot of the mat, from this frame on.
	referee.rig.transform = Transform3D.IDENTITY
	HumanAssembler.carry_bounds(referee.rig, Vector3.ZERO)
	referee.rig.visible = true
	referee.place(spot, facing)
	referee.stand_at(spot, facing)


static func out_of_the_way(
	shot: CutsceneShot, winner: int, seconds: float, here: Vector2
) -> Vector2:
	## The spot nearest to `here` from which he is in nobody's way during a shot of the winner alone.
	var walk: PackedVector2Array = _floor_way(shot, winner, seconds)
	var lens: PackedVector2Array = []
	for step: int in walk.size():
		var at: Vector3 = shot.camera_at(step * LOOK_EVERY / CutsceneShot.FPS)[0]
		lens.append(Vector2(at.x, at.z))
	var best: Vector2 = here
	var least: float = INF
	for spot: Vector2 in _places(here):
		var cost: float = crowding(spot, walk, lens) * 100.0 + spot.distance_to(here)
		if cost < least:
			least = cost
			best = spot
	return best


static func crowding(spot: Vector2, walk: PackedVector2Array, lens: PackedVector2Array) -> float:
	## How much too near a spot is, in metres: 0.0 when he bothers neither the winner nor the picture.
	## Example: crowding(Vector2(3, 0), [Vector2.ZERO], [Vector2(0, 3)]) -> 0.0
	var worst: float = 0.0
	for step: int in walk.size():
		var sight: Vector2 = Geometry2D.get_closest_point_to_segment(spot, walk[step], lens[step])
		worst = maxf(worst, FROM_WINNER_M - spot.distance_to(walk[step]))
		worst = maxf(worst, FROM_CAMERA_M - spot.distance_to(lens[step]))
		worst = maxf(worst, FROM_SIGHT_M - spot.distance_to(sight))
	return worst


static func _places(here: Vector2) -> PackedVector2Array:
	var places: PackedVector2Array = [here]
	for ring: float in RINGS_M:
		for step: int in PLACES:
			var spot: Vector2 = Vector2.from_angle(TAU * step / PLACES) * ring
			if Referee.inside_area(spot):
				places.append(spot)
	return places


static func _floor_way(shot: CutsceneShot, cast: int, seconds: float) -> PackedVector2Array:
	var clip: Animation = shot.clips.get_animation(shot.clip(cast))
	var track: int = clip.find_track(NodePath("Skeleton3D:Bip"), Animation.TYPE_POSITION_3D)
	var way: PackedVector2Array = []
	for frame: int in range(0, int(minf(shot.seconds(), seconds) * CutsceneShot.FPS), LOOK_EVERY):
		var hips: Vector3 = clip.position_track_interpolate(track, frame / CutsceneShot.FPS)
		way.append(Vector2(hips.x, hips.z))
	return way
