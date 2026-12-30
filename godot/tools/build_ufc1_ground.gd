extends SceneTree
## Packs the ground pairs of EA Sports UFC (mobile, 2014), already on our skeleton and out of each
## other (tools/ant_bank, command `pairs`), into the library the arena installs (ExtraMotion).
## Operator 26/12/2026: "implementar tudo de chão do ufc mobile 1, inclusive sem atravessamentos
## visiveis".
## Example: godot --headless --path godot -s tools/build_ufc1_ground.gd -- $PWD/analysis/cache/ufc_mobile_1/ground
## A second path packs the pairs of any other game there, without the sounds, only to look at them
## (tools/capture_pair_clip.gd): … -- <folder>/pairs <folder>/pairs.res

const LIBRARY_PATH: String = ExtraMotion.UFC1_GROUND_PATH
## Every second frame of the 60 a second is keyed, the turns between are interpolated; all of them in
## the clips that are slowed down, whose keys end up further apart.
const KEY_EVERY: int = 2
const TRACKS: PackedStringArray = ["_A", "_B"]
const NUMBERS_PER_TURN: int = 4
## Ground sounds of the original's clips (FightSfx table, by how often its own transitions call each):
## a limb put down, a knee or the hips landing, a body dropped.
const LIMB_SOUND: int = 0
const LANDING_SOUND: int = 7
const DROP_SOUND: int = 1
const DROP_SPEED: float = 1.6
## Bone: [height at which it touches the mat, sound].
const TOUCHES: Dictionary = {
	"Bip L Foot": [0.10, LIMB_SOUND], "Bip R Foot": [0.10, LIMB_SOUND], "Bip L Hand": [0.07, LIMB_SOUND], "Bip R Hand": [0.07, LIMB_SOUND],
	"Bip L Calf": [0.10, LANDING_SOUND], "Bip R Calf": [0.10, LANDING_SOUND], "Bip Pelvis": [0.16, LANDING_SOUND], "Bip Spine1": [0.18, LANDING_SOUND],
}
const TOUCH_SPEED: float = 0.5
const HEARD_EVERY: float = 1.0 / 30.0
## Two sounds of the same fighter closer than this are one.
const SOUND_GAP_FRAMES: int = 8
## Pace. The bank moves in bursts: its quickest half second is at 2.0 m/s, mean of the joints, against
## 1.36 of the original's ground and 1.47 of BeJJ's (operator 29/12/2026: "As animações do UFC Mobile
## estão muito rápidas" and, with every clip only stretched as a whole, "ainda estão rapidas"). So every
## clip takes LEAST_STRETCH times as long and, on top of that, no stretch of it goes faster than
## TOP_SPEED. The ways between stages and the taps follow the meter: they are only held to the top
## speed. Calibration. The waits keep their time, and so does the simulation (assets/clip_lengths.json).
const TOP_SPEED: float = 0.9
const LEAST_STRETCH: float = 1.5
const PACED_EVERY: float = 1.0 / 30.0
## The speed is read over this many steps to each side, so the pace itself changes smoothly.
const PACED_OVER: int = 4
const KEPT_PARTS: PackedStringArray = ["_ENTER_", "_WIN_", "_STAGE_"]

var _bones: PackedStringArray = []
var _numbers: PackedFloat32Array = []
var _fps: float = 60.0
var _key_every: int = KEY_EVERY
var _slows: bool = false
var _skeleton: Skeleton3D


func _initialize() -> void:
	_build.call_deferred()


func _build() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.is_empty() or args.size() > 2:
		push_error("expected the output path of `ant_bank pairs`, without extension, and maybe a library to write, got %s" % args)
		quit(1)
		return
	_set_up()
	var library: AnimationLibrary = AnimationLibrary.new()
	_slows = args.size() == 1
	var clips: Array = _read_pairs(args[0], library)
	if args.size() > 1:
		quit(_save(library, args[1]))
		return
	_slow_down(clips, library)
	_finish(clips, library)


func _set_up() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	_skeleton = rig.skeleton


## Puts every pair of the file into `library` and says what it holds: [{name, frames, loop, ...}].
func _read_pairs(path: String, library: AnimationLibrary) -> Array:
	var source: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(path + ".json"))
	_numbers = FileAccess.get_file_as_bytes(path + ".f32").to_float32_array()
	_bones = PackedStringArray(source["bones"])
	_fps = float(source["fps"])
	for clip: Dictionary in source["clips"]:
		for fighter: int in TRACKS.size():
			library.add_animation(str(clip["name"]) + TRACKS[fighter], _animation(clip, fighter))
	return source["clips"]


func _finish(clips: Array, library: AnimationLibrary) -> void:
	var events: Dictionary = {}
	for clip: Dictionary in clips:
		for track: String in TRACKS:
			var name: String = str(clip["name"]) + track
			var animation: Animation = library.get_animation(name)
			var shown: Dictionary = {"loop": clip["loop"], "frames": animation.length * _fps + 1.0}
			events[name] = _events(shown) + _touches(animation, bool(clip["loop"]))
	_save_events(LIBRARY_PATH, "EA Sports UFC (mobile) 1.9.3786573, ufc_f2p.cba", events)
	quit(_save(library, LIBRARY_PATH))


func _slow_down(clips: Array, library: AnimationLibrary) -> void:
	for clip: Dictionary in clips:
		if bool(clip["loop"]):
			continue
		var name: String = clip["name"]
		var pair: Array[Animation] = []
		for track: String in TRACKS:
			pair.append(library.get_animation(name + track))
		var follows: bool = Array(KEPT_PARTS).any(func(part: String) -> bool: return part in name)
		var times: PackedFloat32Array = paced(_speeds(pair), 1.0 if follows else LEAST_STRETCH)
		print("pace\t%s\t%.2f s\t%.2f s" % [name, pair[0].length, times[-1]])
		for animation: Animation in pair:
			retime(animation, times)


static func paced(speeds: PackedFloat32Array, least: float) -> PackedFloat32Array:
	## The new second of each step of PACED_EVERY. A clip at half the top speed all along, with no
	## least stretch, stays as it is; one at twice the top speed takes twice as long.
	var times: PackedFloat32Array = [0.0]
	for step: int in speeds.size():
		var from: int = maxi(0, step - PACED_OVER)
		var near: Array = Array(speeds.slice(from, step + PACED_OVER + 1))
		var speed: float = near.reduce(func(sum: float, one: float) -> float: return sum + one)
		var stretch: float = maxf(least, speed / near.size() / TOP_SPEED)
		times.append(times[-1] + PACED_EVERY * stretch)
	return times


static func retime(animation: Animation, times: PackedFloat32Array) -> void:
	## The same movement at the new times. From the last key back, so none crosses the next.
	for track: int in animation.get_track_count():
		for key: int in range(animation.track_get_key_count(track) - 1, -1, -1):
			var time: float = _moved_to(times, animation.track_get_key_time(track, key))
			animation.track_set_key_time(track, key, time)
	animation.length = _moved_to(times, animation.length)


static func _moved_to(times: PackedFloat32Array, time: float) -> float:
	var at: float = clampf(time / PACED_EVERY, 0.0, times.size() - 1.0)
	var step: int = mini(int(at), times.size() - 2)
	return lerpf(times[step], times[step + 1], at - step)


## Metres a second of the joints PoseFit compares, both fighters, at each step of the clip.
func _speeds(pair: Array[Animation]) -> PackedFloat32Array:
	var speeds: PackedFloat32Array = []
	speeds.resize(ceili(pair[0].length / PACED_EVERY - 0.01))
	for animation: Animation in pair:
		var before: PackedVector3Array = _joints(animation, 0.0)
		for step: int in speeds.size():
			var now: PackedVector3Array = _joints(animation, (step + 1) * PACED_EVERY)
			for joint: int in now.size():
				var moved: float = now[joint].distance_to(before[joint])
				speeds[step] += moved / PACED_EVERY / now.size() / pair.size()
			before = now
	return speeds


func _joints(animation: Animation, time: float) -> PackedVector3Array:
	_pose(animation, time)
	var joints: PackedVector3Array = []
	for bone: String in PoseFit.BONES:
		joints.append(_skeleton.get_bone_global_pose(_skeleton.find_bone(bone)).origin)
	return joints


static func _save(library: AnimationLibrary, path: String) -> Error:
	print("%d clips in %s" % [library.get_animation_list().size(), path])
	return ResourceSaver.save(library, path, ResourceSaver.FLAG_COMPRESS)


static func _save_events(library_path: String, source: String, events: Dictionary) -> void:
	var file: FileAccess = FileAccess.open(library_path.get_basename() + ".json", FileAccess.WRITE)
	file.store_string(JSON.stringify({"source": source, "events": events}, "", true) + "\n")


## A move hands over to the next technique in its last CHAIN_SHARE, like the original's.
static func _events(clip: Dictionary) -> Array[Dictionary]:
	if bool(clip["loop"]):
		return []
	var frame: int = roundi((float(clip["frames"]) - 1.0) * UfcGround.CHAIN_FROM)
	return [{"kind": ChainWindow.CHAIN_EVENT, "frame": frame, "a": 0, "b": 0, "c": 0}]


## Sound events where a limb or the body comes down on the mat.
func _touches(animation: Animation, looped: bool) -> Array[Dictionary]:
	var events: Array[Dictionary] = []
	if looped:
		return events
	var before: Dictionary = {}
	var last: int = -SOUND_GAP_FRAMES
	for step: int in int(animation.length / HEARD_EVERY):
		var heights: Dictionary = _heights(animation, step * HEARD_EVERY)
		var frame: int = roundi(step * HEARD_EVERY * ChainWindow.FRAMES_PER_SECOND)
		var sound: int = _heard(before, heights)
		before = heights
		if sound >= 0 and frame - last >= SOUND_GAP_FRAMES:
			events.append({"kind": FightSfx.SOUND_EVENT_KIND, "frame": frame, "a": sound, "b": 0, "c": 0})
			last = frame
	return events


static func _heard(before: Dictionary, now: Dictionary) -> int:
	var heard: int = -1
	for bone: String in before:
		var touch: Array = TOUCHES[bone]
		var speed: float = (float(before[bone]) - float(now[bone])) / HEARD_EVERY
		if float(before[bone]) > touch[0] and float(now[bone]) <= touch[0] and speed > TOUCH_SPEED:
			heard = maxi(heard, DROP_SOUND if touch[1] == LANDING_SOUND and speed > DROP_SPEED else touch[1])
	return heard


func _heights(animation: Animation, time: float) -> Dictionary:
	_pose(animation, time)
	var heights: Dictionary = {}
	for bone: String in TOUCHES:
		heights[bone] = (_skeleton.global_transform * _skeleton.get_bone_global_pose(_skeleton.find_bone(bone))).origin.y
	return heights


func _pose(animation: Animation, time: float) -> void:
	for track: int in animation.get_track_count():
		var bone: int = _skeleton.find_bone(animation.track_get_path(track).get_subname(0))
		if animation.track_get_type(track) == Animation.TYPE_ROTATION_3D:
			_skeleton.set_bone_pose_rotation(bone, animation.rotation_track_interpolate(track, time))
		else:
			_skeleton.set_bone_pose_position(bone, animation.position_track_interpolate(track, time))


func _animation(clip: Dictionary, fighter: int) -> Animation:
	_key_every = 1 if _slows and not bool(clip["loop"]) else KEY_EVERY
	var frames: int = int(clip["frames"])
	var stride: int = 3 + NUMBERS_PER_TURN * _bones.size()
	var first: int = int(clip["first"]) + fighter * frames * stride
	var animation: Animation = Animation.new()
	animation.length = (frames - 1) / _fps
	var place: int = _track(animation, Animation.TYPE_POSITION_3D, "Bip")
	for frame: int in _keyed(frames):
		var at: int = first + frame * stride
		animation.position_track_insert_key(place, frame / _fps, Vector3(_numbers[at], _numbers[at + 1], _numbers[at + 2]))
	for bone: int in _bones.size():
		_key_turns(animation, bone, first + 3 + NUMBERS_PER_TURN * bone, stride, frames)
	_key_still(animation)
	if "Bip Pelvis" not in _bones:
		_key_pelvis(animation)
	return animation


func _key_turns(animation: Animation, bone: int, first: int, stride: int, frames: int) -> void:
	var track: int = _track(animation, Animation.TYPE_ROTATION_3D, _bones[bone])
	for frame: int in _keyed(frames):
		var at: int = first + frame * stride
		var turn: Quaternion = Quaternion(_numbers[at], _numbers[at + 1], _numbers[at + 2], _numbers[at + 3])
		animation.rotation_track_insert_key(track, frame / _fps, turn.normalized())


func _keyed(frames: int) -> PackedInt32Array:
	var keyed: PackedInt32Array = PackedInt32Array(range(0, frames, _key_every))
	if keyed[keyed.size() - 1] != frames - 1:
		keyed.append(frames - 1)
	return keyed


static func _track(animation: Animation, type: Animation.TrackType, bone: String) -> int:
	var track: int = animation.add_track(type)
	animation.track_set_path(track, NodePath("Skeleton3D:" + bone))
	return track


## Our pelvis hangs rigid from "Bip", which carries the hips. LiveMirror reads its track to know a
## clip was sampled: without one, a mirrored clip was shown unmirrored.
func _key_pelvis(animation: Animation) -> void:
	var rest: Quaternion = _skeleton.get_bone_rest(_skeleton.find_bone("Bip Pelvis")).basis.get_rotation_quaternion()
	animation.rotation_track_insert_key(_track(animation, Animation.TYPE_ROTATION_3D, "Bip Pelvis"), 0.0, rest)


## The root stays where the pair is placed, as in the original's paired clips.
static func _key_still(animation: Animation) -> void:
	animation.position_track_insert_key(_track(animation, Animation.TYPE_POSITION_3D, "null"), 0.0, Vector3.ZERO)
	animation.rotation_track_insert_key(_track(animation, Animation.TYPE_ROTATION_3D, "null"), 0.0, Quaternion.IDENTITY)
