class_name CareerSponsorAgenda
extends RefCounted
## Places sponsor work on weekdays. Issued calls keep their date and outcome
## in the save. Upcoming calls can follow changes to the fight schedule.

const WEEKDAYS: PackedInt32Array = [2, 4, 1, 3]
const DAYS_PER_WEEK: int = 7
const WEEKS_PER_MONTH: int = 4


static func month_plan(state: CareerState) -> Array[Dictionary]:
	## Current month's commitments, including calls already completed.
	if state.sponsor_schedule_key == _schedule_key(state):
		var scheduled: Array[Dictionary] = []
		scheduled.assign(state.sponsor_commitments.values())
		return scheduled
	return _build_plan(state, state.week)


static func save_plan(state: CareerState) -> Array[Dictionary]:
	## Freeze projected dates until a deal or fight booking changes.
	var plan: Array[Dictionary] = month_plan(state)
	_store_plan(state, plan, _schedule_key(state))
	return plan


static func _store_plan(state: CareerState, plan: Array[Dictionary], key: String) -> void:
	state.sponsor_commitments.clear()
	for call: Dictionary in plan:
		state.sponsor_commitments[call["id"]] = call
	state.sponsor_schedule_key = key


static func reschedule(state: CareerState) -> void:
	## Booking and contract changes only move work that has yet to reach the inbox.
	var key: String = _schedule_key(state)
	if state.sponsor_schedule_key == key:
		return
	_store_plan(state, _build_plan(state, state.week + 1), key)


static func _schedule_key(state: CareerState) -> String:
	var sponsors: Array = state.sponsors.keys()
	sponsors.sort()
	var bookings: Array = []
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, state.month):
		if state.registrations.has(event.id):
			bookings.append(event.id)
	return JSON.stringify([state.year, state.month, sponsors, bookings])


static func _build_plan(state: CareerState, first_week: int) -> Array[Dictionary]:
	var placed: Dictionary = {}
	var rows: Array[Dictionary] = []
	for call: Dictionary in state.sponsor_commitments.values():
		if _this_month(state, call) and call["status"] != "SCHEDULED":
			rows.append(call)
			placed[int(call["day"])] = call
	var fights: Dictionary = _booked_fights(state)
	var requests: Array[Dictionary] = _requests(state, first_week)
	for request: Dictionary in requests:
		if request["call"] == "event" and _place_campaign(request, fights, placed):
			rows.append(request)
	for request: Dictionary in requests:
		if request.has("day"):
			continue
		if request["call"] == "event":
			request["call"] = "brand_campaign"
		var day: int = _best_day(request, fights, placed)
		if day > 0:
			_place(request, day, placed)
			rows.append(request)
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["day"]) < int(b["day"]))
	return rows


static func _requests(state: CareerState, first_week: int) -> Array[Dictionary]:
	var requests: Array[Dictionary] = []
	var ids: Array = state.sponsors.keys()
	ids.sort()
	for sponsor_id: String in ids:
		var deal: Dictionary = state.sponsors[sponsor_id]
		var kinds: Array = CareerSponsorship.calls(CareerCatalog.sponsor(sponsor_id))
		var preferred: PackedInt32Array = CareerSponsorship.call_weeks(state, sponsor_id)
		var first_call_week: int = state.week + int(deal.get("first_call_at", 0)) - state.stamp()
		var first: int = maxi(first_week, first_call_week)
		for index: int in range(kinds.size()):
			var id: String = "call_%s_%d_%d" % [sponsor_id, index, state.year * 12 + state.month]
			if id in deal.get("sent", []):
				continue
			requests.append({
				"id": id, "sponsor": sponsor_id, "call": kinds[index], "first": first,
				"preferred": preferred[index], "year": state.year, "month": state.month,
				"status": "SCHEDULED",
			})
	return requests


static func _booked_fights(state: CareerState) -> Dictionary:
	var fights: Dictionary = {}
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, state.month):
		if event.week >= state.week and state.registrations.has(event.id) and not event.id in state.fought_events:
			fights[event.week] = event
	return fights


static func _place_campaign(request: Dictionary, fights: Dictionary, placed: Dictionary) -> bool:
	for week: int in range(int(request["first"]), WEEKS_PER_MONTH + 1):
		if not fights.has(week) or _has_campaign(week, placed):
			continue
		var day: int = _free_day(week, placed)
		if day > 0:
			_place(request, day, placed)
			request["event_name"] = (fights[week] as CareerCalendar.CareerEvent).name
			return true
	return false


static func _has_campaign(week: int, placed: Dictionary) -> bool:
	for call: Dictionary in placed.values():
		if int(call["week"]) == week and call["call"] == "event":
			return true
	return false


static func _best_day(request: Dictionary, fights: Dictionary, placed: Dictionary) -> int:
	var best_day: int = 0
	var best_score: int = 1000
	for week: int in range(int(request["first"]), WEEKS_PER_MONTH + 1):
		var day: int = _free_day(week, placed)
		if day == 0:
			continue
		var score: int = _week_load(week, str(request["sponsor"]), placed)
		score += 4 if fights.has(week) else 0
		score += posmod(week - int(request["preferred"]), WEEKS_PER_MONTH)
		if score < best_score:
			best_score = score
			best_day = day
	return best_day


static func _week_load(week: int, sponsor_id: String, placed: Dictionary) -> int:
	var load: int = 0
	for call: Dictionary in placed.values():
		if int(call["week"]) != week:
			continue
		load += 8
		if call["sponsor"] == sponsor_id:
			load += 8
	return load


static func _place(call: Dictionary, day: int, placed: Dictionary) -> void:
	call["day"] = day
	call["week"] = _week_of(day)
	placed[day] = call


static func _free_day(week: int, placed: Dictionary) -> int:
	for weekday: int in WEEKDAYS:
		var day: int = (week - 1) * DAYS_PER_WEEK + weekday
		if not placed.has(day):
			return day
	return 0


static func _week_of(day: int) -> int:
	return 1 + (day - 1) / DAYS_PER_WEEK


static func _this_month(state: CareerState, call: Dictionary) -> bool:
	return int(call["year"]) == state.year and int(call["month"]) == state.month


static func resolve(state: CareerState, invite: Dictionary, status: String) -> bool:
	## Record the outcome once, including decline and expiry.
	var call: Dictionary = state.sponsor_commitments.get(invite.get("id", ""), {})
	if call.is_empty():
		return true
	if call["status"] != "PENDING":
		return false
	call["status"] = status
	return true


static func restore(state: CareerState) -> void:
	## Recover the calendar entries of pending calls from saves before the agenda.
	var placed: Dictionary = {}
	for call: Dictionary in state.sponsor_commitments.values():
		if _this_month(state, call):
			placed[int(call["day"])] = call
	for invite: Dictionary in state.invites:
		if invite.get("kind") == "sponsor_call":
			_restore_call(state, invite, placed)


static func _restore_call(state: CareerState, invite: Dictionary, placed: Dictionary) -> void:
	var id: String = str(invite["id"])
	if state.sponsor_commitments.has(id) or not state.sponsors.has(invite["sponsor"]):
		return
	var day: int = _free_day(state.week, placed)
	if day == 0:
		return
	var call: Dictionary = {
		"id": id, "sponsor": invite["sponsor"], "call": invite["call"], "year": state.year,
		"month": state.month, "status": "PENDING",
	}
	var event: CareerCalendar.CareerEvent = _booked_fights(state).get(state.week)
	if call["call"] == "event" and event == null:
		call["call"] = "brand_campaign"
		invite["call"] = "brand_campaign"
	elif call["call"] == "event":
		call["event_name"] = event.name
	_place(call, day, placed)
	state.sponsor_commitments[id] = call
	invite["title"] = CareerSponsorship.call_title(call)
	invite["desc"] = CareerSponsorship.call_description(call)
	invite["a_label"] = "COMPLETE"
