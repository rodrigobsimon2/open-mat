class_name CareerCatalog
extends RefCounted
## Fixed career data from the operator's spec "especificacao_do_modo_carreira_v1_5"
## (29/11/2026): the gyms, the weekly
## action blocks, sponsor tiers, media outlets and organizations. Logos are the
## operator's files (assets/career, assets/presentation, assets/venues/bowl/logos);
## the ones the checklist still misses (icons) are
## drawn by CareerStyle. Numbers not in the spec are prototype choices and are
## marked "proto" below.
## Example: CareerCatalog.gym("checkmat")["name"] -> "Checkmat HQ"

const GYM_DIR: String = "res://assets/career/gyms/"
const SPONSOR_DIR: String = "res://assets/career/sponsors/"
const MEDIA_DIR: String = "res://assets/career/media/"
const BOWL_LOGOS: String = "res://assets/venues/bowl/logos/"
## Default origin when none is picked (and for saves from the old
## neighbourhood academy, removed 01/12/2026).
const ORIGIN_GYM: String = "gracie_barra"
## Camp blocks hold training and recovery only (operator 16/12/2026: "no camp só
## recuperação e coisas relacionadas a treino").
const CATEGORIES: PackedStringArray = ["TRAIN", "RECOVERY"]

## A team is a name and a flag (operator 16/12/2026: "não me deixe trocar de academia",
## "valor das mensalidades é sempre o mesmo"): the career starts at one and stays, and
## none charges a fee (operator 20/12/2026: "podemos tirar custo de vida e mensalidade"). No training bonus (operator 01/12/2026).
const GYMS: Array[Dictionary] = [
	{"id": "gracie_barra", "name": "Gracie Barra HQ", "abbr": "GB", "color": Color("#dc2626")},
	{"id": "checkmat", "name": "Checkmat HQ", "abbr": "CM", "color": Color("#1e62d0")},
	{"id": "btt", "name": "BTT (Brazilian Top Team)", "abbr": "BTT", "color": Color("#10b981")},
	{"id": "10th_planet", "name": "10th Planet HQ", "abbr": "10P", "color": Color("#a855f7")},
	{"id": "fight_sports", "name": "Fight Sports", "abbr": "FS", "color": Color("#ef4444")},
	{"id": "six_blades", "name": "Six Blades Jiu-Jitsu", "abbr": "6B", "color": Color("#38bdf8")},
	{"id": "unity", "name": "Unity Jiu-Jitsu", "abbr": "UN", "color": Color("#ec4899")},
	{"id": "b_team", "name": "B-Team Jiu-Jitsu", "abbr": "BT", "color": Color("#f59e0b")},
	{"id": "cobrinha_alliance", "name": "Cobrinha BJJ (Alliance)", "abbr": "AL", "color": Color("#eab308")},
	{"id": "atos_hq", "name": "Atos HQ", "abbr": "AT", "color": Color("#1e62d0")},
	{"id": "aoj", "name": "AOJ (Art of Jiu-Jitsu)", "abbr": "AOJ", "color": Color("#94a3b8")},
	{"id": "new_wave", "name": "New Wave / Kingsway", "abbr": "NW", "color": Color("#d92332")},
]

## Teaching is a weekly switch outside the five blocks (operator 16/12/2026: "as aulas
## não consomem mais um bloco", "consomem o mínimo de energia/fadiga mas também dão sp
## e dinheiro"). Since Mat Coins (same day) a class pays coins only. The block costs
## below are calibration; "train" is the blocks of rating work (CareerTraining).
const TEACHING: Dictionary = {
	"id": "teaching", "name": "TEACHING AT THE GYM", "cash": 0,
	"energy": -5, "fatigue": 1,
}

const ACTIONS: Array[Dictionary] = [
	{"id": "drill", "name": "Technical Drill", "category": "TRAIN", "cash": 0, "energy": -25, "fatigue": 12, "train": 1.0, "icon": "drill"},
	{"id": "sparring", "name": "Heavy Sparring / Open Mat", "category": "TRAIN", "cash": 0, "energy": -30, "fatigue": 18, "train": 1.0, "icon": "sparring"},
	{"id": "weights", "name": "Strength & Performance Training", "category": "TRAIN", "cash": 0, "energy": -20, "fatigue": 10, "train": 1.0, "icon": "drill"},
	{"id": "rest", "name": "Rest at Home", "category": "RECOVERY", "cash": 0, "energy": 15, "fatigue": -15, "icon": "recovery"},
	{"id": "physio", "name": "Physio & Cryotherapy", "category": "RECOVERY", "cash": -150, "energy": 25, "fatigue": -35, "heals": true, "icon": "recovery"},
]

## Three kinds of brand, one deal of each at a time (operator 16/12/2026: "três
## categorias diferentes de patrocínio"): NUTRITION, FIGHTWEAR and SPORTSWEAR
## (CareerSponsorship.conflicts). Fuji Mats and Monster sponsor the events, not the
## athlete (same day): they stay on the arenas and make no offers.
## monthly: what a finished quest pays (the old monthly fee, operator 17/12/2026). goal / goal_target: the brand's quest, a result to reach in
## CareerSponsorship.QUEST_MONTHS (the target grows with the deal level). Tier (1 starter, 2
## regional, 3 global) terms: CareerSponsorship.TIERS; the record each asks for:
## CareerSponsorMerit. Only real brands (operator 15/12/2026).
## tone: how the brand wants its athlete to talk (CareerImage, operator
## 10/12/2026); without it the brand does not mind.
const SPONSOR_CATEGORIES: PackedStringArray = ["NUTRITION", "FIGHTWEAR", "SPORTSWEAR"]
const SPONSORS: Array[Dictionary] = [
	# No Hayabusa (operator 13/12/2026): it already dresses the UFC BJJ and has no kits to
	# sell; a deal in an old save ends on load (CareerState._migrate_sponsor_deals).
	{"id": "tatami", "name": "Tatami Fightwear", "tier": 2, "tone": "humble", "category": "FIGHTWEAR", "monthly": 400, "goal": "wins", "goal_target": 1, "followers_min": 1500, "store": true},
	{"id": "kingz", "name": "Kingz", "tier": 2, "tone": "humble", "category": "FIGHTWEAR", "monthly": 900, "goal": "podiums", "goal_target": 2, "followers_min": 2500},
	{"id": "albino_and_preto", "name": "Albino & Preto", "tier": 2, "category": "FIGHTWEAR", "monthly": 500, "goal": "wins", "goal_target": 1, "followers_min": 1500, "store": true},
	# Operator 02/12/2026: StreetX and Braus (official apparel of the ADCC).
	# "store": true lists a brand in the career STORE before it has kits
	# (CareerStore.brands); brands with kits are listed by their kits.
	{"id": "streetx", "name": "StreetX", "tier": 2, "tone": "trash", "category": "FIGHTWEAR", "monthly": 600, "goal": "wins", "goal_target": 2, "followers_min": 1800, "store": true},
	# Back on 16/12/2026 (operator: "traga de volta a level x black"), retired on 03/12/2026.
	{"id": "levelxblack", "name": "LevelXBlack", "tier": 2, "category": "FIGHTWEAR", "monthly": 500, "goal": "subs", "goal_target": 1, "followers_min": 1700, "store": true},
	{"id": "red_bull", "name": "Red Bull", "tier": 3, "tone": "trash", "category": "NUTRITION", "monthly": 8000, "goal": "wins", "goal_target": 4, "followers_min": 9000},
	{"id": "gatorade", "name": "Gatorade", "tier": 3, "tone": "humble", "category": "NUTRITION", "monthly": 3000, "goal": "wins", "goal_target": 3, "followers_min": 6000},
	{"id": "jocko_fuel", "name": "Jocko Fuel", "tier": 3, "tone": "humble", "category": "NUTRITION", "monthly": 4500, "goal": "subs", "goal_target": 2, "followers_min": 6500},
	{"id": "growth", "name": "Growth Supplements", "tier": 3, "category": "NUTRITION", "monthly": 2000, "goal": "wins", "goal_target": 2, "followers_min": 5000},
	{"id": "adidas", "name": "Adidas", "tier": 3, "tone": "humble", "category": "SPORTSWEAR", "monthly": 5000, "goal": "podiums", "goal_target": 3, "followers_min": 7500},
	{"id": "reebok", "name": "Reebok", "tier": 3, "category": "SPORTSWEAR", "monthly": 4000, "goal": "wins", "goal_target": 3, "followers_min": 6500},
	# Level with the other fightwear brands (operator 18/12/2026: "está mais difícil que o das
	# outras, nivele isso"; it was the one global brand of the kind). The numbers are mine.
	{"id": "braus", "name": "Braus", "tier": 2, "category": "FIGHTWEAR", "monthly": 700, "goal": "podiums", "goal_target": 1, "followers_min": 2000, "store": true},
	{"id": "oakley", "name": "Oakley", "tier": 3, "tone": "humble", "category": "SPORTSWEAR", "monthly": 2500, "goal": "podiums", "goal_target": 2, "followers_min": 5500},
	# The house brand (operator 30/12/2026): the help with the costs of whoever is arriving
	# (CareerSponsorship.welcome, RivalSponsors). It pays far below the others.
	{"id": "open_mat", "name": "Open Mat", "tier": 1, "category": "FIGHTWEAR", "monthly": 150, "goal": "events", "goal_target": 2, "followers_min": 0, "store": true},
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
	"vf_comunica", "hayabusa", "10th_planet", "jocko_fuel", "growth", "connect_cast", "open_mat",  # the last two: operator 19/12/2026
]


static func gym(gym_id: String) -> Dictionary:
	return _find(GYMS, gym_id)


static func action(action_id: String) -> Dictionary:
	## A camp block's activity ({} for an id that left the camp). A block may carry what
	## was chosen for it: action("drill:guard") is the drill (CareerTraining.block_id).
	return _find(ACTIONS, action_id.get_slice(CareerTraining.CHOICE_MARK, 0))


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


## Invented academy owners who invite the athlete to teach a seminar (operator
## 16/12/2026: "o seminário vai de outras pessoas fictícias").
const SEMINAR_HOSTS: Array[Dictionary] = [
	{"name": "Caio Brandt", "gym": "Ironside Grappling", "city": "Denver"},
	{"name": "Marta Okafor", "gym": "Northbank Jiu-Jitsu", "city": "Manchester"},
	{"name": "Henrique Salles", "gym": "Maré Alta BJJ", "city": "Florianópolis"},
	{"name": "Dana Whitlock", "gym": "Harbor Mat Club", "city": "Sydney"},
	{"name": "Tomás Ferreyra", "gym": "Sur Grappling", "city": "Buenos Aires"},
	{"name": "Yuki Aramaki", "gym": "Kita No-Gi", "city": "Osaka"},
]
## The company behind the IBJJF and ADCC broadcasts, as a contract partner
## (CareerMedia.FLO_OFFER) and a sender of messages.
const FLOGRAPPLING: String = "flograppling"


## Who writes for each brand, outlet and organization: invented people (operator
## 18/12/2026: "invente nomes para os representantes de cada marca/podcast/revista etc":
## the logo and then the same name written out was "redundante"; "para flograppling news
## e vf comunica não precisa"). sender id -> [name, role]. Nobody real.
const REPRESENTATIVES: Dictionary = {
	"bjj_heroes": ["Owen Marlowe", "EDITOR"],
	"graciemag": ["Renata Queiroga", "EDITOR"],
	"jj_magazine": ["Paul Deverill", "EDITOR"],
	"jitsmagazine": ["Imogen Astley", "REPORTER"],
	"push_press": ["Bianca Tavora", "REPORTER"],
	"mental_models": ["Gideon Farrow", "PODCAST HOST"],
	"connect_cast": ["Murilo Vasques", "PODCAST HOST"],
	"rogan": ["Travis Kolb", "BOOKING PRODUCER"],
	"bjj_fanatics": ["Elliot Brandao", "INSTRUCTIONALS"],
	"tatami": ["Rhys Pemberton", "ATHLETE PARTNERSHIPS"],
	"kingz": ["Noelle Ibarra", "ATHLETE PARTNERSHIPS"],
	"albino_and_preto": ["Kenzo Almeida", "ATHLETE PARTNERSHIPS"],
	"streetx": ["Jarrah Coelho", "ATHLETE PARTNERSHIPS"],
	"levelxblack": ["Dario Venn", "ATHLETE PARTNERSHIPS"],
	"braus": ["Tess Harrigan", "ATHLETE PARTNERSHIPS"],
	"open_mat": ["Caio Brandt", "ATHLETE SUPPORT"],
	"red_bull": ["Anika Brodersen", "ATHLETE MARKETING"],
	"gatorade": ["Malcolm Reyes", "ATHLETE MARKETING"],
	"jocko_fuel": ["Wade Kessler", "ATHLETE MARKETING"],
	"growth": ["Larissa Pontual", "ATHLETE MARKETING"],
	"adidas": ["Katrin Oswald", "ATHLETE MARKETING"],
	"reebok": ["Desmond Achebe", "ATHLETE MARKETING"],
	"oakley": ["Sienna Varga", "ATHLETE MARKETING"],
	"IBJJF": ["Helena Sarmento", "ATHLETE RELATIONS"],
	"ADCC": ["Farid Nasser", "ATHLETE RELATIONS"],
	"UFC BJJ": ["Colin Brightwater", "MATCHMAKER"],
	"flograppling": ["Marissa Dunne", "TALENT RELATIONS"],
}


static func sender_label(sender_id: String) -> String:
	## The name a conversation goes by: the person who writes, else the sender's own.
	## Example: sender_label("kingz") -> "Noelle Ibarra"; sender_label("flo_news") -> "FLOGRAPPLING NEWS"
	var who: Dictionary = sender(sender_id)
	return str(who.get("person", who["name"]))


static func sender(sender_id: String) -> Dictionary:
	## Who a message is from: a media outlet, a brand, an organization, a broadcaster or
	## the athlete's academy; anything else is a person, shown by the id itself. With a
	## representative, "person" and "role" too (REPRESENTATIVES).
	## Example: sender("kingz") -> {"name": "Kingz", "logo": "res://…/kingz.png", "person": "Noelle Ibarra", "role": "ATHLETE PARTNERSHIPS"}
	var who: Dictionary = _sender(sender_id)
	if REPRESENTATIVES.has(sender_id):
		who["person"] = REPRESENTATIVES[sender_id][0]
		who["role"] = REPRESENTATIVES[sender_id][1]
	return who


static func _sender(sender_id: String) -> Dictionary:
	if OUTLETS.has(sender_id):
		return {"name": OUTLETS[sender_id]["name"], "logo": OUTLETS[sender_id]["logo"]}
	if not sponsor(sender_id).is_empty():
		return {"name": sponsor(sender_id)["name"], "logo": sponsor_logo(sender_id)}
	if ORGS.has(sender_id):
		return {"name": sender_id, "logo": ORGS[sender_id]["logo"]}
	if STREAMS.has(sender_id):
		return {"name": STREAMS[sender_id]["name"], "logo": STREAMS[sender_id]["logo"]}
	if not gym(sender_id).is_empty():
		return {"name": gym(sender_id)["name"], "logo": gym_logo(sender_id)}
	return {"name": sender_id, "logo": ""}
