class_name CafShapeRows
extends RefCounted
## The BODY and FACE rows of Create A Fighter: sliders over the base human's
## morphs (operator 09/12/2026: "os modelos tem que ter diferentes corpos,
## assim como é no NBA 2K"). Every slider runs from -100 to 100 and is kept
## as -1..1 in CafProfile.shape, over the build and the face preset.
## Example: CafShapeRows.change(profile, "shape:nose_width", 1)

const PREFIX: String = "shape:"
const STEP: float = 0.1
const CATEGORIES: PackedStringArray = ["BODY", "FACE"]
## Columns drawn together beside the list: [title, slider ids].
const GROUPS: Dictionary = {
	"BODY": [["BUILD", ["muscle", "fat", "neck_width", "age"]]],
	"FACE": [
		["HEAD", ["head_width", "head_height", "head_fat", "cheekbones", "cheeks", "ear_size"]],
		["EYES", ["brow_height", "brow_depth", "eye_size", "eye_spacing", "eye_tilt"]],
		["NOSE", ["nose_width", "nose_length", "nose_bridge", "nose_tip"]],
		["MOUTH AND JAW", ["mouth_width", "lips_upper", "lips_lower", "jaw", "chin_height", "chin_prominence"]],
	],
}
const LABELS: Dictionary = {
	"muscle": "MUSCLE", "fat": "BODY FAT", "neck_width": "NECK", "age": "AGE",
	"head_width": "HEAD WIDTH", "head_height": "HEAD HEIGHT", "head_fat": "FACE FULLNESS", "cheekbones": "CHEEKBONES",
	"cheeks": "CHEEKS", "ear_size": "EARS", "brow_height": "BROW HEIGHT", "brow_depth": "BROW DEPTH", "eye_size": "EYE SIZE",
	"eye_spacing": "EYE SPACING", "eye_tilt": "EYE TILT", "nose_width": "NOSE WIDTH", "nose_length": "NOSE LENGTH",
	"nose_bridge": "NOSE BRIDGE", "nose_tip": "NOSE TIP", "mouth_width": "MOUTH WIDTH", "lips_upper": "UPPER LIP",
	"lips_lower": "LOWER LIP", "jaw": "JAW", "chin_height": "CHIN HEIGHT", "chin_prominence": "CHIN",
}
## Sliders that only go up from the middle (the base starts at 25 years).
const ONE_SIDED: PackedStringArray = ["age"]
## Sliders of the body; the rest are the face's morphs.
const BODY_SLIDERS: PackedStringArray = ["muscle", "fat", "age"]
## What a full slider adds to the build's muscle and weight, and to the age.
const BUILD_REACH: float = 0.3
const AGE_REACH: float = 0.2


static func rows(category: String) -> PackedStringArray:
	var out: PackedStringArray = []
	for group: Array in GROUPS.get(category, []):
		for slider: String in group[1]:
			out.append(PREFIX + slider)
	return out


static func is_row(row: String) -> bool:
	return row.begins_with(PREFIX)


static func slider_of(row: String) -> String:
	return row.trim_prefix(PREFIX)


static func group_of(row: String) -> Array:
	## The [title, sliders] a row belongs to, [] for other rows.
	for category: String in GROUPS:
		for group: Array in GROUPS[category]:
			if slider_of(row) in group[1]:
				return group
	return []


static func label(row: String) -> String:
	return String(LABELS.get(slider_of(row), slider_of(row).to_upper()))


static func amount(profile: CafProfile, slider: String) -> float:
	return float(profile.shape.get(slider, 0.0))


static func value(profile: CafProfile, row: String) -> String:
	return "%d" % roundi(amount(profile, slider_of(row)) * 100.0)


static func change(profile: CafProfile, row: String, step: int) -> bool:
	## ◀ ▶ on a slider; false at its end.
	var slider: String = slider_of(row)
	var before: float = amount(profile, slider)
	var lowest: float = 0.0 if slider in ONE_SIDED else -1.0
	var after: float = clampf(snappedf(before + step * STEP, STEP), lowest, 1.0)
	if is_equal_approx(before, after):
		return false
	profile.shape[slider] = after
	return true


static func clean(saved: Variant) -> Dictionary:
	## Saved sliders with unknown names dropped and values in range.
	var out: Dictionary = {}
	if saved is Dictionary:
		for slider: String in saved:
			if LABELS.has(slider):
				out[slider] = clampf(float(saved[slider]), 0.0 if slider in ONE_SIDED else -1.0, 1.0)
	return out


static func build(base: Vector2, shape: Dictionary) -> Vector2:
	## Muscle and weight with the BODY sliders over the build's own.
	return (base + Vector2(float(shape.get("muscle", 0.0)), float(shape.get("fat", 0.0))) * BUILD_REACH).clamp(Vector2.ZERO, Vector2.ONE)


static func face(shape: Dictionary) -> Dictionary:
	## Only the sliders that are face morphs, zeros left out.
	var out: Dictionary = {}
	for slider: String in shape:
		if not slider in BODY_SLIDERS and not is_zero_approx(float(shape[slider])):
			out[slider] = float(shape[slider])
	return out
