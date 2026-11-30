class_name GripPoints
extends RefCounted
## Original grip IK: clip events 225 {a = limb, b = own point, c = partner
## point} attach a limb to a point of the partner's body, 250 to the fighter's
## own body; 226/251 {a = limb} release it (REA 0x82c2d700 -> 0x82d81370, blend
## 15 frames, DAT_8333ab78; recorte limb_ik_probe). Points are the 175 records of
## static_x sys/cost (tools/export_grip_points.py): an offset in centimetres in
## a ragdoll bone's frame. Mirrored clips swap limbs 0<->1 and 2<->3 and toggle
## the last digit of the point ids (0x82e16eb0).
## Frame check (30/11/2026): on the paired holds the own point lands 2-9 cm from
## the partner's (rear naked choke, guard armbar, collar tie, north-south) with
## the offset read as (x, -y, -z) in the Bip bone's frame; every other axis
## order measured worse on all 69 events.
## Example: GripPoints.active(rig.current_clip(), rig.current_position() * 60.0)

const POINTS_PATH: String = "res://assets/fighters/grip_points.json"
const ATTACH_EVENTS: Array[int] = [225, 250]
const RELEASE_EVENTS: Array[int] = [226, 251]
const SELF_EVENT: int = 250
const BLEND_FRAMES: float = 15.0
## Limb chains in the original's limb order: 0 right arm, 1 left arm,
## 2 right leg, 3 left leg (events: limb 0 uses point 40, a right-hand point).
const LIMB_CHAINS: Array = [
	["Bip R UpperArm", "Bip R Forearm", "Bip R Hand"],
	["Bip L UpperArm", "Bip L Forearm", "Bip L Hand"],
	["Bip R Thigh", "Bip R Calf", "Bip R Foot"],
	["Bip L Thigh", "Bip L Calf", "Bip L Foot"],
]
const MIRRORED_LIMB: PackedInt32Array = [1, 0, 3, 2]

static var _points: Dictionary = {}


class Grip:
	extends RefCounted
	## One limb held on a point: weight 0..1 over BLEND_FRAMES.
	var limb: int
	var own_point: int
	var target_point: int
	var on_self: bool
	var weight: float


static func point(id: int) -> Dictionary:
	## {"bone", "offset_m"} or {} when the id is not in sys/cost.
	if _points.is_empty():
		var table: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(POINTS_PATH))
		_points = table.get("points", {}) as Dictionary
	return _points.get(str(id), {}) as Dictionary


static func mirror_id(id: int) -> int:
	## 0x82e16eb0: ids ending in 0 or 1 swap sides. Example: mirror_id(860) -> 861.
	if id < 0 or id % 10 > 1:
		return id
	return id + 1 if id % 10 == 0 else id - 1


static func world_point(rig: FighterRig, id: int) -> Vector3:
	## The point on `rig` in world space (Vector3.INF when unknown).
	var entry: Dictionary = point(id)
	if entry.is_empty():
		return Vector3.INF
	var skeleton: Skeleton3D = rig.skeleton
	var bone: int = skeleton.find_bone(str(entry["bone"]))
	if bone < 0:
		return Vector3.INF
	var offset: Array = entry["offset_m"]
	var local: Vector3 = Vector3(float(offset[0]), -float(offset[1]), -float(offset[2]))
	return skeleton.global_transform * skeleton.get_bone_global_pose(bone) * local


static func active(clip: String, frame: float) -> Array[Grip]:
	## Grips of `clip` at `frame`, weighted by the 15-frame blend in and out.
	var mirrored: bool = clip.begins_with("mirror/")
	var held: Dictionary = {}
	for event: Dictionary in AnimationCycle.events_for(clip):
		var at: float = float(event["frame"])
		if at > frame:
			continue
		var kind: int = int(event["kind"])
		var limb: int = int(event["a"]) % 100
		if int(event["a"]) / 100 == 1 or limb < 0 or limb > 3:
			continue
		if mirrored:
			limb = MIRRORED_LIMB[limb]
		if kind in ATTACH_EVENTS:
			held[limb] = _grip(limb, event, mirrored, clampf((frame - at) / BLEND_FRAMES, 0.0, 1.0))
		elif kind in RELEASE_EVENTS and held.has(limb):
			var grip: Grip = held[limb]
			grip.weight = minf(grip.weight, clampf(1.0 - (frame - at) / BLEND_FRAMES, 0.0, 1.0))
	var grips: Array[Grip] = []
	for grip: Grip in held.values():
		if grip.weight > 0.0:
			grips.append(grip)
	return grips


static func _grip(limb: int, event: Dictionary, mirrored: bool, weight: float) -> Grip:
	var grip: Grip = Grip.new()
	grip.limb = limb
	grip.own_point = mirror_id(int(event["b"])) if mirrored else int(event["b"])
	grip.target_point = mirror_id(int(event["c"])) if mirrored else int(event["c"])
	grip.on_self = int(event["kind"]) == SELF_EVENT
	grip.weight = weight
	return grip
