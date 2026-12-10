class_name CareerCatalog
extends RefCounted
## Fixed career data from the operator's spec "especificacao_do_modo_carreira_v1_5"
## (29/11/2026): No-Gi gyms with monthly fee and entry requirements, the weekly
## action blocks, sponsor tiers, media outlets and organizations. Logos are the
## operator's files (assets/career, assets/presentation, assets/venues/bowl/logos);
## the ones the checklist still misses (Tier 1 sponsors, icons) are
## drawn by CareerStyle. Numbers not in the spec are prototype choices and are
## marked "proto" below.
## Example: CareerCatalog.gym("checkmat")["cost"] -> 500

const GYM_DIR: String = "res://assets/career/gyms/"
const SPONSOR_DIR: String = "res://assets/career/sponsors/"
const MEDIA_DIR: String = "res://assets/career/media/"
const BOWL_LOGOS: String = "res://assets/venues/bowl/logos/"
## Default origin when none is picked (and for saves from the old
## neighbourhood academy, removed 01/12/2026).
const ORIGIN_GYM: String = "gracie_barra"
const CATEGORIES: PackedStringArray = ["TRAIN", "SIDE HUSTLE", "MEDIA", "RECOVERY"]

## No training bonus (operator 01/12/2026: "remova os bonus de academia"): a
## team differs by fee, prestige and who trains there. The career starts at
## any of them (the academy that made you a black belt); switching later needs
## overall_min (CafProfile overall) and hype_min (doubled for traditional teams
## while tagged Creonte). Ordered by entry requirement. Requirements are proto.
const GYMS: Array[Dictionary] = [
	{"id": "gracie_barra", "name": "Gracie Barra HQ", "city": "Irvine, CA", "local_venues": ["Los Angeles", "Anaheim"], "cost": 550, "traditional": true, "overall_min": 63, "hype_min": 300, "abbr": "GB", "color": Color("#dc2626")},
	{"id": "checkmat", "name": "Checkmat HQ", "city": "Signal Hill, CA", "local_venues": ["Los Angeles", "Anaheim"], "cost": 500, "traditional": false, "overall_min": 63, "hype_min": 400, "abbr": "CM", "color": Color("#1e62d0")},
	{"id": "btt", "name": "BTT (Brazilian Top Team)", "city": "Boca Raton, FL", "local_venues": ["Miami"], "cost": 500, "traditional": true, "overall_min": 64, "hype_min": 500, "abbr": "BTT", "color": Color("#10b981")},
	{"id": "10th_planet", "name": "10th Planet HQ", "city": "Los Angeles, CA", "local_venues": ["Los Angeles", "Anaheim"], "cost": 500, "traditional": false, "overall_min": 64, "hype_min": 500, "abbr": "10P", "color": Color("#a855f7")},
	{"id": "fight_sports", "name": "Fight Sports", "city": "Miami, FL", "local_venues": ["Miami"], "cost": 550, "traditional": false, "overall_min": 65, "hype_min": 600, "abbr": "FS", "color": Color("#ef4444")},
	{"id": "six_blades", "name": "Six Blades Jiu-Jitsu", "city": "Austin, TX / San Diego", "local_venues": ["Austin", "San Diego"], "cost": 550, "traditional": true, "overall_min": 65, "hype_min": 600, "abbr": "6B", "color": Color("#38bdf8")},
	{"id": "unity", "name": "Unity Jiu-Jitsu", "city": "New York, NY", "local_venues": ["New York"], "cost": 550, "traditional": true, "overall_min": 65, "hype_min": 700, "abbr": "UN", "color": Color("#ec4899")},
	{"id": "b_team", "name": "B-Team Jiu-Jitsu", "city": "Austin, TX", "local_venues": ["Austin"], "cost": 550, "traditional": false, "overall_min": 66, "hype_min": 800, "abbr": "BT", "color": Color("#f59e0b")},
	{"id": "cobrinha_alliance", "name": "Cobrinha BJJ (Alliance)", "city": "Los Angeles, CA", "local_venues": ["Los Angeles", "Anaheim"], "cost": 600, "traditional": true, "overall_min": 67, "hype_min": 900, "abbr": "AL", "color": Color("#eab308")},
	{"id": "atos_hq", "name": "Atos HQ", "city": "San Diego, CA", "local_venues": ["San Diego"], "cost": 600, "traditional": true, "overall_min": 67, "hype_min": 1000, "abbr": "AT", "color": Color("#1e62d0")},
	{"id": "aoj", "name": "AOJ (Art of Jiu-Jitsu)", "city": "Costa Mesa, CA", "local_venues": ["Los Angeles", "Anaheim"], "cost": 650, "traditional": true, "overall_min": 68, "hype_min": 1000, "abbr": "AOJ", "color": Color("#94a3b8")},
	{"id": "new_wave", "name": "New Wave / Kingsway", "city": "Austin, TX", "local_venues": ["Austin"], "cost": 700, "traditional": true, "overall_min": 70, "hype_min": 1500, "abbr": "NW", "color": Color("#d92332")},
]

## full_week occupies the whole camp; weekend_only uses the Sat–Sun block.
## invite_only: needs an accepted invite (CareerMedia.booking_invite), operator
## 05/12/2026: "pra gravar instrucional e dar seminário tem que ser convidado".
## The same day Private Class, Content Day and the Wrestling & Takedown Clinic
## left ("tá com muita coisa pra ganhar hype") and resting at home costs hype.
const TEACHING: Dictionary = {
	"id": "teaching", "name": "TEACHING AT THE GYM", "cash": 0,
	"energy": -15, "fatigue": 5, "sp": 0, "hype": 0,
}

const ACTIONS: Array[Dictionary] = [
	{"id": "drill", "name": "Technical Drill", "category": "TRAIN", "cash": 0, "energy": -25, "fatigue": 12, "sp": 1, "hype": 0, "area": "submission", "icon": "drill"},
	{"id": "sparring", "name": "Heavy Sparring / Open Mat", "category": "TRAIN", "cash": 0, "energy": -35, "fatigue": 22, "sp": 1, "hype": 25, "area": "cardio", "icon": "sparring"},
	{"id": "weights", "name": "Strength & Performance Training", "category": "TRAIN", "cash": 0, "energy": -20, "fatigue": 14, "sp": 1, "hype": 0, "icon": "drill"},
	{"id": "referee", "name": "Referee a Regional Open", "category": "SIDE HUSTLE", "cash": 40, "energy": -25, "fatigue": 18, "sp": 0, "hype": 10, "overall_min": 62, "weekend_only": true, "icon": "referee"},
	{"id": "seminar", "name": "Seminar", "category": "SIDE HUSTLE", "cash": 800, "energy": -15, "fatigue": 10, "sp": 0, "hype": 60, "hype_min": 4000, "overall_min": 79, "wins_min": 24, "grand_slam_title": true, "invite_only": true, "icon": "seminar"},
	{"id": "instructional", "name": "Record Instructional (BJJ Fanatics)", "category": "MEDIA", "cash": 0, "energy": -40, "fatigue": 20, "sp": 0, "hype": 120, "hype_min": 1500, "full_week": true, "invite_only": true, "icon": "instructional"},
	{"id": "rest", "name": "Rest at Home", "category": "RECOVERY", "cash": 0, "energy": 15, "fatigue": -15, "sp": 0, "hype": -15, "icon": "recovery"},
	{"id": "physio", "name": "Physio & Cryotherapy", "category": "RECOVERY", "cash": -150, "energy": 25, "fatigue": -35, "sp": 0, "hype": 0, "heals": true, "icon": "recovery"},
]

## niches: the categories the brand wants exclusive (operator 01/12/2026: "tem
## de haver conflitos com os sponsors ... quais são do mesmo nicho"): two
## brands sharing one never sign together (CareerSponsorship.conflicts). KIT is
## what the athlete wears on the mat (BJJ labels, fight gear, sportswear);
## BEVERAGE energy and sports drinks; Jocko Fuel sells drinks and supplements.
## monthly: $ per month; perk for Tier 1. Tier terms, bonuses and calls:
## CareerSponsorship.TIERS.
## tone: how the brand wants its athlete to talk (CareerImage, operator
## 10/12/2026); without it the brand does not mind.
const SPONSORS: Array[Dictionary] = [
	{"id": "acai", "name": "Local Açaí Bar", "tier": 1, "tone": "humble", "niches": ["FOOD"], "monthly": 0, "perk": "-25% Living Cost", "hype_min": 0, "abbr": "AÇ", "color": Color("#7c3aed")},
	{"id": "pharmacy", "name": "Compounding Pharmacy", "tier": 1, "niches": ["SUPPLEMENTS"], "monthly": 0, "perk": "-10 Fatigue / month", "hype_min": 0, "abbr": "RX", "color": Color("#059669")},
	{"id": "barber", "name": "Corner Barbershop", "tier": 1, "tone": "trash", "niches": ["GROOMING"], "monthly": 0, "perk": "+40 Hype / month", "perk_hype": 40, "hype_min": 0, "abbr": "BB", "color": Color("#b45309")},
	{"id": "hayabusa", "name": "Hayabusa", "tier": 2, "tone": "trash", "niches": ["KIT"], "monthly": 600, "goal": "podiums", "goal_target": 2, "hype_min": 900, "logo": BOWL_LOGOS + "hayabusa.png"},
	{"id": "tatami", "name": "Tatami Fightwear", "tier": 2, "tone": "humble", "niches": ["KIT"], "monthly": 400, "goal": "wins", "goal_target": 1, "hype_min": 600, "store": true},
	{"id": "kingz", "name": "Kingz", "tier": 2, "tone": "humble", "niches": ["KIT"], "monthly": 900, "goal": "podiums", "goal_target": 2, "hype_min": 1400},
	{"id": "albino_and_preto", "name": "Albino & Preto", "tier": 2, "niches": ["KIT"], "monthly": 500, "goal": "wins", "goal_target": 1, "hype_min": 600, "store": true},
	# Operator 02/12/2026: StreetX and Braus (official apparel of the ADCC).
	# "store": true lists a brand in the career STORE before it has kits
	# (CareerStore.brands); brands with kits are listed by their kits.
	{"id": "streetx", "name": "StreetX", "tier": 2, "tone": "trash", "niches": ["KIT"], "monthly": 600, "goal": "wins", "goal_target": 2, "hype_min": 800, "store": true},
	{"id": "fuji_mats", "name": "Fuji Mats", "tier": 2, "tone": "humble", "niches": ["MATS"], "monthly": 1200, "goal": "podiums", "goal_target": 2, "hype_min": 1800, "logo": BOWL_LOGOS + "fuji_mats.png"},
	{"id": "monster", "name": "Monster Energy", "tier": 3, "tone": "trash", "niches": ["BEVERAGE"], "monthly": 6000, "goal": "subs", "goal_target": 3, "hype_min": 6000, "logo": BOWL_LOGOS + "monster.png"},
	{"id": "red_bull", "name": "Red Bull", "tier": 3, "tone": "trash", "niches": ["BEVERAGE"], "monthly": 8000, "goal": "wins", "goal_target": 4, "hype_min": 7500},
	{"id": "gatorade", "name": "Gatorade", "tier": 3, "tone": "humble", "niches": ["BEVERAGE"], "monthly": 3000, "goal": "wins", "goal_target": 3, "hype_min": 4000},
	{"id": "jocko_fuel", "name": "Jocko Fuel", "tier": 3, "tone": "humble", "niches": ["BEVERAGE", "SUPPLEMENTS"], "monthly": 4500, "goal": "subs", "goal_target": 2, "hype_min": 4500},
	{"id": "growth", "name": "Growth Supplements", "tier": 3, "niches": ["SUPPLEMENTS"], "monthly": 2000, "goal": "wins", "goal_target": 2, "hype_min": 3000},
	{"id": "adidas", "name": "Adidas", "tier": 3, "tone": "humble", "niches": ["KIT"], "monthly": 5000, "goal": "podiums", "goal_target": 3, "hype_min": 5000},
	{"id": "reebok", "name": "Reebok", "tier": 3, "niches": ["KIT"], "monthly": 4000, "goal": "wins", "goal_target": 3, "hype_min": 4500},
	{"id": "braus", "name": "Braus", "tier": 3, "niches": ["KIT"], "monthly": 3500, "goal": "podiums", "goal_target": 2, "hype_min": 4000, "store": true},
	{"id": "oakley", "name": "Oakley", "tier": 3, "tone": "humble", "niches": ["EYEWEAR"], "monthly": 2500, "goal": "podiums", "goal_target": 2, "hype_min": 3500},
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
}
const STREAMS: Dictionary = {
	"youtube": {"name": "YouTube", "logo": MEDIA_DIR + "youtube_one.png"},
	"flograppling": {"name": "FloGrappling", "logo": MEDIA_DIR + "flograppling.png"},
	"ufc_fight_pass": {"name": "UFC Fight Pass", "logo": BOWL_LOGOS + "fight_pass.png"},
	"prime_video": {"name": "Prime Video", "logo": MEDIA_DIR + "prime_video.png"},
	"canal_combate": {"name": "Canal Combate", "logo": MEDIA_DIR + "canal_combate.png"},
}
## Who breaks the news (operator 05/12/2026): FloGrappling covers its own
## events, IBJJF and ADCC (Opens and Grand Slams alike); the rest (UFC BJJ,
## sponsors, career moves) comes from the general press.
const FLO_NEWS: String = "flo_news"
const GENERAL_NEWS: String = "vf_comunica"
const FLO_ORGS: PackedStringArray = ["IBJJF", "ADCC"]
## MatFeed outlets (portals, magazines, podcasts, interviews).
static func news_outlet(org: String) -> String:
	## news_outlet("ADCC") -> "flo_news"; news_outlet("UFC BJJ") -> "vf_comunica"
	return FLO_NEWS if org in FLO_ORGS else GENERAL_NEWS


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
	"unity", "adidas", "oakley", "streetx", "braus", "reebok", "albino_and_preto", "tatami", "gatorade",
	"jitsmagazine", "kingz", "fight_sports", "push_press_bjj",
	"six_blades", "bjj_mental_models", "red_bull", "b_team", "bjj_heroes", "youtube_one",
	"vf_comunica", "hayabusa", "10th_planet", "jocko_fuel",
]
## Fixed monthly living cost (housing + food), proto.
const LIVING_COST: int = 850


static func gym(gym_id: String) -> Dictionary:
	return _find(GYMS, gym_id)


static func action(action_id: String) -> Dictionary:
	if action_id == TEACHING["id"]:
		return TEACHING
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
	## Empty when the gym has no logo file (CareerStyle draws a shield).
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
