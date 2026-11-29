class_name CareerBusinessTab
extends CareerTab
## BUSINESS (spec "composicao" §3.4): left 45% the organization contract
## (FREE AGENT / UFC BJJ / ONE, fights left, purses, allowed vs blocked
## organizations) and NEW CONTRACT OFFER cards to sign; right 55% the three
## sponsor slots (GEAR, SUPPLEMENT, LOCAL / MEDIA: logo, tier, monthly value,
## goal progress) and the BJJ Fanatics instructionals with their royalties.
## Example: hub.tabs[3].offer_buttons[0].pressed.emit()

const SLOTS: PackedStringArray = ["GEAR", "SUPPLEMENT", "LOCAL"]
const ALL_ORGS: PackedStringArray = ["IBJJF", "UFC BJJ", "ADCC", "ONE"]

var offer_buttons: Array[Button] = []
var _left: VBoxContainer
var _right: VBoxContainer


func build() -> void:
	var left_width: float = (size.x - 16.0) * 0.45
	var left: PanelContainer = CareerStyle.panel(Vector2(left_width, size.y))
	left.size = Vector2(left_width, size.y)
	add_child(left)
	_left = CareerStyle.vbox(12)
	left.add_child(_left)
	var right: PanelContainer = CareerStyle.panel(Vector2(size.x - left_width - 16.0, size.y))
	right.position = Vector2(left_width + 16.0, 0.0)
	right.size = Vector2(size.x - left_width - 16.0, size.y)
	add_child(right)
	_right = CareerStyle.vbox(12)
	right.add_child(_right)


func prompts() -> String:
	return "✕ SIGN / VIEW    ○ BACK    △ ADVANCE WEEK"


func refresh() -> void:
	for holder: VBoxContainer in [_left, _right]:
		for child: Node in holder.get_children():
			holder.remove_child(child)
			child.queue_free()
	_build_contract()
	_build_sponsors()
	_build_instructionals()


func _build_contract() -> void:
	var state: CareerState = hub.session.state
	var width: float = (size.x - 16.0) * 0.45 - 36.0
	_left.add_child(CareerStyle.header("ACTIVE ORGANIZATION CONTRACT", CareerStyle.FOCUS, width))
	if state.is_free_agent():
		_left.add_child(CareerStyle.label("FREE AGENT", 40, CareerStyle.TEXT, true))
		_left.add_child(CareerStyle.wrap("Eligible for IBJJF Opens & Grand Slams, ADCC Trials / Worlds and UFC BJJ Opens. Self-funded entry & travel.", 18, CareerStyle.MUTED, width))
	else:
		var contract: Dictionary = state.active_contract
		var row: HBoxContainer = CareerStyle.hbox(16)
		row.add_child(CareerStyle.org_mark(str(contract["org"]), Vector2(160.0, 70.0)))
		row.add_child(CareerStyle.label("%d FIGHTS LEFT" % int(contract["fights_left"]), 30, CareerStyle.TEXT, true))
		_left.add_child(row)
		_left.add_child(CareerStyle.label("SHOW %s / WIN %s%s" % [CareerStyle.money(int(contract["show"])), CareerStyle.money(int(contract["win"])), "" if int(contract["sub_bonus"]) == 0 else " + %s SUB" % CareerStyle.money(int(contract["sub_bonus"]))], 20, CareerStyle.GREEN, true))
	_left.add_child(_org_row(state))
	_build_offers(width)
	_build_forecast(state, width)


func _build_forecast(state: CareerState, width: float) -> void:
	## What the month closing will do to the cash, line by line.
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_left.add_child(CareerStyle.header("MONTH CLOSING FORECAST · WEEK 4", CareerStyle.GREEN, width))
	for line: String in report.income:
		_left.add_child(_money_row(line, int(report.income[line]), CareerStyle.GREEN))
	for line: String in report.expenses:
		_left.add_child(_money_row(line, -int(report.expenses[line]), CareerStyle.ALERT))
	var net: int = CareerWeek.forecast_net(report)
	var total: HBoxContainer = _money_row("NET PER MONTH", net, CareerStyle.GREEN if net >= 0 else CareerStyle.ALERT)
	(total.get_child(1) as Label).add_theme_font_size_override("font_size", 30)
	_left.add_child(total)
	var after: int = state.cash + net
	_left.add_child(CareerStyle.label("CASH AFTER CLOSING: %s%s" % [CareerStyle.money(after), "  ·  DEBT BLOCKS ENTRIES" if after < 0 else ""], 17, CareerStyle.MUTED if after >= 0 else CareerStyle.ALERT, true))


func _money_row(caption: String, amount: int, color: Color) -> HBoxContainer:
	var row: HBoxContainer = CareerStyle.hbox(8)
	var left: Label = CareerStyle.label(caption, 17, CareerStyle.MUTED, true)
	left.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(left)
	row.add_child(CareerStyle.label(("+" if amount > 0 else "") + CareerStyle.money(amount), 22, color, true))
	return row


func _org_row(state: CareerState) -> Control:
	var row: HBoxContainer = CareerStyle.hbox(14)
	var blocked: PackedStringArray = CareerMedia.blocked_orgs(state)
	for org: String in ALL_ORGS:
		var cell: VBoxContainer = CareerStyle.vbox(2)
		var mark: Control = CareerStyle.org_mark(org, Vector2(110.0, 48.0))
		mark.modulate = Color(1, 1, 1, 0.35) if org in blocked else Color.WHITE
		cell.add_child(mark)
		cell.add_child(BroadcastStyle.label("🔒 BLOCKED" if org in blocked else "✓ ALLOWED", 14, CareerStyle.ALERT if org in blocked else CareerStyle.GREEN, true))
		row.add_child(cell)
	return row


func _build_offers(width: float) -> void:
	offer_buttons.clear()
	var offers: Array[Dictionary] = CareerMedia.contract_offers(hub.session.state, hub.session.career_wins())
	_left.add_child(CareerStyle.label("CONTRACT OFFERS · EXCLUSIVITY APPLIES", 18, CareerStyle.TEXT, true))
	if offers.is_empty():
		_left.add_child(CareerStyle.wrap("Offers arrive at %d+ hype with %d+ pro wins." % [CareerMedia.CONTRACT_HYPE, CareerMedia.CONTRACT_WINS], 17, CareerStyle.MUTED, width))
	for offer: Dictionary in offers:
		var button: Button = CareerStyle.card_button(Vector2(width, 128.0))
		var stack: VBoxContainer = CareerStyle.vbox(4)
		stack.position = Vector2(16.0, 10.0)
		stack.size = Vector2(width - 32.0, 108.0)
		button.add_child(stack)
		var ufc: bool = str(offer["org"]) == "UFC BJJ"
		stack.add_child(CareerStyle.label("NEW CONTRACT OFFER · %s  ·  %s / %s%s" % [offer["org"], CareerStyle.money(int(offer["show"])), CareerStyle.money(int(offer["win"])), "" if ufc else " + $50K SUB"], 20, CareerStyle.TEXT, true))
		stack.add_child(CareerStyle.label("%d FIGHTS · %d MONTHS · %s" % [int(offer["fights_left"]), int(offer["months"]), "UFC FIGHT PASS" if ufc else "HYDRATION & YELLOW CARD"], 16, CareerStyle.MUTED, true))
		stack.add_child(CareerStyle.label("🔒 BLOCKS ADCC & ONE CHAMPIONSHIP" if ufc else "✓ ALLOWS ADCC & IBJJF · 🔒 BLOCKS UFC BJJ", 16, CareerStyle.AMBER, true))
		stack.add_child(CareerStyle.label("(✕) SIGN %s" % ("UFC BJJ EXCLUSIVE" if ufc else "ONE CHAMPIONSHIP"), 17, CareerStyle.FOCUS, true))
		CareerStyle.ignore_mouse(button)
		button.pressed.connect(_sign.bind(offer))
		_left.add_child(button)
		offer_buttons.append(button)


func _sign(offer: Dictionary) -> void:
	CareerMedia.sign_contract(hub.session.state, offer)
	hub.session.save()
	hub.toast("SIGNED · %s" % offer["org"])
	hub.refresh_all()
	focus_default()


func _build_sponsors() -> void:
	var state: CareerState = hub.session.state
	var width: float = (size.x - 16.0) * 0.55 - 36.0
	var monthly: int = 0
	for slot: String in state.sponsors:
		monthly += int(CareerCatalog.sponsor(str(state.sponsors[slot]["id"])).get("monthly", 0))
	_right.add_child(CareerStyle.header("ACTIVE SPONSORS (%d/3 SLOTS) · +%s/MO" % [state.sponsors.size(), CareerStyle.money(monthly)], CareerStyle.GREEN, width))
	var row: HBoxContainer = CareerStyle.hbox(12)
	for slot: String in SLOTS:
		row.add_child(_sponsor_card(state, slot, (width - 24.0) / 3.0))
	_right.add_child(row)


func _sponsor_card(state: CareerState, slot: String, width: float) -> Control:
	var card: Button = CareerStyle.card_button(Vector2(width, 230.0))
	var stack: VBoxContainer = CareerStyle.vbox(6)
	stack.position = Vector2(14.0, 12.0)
	stack.size = Vector2(width - 28.0, 206.0)
	card.add_child(stack)
	if not state.sponsors.has(slot):
		stack.add_child(CareerStyle.label("%s" % ("LOCAL / MEDIA" if slot == "LOCAL" else slot), 16, CareerStyle.MUTED, true))
		stack.add_child(CareerStyle.label("EMPTY SLOT", 26, CareerStyle.DIM, true))
		stack.add_child(CareerStyle.wrap("Offers arrive in the MATFEED inbox as your hype grows.", 15, CareerStyle.MUTED, width - 28.0))
	else:
		var entry: Dictionary = CareerCatalog.sponsor(str(state.sponsors[slot]["id"]))
		stack.add_child(CareerStyle.label("%s · T%d" % [slot, int(entry["tier"])], 16, CareerStyle.MUTED, true))
		var path: String = CareerCatalog.sponsor_logo(str(entry["id"]))
		stack.add_child(CareerStyle.logo(path, Vector2(width - 28.0, 74.0)) if not path.is_empty() else CareerBadge.crest("sponsor_" + str(entry["id"]), str(entry.get("abbr", "?")), entry.get("color", CareerStyle.GREEN), 74.0))
		stack.add_child(CareerStyle.label(str(entry["name"]).to_upper(), 20, CareerStyle.TEXT, true))
		var value: String = str(entry.get("perk", "")) if int(entry["monthly"]) == 0 else "%s / mo" % CareerStyle.money(int(entry["monthly"]))
		stack.add_child(CareerStyle.label(value, 18, CareerStyle.GREEN, true))
		if entry.has("goal"):
			stack.add_child(CareerStyle.label("GOAL: %s %d/%d" % [str(entry["goal"]).to_upper(), int(state.sponsors[slot].get("progress", 0)), int(entry["goal_target"])], 15, CareerStyle.AMBER, true))
		else:
			stack.add_child(CareerStyle.label("BARTER DEAL", 15, CareerStyle.MUTED, true))
	CareerStyle.ignore_mouse(card)
	return card


func _build_instructionals() -> void:
	var state: CareerState = hub.session.state
	var width: float = (size.x - 16.0) * 0.55 - 36.0
	var total: int = 0
	for course: Dictionary in state.instructionals_owned:
		total += int(course["monthly"])
	_right.add_child(CareerStyle.header("PASSIVE INCOME — INSTRUCTIONALS · +%s / MO" % CareerStyle.money(total), CareerStyle.BLUE, width))
	if state.instructionals_owned.is_empty():
		_right.add_child(CareerStyle.wrap("Record a BJJ Fanatics instructional (MEDIA block, 3 blocks, hype 1,500+ or a Grand Slam / ADCC podium) for $300–$1,500 a month.", 17, CareerStyle.MUTED, width))
	for course: Dictionary in state.instructionals_owned:
		var row: HBoxContainer = CareerStyle.hbox(14)
		row.add_child(CareerStyle.logo(CareerCatalog.MEDIA_DIR + "bjj_fanatics.png", Vector2(170.0, 34.0)))
		var title: Label = CareerStyle.label(str(course["title"]).to_upper(), 19, CareerStyle.TEXT, true)
		title.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		row.add_child(title)
		row.add_child(CareerStyle.label("+%s/mo" % CareerStyle.money(int(course["monthly"])), 19, CareerStyle.GREEN, true))
		_right.add_child(row)
