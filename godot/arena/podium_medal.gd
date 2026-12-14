class_name PodiumMedal
extends Node3D
## The medal on a medallist's neck (operator 13/12/2026: "peça ao tripo para gerar as
## medalhas dos eventos, ouro, prata e bronze com as fitas e no pódio as medalhas no
## pescoço, caso tenha absoluto as duas"). One Tripo model, a medal on its ribbon as worn,
## and the same model textured again by the Tripo in gold and in silver (the three first
## generations had three different ribbons, and two of them sank into the chest)
## (inputs/medal_models/*.fbx -> tools/blender/tripo_prop_glb.py --max-faces 8000 ->
## assets/venues/tripo/medals). The model is 1 unit tall, its face to +X, and almost flat:
## the ribbon is one rigid loop, so it cannot go round the neck. It lies along the chest
## from the medal up to the base of the throat, where its top band reads as the collar,
## turned with the body, the way VenueStaff carries a prop. A second medal hangs a little
## lower, over the first.
## Example: PodiumMedal.hang(rig, 1)  # gold

const ASSETS: Dictionary = {1: "medals/medal-gold", 2: "medals/medal-silver", 3: "medals/medal-bronze"}
const ROOT: String = "res://assets/venues/tripo/"
const NECK_BONE: String = "Bip Neck"
## From the medal's lower edge to the top of the loop (m).
const HEIGHT_M: float = 0.34
## How far the model leans back to lie on the chest.
const LEAN_RAD: float = 0.17
## Where the top of the loop sits from the neck bone, in the body's frame (+Z in front).
const COLLAR: Vector3 = Vector3(0.0, 0.0, 0.065)
## The second medal, from the first.
const SECOND: Vector3 = Vector3(0.02, -0.11, 0.012)

var rig: FighterRig
var order: int = 0


static func hang(wearer: FighterRig, placement: int, nth: int = 0) -> PodiumMedal:
	## Puts the medal of a placement (1 gold, 2 silver, 3 bronze) on the rig; `nth` 1 is a
	## second medal over the first. Null for a placement with no medal.
	if not ASSETS.has(placement):
		return null
	var medal: PodiumMedal = PodiumMedal.new()
	medal.name = "PodiumMedal%d" % nth
	medal.rig = wearer
	medal.order = nth
	wearer.add_child(medal)
	medal.top_level = true
	var model: Node3D = (load(ROOT + str(ASSETS[placement]) + ".glb") as PackedScene).instantiate() as Node3D
	medal.add_child(model)
	# Face to the front (+X -> +Z), then the top leaned back.
	model.basis = Basis(Vector3.RIGHT, -LEAN_RAD) * Basis(Vector3.UP, -PI * 0.5) * Basis.from_scale(Vector3.ONE * HEIGHT_M)
	model.position = -(model.basis * Vector3.UP)  # the top of the loop at this node's origin
	medal.follow()
	return medal


static func worn(wearer: FighterRig) -> int:
	## How many medals hang on the rig.
	return wearer.find_children("PodiumMedal*", "", false, false).size()


func follow() -> void:
	## The top of the loop at the base of the throat, turned the way the body faces.
	var body: Basis = Basis(Vector3.UP, rig.global_rotation.y)
	var collar: Vector3 = rig.get_bone_world_position(NECK_BONE) + body * (COLLAR + SECOND * float(order))
	global_transform = Transform3D(body, collar)


func _process(_delta: float) -> void:
	follow()
