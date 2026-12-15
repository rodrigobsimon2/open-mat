class_name RivalBody
extends RefCounted
## The body of an opponent, drawn from his name so the same rival always looks the same
## (operator 13/12/2026: "todos os meus adversários parecem ser iguais em tamanho e peso,
## musculatura, tipo de corpo, tem que adicionar mais aleatoriedade"): one of the generic
## faces, a haircut, a height for his weight and a build leaner, stockier or more muscular
## than the average for it. The spreads are Open Mat's own, not read from the original.
## Example: RivalBody.of("Caio Duarte", 82.0) -> {"character": "face_07", "height_cm": 181, ...}

const DEFAULT_KG: float = 77.0
const HEIGHT_SPREAD_CM: float = 5.5
const HEIGHT_MAX_CM: int = 203
## Haircuts a rival may wear, by their number in HumanLooks.HAIR_STYLES (0 = the face's
## own): all but the loose long ones, which nobody competes with.
const HAIR_CHOICES: PackedInt32Array = [0, 1, 2, 3, 4, 5, 6, 8, 9, 12, 13, 14, 15]


static func of(name: String, weight_kg: float) -> Dictionary:
	## "character", "height_cm" and the "build" (muscle, weight) and "hair_style" for
	## and "beard" for HumanLooks.for_character.
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = hash("%s/body" % name)
	var kg: float = weight_kg if weight_kg > 0.0 else DEFAULT_KG
	var height: int = clampi(roundi(rng.randfn(150.0 + kg * 0.33, HEIGHT_SPREAD_CM)), CafProfile.HEIGHT_MIN_CM, HEIGHT_MAX_CM)
	var bmi: float = CafProfile.body_mass_index(kg / CafProfile.LBS_TO_KG, height)
	var reference: float = CafProfile.body_mass_index(CafProfile.REFERENCE_WEIGHT_LBS, CafProfile.REFERENCE_HEIGHT_CM)
	var build: Vector2 = HumanLooks.build_for(50.0 + (bmi - reference) * CafProfile.BULK_PER_BMI)
	build.x = clampf(build.x + rng.randf_range(-0.25, 0.1), 0.3, 1.0)
	build.y = clampf(build.y + rng.randf_range(-0.15, 0.2), 0.05, 0.95)
	return {
		"character": "face_%02d" % rng.randi_range(0, CafProfile.FACE_COUNT - 1),
		"height_cm": height,
		"build": build,
		"hair_style": HAIR_CHOICES[rng.randi_range(0, HAIR_CHOICES.size() - 1)],
		# Half of them shaved; the rest with one of HumanLooks.BEARDS.
		"beard": maxi(0, rng.randi_range(-HumanLooks.BEARDS.size(), HumanLooks.BEARDS.size())),
	}


static func apply(rig: FighterRig, body: Dictionary) -> void:
	## His height on a rig already dressed with the rest (the uniform scale of CafProfile).
	var model: Node3D = rig.get_node_or_null("ModelRoot") as Node3D
	if model != null:
		model.scale = Vector3.ONE * CafPhysique.height_scale(int(body["height_cm"]))
