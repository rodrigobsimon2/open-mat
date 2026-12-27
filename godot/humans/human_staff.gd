class_name HumanStaff
extends RefCounted
## Officials, coaches and corner crew, all on the base human (operator
## 09/12/2026: "uma linguagem e padrão só"). None is a real person.
## Example: HumanAssembler.dress(rig, HumanStaff.named("ibjjf-2"))

## Who may referee each event, drawn per bout: men and women, black women among them
## (operator 13/12/2026: "faça juízas mulheres e mulheres pretas também").
const IBJJF_OFFICIALS: PackedStringArray = ["ibjjf", "ibjjf-2", "ibjjf-3", "ibjjf-4", "ibjjf-5"]
const ADCC_OFFICIALS: PackedStringArray = ["adcc", "adcc-2"]
const OPENS_OFFICIALS: PackedStringArray = ["ufc-bjj-2", "ufc-bjj-3"]
const BOWL_OFFICIALS: PackedStringArray = ["ufc-bjj-1", "ufc-bjj-4"]
## The IBJJF staff with the clipboard, in the warm-up area and by the podium (WarmupArea).
const REGISTRARS: PackedStringArray = ["ibjjf_registrar", "ibjjf_registrar_2"]
const COACHES: PackedStringArray = ["coach_1", "coach_2", "coach_3", "coach_4", "coach_5", "coach_6"]
## Black belts standing in the IBJJF technical area beside the seated six (IbjjfTechnicalArea).
const STANDING_COACHES: PackedStringArray = ["coach_7", "coach_8", "coach_9", "coach_10"]
## Press in the technical area: photographers with a camera on a strap, and a camera operator.
const PRESS: PackedStringArray = ["press_1", "press_2", "press_3", "press_4"]
## Athletes loosening up in the warm-up area, in the standard uniforms (WarmupArea).
const WARMUP_ATHLETES: PackedStringArray = ["athlete_1", "athlete_2", "athlete_3"]
## Crew, medic, weigh-in official and athletes waiting around the arenas (VenueLife).
const FLOOR_ATHLETES: PackedStringArray = ["athlete_4", "athlete_5", "athlete_6"]
## Fields of HumanAppearance; race = (African, Asian, Caucasian).
const TABLE: Dictionary = {
	"ibjjf": {
		"outfit": "suit", "race": Vector3(0.1, 0.0, 0.9), "skin": "middleage_caucasian_male", "age": 0.62,
		"hair": "short02", "hair_color": Color(0.16, 0.14, 0.13), "muscle": 0.55, "weight": 0.6, "face": {"jaw": 0.3},
	},
	"ibjjf-2": {
		"outfit": "suit", "race": Vector3(0.9, 0.0, 0.1), "skin": "middleage_african_male", "age": 0.6,
		"hair": "buzz", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.65, "weight": 0.55, "face": {"cheekbones": 0.3},
	},
	"ibjjf-3": {
		"outfit": "suit", "race": Vector3(0.0, 0.9, 0.1), "skin": "middleage_asian_male", "age": 0.58,
		"hair": "short04", "hair_color": Color(0.03, 0.03, 0.03), "muscle": 0.5, "weight": 0.5,
	},
	"adcc": {
		"outfit": "official", "race": Vector3(0.2, 0.2, 0.6), "skin": "middleage_beard_male", "age": 0.6,
		"hair": "", "muscle": 0.8, "weight": 0.65, "face": {"jaw": 0.4, "neck_width": 0.4}, "skin_tint": Color(1.0, 0.88, 0.8),
	},
	"ufc-bjj-1": {
		"outfit": "official", "race": Vector3(0.0, 0.0, 1.0), "skin": "middleage_caucasian_male", "age": 0.58,
		"hair": "buzz", "hair_color": Color(0.12, 0.09, 0.06), "muscle": 0.75, "weight": 0.6, "eyes": "blue",
	},
	"ufc-bjj-2": {
		"outfit": "official", "race": Vector3(0.6, 0.0, 0.4), "skin": "young_african_male",
		"hair": "buzz", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.8, "weight": 0.5,
	},
	"ibjjf-4": {
		"sex": "female", "outfit": "suit", "race": Vector3(0.1, 0.0, 0.9), "skin": "middleage_caucasian_female", "age": 0.5,
		"hair": "bob01", "hair_color": Color(0.2, 0.13, 0.08), "muscle": 0.5, "weight": 0.5,
	},
	"ibjjf-5": {
		"sex": "female", "outfit": "suit", "race": Vector3(0.9, 0.0, 0.1), "skin": "middleage_african_female", "age": 0.5,
		"hair": "braid01", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.55, "weight": 0.5,
	},
	"adcc-2": {
		"sex": "female", "outfit": "official", "race": Vector3(0.9, 0.0, 0.1), "skin": "young_african_female", "age": 0.45,
		"hair": "afro01", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.65, "weight": 0.5,
	},
	"ufc-bjj-3": {
		"sex": "female", "outfit": "official", "race": Vector3(0.2, 0.1, 0.7), "skin": "young_caucasian_female", "age": 0.45,
		"hair": "ponytail01", "hair_color": Color(0.1, 0.07, 0.05), "muscle": 0.6, "weight": 0.45,
	},
	"ufc-bjj-4": {
		"sex": "female", "outfit": "official", "race": Vector3(0.9, 0.0, 0.1), "skin": "young_african_female", "age": 0.45,
		"hair": "bob02", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.6, "weight": 0.5,
	},
	"athlete_1": {
		"race": Vector3(0.0, 0.0, 1.0), "skin": "young_caucasian_male", "hair": "short02", "muscle": 0.85, "weight": 0.4,
		"clothes": {"standard_uniform": true, "uniform_style": 0},
	},
	"athlete_2": {
		"race": Vector3(0.9, 0.0, 0.1), "skin": "young_african_male", "hair": "buzz", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.9, "weight": 0.5,
		"clothes": {"standard_uniform": true, "uniform_style": 1},
	},
	"athlete_3": {
		"race": Vector3(0.0, 0.9, 0.1), "skin": "young_asian_male", "hair": "short04", "hair_color": Color(0.03, 0.03, 0.03), "muscle": 0.7, "weight": 0.35,
		"clothes": {"standard_uniform": true, "uniform_style": 3},
	},
	"athlete_4": {
		"race": Vector3(0.3, 0.1, 0.6), "skin": "young_caucasian_male", "hair": "short01", "hair_color": Color(0.08, 0.06, 0.05), "muscle": 0.8, "weight": 0.55,
		"clothes": {"standard_uniform": true, "uniform_style": 2}, "skin_tint": Color(0.85, 0.76, 0.7),
	},
	"athlete_5": {
		"race": Vector3(0.0, 0.8, 0.2), "skin": "young_asian_male", "hair": "short02", "hair_color": Color(0.03, 0.03, 0.03), "muscle": 0.75, "weight": 0.4,
		"clothes": {"standard_uniform": true, "uniform_style": 0},
	},
	"athlete_6": {
		"race": Vector3(0.8, 0.0, 0.2), "skin": "young_african_male", "hair": "short04", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.75, "weight": 0.65,
		"clothes": {"standard_uniform": true, "uniform_style": 3},
	},
	"crew_1": {
		"outfit": "official", "race": Vector3(0.1, 0.0, 0.9), "skin": "young_caucasian_male", "age": 0.42,
		"hair": "short01", "hair_color": Color(0.2, 0.14, 0.08), "muscle": 0.55, "weight": 0.6,
	},
	"crew_2": {
		"outfit": "official", "race": Vector3(0.7, 0.1, 0.2), "skin": "young_african_male", "age": 0.45,
		"hair": "short04", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.6, "weight": 0.7,
	},
	"crew_3": {
		"outfit": "jacket", "race": Vector3(0.0, 0.7, 0.3), "skin": "young_asian_male", "age": 0.4,
		"hair": "short02", "hair_color": Color(0.03, 0.03, 0.03), "muscle": 0.5, "weight": 0.45,
	},
	"medic_1": {
		"sex": "female", "outfit": "woman_tee", "race": Vector3(0.5, 0.0, 0.5), "skin": "young_caucasian_female", "age": 0.45,
		"hair": "ponytail01", "hair_color": Color(0.06, 0.05, 0.04), "muscle": 0.45, "weight": 0.5, "skin_tint": Color(0.8, 0.7, 0.62),
	},
	"table_1": {
		"outfit": "shirt", "race": Vector3(0.0, 0.0, 1.0), "skin": "middleage_caucasian_male", "age": 0.64,
		"hair": "", "muscle": 0.4, "weight": 0.7,
	},
	"ibjjf_registrar": {
		"sex": "female", "outfit": "suit", "race": Vector3(0.0, 0.8, 0.2), "skin": "middleage_asian_female", "age": 0.45,
		"hair": "bob02", "hair_color": Color(0.05, 0.04, 0.04), "muscle": 0.45, "weight": 0.5,
	},
	"ibjjf_registrar_2": {
		"sex": "female", "outfit": "suit", "race": Vector3(0.9, 0.0, 0.1), "skin": "middleage_african_female", "age": 0.45,
		"hair": "ponytail01", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.45, "weight": 0.5,
	},
	"belt_presenter": {
		"outfit": "suit", "race": Vector3(0.1, 0.0, 0.9), "skin": "middleage_caucasian_male", "age": 0.6,
		"hair": "short04", "hair_color": Color(0.1, 0.09, 0.08), "muscle": 0.5, "weight": 0.55,
	},
	"coach_1": {
		"outfit": "shirt", "race": Vector3(0.0, 0.0, 1.0), "skin": "middleage_caucasian_male", "age": 0.68,
		"hair": "short02", "hair_color": Color(0.36, 0.34, 0.32), "muscle": 0.5, "weight": 0.75,
	},
	"coach_2": {
		"outfit": "white_tee", "race": Vector3(1.0, 0.0, 0.0), "skin": "middleage_african_male", "age": 0.6,
		"hair": "", "muscle": 0.8, "weight": 0.65,
	},
	"coach_3": {
		"sex": "female", "outfit": "woman_tee", "race": Vector3(0.2, 0.1, 0.7), "skin": "young_caucasian_female",
		"hair": "ponytail01", "hair_color": Color(0.14, 0.08, 0.05), "muscle": 0.65, "weight": 0.45,
	},
	"coach_4": {
		"outfit": "jacket", "race": Vector3(0.0, 1.0, 0.0), "skin": "middleage_asian_male", "age": 0.62,
		"hair": "short04", "hair_color": Color(0.05, 0.05, 0.05), "muscle": 0.6, "weight": 0.55,
	},
	"coach_5": {
		"outfit": "striped", "race": Vector3(0.1, 0.1, 0.8), "skin": "middleage_beard_male", "age": 0.6,
		"hair": "short01", "hair_color": Color(0.1, 0.07, 0.05), "muscle": 0.7, "weight": 0.6,
	},
	"coach_6": {
		"outfit": "white_tee", "race": Vector3(0.4, 0.1, 0.5), "skin": "young_caucasian_male",
		"hair": "buzz", "hair_color": Color(0.05, 0.04, 0.03), "muscle": 0.85, "weight": 0.6, "skin_tint": Color(0.8, 0.74, 0.7),
	},
	"coach_7": {
		"outfit": "official", "race": Vector3(0.7, 0.0, 0.3), "skin": "middleage_african_male", "age": 0.66,
		"hair": "buzz", "hair_color": Color(0.3, 0.3, 0.3), "muscle": 0.75, "weight": 0.7,
	},
	"coach_8": {
		"outfit": "striped", "race": Vector3(0.0, 0.0, 1.0), "skin": "middleage_beard_male", "age": 0.7,
		"hair": "short01", "hair_color": Color(0.5, 0.45, 0.4), "muscle": 0.6, "weight": 0.8,
	},
	"coach_9": {
		"outfit": "white_tee", "race": Vector3(0.1, 0.0, 0.9), "skin": "young_caucasian_male", "age": 0.4,
		"hair": "short04", "hair_color": Color(0.1, 0.08, 0.06), "muscle": 0.9, "weight": 0.55,
	},
	"coach_10": {
		"sex": "female", "outfit": "woman_tee", "race": Vector3(0.3, 0.0, 0.7), "skin": "young_caucasian_female",
		"hair": "ponytail01", "hair_color": Color(0.25, 0.16, 0.1), "muscle": 0.7, "weight": 0.4,
	},
	"press_1": {
		"outfit": "official", "race": Vector3(0.0, 0.1, 0.9), "skin": "young_caucasian_male", "age": 0.45,
		"hair": "short02", "hair_color": Color(0.08, 0.06, 0.05), "muscle": 0.5, "weight": 0.55,
	},
	"press_2": {
		"sex": "female", "outfit": "woman_tee", "race": Vector3(0.0, 0.8, 0.2), "skin": "young_caucasian_female",
		"hair": "ponytail01", "hair_color": Color(0.03, 0.03, 0.03), "muscle": 0.4, "weight": 0.4,
	},
	"press_3": {
		"outfit": "official", "race": Vector3(0.8, 0.0, 0.2), "skin": "young_african_male",
		"hair": "buzz", "hair_color": Color(0.04, 0.035, 0.03), "muscle": 0.55, "weight": 0.5,
	},
	"press_4": {
		"outfit": "jacket", "race": Vector3(0.0, 0.0, 1.0), "skin": "middleage_caucasian_male", "age": 0.55,
		"hair": "short02", "hair_color": Color(0.2, 0.17, 0.14), "muscle": 0.45, "weight": 0.6,
	},
}


static func named(id: String, gi_event: bool = false) -> HumanAppearance:
	## An unknown id gets the bowl's official. At a gi event the athletes are in the gi.
	var look: HumanAppearance = HumanLooks.from_row(TABLE.get(id, TABLE["ufc-bjj-1"]))
	if gi_event and id.begins_with("athlete_"):
		look.clothes = {HumanClothes.GI: GiWear.COLOURS[absi(hash(id)) % GiWear.COLOURS.size()]}
	return look


static func official(rules: BoutRules, draw: int) -> String:
	## Who referees the event, drawn per bout from its officials (operator 09/12/2026:
	## "diferentes etnias"; 13/12/2026: women too).
	## Example: official(BoutRules.named("adcc_open"), 0) -> "adcc"
	var pool: PackedStringArray = BOWL_OFFICIALS
	if rules.is_adcc():
		pool = ADCC_OFFICIALS
	elif rules.venue == BoutRules.VENUE_IBJJF_MAT:
		pool = IBJJF_OFFICIALS
	elif rules.venue == BoutRules.VENUE_UFC_OPENS:
		pool = OPENS_OFFICIALS
	return pool[absi(draw) % pool.size()]


static func corner(index: int, blue: bool) -> HumanAppearance:
	## A cornerman in his fighter's colour.
	var look: HumanAppearance = named(COACHES[posmod(index, COACHES.size())])
	if look.sex == "male":
		look.outfit = "corner_blue" if blue else "corner_red"
	return look
