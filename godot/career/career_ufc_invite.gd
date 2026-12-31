class_name CareerUfcInvite
extends RefCounted
## Invitation to a UFC BJJ fight night for an athlete without a contract
## (operator 03/12/2026: "caso você vença um número de lutas por finalização e
## uma quantidade de eventos e tenha um dado nível de followers você seja convidado
## para lutar um evento do UFC BJJ"). Each week the three marks are checked;
## once all are met the next card's matchmaker writes to the inbox. Accepting
## opens that one card (CareerSession.block_reason); the purse is the open
## purse, a contract (CareerMedia.contract_offers) still pays more.
## The three thresholds are prototype values, not from the spec.
## Example: CareerUfcInvite.weekly_check(state)

## Operator 13/12/2026: "tá bem fácil ser chamado pra lutar o ufc bjj" (were 3, 3 and
## 1000: two good Opens were enough).
const SUB_WINS: int = 6
const EVENTS: int = 6
const FOLLOWERS: int = 2500
const KIND: String = "ufc_card"
## Ids of the UFC BJJ cards in CareerCalendar.
const CARD_PREFIX: String = "ufccard_"


static func met(state: CareerState) -> bool:
	return (
		state.career_subs >= SUB_WINS
		and state.fought_events.size() >= EVENTS
		and state.followers >= FOLLOWERS
		and has_qualifying_gold(state)
	)


static func has_qualifying_gold(state: CareerState) -> bool:
	## Recognize podium records already stored in existing careers.
	if state.has_grand_slam_title():
		return true
	for result: Dictionary in state.bout_results:
		if int(result.get("placement", 0)) != 1:
			continue
		var event: String = str(result.get("event", ""))
		if event.begins_with("UFC BJJ OPENS ") or event in ["ADCC TRIALS", "ADCC WORLD CHAMPIONSHIP"]:
			return true
	return false


static func progress_text(state: CareerState) -> String:
	## "3 SUB WINS (1) · 3 EVENTS (2) · 1000 FOLLOWERS (450)": target, then current.
	return LocalText.message("GOLD AT UFC BJJ OPEN, IBJJF GRAND SLAM OR ADCC TRIALS/WORLDS · %d SUB WINS (%d) · %d EVENTS (%d) · %d FOLLOWERS (%d)") % [
		SUB_WINS, state.career_subs, EVENTS, state.fought_events.size(), FOLLOWERS, state.followers
	]


static func next_card(state: CareerState) -> CareerCalendar.CareerEvent:
	## First fight night at least one full week ahead (cards: even months, week 4) that the
	## athlete is cleared to fight (CareerInjury).
	var year: int = state.year
	var month: int = state.month
	for step: int in range(13):
		var ahead: bool = step > 0 or state.week < 4
		if month % 2 == 0 and ahead:
			var card: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufccard_%d_%d" % [year, month])
			if card != null and CareerSession._week_index(card) >= state.stamp() + CareerInjury.out_weeks(state):
				return card
		month += 1
		if month > 12:
			month = 1
			year += 1
	return null


static func available(state: CareerState, event_id: String, week_stamp: int) -> bool:
	var card: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(event_id)
	if card == null or not card.invite_only or card.org != "UFC BJJ":
		return false
	var date: int = CareerSession._week_index(card)
	if date < week_stamp or (date == state.stamp() and CareerWeek.camp_done(state)):
		return false
	if event_id in state.fought_events or state.registrations.has(event_id):
		return false
	return state.is_free_agent() and has_qualifying_gold(state) and not invited(state, event_id)


static func invited(state: CareerState, event_id: String) -> bool:
	return event_id in state.ufc_invites


static func weekly_check(state: CareerState) -> void:
	## One invitation per card, only for free agents who meet the three marks.
	if not state.is_free_agent() or not met(state) or booked_card(state) != null:
		return
	var card: CareerCalendar.CareerEvent = next_card(state)
	if card == null or invited(state, card.id) or card.id in state.ufc_offered:
		return
	for pending: Dictionary in state.invites:
		if pending.get("kind") == KIND:
			return
	state.ufc_offered.append(card.id)
	CareerMedia.add_invite(state, offer(state, card))


static func offer(state: CareerState, card: CareerCalendar.CareerEvent) -> Dictionary:
	return {
		"id": "ufc_%s" % card.id, "kind": KIND, "outlet": "UFC BJJ", "weeks_left": mini(3, CareerSession._week_index(card) - state.stamp() + 1),
		"event": card.id,
		"title": LocalText.message("%s · Fight Offer") % card.name,
		"desc": LocalText.message("One-fight contract in %s, %s, week %d. You remain a free agent.") % [
			card.city, LocalText.message(CareerCalendar.month_name(card.month)), card.week
		],
		"a_label": "ACCEPT (+250 FOLLOWERS)", "a_followers": 250,
		"a_post": LocalText.message("%s steps into the bowl: booked for %s.") % [state.athlete_label(), card.name],
		"b_label": "DECLINE", "b_followers": 0, "b_post": "",
	}


static func accept(state: CareerState, invite: Dictionary) -> void:
	## Opens the card named in the invite for registration.
	var event_id: String = str(invite.get("event", ""))
	if available(state, event_id, state.stamp()):
		state.ufc_invites.append(event_id)
		book(state, CareerCalendar.event_by_id(event_id))


static func booked_card(state: CareerState) -> CareerCalendar.CareerEvent:
	for id: String in state.registrations:
		if id.begins_with(CARD_PREFIX) and not id in state.fought_events:
			var card: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(id)
			if card != null and CareerSession._week_index(card) >= state.stamp():
				return card
	return null


static func book(state: CareerState, card: CareerCalendar.CareerEvent) -> void:
	## Reserve the bout. Under contract the entries ahead are refunded (the contract
	## closes them); a free agent who accepted an invitation keeps his, except the one
	## in the card's own week (operator 16/12/2026: an invitation closes nothing).
	var min_week: int = state.stamp() + (1 if CareerWeek.camp_done(state) else 0)
	var card_week: int = CareerSession._week_index(card)
	for id: String in state.registrations.keys():
		var other: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(id)
		if other == null or other.invite_only:
			continue
		var closed: bool = str(state.active_contract.get("org", "")) == "UFC BJJ" or CareerSession._week_index(other) == card_week
		if closed and CareerSession._week_index(other) >= min_week:
			state.cash += CareerSession.paid_fee(state, other)
			state.registrations.erase(id)
	state.registrations[card.id] = CareerSession.ENTERED
	if CareerSession._week_index(card) == state.stamp() and not CareerWeek.camp_done(state):
		for slot: int in range(CareerState.SLOT_COUNT - 1, -1, -1):
			if CareerWeek.planned_energy(state) < 0:
				state.slots[slot] = ""


static func restore_booking(state: CareerState) -> void:
	## Recover the pending fight from career saves that only recorded permission to enter.
	## A contract that closes UFC BJJ drops the card instead (operator 19/12/2026: under
	## the FloGrappling contract the cards kept coming, and every load booked an old
	## invitation again, which refunded all the entries made ahead: "não está salvando as
	## inscrições que eu estou fazendo adiantado").
	if "UFC BJJ" in CareerMedia.blocked_orgs(state):
		for id: String in state.registrations.keys():
			if id.begins_with(CARD_PREFIX) and not id in state.fought_events:
				state.registrations.erase(id)
		return
	var card: CareerCalendar.CareerEvent = booked_card(state)
	if card == null:
		for id: String in state.ufc_invites:
			var candidate: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(id)
			if candidate == null or id in state.fought_events or CareerSession._week_index(candidate) < state.stamp() + CareerInjury.out_weeks(state):
				continue
			if card == null or CareerSession._week_index(candidate) < CareerSession._week_index(card):
				card = candidate
	if card == null and state.active_contract.get("org") == "UFC BJJ":
		card = next_card(state)
	if card != null:
		book(state, card)
