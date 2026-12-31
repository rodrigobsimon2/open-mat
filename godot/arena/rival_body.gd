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
## Nobody competes with loose long hair, so no rival draws these types of Haircuts.GROUPS. A
## look may still name one (Jozef Chen, operator 30/12/2026).
const LOOSE_HAIR: PackedStringArray = ["LONG CUTS"]
## What no slider reproduces of a roster athlete's head, a FaceResidual written by
## tools/roster_scrape/faces.py from the head MICA rebuilt of his photos.
const SHAPES: String = "res://assets/career/faces/%s.bin"
## A whole face from one neutral photo (operator 30/12/2026): the skin and the eyes painted
## from it, beside a SHAPES file that also moves the eyeballs and the lashes.
const PHOTO_SKIN: String = "res://assets/career/faces/%s.webp"
const PHOTO_EYE: String = "res://assets/career/faces/%s_eye.webp"
## What a drawn face has and a photo's face brings with it.
const DRAWN: PackedStringArray = ["skin_tint", "eyes", "beard_color", "residual", "face"]


static func of(name: String, weight_kg: float, look: Dictionary = {}) -> Dictionary:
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
	var body: Dictionary = {
		"character": "face_%02d" % rng.randi_range(0, CafProfile.FACE_COUNT - 1),
		"height_cm": height,
		"build": build,
		"hair_style": _haircut(rng),
		# Half of them shaved; the rest with one of HumanLooks.BEARDS.
		"beard": maxi(0, rng.randi_range(-HumanLooks.BEARDS.size(), HumanLooks.BEARDS.size())),
	}
	# Apply overrides after every draw so partial looks preserve the original body.
	if look.is_empty():
		return body
	if _valid_index(look.get("face"), CafProfile.FACE_COUNT):
		body["character"] = "face_%02d" % int(look["face"])
	if _valid_index(look.get("skin_shade"), CafProfile.SKIN_SHADES.size()):
		body["skin_tint"] = CafProfile.SKIN_SHADES[int(look["skin_shade"])]
	if _valid_index(look.get("hair_color"), CafProfile.HAIR_COLORS.size()) and int(look["hair_color"]) > 0:
		body["hair"] = CafProfile.HAIR_COLORS[int(look["hair_color"])]
	if _valid_index(look.get("beard_color"), CafProfile.HAIR_COLORS.size()) and int(look["beard_color"]) > 0:
		body["beard_color"] = CafProfile.HAIR_COLORS[int(look["beard_color"])]
	if look.get("residual") is String and str(look["residual"]).is_valid_filename() and FileAccess.file_exists(SHAPES % look["residual"]):
		body["residual"] = SHAPES % look["residual"]
	if CafProfile.EYE_NAMES.has(look.get("eyes")):
		body["eyes"] = look["eyes"]
	if _valid_index(look.get("beard"), HumanLooks.BEARDS.size() + 1):
		body["beard"] = int(look["beard"])
	if _valid_index(look.get("hair_style"), Haircuts.ids().size() + 1):
		body["hair_style"] = int(look["hair_style"])
	if look.get("shape") is Dictionary:
		var shape: Dictionary = {}
		for row: String in CafShapeRows.rows("FACE"):
			var key := CafShapeRows.slider_of(row)
			var value: Variant = look["shape"].get(key)
			if (value is float or value is int) and is_finite(value):
				shape[key] = value
		var face := CafShapeRows.face(CafShapeRows.clean(shape))
		if not face.is_empty():
			body["face"] = face
	if body.has("residual") and FileAccess.file_exists(PHOTO_SKIN % look["residual"]):
		_wear_photo(body, look["residual"])
	return body


static func _wear_photo(body: Dictionary, id: String) -> void:
	## The head rebuilt from the photo, with its own brows and beard, in place of the drawn one.
	for key: String in DRAWN:
		body.erase(key)
	body["beard"] = 0
	body["scan"] = {"weights": {}, "albedo": PHOTO_SKIN % id, "residual": SHAPES % id, "eye": PHOTO_EYE % id}


static func _valid_index(value: Variant, count: int) -> bool:
	return (value is int or value is float) and value >= 0 and value < count and value == int(value)


static func _haircut(rng: RandomNumberGenerator) -> int:
	## A number of Haircuts, or 0 for the face's own cut.
	var choices: PackedInt32Array = [0]
	for style: int in range(1, Haircuts.ids().size() + 1):
		if not str(Haircuts.group_of(style)[0]) in LOOSE_HAIR:
			choices.append(style)
	return choices[rng.randi_range(0, choices.size() - 1)]


static func apply(rig: FighterRig, body: Dictionary) -> void:
	## His height on a rig already dressed with the rest (the uniform scale of CafProfile).
	var model: Node3D = rig.get_node_or_null("ModelRoot") as Node3D
	if model != null:
		model.scale = Vector3.ONE * CafPhysique.height_scale(int(body["height_cm"]))
