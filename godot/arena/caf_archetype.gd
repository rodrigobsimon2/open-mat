class_name CafArchetype
extends RefCounted
## Grappling archetypes for CREATE A FIGHTER, built on the original CAF style
## templates (editmenu.pac:TecTemp.bin, read by 0x82a10928) and the technique table
## sys/careermove (costs 100/200/300 per level, skill group, position family).
## Each archetype starts from one of the five grappling styles (its technique
## levels = "habilidades"); the two BJJ archetypes shift that template towards
## bottom or top play. Ratings are an Open Mat design table. See docs/criar_lutador.md.
## Example: var a := CafArchetype.named("wrestler"); print(a.skills(Vector2(50, 50)))

const TECHNIQUES_PATH: String = "res://assets/caf/caf_techniques.json"
## Original skill names (caf.ytx), grappling subset, offense + defense each.
const SKILL_AREAS: PackedStringArray = ["clinch", "takedown", "top", "bottom", "submission"]
const SKILL_LABELS: Dictionary = {
	"clinch": "CLINCH GRAPPLE",
	"takedown": "TAKEDOWN",
	"top": "GROUND GRAPPLE TOP",
	"bottom": "GROUND GRAPPLE BOTTOM",
	"submission": "SUBMISSION",
}
const PHYSICAL: PackedStringArray = ["strength", "cardio", "explosion"]
const PHYSICAL_LABELS: Dictionary = {
	"strength": "STRENGTH", "cardio": "CARDIO", "explosion": "EXPLOSION"
}
## The original rating tiers (0x82a12fe8): 75, 80, 85 and 90+ get their own badge.
const RATING_TIERS: PackedInt32Array = [75, 80, 85, 90]
## Physique X 0..100 trades cardio/explosion for strength, zero-sum (±5 strength).
const PHYSIQUE_STRENGTH: float = 0.10
const PHYSIQUE_CARDIO: float = -0.05
const PHYSIQUE_EXPLOSION: float = -0.05
## A new fighter's overall (mean of the 13 ratings) is 60 (operator, 28/11/2026);
## skill points earned per bout raise it. The design table below only sets the
## archetype's shape: it is shifted so its ratings average STARTING_OVERALL.
const STARTING_OVERALL: float = 60.0
const RATING_MAX: int = 99
## Ratings are an Open Mat design table (offense/defense per area, similar totals);
## the original lets the player spend points, the style template only sets moves.
const ARCHETYPES: Array[Dictionary] = [
	{
		"id": "wrestler",
		"name": "WRESTLER",
		"style": "FREESTYLE WRESTLING",
		"signature": "(?i)takedown|buster|slam|suplex",
		"skills": {"clinch": [64, 62], "takedown": [86, 68], "top": [76, 76], "bottom": [58, 66], "submission": [58, 68]},
		"physical": {"strength": 66, "cardio": 70, "explosion": 64},
	},
	{
		"id": "clinch",
		"name": "CLINCH FIGHTER",
		"style": "GRECO-ROMAN WRESTLING",
		"signature": "(?i)throw|suplex|trip|seoi|slam|buster|pummel",
		"skills": {"clinch": [86, 66], "takedown": [74, 64], "top": [76, 80], "bottom": [58, 66], "submission": [62, 72]},
		"physical": {"strength": 76, "cardio": 66, "explosion": 58},
	},
	{
		"id": "judoka",
		"name": "JUDOKA",
		"style": "JUDO",
		"signature": "(?i)judo|throw|gari|barai|seoi",
		"skills": {"clinch": [76, 66], "takedown": [84, 68], "top": [74, 82], "bottom": [60, 68], "submission": [78, 74]},
		"physical": {"strength": 64, "cardio": 64, "explosion": 66},
	},
	{
		"id": "guard_player",
		"name": "GUARD PLAYER",
		"style": "BRAZILIAN JIU-JITSU",
		"shift": {"bottom": 1, "top": -1},
		"signature": "(?i)bottom|triangle|gogoplata|sweep",
		"skills": {"clinch": [64, 66], "takedown": [58, 66], "top": [64, 62], "bottom": [85, 74], "submission": [80, 70]},
		"physical": {"strength": 58, "cardio": 66, "explosion": 62},
	},
	{
		"id": "pressure_passer",
		"name": "PRESSURE PASSER",
		"style": "BRAZILIAN JIU-JITSU",
		"shift": {"top": 1, "bottom": -1},
		"skills": {"clinch": [64, 66], "takedown": [62, 66], "top": [85, 76], "bottom": [60, 66], "submission": [70, 68]},
		"physical": {"strength": 70, "cardio": 62, "explosion": 58},
	},
	{
		"id": "leg_locker",
		"name": "LEG LOCKER",
		"style": "SAMBO",
		"signature": "(?i)heel|ankle|knee|toe",
		"skills": {"clinch": [62, 64], "takedown": [66, 70], "top": [64, 64], "bottom": [70, 66], "submission": [84, 68]},
		"physical": {"strength": 60, "cardio": 62, "explosion": 72},
	},
]

static var _caps_by_style: Dictionary = {}
static var _data: Dictionary = {}

var definition: Dictionary


static func data() -> Dictionary:
	if _data.is_empty():
		var file: FileAccess = FileAccess.open(TECHNIQUES_PATH, FileAccess.READ)
		if file != null:
			_data = JSON.parse_string(file.get_as_text())
	return _data


static func ids() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in ARCHETYPES:
		out.append(entry["id"])
	return out


static func named(archetype_id: String) -> CafArchetype:
	var archetype: CafArchetype = CafArchetype.new()
	archetype.definition = ARCHETYPES[0]
	for entry: Dictionary in ARCHETYPES:
		if entry["id"] == archetype_id:
			archetype.definition = entry
	return archetype


static func _techniques_by_id() -> Dictionary:
	var by_id: Dictionary = {}
	for technique: Dictionary in data().get("techniques", []):
		by_id[str(int(technique["id"]))] = technique
	return by_id


func display_name() -> String:
	return definition["name"]


func style() -> String:
	return definition["style"]


func technique_levels() -> Dictionary:
	## Technique id (String) -> level 1..3: the style template plus the BJJ shift.
	var template: Dictionary = data().get("styles", {}).get(style(), {})
	var shift: Dictionary = definition.get("shift", {})
	var by_id: Dictionary = _techniques_by_id()
	var levels: Dictionary = {}
	for key: String in template:
		var level: int = int(template[key])
		var technique: Dictionary = by_id.get(key, {})
		if not technique.is_empty():
			level += int(shift.get(technique["family"], 0))
		levels[key] = clampi(level, 1, 3)
	return levels


func _shift() -> float:
	## Design-table mean minus the starting overall (13 ratings at physique 50).
	var table: Dictionary = definition["skills"]
	var total: float = 0.0
	for area: String in SKILL_AREAS:
		total += float(table[area][0]) + float(table[area][1])
	for key: String in PHYSICAL:
		total += float(definition["physical"][key])
	return total / (SKILL_AREAS.size() * 2 + PHYSICAL.size()) - STARTING_OVERALL


func skills() -> Dictionary:
	## "<area>_offense"/"<area>_defense" -> starting rating (shape kept, mean 60).
	var out: Dictionary = {}
	var table: Dictionary = definition["skills"]
	var shift: float = _shift()
	for area: String in SKILL_AREAS:
		out[area + "_offense"] = roundi(float(table[area][0]) - shift)
		out[area + "_defense"] = roundi(float(table[area][1]) - shift)
	return out


func base_ratings(physique_x: float) -> Dictionary:
	## All 13 starting ratings by key (physical + skills).
	var out: Dictionary = physical(physique_x)
	out.merge(skills())
	return out


func rating_caps() -> Dictionary:
	## Preserve the template's spread at its peak. Wrestler takedown offense reaches 99.
	var id: String = definition["id"]
	if not _caps_by_style.has(id):
		var caps: Dictionary = base_ratings(50.0)
		var peak: int = int(caps.values().max())
		for key: String in caps:
			caps[key] = RATING_MAX - peak + int(caps[key])
		caps.make_read_only()
		_caps_by_style[id] = caps
	return _caps_by_style[id]


func total_rating(physique_x: float = 50.0) -> int:
	var total: int = 0
	for value: int in skills().values():
		total += value
	for value: int in physical(physique_x).values():
		total += value
	return total


func physical(physique_x: float) -> Dictionary:
	var base: Dictionary = definition["physical"]
	var mass: float = physique_x - 50.0
	var shift: float = _shift()
	return {
		"strength": clampi(roundi(base["strength"] - shift + mass * PHYSIQUE_STRENGTH), 0, 100),
		"cardio": clampi(roundi(base["cardio"] - shift + mass * PHYSIQUE_CARDIO), 0, 100),
		"explosion": clampi(roundi(base["explosion"] - shift + mass * PHYSIQUE_EXPLOSION), 0, 100),
	}


func signature_levels(count: int = 6) -> Array:
	## [[technique name, level 1..3], ...] of signature_techniques (career Gym & Skills).
	var by_name: Dictionary = {}
	var by_id: Dictionary = _techniques_by_id()
	var levels: Dictionary = technique_levels()
	for key: String in levels:
		if by_id.has(key):
			var technique_name: String = by_id[key]["name"]
			by_name[technique_name] = maxi(int(by_name.get(technique_name, 0)), int(levels[key]))
	var rows: Array = []
	for technique_name: String in signature_techniques(count):
		rows.append([technique_name, int(by_name.get(technique_name, 1))])
	return rows


func signature_techniques(count: int = 4) -> PackedStringArray:
	## Highest-level techniques of the template, best first (ties by table order).
	var by_id: Dictionary = _techniques_by_id()
	var levels: Dictionary = technique_levels()
	var ranked: Array = []
	var focus: RegEx = null
	if definition.has("signature"):
		focus = RegEx.create_from_string(definition["signature"])
	for key: String in levels:
		if by_id.has(key):
			var technique_name: String = by_id[key]["name"]
			if focus == null or focus.search(technique_name) != null:
				ranked.append([levels[key], -int(key), technique_name])
	ranked.sort_custom(func(a: Array, b: Array) -> bool: return a[0] > b[0] or (a[0] == b[0] and a[1] > b[1]))
	var names: PackedStringArray = []
	for row: Array in ranked:
		if not row[2] in names:
			names.append(row[2])
		if names.size() >= count:
			break
	return names


func grappling_attributes(physique_x: float) -> GrapplingAttributes:
	return attributes_from(base_ratings(physique_x))


static func overall(ratings: Dictionary) -> int:
	var total: float = 0.0
	for value: Variant in ratings.values():
		total += float(value)
	return roundi(total / maxi(ratings.size(), 1))


static func attributes_from(ratings: Dictionary) -> GrapplingAttributes:
	## Map the CAF ratings onto the simulation's seven fields (docs/atributos_grappling.md)
	## and keep every rating by key: each exchange uses its own area and
	## explosion weighs in the scrambles (RouteTags, 01/12/2026).
	var s: Dictionary = {}
	for area: String in SKILL_AREAS:
		s[area + "_offense"] = ratings[area + "_offense"]
		s[area + "_defense"] = ratings[area + "_defense"]
	var attributes: GrapplingAttributes = GrapplingAttributes.new()
	for key: String in ratings:
		attributes.ratings[key] = float(ratings[key])
	attributes.strength = ratings["strength"]
	attributes.cardio = ratings["cardio"]
	attributes.submission_offense = s["submission_offense"]
	attributes.submission_defense = s["submission_defense"]
	attributes.grappling_offense = _mean(s, ["clinch", "takedown", "top", "bottom"], "_offense")
	attributes.grappling_defense = _mean(s, ["clinch", "takedown", "top", "bottom"], "_defense")
	var all_skills: float = 0.0
	for key: String in s:
		all_skills += s[key]
	attributes.fight_iq = all_skills / s.size()
	return attributes


static func _mean(values: Dictionary, areas: Array, suffix: String) -> float:
	var total: float = 0.0
	for area: String in areas:
		total += values[area + suffix]
	return total / areas.size()


static func rating_tier(value: int) -> int:
	## 0 below 75, then 1..4 for the original 75/80/85/90 badges.
	var tier: int = 0
	for threshold: int in RATING_TIERS:
		if value >= threshold:
			tier += 1
	return tier
