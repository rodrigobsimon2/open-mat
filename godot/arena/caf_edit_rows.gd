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
##   CafEditRows.rows("GEAR")  # -> ["rashguard:0", "rashguard:1", ...]
##   CafEditRows.change(profile, "rashguard:0", 1)  # hue +HUE_STEP

const CATEGORIES: PackedStringArray = [
	"BASIC INFORMATION", "PHYSICAL APPEARANCE", "HAIR", "GEAR", "FINISHED"
]
const HUE_STEP: float = 6.0
const LEVEL_STEP: float = 4.0
const COUNTRY_NAMES: Dictionary = {
	"br": "BRAZIL", "us": "UNITED STATES", "ca": "CANADA", "gb": "GREAT BRITAIN", "jp": "JAPAN"
}
const GEAR_TITLES: Dictionary = {"rashguard": "RASH GUARD COLOR", "trunks": "TRUNKS COLOR"}
## Short row names that fit the column.
const GEAR_ROW_NAMES: Dictionary = {"rashguard": "RASH GUARD", "trunks": "TRUNKS"}
const AREA_ROW_NAMES: Dictionary = {
	"clinch": "CLINCH", "takedown": "TAKEDOWN", "top": "GROUND TOP",
	"bottom": "GROUND BOTTOM", "submission": "SUBMISSION",
}


static func badge_effect(badge: GrapplingAttributes.Badge) -> String:
	## Show the same stamina discount used by the fight rules.
	var actions: Dictionary = {
		GrapplingAttributes.Badge.SCRAMBLER: "transitions",
		GrapplingAttributes.Badge.FRAMING: "transition blocks",
		GrapplingAttributes.Badge.FINISHER: "sustained submission attacks",
	}
	if not actions.has(badge):
		return "Choose one fight badge in New Career."
	return "%s  ·  %d%% less stamina for %s." % [
		GrapplingAttributes.Badge.find_key(badge), GrapplingAttributes.BADGE_SAVING_PERCENT, actions[badge]
	]


static func rows(category: String) -> PackedStringArray:
	## Row ids of a category, top to bottom.
	match category:
		"BASIC INFORMATION":
			return ["first_name", "last_name", "nickname", "country"]
		"CAREER BUILD":
			return ["style", "weight_class", "weight", "height", "height_physique", "badge", "continue"]
		"PHYSICAL APPEARANCE":
			return ["face", "skin"]
		"HAIR":
			return ["hair_style", "hair_color"]
		"GEAR":
			var gear: PackedStringArray = []
			for key: String in CafProfile.GEAR_KEYS:
				for channel: int in range(3):
					gear.append("%s:%d" % [key, channel])
			return gear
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
	if ":" in row:
		var key: String = row.get_slice(":", 0)
		var channel: int = int(row.get_slice(":", 1))
		return "%s  ·  %s" % [GEAR_ROW_NAMES.get(key, key.to_upper()), CafProfile.GEAR_CHANNELS[channel].to_upper()]
	var names: Dictionary = {
		"first_name": "FIRST NAME", "last_name": "LAST NAME", "nickname": "NICKNAME",
		"country": "COUNTRY", "weight_class": "WEIGHT CLASS", "weight": "WEIGHT",
		"badge": "FIGHT BADGE", "style": "STYLE", "height_physique": "DISTRIBUTION", "height": "HEIGHT",
		"face": "FACE TYPE PRESET", "skin": "SKIN TONE", "hair_color": "HAIR COLOR",
		"hair_style": "HAIR STYLE",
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
	if ":" in row:
		var hsv: Vector3 = profile.gear_hsv(row.get_slice(":", 0))
		return str(roundi(hsv[int(row.get_slice(":", 1))]))
	match row:
		"first_name":
			return profile.first_name
		"last_name":
			return profile.last_name
		"nickname":
			return profile.nickname if not profile.nickname.is_empty() else "—"
		"country":
			return String(COUNTRY_NAMES.get(profile.country, profile.country.to_upper()))
		"weight_class":
			return profile.weight_class().to_upper()
		"weight":
			return "%d LBS  (%s)" % [profile.weight_lbs, profile.ibjjf_weight_class()]
		"badge":
			return str(GrapplingAttributes.Badge.find_key(profile.badge))
		"style":
			return profile.archetype().display_name()
		"height_physique":
			return "X %d  ·  Y %d" % [roundi(profile.physique_x()), roundi(profile.physique_y())]
		"height":
			return "%d CM  (%s)" % [profile.height_cm, profile.height_feet_inches()]
		"face":
			return "%d / %d" % [profile.face + 1, CafProfile.FACE_COUNT]
		"skin":
			return CafProfile.SKIN_NAMES[profile.skin_shade]
		"hair_color":
			return CafProfile.HAIR_NAMES[profile.hair_color]
		"hair_style":
			return "FACE PRESET" if profile.hair_style == 0 else "STYLE %02d" % profile.hair_style
	return ""


static func steps(row: String) -> bool:
	## True when ◀ ▶ change the row in place (the others open a sub-screen).
	return not row in ["first_name", "last_name", "nickname", "save", "continue", "height_physique"]


static func change(profile: CafProfile, row: String, step: int) -> bool:
	## ◀ (-1) / ▶ (+1) on a row. Ratings are bought by the screen (it keeps
	## which purchases this visit can undo). Returns true when something changed.
	if ":" in row and not row.begins_with("rating:"):
		var channel: int = int(row.get_slice(":", 1))
		profile.change_gear(row.get_slice(":", 0), channel, step * (HUE_STEP if channel == 0 else LEVEL_STEP))
		return true
	match row:
		"country":
			var index: int = CafProfile.COUNTRIES.find(profile.country)
			profile.country = CafProfile.COUNTRIES[posmod(index + step, CafProfile.COUNTRIES.size())]
		"weight_class":
			profile.change_weight_class(step)
		"weight":
			profile.change_weight(step)
		"badge":
			profile.badge = posmod(profile.badge + step, GrapplingAttributes.Badge.size()) as GrapplingAttributes.Badge
		"style":
			if profile.archetype_locked():
				return false
			profile.cycle_archetype(step)
		"height":
			profile.height_cm = clampi(
				profile.height_cm + step, CafProfile.HEIGHT_MIN_CM, CafProfile.HEIGHT_MAX_CM
			)
		"face":
			profile.cycle_appearance("face", step)
		"skin":
			profile.cycle_appearance("skin", step)
		"hair_color":
			profile.cycle_appearance("hair", step)
		"hair_style":
			profile.cycle_appearance("hair_style", step)
		_:
			return false
	return true


static func head_close_up(row: String) -> bool:
	## Rows edited on the face: the preview frames the head (the original
	## CAF zooms to the head for HEAD and HAIR).
	return row in ["face", "skin", "hair_color", "hair_style"]
