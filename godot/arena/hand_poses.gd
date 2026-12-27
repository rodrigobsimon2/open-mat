class_name HandPoses
extends RefCounted
## Finger poses of the original game. The clips key no finger bone; clip event
## 52 names a pose per hand, {a = 1 left / 0 right, b = pose id, c = blend
## frames} (handler 0x82c1f6a8, REA hand_pose_probe 29/11/2026), and the poses
## are the l_handNNN / r_handNNN clips of sys/anim (tools/export_hand_poses.py).
## Observed: a new clip clears both hands before its own events are read
## (0x82c24420), mirrored clips swap the hands (fighter + 0x4c).
## Prototype parts: linear blend over the event's frames, and a short blend back
## to the rest hand when a clip names no pose.
## Example:
##   var hands: HandPoses = HandPoses.new(rig)
##   hands.apply(delta)  # every frame, after the pose was sampled

const POSES_PATH: String = "res://assets/fighters/hand_poses.json"
const EVENT_KIND: int = 52
const LEFT_EVENT_SIDE: int = 1
const RIGHT_EVENT_SIDE: int = 0
const NO_POSE: int = -1
## The hand follows the fingers the clip itself keys (ClipFingers), not a pose of the original.
const CLIP_POSE: int = -2
const REST_BLEND_SEC: float = 0.15
## Adaptation, not the original (operator 29/11/2026: "it is grappling, not
## striking; the hands are always closed"): the original's default hand is the
## striking fist, pose 2 (knuckles curled 101 degrees, named by 878 of the clip
## events). Open Mat shows the relaxed open hand, pose 1 (21 degrees), instead.
const GRAPPLING_POSE_FOR: Dictionary = {2: 1}
const FINGER_BONES: PackedStringArray = [
	"Finger0",
	"Finger01",
	"Finger02",
	"Finger1",
	"Finger11",
	"Finger12",
	"Finger2",
	"Finger21",
	"Finger22",
	"Finger3",
	"Finger31",
	"Finger32",
	"Finger4",
	"Finger41",
	"Finger42",
]

static var _table: Dictionary = {}
## The original striking fist (knuckles curled 101 degrees): the hand closed on a bar.
const FIST_POSE: int = 2

var rig: FighterRig
## A pose both hands keep whatever the clip names (the strength gym's barbell and
## kettlebell, GymSession); NO_POSE follows the clip's events.
var held_pose: int = NO_POSE
var left: Hand
var right: Hand
var _clip_fingers: ClipFingers


class Hand:
	extends RefCounted
	var side: String
	var bones: PackedInt32Array = PackedInt32Array()
	var rest: Array[Quaternion] = []
	var shown: Array[Quaternion] = []
	var from: Array[Quaternion] = []
	var to: Array[Quaternion] = []
	var pose_id: int = NO_POSE
	var blend_sec: float = 0.0
	var elapsed: float = 0.0


func _init(owner: FighterRig) -> void:
	rig = owner
	left = _make_hand("L")
	right = _make_hand("R")
	_clip_fingers = ClipFingers.new(rig.skeleton)


static func event_side(side: String, mirrored: bool) -> int:
	## The event's `a` value that addresses this hand of this clip.
	## Example: event_side("L", false) -> 1
	var is_left: bool = (side == "L") != mirrored
	return LEFT_EVENT_SIDE if is_left else RIGHT_EVENT_SIDE


static func pose_event(events: Array, frame: float, side_value: int) -> Dictionary:
	## The latest hand pose event of that side at `frame`; {} when none applies.
	## Example: pose_event([{kind = 52, frame = 0, a = 1, b = 25, c = 10}], 3.0, 1).b -> 25
	var found: Dictionary = {}
	for event: Dictionary in events:
		if int(event["kind"]) != EVENT_KIND or int(event["a"]) != side_value:
			continue
		if (
			float(event["frame"]) <= frame
			and (found.is_empty() or event["frame"] >= found["frame"])
		):
			found = event
	return found


static func grappling_pose(original_id: int) -> int:
	## The pose shown for an original pose id. Example: grappling_pose(2) -> 1
	return int(GRAPPLING_POSE_FOR.get(original_id, original_id))


static func pose(side: String, pose_id: int) -> Dictionary:
	## Bone name -> Quaternion for one original pose; {} when the id is unknown.
	_load_table()
	return (_table.get(side, {}) as Dictionary).get(pose_id, {}) as Dictionary


func apply(delta: float) -> void:
	var clip: String = rig.current_clip()
	var events: Array = AnimationCycle.events_for(clip)
	var frame: float = rig.current_position() * 60.0
	var mirrored: bool = clip.begins_with("mirror/")
	if held_pose == NO_POSE and ClipFingers.keyed(clip):
		_follow_clip(clip, mirrored, delta)
		return
	for hand: Hand in [left, right]:
		var event: Dictionary = pose_event(events, frame, event_side(hand.side, mirrored))
		var wanted: int = grappling_pose(int(event["b"])) if not event.is_empty() else NO_POSE
		if held_pose != NO_POSE:
			wanted = held_pose
		if wanted != hand.pose_id:
			_retarget(hand, wanted, float(event.get("c", 0)) / 60.0)
		_show(hand, delta)


func _follow_clip(clip: String, mirrored: bool, delta: float) -> void:
	var animation: Animation = rig.anim_player.get_animation(clip)
	for hand: Hand in [left, right]:
		if hand.pose_id != CLIP_POSE:
			_retarget(hand, CLIP_POSE, REST_BLEND_SEC)
		var names: Array[String] = []
		for index: int in hand.bones.size():
			names.append(rig.skeleton.get_bone_name(hand.bones[index]))
		var turns: Array[Quaternion] = _clip_fingers.at(animation, names, rig.current_position(), mirrored)
		if turns.size() == hand.to.size():
			hand.to = turns
		_show(hand, delta)


func _retarget(hand: Hand, pose_id: int, blend_sec: float) -> void:
	var target: Dictionary = pose(hand.side, pose_id)
	hand.pose_id = pose_id
	hand.from = hand.shown.duplicate()
	hand.elapsed = 0.0
	hand.blend_sec = blend_sec if not target.is_empty() else REST_BLEND_SEC
	for index: int in range(hand.bones.size()):
		var name: String = "Bip %s %s" % [hand.side, FINGER_BONES[index]]
		hand.to[index] = target.get(name, hand.rest[index])


func _show(hand: Hand, delta: float) -> void:
	## Fingers are helper bones, reset to rest every frame: write them each time.
	hand.elapsed += maxf(delta, 0.0)
	var weight: float = 1.0 if hand.blend_sec <= 0.0 else minf(hand.elapsed / hand.blend_sec, 1.0)
	for index: int in range(hand.bones.size()):
		hand.shown[index] = hand.from[index].slerp(hand.to[index], weight)
		rig.skeleton.set_bone_pose_rotation(hand.bones[index], hand.shown[index])


func _make_hand(side: String) -> Hand:
	var hand: Hand = Hand.new()
	hand.side = side
	for bone: String in FINGER_BONES:
		var index: int = rig.skeleton.find_bone("Bip %s %s" % [side, bone])
		if index < 0:
			continue
		var rest: Quaternion = rig.skeleton.get_bone_rest(index).basis.get_rotation_quaternion()
		hand.bones.append(index)
		for list: Array[Quaternion] in [hand.rest, hand.shown, hand.from, hand.to]:
			list.append(rest)
	return hand


static func _load_table() -> void:
	if not _table.is_empty():
		return
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(POSES_PATH))
	if not parsed is Dictionary:
		push_error("HandPoses: unreadable %s; run tools/export_hand_poses.py" % POSES_PATH)
		_table = {"L": {}, "R": {}}
		return
	for side: String in ["L", "R"]:
		var poses: Dictionary = {}
		var source: Dictionary = ((parsed as Dictionary)["poses"] as Dictionary)[side]
		for id: String in source:
			var bones: Dictionary = {}
			for bone: String in source[id]:
				var q: Array = source[id][bone]
				bones[bone] = Quaternion(float(q[0]), float(q[1]), float(q[2]), float(q[3]))
			poses[int(id)] = bones
		_table[side] = poses
