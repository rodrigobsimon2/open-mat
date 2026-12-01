class_name RosterAthlete
extends RefCounted
## One real athlete of the career roster (data/roster/athletes.json, built by
## tools/build_roster.py from docs/roster/roster_atletas.md). Facts come from
## the operator's document; overall, archetype, height, weight, appearance and
## rating overrides are design values the operator may edit in the JSON (a
## regeneration keeps them). Until the athlete's own model exists
## (AthleteAssets), the body is a generic CAF fighter chosen from the id.
## Example: AthleteRoster.by_id("gordon_ryan").to_profile().overall() -> 93

var id: String = ""
var name: String = ""
var nickname: String = ""
## ISO 3166 code ("us", "br", "gb-eng"); nationalities lists every flag.
var country: String = ""
var nationalities: PackedStringArray = []
var team: String = ""
var team_short: String = ""
## CareerCatalog.GYMS id when the team is a career academy, else "".
var gym_id: String = ""
var styles: PackedStringArray = []
var signature: PackedStringArray = []
var background: String = ""
## AthleteRoster division id and the place inside it (Nogipedia order).
var division: String = ""
var division_rank: int = 0
var nogipedia_rank: int = 0
var overall: int = 60
var archetype: String = "guard_player"
## 0 = the division's default (AthleteRoster.division()).
var height_cm: int = 0
var weight_lbs: int = 0
## Generic CAF look until a model exists: {"face", "skin_shade", "hair_style"}.
var appearance: Dictionary = {}
## Rating overrides by CafArchetype key ("submission_offense": 95, ...).
var ratings: Dictionary = {}


static func from_dict(data: Dictionary) -> RosterAthlete:
	var athlete: RosterAthlete = RosterAthlete.new()
	athlete.id = str(data.get("id", ""))
	athlete.name = str(data.get("name", ""))
	athlete.nickname = str(data.get("nickname", ""))
	athlete.country = str(data.get("country", ""))
	athlete.nationalities = PackedStringArray(data.get("nationalities", [athlete.country]))
	athlete.team = str(data.get("team", ""))
	athlete.team_short = str(data.get("team_short", athlete.team))
	athlete.gym_id = str(data.get("gym_id", ""))
	athlete.styles = PackedStringArray(data.get("styles", []))
	athlete.signature = PackedStringArray(data.get("signature", []))
	athlete.background = str(data.get("background", ""))
	athlete.division = str(data.get("division", ""))
	athlete.division_rank = int(data.get("division_rank", 0))
	athlete.nogipedia_rank = int(data.get("nogipedia_rank", 0))
	athlete.overall = clampi(int(data.get("overall", 60)), 40, CafArchetype.RATING_MAX)
	athlete.archetype = str(data.get("archetype", "guard_player"))
	athlete.height_cm = int(_number(data.get("height_cm")))
	athlete.weight_lbs = int(_number(data.get("weight_lbs")))
	athlete.appearance = data.get("appearance") if data.get("appearance") is Dictionary else {}
	athlete.ratings = data.get("ratings") if data.get("ratings") is Dictionary else {}
	return athlete


static func _number(value: Variant) -> float:
	return float(value) if value is float or value is int else 0.0


func first_name() -> String:
	return name.get_slice(" ", 0)


func last_name() -> String:
	## "Levi Jones-Leary" -> "Jones-Leary"; one-word names return themselves.
	return name.substr(name.find(" ") + 1) if " " in name else name


func flag_code() -> String:
	## The flag to show (assets/hud/broadcast/flags, the full flag-icons set):
	## "gb-eng" has its own; an unknown subdivision falls back to its country.
	if BroadcastStyle.flag(country) != null:
		return country
	return country.get_slice("-", 0)


func division_info() -> Dictionary:
	return AthleteRoster.division(division)


func weight() -> int:
	return weight_lbs if weight_lbs > 0 else int(division_info().get("limit_lbs", 155))


func height() -> int:
	return height_cm if height_cm > 0 else int(division_info().get("default_height_cm", 178))


func generic_look() -> Dictionary:
	## The CAF face, skin shade and haircut until the model exists: the JSON's
	## "appearance" when set, else stable picks from the id.
	var seed: int = absi(hash(id))
	return {
		"face": int(appearance.get("face", seed % CafProfile.FACE_COUNT)),
		"skin_shade": int(appearance.get("skin_shade", (seed / 7) % CafProfile.SKIN_SHADES.size())),
		"hair_style": int(appearance.get("hair_style", 0)),
	}


func to_profile() -> CafProfile:
	## A CafProfile the arena can field: name, flag, weight, style, the generic
	## look, and every rating shifted so the overall lands on `overall`
	## (then the JSON overrides).
	var profile: CafProfile = CafProfile.new()
	profile.catalog_athlete = true
	profile.first_name = first_name()
	profile.last_name = last_name() if " " in name else ""
	profile.nickname = nickname
	profile.country = flag_code()
	profile.height_cm = height()
	profile.weight_lbs = weight()
	profile.archetype_id = archetype if archetype in CafArchetype.ids() else "guard_player"
	var look: Dictionary = generic_look()
	profile.face = posmod(int(look["face"]), CafProfile.FACE_COUNT)
	profile.skin_shade = posmod(int(look["skin_shade"]), CafProfile.SKIN_SHADES.size())
	profile.hair_style = maxi(int(look["hair_style"]), 0)
	var base: Dictionary = profile.archetype().base_ratings(profile.physique_x())
	var shift: int = overall - profile.overall()
	for key: String in base:
		var target: int = int(ratings[key]) if ratings.has(key) else int(base[key]) + shift
		profile.upgrades[key] = clampi(target, 1, CafArchetype.RATING_MAX) - int(base[key])
	# Strong ratings stop at 99: hand what they lose to the ones with room.
	for _pass: int in range(6):
		var missing: int = (overall - profile.overall()) * base.size()
		var open: Array = base.keys().filter(func(key: String) -> bool: return not ratings.has(key) and int(profile.ratings()[key]) < CafArchetype.RATING_MAX)
		if missing <= 0 or open.is_empty():
			break
		# overall() rounds the mean: aim at its lower edge so it lands exactly.
		missing -= base.size() / 2
		for index: int in range(open.size()):
			var share: int = missing / open.size() + (1 if index < missing % open.size() else 0)
			var key: String = open[index]
			var raised: int = mini(int(profile.ratings()[key]) + share, CafArchetype.RATING_MAX)
			profile.upgrades[key] = raised - int(base[key])
	return profile


func attributes() -> GrapplingAttributes:
	return to_profile().build_attributes()
