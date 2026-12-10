class_name HumanColliders
extends RefCounted
## How much bigger than the original's capsules a person's simulated body is
## (plan of 09/12/2026: "ragdoll e contato por corpo"). The average fighter
## takes RagdollShapes.SKIN_MARGIN_M on every part; another build adds the
## skin it has over that one, part by part (assets/humans/body_girth.json,
## tools/build_body_girth.gd).
## Example: HumanColliders.margin_m(rig, RagdollShapes.PART_BONES.find("Bip L Thigh"))

const GIRTH_PATH: String = "res://assets/humans/body_girth.json"
## Bulk (HumanLooks.build_for) the calibrated margin belongs to.
const REFERENCE_BULK: float = 50.0
## A thinner body is not let further inside the skin than the file's capsules.
const MIN_M: float = 0.0
const MAX_M: float = 0.04

static var _girth: Dictionary = {}


static func margin_m(rig: FighterRig, part: int) -> float:
	var base: float = RagdollShapes.skin_margin_m()
	var look: HumanAppearance = HumanAssembler.look_of(rig)
	if look == null:
		return base
	var bone: String = RagdollShapes.PART_BONES[part]
	return clampf(base + girth_m(look, bone) - girth_m(_reference(), bone), MIN_M, MAX_M)


static func girth_m(look: HumanAppearance, bone: String) -> float:
	## Skin that person has over the neutral body round that bone.
	var weights: Dictionary = look.morph_weights()
	var total: float = 0.0
	for morph: String in weights:
		total += float(weights[morph]) * float((_table().get(morph, {}) as Dictionary).get(bone, 0.0))
	return total


static func _reference() -> HumanAppearance:
	var look: HumanAppearance = HumanAppearance.new()
	var build: Vector2 = HumanLooks.build_for(REFERENCE_BULK)
	look.muscle = build.x
	look.weight = build.y
	return look


static func _table() -> Dictionary:
	if _girth.is_empty():
		var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(GIRTH_PATH))
		_girth = parsed if parsed is Dictionary else {}
	return _girth
