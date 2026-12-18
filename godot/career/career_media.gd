class_name CareerMedia
extends RefCounted
## Who writes to the athlete (MESSAGES, operator 16/12/2026: "tipo uma rede social /
## mensagens de compromisso ... + respostas pré prontas nossas"), the Push Press BJJ
## post-event interview, sponsor offers and exclusivity contracts (spec v1.5 §4, §6,
## §7). Every invite is a message with a deadline in weeks and two ready answers;
## nothing here takes a camp block, and one left unanswered just goes away:
## - podcasts (followers 400+): HUMBLE (+followers) or TRASH TALK (2x, names a rival);
## - magazine cover (after a Grand Slam / ADCC / belt win): +600 followers and a cover
##   to keep (cover_data, MagazineCover);
## - Joe Rogan Experience (followers 6000+): +1500 followers;
## - sponsors: regional and global brands, by followers and record, at most one offer
##   every twelve weeks (CareerSponsorMerit); terms and quests in CareerSponsorship;
## - BJJ Fanatics asks for an instructional (+followers and a fee on the day) and
##   invented academy owners for a seminar (a fee and followers), paid on accepting
##   (operator 16/12/2026: "seminário e instrucional viram mensagens também");
## - exclusivity contracts (operator 16/12/2026: "mais um tier de contrato"): UFC BJJ
##   (only its events) or FloGrappling (only IBJJF and ADCC), one at a time. The
##   FloGrappling sizes are calibration.
## Example: CareerMedia.weekly_invites(state, profile.wins)

const PODCAST_EVERY_WEEKS: int = 5
const PODCASTS: PackedStringArray = ["mental_models", "connect_cast"]
const UFC_OFFER: Dictionary = {"org": "UFC BJJ", "fights_left": 4, "show": 15000, "win": 15000, "sub_bonus": 0, "months": 18}
## Raised with the invite (operator 13/12/2026; were 2500 and 4).
const CONTRACT_FOLLOWERS: int = 5000
const CONTRACT_WINS: int = 8
const ROSTER_FIGHT_NIGHT_WINS: int = 2
## FloGrappling pays by quest, like the brands (operator 17/12/2026): FLO_GOAL podiums at
## IBJJF or ADCC events in CareerSponsorship.QUEST_MONTHS pay "pay". Sizes are mine.
const FLO_OFFER: Dictionary = {"org": "FLOGRAPPLING", "pay": 1500, "months_left": 12}
const FLO_GOAL: int = 2
const FLO_FOLLOWERS: int = 3000
const FLO_WINS: int = 6
## A declined contract is offered again after this long.
const CONTRACT_EVERY_WEEKS: int = 12
const SEMINAR_EVERY_WEEKS: int = 6
const SEMINAR_FOLLOWERS: int = 4000
const SEMINAR_GAIN: int = 60
## The course is asked for after a great act (instructional_due), looked at this often.
const INSTRUCTIONAL_EVERY_WEEKS: int = 4
const INSTRUCTIONAL_FOLLOWERS: int = 1500
## Another course every this many followers gained since the last one. Calibration.
const INSTRUCTIONAL_STEP_FOLLOWERS: int = 5000
const INSTRUCTIONAL_GAIN: int = 120
const COVER_OUTLETS: PackedStringArray = ["graciemag", "jj_magazine"]
const COVER_GAIN: int = 600


static func weekly_invites(state: CareerState, wins: int = 0) -> void:
	## New messages at the start of each week (deterministic by date).
	prune_invites(state)
	CareerUfcInvite.weekly_check(state)
	_add(state, _routine_invite(state))
	for offer: Dictionary in contract_offers(state, wins):
		_add(state, _contract_invite(state, offer))


static func _routine_invite(state: CareerState) -> Dictionary:
	## One routine invitation per week. Keep rarer opportunities ahead of recurring podcasts.
	var stamp: int = state.stamp()
	if state.followers >= SEMINAR_FOLLOWERS and state.has_grand_slam_title() and stamp % SEMINAR_EVERY_WEEKS == 2:
		return seminar_invite(state)
	if instructional_due(state) and stamp % INSTRUCTIONAL_EVERY_WEEKS == 3:
		return instructional_invite(state)
	if state.followers >= 6000 and stamp % 13 == 0:
		return _podcast(state, "rogan", 1500, 1500)
	if state.followers >= 400 and stamp % PODCAST_EVERY_WEEKS == 0:
		var outlet: String = PODCASTS[(stamp / PODCAST_EVERY_WEEKS) % PODCASTS.size()]
		return _podcast(state, outlet, 120, 280)
	return _next_sponsor_offer(state) if state.week == 2 else {}


static func seminar_fee(state: CareerState) -> int:
	## Example: 4000 followers -> $1,800
	return mini(2500, 800 + state.followers / 4)


static func seminar_invite(state: CareerState) -> Dictionary:
	## An invented academy owner asks for a seminar; accepting pays on the spot.
	var host: Dictionary = CareerCatalog.SEMINAR_HOSTS[state.stamp() / SEMINAR_EVERY_WEEKS % CareerCatalog.SEMINAR_HOSTS.size()]
	var fee: int = seminar_fee(state)
	return {
		"id": "seminar_%d" % state.stamp(), "kind": "seminar", "outlet": str(host["name"]), "weeks_left": 2,
		"title": LocalText.message("Seminar at %s") % host["gym"],
		"desc": LocalText.message("Hi, %s from %s in %s. My students follow your matches. Would you come teach a seminar here? We pay %s.") % [
			host["name"], host["gym"], host["city"], CareerStyle.money(fee),
		],
		"a_label": "I'LL BE THERE", "a_followers": SEMINAR_GAIN, "a_cash": fee, "a_post": "",
		"b_label": "NOT THIS TIME", "b_followers": 0, "b_post": "",
	}


static func instructional_invite(state: CareerState) -> Dictionary:
	## BJJ Fanatics asks for a course: followers and the fee on the day, nothing after it
	## (operator 18/12/2026: "só paga na hora depois acaba, não paga royalties").
	return {
		"id": "instructional_%d" % state.stamp(), "kind": "instructional", "outlet": "bjj_fanatics", "weeks_left": 2,
		"title": LocalText.message("Record an Instructional"),
		"desc": LocalText.message("We want your No-Gi system on BJJ Fanatics. We record it and pay you %s on the day.") % CareerStyle.money(course_fee(state)),
		"a_label": "LET'S RECORD", "a_followers": INSTRUCTIONAL_GAIN, "a_cash": course_fee(state), "a_post": "",
		"b_label": "NOT THIS TIME", "b_followers": 0, "b_post": "",
	}


static func course_fee(state: CareerState) -> int:
	## What recording a course pays, once (six of the old monthly royalties; calibration).
	## Example: 4000 followers -> 4,200 MC
	return clampi(1800 + state.followers * 6 / 10, 1800, 9000)


static func grand_slam_golds(state: CareerState) -> int:
	# ponytail: IBJJF Grand Slam golds only (CareerState.ibjjf_results); count ADCC and
	# Worlds golds here when they should bring a course too.
	var golds: int = 0
	for podium: Dictionary in state.ibjjf_results:
		golds += int(int(podium.get("placement", 0)) == 1 and int(podium.get("stars", 0)) in [4, 7])
	return golds


static func instructional_due(state: CareerState) -> bool:
	## A course is asked for after a great act (operator 18/12/2026: "se repete durante
	## grandes atos, tipo vencer algum grand slam, atingir um certo numero de seguidores"):
	## the first at INSTRUCTIONAL_FOLLOWERS, then a Grand Slam gold or
	## INSTRUCTIONAL_STEP_FOLLOWERS more followers since the last one recorded.
	if state.instructionals_owned.is_empty():
		return state.followers >= INSTRUCTIONAL_FOLLOWERS
	var last: Dictionary = state.instructionals_owned[-1]
	return state.followers >= int(last.get("followers", 0)) + INSTRUCTIONAL_STEP_FOLLOWERS or grand_slam_golds(state) > int(last.get("golds", 0))


static func add_invite(state: CareerState, invite: Dictionary) -> void:
	## Public door for other rules (CareerSponsorship renewals).
	_add(state, invite)


static func _add(state: CareerState, invite: Dictionary) -> void:
	if invite.is_empty():
		return
	for existing: Dictionary in state.invites:
		if str(existing["id"]) == str(invite["id"]):
			return
	invite["weeks_left"] = int(invite.get("weeks_left", 2))
	invite["expires_at"] = state.stamp() + int(invite["weeks_left"])
	state.invites.append(invite)
	state.unread_feed += 1


static func prune_invites(state: CareerState, advance: int = 0) -> void:
	## Use the career date for deadlines, including saves reopened mid-week. A message
	## past its deadline goes away at no cost.
	var seen: Dictionary = {}
	var kept: Array[Dictionary] = []
	var now: int = state.stamp() + advance
	for invite: Dictionary in state.invites:
		var kind: String = str(invite.get("kind", ""))
		var key: String = str(invite.get("id", ""))
		var expires: int = int(invite.get("expires_at", state.stamp() + int(invite.get("weeks_left", 2))))
		invite["expires_at"] = expires
		invite["weeks_left"] = expires - now
		if expires <= now or kind in ["sponsor_call", "booking"]:  # kinds retired on 16/12/2026
			continue
		if kind == CareerUfcInvite.KIND:
			key = kind
			if not CareerUfcInvite.available(state, str(invite.get("event", "")), now):
				continue
		if kind == "sponsor":
			key = "offer_" + str(invite.get("sponsor", ""))
			if not CareerSponsorship.can_offer(state, CareerCatalog.sponsor(str(invite.get("sponsor", "")))):
				continue
		if kind == "contract" and not state.is_free_agent():
			continue
		if not seen.has(key):
			kept.append(invite)
			seen[key] = true
	state.unread_feed = maxi(0, state.unread_feed - (state.invites.size() - kept.size()))
	state.invites = kept


static func _podcast(state: CareerState, outlet: String, humble_followers: int, trash_followers: int) -> Dictionary:
	var name: String = str(CareerCatalog.OUTLETS[outlet]["name"])
	return {
		"id": "pod_%s" % outlet, "kind": "podcast", "outlet": outlet, "weeks_left": 2,
		"title": LocalText.message("%s · Episode Invite") % name,
		"desc": LocalText.message("A 45-minute episode about your game and your next event."),
		"a_label": "HUMBLE (+FOLLOWERS)", "a_followers": humble_followers,
		"a_post": LocalText.message("Respectful words on %s: coaches, partners and sponsors thanked.") % name,
		"b_label": "TRASH TALK (+2X FOLLOWERS)", "b_followers": trash_followers,
		"b_post": LocalText.message("Fireworks on %s: %s calls out the division's top 5!") % [name, state.athlete_label()],
	}


static func offer_cover(state: CareerState, event_name: String) -> void:
	## The two magazines take turns. Accepting keeps the cover (state.covers).
	var outlet: String = COVER_OUTLETS[state.covers.size() % COVER_OUTLETS.size()]
	var name: String = str(CareerCatalog.OUTLETS[outlet]["name"])
	_add(state, {
		"id": "cover_%d" % state.stamp(), "kind": "cover", "outlet": outlet, "weeks_left": 3, "event": event_name,
		"title": LocalText.message("%s · Cover Shoot") % name,
		"desc": LocalText.message("Champion at %s: we want you on our next cover.") % event_name,
		"a_label": "ACCEPT (+600 FOLLOWERS)", "a_followers": COVER_GAIN,
		"a_post": LocalText.message("On the cover of %s: the champion of %s.") % [name, event_name],
		"b_label": "NOT THIS TIME", "b_followers": 0, "b_post": "",
	})


static func cover_data(state: CareerState, outlet: String, event_name: String) -> Dictionary:
	## What MagazineCover prints: the athlete, the title won and three facts of the
	## career so far. Example: cover_data(state, "graciemag", "IBJJF GRAND SLAM")["issue"] -> 222
	var wins: int = CareerSponsorMerit.wins(state)
	return {
		"outlet": outlet, "issue": 221 + state.covers.size(), "date": "%s %d" % [LocalText.message(CareerCalendar.month_name(state.month)), state.year],
		"name": state.athlete_label(), "event": event_name,
		"lines": [
			LocalText.message("%d wins, %d by submission") % [wins, state.career_subs],
			LocalText.message("%d podiums as a black belt") % CareerSponsorMerit.podiums(state),
			LocalText.message("Made at %s") % state.gym().get("name", ""),
		],
	}


static func sponsor_offer(state: CareerState, sponsor_id: String) -> Dictionary:
	var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
	if not CareerSponsorship.can_offer(state, entry):
		return {}
	var monthly: int = roundi(int(entry["monthly"]) * CareerImage.offer_factor(state, entry))
	var terms: String = LocalText.message("We have been watching your results. A %d-month deal that pays by goal: we send one at a time, each one reached pays %s. Reach them and the deal grows, miss them and it ends.") % [
		CareerSponsorship.term_months(entry), CareerStyle.money(monthly),
	]
	for rival: String in CareerSponsorship.conflicts(state, entry):
		terms += LocalText.message(" Signing with us ends your deal with %s.") % CareerCatalog.sponsor(rival)["name"]
	return {
		"id": "sponsor_%s" % sponsor_id, "kind": "sponsor", "outlet": sponsor_id, "weeks_left": 3,
		"sponsor": sponsor_id, "monthly": monthly, "title": LocalText.message("Sponsor Offer · %s") % entry["name"],
		"desc": terms,
		"a_label": "SIGN DEAL", "a_followers": 40, "a_post": LocalText.message("%s signs %s.") % [entry["name"], state.athlete_label()],
		"b_label": "DECLINE", "b_followers": 0, "b_post": "",
	}


static func _next_sponsor_offer(state: CareerState) -> Dictionary:
	## Offer the highest eligible tier, rotating brands across months.
	if not CareerSponsorMerit.offer_due(state):
		return {}
	for tier: int in [3, 2]:
		for index: int in range(CareerCatalog.SPONSORS.size()):
			var offset: int = state.stamp() / 4
			var entry: Dictionary = CareerCatalog.SPONSORS[(index + offset) % CareerCatalog.SPONSORS.size()]
			if int(entry["tier"]) != tier or not CareerSponsorMerit.met(state, entry):
				continue
			if not CareerSponsorship.can_offer(state, entry):
				continue
			state.last_sponsor_offer = state.stamp()
			return sponsor_offer(state, str(entry["id"]))
	return {}


static func resolve_invite(state: CareerState, invite_id: String, accept_first: bool) -> String:
	## Applies the chosen answer and keeps the exchange in the thread; returns the
	## posted headline ("" = none).
	prune_invites(state)
	var invite: Dictionary = {}
	for entry: Dictionary in state.invites:
		if str(entry["id"]) == invite_id:
			invite = entry
	if invite.is_empty():
		return ""
	state.invites.erase(invite)
	state.unread_feed = maxi(0, state.unread_feed - 1)
	var key: String = "a" if accept_first else "b"
	var followers: int = int(invite.get(key + "_followers", 0))
	var text: String = str(invite.get(key + "_post", ""))
	var kind: String = str(invite["kind"])
	if accept_first and not _accept(state, invite):
		return ""
	if kind == "podcast":
		CareerImage.speak(state, accept_first, "" if accept_first else "Division Top 5")
	state.cash += int(invite.get(key + "_cash", 0))
	state.followers = clampi(state.followers + followers, 0, 10000)
	var extra: Dictionary = {"reply": LocalText.message(str(invite[key + "_label"])), "read": true}
	if kind == "cover" and accept_first:
		extra["cover"] = state.covers[-1]
	state.post(str(invite["outlet"]), str(invite.get("desc", "")), followers, extra)
	if not text.is_empty() and kind != "podcast":
		state.post(CareerCatalog.GENERAL_NEWS, text, 0)
	prune_invites(state)
	return text


static func _accept(state: CareerState, invite: Dictionary) -> bool:
	## What saying yes does besides the followers. False when the offer no longer stands.
	match str(invite["kind"]):
		"sponsor":
			var entry: Dictionary = CareerCatalog.sponsor(str(invite["sponsor"]))
			if not CareerSponsorship.can_offer(state, entry):
				return false
			for ended: String in CareerSponsorship.sign(state, entry, int(invite["monthly"]), int(invite.get("level", 1))):
				state.post(CareerCatalog.GENERAL_NEWS, LocalText.message("%s ends with %s: %s signs a rival brand.") % [CareerCatalog.sponsor(ended)["name"], state.athlete_label(), entry["name"]], 0)
		CareerUfcInvite.KIND:
			CareerUfcInvite.accept(state, invite)
		"contract":
			sign_contract(state, invite["offer"])
		"instructional":
			state.instructionals_owned.append({"title": LocalText.message("No-Gi System Vol. %d") % (state.instructionals_owned.size() + 1), "followers": state.followers, "golds": grand_slam_golds(state)})
		"cover":
			state.covers.append(cover_data(state, str(invite["outlet"]), str(invite.get("event", ""))))
	return true


static func fight_night_wins(state: CareerState) -> int:
	var wins: int = 0
	for result: Dictionary in state.bout_results:
		if bool(result.get("won", false)) and str(result.get("event", "")).begins_with("UFC BJJ FIGHT NIGHT "):
			wins += 1
	return wins


static func flo_gold(state: CareerState) -> bool:
	## A gold at an IBJJF or ADCC event.
	for result: Dictionary in state.bout_results:
		if int(result.get("placement", 0)) == 1 and str(result.get("org", "")) in CareerCatalog.FLO_ORGS:
			return true
	return state.has_grand_slam_title()


static func contract_offers(state: CareerState, wins: int) -> Array[Dictionary]:
	## The exclusivity contracts a free agent has earned.
	var offers: Array[Dictionary] = []
	if not state.is_free_agent():
		return offers
	if state.followers >= FLO_FOLLOWERS and wins >= FLO_WINS and flo_gold(state):
		offers.append(FLO_OFFER.duplicate())
	var roster: bool = state.followers >= CONTRACT_FOLLOWERS and wins >= CONTRACT_WINS
	if roster and CareerUfcInvite.has_qualifying_gold(state) and fight_night_wins(state) >= ROSTER_FIGHT_NIGHT_WINS:
		offers.append(UFC_OFFER.duplicate())
	return offers


static func contract_terms(offer: Dictionary) -> String:
	## The message that carries an offer: what it pays and which events it closes.
	if str(offer["org"]) == "FLOGRAPPLING":
		return LocalText.message("An exclusive deal for %d months that pays by goal: %s for every %d podiums at IBJJF and ADCC events. While it runs you fight IBJJF and ADCC events only: the UFC BJJ is closed to you.") % [
			int(offer["months_left"]), CareerStyle.money(flo_pay(offer)), FLO_GOAL,
		]
	return LocalText.message("A roster spot: %d fights, %s to show and %s to win. While it runs you fight UFC BJJ events only: IBJJF and ADCC are closed to you.") % [
		int(offer["fights_left"]), CareerStyle.money(int(offer["show"])), CareerStyle.money(int(offer["win"])),
	]


static func contract_sender(org: String) -> String:
	return CareerCatalog.FLOGRAPPLING if org == "FLOGRAPPLING" else org


static func _contract_invite(state: CareerState, offer: Dictionary) -> Dictionary:
	## {} while the last answer to this company is still fresh.
	var org: String = str(offer["org"])
	if state.contract_asked.has(org) and state.stamp() - int(state.contract_asked[org]) < CONTRACT_EVERY_WEEKS:
		return {}
	state.contract_asked[org] = state.stamp()
	return {
		"id": "contract_%s_%d" % [org, state.stamp()], "kind": "contract", "outlet": contract_sender(org), "weeks_left": 3,
		"offer": offer, "title": LocalText.message("%s · Exclusive Contract") % org, "desc": contract_terms(offer),
		"a_label": "SIGN CONTRACT", "a_followers": 300, "a_post": LocalText.message("%s signs an exclusive contract with %s.") % [state.athlete_label(), org],
		"b_label": "STAY A FREE AGENT", "b_followers": 0, "b_post": "",
	}


static func sign_contract(state: CareerState, offer: Dictionary) -> void:
	## The entries to events the contract closes are refunded.
	state.active_contract = offer.duplicate()
	flo_quest(state)
	for id: String in state.registrations.keys():
		var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(id)
		if event != null and not event.invite_only and not id in state.fought_events and event.org in blocked_orgs(state):
			state.cash += CareerSession.paid_fee(state, event)
			state.registrations.erase(id)
	prune_invites(state)
	CareerUfcInvite.restore_booking(state)


static func flo_pay(deal: Dictionary) -> int:
	## A contract signed before 17/12/2026 keeps its monthly figure as the quest fee.
	return int(deal.get("pay", deal.get("monthly", FLO_OFFER["pay"])))


static func flo_quest(state: CareerState) -> Dictionary:
	## The FloGrappling contract's running quest ({} without that contract), written on
	## first use so an older save gets one.
	if str(state.active_contract.get("org", "")) != "FLOGRAPPLING":
		return {}
	if not state.active_contract.has("quest"):
		state.active_contract["quest"] = {
			"kind": "podiums", "target": FLO_GOAL, "progress": 0,
			"deadline": state.stamp() + CareerSponsorship.QUEST_MONTHS * CareerSponsorship.WEEKS_PER_MONTH,
		}
	return state.active_contract["quest"]


static func contract_bout(state: CareerState, event: CareerCalendar.CareerEvent, summary: CareerResults.Summary) -> void:
	## A podium at an IBJJF or ADCC event moves the FloGrappling quest; done, it pays.
	var quest: Dictionary = flo_quest(state)
	if quest.is_empty() or summary.placement <= 0 or not event.org in CareerCatalog.FLO_ORGS:
		return
	quest["progress"] = int(quest["progress"]) + 1
	if int(quest["progress"]) < int(quest["target"]):
		return
	summary.earnings["FLOGRAPPLING QUEST"] = flo_pay(state.active_contract)
	state.active_contract.erase("quest")
	flo_quest(state)
	state.post(CareerCatalog.FLOGRAPPLING, LocalText.message("Quest done. Next goal: %d podiums in the next %d months.") % [FLO_GOAL, CareerSponsorship.QUEST_MONTHS], 0)


static func contract_month_passed(state: CareerState) -> void:
	## A contract counted in months (FloGrappling) ends when they run out.
	if not state.active_contract.has("months_left"):
		return
	state.active_contract["months_left"] = int(state.active_contract["months_left"]) - 1
	if int(state.active_contract["months_left"]) > 0 and state.stamp() + 1 >= int(flo_quest(state)["deadline"]):
		state.active_contract.erase("quest")
		flo_quest(state)
		state.post(CareerCatalog.FLOGRAPPLING, LocalText.message("The goal was missed. Here is a new one: %d podiums in the next %d months.") % [FLO_GOAL, CareerSponsorship.QUEST_MONTHS], 0)
	if int(state.active_contract["months_left"]) > 0:
		return
	var org: String = str(state.active_contract["org"])
	state.active_contract = {}
	state.contract_asked.erase(org)
	state.post(contract_sender(org), LocalText.message("The contract reached its end. You are a free agent again."), 0)


static func blocked_orgs(state: CareerState) -> PackedStringArray:
	## Organizations an exclusivity contract closes to the athlete.
	var org: String = str(state.active_contract.get("org", ""))
	return closed_by(org) if org in ["UFC BJJ", "FLOGRAPPLING"] else PackedStringArray()


static func enabled_only(orgs: PackedStringArray) -> PackedStringArray:
	## Organizations of the list that are on the calendar (CareerCalendar.ENABLED_ORGS).
	var kept: PackedStringArray = PackedStringArray()
	for org: String in orgs:
		if org in CareerCalendar.ENABLED_ORGS:
			kept.append(org)
	return kept


static func interview_question(summary: CareerResults.Summary, event_name: String) -> String:
	## The question the summary asks when he did not talk at the reporter (CareerInterviewScript).
	return CareerInterviewScript.opening(summary, event_name)


static func answer_interview(state: CareerState, summary: CareerResults.Summary, humble: bool) -> String:
	## Push Press BJJ: humble +60 followers; callout doubles the bout's followers. Both
	## move the public image and the sponsors (CareerImage.speak).
	var gain: int = 60 if humble else maxi(120, absi(summary.followers) * 2)
	var text: String = (
		LocalText.message("Push Press BJJ: %s stays humble and thanks the team after facing %s.") % [state.athlete_label(), summary.opponent]
		if humble
		else LocalText.message("Push Press BJJ: \"Run it back, %s!\" %s starts a rivalry.") % [summary.opponent, state.athlete_label()]
	)
	CareerImage.speak(state, humble, "" if humble else summary.opponent)
	state.followers = clampi(state.followers + gain, 0, 10000)
	state.latest_interview = {"text": text, "followers": gain}
	state.post("push_press", text, gain, {"read": true})
	state.interview_followers += gain
	return text


static func contract_asks(state: CareerState, org: String, wins: int) -> Array[Dictionary]:
	## What an exclusivity contract asks, in the rows of CareerSponsorMerit.asks.
	## Example: contract_asks(state, "FLOGRAPPLING", 21)[0] -> {"label": "FOLLOWERS", "have": 3200, "need": 3000, "met": true}
	if org == "FLOGRAPPLING":
		return [
			CareerSponsorMerit._ask("FOLLOWERS", state.followers, FLO_FOLLOWERS),
			CareerSponsorMerit._ask("WINS", wins, FLO_WINS),
			{"label": "GOLD AT AN IBJJF OR ADCC EVENT", "have": -1, "need": -1, "met": flo_gold(state)},
		]
	return [
		CareerSponsorMerit._ask("FOLLOWERS", state.followers, CONTRACT_FOLLOWERS),
		CareerSponsorMerit._ask("WINS", wins, CONTRACT_WINS),
		CareerSponsorMerit._ask("FIGHT NIGHT WINS", fight_night_wins(state), ROSTER_FIGHT_NIGHT_WINS),
		{"label": "GOLD AT A MAJOR EVENT", "have": -1, "need": -1, "met": CareerUfcInvite.has_qualifying_gold(state)},
	]


static func closed_by(org: String) -> PackedStringArray:
	## The organizations a contract with `org` closes. Example: closed_by("FLOGRAPPLING") -> ["UFC BJJ"]
	return enabled_only(PackedStringArray(["IBJJF", "ADCC"] if org == "UFC BJJ" else ["UFC BJJ"]))
