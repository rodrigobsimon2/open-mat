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
## Seconds between one person's idle and the next, so they do not sway as one.
const OUT_OF_STEP_SEC: float = 1.3


class Post:
	var person: String
	var at: Vector3
	var facing: Vector2


var posts: Array[Post] = []
var rigs: Array[FighterRig] = []


static func create(parent: Node3D) -> VenueStaff:
	var staff: VenueStaff = VenueStaff.new()
	staff.name = "VenueStaff"
	parent.add_child(staff, true)
	return staff


func post(person: String, at: Vector3, facing: Vector2) -> void:
	## One person standing at `at` (feet on that floor), looking along `facing` (x, z).
	var entry: Post = Post.new()
	entry.person = person
	entry.at = at
	entry.facing = facing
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
	HumanAssembler.dress(rig, HumanStaff.named(entry.person))
	MixamoMotion.install(rig)
	rig.play_clip(IDLE_CLIP, true, 0.0)
	rig.anim_player.seek(fmod(rigs.size() * OUT_OF_STEP_SEC, rig.anim_player.current_animation_length), true)
	rig.advance_pose(0.0)
	rig.rotation = Vector3(0, atan2(entry.facing.x, entry.facing.y), 0)
	rig.position = entry.at
	# MatContact measures against world height 0.
	var floor_y: float = rig.global_position.y
	rig.global_position.y = 0.0
	rig.global_position.y = floor_y + MatContact.new(rig).lift()
	return rig


func _physics_process(delta: float) -> void:
	for rig: FighterRig in rigs:
		rig.advance_pose(delta)
