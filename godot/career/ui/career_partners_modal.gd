class_name CareerPartnersModal
extends CareerModal
## OFFICE > SPONSORS & PARTNERSHIPS: only the athlete's own deals (operator
## 01/12/2026: "mostre somente os sponsors que o usuário tem"), each with its
## tier, pay and bonuses, this month's calls answered / missed (the brand calls
## in random weeks, inbox), months left, strikes and the niche it holds
## exclusive with the rival brands it rules out (CareerSponsorship.conflicts).
## Offers still arrive in the Office inbox.
## Example: hub.open_modal(CareerPartnersModal.create(hub))

const WIDTH: float = 1400.0
const TIER_COLORS: Dictionary = {2: Color("#b8c4d6"), 3: Color("#f2c94c")}


static func create(owner_hub: CareerHub) -> CareerPartnersModal:
	var modal: CareerPartnersModal = CareerPartnersModal.new()
	modal.setup(owner_hub, "SPONSORS & PARTNERSHIPS", WIDTH, CareerFifa.RED)
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	var count: String = LocalText.message("YOUR DEALS   ·   %d / %d") % [state.sponsors.size(), CareerSponsorship.MAX_DEALS]
	body.add_child(CareerFifa.title(count, 22, UiTokens.INK_2, 700))
	if state.sponsors.is_empty():
		body.add_child(CareerFifa.title("NO SPONSORS YET", 26, CareerFifa.MUTED_LIGHT))
	for sponsor_id: String in sorted_deals(state):
		body.add_child(_deal_row(state.sponsors[sponsor_id], CareerCatalog.sponsor(sponsor_id)))
	_next_brand(state)
	body.add_child(CareerFifa.title(_royalties_text(state), 20, UiTokens.INK))
	body.add_child(CareerFifa.pad_prompt(["○ BACK"], 17))


func _next_brand(state: CareerState) -> void:
	## What is still missing for the next kind of brand to write (CareerSponsorMerit).
	var tier: int = CareerSponsorMerit.next_tier(state)
	if tier > 0:
		var kind: String = LocalText.message(str(CareerSponsorship.TIERS[tier]["name"]))
		body.add_child(CareerFifa.title(LocalText.message("TO ATTRACT A %s") % kind, 20, TIER_COLORS[tier]))
		body.add_child(CareerFifa.body(CareerSponsorMerit.progress_text(state, tier), 18, CareerFifa.MUTED_LIGHT))
	body.add_child(CareerFifa.body("Offers arrive in the Office inbox, at most one every three months.", 18, CareerFifa.MUTED_LIGHT))


static func sorted_deals(state: CareerState) -> PackedStringArray:
	## Signed brand ids, highest tier first.
	var ids: Array = state.sponsors.keys()
	ids.sort_custom(func(a: String, b: String) -> bool:
		return int(CareerCatalog.sponsor(a)["tier"]) > int(CareerCatalog.sponsor(b)["tier"]))
	return PackedStringArray(ids)


func _deal_row(signed: Dictionary, entry: Dictionary) -> Control:
	var row: HBoxContainer = CareerFifa.row(18)
	row.add_child(CareerStyle.sponsor_mark(entry["id"], Vector2(120, 56)))
	var terms: VBoxContainer = CareerFifa.column(2)
	row.add_child(terms)
	var head: HBoxContainer = CareerFifa.row(14)
	terms.add_child(head)
	head.add_child(CareerFifa.title(str(entry["name"]), 24, UiTokens.INK))
	var tier: int = int(entry["tier"])
	head.add_child(CareerFifa.title(str(CareerSponsorship.TIERS[tier]["name"]), 20, TIER_COLORS[tier]))
	terms.add_child(CareerFifa.body(deal_terms(entry, signed), 18, CareerFifa.MUTED_LIGHT))
	terms.add_child(duty_line(entry, signed))
	terms.add_child(CareerFifa.body(LocalText.message("DEAL %s   ·   STORE: %s") % [CareerSponsorship.level_text(signed), store_perk(signed)], 17, CareerFifa.NEON, 700))
	var tone: String = LocalText.message(CareerImage.tone_text(entry))
	if CareerImage.mood(signed) != 0:
		tone = LocalText.message("%s   ·   BRAND IS %s") % [tone, CareerImage.mood_text(signed)]
	terms.add_child(CareerFifa.body(tone, 16, CareerFifa.MUTED_LIGHT))
	terms.add_child(CareerFifa.body(exclusive_text(entry), 16, CareerFifa.MUTED_LIGHT))
	return row


static func deal_terms(entry: Dictionary, signed: Dictionary) -> String:
	## "PAYS $700 / MONTH · $150 / WIN · ... GOAL 1/2".
	var monthly: String = CareerStyle.money(roundi(int(signed.get("monthly", entry["monthly"])) * CareerImage.pay_factor(signed)))
	var goal: String = LocalText.message("   GOAL %d/%d") % [int(signed.get("progress", 0)), int(entry["goal_target"])]
	return LocalText.message("PAYS %s / MONTH · %s%s") % [monthly, CareerSponsorship.bonus_text(entry), goal]


static func duty_line(entry: Dictionary, signed: Dictionary) -> Label:
	## This month's calls (answered green, missed amber); strikes in red.
	var missed: int = int(signed.get("missed", 0))
	var months: int = int(signed.get("months_left", CareerSponsorship.term_months(entry)))
	var text: String = LocalText.message("CALLS THIS MONTH   %d ANSWERED · %d MISSED   ·   TIME LEFT: %s") % [
		int(signed.get("answered", 0)), missed, LocalText.months(months)]
	var strikes: int = int(signed.get("strikes", 0))
	var color: Color = CareerStyle.AMBER if missed > 0 else CareerStyle.GREEN
	if strikes > 0:
		text += LocalText.message("   ·   ⚠ STRIKE %d/%d: MISS AGAIN AND THE DEAL ENDS") % [strikes, CareerSponsorship.STRIKES_TO_DROP]
		color = CareerStyle.ALERT
	return CareerFifa.body(text, 18, color, 700)


static func store_perk(signed: Dictionary) -> String:
	## What the deal level takes off the brand's STORE gear. Example: "-50% ON THE BRAND'S GEAR".
	var off: int = roundi(float(CareerStore.DISCOUNTS.get(clampi(int(signed.get("level", 1)), 1, CareerSponsorship.MAX_LEVEL), 0.0)) * 100.0)
	return "FREE BRAND GEAR" if off >= 100 else LocalText.message("-%d%% ON THE BRAND'S GEAR") % off


static func exclusive_text(entry: Dictionary) -> String:
	## "EXCLUSIVE KIT: NO KINGZ, TATAMI FIGHTWEAR, ..." (the rival brands, by niche).
	var rivals: PackedStringArray = CareerSponsorship.rivals(entry)
	var niche: String = " / ".join(CareerSponsorship.niches(entry))
	if rivals.is_empty():
		return LocalText.label("EXCLUSIVE %s: NO RIVAL BRAND IN THE GAME") % LocalText.message(niche)
	return LocalText.label("EXCLUSIVE %s: NO %s") % [LocalText.message(niche), ", ".join(rivals)]


static func _royalties_text(state: CareerState) -> String:
	var royalties: int = 0
	for course: Dictionary in state.instructionals_owned:
		royalties += int(course["monthly"])
	return LocalText.message("BJJ FANATICS   ·   %d COURSES   ·   %s / MONTH") % [state.instructionals_owned.size(), CareerStyle.money(royalties)]
