class_name CareerSponsorship
extends RefCounted
## Sponsor tiers, what each deal pays and what it asks back (operator
## 01/12/2026: "separe os sponsors em tiers ... quais compromissos eu tenho que
## ter com eles"; then "tem que ser numa semana aleatória e o sponsor que faz
## o call": the brand calls, the athlete answers). Prototype sizes:
## - Tier 1 LOCAL BARTER: a perk in place of a monthly retainer
##   (CareerCatalog.SPONSORS "perk"); calls once a month (post); 6-month deal.
## - Tier 2 REGIONAL BRAND: monthly fee, $150 per win, $300 per event podium,
##   a one-time goal bonus; calls twice (post, event activation); 6 months.
## - Tier 3 GLOBAL BRAND: monthly fee, $500 per win, $1,000 per podium,
##   +60 hype a month of exposure, goal bonus; calls three times (post,
##   appearance, event activation); 12 months.
## The brand sets the dates (CareerSponsorAgenda). Calls appear on the
## calendar and arrive in the inbox when their week starts. Confirming a call
## gives its day's camp block to the brand; when the week runs it pays its own
## fee and costs energy, in addition to the monthly deal terms.
## □ DECLINE or letting it expire is a missed call: a strike. At the month
## close a deal with a missed call pays half; a clean month clears one strike
## and gives the exposure hype; STRIKES_TO_DROP ends the deal (hype penalty).
## When the term runs out the deal ends; one with no strikes comes back as a
## renewal offer. Conflicts: brands sharing a niche (CareerCatalog "niches")
## never sign together; a higher-tier offer replaces the lower-tier rival, at
## most MAX_DEALS deals at once.
## Deal level (operator 02/12/2026, the brand's STORE discount): every deal
## starts at LVL 1 and climbs one level after LEVEL_UP_MONTHS clean months in a
## row (no missed call), up to LVL 3; a missed call restarts the count, and a
## renewal keeps the level. CareerStore.DISCOUNTS: LVL 1 -25%, LVL 2 -50%,
## LVL 3 free gear of the brand.
## Example: CareerSponsorship.duty_text(CareerCatalog.sponsor("adidas"))
##   -> "3 CALLS / MONTH: POST · APPEARANCE · EVENT"

const TIERS: Dictionary = {
	1: {"name": "TIER 1 · LOCAL BARTER", "months": 6, "win": 0, "podium": 0, "hype_month": 0,
		"calls": ["post"]},
	2: {"name": "TIER 2 · REGIONAL BRAND", "months": 6, "win": 150, "podium": 300, "hype_month": 0,
		"calls": ["post", "event"]},
	3: {"name": "TIER 3 · GLOBAL BRAND", "months": 12, "win": 500, "podium": 1000, "hype_month": 60,
		"calls": ["post", "appearance", "event"]},
}
## What completing each commitment costs and pays (CareerState fields).
const CALLS: Dictionary = {
	"post": {"title": "Sponsored Post", "desc": "Publish a campaign post on your social channels.",
		"energy": -10, "fatigue": 3, "cash": 75, "hype": 40},
	"appearance": {"title": "Brand Appearance", "desc": "Meet fans at the brand's store and take part in a photo shoot.",
		"energy": -15, "fatigue": 6, "cash": 200, "hype": 50},
	"event": {"title": "Event Campaign", "desc": "Produce a campaign post for the brand during the week of %s.",
		"energy": -5, "fatigue": 0, "cash": 300, "hype": 60},
	"brand_campaign": {"title": "Brand Campaign", "desc": "Record a short product feature for the brand's campaign.",
		"energy": -5, "fatigue": 0, "cash": 300, "hype": 60},
}
const CALL_NAMES: Dictionary = {"post": "POST", "appearance": "APPEARANCE", "event": "EVENT"}
## Deals held at once; brands sharing a niche (CareerCatalog "niches") never
## sign together.
const MAX_DEALS: int = 4
const STRIKES_TO_DROP: int = 2
const BREACH_PAY: float = 0.5
const DROP_HYPE: int = -150
const MAX_LEVEL: int = 3
const LEVEL_UP_MONTHS: int = 3


static func tier_terms(entry: Dictionary) -> Dictionary:
	return TIERS.get(int(entry.get("tier", 1)), TIERS[1])


static func calls(entry: Dictionary) -> Array:
	## Call kinds a month. Example: calls(adidas) -> ["post", "appearance", "event"].
	return tier_terms(entry)["calls"]


static func win_bonus(entry: Dictionary) -> int:
	return int(tier_terms(entry)["win"])


static func podium_bonus(entry: Dictionary) -> int:
	return int(tier_terms(entry)["podium"])


static func term_months(entry: Dictionary) -> int:
	return int(tier_terms(entry)["months"])


static func new_deal(entry: Dictionary, monthly: int, level: int = 1) -> Dictionary:
	## The signed record kept in CareerState.sponsors[id]; answered / missed /
	## sent count this month's calls; level / clean_months drive the deal level.
	return {
		"id": entry["id"], "progress": 0, "monthly": monthly, "months_left": term_months(entry),
		"strikes": 0, "answered": 0, "missed": 0, "sent": [],
		"level": clampi(level, 1, MAX_LEVEL), "clean_months": 0, "mood": 0,
	}


static func level(state: CareerState, sponsor_id: String) -> int:
	## The deal level with a brand, 0 when not signed. Example: level(state, "kingz") -> 2.
	if not state.sponsors.has(sponsor_id):
		return 0
	return clampi(int((state.sponsors[sponsor_id] as Dictionary).get("level", 1)), 1, MAX_LEVEL)


static func level_text(signed: Dictionary) -> String:
	## "LVL 2 · 1/3 CLEAN MONTHS TO LVL 3" or "LVL 3 · MAX".
	var current: int = clampi(int(signed.get("level", 1)), 1, MAX_LEVEL)
	if current >= MAX_LEVEL:
		return "LVL %d · MAX" % current
	return LocalText.message("LVL %d · %d/%d CLEAN MONTHS TO LVL %d") % [current, int(signed.get("clean_months", 0)), LEVEL_UP_MONTHS, current + 1]


static func duty_text(entry: Dictionary) -> String:
	var kinds: PackedStringArray = []
	for kind: String in calls(entry):
		kinds.append(LocalText.message(CALL_NAMES[kind]))
	var count: int = kinds.size()
	return LocalText.message("%d CALL / MONTH: %s" if count == 1 else "%d CALLS / MONTH: %s") % [count, " · ".join(kinds)]


static func bonus_text(entry: Dictionary) -> String:
	## What the deal pays besides the monthly fee (or the Tier 1 perk).
	var terms: Dictionary = tier_terms(entry)
	if entry.has("perk"):
		return LocalText.message(str(entry["perk"]))
	var parts: PackedStringArray = [
		LocalText.message("%s / WIN") % CareerStyle.money(int(terms["win"])),
		LocalText.message("%s / PODIUM") % CareerStyle.money(int(terms["podium"])),
	]
	if int(terms["hype_month"]) > 0:
		parts.append(LocalText.message("+%d HYPE / MONTH") % int(terms["hype_month"]))
	if entry.has("goal"):
		parts.append(LocalText.message("%d %s: +1 MONTH ONCE") % [int(entry["goal_target"]), LocalText.message(str(entry["goal"]).to_upper())])
	return " · ".join(parts)


static func niches(entry: Dictionary) -> PackedStringArray:
	## Exclusive categories of a brand. Example: niches(jocko_fuel) -> ["BEVERAGE", "SUPPLEMENTS"].
	return PackedStringArray(entry.get("niches", []))


static func shares_niche(first: Dictionary, second: Dictionary) -> bool:
	for niche: String in niches(first):
		if niche in niches(second):
			return true
	return false


static func conflicts(state: CareerState, entry: Dictionary) -> PackedStringArray:
	## Signed brands that share a niche with `entry` (signing it ends them).
	## Example: Kingz signed, offer from Adidas -> ["kingz"] (both KIT).
	var out: PackedStringArray = []
	for sponsor_id: String in state.sponsors:
		if sponsor_id != str(entry["id"]) and shares_niche(CareerCatalog.sponsor(sponsor_id), entry):
			out.append(sponsor_id)
	return out


static func rivals(entry: Dictionary) -> PackedStringArray:
	## Catalog brands this one never signs alongside, by name.
	var out: PackedStringArray = []
	for other: Dictionary in CareerCatalog.SPONSORS:
		if other["id"] != entry["id"] and shares_niche(other, entry):
			out.append(str(other["name"]))
	return out


static func can_offer(state: CareerState, entry: Dictionary) -> bool:
	## Not signed yet, every conflicting deal is a lower tier (it would be
	## replaced) and the deal fits under MAX_DEALS once those are gone.
	if entry.is_empty() or state.sponsors.has(str(entry["id"])):
		return false
	if not CareerImage.accepts(state, entry):
		return false
	var clashing: PackedStringArray = conflicts(state, entry)
	for sponsor_id: String in clashing:
		if int(CareerCatalog.sponsor(sponsor_id)["tier"]) >= int(entry["tier"]):
			return false
	return state.sponsors.size() - clashing.size() < MAX_DEALS


static func sign(state: CareerState, entry: Dictionary, monthly: int, start_level: int = 1) -> PackedStringArray:
	## Signs `entry` at `start_level` (a renewal keeps the old level), ending
	## the conflicting deals; returns their ids.
	var ended: PackedStringArray = conflicts(state, entry)
	for sponsor_id: String in ended:
		state.sponsors.erase(sponsor_id)
	for commitment: Dictionary in state.sponsor_commitments.values():
		if str(commitment["sponsor"]) in ended and commitment["status"] in ["PENDING", "CONFIRMED"]:
			commitment["status"] = "CANCELED"
	var signed: Dictionary = new_deal(entry, monthly, start_level)
	signed["first_call_at"] = state.stamp() + 1
	state.sponsors[str(entry["id"])] = signed
	return ended


static func offer_rows(entry: Dictionary, monthly: int) -> Array[PackedStringArray]:
	## [caption, value] lines of a sponsor offer (CareerDecisionModal).
	var rows: Array[PackedStringArray] = [
		PackedStringArray(["TIER", LocalText.message(str(tier_terms(entry)["name"]))]),
		PackedStringArray(["PAYS", LocalText.message("BARTER") if monthly == 0 else LocalText.message("%s / MONTH") % CareerStyle.money(monthly)]),
		PackedStringArray(["BONUSES", bonus_text(entry).to_upper()]),
		PackedStringArray(["DUTIES", duty_text(entry) + " · " + _call_fees(entry)]),
		PackedStringArray(["EXCLUSIVE", LocalText.message("NO OTHER %s BRAND WHILE SIGNED") % " / ".join(Array(niches(entry)).map(LocalText.message))]),
		PackedStringArray(["TERM", LocalText.message("%d MONTHS · DECLINE OR MISS A CALL: STRIKE + HALF PAY · %d STRIKES: DROPPED") % [term_months(entry), STRIKES_TO_DROP]]),
		PackedStringArray(["TONE", LocalText.message(CareerImage.tone_text(entry))]),
	]
	return rows


static func _call_fees(entry: Dictionary) -> String:
	var fees: PackedStringArray = []
	for kind: String in calls(entry):
		fees.append("%s %s" % [LocalText.message(CALL_NAMES[kind]), CareerStyle.money(int(CALLS[kind]["cash"]))])
	return " / ".join(fees)


static func call_weeks(state: CareerState, sponsor_id: String) -> PackedInt32Array:
	## The weeks (1-4) this brand calls this month, one per call kind, drawn
	## from the brand and the date so a reload keeps them.
	var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
	var weeks: Array[int] = [1, 2, 3, 4]
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = hash("%s/%d/%d" % [sponsor_id, state.year, state.month])
	for index: int in range(weeks.size() - 1, 0, -1):
		var other: int = rng.randi_range(0, index)
		var kept: int = weeks[index]
		weeks[index] = weeks[other]
		weeks[other] = kept
	var out: PackedInt32Array = []
	for index: int in range(calls(entry).size()):
		out.append(weeks[index])
	return out


static func weekly_calls(state: CareerState) -> void:
	## Start of the week: the agenda's due commitments enter the inbox once.
	if CareerWeek.camp_done(state):
		return
	var plan: Array[Dictionary] = CareerSponsorAgenda.save_plan(state)
	for call: Dictionary in plan:
		if call["status"] == "SCHEDULED" and int(call["week"]) == state.week:
			_send_call(state, call)


static func _send_call(state: CareerState, call: Dictionary) -> void:
	var id: String = str(call["id"])
	var signed: Dictionary = state.sponsors[call["sponsor"]]
	var sent: Array = signed.get("sent", [])
	sent.append(id)
	signed["sent"] = sent
	call["status"] = "PENDING"
	CareerMedia.add_invite(state, {
		"id": id, "kind": "sponsor_call", "call": call["call"], "sponsor": call["sponsor"],
		"outlet": CareerCatalog.GENERAL_NEWS, "weeks_left": 1,
		"title": call_title(call), "desc": call_description(call),
		"a_label": "CONFIRM", "a_hype": 0, "a_post": "",
		"b_label": "DECLINE (STRIKE)", "b_hype": 0, "b_post": "",
	})


static func call_title(call: Dictionary) -> String:
	var entry: Dictionary = CareerCatalog.sponsor(str(call["sponsor"]))
	return "%s · %s" % [entry["name"], LocalText.message(str(CALLS[call["call"]]["title"]))]


static func call_description(call: Dictionary) -> String:
	var description: String = LocalText.message(str(CALLS[call["call"]]["desc"]))
	return description % call["event_name"] if call["call"] == "event" else description


static func reward_text(kind: String) -> String:
	var terms: Dictionary = CALLS[kind]
	return LocalText.message("+%s · +%d HYPE") % [CareerStyle.money(int(terms["cash"])), int(terms["hype"])]


static func cost_text(kind: String) -> String:
	var terms: Dictionary = CALLS[kind]
	var energy: String = LocalText.message("%d ENERGY") % int(terms["energy"])
	if int(terms["fatigue"]) == 0:
		return energy
	return energy + " · " + LocalText.message("+%d FATIGUE") % int(terms["fatigue"])


static func pending_energy(state: CareerState) -> int:
	## Reserve the cost of this week's commitments until the camp runs.
	var energy: int = 0
	for call: Dictionary in CareerSponsorAgenda.week_calls(state, "CONFIRMED"):
		energy -= int(CALLS[call["call"]]["energy"])
	for invite: Dictionary in state.invites:
		if invite.get("kind") == "sponsor_call" and state.sponsors.has(invite["sponsor"]):
			energy -= int(CALLS.get(invite["call"], CALLS["post"])["energy"])
	return energy


static func answer_call(state: CareerState, invite: Dictionary, accept: bool) -> void:
	## ✕ gives the block to the brand; □ is a missed call (strike). A call with
	## no date on the agenda (older saves) is done on the spot.
	var signed: Dictionary = _deal_of(state, str(invite.get("sponsor", "")))
	if signed.is_empty():
		return
	if not CareerSponsorAgenda.resolve(state, invite, "CONFIRMED" if accept else "DECLINED"):
		return
	if not accept:
		_miss(signed)
		return
	var call: Dictionary = state.sponsor_commitments.get(invite.get("id", ""), {})
	if call.is_empty():
		_apply_now(state, deliver(state, invite))
	else:
		_take_block(state, CareerSponsorAgenda.block_of(call))


static func _take_block(state: CareerState, slot: int) -> void:
	if CareerCatalog.action(state.slots[slot]).get("full_week", false):
		state.slots = CareerState.empty_slots()
	if slot != CareerWeek.locked_slot(state):
		state.slots[slot] = ""


static func deliver(state: CareerState, call: Dictionary) -> CareerWeek.Delta:
	## The work gets done: what it costs and pays, and the deal's count.
	var delta: CareerWeek.Delta = call_delta(str(call.get("call", "post")))
	var signed: Dictionary = _deal_of(state, str(call.get("sponsor", "")))
	if signed.is_empty():
		return CareerWeek.Delta.new()
	signed["answered"] = int(signed.get("answered", 0)) + 1
	var entry: Dictionary = CareerCatalog.sponsor(str(signed["id"]))
	var title: String = str(CALLS.get(call.get("call", "post"), CALLS["post"])["title"])
	state.post(CareerCatalog.GENERAL_NEWS, "%s · %s: %s delivers." % [entry["name"], title, state.athlete_label()], delta.hype)
	return delta


static func call_delta(kind: String) -> CareerWeek.Delta:
	var terms: Dictionary = CALLS.get(kind, CALLS["post"])
	var delta: CareerWeek.Delta = CareerWeek.Delta.new()
	delta.cash = int(terms["cash"])
	delta.energy = int(terms["energy"])
	delta.fatigue = int(terms["fatigue"])
	delta.hype = int(terms["hype"])
	return delta


static func _apply_now(state: CareerState, delta: CareerWeek.Delta) -> void:
	state.weekly_energy = clampi(state.weekly_energy + delta.energy, 0, CareerState.FULL_ENERGY)
	state.monthly_fatigue += delta.fatigue
	state.cash += delta.cash
	state.hype = clampi(state.hype + delta.hype, 0, 10000)


static func call_expired(state: CareerState, invite: Dictionary) -> void:
	## A call left unanswered past its deadline (CareerWeek._expire_invites).
	var signed: Dictionary = _deal_of(state, str(invite.get("sponsor", "")))
	if not signed.is_empty() and CareerSponsorAgenda.resolve(state, invite, "MISSED"):
		_miss(signed)


static func _miss(signed: Dictionary) -> void:
	signed["missed"] = int(signed.get("missed", 0)) + 1
	signed["strikes"] = int(signed.get("strikes", 0)) + 1


static func _deal_of(state: CareerState, sponsor_id: String) -> Dictionary:
	return state.sponsors.get(sponsor_id, {})


static func close_month(state: CareerState, report: CareerWeek.MonthReport) -> void:
	## Month close: half pay after a missed call, clean-month strike relief and
	## exposure hype, term countdown, drops and renewals.
	for sponsor_id: String in state.sponsors.keys():
		var signed: Dictionary = state.sponsors[sponsor_id]
		var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
		var missed: int = int(signed.get("missed", 0))
		if missed == 0:
			if CareerImage.mood(signed) > -CareerImage.MOOD_MAX:  # an unhappy brand forgives nothing
				signed["strikes"] = maxi(int(signed.get("strikes", 0)) - 1, 0)
			state.hype = clampi(state.hype + monthly_hype(entry), 0, 10000)
			_clean_month(state, entry, signed, report)
		else:
			signed["clean_months"] = 0
			_breach(report, entry, signed, missed)
		signed["months_left"] = int(signed.get("months_left", term_months(entry))) - 1
		signed["answered"] = 0
		signed["missed"] = 0
		signed["sent"] = []
		if int(signed.get("strikes", 0)) >= STRIKES_TO_DROP:
			_drop(state, sponsor_id, entry)
		elif int(signed["months_left"]) <= 0:
			_expire(state, sponsor_id, entry, signed)


static func _clean_month(state: CareerState, entry: Dictionary, signed: Dictionary, report: CareerWeek.MonthReport) -> void:
	## LEVEL_UP_MONTHS clean months in a row raise the deal one level.
	var current: int = clampi(int(signed.get("level", 1)), 1, MAX_LEVEL)
	if current >= MAX_LEVEL:
		signed["clean_months"] = 0
		return
	signed["clean_months"] = int(signed.get("clean_months", 0)) + 1
	if int(signed["clean_months"]) < LEVEL_UP_MONTHS:
		return
	signed["level"] = current + 1
	signed["clean_months"] = 0
	var line: String = "%s DEAL UP TO LVL %d" % [str(entry["name"]).to_upper(), current + 1]
	if report != null:
		report.notes.append(line)
	state.post(CareerCatalog.GENERAL_NEWS, "%s and %s step up the partnership (LVL %d)." % [entry["name"], state.athlete_label(), current + 1], 0)


static func monthly_hype(entry: Dictionary) -> int:
	## Tier 3 exposure plus a Tier 1 hype perk (Corner Barbershop).
	return int(tier_terms(entry)["hype_month"]) + int(entry.get("perk_hype", 0))


static func _breach(report: CareerWeek.MonthReport, entry: Dictionary, signed: Dictionary, missed: int) -> void:
	var line: String = str(entry["name"]).to_upper()
	if report.income.has(line):
		var paid: int = roundi(int(report.income[line]) * BREACH_PAY)
		report.income.erase(line)
		report.income["%s (BREACH -50%%)" % line] = paid
	report.notes.append("%s: %d MISSED CALL%s · STRIKE %d/%d" % [line, missed, "" if missed == 1 else "S", int(signed["strikes"]), STRIKES_TO_DROP])


static func _drop(state: CareerState, sponsor_id: String, entry: Dictionary) -> void:
	state.sponsors.erase(sponsor_id)
	state.hype = clampi(state.hype + DROP_HYPE, 0, 10000)
	state.post(CareerCatalog.GENERAL_NEWS, "%s drops %s after missed sponsor calls." % [entry["name"], state.athlete_label()], DROP_HYPE)


static func _expire(state: CareerState, sponsor_id: String, entry: Dictionary, signed: Dictionary) -> void:
	state.sponsors.erase(sponsor_id)
	if int(signed.get("strikes", 0)) > 0:
		state.post(CareerCatalog.GENERAL_NEWS, "%s and %s part ways at the end of the deal." % [entry["name"], state.athlete_label()], 0)
		return
	var renewal: Dictionary = CareerMedia.sponsor_offer(state, str(entry["id"]))
	if renewal.is_empty():
		return
	renewal["id"] = "renewal_%s_%d" % [entry["id"], state.stamp()]
	renewal["level"] = clampi(int(signed.get("level", 1)), 1, MAX_LEVEL)
	renewal["title"] = "Renewal Offer · %s" % entry["name"]
	CareerMedia.add_invite(state, renewal)
