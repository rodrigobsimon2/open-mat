class_name CareerPartnersModal
extends CareerModal
## The signed terms and their actual effects on the athlete's career.


static func create(owner_hub: CareerHub) -> CareerPartnersModal:
	var modal: CareerPartnersModal = CareerPartnersModal.new()
	modal.setup(
		owner_hub, "SPONSORS & PARTNERSHIPS", 1120.0, CareerFifa.RED, "sponsor-handshake.jpg"
	)
	return modal


func build() -> void:
	var state: CareerState = hub.session.state
	for slot: String in ["LOCAL", "GEAR", "SUPPLEMENT"]:
		var row: HBoxContainer = CareerFifa.row(18)
		body.add_child(row)
		var signed: Dictionary = state.sponsors.get(slot, {})
		if signed.is_empty():
			row.add_child(CareerFifa.title(slot + "   ·   OPEN", 26, CareerFifa.MUTED_LIGHT))
			continue
		var entry: Dictionary = CareerCatalog.sponsor(signed["id"])
		row.add_child(CareerStyle.sponsor_mark(entry["id"], Vector2(88, 52)))
		var terms: VBoxContainer = CareerFifa.column(4)
		row.add_child(terms)
		terms.add_child(CareerFifa.title("%s   ·   %s" % [slot, entry["name"]], 26, Color.WHITE))
		terms.add_child(CareerFifa.body(deal_terms(entry, signed), 19, CareerFifa.MUTED_LIGHT))
	var royalties: int = 0
	for course: Dictionary in state.instructionals_owned:
		royalties += int(course["monthly"])
	body.add_child(
		CareerFifa.title(
			(
				"BJJ FANATICS   ·   %d COURSES   ·   %s / MONTH"
				% [state.instructionals_owned.size(), CareerStyle.money(royalties)]
			),
			24,
			Color.WHITE
		)
	)
	body.add_child(
		CareerFifa.body("Review incoming deals in the Office inbox.", 19, CareerFifa.MUTED_LIGHT)
	)
	body.add_child(CareerFifa.pad_prompt(["○ BACK"], 17))


static func deal_terms(entry: Dictionary, signed: Dictionary) -> String:
	if entry.has("perk"):
		return entry["perk"]
	var monthly: String = CareerStyle.money(int(signed.get("monthly", entry["monthly"])))
	var win: int = CareerResults.sponsor_win_bonus(entry)
	return (
		"%s / month   ·   $%d / win   ·   %s %d/%d (+%s once)"
		% [
			monthly,
			win,
			str(entry["goal"]).to_upper(),
			signed.get("progress", 0),
			entry["goal_target"],
			monthly
		]
	)
