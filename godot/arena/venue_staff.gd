class_name VenueStaff
extends Node3D
## People working a venue who stand where they are (operator, 10/12/2026:
## "tem de haver pessoas nessas tendas vendendo as coisas", and the Push
## Press BJJ reporter): HumanStaff persons breathing in the Mixamo Idle.
## Posts are given in the parent's space and filled when the node enters
## the tree, because a rig only poses there.
## Example:
##   var staff: VenueStaff = VenueStaff.create(venue)
##   staff.post("coach_3", Vector3(8.5, 0, -18.8), Vector2(0, 1))

const IDLE_CLIP: String = "MX_IDLE"
## What people with no clip of their own do, one after the other (operator 13/12/2026:
## "distribua elas tambem entre os npcs eles estao todos parados"): the Mixamo Idle and the
## Quaternius idle and talking loops.
const STANDING_CLIPS: PackedStringArray = ["UA_IDLE", "UA_TALK", "MX_IDLE", "UA_TALK"]
## Seconds between one person's idle and the next, so they do not sway as one.
const OUT_OF_STEP_SEC: float = 1.3
## What a person can carry in the right hand: Tripo asset, fitted size (m), where its bottom
## centre hangs from the hand bone (rig axes: +Y up, +Z in front, -X away from the body on
## the right side) and its tilt about X. It floated before the belly of a body with the arms
## down (operator 13/12/2026: "as pranchetas e cameras estao no ar, nao tem ninguem segurando
## elas"); centred on the wrist it then ran through the hand, the forearm and the hip (same
## day: "estão atravessando os npcs": 56-284 body vertices inside the clipboard, 164-918
## inside the camera). Now it hangs from the fingers on the outer side of the hand: no body
## vertex inside either in the clips of its row (run_venue_props_tests). "clips" are the idles
## of who carries it, the arm down: the clipboard hangs under the fist in Mixamo's Standing
## W/Briefcase Idle (operator 13/12/2026: "a prancheta pode utilizar essa animação").
const HAND_BONE: String = "Bip R Hand"
const CARRIED: Dictionary = {
	# The registration clipboard of the IBJJF staff, upright beside the leg, held by its top.
	"clipboard": {"asset": "props/registration-clipboard", "size": Vector3(0.025, 0.23, 0.32), "at": Vector3(-0.03, -0.30, 0.03), "tilt": 0.0, "heading": 0.0, "clips": ["MX_BRIEFCASE_IDLE"]},
	"dslr": {"asset": "props/photographer-camera", "size": Vector3(0.21, 0.245, 0.4), "at": Vector3(-0.10, -0.34, 0.08), "tilt": 0.45, "heading": 0.0, "clips": ["MX_IDLE", "UA_IDLE"]},
}


class Post:
	var person: String
	var at: Vector3
	var facing: Vector2
	var prop: String = ""
	var clip: String = IDLE_CLIP
	var in_gi: bool = false


## The event being built is in the gi; EventVenue sets it around the venue's build, and each
## post keeps it.
static var gi_event: bool = false

var posts: Array[Post] = []
var rigs: Array[FighterRig] = []
## [rig, prop node, CARRIED row] of every prop in a hand.
var _held: Array = []
## Seconds since the people were last posed.
var _waited: float = 0.0


static func create(parent: Node3D) -> VenueStaff:
	var staff: VenueStaff = VenueStaff.new()
	staff.name = "VenueStaff"
	parent.add_child(staff, true)
	return staff


func post(person: String, at: Vector3, facing: Vector2, prop: String = "", clip: String = "") -> void:
	## One person standing at `at` (feet on that floor), looking along `facing` (x, z),
	## carrying CARRIED[prop] if given and playing `clip` (a loop of MixamoMotion; none
	## given, the next of STANDING_CLIPS).
	## Example: post("press_1", spot, Vector2(0, -1), "dslr")
	var entry: Post = Post.new()
	entry.person = person
	entry.at = at
	entry.facing = facing
	entry.prop = prop
	entry.in_gi = gi_event
	var pool: PackedStringArray = STANDING_CLIPS if prop.is_empty() else PackedStringArray(CARRIED[prop]["clips"])
	entry.clip = clip if not clip.is_empty() else pool[posts.size() % pool.size()]
	posts.append(entry)
	if is_inside_tree():
		rigs.append(_stand(entry))


func _ready() -> void:
	for entry: Post in posts:
		rigs.append(_stand(entry))


func _stand(entry: Post) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	rig.name = "Staff_" + entry.person
	add_child(rig, true)
	rig.setup(Color.BLACK)
	rig.mode = FighterRig.Mode.WALK
	HumanAssembler.dress(rig, HumanStaff.named(entry.person, entry.in_gi))
	MixamoMotion.install(rig)
	rig.play_clip(entry.clip, true, 0.0)
	rig.anim_player.seek(fmod(rigs.size() * OUT_OF_STEP_SEC, rig.anim_player.current_animation_length), true)
	rig.advance_pose(0.0)
	rig.rotation = Vector3(0, atan2(entry.facing.x, entry.facing.y), 0)
	rig.position = entry.at
	if not entry.prop.is_empty():
		_carry(rig, entry.prop)
	# MatContact measures against world height 0.
	var floor_y: float = rig.global_position.y
	rig.global_position.y = 0.0
	rig.global_position.y = floor_y + MatContact.new(rig).lift()
	return rig


func _carry(rig: FighterRig, kind: String) -> void:
	var row: Dictionary = CARRIED[kind]
	var prop: Node3D = TripoVenueModel.place(rig, str(row["asset"]), Transform3D(), row["size"], float(row["heading"]))
	_held.append([rig, prop, row])
	_follow_hand(rig, prop, row)


func _follow_hand(rig: FighterRig, prop: Node3D, row: Dictionary) -> void:
	prop.global_transform = held_transform(rig, row)


static func held_transform(rig: FighterRig, row: Dictionary) -> Transform3D:
	## Where a CARRIED row sits in the world now: upright under the hand, turned with the body.
	## Example: held_transform(rig, CARRIED["dslr"]).origin
	var body: Basis = Basis(Vector3.UP, rig.global_rotation.y)
	var hang: Vector3 = row["at"]
	return Transform3D(body * Basis(Vector3.RIGHT, float(row["tilt"])), rig.get_bone_world_position(HAND_BONE) + body * hang)


func _process(delta: float) -> void:
	# With the picture and not with the physics, and at most 30 times a second, like the
	# background bouts. Posed every physics tick, the people of the IBJJF hall cost more
	# than the fight, and a slow frame runs up to 8 ticks: on the operator's laptop a frame
	# took twice its drawing time (24/12/2026, tools/measure_tick_cost.gd).
	_waited += delta
	if _waited < IbjjfBackgroundBouts.POSE_STEP_SEC:
		return
	var step: float = _waited
	_waited = 0.0
	for rig: FighterRig in rigs:
		rig.advance_pose(step)
	for held: Array in _held:
		_follow_hand(held[0], held[1], held[2])
