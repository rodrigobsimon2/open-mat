class_name CareerMedia
extends RefCounted
## MatFeed invites, the Push Press BJJ post-event interview, sponsor offers
## and organization contracts (spec v1.5 §4, §6, §7). Every invite has a
## deadline in weeks and two answers; the answer posts a headline:
## - podcasts (hype 400+): HUMBLE (+hype) or TRASH TALK (2x hype,
##   names a rival);
## - magazine cover (after a Grand Slam / ADCC / belt win): +600 hype;
## - Joe Rogan Experience (hype 6000+): +1500 hype;
## - sponsors: Tier 1 barter from the start, Tier 2 / Tier 3 by hype (Tier 2
##   offers -25% for a Creonte); terms, bonuses and the brands' calls
##   (answered here, resolve_invite) in CareerSponsorship;
## - seminars and instructionals (05/12/2026): only by invitation; accepting
##   books the activity in the week planner for BOOKING_WEEKS, declining costs
##   hype; a declined GracieMag cover also costs hype;
## - contracts: UFC BJJ exclusive (blocks ADCC), offered once the athlete has
##   hype and wins (ONE Championship left the game on 03/12/2026).
## Podcasts take no weekly block here (proto; the spec says 1 block): they
## cost 10 energy and 5 fatigue when answered.
## Example: CareerMedia.weekly_invites(state)

const PODCAST_EVERY_WEEKS: int = 5
const PODCASTS: PackedStringArray = ["mental_models", "connect_cast"]
const UFC_OFFER: Dictionary = {"org": "UFC BJJ", "fights_left": 4, "show": 15000, "win": 15000, "sub_bonus": 0, "months": 18}
## Raised with the invite (operator 13/12/2026; were 2500 and 4).
const CONTRACT_HYPE: int = 5000
const CONTRACT_WINS: int = 8
const ROSTER_FIGHT_NIGHT_WINS: int = 2
## Invitations to teach a seminar / record a course (by date, like podcasts).
const SEMINAR_EVERY_WEEKS: int = 6
const INSTRUCTIONAL_EVERY_WEEKS: int = 8
const BOOKING_WEEKS: int = 4
const DECLINE_HYPE: int = -40


static func weekly_invites(state: CareerState) -> void:
	## New invites at the start of each week (deterministic by date).
	prune_invites(state)
	CareerSponsorship.weekly_calls(state)
	CareerUfcInvite.weekly_check(state)
	_add(state, _routine_invite(state))


static func _routine_invite(state: CareerState) -> Dictionary:
	## One routine invitation per week. Keep rarer opportunities ahead of recurring podcasts.
	var stamp: int = state.stamp()
	if state.month == 1 and state.week == 1 and state.sponsors.is_empty():
		return sponsor_offer(state, "acai")
	var booking: Dictionary = _booking_invite_due(state, stamp)
	if not booking.is_empty():
		return booking
	if state.hype >= 6000 and stamp % 13 == 0:
		return _podcast(state, "rogan", 1500, 1500)
	if state.hype >= 400 and stamp % PODCAST_EVERY_WEEKS == 0:
		var outlet: String = PODCASTS[(stamp / PODCAST_EVERY_WEEKS) % PODCASTS.size()]
		return _podcast(state, outlet, 120, 280)
	return _next_sponsor_offer(state) if state.week == 2 else {}


static func _booking_invite_due(state: CareerState, stamp: int) -> Dictionary:
	var seminar: Dictionary = CareerCatalog.action("seminar")
	if state.hype >= int(seminar["hype_min"]) and state.has_grand_slam_title() and stamp % SEMINAR_EVERY_WEEKS == 2:
		var invite: Dictionary = booking_invite(state, "seminar")
		if not invite.is_empty():
			return invite
	if state.hype >= int(CareerCatalog.action("instructional")["hype_min"]) and stamp % INSTRUCTIONAL_EVERY_WEEKS == 3:
		return booking_invite(state, "instructional")
	return {}


static func booking_invite(state: CareerState, action_id: String) -> Dictionary:
	## Invite that unlocks an invite-only action. booking_invite(state, "seminar")
	if state.booked(action_id):
		return {}
	var course: bool = action_id == "instructional"
	return {
		"id": "booking_%s_%d" % [action_id, state.stamp()], "kind": "booking", "action": action_id,
		"outlet": "bjj_fanatics" if course else CareerCatalog.GENERAL_NEWS, "weeks_left": 2,
		"title": "BJJ Fanatics · Record an Instructional" if course else "Seminar Invite",
		"desc": (LocalText.message("A full week in the studio (all 5 blocks): +hype now, royalties every month.") if course
			else "A gym wants you to teach a seminar. Plan it in any block in the next %d weeks." % BOOKING_WEEKS),
		"a_label": "ACCEPT", "a_hype": 0, "a_post": "",
		"b_label": "DECLINE (%d HYPE)" % DECLINE_HYPE, "b_hype": DECLINE_HYPE, "b_post": "",
	}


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
	## Use the career date for deadlines, including saves reopened mid-week.
	var seen: Dictionary = {}
	var kept: Array[Dictionary] = []
	var now: int = state.stamp() + advance
	for invite: Dictionary in state.invites:
		var kind: String = str(invite.get("kind", ""))
		var key: String = str(invite.get("id", ""))
		var expires: int = int(invite.get("expires_at", state.stamp() + int(invite.get("weeks_left", 2))))
		invite["expires_at"] = expires
		invite["weeks_left"] = expires - now
		if expires <= now:
			if kind == "sponsor_call" and not seen.has(key):
				CareerSponsorship.call_expired(state, invite)
			seen[key] = true
			continue
		if kind == CareerUfcInvite.KIND:
			key = kind
			if not CareerUfcInvite.available(state, str(invite.get("event", "")), now):
				continue
		if kind == "sponsor":
			key = "offer_" + str(invite.get("sponsor", ""))
			if not _open_for(state, CareerCatalog.sponsor(str(invite.get("sponsor", "")))):
				continue
		if kind == "sponsor_call" and not state.sponsors.has(invite.get("sponsor", "")):
			continue
		if not seen.has(key):
			kept.append(invite)
			seen[key] = true
	state.unread_feed = maxi(0, state.unread_feed - (state.invites.size() - kept.size()))
	state.invites = kept


static func _podcast(state: CareerState, outlet: String, humble_hype: int, trash_hype: int) -> Dictionary:
	var name: String = str(CareerCatalog.OUTLETS[outlet]["name"])
	return {
		"id": "pod_%s" % outlet, "kind": "podcast", "outlet": outlet, "weeks_left": 2,
		"title": "%s · Episode Invite" % name,
		"desc": "A 45-minute episode about your game and your next event.",
		"a_label": "HUMBLE (+HYPE)", "a_hype": humble_hype,
		"a_post": "Respectful words on %s: coaches, partners and sponsors thanked." % name,
		"b_label": "TRASH TALK (+2X HYPE)", "b_hype": trash_hype,
		"b_post": "Fireworks on %s: %s calls out the division's top 5!" % [name, state.athlete_label()],
	}


static func offer_cover(state: CareerState, event_name: String) -> void:
	_add(state, {
		"id": "cover_%d" % state.stamp(), "kind": "cover", "outlet": "graciemag", "weeks_left": 3,
		"title": "GracieMag Cover Shoot", "desc": "Champion at %s: the cover is yours." % event_name,
		"a_label": "ACCEPT (+600 HYPE)", "a_hype": 600, "a_post": "On the cover of GracieMag: the champion of %s." % event_name,
		"b_label": "DECLINE (%d HYPE)" % (DECLINE_HYPE * 2), "b_hype": DECLINE_HYPE * 2, "b_post": "",
	})


static func sponsor_offer(state: CareerState, sponsor_id: String) -> Dictionary:
	var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
	if entry.is_empty() or not _open_for(state, entry):
		return {}
	var monthly: int = int(entry["monthly"])
	if int(entry["tier"]) == 2:
		monthly = roundi(monthly * CareerLoyalty.tier2_factor(state))
	monthly = roundi(monthly * CareerImage.offer_factor(state, entry))
	var value: String = LocalText.message(str(entry.get("perk", ""))) if monthly == 0 else LocalText.message("%s / month") % CareerStyle.money(monthly)
	if monthly > 0:
		value += " · " + CareerSponsorship.bonus_text(entry).to_lower()
	value += LocalText.message(" · %s · %d months") % [CareerSponsorship.duty_text(entry).to_lower(), CareerSponsorship.term_months(entry)]
	for rival: String in CareerSponsorship.conflicts(state, entry):
		value += LocalText.message(" · replaces %s") % CareerCatalog.sponsor(rival)["name"]
	return {
		"id": "sponsor_%s" % sponsor_id, "kind": "sponsor", "outlet": CareerCatalog.GENERAL_NEWS, "weeks_left": 3,
		"sponsor": sponsor_id, "monthly": monthly, "title": LocalText.message("Sponsor Offer · %s") % entry["name"],
		"desc": LocalText.message("%s · Tier %d · %s") % [" / ".join(Array(CareerSponsorship.niches(entry)).map(LocalText.label)), entry["tier"], value],
		"a_label": "SIGN DEAL", "a_hype": 40, "a_post": LocalText.message("%s signs %s.") % [entry["name"], state.athlete_label()],
		"b_label": "DECLINE", "b_hype": 0, "b_post": "",
	}


static func _open_for(state: CareerState, entry: Dictionary) -> bool:
	return CareerSponsorship.can_offer(state, entry)


static func _next_sponsor_offer(state: CareerState) -> Dictionary:
	## Offer the highest eligible tier, rotating brands across months.
	for tier: int in [3, 2, 1]:
		for index: int in range(CareerCatalog.SPONSORS.size()):
			var offset: int = state.stamp() / 4
			var entry: Dictionary = CareerCatalog.SPONSORS[(index + offset) % CareerCatalog.SPONSORS.size()]
			if int(entry["tier"]) != tier or state.hype < CareerImage.hype_needed(state, entry):
				continue
			if not _open_for(state, entry):
				continue
			return sponsor_offer(state, str(entry["id"]))
	return {}


static func resolve_invite(state: CareerState, invite_id: String, accept_first: bool) -> String:
	## Applies the chosen answer; returns the posted headline ("" = none).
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
	var hype: int = int(invite[key + "_hype"])
	var text: String = str(invite[key + "_post"])
	if str(invite["kind"]) == "sponsor" and accept_first:
		var entry: Dictionary = CareerCatalog.sponsor(str(invite["sponsor"]))
		if not _open_for(state, entry):
			return ""
		var terms: Dictionary = sponsor_offer(state, str(entry["id"]))
		for ended: String in CareerSponsorship.sign(state, entry, int(invite.get("monthly", terms["monthly"])), int(invite.get("level", 1))):
			state.post(CareerCatalog.GENERAL_NEWS, "%s ends with %s: %s signs a rival brand." % [CareerCatalog.sponsor(ended)["name"], state.athlete_label(), entry["name"]], 0)
		CareerSponsorAgenda.reschedule(state)
	if str(invite["kind"]) == CareerUfcInvite.KIND and accept_first:
		CareerUfcInvite.accept(state, invite)
		CareerSponsorAgenda.reschedule(state)
	if str(invite["kind"]) == "booking" and accept_first:
		state.bookings[str(invite["action"])] = state.stamp() + BOOKING_WEEKS
	if str(invite["kind"]) == "sponsor_call":
		CareerSponsorship.answer_call(state, invite, accept_first)
	if str(invite["kind"]) == "podcast":
		state.weekly_energy = maxi(0, state.weekly_energy - 10)
		state.monthly_fatigue = mini(100, state.monthly_fatigue + 5)
		CareerImage.speak(state, accept_first, "" if accept_first else "Division Top 5")
	state.hype = clampi(state.hype + hype, 0, 10000)
	if not text.is_empty() and str(invite["kind"]) in ["sponsor", "sponsor_call", CareerUfcInvite.KIND, "cover"]:
		state.post(str(invite["outlet"]), text, hype)
	prune_invites(state)
	return text


static func fight_night_wins(state: CareerState) -> int:
	var wins: int = 0
	for result: Dictionary in state.bout_results:
		if bool(result.get("won", false)) and str(result.get("event", "")).begins_with("UFC BJJ FIGHT NIGHT "):
			wins += 1
	return wins


static func contract_offers(state: CareerState, wins: int) -> Array[Dictionary]:
	if not state.is_free_agent() or state.hype < CONTRACT_HYPE or wins < CONTRACT_WINS:
		return []
	if not CareerUfcInvite.has_qualifying_gold(state) or fight_night_wins(state) < ROSTER_FIGHT_NIGHT_WINS:
		return []
	var offers: Array[Dictionary] = []
	for offer: Dictionary in [UFC_OFFER]:
		if str(offer["org"]) in CareerCalendar.ENABLED_ORGS:
			offers.append(offer.duplicate())
	return offers


static func sign_contract(state: CareerState, offer: Dictionary) -> void:
	state.active_contract = offer.duplicate()
	prune_invites(state)
	CareerUfcInvite.restore_booking(state)
	CareerSponsorAgenda.reschedule(state)
	state.hype = mini(10000, state.hype + 300)


static func blocked_orgs(state: CareerState) -> PackedStringArray:
	match str(state.active_contract.get("org", "")):
		"UFC BJJ":
			return enabled_only(PackedStringArray(["IBJJF", "ADCC"]))
	return PackedStringArray()


static func enabled_only(orgs: PackedStringArray) -> PackedStringArray:
	## Organizations of the list that are on the calendar (CareerCalendar.ENABLED_ORGS).
	var kept: PackedStringArray = PackedStringArray()
	for org: String in orgs:
		if org in CareerCalendar.ENABLED_ORGS:
			kept.append(org)
	return kept


static func interview_question(summary: CareerResults.Summary, event_name: String) -> String:
	if summary.method == "submission" and summary.won:
		return LocalText.message("That finish at %s was nasty. Who do you want next?") % event_name
	if summary.won:
		return LocalText.message("Tough one at %s. How did you break him down?") % event_name
	return LocalText.message("Not your day at %s. What happened out there?") % event_name


static func answer_interview(state: CareerState, summary: CareerResults.Summary, humble: bool) -> String:
	## Push Press BJJ: humble +60 hype; callout doubles the bout's hype. Both move
	## the public image and the sponsors (CareerImage.speak).
	var gain: int = 60 if humble else maxi(120, absi(summary.hype) * 2)
	var text: String = (
		LocalText.message("Push Press BJJ: %s stays humble and thanks the team after facing %s.") % [state.athlete_label(), summary.opponent]
		if humble
		else LocalText.message("Push Press BJJ: \"Run it back, %s!\" %s starts a rivalry.") % [summary.opponent, state.athlete_label()]
	)
	CareerImage.speak(state, humble, "" if humble else summary.opponent)
	state.hype = clampi(state.hype + gain, 0, 10000)
	state.latest_interview = {"text": text, "hype": gain}
	state.interview_hype += gain
	return text
