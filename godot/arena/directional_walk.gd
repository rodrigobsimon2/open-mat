class_name DirectionalWalk
extends RefCounted
## Standing walk with the original eight-direction cycles (navigation.mpc
## A/K100_00..07, sys/acno 1012-1019 = WALK), blended as the original does
## (docs/locomocao_papeis_xenon.md):
## - 0x82d7b590 / 0x82d7ab48: sector i = int(angle * 4 / PI) & 7, clips i and
##   (i + 1) & 7, fraction t inside the 45 degree sector;
## - 0x82e47bf8: t eased by 0.5 * (2t)^3 below one half, mirrored above.
## Measured on the rig (28/11/2026): _00 walks forward (+Z), _02 to -X, _04 back,
## _06 to +X, at 1.33-1.54 m/s; the loop window is frames 0..45 (YATR 0/1).
## The cycles carry their travel in the Bip track: here the body is moved by
## that speed and the pose keeps only the sway around it.
## Prototype parts: the fade between the idle and the walk (the original group
## weights, 0x82b9d1e0, are not traced) and scaling the cycle by stick tilt.
## Example:
##   var walk: DirectionalWalk = DirectionalWalk.new(rig, ["AA000_00_A"])
##   rig.walk_layer = walk
##   rig.global_position += walk.advance(world_direction, strength, delta)

const FIGHTER_CLIP_FORMAT: String = "AK100_%02d_A"
## Loop windows (YATR 0/1): fighters' AK100 frames 0..45, referee's JA050 0..50.
const FIGHTER_CYCLE_SEC: float = 45.0 / 60.0
const DIRECTIONS: int = 8
const FADE_SEC: float = 0.2
## How fast the walk direction swings to a new one: 8 sectors are a full turn,
## so 8 per second is 360 degrees per second (a reversal takes half a second;
## at 16 the feet still moved 17 cm in a frame, at 8 they stay under 13).
const AIM_SECTORS_PER_SEC: float = 8.0
const ROOT_BONE: String = "Bip"

var rig: FighterRig
## The walk only layers over these standing clips of the rig.
var base_clips: PackedStringArray
var cycle_sec: float = FIGHTER_CYCLE_SEC
var weight: float = 0.0
## Share of the last intended step the body really made (1 = free, 0 = held by
## the opponent's body): he does not march on the spot against him.
var traction: float = 1.0
var cycle_time: float = 0.0
var first_clip: int = 0
var second_clip: int = 1
var fraction: float = 0.0
var _clips: Array[WalkClip] = []
var _root_bone: int = -1
var _driven: bool = false
var _sector: float = 0.0
var _was_moving: bool = false


class WalkClip:
	extends RefCounted
	## One direction: its animation, bone tracks and steady travel speed.
	var animation: Animation
	var bones: PackedInt32Array = PackedInt32Array()
	var rotation_tracks: PackedInt32Array = PackedInt32Array()
	var root_position_track: int = -1
	## Root-bone space, m/s (X/Z; forward = +Z).
	var velocity: Vector3 = Vector3.ZERO


func _init(
	owner: FighterRig,
	standing_clips: PackedStringArray,
	clip_format: String = FIGHTER_CLIP_FORMAT,
	loop_sec: float = FIGHTER_CYCLE_SEC
) -> void:
	rig = owner
	base_clips = standing_clips
	cycle_sec = loop_sec
	_root_bone = rig.skeleton.find_bone(ROOT_BONE)
	for direction: int in range(DIRECTIONS):
		var name: String = clip_format % direction
		if not rig.has_clip(name):
			push_error("DirectionalWalk: clip %s missing from the rig's libraries" % name)
			_clips.clear()
			return
		_clips.append(_read_clip(rig.anim_player.get_animation(name)))


static func sector_of(local_direction: Vector2) -> float:
	## Direction as a position among the eight clips: 0 = ahead, 2 = his right
	## side clip ... up to 8 (exclusive). Example: sector_of(Vector2(0, 1)) -> 0.0
	return fposmod(-atan2(local_direction.x, local_direction.y) * 4.0 / PI, 8.0)


static func sector_mix(local_direction: Vector2) -> Vector3:
	## Clip pair and eased fraction for a direction in the fighter's own frame
	## (x = his left, y = forward). Returns (first clip, second clip, fraction).
	## Example: sector_mix(Vector2(0, 1)) -> (0, 1, 0): straight ahead, AK100_00.
	return mix_at(sector_of(local_direction))


static func mix_at(sector: float) -> Vector3:
	## (first clip, second clip, eased fraction) at a position among the clips.
	var first: int = int(sector) & 7
	return Vector3(first, (first + 1) & 7, ease_fraction(sector - floorf(sector)))


static func turned_sector(current: float, wanted: float, max_step: float) -> float:
	## `current` moved towards `wanted` the short way round the eight clips, by
	## at most `max_step`. Example: turned_sector(7.5, 0.5, 0.4) -> 7.9
	var difference: float = fposmod(wanted - current + 4.0, 8.0) - 4.0
	return fposmod(current + clampf(difference, -max_step, max_step), 8.0)


static func ease_fraction(t: float) -> float:
	## The original cubic inside a sector (0x82e47bf8). Example: 0.25 -> 0.0625
	if t < 0.5:
		return 0.5 * pow(2.0 * t, 3.0)
	return 1.0 - 0.5 * pow(2.0 - 2.0 * t, 3.0)


func ready() -> bool:
	return _clips.size() == DIRECTIONS and _root_bone >= 0


func moving() -> bool:
	return weight > 0.001


func advance(world_direction: Vector3, strength: float, delta: float) -> Vector3:
	## Step the cycle towards `world_direction` (zero = stop) and return this
	## frame's world displacement of the body.
	_driven = true
	if not ready() or delta <= 0.0:
		return Vector3.ZERO
	var walking: bool = strength > 0.0 and world_direction.length() > 0.001
	weight = move_toward(weight, traction if walking else 0.0, delta / FADE_SEC)
	if not moving():
		cycle_time = 0.0
		_was_moving = false
		return Vector3.ZERO
	if walking:
		_aim(world_direction, delta)
	_was_moving = true
	var rate: float = strength if walking else 1.0
	cycle_time = fposmod(cycle_time + delta * rate, cycle_sec)
	return _frame_basis() * _blended_velocity() * (weight * rate * delta)


func apply(delta: float) -> void:
	## Called by FighterRig.advance_pose after the idle was sampled.
	if not rig.current_clip() in base_clips:
		weight = 0.0  # a grappling clip took over: nothing to layer
		return
	if not _driven:
		advance(Vector3.ZERO, 0.0, delta)  # nobody steered this frame: fade out
	_driven = false
	if not ready() or not moving():
		return
	var skeleton: Skeleton3D = rig.skeleton
	var a: WalkClip = _clips[first_clip]
	var b: WalkClip = _clips[second_clip]
	for index: int in range(a.bones.size()):
		var bone: int = a.bones[index]
		var walked: Quaternion = (
			a
			. animation
			. rotation_track_interpolate(a.rotation_tracks[index], cycle_time)
			. slerp(
				b.animation.rotation_track_interpolate(b.rotation_tracks[index], cycle_time),
				fraction
			)
		)
		skeleton.set_bone_pose_rotation(
			bone, skeleton.get_bone_pose_rotation(bone).slerp(walked, weight)
		)
	var root: Vector3 = _in_place(a).lerp(_in_place(b), fraction)
	skeleton.set_bone_pose_position(
		_root_bone, skeleton.get_bone_pose_position(_root_bone).lerp(root, weight)
	)


func speed_towards(world_direction: Vector3) -> float:
	## Steady speed of the blended cycle in that direction (m/s).
	if not ready() or world_direction.length() < 0.001:
		return 0.0
	var mix: Vector3 = sector_mix(_local(world_direction))
	return _clips[int(mix.x)].velocity.lerp(_clips[int(mix.y)].velocity, mix.z).length()


func _aim(world_direction: Vector3, delta: float) -> void:
	## The walk direction swings round to the stick's instead of switching: a
	## change from "back" to a diagonal swapped the clip pair in one frame and
	## both feet jumped 61 cm (measured 29/11/2026). From a standstill it starts
	## in the asked direction at once. Prototype rate; the original's is not read.
	var wanted: float = sector_of(_local(world_direction))
	_sector = (
		turned_sector(_sector, wanted, AIM_SECTORS_PER_SEC * delta) if _was_moving else wanted
	)
	var mix: Vector3 = mix_at(_sector)
	first_clip = int(mix.x)
	second_clip = int(mix.y)
	fraction = mix.z


func _local(world_direction: Vector3) -> Vector2:
	var local: Vector3 = _frame_basis().inverse() * world_direction
	return Vector2(local.x, local.z)


func _frame_basis() -> Basis:
	## The root bone of the rig turns the red fighter's clips half a turn
	## (AA000_00_B): the walk is authored in that bone's space.
	var root_parent: int = rig.skeleton.get_bone_parent(_root_bone)
	var frame: Basis = rig.global_basis
	if root_parent >= 0:
		frame *= Basis(rig.skeleton.get_bone_pose_rotation(root_parent))
	return frame


func _blended_velocity() -> Vector3:
	return _clips[first_clip].velocity.lerp(_clips[second_clip].velocity, fraction)


func _in_place(clip: WalkClip) -> Vector3:
	var position: Vector3 = clip.animation.position_track_interpolate(
		clip.root_position_track, cycle_time
	)
	return position - clip.velocity * cycle_time


func _read_clip(animation: Animation) -> WalkClip:
	var clip: WalkClip = WalkClip.new()
	clip.animation = animation
	for track: int in range(animation.get_track_count()):
		var bone: int = rig.skeleton.find_bone(
			String(animation.track_get_path(track).get_subname(0))
		)
		if bone < 0 or bone == rig.skeleton.get_bone_parent(_root_bone):
			continue
		if animation.track_get_type(track) == Animation.TYPE_ROTATION_3D:
			clip.bones.append(bone)
			clip.rotation_tracks.append(track)
		elif bone == _root_bone and animation.track_get_type(track) == Animation.TYPE_POSITION_3D:
			clip.root_position_track = track
	var start: Vector3 = animation.position_track_interpolate(clip.root_position_track, 0.0)
	var end: Vector3 = animation.position_track_interpolate(clip.root_position_track, cycle_sec)
	clip.velocity = Vector3(end.x - start.x, 0.0, end.z - start.z) / cycle_sec
	return clip
