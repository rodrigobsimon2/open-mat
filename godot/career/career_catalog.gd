class_name CareerCatalog
extends RefCounted
## Fixed career data from the operator's spec "especificacao_do_modo_carreira_v1_5"
## (29/11/2026): No-Gi gyms with monthly fee and training bonus, the weekly
## action blocks, sponsor tiers, media outlets and organizations. Logos are the
## operator's files (assets/career, assets/presentation, assets/venues/bowl/logos);
## the ones the checklist still misses (local gym, Tier 1 sponsors, icons) are
## drawn by CareerStyle. Numbers not in the spec are prototype choices and are
## marked "proto" below.
## Example: CareerCatalog.gym("checkmat")["cost"] -> 500

const GYM_DIR: String = "res://assets/career/gyms/"
const SPONSOR_DIR: String = "res://assets/career/sponsors/"
const MEDIA_DIR: String = "res://assets/career/media/"
const BOWL_LOGOS: String = "res://assets/venues/bowl/logos/"
const ORIGIN_GYM: String = "local_gym"
const CATEGORIES: PackedStringArray = ["TRAIN", "SIDE HUSTLE", "MEDIA", "RECOVERY"]

## bonus: GrapplingAttributes-style rating key -> multiplier on drill/sparring SP
## (the spec's "+25% strength" read as +25% skill points toward that area).
const GYMS: Array[Dictionary] = [
	{"id": "local_gym", "name": "Neighborhood Academy", "city": "Hometown", "cost": 100, "bonus_text": "Base 1.0x · Free if you teach", "bonus": {}, "traditional": false, "hype_min": 0, "abbr": "NA", "color": Color("#64748b")},
	{"id": "new_wave", "name": "New Wave / Kingsway", "city": "Austin, TX", "cost": 700, "bonus_text": "+30% Sub Offense & Fight IQ", "bonus": {"submission": 1.3, "fight_iq": 1.3}, "traditional": true, "hype_min": 1500, "abbr": "NW", "color": Color("#d92332")},
	{"id": "b_team", "name": "B-Team Jiu-Jitsu", "city": "Austin, TX", "cost": 550, "bonus_text": "+25% Grappling Offense · +20% Hype", "bonus": {"takedown": 1.25, "hype": 1.2}, "traditional": false, "hype_min": 800, "abbr": "BT", "color": Color("#f59e0b")},
	{"id": "atos_hq", "name": "Atos HQ", "city": "San Diego, CA", "cost": 600, "bonus_text": "+25% Passing & Cardio", "bonus": {"top": 1.25, "cardio": 1.25}, "traditional": true, "hype_min": 1000, "abbr": "AT", "color": Color("#1e62d0")},
	{"id": "aoj", "name": "AOJ (Art of Jiu-Jitsu)", "city": "Costa Mesa, CA", "cost": 650, "bonus_text": "+25% Fight IQ & Guard Defense", "bonus": {"fight_iq": 1.25, "bottom": 1.25}, "traditional": true, "hype_min": 1000, "abbr": "AOJ", "color": Color("#94a3b8")},
	{"id": "fight_sports", "name": "Fight Sports", "city": "Miami, FL", "cost": 550, "bonus_text": "+25% Strength & Finishing Pace", "bonus": {"strength": 1.25, "submission": 1.1}, "traditional": false, "hype_min": 600, "abbr": "FS", "color": Color("#ef4444")},
	{"id": "six_blades", "name": "Six Blades Jiu-Jitsu", "city": "Austin, TX / San Diego", "cost": 550, "bonus_text": "+25% Defense & Heavy Pressure", "bonus": {"bottom": 1.25, "top": 1.1}, "traditional": true, "hype_min": 600, "abbr": "6B", "color": Color("#38bdf8")},
	{"id": "gracie_barra", "name": "Gracie Barra HQ", "city": "Irvine, CA", "cost": 550, "bonus_text": "+25% Fundamentals & Cardio · Seminar network", "bonus": {"cardio": 1.25, "clinch": 1.15}, "traditional": true, "hype_min": 300, "abbr": "GB", "color": Color("#dc2626")},
	{"id": "btt", "name": "BTT (Brazilian Top Team)", "city": "Boca Raton, FL", "cost": 500, "bonus_text": "+25% Takedowns & Top Pressure", "bonus": {"takedown": 1.25, "top": 1.1}, "traditional": true, "hype_min": 500, "abbr": "BTT", "color": Color("#10b981")},
	{"id": "checkmat", "name": "Checkmat HQ", "city": "Signal Hill, CA", "cost": 500, "bonus_text": "+25% Strength & Positional Control", "bonus": {"strength": 1.25, "top": 1.1}, "traditional": false, "hype_min": 400, "abbr": "CM", "color": Color("#1e62d0")},
	{"id": "cobrinha_alliance", "name": "Cobrinha BJJ (Alliance)", "city": "Los Angeles, CA", "cost": 600, "bonus_text": "+25% Cardio & Guard Defense", "bonus": {"cardio": 1.25, "bottom": 1.25}, "traditional": true, "hype_min": 900, "abbr": "AL", "color": Color("#eab308")},
	{"id": "10th_planet", "name": "10th Planet HQ", "city": "Los Angeles, CA", "cost": 500, "bonus_text": "+30% Sub Offense (Rubber Guard & Leg Locks)", "bonus": {"submission": 1.3}, "traditional": false, "hype_min": 500, "abbr": "10P", "color": Color("#a855f7")},
	{"id": "unity", "name": "Unity Jiu-Jitsu", "city": "New York, NY", "cost": 550, "bonus_text": "+25% Cardio & Grit Under Pressure", "bonus": {"cardio": 1.25, "explosion": 1.1}, "traditional": true, "hype_min": 700, "abbr": "UN", "color": Color("#ec4899")},
]

## slots: how many weekly blocks it fills; slot_only: the one slot it allows (proto).
const ACTIONS: Array[Dictionary] = [
	{"id": "drill", "name": "Technical Drill", "category": "TRAIN", "cash": 0, "energy": -25, "fatigue": 12, "sp": 1, "hype": 0, "area": "submission", "icon": "drill"},
	{"id": "sparring", "name": "Heavy Sparring / Open Mat", "category": "TRAIN", "cash": 0, "energy": -35, "fatigue": 22, "sp": 2, "hype": 25, "area": "cardio", "icon": "sparring"},
	{"id": "wrestling", "name": "Wrestling & Takedown Clinic", "category": "TRAIN", "cash": 0, "energy": -30, "fatigue": 16, "sp": 1, "hype": 10, "area": "takedown", "icon": "drill"},
	{"id": "private_class", "name": "Private Class", "category": "SIDE HUSTLE", "cash": 120, "energy": -20, "fatigue": 15, "sp": 0, "hype": 0, "icon": "private_class"},
	{"id": "referee", "name": "Referee a Regional Open", "category": "SIDE HUSTLE", "cash": 200, "energy": -25, "fatigue": 18, "sp": 0, "hype": 10, "slot_only": 2, "icon": "referee"},
	{"id": "seminar", "name": "Seminar", "category": "SIDE HUSTLE", "cash": 800, "energy": -15, "fatigue": 10, "sp": 0, "hype": 60, "hype_min": 500, "icon": "seminar"},
	{"id": "content", "name": "Content Day (Social Media)", "category": "MEDIA", "cash": 0, "energy": -10, "fatigue": 5, "sp": 0, "hype": 70, "icon": "podcast"},
	{"id": "instructional", "name": "Record Instructional (BJJ Fanatics)", "category": "MEDIA", "cash": 0, "energy": -40, "fatigue": 20, "sp": 0, "hype": 120, "hype_min": 1500, "slots": 3, "icon": "instructional"},
	{"id": "rest", "name": "Rest at Home", "category": "RECOVERY", "cash": 0, "energy": 15, "fatigue": -15, "sp": 0, "hype": 0, "icon": "recovery"},
	{"id": "physio", "name": "Physio & Cryotherapy", "category": "RECOVERY", "cash": -150, "energy": 25, "fatigue": -35, "sp": 0, "hype": 0, "heals": true, "icon": "recovery"},
]

## slot: GEAR / SUPPLEMENT / LOCAL; monthly: $ per month; perk for Tier 1.
const SPONSORS: Array[Dictionary] = [
	{"id": "acai", "name": "Local Açaí Bar", "tier": 1, "slot": "LOCAL", "monthly": 0, "perk": "-25% Living Cost", "hype_min": 0, "abbr": "AÇ", "color": Color("#7c3aed")},
	{"id": "pharmacy", "name": "Compounding Pharmacy", "tier": 1, "slot": "SUPPLEMENT", "monthly": 0, "perk": "-10 Fatigue / month", "hype_min": 0, "abbr": "RX", "color": Color("#059669")},
	{"id": "barber", "name": "Corner Barbershop", "tier": 1, "slot": "LOCAL", "monthly": 0, "perk": "-25% Living Cost", "hype_min": 0, "abbr": "BB", "color": Color("#b45309")},
	{"id": "shoyoroll", "name": "Shoyoroll", "tier": 2, "slot": "GEAR", "monthly": 800, "goal": "wins", "goal_target": 2, "hype_min": 1200},
	{"id": "venum", "name": "Venum", "tier": 2, "slot": "GEAR", "monthly": 700, "goal": "wins", "goal_target": 2, "hype_min": 1000},
	{"id": "hayabusa", "name": "Hayabusa", "tier": 2, "slot": "GEAR", "monthly": 600, "goal": "podiums", "goal_target": 2, "hype_min": 900, "logo": BOWL_LOGOS + "hayabusa.png"},
	{"id": "tatami", "name": "Tatami Fightwear", "tier": 2, "slot": "GEAR", "monthly": 400, "goal": "wins", "goal_target": 1, "hype_min": 600},
	{"id": "levelxblack", "name": "LevelXBlack", "tier": 2, "slot": "GEAR", "monthly": 500, "goal": "subs", "goal_target": 1, "hype_min": 700},
	{"id": "kingz", "name": "Kingz", "tier": 2, "slot": "GEAR", "monthly": 900, "goal": "podiums", "goal_target": 2, "hype_min": 1400},
	{"id": "albino_and_preto", "name": "Albino & Preto", "tier": 2, "slot": "GEAR", "monthly": 500, "goal": "wins", "goal_target": 1, "hype_min": 600},
	{"id": "fuji_mats", "name": "Fuji Mats", "tier": 2, "slot": "LOCAL", "monthly": 1200, "goal": "podiums", "goal_target": 2, "hype_min": 1800, "logo": BOWL_LOGOS + "fuji_mats.png"},
	{"id": "monster", "name": "Monster Energy", "tier": 3, "slot": "SUPPLEMENT", "monthly": 6000, "goal": "subs", "goal_target": 3, "hype_min": 6000, "logo": BOWL_LOGOS + "monster.png"},
	{"id": "red_bull", "name": "Red Bull", "tier": 3, "slot": "SUPPLEMENT", "monthly": 8000, "goal": "wins", "goal_target": 4, "hype_min": 7500},
	{"id": "gatorade", "name": "Gatorade", "tier": 3, "slot": "SUPPLEMENT", "monthly": 3000, "goal": "wins", "goal_target": 3, "hype_min": 4000},
	{"id": "jocko_fuel", "name": "Jocko Fuel", "tier": 3, "slot": "SUPPLEMENT", "monthly": 4500, "goal": "subs", "goal_target": 2, "hype_min": 4500},
	{"id": "growth", "name": "Growth Supplements", "tier": 3, "slot": "SUPPLEMENT", "monthly": 2000, "goal": "wins", "goal_target": 2, "hype_min": 3000},
	{"id": "adidas", "name": "Adidas", "tier": 3, "slot": "GEAR", "monthly": 5000, "goal": "podiums", "goal_target": 3, "hype_min": 5000},
	{"id": "reebok", "name": "Reebok", "tier": 3, "slot": "GEAR", "monthly": 4000, "goal": "wins", "goal_target": 3, "hype_min": 4500},
	{"id": "oakley", "name": "Oakley", "tier": 3, "slot": "LOCAL", "monthly": 2500, "goal": "podiums", "goal_target": 2, "hype_min": 3500},
]

const ORGS: Dictionary = {
	"IBJJF": {"logo": "res://assets/presentation/ibjjf-logo.svg", "color": Color("#1e62d0")},
	"UFC BJJ": {
		"logo": "res://assets/presentation/ufc-bjj-logo.png",
		# White "BJJ" turned graphite for light plates (the calendar's events).
		"logo_light": "res://assets/presentation/ufc-bjj-logo-on-light.png",
		"color": Color("#d92332"),
	},
	"ADCC": {"logo": "res://assets/presentation/adcc-logo.png", "color": Color("#d97706")},
	"ONE": {"logo": "res://assets/presentation/one-championship-logo.png", "color": Color("#059669")},
}
const STREAMS: Dictionary = {
	"youtube": {"name": "YouTube", "logo": MEDIA_DIR + "youtube_one.png"},
	"flograppling": {"name": "FloGrappling", "logo": MEDIA_DIR + "flograppling.png"},
	"ufc_fight_pass": {"name": "UFC Fight Pass", "logo": BOWL_LOGOS + "fight_pass.png"},
	"prime_video": {"name": "Prime Video", "logo": MEDIA_DIR + "prime_video.png"},
	"canal_combate": {"name": "Canal Combate", "logo": MEDIA_DIR + "canal_combate.png"},
}
## MatFeed outlets (portals, magazines, podcasts, interviews).
const OUTLETS: Dictionary = {
	"flo_news": {"name": "FLOGRAPPLING NEWS", "logo": MEDIA_DIR + "flograppling.png"},
	"bjj_heroes": {"name": "BJJ HEROES", "logo": MEDIA_DIR + "bjj_heroes.png"},
	"graciemag": {"name": "GRACIEMAG", "logo": MEDIA_DIR + "graciemag_logo.png"},
	"jj_magazine": {"name": "JIU-JITSU MAGAZINE", "logo": MEDIA_DIR + "jj_magazine_logo.png"},
	"vf_comunica": {"name": "VF COMUNICA", "logo": MEDIA_DIR + "vf_comunica.png"},
	"jitsmagazine": {"name": "JITSMAGAZINE", "logo": MEDIA_DIR + "jitsmagazine.png"},
	"push_press": {"name": "PUSH PRESS BJJ", "logo": MEDIA_DIR + "push_press_bjj.png"},
	"mental_models": {"name": "BJJ MENTAL MODELS", "logo": MEDIA_DIR + "bjj_mental_models.png"},
	"connect_cast": {"name": "CONNECT CAST", "logo": MEDIA_DIR + "connect_cast.png"},
	"rogan": {"name": "JOE ROGAN EXPERIENCE", "logo": MEDIA_DIR + "joe_rogan_experience.png"},
	"bjj_fanatics": {"name": "BJJ FANATICS", "logo": MEDIA_DIR + "bjj_fanatics.png"},
}
## Logos whose mark is dark (mean luminance < 0.25, measured 29/11/2026):
## CareerStyle puts them on a light plate so they read on the charcoal panels.
const DARK_LOGOS: PackedStringArray = [
	"unity", "adidas", "oakley", "reebok", "albino_and_preto", "tatami", "gatorade",
	"jitsmagazine", "shoyoroll", "venum", "kingz", "fight_sports", "push_press_bjj",
	"six_blades", "bjj_mental_models", "red_bull", "b_team", "bjj_heroes", "youtube_one",
	"vf_comunica", "hayabusa", "10th_planet", "jocko_fuel",
]
## Fixed monthly living cost (housing + food), proto.
const LIVING_COST: int = 850


static func gym(gym_id: String) -> Dictionary:
	return _find(GYMS, gym_id)


static func action(action_id: String) -> Dictionary:
	return _find(ACTIONS, action_id)


static func sponsor(sponsor_id: String) -> Dictionary:
	return _find(SPONSORS, sponsor_id)


static func _find(table: Array[Dictionary], entry_id: String) -> Dictionary:
	for entry: Dictionary in table:
		if str(entry["id"]) == entry_id:
			return entry
	return {}


static func actions_in(category: String) -> Array[Dictionary]:
	var found: Array[Dictionary] = []
	for entry: Dictionary in ACTIONS:
		if str(entry["category"]) == category:
			found.append(entry)
	return found


static func gym_logo(gym_id: String) -> String:
	## Empty for the origin gym (CareerStyle draws a generic shield).
	var path: String = GYM_DIR + gym_id + ".png"
	return path if ResourceLoader.exists(path) else ""


static func sponsor_logo(sponsor_id: String) -> String:
	var entry: Dictionary = sponsor(sponsor_id)
	if entry.has("logo"):
		return str(entry["logo"])
	var path: String = SPONSOR_DIR + sponsor_id + ".png"
	return path if ResourceLoader.exists(path) else ""


static func is_dark_logo(path: String) -> bool:
	return path.get_file().get_basename() in DARK_LOGOS
