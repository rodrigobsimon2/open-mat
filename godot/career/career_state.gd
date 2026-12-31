class_name CareerState
extends RefCounted
## Typed career save (spec v1.5 §1), linked to the created fighter (CafProfile:
## name, ratings, skill points and record live there, so Gym & Skills spends
## the same points as Create a Fighter). Starts in 2026 (even years have the
## ADCC Worlds), $600 cash, no contract, at the origin gym picked on entry.
## Example: var career := CareerState.new_career(); career.save()

const SAVE_PATH: String = "user://open_mat/career_save.json"
const START_YEAR: int = 2026
## Every career fighter starts at 21 (operator 13/12/2026).
const START_AGE: int = 21
const START_CASH: int = 600
const SLOT_COUNT: int = 5
const FULL_ENERGY: int = 100
const SLOT_TITLES: PackedStringArray = [
	"SLOT 1 · MON–TUE", "SLOT 2 · WED", "SLOT 3 · THU", "SLOT 4 · FRI", "SLOT 5 · SAT–SUN",
]
## First and last weekday of each block, with Monday at index 0.
const SLOT_DAYS: Array[Vector2i] = [
	Vector2i(0, 1), Vector2i(2, 2), Vector2i(3, 3), Vector2i(4, 4), Vector2i(5, 6),
]
const WEEKEND_SLOT: int = SLOT_COUNT - 1

var year: int = START_YEAR
var month: int = 1
var week: int = 1
var cash: int = START_CASH
var debt: int = 0
var weekly_energy: int = FULL_ENERGY
const MIN_FATIGUE: int = 1
const MAX_FATIGUE: int = 100
var monthly_fatigue: int = MIN_FATIGUE:
	set(value):
		monthly_fatigue = clampi(value, MIN_FATIGUE, MAX_FATIGUE)
		if monthly_fatigue == MAX_FATIGUE:
			CareerInjury.overuse(self)
## Fraction of a skill point carried between weeks (the overtraining cut
## makes training pay fractions: CareerWeek.run_week).
## Camp work banked toward each rating's next free point (CareerTraining), by rating key.
var training: Dictionary = {}
## What the sessions played this week are worth, by block ("1" -> 1.35): the week pays
## the block times it, and a block nobody played pays 1.0 (CareerTraining.grade_block).
var session_grades: Dictionary = {}
var followers: int = 150
var active_gym_id: String = CareerCatalog.ORIGIN_GYM
var teaching_at_gym: bool = false
## Classes taught this month, by academy id (one academy since 16/12/2026).
var coaching_weeks_by_gym: Dictionary = {}
var last_coaching_stamp: int = -1
## The injury he carries, {} when healthy (CareerInjury): {"part", "grade", "weeks" left,
## "seen" (CareerInjuryModal showed it), "clinic"}.
var injury: Dictionary = {}
var injured: bool:
	get:
		return not injury.is_empty()
## Week stamp whose camp already ran (-1 = none). In an event week the camp runs
## before FIGHT DAY (operator 30/11/2026); advancing that week does not run it again.
var camp_stamp: int = -1
## IBJJF results: {"season": year, "placement": 1..3, "stars": 1/4/7, "event": name}.
var ibjjf_results: Array[Dictionary] = []
## FloGrappling ranking points of the athlete (FloRanking) and what happened to each
## roster athlete in the brackets he was in (CareerRoster.record_cup), by roster id.
var flo_points: int = 0
## The part of flo_points earned this season (FloAward reads the season alone).
var flo_season: int = 0
## Grappler of the Year votes, newest first: {"year", "podium" [{"name", "gym", "votes",
## "firsts", "is_player"}], "place" (the player's, 0 = not a candidate), "votes"}.
var awards: Array[Dictionary] = []
var roster_log: Dictionary = {}
## Who sponsors each rival (RivalSponsors): roster id -> {"brand", "kit"}.
var rival_sponsors: Dictionary = {}
## The roster since the first season (CareerCircuit): {"ovr", "retired", "rookies"}.
var circuit: Dictionary = {}
## CareerRelations: -100..100 per roster id, the challenge accepted ({"id"}), the week of
## the last athlete's message, the week of camp with a friend, the month's feud (two ids).
var relations: Dictionary = {}
var challenge: Dictionary = {}
var athlete_message_stamp: int = -99
var partner_until: int = -1
var feud: PackedStringArray = []
var ufc_bjj_rank: int = 0
## CareerUfcBjj: who holds each UFC BJJ belt (division -> roster id or "player") and the
## athlete's fight night wins in a row.
var ufc_belts: Dictionary = {}
## Whose champions the belts above started with: 0 the best of each division (saves up to
## 1.0.19), 1 the real ones (CareerUfcBjj.CHAMPIONS).
var ufc_champions: int = 1
var ufc_run: int = 0
var adcc_qualified: bool = false
## Exclusivity contract ({} = free agent): UFC BJJ {"org", "fights_left", "show", "win",
## "sub_bonus"} or FloGrappling {"org", "monthly", "win", "podium", "months_left"}.
var active_contract: Dictionary = {}
## Sponsors by brand id: CareerSponsorship.new_deal
## ({"id", "monthly", "months_left", "level", "mood", "quest"}).
var sponsors: Dictionary = {}
## STORE gear bought with cash (CareerStore keys "rashguard/<kit id>",
## "trunks/<kit id>"); only owned kits can be worn in the career.
var gear_owned: PackedStringArray = PackedStringArray()
## Moves bought in the STORE and the one he keeps on each command (CareerMoves, MoveLoadout).
var moves_owned: PackedStringArray = PackedStringArray()
var moves_chosen: Dictionary = {}
## Instructionals: {"title", "monthly"}.
var instructionals_owned: Array[Dictionary] = []
## Magazine covers the athlete accepted (CareerMedia.cover_data), oldest first.
var covers: Array[Dictionary] = []
## Week stamp of the last exclusivity offer of each company (CareerMedia).
var contract_asked: Dictionary = {}
## This week's camp blocks (action ids, "" = free).
var slots: PackedStringArray = empty_slots()
## Registered events: {"event_id": CareerSession.ENTERED}.
var registrations: Dictionary = {}
## Events whose Absolute the athlete entered (ids of the division event, CareerSession).
var absolute_entries: PackedStringArray = PackedStringArray()
## The ADCC lets an athlete fight without the rash guard (operator 19/12/2026: "em
## eventos do adcc deixa a escolha de lutar ou não com a rashguard, lá é permitido lutar
## sem camisa"). Chosen at the registration of an ADCC event; the last choice stays.
var adcc_shirtless: bool = false
## Leggings under the shorts ("", "black" or "white") at IBJJF, ADCC and UFC BJJ Opens events.
var ibjjf_leggings: String = ""
## Events already fought (ids), so a week is not replayed.
var fought_events: PackedStringArray = PackedStringArray()
## Messages: {"outlet" (CareerCatalog.sender), "text", "followers", "stamp", "reply"}
## newest first; `invites` are the ones waiting for an answer.
var feed: Array[Dictionary] = []
var invites: Array[Dictionary] = []
var latest_interview: Dictionary = {}
var interview_followers: int = 0
var unread_feed: int = 0
## Season totals shown in Training.
var season_wins: int = 0
## Submission wins of the whole career (CareerUfcInvite's first mark).
var career_subs: int = 0
## UFC BJJ cards the athlete accepted an invitation to / was already offered.
var ufc_invites: PackedStringArray = PackedStringArray()
var ufc_offered: PackedStringArray = PackedStringArray()
var season_subs: int = 0
var season_podiums: int = 0
var rival_name: String = ""
## CareerImage: -100 villain .. 100 respected, and who the last trash talk named
## ("" = no bet on the next bout).
var public_image: int = 0
var callout: String = ""
## CareerCondition: week stamps of the last sparring, strength work and bout.
var last_sparring: int = 0
var last_strength: int = -1
var last_bout: int = 0
## The created fighter's name (CafProfile.display_name), used in the news feed.
var athlete: String = ""
## Career milestones that open trait slots (AGENTS.md): "first_podium",
## "ibjjf_top10", "grand_slam_podium". 2 slots + 1 per milestone, 5 max.
var bout_results: Array[Dictionary] = []
var milestones: PackedStringArray = PackedStringArray()
const SLOT_MILESTONES: PackedStringArray = ["first_podium", "ibjjf_top10", "grand_slam_podium"]
const MILESTONE_TITLES: Dictionary = {
	"first_podium": "FIRST PODIUM",
	"ibjjf_top10": "IBJJF TOP 10",
	"grand_slam_podium": "GRAND SLAM PODIUM",
}


static func new_career(
	origin_gym: String = CareerCatalog.ORIGIN_GYM, athlete_name: String = ""
) -> CareerState:
	var state: CareerState = CareerState.new()
	state.active_gym_id = origin_gym
	state.athlete = athlete_name
	CareerCircuit.first_season(state)
	return state


func has_grand_slam_title() -> bool:
	## Career IBJJF podiums include 1-star Opens and 4/7-star Grand Slams.
	for podium: Dictionary in ibjjf_results:
		if int(podium.get("placement", 0)) == 1 and int(podium.get("stars", 0)) in [4, 7]:
			return true
	return false


func trait_slots() -> int:
	return mini(FighterTraits.START_SLOTS + milestones.size(), FighterTraits.MAX_SLOTS)


func reach_milestone(id: String) -> bool:
	## True the first time: a new trait slot opens.
	if id in milestones or not id in SLOT_MILESTONES:
		return false
	milestones.append(id)
	return true


func athlete_label() -> String:
	## The created fighter's name in news lines (operator 30/11/2026: no more
	## "Free Agent"). Example: athlete_label() -> "Rodrigo Simon"
	return athlete if not athlete.is_empty() else "The new black belt"


func date_text() -> String:
	return "%d · M%02d W%d" % [year, month, week]


func age() -> int:
	## The athlete's age: 21 in the first season, a year more each season.
	## Example: CareerState.new().age() -> 21
	return START_AGE + year - START_YEAR


func stamp() -> int:
	## Weeks since the career started (ordering for feed and invites).
	return ((year - START_YEAR) * 12 + (month - 1)) * 4 + (week - 1)


func adcc_year() -> bool:
	return year % 2 == 0


func gym() -> Dictionary:
	return CareerCatalog.gym(active_gym_id)


func is_free_agent() -> bool:
	return active_contract.is_empty()


func post(outlet: String, text: String, followers_delta: int, extra: Dictionary = {}) -> void:
	## A message in the thread of `outlet` (CareerCatalog.sender). `extra` adds fields
	## such as the athlete's "reply". Example: post("kingz", "Quest done.", 0)
	var entry: Dictionary = {"career_news": true, "outlet": outlet, "text": text, "followers": followers_delta, "stamp": stamp(), "read": false}
	entry.merge(extra, true)
	feed.push_front(entry)
	unread_feed += int(not bool(entry["read"]))
	if feed.size() > 40:
		feed.resize(40)


func to_dict() -> Dictionary:
	var out: Dictionary = {}
	for key: String in _fields():
		var value: Variant = get(key)
		out[key] = Array(value) if value is PackedInt32Array or value is PackedStringArray else value
	return out


static func from_dict(data: Dictionary) -> CareerState:
	data = _renamed_followers(data)
	var state: CareerState = CareerState.new()
	for key: String in _fields():
		if data.has(key):
			state._assign(key, data[key])
	for result: Dictionary in state.ibjjf_results:  # saves from before the absolute ranking
		if not result.has("absolute"):
			result["absolute"] = str(result.get("event", "")).ends_with(" ABSOLUTE")
	if state.monthly_fatigue == MAX_FATIGUE:
		CareerInjury.overuse(state)
	if bool(data.get("injured", false)):  # saves up to 1.0.19 only said that he was hurt
		CareerInjury.overuse(state)
	if not data.has("ufc_champions"):  # the real champions take every belt the athlete does not hold
		state.ufc_belts = CareerUfcBjj.only_own(state.ufc_belts)
	if not data.has("last_bout"):  # saves from before the rust rule start sharp
		state.last_bout = state.stamp()
	if not data.has("moves_owned"):  # saves from before the STORE sold moves keep every one
		state.moves_owned = MoveCatalog.before_the_store()
	if state.slots.size() != SLOT_COUNT:  # plans from before the five blocks
		state.slots = empty_slots()
	# An academy that left the catalog (the neighbourhood one, 01/12/2026): the save
	# moves to the default.
	if CareerCatalog.gym(state.active_gym_id).is_empty():
		state.active_gym_id = CareerCatalog.ORIGIN_GYM
	state._migrate_sponsor_deals()
	state._drop_retired_actions()
	state._remove_retired_sponsor_messages()
	CareerMedia.prune_invites(state)
	# Cash never goes below zero (30/11/2026); old saves may carry a debt.
	state.cash = maxi(0, state.cash)
	state.debt = 0
	return state


static func empty_slots() -> PackedStringArray:
	var empty: PackedStringArray = PackedStringArray()
	empty.resize(SLOT_COUNT)
	return empty


static func slot_for_weekday(weekday: int) -> int:
	## Monday (0) through Sunday (6). Example: Sunday belongs to block 5.
	for index: int in range(SLOT_DAYS.size()):
		var days: Vector2i = SLOT_DAYS[index]
		if weekday >= days.x and weekday <= days.y:
			return index
	return -1


func _drop_retired_actions() -> void:
	# A block planned with an activity that left the camp (side jobs and classes on
	# 16/12/2026, Private Class and others before) is freed.
	for index: int in range(slots.size()):
		if not slots[index].is_empty() and CareerCatalog.action(slots[index]).is_empty():
			slots[index] = ""


func _remove_retired_sponsor_messages() -> void:
	# Retiring a sponsor also retires its pending calls and old headlines.
	var invite_count: int = invites.size()
	invites = invites.filter(func(invite: Dictionary) -> bool:
		var sponsor_id: String = str(invite.get("sponsor", ""))
		return sponsor_id.is_empty() or not CareerCatalog.sponsor(sponsor_id).is_empty()
	)
	var removed_unread: int = invite_count - invites.size()
	for index: int in range(feed.size() - 1, -1, -1):
		var post: Dictionary = feed[index]
		var headline: String = str(post.get("text", "")).to_lower()
		var legacy: bool = not post.has("career_news")
		var interview: bool = legacy and headline.begins_with("push press bjj:")
		if interview:
			latest_interview = post.duplicate()
			interview_followers += int(post.get("followers", 0))
		if interview or (legacy and _private_headline(headline)) or "venum" in headline or post.get("outlet") == "venum":
			removed_unread += int(not bool(post.get("read", index >= unread_feed)))
			feed.remove_at(index)
	unread_feed = maxi(0, unread_feed - removed_unread)


static func _private_headline(headline: String) -> bool:
	## Older saves stored only the rendered headline.
	for prefix: String in ["reports of a training injury", "new instructional out now", "creonte?", "new flag:", "name cleared:", "contract with ", "signed:", "respectful words on ", "fireworks on "]:
		if headline.begins_with(prefix):
			return true
	return " picks up the " in headline or " joins the no-gi circuit as a black belt:" in headline or " unlocks a new trait slot:" in headline


func _assign(key: String, value: Variant) -> void:
	var current: Variant = get(key)
	if current is int:
		set(key, int(value))
	elif current is bool:
		set(key, bool(value))
	elif current is float:
		set(key, float(value))
	elif current is PackedInt32Array:
		set(key, PackedInt32Array(value as Array))
	elif current is PackedStringArray:
		set(key, PackedStringArray(value as Array))
	elif current is Array:
		var typed: Array[Dictionary] = []
		for entry: Variant in value as Array:
			typed.append(entry as Dictionary)
		set(key, typed)
	else:
		set(key, value)


static func _fields() -> PackedStringArray:
	return PackedStringArray([
		"year", "month", "week", "cash", "debt", "weekly_energy", "monthly_fatigue", "followers",
		"active_gym_id", "covers",
		"teaching_at_gym", "coaching_weeks_by_gym", "last_coaching_stamp", "injury", "ibjjf_results", "flo_points", "flo_season", "awards", "roster_log", "rival_sponsors", "circuit", "ufc_belts", "ufc_champions", "ufc_run", "relations", "challenge", "athlete_message_stamp", "partner_until", "feud", "ufc_bjj_rank",
		"adcc_qualified", "active_contract", "sponsors", "instructionals_owned", "slots",
		"registrations", "absolute_entries", "adcc_shirtless", "ibjjf_leggings", "fought_events", "feed", "latest_interview", "interview_followers", "invites", "unread_feed", "season_wins",
		"season_subs", "season_podiums", "rival_name", "training", "session_grades", "athlete", "camp_stamp",
		"milestones", "bout_results", "gear_owned", "moves_owned", "moves_chosen", "career_subs", "ufc_invites", "ufc_offered",
		"public_image", "callout", "last_sparring", "last_strength", "last_bout",
	])


func save(path: String = SAVE_PATH) -> Error:
	DirAccess.make_dir_recursive_absolute(path.get_base_dir())
	var file: FileAccess = FileAccess.open(path, FileAccess.WRITE)
	if file == null:
		push_error("CareerState: cannot write %s (%s)" % [path, error_string(FileAccess.get_open_error())])
		return FileAccess.get_open_error()
	file.store_string(JSON.stringify(to_dict(), "\t"))
	return OK


static func load_saved(path: String = SAVE_PATH) -> CareerState:
	if not FileAccess.file_exists(path):
		return null
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	if not parsed is Dictionary:
		push_error("CareerState: %s is not a JSON object" % path)
		return null
	return from_dict(parsed as Dictionary)


static func has_save(path: String = SAVE_PATH) -> bool:
	return FileAccess.file_exists(path)


static func _renamed_followers(data: Dictionary) -> Dictionary:
	## Saves up to 0.5.0 called the followers "hype" (operator 16/12/2026: "troque por
	## fans/followers"), in the career and in every message.
	if not data.has("hype"):
		return data
	var text: String = JSON.stringify(data)
	for key: String in ["hype", "interview_hype", "a_hype", "b_hype"]:
		text = text.replace("\"%s\":" % key, "\"%s\":" % key.replace("hype", "followers"))
	return JSON.parse_string(text)


func _migrate_sponsor_deals() -> void:
	## Deals with brands that no longer sign athletes end (Hayabusa on 13/12/2026, Fuji
	## Mats and Monster on 16/12/2026). Deals from before the quests get their first one,
	## and of two in the same category the one signed for more stays.
	var by_category: Dictionary = {}
	for key: String in sponsors:  # saves before 01/12/2026 keyed deals by slot
		var deal: Dictionary = sponsors[key]
		var entry: Dictionary = CareerCatalog.sponsor(str(deal.get("id", key)))
		if entry.is_empty():
			continue
		deal["id"] = entry["id"]
		deal["monthly"] = int(deal.get("monthly", entry["monthly"]))
		var kept: Dictionary = by_category.get(CareerSponsorship.category(entry), {})
		if kept.is_empty() or int(deal.get("monthly", 0)) > int(kept.get("monthly", 0)):
			by_category[CareerSponsorship.category(entry)] = deal
	sponsors = {}
	for deal: Dictionary in by_category.values():
		var entry: Dictionary = CareerCatalog.sponsor(str(deal["id"]))
		if not deal.has("quest"):
			deal["quest"] = CareerSponsorship.new_quest(entry, int(deal.get("level", 1)), stamp())
		sponsors[str(deal["id"])] = deal
