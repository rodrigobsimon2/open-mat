class_name CafEditRows
extends RefCounted
## The Create A Fighter menu as data: the top categories and the rows of each,
## with the original CAF names (DAT/ytx/EN/caf.ytx: CAF TOP lists BASIC
## INFORMATION, PERFORMANCE, FIGHTER ABILITIES, PHYSICAL APPEARANCE, HAIR,
## TATTOO/SCAR, GEAR, AI FIGHT STYLE, FINISHED; rows such as FIRST NAME,
## WEIGHT CLASS, STYLE, STATS, HEIGHT/PHYSIQUE, FACE TYPE PRESET, SKIN TONE,
## HAIR STYLE, HAIR COLOR, TRUNKS COLOR, SHIRT COLOR, HUE, SATURATION,
## BRIGHTNESS). Left out by the operator's scope (28/11/2026): TATTOO/SCAR,
## gloves and other gear; the fighting style is the grappling archetype.
## PERFORMANCE and AI FIGHT STYLE have no counterpart in Open Mat yet.
## Example:
##   CafEditRows.rows("HAIR")  # -> ["hair_style", "beard", "hair_color"]
##   CafEditRows.change(profile, "rashguard:0", 1)  # hue +HUE_STEP

const CATEGORIES: PackedStringArray = [
	"BASIC INFORMATION", "PHYSICAL APPEARANCE", "BODY", "FACE", "HAIR", "FINISHED"
]
## No GEAR category (operator 13/12/2026: "os kits só valem pra dentro da carreira, no my
## fighter vamos até tirar essa opção de gear"): kits are bought and worn in the career
## STORE; the editor's preview still wears what the profile has on.
## FACIAL HAIR: shaved, then HumanLooks.BEARDS.
const BEARD_NAMES: PackedStringArray = [
	"SHAVED", "STUBBLE", "MOUSTACHE", "GOATEE", "FULL BEARD", "LONG BEARD",
	"BOXED BEARD", "VAN DYKE", "CHIN STRAP", "MUTTON CHOPS", "HORSESHOE", "WALRUS", "DUCKTAIL", "SOUL PATCH",
	"ITALIAN BEARD", "SHORT ITALIAN", "FADED BEARD",
]
const HUE_STEP: float = 6.0
const LEVEL_STEP: float = 4.0
const COUNTRY_NAMES: Dictionary = {
	"br": "Brazil", "us": "United States", "ca": "Canada", "gb": "Great Britain", "jp": "Japan"
}
const GEAR_TITLES: Dictionary = {"rashguard": "RASH GUARD COLOR", "trunks": "TRUNKS COLOR"}
## Short row names that fit the column.
const GEAR_ROW_NAMES: Dictionary = {"rashguard": "RASH GUARD", "trunks": "TRUNKS"}
const AREA_ROW_NAMES: Dictionary = {
	"clinch": "CLINCH", "takedown": "TAKEDOWN", "top": "GROUND TOP",
	"bottom": "GROUND BOTTOM", "submission": "SUBMISSION",
}


static func rows(category: String) -> PackedStringArray:
	## Row ids of a category, top to bottom.
	match category:
		"BASIC INFORMATION":
			return ["first_name", "last_name", "nickname", "country"]
		"CAREER BUILD":
			## Weight and height come from the BODY composition (LS), not from ◀ ▶.
			## Traits are bought in the career (TRAINING -> TRAITS), not chosen here.
			return ["style", "caps", "body", "continue"]
		"PHYSICAL APPEARANCE":
			# Face scan only with an account service set up (AccountConfig).
			return ["face", "skin", "eyes", "face_scan"] if AccountConfig.configured() else ["face", "skin", "eyes"]
		"BODY", "FACE":
			return CafShapeRows.rows(category)
		"HAIR":
			return ["hair_style", "beard", "hair_color"]
		"FINISHED":
			return ["save"]
	return PackedStringArray()


static func rating_keys() -> PackedStringArray:
	## Physical ratings first, then offense/defense of each skill area.
	var keys: PackedStringArray = CafArchetype.PHYSICAL.duplicate()
	for area: String in CafArchetype.SKILL_AREAS:
		keys.append(area + "_offense")
		keys.append(area + "_defense")
	return keys


static func label(row: String) -> String:
	if row.begins_with("rating:"):
		return rating_label(row.trim_prefix("rating:"))
	if CafShapeRows.is_row(row):
		return CafShapeRows.label(row)
	if ":" in row:
		var key: String = row.get_slice(":", 0)
		var channel: int = int(row.get_slice(":", 1))
		return "%s, %s" % [GEAR_ROW_NAMES.get(key, key.to_upper()), CafProfile.GEAR_CHANNELS[channel].to_upper()]
	var names: Dictionary = {
		"first_name": "FIRST NAME", "last_name": "LAST NAME", "nickname": "NICKNAME",
		"country": "COUNTRY", "body": "BODY", "badge": "TRAIT", "style": "STYLE",
		"face": "FACE TYPE PRESET", "skin": "SKIN TONE", "eyes": "EYE COLOR", "hair_color": "HAIR COLOR",
		"hair_style": "HAIR STYLE", "beard": "FACIAL HAIR", "rashguard_kit": "RASH GUARD", "trunks_kit": "SHORTS",
		"uniform": "STANDARD UNIFORM", "face_scan": "FACE SCAN",
		"save": "SAVE AND CONTINUE", "continue": "CONTINUE",
	}
	return String(names.get(row, row.to_upper()))


static func rating_label(key: String) -> String:
	## "submission_offense" -> "SUBMISSION OFFENSE"; physical keys use their label.
	if CafArchetype.PHYSICAL_LABELS.has(key):
		return String(CafArchetype.PHYSICAL_LABELS[key]).to_upper()
	var area: String = key.get_slice("_", 0)
	var side: String = key.get_slice("_", 1)
	return "%s %s" % [String(AREA_ROW_NAMES.get(area, area)).to_upper(), side.to_upper()]


static func value(profile: CafProfile, row: String) -> String:
	## What the row shows on the right, e.g. "UNITED STATES" or "185 CM (6'1\")".
	if row.begins_with("rating:"):
		var key: String = row.trim_prefix("rating:")
		return "%d / %d" % [int(profile.ratings().get(key, 0)), profile.rating_cap(key)]
	if CafShapeRows.is_row(row):
		return CafShapeRows.value(profile, row)
	if ":" in row:
		if _kit_covers(profile, row):
			return "KIT"
		var hsv: Vector3 = profile.gear_hsv(row.get_slice(":", 0))
		return str(roundi(hsv[int(row.get_slice(":", 1))]))
	match row:
		"uniform":
			return CafStandardUniform.NAMES[profile.uniform_style]
		"first_name":
			return profile.first_name
		"last_name":
			return profile.last_name
		"nickname":
			return profile.nickname if not profile.nickname.is_empty() else "—"
		"country":
			return String(COUNTRY_NAMES.get(profile.country, profile.country.to_upper()))
		"body":
			return "%s, %s" % [LocalText.weight(profile.weight_lbs), LocalText.height(profile.height_cm, profile.height_feet_inches())]
		"style":
			return profile.archetype().display_name()
		"face":
			return "%d / %d" % [profile.face + 1, CafProfile.FACE_COUNT]
		"skin":
			return CafProfile.SKIN_NAMES[profile.skin_shade]
		"face_scan":
			return "" if profile.scan_id.is_empty() else "NOT DOWNLOADED" if FaceRestore.missing(profile) else "APPLIED"
		"eyes":
			return "PRESET" if profile.eyes.is_empty() else CafProfile.EYE_NAMES[profile.eyes]
		"hair_color":
			return CafProfile.HAIR_NAMES[profile.hair_color]
		"hair_style":
			return Haircuts.name_of(profile.hair_style)
		"beard":
			return BEARD_NAMES[profile.beard]
		"rashguard_kit":
			return _garment_name(profile, CafRashKits.catalog, profile.rashguard_kit)
		"trunks_kit":
			return _garment_name(profile, CafTrunksKits.catalog, profile.trunks_kit)
	return ""


static func _garment_name(profile: CafProfile, catalog: CafKitCatalog, id: String) -> String:
	## The kit's name, or the standard fabric worn without one: the row and
	## the panel beside it named the same garment differently (review F6).
	return catalog.display_name(id) if catalog.exists(id) else CafStandardUniform.NAMES[profile.uniform_style]


static func steps(row: String) -> bool:
	## True when ◀ ▶ change the row in place (the others open a sub-screen).
	return not row in ["first_name", "last_name", "nickname", "save", "continue", "body", "caps", "face_scan"]


static func position(profile: CafProfile, row: String) -> String:
	## Where a named option sits in its list, e.g. "4 / 6" for a skin tone,
	## so every stepped row answers "which of how many" (review F5).
	var at: Vector2i = Vector2i.ZERO
	match row:
		"skin":
			at = Vector2i(profile.skin_shade + 1, CafProfile.SKIN_NAMES.size())
		"eyes":
			at = Vector2i(([""] + CafProfile.EYE_NAMES.keys()).find(profile.eyes) + 1, CafProfile.EYE_NAMES.size() + 1)
		"hair_color":
			at = Vector2i(profile.hair_color + 1, CafProfile.HAIR_NAMES.size())
		"hair_style":
			at = Vector2i(profile.hair_style + 1, Haircuts.ids().size() + 1)
		"beard":
			at = Vector2i(profile.beard + 1, BEARD_NAMES.size())
		"country":
			at = Vector2i(CafProfile.COUNTRIES.find(profile.country) + 1, CafProfile.COUNTRIES.size())
	return "%d / %d" % [at.x, at.y] if at.y > 0 else ""


static func change(profile: CafProfile, row: String, step: int, fine: bool = false) -> bool:
	## ◀ (-1) / ▶ (+1) on a row. Ratings are bought by the screen (it keeps
	## which purchases this visit can undo). Returns true when something changed.
	if CafShapeRows.is_row(row):
		return CafShapeRows.change(profile, row, step, CafShapeRows.TAP_STEP if fine else CafShapeRows.STEP)
	if ":" in row and not row.begins_with("rating:"):
		if _kit_covers(profile, row):
			return false
		var channel: int = int(row.get_slice(":", 1))
		profile.change_gear(row.get_slice(":", 0), channel, step * (HUE_STEP if channel == 0 else LEVEL_STEP))
		return true
	match row:
		"uniform":
			profile.uniform_style = posmod(profile.uniform_style + step, CafStandardUniform.STYLES.size())
		"country":
			var index: int = CafProfile.COUNTRIES.find(profile.country)
			profile.country = CafProfile.COUNTRIES[posmod(index + step, CafProfile.COUNTRIES.size())]
		"style":
			if profile.archetype_locked():
				return false
			profile.cycle_archetype(step)
		"face":
			profile.cycle_appearance("face", step)
		"skin":
			profile.cycle_appearance("skin", step)
		"eyes":
			profile.cycle_appearance("eyes", step)
		"hair_color":
			profile.cycle_appearance("hair", step)
		"hair_style":
			profile.cycle_appearance("hair_style", step)
		"beard":
			profile.cycle_appearance("beard", step)
		_:
			return false
	return true


static func _kit_covers(profile: CafProfile, row: String) -> bool:
	## A garment colour row while its kit is worn: the kit's own colours show.
	if row.begins_with("rashguard:"):
		return CafRashKits.exists(profile.rashguard_kit)
	return row.begins_with("trunks:") and CafTrunksKits.exists(profile.trunks_kit)


static func head_close_up(row: String) -> bool:
	## Rows edited on the face: the preview frames the head (the original
	## CAF zooms to the head for HEAD and HAIR).
	if CafShapeRows.is_row(row):
		return not CafShapeRows.slider_of(row) in CafShapeRows.GROUPS["BODY"][0][1]
	return row in ["face", "face_scan", "skin", "eyes", "hair_color", "hair_style", "beard"]
