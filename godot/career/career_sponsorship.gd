class_name CareerSponsorship
extends RefCounted
## Sponsor deals: what each pays and the quests that move it (operator 16/12/2026:
## "patrocínio passivo", then "pode colocar humor da marca e dinâmica tipo quests para
## passar de nível ou perder o contrato e isso com todos os patrocinadores"). A deal
## takes no camp block and makes no calls. Prototype sizes:
## - Only a quest done pays (operator 17/12/2026: "é o evento/quest que fizermos por
##   endorsement & deal que dá o dinheiro", monthly fees made him rich too fast): no
##   monthly fee, no win or podium bonus. The "monthly" key of a deal is the quest fee.
## - Tier 2 REGIONAL BRAND: 6 months. Tier 3 GLOBAL BRAND: 12 months, +60 followers a
##   month of exposure.
## - One quest at a time, written by the brand in MESSAGES: the catalog's goal (wins,
##   submission wins or podiums) to reach in QUEST_MONTHS, one more for each deal level.
##   Done: the fee (quest_pay), mood +1 and the next quest. Overdue: mood -1.
## - Mood (CareerImage, -2..2, also moved by how the athlete talks) changes the fee 10%
##   a point. A quest done with the mood at the top raises the deal one level
##   (LEVEL_PAY on the fee, a bigger STORE discount: CareerStore.DISCOUNTS) and settles
##   the mood; a quest missed with the mood at the bottom ends the deal.
## - When the term runs out the deal ends; unless the brand is unhappy it comes back as
##   a renewal offer that keeps the level.
## - One brand of each CareerCatalog.SPONSOR_CATEGORIES at a time; while it runs no
##   other brand of its category signs (can_sign).
## - Tier 1 STARTER BRAND: Open Mat, 12 months (operator 30/12/2026: "deixe a open mat
##   brand patrocinando novos atletas que entram no circuito inclusive a gente, ela paga
##   bem abaixo das outras mas é a ajuda de custo"). It signs every new career (welcome),
##   asks for no record, pays for events fought whatever the result, and gives way to any
##   other brand of the category.
## Example: CareerSponsorship.quest_text(state, state.sponsors["kingz"])
##   -> "2 PODIUMS · 1/2 · 9 WK LEFT"

const TIERS: Dictionary = {
	1: {"name": "STARTER BRAND", "months": 12, "followers_month": 0},
	2: {"name": "REGIONAL BRAND", "months": 6, "followers_month": 0},
	3: {"name": "GLOBAL BRAND", "months": 12, "followers_month": 60},
}
const MAX_LEVEL: int = 3
const QUEST_MONTHS: int = 3
const LEVEL_PAY: float = 1.25
const WEEKS_PER_MONTH: int = 4


static func tier_terms(entry: Dictionary) -> Dictionary:
	return TIERS.get(int(entry.get("tier", 2)), TIERS[2])


static func quest_pay(entry: Dictionary, signed: Dictionary) -> int:
	## What a finished quest pays: the deal's fee, moved 10% by each point of mood.
	## Example: quest_pay(CareerCatalog.sponsor("tatami"), {"monthly": 300, "mood": 1}) -> 330
	return roundi(int(signed.get("monthly", entry["monthly"])) * CareerImage.pay_factor(signed))


static func term_months(entry: Dictionary) -> int:
	return int(tier_terms(entry)["months"])


static func category(entry: Dictionary) -> String:
	## Example: category(CareerCatalog.sponsor("gatorade")) -> "NUTRITION"
	return str(entry.get("category", ""))


static func new_quest(entry: Dictionary, deal_level: int, stamp: int) -> Dictionary:
	## Example: Kingz at LVL 2 -> {"kind": "podiums", "target": 3, "progress": 0, "deadline": stamp + 12}
	return {
		"kind": str(entry.get("goal", "wins")),
		"target": int(entry.get("goal_target", 1)) + clampi(deal_level, 1, MAX_LEVEL) - 1,
		"progress": 0,
		"deadline": stamp + QUEST_MONTHS * WEEKS_PER_MONTH,
	}


static func new_deal(entry: Dictionary, monthly: int, stamp: int, deal_level: int = 1) -> Dictionary:
	## The signed record kept in CareerState.sponsors[id].
	var kept: int = clampi(deal_level, 1, MAX_LEVEL)
	return {
		"id": entry["id"], "monthly": monthly, "months_left": term_months(entry),
		"level": kept, "mood": 0, "quest": new_quest(entry, kept, stamp),
	}


static func level(state: CareerState, sponsor_id: String) -> int:
	## The deal level with a brand, 0 when not signed. Example: level(state, "kingz") -> 2.
	if not state.sponsors.has(sponsor_id):
		return 0
	return clampi(int((state.sponsors[sponsor_id] as Dictionary).get("level", 1)), 1, MAX_LEVEL)


static func level_text(signed: Dictionary) -> String:
	## "LVL 2" or "LVL 3 · MAX".
	var current: int = clampi(int(signed.get("level", 1)), 1, MAX_LEVEL)
	return "LVL %d · MAX" % current if current >= MAX_LEVEL else "LVL %d" % current


static func quest_text(state: CareerState, signed: Dictionary) -> String:
	## "2 PODIUMS · 1/2 · 9 WK LEFT"
	var quest: Dictionary = signed.get("quest", {})
	if quest.is_empty():
		return ""
	var target: int = int(quest["target"])
	return LocalText.message("%d %s · %d/%d · %d WK LEFT") % [
		target, goal_name(str(quest["kind"])), int(quest["progress"]), target,
		maxi(0, int(quest["deadline"]) - state.stamp()),
	]


static func goal_name(kind: String) -> String:
	return LocalText.message(kind.to_upper())


static func bonus_text(entry: Dictionary) -> String:
	## What the deal gives besides the quest fee ("" for a regional brand).
	var terms: Dictionary = tier_terms(entry)
	return LocalText.message("+%d FOLLOWERS / MONTH") % int(terms["followers_month"]) if int(terms["followers_month"]) > 0 else ""


static func conflicts(state: CareerState, entry: Dictionary) -> PackedStringArray:
	## Signed brands of the same category as `entry` (signing it ends them).
	## Example: Gatorade signed, offer from Red Bull -> ["gatorade"] (both NUTRITION).
	var out: PackedStringArray = []
	for sponsor_id: String in state.sponsors:
		if sponsor_id != str(entry["id"]) and category(CareerCatalog.sponsor(sponsor_id)) == category(entry):
			out.append(sponsor_id)
	return out


static func signed_in(state: CareerState, wanted: String) -> String:
	## The brand holding a category ("" = open). Example: signed_in(state, "FIGHTWEAR") -> "kingz"
	for sponsor_id: String in state.sponsors:
		if category(CareerCatalog.sponsor(sponsor_id)) == wanted:
			return sponsor_id
	return ""


static func locked_by(state: CareerState, entry: Dictionary) -> PackedStringArray:
	## The running deals that keep this brand from signing: Open Mat's help never does.
	var out: PackedStringArray = []
	for sponsor_id: String in conflicts(state, entry):
		if int(CareerCatalog.sponsor(sponsor_id)["tier"]) > 1:
			out.append(sponsor_id)
	return out


static func can_offer(state: CareerState, entry: Dictionary) -> bool:
	## Not signed yet, the athlete's tone suits the brand and the signed brand of its
	## category, if any, is a lower tier (it would be replaced).
	if entry.is_empty() or state.sponsors.has(str(entry["id"])):
		return false
	if not CareerImage.accepts(state, entry):
		return false
	for sponsor_id: String in conflicts(state, entry):
		if int(CareerCatalog.sponsor(sponsor_id)["tier"]) >= int(entry["tier"]):
			return false
	return true


static func can_sign(state: CareerState, entry: Dictionary) -> bool:
	## The athlete picks his own brands in ENDORSEMENTS & DEALS (operator 19/12/2026:
	## "deixar selecionável qual patrocínio podemos escolher, baseado nos critérios de aceite
	## de cada marca, igual no NBA2K"): every mark of the brand met, the tone accepted and
	## not signed yet. While a deal of the category runs no other brand of it signs
	## (operator 19/12/2026: "bloqueie o sign de outras marcas quando eu estou vigente em
	## uma marca"; two ✕ used to end the running deal and sign the rival).
	if entry.is_empty() or state.sponsors.has(str(entry["id"])) or not locked_by(state, entry).is_empty():
		return false
	return CareerImage.accepts(state, entry) and CareerSponsorMerit.met(state, entry)


static func choose(state: CareerState, sponsor_id: String) -> bool:
	## Signs the brand the athlete picked; false when it cannot be signed.
	## Example: CareerSponsorship.choose(state, "kingz")
	var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
	if not can_sign(state, entry):
		return false
	var monthly: int = roundi(int(entry["monthly"]) * CareerImage.offer_factor(state, entry))
	for ended: String in CareerSponsorship.sign(state, entry, monthly):
		part(state, ended, entry)
	state.post(CareerCatalog.GENERAL_NEWS, LocalText.message("%s signs %s.") % [entry["name"], state.athlete_label()], SIGNING_FOLLOWERS)
	state.followers = maxi(0, state.followers + SIGNING_FOLLOWERS)
	return true


const SIGNING_FOLLOWERS: int = 40


static func part(state: CareerState, ended: String, entry: Dictionary) -> void:
	## The brand `ended` leaves because the athlete signed `entry`.
	var name: String = str(CareerCatalog.sponsor(ended)["name"])
	if int(CareerCatalog.sponsor(ended)["tier"]) == 1:
		state.post(ended, LocalText.message("%s is behind you now, so our help did its job. Good luck out there.") % entry["name"], 0)
		return
	state.post(CareerCatalog.GENERAL_NEWS, LocalText.message("%s ends with %s: %s signs a rival brand.") % [name, state.athlete_label(), entry["name"]], 0)


static func welcome(state: CareerState) -> void:
	## Open Mat signs whoever starts a career.
	var entry: Dictionary = CareerCatalog.sponsor(CafStandardUniform.BRAND)
	CareerSponsorship.sign(state, entry, int(entry["monthly"]), 1, LocalText.message("We back whoever is arriving on the circuit. It is a small help with the costs, until a bigger brand signs you."))


static func sign(state: CareerState, entry: Dictionary, monthly: int, start_level: int = 1, opening: String = "") -> PackedStringArray:
	## Signs `entry` at `start_level` (a renewal keeps the old level), ending the deal of
	## the same category; returns the ended ids. The brand writes its first quest.
	var ended: PackedStringArray = conflicts(state, entry)
	for sponsor_id: String in ended:
		state.sponsors.erase(sponsor_id)
	var signed: Dictionary = new_deal(entry, monthly, state.stamp(), start_level)
	state.sponsors[str(entry["id"])] = signed
	_write_quest(state, entry, signed, opening if not opening.is_empty() else LocalText.message("Welcome to the team."))
	return ended


static func record_bout(state: CareerState, summary: CareerResults.Summary) -> void:
	## A bout's result moves every deal's quest; a finished one pays in the summary.
	var earned: Dictionary = {
		"wins": summary.won, "subs": summary.won and summary.method == "submission", "podiums": summary.placement > 0, "events": summary.event_over,
	}
	for sponsor_id: String in state.sponsors.keys():
		var signed: Dictionary = state.sponsors[sponsor_id]
		var quest: Dictionary = signed.get("quest", {})
		if quest.is_empty() or not earned.get(quest["kind"], false):
			continue
		quest["progress"] = int(quest["progress"]) + 1
		if int(quest["progress"]) >= int(quest["target"]):
			_complete(state, CareerCatalog.sponsor(sponsor_id), signed, summary)


static func _complete(state: CareerState, entry: Dictionary, signed: Dictionary, summary: CareerResults.Summary) -> void:
	summary.earnings["%s QUEST" % str(entry["name"]).to_upper()] = quest_pay(entry, signed)
	var current: int = clampi(int(signed.get("level", 1)), 1, MAX_LEVEL)
	var opening: String = LocalText.message("Quest done. That is what we signed you for.")
	if CareerImage.mood(signed) >= CareerImage.MOOD_MAX and current < MAX_LEVEL:
		signed["level"] = current + 1
		signed["monthly"] = roundi(int(signed["monthly"]) * LEVEL_PAY)
		signed["mood"] = 0
		opening = LocalText.message("Quest done. We are stepping up the partnership: LVL %d, %s a quest.") % [current + 1, CareerStyle.money(int(signed["monthly"]))]
	else:
		signed["mood"] = mini(CareerImage.mood(signed) + 1, CareerImage.MOOD_MAX)
	signed["quest"] = new_quest(entry, int(signed["level"]), state.stamp())
	_write_quest(state, entry, signed, opening)


static func _write_quest(state: CareerState, entry: Dictionary, signed: Dictionary, opening: String) -> void:
	var quest: Dictionary = signed["quest"]
	var ask: String = LocalText.message("Next goal: %d %s in the next %d months.") % [
		int(quest["target"]), goal_name(str(quest["kind"])).to_lower(), QUEST_MONTHS,
	]
	state.post(str(entry["id"]), opening + " " + ask, 0)


static func close_month(state: CareerState, report: CareerWeek.MonthReport) -> void:
	## Month close: exposure followers, overdue quests, term countdown and renewals.
	for sponsor_id: String in state.sponsors.keys():
		var signed: Dictionary = state.sponsors[sponsor_id]
		var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
		state.followers = maxi(0, state.followers + monthly_followers(entry))
		if _overdue(state, signed) and not _fail(state, entry, signed, report):
			continue
		signed["months_left"] = int(signed.get("months_left", term_months(entry))) - 1
		if int(signed["months_left"]) <= 0:
			_expire(state, sponsor_id, entry, signed)


static func _overdue(state: CareerState, signed: Dictionary) -> bool:
	## The month being closed is the quest's last one.
	var quest: Dictionary = signed.get("quest", {})
	return not quest.is_empty() and state.stamp() + 1 >= int(quest["deadline"])


static func _fail(state: CareerState, entry: Dictionary, signed: Dictionary, report: CareerWeek.MonthReport) -> bool:
	## A missed quest: mood -1, or the end of the deal for a brand already at the bottom.
	## Returns false when the deal ended.
	var name: String = str(entry["name"])
	if CareerImage.mood(signed) <= -CareerImage.MOOD_MAX:
		state.sponsors.erase(str(entry["id"]))
		state.post(str(entry["id"]), LocalText.message("Another goal missed. We are ending the contract. Good luck out there."), 0)
		if report != null:
			report.notes.append(LocalText.message("%s ENDED THE DEAL") % name.to_upper())
		return false
	signed["mood"] = CareerImage.mood(signed) - 1
	signed["quest"] = new_quest(entry, int(signed.get("level", 1)), state.stamp() + 1)
	_write_quest(state, entry, signed, LocalText.message("The goal was missed and the brand is not happy."))
	return true


static func monthly_followers(entry: Dictionary) -> int:
	## The exposure a global brand gives.
	return int(tier_terms(entry)["followers_month"])


static func _expire(state: CareerState, sponsor_id: String, entry: Dictionary, signed: Dictionary) -> void:
	state.sponsors.erase(sponsor_id)
	if CareerImage.mood(signed) < 0:
		state.post(sponsor_id, LocalText.message("The deal reached its end and we will not renew. Thank you for the time together."), 0)
		return
	var renewal: Dictionary = CareerMedia.sponsor_offer(state, str(entry["id"]))
	if renewal.is_empty():
		return
	renewal["id"] = "renewal_%s_%d" % [entry["id"], state.stamp()]
	renewal["level"] = clampi(int(signed.get("level", 1)), 1, MAX_LEVEL)
	renewal["title"] = LocalText.message("Renewal Offer · %s") % entry["name"]
	CareerMedia.add_invite(state, renewal)
