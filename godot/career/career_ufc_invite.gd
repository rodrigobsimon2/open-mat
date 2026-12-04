class_name CareerUfcInvite
extends RefCounted
## Invitation to a UFC BJJ fight night for an athlete without a contract
## (operator 03/12/2026: "caso você vença um número de lutas por finalização e
## uma quantidade de eventos e tenha um dado nível de hype você seja convidado
## para lutar um evento do UFC BJJ"). Each week the three marks are checked;
## once all are met the next card's matchmaker writes to the inbox. Accepting
## opens that one card (CareerSession.block_reason); the purse is the open
## purse, a contract (CareerMedia.contract_offers) still pays more.
## The three thresholds are prototype values, not from the spec.
## Example: CareerUfcInvite.weekly_check(state)

const SUB_WINS: int = 3
const EVENTS: int = 3
const HYPE: int = 1000
const KIND: String = "ufc_card"


static func met(state: CareerState) -> bool:
	return (
		state.career_subs >= SUB_WINS
		and state.fought_events.size() >= EVENTS
		and state.hype >= HYPE
	)


static func progress_text(state: CareerState) -> String:
	## "3 SUB WINS (1) · 3 EVENTS (2) · 1000 HYPE (450)": target, then current.
	return "%d SUB WINS (%d) · %d EVENTS (%d) · %d HYPE (%d)" % [
		SUB_WINS, state.career_subs, EVENTS, state.fought_events.size(), HYPE, state.hype
	]


static func next_card(state: CareerState) -> CareerCalendar.CareerEvent:
	## First fight night at least one full week ahead (cards: even months, week 4).
	var year: int = state.year
	var month: int = state.month
	for step: int in range(13):
		var ahead: bool = step > 0 or state.week < 4
		if month % 2 == 0 and ahead:
			return CareerCalendar.event_by_id("ufccard_%d_%d" % [year, month])
		month += 1
		if month > 12:
			month = 1
			year += 1
	return null


static func invited(state: CareerState, event_id: String) -> bool:
	return event_id in state.ufc_invites


static func weekly_check(state: CareerState) -> void:
	## One invitation per card, only for free agents who meet the three marks.
	if not state.is_free_agent() or not met(state):
		return
	var card: CareerCalendar.CareerEvent = next_card(state)
	if card == null or invited(state, card.id) or card.id in state.ufc_offered:
		return
	state.ufc_offered.append(card.id)
	CareerMedia.add_invite(state, offer(state, card))


static func offer(state: CareerState, card: CareerCalendar.CareerEvent) -> Dictionary:
	return {
		"id": "ufc_%s" % card.id, "kind": KIND, "outlet": "flo_news", "weeks_left": 3,
		"event": card.id,
		"title": "%s · Fight Offer" % card.name,
		"desc": "The matchmakers saw the finishes. One bout in %s, %s, week %d." % [
			card.city, CareerCalendar.month_name(card.month), card.week
		],
		"a_label": "ACCEPT (+250 HYPE)", "a_hype": 250,
		"a_post": "%s steps into the bowl: booked for %s." % [state.athlete_label(), card.name],
		"b_label": "DECLINE", "b_hype": 0, "b_post": "",
	}


static func accept(state: CareerState, invite: Dictionary) -> void:
	## Opens the card named in the invite for registration.
	var event_id: String = str(invite.get("event", ""))
	if event_id != "" and not invited(state, event_id):
		state.ufc_invites.append(event_id)
