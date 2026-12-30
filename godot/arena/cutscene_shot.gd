class_name CutsceneShot
extends Resource
## One shot of the original's cutscenes (DAT/pms/pb), on our rig: a clip for each person, with where
## he stands in the arena inside it, and the camera frame by frame. The origin is the middle of the
## mat and +Z is where the announcement is filmed from. Made by tools/build_cutscenes.gd.
## Example: CutsceneShot.of(360000).camera_at(1.5) -> [position, target, lens in degrees]

const FOLDER: String = "res://assets/cutscenes/"
## The jumps of the celebrations fall as gravity asks at 30 frames a second (tools/pms_scene leaps: eight
## hops give 30 to 33, and no body falls faster than that), so 60 played everything at twice the speed.
const FPS: float = 30.0
## The camera that goes this far in a frame has cut: the frames around it are not blended.
const CUT_M: float = 0.4

@export var scene: int = 0
@export var clips: AnimationLibrary
@export var positions: PackedVector3Array
@export var targets: PackedVector3Array
@export var lenses: PackedFloat32Array
## The referee's hands on the fighters' wrists: {"hand", "cast", "side", "holds"}, with how much of a
## hold it is (0 to 1) at each frame.
@export var grips: Array[Dictionary] = []


static func path_of(id: int) -> String:
	## Example: path_of(360000) -> "res://assets/cutscenes/360000.res"
	return "%s%d.res" % [FOLDER, id]


static func of(id: int) -> CutsceneShot:
	return load(path_of(id)) as CutsceneShot


static func clip_name(id: int, cast: int) -> String:
	## Example: clip_name(360000, 1) -> "PB360000_1"
	return "PB%d_%d" % [id, cast]


static func is_scene_clip(clip: String) -> bool:
	## Its fingers are keyed in the clip itself (ClipFingers). Example: is_scene_clip("PB360000_1") -> true
	return clip.begins_with("PB3") and clip.length() == 10


func clip(cast: int) -> String:
	return clip_name(scene, cast)


func has_cast(cast: int) -> bool:
	return clips.has_animation(clip(cast))


func seconds() -> float:
	return (positions.size() - 1) / FPS


func cuts() -> PackedInt32Array:
	## The frames the picture jumps to. Example: scene 305200 -> [27, 28]
	var found: PackedInt32Array = []
	for frame: int in range(1, positions.size()):
		if positions[frame].distance_to(positions[frame - 1]) > CUT_M:
			found.append(frame)
	return found


func camera_at(sec: float) -> Array:
	## Position, target and lens at a moment, blended between frames except across a cut.
	var place: float = clampf(sec * FPS, 0.0, positions.size() - 1.0)
	var before: int = floori(place)
	var after: int = mini(before + 1, positions.size() - 1)
	var share: float = place - before
	if positions[before].distance_to(positions[after]) > CUT_M:
		share = 0.0
	return [
		positions[before].lerp(positions[after], share),
		targets[before].lerp(targets[after], share),
		lerpf(lenses[before], lenses[after], share),
	]


func reach() -> float:
	## How far from the middle the camera goes, on the floor. Example: 4.6
	var far: float = 0.0
	for at: Vector3 in positions:
		far = maxf(far, Vector2(at.x, at.z).length())
	return far
