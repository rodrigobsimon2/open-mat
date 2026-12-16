class_name CareerPartnersModal
extends CareerModal
## OFFICE > SPONSORS & PARTNERSHIPS: four slots (operator 16/12/2026). On top the
## exclusivity contract (FloGrappling or UFC BJJ, one at a time) with the events it
## closes; under it one brand per category (NUTRITION, FIGHTWEAR, SPORTSWEAR), each
## with its pay, level, mood and the quest that moves them. A sponsor asks for
## nothing in the camp: the quests are fight results. Offers arrive as messages.
## Example: hub.open_modal(CareerPartnersModal.create(hub))

const WIDTH: float = 1400.0
const MARK: Vector2 = Vector2(120.0, 56.0)
const TIER_COLORS: Dictionary = {2: Color("#b8c4d6"), 3: Color("#f2c94c")}


static func create(owner_hub: CareerHub) -> CareerPartnersModal:
	var modal: CareerPartnersModal = CareerPartnersModal.new()
	modal.setup(owner_hub, "SPONSORS & PARTNERSHIPS", WIDTH, CareerFifa.RED)
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	body.add_child(_exclusivity_row(state))
	for category: String in CareerCatalog.SPONSOR_CATEGORIES:
		var sponsor_id: String = CareerSponsorship.signed_in(state, category)
		body.add_child(_open_row(category) if sponsor_id.is_empty() else _deal_row(state, category, sponsor_id))
	_next_brand(state)
	body.add_child(CareerFifa.title(_royalties_text(state), 20, UiTokens.INK))
	body.add_child(CareerFifa.pad_prompt(["○ BACK"], 17))


func _slot(heading: String, mark: Control) -> VBoxContainer:
	## One slot: the mark on the left, the heading and its lines on the right.
	var row: HBoxContainer = CareerFifa.row(18)
	row.set_meta("slot", heading)
	mark.custom_minimum_size = MARK
	row.add_child(mark)
	var lines: VBoxContainer = CareerFifa.column(2)
	lines.add_child(CareerFifa.title(heading, 20, CareerFifa.MUTED_LIGHT, 700))
	row.add_child(lines)
	return lines


func _exclusivity_row(state: CareerState) -> Control:
	var org: String = str(state.active_contract.get("org", ""))
	var mark: Control = Control.new() if org.is_empty() else CareerStyle.sender_mark(CareerMedia.contract_sender(org), MARK)
	var lines: VBoxContainer = _slot("EXCLUSIVITY", mark)
	lines.add_child(CareerFifa.title(org if not org.is_empty() else "FREE AGENT", 24, UiTokens.INK))
	lines.add_child(CareerFifa.body(exclusivity_text(state), 18, CareerFifa.MUTED_LIGHT))
	return lines.get_parent()


static func exclusivity_text(state: CareerState) -> String:
	## What the contract pays and closes, or what the free agent may fight.
	var deal: Dictionary = state.active_contract
	if deal.is_empty():
		return LocalText.message("Every event is open to you. FloGrappling and the UFC BJJ write when your record earns it.")
	var closed: String = ", ".join(CareerMedia.blocked_orgs(state))
	if deal.has("monthly"):
		return LocalText.message("PAYS %s / MONTH · %s / WIN · %s / PODIUM · %s LEFT · CLOSED: %s") % [
			CareerStyle.money(int(deal["monthly"])), CareerStyle.money(int(deal["win"])), CareerStyle.money(int(deal["podium"])),
			LocalText.months(int(deal["months_left"])), closed,
		]
	return LocalText.message("%d FIGHTS LEFT · %s TO SHOW · %s TO WIN · CLOSED: %s") % [
		int(deal.get("fights_left", 0)), CareerStyle.money(int(deal.get("show", 0))), CareerStyle.money(int(deal.get("win", 0))), closed,
	]


func _open_row(category: String) -> Control:
	var lines: VBoxContainer = _slot(category, Control.new())
	lines.add_child(CareerFifa.title("OPEN", 24, CareerFifa.MUTED_LIGHT))
	lines.add_child(CareerFifa.body(", ".join(brands_of(category)), 18, CareerFifa.MUTED_LIGHT))
	return lines.get_parent()


static func brands_of(category: String) -> PackedStringArray:
	## The brands that can hold a category. Example: brands_of("SPORTSWEAR") -> ["Adidas", "Reebok", "Oakley"]
	var names: PackedStringArray = []
	for entry: Dictionary in CareerCatalog.SPONSORS:
		if CareerSponsorship.category(entry) == category:
			names.append(str(entry["name"]))
	return names


func _deal_row(state: CareerState, category: String, sponsor_id: String) -> Control:
	var signed: Dictionary = state.sponsors[sponsor_id]
	var entry: Dictionary = CareerCatalog.sponsor(sponsor_id)
	var lines: VBoxContainer = _slot(category, CareerStyle.sponsor_mark(sponsor_id, MARK))
	var head: HBoxContainer = CareerFifa.row(14)
	lines.add_child(head)
	head.add_child(CareerFifa.title(str(entry["name"]), 24, UiTokens.INK))
	var tier: int = int(entry["tier"])
	head.add_child(CareerFifa.title(str(CareerSponsorship.TIERS[tier]["name"]), 20, TIER_COLORS[tier]))
	lines.add_child(CareerFifa.body(deal_terms(entry, signed), 18, CareerFifa.MUTED_LIGHT))
	lines.add_child(CareerFifa.body(standing_text(signed), 17, UiTokens.INK, 700))
	lines.add_child(CareerFifa.body(LocalText.message("QUEST: %s") % CareerSponsorship.quest_text(state, signed), 17, UiTokens.INK, 700))
	lines.add_child(CareerFifa.body(LocalText.message(CareerImage.tone_text(entry)), 16, CareerFifa.MUTED_LIGHT))
	return lines.get_parent()


static func deal_terms(entry: Dictionary, signed: Dictionary) -> String:
	## "PAYS $700 / MONTH · $150 / WIN · $400 / PODIUM · 9 MONTHS LEFT"
	var monthly: String = CareerStyle.money(roundi(int(signed.get("monthly", entry["monthly"])) * CareerImage.pay_factor(signed)))
	var months: int = int(signed.get("months_left", CareerSponsorship.term_months(entry)))
	return LocalText.message("PAYS %s / MONTH · %s · %s LEFT") % [monthly, CareerSponsorship.bonus_text(entry), LocalText.months(months)]


static func standing_text(signed: Dictionary) -> String:
	## "LVL 2 · BRAND IS HAPPY (+10% PAY) · STORE: -50% ON THE BRAND'S GEAR"
	return LocalText.message("%s · BRAND IS %s · STORE: %s") % [CareerSponsorship.level_text(signed), CareerImage.mood_text(signed), store_perk(signed)]


static func store_perk(signed: Dictionary) -> String:
	## What the deal level takes off the brand's STORE gear. Example: "-50% ON THE BRAND'S GEAR".
	var off: int = roundi(float(CareerStore.DISCOUNTS.get(clampi(int(signed.get("level", 1)), 1, CareerSponsorship.MAX_LEVEL), 0.0)) * 100.0)
	return LocalText.message("FREE BRAND GEAR") if off >= 100 else LocalText.message("-%d%% ON THE BRAND'S GEAR") % off


func _next_brand(state: CareerState) -> void:
	## What is still missing for the next kind of brand to write (CareerSponsorMerit).
	var tier: int = CareerSponsorMerit.next_tier(state)
	if tier > 0:
		var kind: String = LocalText.message(str(CareerSponsorship.TIERS[tier]["name"]))
		body.add_child(CareerFifa.title(LocalText.message("TO ATTRACT A %s") % kind, 20, TIER_COLORS[tier]))
		body.add_child(CareerFifa.body(CareerSponsorMerit.progress_text(state, tier), 18, CareerFifa.MUTED_LIGHT))
	var rules: Label = CareerFifa.body("Offers arrive as messages, at most one every three months. A quest met lifts the brand's mood, then the deal's level; one missed lowers it, and an unhappy brand that is let down again leaves.", 18, CareerFifa.MUTED_LIGHT)
	rules.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	rules.custom_minimum_size.x = WIDTH - 96.0
	body.add_child(rules)


static func _royalties_text(state: CareerState) -> String:
	var royalties: int = 0
	for course: Dictionary in state.instructionals_owned:
		royalties += int(course["monthly"])
	return LocalText.message("BJJ FANATICS   ·   %d COURSES   ·   %s / MONTH") % [state.instructionals_owned.size(), CareerStyle.money(royalties)]
