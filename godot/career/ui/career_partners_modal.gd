class_name CareerPartnersModal
extends CareerModal
## OFFICE > ENDORSEMENTS & DEALS (operator 16/12/2026: "uma tela dizendo o que cada
## endorsement precisa e em que tier o atleta está", "separado qual o tipo do endorsement
## por brand", "dentro de cada um as quests o nível da confiança da marca"; Hallmark mock
## approved the same day). On top the athlete's tier and what the next kind of brand
## wants to see. Under it four types (L1/R1): EXCLUSIVITY and the three brand
## categories. The list holds the brands of the type; the panel says, for the one under
## the cursor, what it asks and pays, or, once signed, the quest, the trust and the
## deal's level. The athlete signs here (operator 19/12/2026: "deixar selecionável qual
## patrocínio podemos escolher, baseado nos critérios de aceite de cada marca, igual no
## NBA2K"): ✕ on a brand or contract whose marks are all met, and ✕ again to confirm. The
## representatives only write about quests, levels, renewals and the end of a deal.
## Example: hub.open_modal(CareerPartnersModal.create(hub))

const WIDTH: float = 1720.0
const LIST_WIDTH: float = 620.0
const DETAIL_WIDTH: float = WIDTH - 44.0 - LIST_WIDTH - 18.0
const WORK_HEIGHT: float = 548.0
const ROW_HEIGHT: float = 78.0
const MARK: Vector2 = Vector2(104.0, 48.0)
const EXCLUSIVITY: String = "EXCLUSIVITY"
const CONTRACTS: PackedStringArray = ["FLOGRAPPLING", "UFC BJJ"]
## The brand's mood (CareerImage.mood, -2..2) as the five steps of its trust.
const TRUST: PackedStringArray = ["AT RISK", "UNHAPPY", "NEUTRAL", "HAPPY", "ALL IN"]

var type_index: int = 0
## The brands (or contracts) of the type shown, in list order, and their buttons.
var ids: PackedStringArray = []
var rows: Array[Button] = []
var shown: String = ""
## The brand that took the first ✕ and waits for the second ("" = none).
var armed: String = ""
var _types: HBoxContainer
var _list: VBoxContainer
var _detail: VBoxContainer


static func create(owner_hub: CareerHub) -> CareerPartnersModal:
	var modal: CareerPartnersModal = CareerPartnersModal.new()
	modal.setup(owner_hub, "ENDORSEMENTS & DEALS", WIDTH, CareerFifa.RED)
	return modal


static func types() -> PackedStringArray:
	## types() -> ["EXCLUSIVITY", "NUTRITION", "FIGHTWEAR", "SPORTSWEAR"]
	return PackedStringArray([EXCLUSIVITY]) + PackedStringArray(CareerCatalog.SPONSOR_CATEGORIES)


func build() -> void:
	var state: CareerState = hub.session.state
	body.add_child(_tier_strip(state))
	_types = CareerFifa.row(10)
	body.add_child(_types)
	var work: HBoxContainer = CareerFifa.row(18)
	body.add_child(work)
	_list = CareerFifa.column(8)
	_list.custom_minimum_size = Vector2(LIST_WIDTH, WORK_HEIGHT)
	work.add_child(_list)
	var panel_box: PanelContainer = CareerFifa.box(Vector2(DETAIL_WIDTH, WORK_HEIGHT))
	_detail = CareerFifa.column(10)
	panel_box.add_child(_detail)
	work.add_child(panel_box)
	body.add_child(CareerFifa.body(_royalties_text(state), 17, CareerFifa.MUTED_LIGHT))
	body.add_child(CareerFifa.pad_prompt(["✕ SIGN", "L1 R1 TYPE OF DEAL", "○ BACK"], 17))
	show_type(_first_type(state))


func _first_type(state: CareerState) -> int:
	## Opens on the first type that holds a deal; none signed, on the brands.
	if not state.active_contract.is_empty():
		return 0
	for index: int in range(1, types().size()):
		if not CareerSponsorship.signed_in(state, types()[index]).is_empty():
			return index
	return 1


func focus_default() -> void:
	if not rows.is_empty():
		rows[0].grab_focus()


func _unhandled_input(event: InputEvent) -> void:
	var step: int = int(event.is_action_pressed(CareerHub.TAB_NEXT)) - int(event.is_action_pressed(CareerHub.TAB_PREV))
	if step == 0 or focus_behavior_recursive == Control.FOCUS_BEHAVIOR_DISABLED:
		return
	get_viewport().set_input_as_handled()
	show_type(posmod(type_index + step, types().size()))
	UiAudio.cue(UiAudio.Cue.SWITCH)
	focus_default()


# --- the athlete's tier ---


func _tier_strip(state: CareerState) -> Control:
	var strip: HBoxContainer = CareerFifa.row(40)
	var own: VBoxContainer = CareerFifa.column(6)
	own.add_child(_cap("YOUR TIER"))
	var tier: int = CareerSponsorMerit.tier(state)
	own.add_child(steps(["PROSPECT", CareerSponsorMerit.tier_name(2), CareerSponsorMerit.tier_name(3)], tier - 1))
	strip.add_child(own)
	var next: int = CareerSponsorMerit.next_tier(state)
	var wants: VBoxContainer = CareerFifa.column(6)
	strip.add_child(wants)
	if next == 0:
		wants.add_child(_cap("EVERY KIND OF BRAND ALREADY WRITES TO YOU"))
		return strip
	wants.add_child(_cap(LocalText.message("WHAT A %s WANTS TO SEE") % LocalText.message(str(CareerSponsorship.TIERS[next]["name"]))))
	var marks: HBoxContainer = CareerFifa.row(28)
	wants.add_child(marks)
	for ask: Dictionary in CareerSponsorMerit.record_asks(state, next, CareerSponsorMerit.lowest_followers(state, next)):
		marks.add_child(_mark(ask))
	return strip


func _mark(ask: Dictionary) -> Control:
	## One mark of the record: its name, "12 / 20" and the bar.
	var mark: VBoxContainer = CareerFifa.column(2)
	mark.add_child(_cap(str(ask["label"])))
	mark.add_child(_figure(figure_of(ask), 24, UiTokens.INK if int(ask["need"]) >= 0 else _verdict_color(ask)))
	mark.add_child(CareerFifa.bar(Vector2(170.0, 6.0), ratio_of(ask), UiTokens.ACCENT, UiTokens.ACCENT_MUTED))
	return mark


static func figure_of(ask: Dictionary) -> String:
	## "12 / 20" for a counted mark; "MET" or "MISSING" for one that is only held or not.
	if int(ask["need"]) < 0:
		return LocalText.message("MET" if ask["met"] else "MISSING")
	return "%s / %s" % [CareerStyle.money(int(ask["have"])).trim_suffix(" MC"), CareerStyle.money(int(ask["need"])).trim_suffix(" MC")]


static func ratio_of(ask: Dictionary) -> float:
	if int(ask["need"]) <= 0:
		return 1.0 if ask["met"] else 0.0
	return clampf(float(ask["have"]) / float(ask["need"]), 0.0, 1.0)


static func verdict_of(ask: Dictionary) -> String:
	## "MET", "8 SHORT" or "MISSING".
	if ask["met"]:
		return LocalText.message("MET")
	if int(ask["need"]) < 0:
		return LocalText.message("MISSING")
	return LocalText.message("%s SHORT") % CareerStyle.money(int(ask["need"]) - int(ask["have"])).trim_suffix(" MC")


static func _verdict_color(ask: Dictionary) -> Color:
	return UiTokens.SUCCESS if ask["met"] else UiTokens.WARNING


# --- types and list ---


func show_type(index: int) -> void:
	## The brands of one type in the list, the first one in the panel.
	type_index = index
	var state: CareerState = hub.session.state
	_clear(_types)
	_types.add_child(CareerFifa.pad_prompt(["L1"], 20))
	for position: int in types().size():
		_types.add_child(_type_tab(state, types()[position], position == index))
	_types.add_child(CareerFifa.pad_prompt(["R1"], 20))
	_clear(_list)
	rows.clear()
	ids = brands_in(state, types()[index])
	for id: String in ids:
		var row: Button = _row(state, id)
		row.focus_entered.connect(show_detail.bind(id))
		row.pressed.connect(pick.bind(id))
		rows.append(row)
		_list.add_child(row)
	for position: int in rows.size():
		rows[position].focus_neighbor_top = rows[position].get_path_to(rows[posmod(position - 1, rows.size())])
		rows[position].focus_neighbor_bottom = rows[position].get_path_to(rows[posmod(position + 1, rows.size())])
	show_detail(ids[0])


func _type_tab(state: CareerState, type: String, current: bool) -> Control:
	var tab: PanelContainer = CareerFifa.box(Vector2((WIDTH - 44.0 - 130.0) / types().size(), 58.0), UiTokens.ACCENT if current else UiTokens.PAPER_2)
	tab.set_meta("type", type)
	var lines: VBoxContainer = CareerFifa.column(0)
	lines.add_child(CareerFifa.title(type, 22, UiTokens.ACCENT_INK if current else UiTokens.INK))
	lines.add_child(CareerFifa.body(holder_text(state, type), 15, UiTokens.ACCENT_INK if current else CareerFifa.MUTED_LIGHT))
	tab.add_child(lines)
	return tab


static func holder_text(state: CareerState, type: String) -> String:
	## Who holds a type: "KINGZ · LVL 2", "FLOGRAPPLING", "OPEN" or "FREE AGENT".
	if type == EXCLUSIVITY:
		return str(state.active_contract.get("org", LocalText.message("FREE AGENT")))
	var sponsor_id: String = CareerSponsorship.signed_in(state, type)
	if sponsor_id.is_empty():
		return LocalText.message("OPEN")
	return "%s · %s" % [str(CareerCatalog.sponsor(sponsor_id)["name"]).to_upper(), CareerSponsorship.level_text(state.sponsors[sponsor_id])]


static func brands_in(state: CareerState, type: String) -> PackedStringArray:
	## The rows of a type, the signed one first. brands_in(state, "EXCLUSIVITY") ->
	## ["FLOGRAPPLING", "UFC BJJ"]; brands_in(state, "SPORTSWEAR") -> ["adidas", "reebok", "oakley"]
	if type == EXCLUSIVITY:
		return CONTRACTS
	var signed: PackedStringArray = []
	var open: PackedStringArray = []
	for entry: Dictionary in CareerCatalog.SPONSORS:
		if CareerSponsorship.category(entry) == type:
			(signed if state.sponsors.has(entry["id"]) else open).append(str(entry["id"]))
	return signed + open


func _row(state: CareerState, id: String) -> Button:
	var row: Button = CareerFifa.card(Vector2(LIST_WIDTH, ROW_HEIGHT))
	row.set_meta("id", id)
	var line: HBoxContainer = CareerFifa.row(16)
	line.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT, Control.PRESET_MODE_MINSIZE, 12)
	line.mouse_filter = Control.MOUSE_FILTER_IGNORE
	row.add_child(line)
	var contract: bool = id in CONTRACTS
	var mark: Control = CareerStyle.sender_mark(CareerMedia.contract_sender(id), MARK) if contract else CareerStyle.sponsor_mark(id, MARK)
	mark.custom_minimum_size = MARK
	line.add_child(mark)
	var who: VBoxContainer = CareerFifa.column(0)
	who.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	who.add_child(CareerFifa.title(id if contract else str(CareerCatalog.sponsor(id)["name"]), 22, UiTokens.INK))
	who.add_child(CareerFifa.body(kind_text(id), 15, CareerFifa.MUTED_LIGHT))
	line.add_child(who)
	var right: VBoxContainer = CareerFifa.column(0)
	var pay: Label = _figure(pay_text(state, id), 20, UiTokens.INK)
	pay.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	right.add_child(pay)
	var status: Label = CareerFifa.body(status_text(state, id), 15, status_color(state, id))
	status.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	right.add_child(status)
	line.add_child(right)
	return row


static func can_sign(state: CareerState, id: String) -> bool:
	## Every mark met and nothing in the way. Example: can_sign(state, "kingz")
	if id in CONTRACTS:
		return CareerMedia.contract_offers(state, CareerSponsorMerit.wins(state)).any(func(offer: Dictionary) -> bool: return str(offer["org"]) == id)
	return CareerSponsorship.can_sign(state, CareerCatalog.sponsor(id))


func pick(id: String) -> void:
	## ✕ on a row: the first asks, the second signs.
	var state: CareerState = hub.session.state
	if not can_sign(state, id):
		return
	if armed != id:
		armed = id
		show_detail(id)
		return
	armed = ""
	if id in CONTRACTS:
		CareerMedia.choose_contract(state, id, CareerSponsorMerit.wins(state))
	else:
		CareerSponsorship.choose(state, id)
	hub.session.save()
	show_type(type_index)
	rows[maxi(0, Array(ids).find(id))].grab_focus()


func _sign_line(state: CareerState, id: String) -> void:
	## Under an open brand: how to sign it, or that the second ✕ is the signature.
	if not can_sign(state, id):
		return
	var line: RichTextLabel = CareerFifa.pad_prompt(["✕ PRESS AGAIN TO SIGN" if armed == id else "✕ SIGN"], 20)
	line.set_meta("sign", armed == id)
	_detail.add_child(line)


static func kind_text(id: String) -> String:
	## Under the name: the kind of brand, or the events a contract keeps open.
	if id in CONTRACTS:
		return LocalText.message("IBJJF AND ADCC" if id == "FLOGRAPPLING" else "FIGHT NIGHTS")
	return LocalText.message(str(CareerSponsorship.TIERS[int(CareerCatalog.sponsor(id)["tier"])]["name"]))


static func pay_text(state: CareerState, id: String) -> String:
	## "990 MC / QUEST" (the signed rate once signed); the UFC BJJ pays by fight.
	if id == "UFC BJJ":
		return LocalText.message("%s TO SHOW") % CareerStyle.money(int(CareerMedia.UFC_OFFER["show"]))
	var monthly: int = CareerMedia.flo_pay(state.active_contract if id == str(state.active_contract.get("org", "")) else {})
	if not id in CONTRACTS:
		var entry: Dictionary = CareerCatalog.sponsor(id)
		var signed: Dictionary = state.sponsors.get(id, {})
		monthly = CareerSponsorship.quest_pay(entry, signed)
	return LocalText.message("%s / QUEST") % CareerStyle.money(monthly)


static func asks_of(state: CareerState, id: String) -> Array[Dictionary]:
	## What a brand or a contract asks, in the rows of CareerSponsorMerit.asks.
	if id in CONTRACTS:
		return CareerMedia.contract_asks(state, id, CareerSponsorMerit.wins(state))
	return CareerSponsorMerit.asks(state, CareerCatalog.sponsor(id))


static func is_signed(state: CareerState, id: String) -> bool:
	return state.sponsors.has(id) or str(state.active_contract.get("org", "")) == id


static func status_text(state: CareerState, id: String) -> String:
	## "SIGNED · LVL 2", "READY TO SIGN" or "3 OF 5 MARKS MET".
	if state.sponsors.has(id):
		return LocalText.message("SIGNED · %s") % CareerSponsorship.level_text(state.sponsors[id])
	if is_signed(state, id):
		return LocalText.message("SIGNED")
	var asks: Array[Dictionary] = asks_of(state, id)
	var met: int = CareerSponsorMerit.met_count(asks)
	if met == asks.size() and not id in CONTRACTS and not CareerSponsorship.locked_by(state, CareerCatalog.sponsor(id)).is_empty():
		return LocalText.message("LOCKED BY YOUR DEAL")
	return LocalText.message("READY TO SIGN") if can_sign(state, id) else LocalText.message("%d OF %d MARKS MET") % [met, asks.size()]


static func status_color(state: CareerState, id: String) -> Color:
	if is_signed(state, id):
		return UiTokens.SUCCESS
	var asks: Array[Dictionary] = asks_of(state, id)
	if can_sign(state, id):
		return UiTokens.SUCCESS
	return CareerFifa.MUTED_LIGHT if CareerSponsorMerit.met_count(asks) == asks.size() else UiTokens.WARNING


# --- the panel of the brand under the cursor ---


func show_detail(id: String) -> void:
	shown = id
	if armed != id:
		armed = ""
	_clear(_detail)
	var state: CareerState = hub.session.state
	if id in CONTRACTS:
		_contract_detail(state, id)
	elif state.sponsors.has(id):
		_signed_detail(state, id)
	else:
		_open_detail(state, id)


func _head(name: String, caption: String) -> void:
	_detail.add_child(CareerFifa.title(name, 34, UiTokens.INK))
	_detail.add_child(CareerFifa.body(caption, 17, CareerFifa.MUTED_LIGHT))


func _signed_detail(state: CareerState, id: String) -> void:
	var entry: Dictionary = CareerCatalog.sponsor(id)
	var signed: Dictionary = state.sponsors[id]
	_head(str(entry["name"]), "%s · %s · %s" % [kind_text(id), LocalText.message(CareerSponsorship.category(entry)), LocalText.message("%s LEFT") % LocalText.months(int(signed.get("months_left", CareerSponsorship.term_months(entry))))])
	var quest: Dictionary = signed.get("quest", {})
	_detail.add_child(_cap("QUEST"))
	if quest.is_empty():
		_detail.add_child(_prose("The brand sends the next quest by message."))
	else:
		_detail.add_child(CareerFifa.title(CareerSponsorship.quest_text(state, signed), 24, UiTokens.INK))
		_detail.add_child(CareerFifa.bar(Vector2(DETAIL_WIDTH - 60.0, 8.0), clampf(float(quest["progress"]) / maxf(float(quest["target"]), 1.0), 0.0, 1.0), UiTokens.ACCENT, UiTokens.ACCENT_MUTED))
		_detail.add_child(_prose(LocalText.message("Met: %s and one step of trust. Missed: one step of trust lost.") % CareerStyle.money(CareerSponsorship.quest_pay(entry, signed))))
	_detail.add_child(_cap("TRUST"))
	var mood: int = CareerImage.mood(signed)
	_detail.add_child(steps(TRUST, mood + CareerImage.MOOD_MAX))
	_detail.add_child(_prose(trust_text(mood)))
	_detail.add_child(_cap("DEAL LEVEL"))
	var level: int = clampi(int(signed.get("level", 1)), 1, CareerSponsorship.MAX_LEVEL)
	_detail.add_child(steps(["LVL 1", "LVL 2", "LVL 3"], level - 1))
	_detail.add_child(_prose(LocalText.message("STORE: %s") % store_perk(signed)))
	if CareerSponsorship.category(CareerCatalog.sponsor(id)) == CareerGear.CATEGORY:
		# Operator 17/12/2026: wearing the brand where the cameras are sells it.
		_detail.add_child(_prose(LocalText.message("ON THE PODIUM: wear its sneakers or sunglasses for the photo and the brand's trust grows, once a month.")))
	_detail.add_child(_cap("PAYS"))
	_detail.add_child(_pay(deal_terms(entry, signed)))
	_detail.add_child(CareerFifa.body(LocalText.message(CareerImage.tone_text(entry)), 16, CareerFifa.MUTED_LIGHT))


static func trust_text(mood: int) -> String:
	## What the step of trust means for the deal.
	if mood >= CareerImage.MOOD_MAX:
		return LocalText.message("The next quest met raises the deal's level.")
	if mood <= -CareerImage.MOOD_MAX:
		return LocalText.message("The next quest missed ends the deal.")
	return LocalText.message("A quest met is one step up, one missed is one step down.")


func _open_detail(state: CareerState, id: String) -> void:
	var entry: Dictionary = CareerCatalog.sponsor(id)
	var category: String = CareerSponsorship.category(entry)
	_head(str(entry["name"]), "%s · %s" % [kind_text(id), LocalText.message(category)])
	_asks_block(asks_of(state, id))
	_detail.add_child(_cap("WHAT IT PAYS"))
	_detail.add_child(_pay(deal_terms(entry, {})))
	_detail.add_child(_cap("FIRST QUEST"))
	var quest: Dictionary = CareerSponsorship.new_quest(entry, 1, 0)
	_detail.add_child(CareerFifa.body(LocalText.message("%d %s IN %s") % [int(quest["target"]), CareerSponsorship.goal_name(str(quest["kind"])), LocalText.months(CareerSponsorship.QUEST_MONTHS)], 19, UiTokens.INK, 700))
	var holder: String = CareerSponsorship.signed_in(state, category)
	if not holder.is_empty() and CareerSponsorship.locked_by(state, entry).is_empty():
		_detail.add_child(_prose(LocalText.message("Signing ends the help from %s.") % CareerCatalog.sponsor(holder)["name"]))
	elif not holder.is_empty():
		_detail.add_child(_prose(LocalText.message("One %s brand at a time: %s can only sign when the deal with %s is over.") % [LocalText.message(category), entry["name"], CareerCatalog.sponsor(holder)["name"]]))
	_sign_line(state, id)


func _contract_detail(state: CareerState, org: String) -> void:
	_head(org, LocalText.message(EXCLUSIVITY))
	if is_signed(state, org):
		_detail.add_child(_cap("SIGNED"))
		_detail.add_child(_prose(exclusivity_text(state)))
	else:
		_asks_block(asks_of(state, org))
		_detail.add_child(_cap("WHAT IT PAYS"))
		_detail.add_child(_pay(contract_pay(org)))
	var sides: HBoxContainer = CareerFifa.row(60)
	_detail.add_child(sides)
	var open: PackedStringArray = []
	for name: String in CareerMedia.closed_by("UFC BJJ" if org == "FLOGRAPPLING" else "FLOGRAPPLING"):
		open.append(name)
	for side: Array in [["STAYS OPEN", ", ".join(open), UiTokens.INK], ["CLOSES WHILE IT RUNS", ", ".join(CareerMedia.closed_by(org)), UiTokens.WARNING]]:
		var column: VBoxContainer = CareerFifa.column(2)
		column.add_child(_cap(side[0]))
		column.add_child(CareerFifa.body(side[1], 19, side[2], 700))
		sides.add_child(column)
	_detail.add_child(_prose("Only a signed contract closes events. An invitation to one UFC BJJ card closes nothing."))
	if not is_signed(state, org):
		_sign_line(state, org)


static func contract_pay(org: String) -> String:
	## "PAYS 1,500 MC / QUEST · 2 PODIUMS AT IBJJF OR ADCC EVENTS · 12 MONTHS"
	if org == "FLOGRAPPLING":
		var flo: Dictionary = CareerMedia.FLO_OFFER
		return LocalText.message("PAYS %s / QUEST · %d PODIUMS AT IBJJF OR ADCC EVENTS · %s") % [CareerStyle.money(CareerMedia.flo_pay(flo)), CareerMedia.FLO_GOAL, LocalText.months(int(flo["months_left"]))]
	var ufc: Dictionary = CareerMedia.UFC_OFFER
	return LocalText.message("%d FIGHTS · %s TO SHOW · %s TO WIN") % [int(ufc["fights_left"]), CareerStyle.money(int(ufc["show"])), CareerStyle.money(int(ufc["win"]))]


func _asks_block(asks: Array[Dictionary]) -> void:
	## "WHAT IT ASKS": the mark, "12 / 20" and "MET" or what is short, one row each.
	_detail.add_child(_cap("WHAT IT ASKS"))
	var grid: GridContainer = GridContainer.new()
	grid.columns = 3
	grid.add_theme_constant_override("h_separation", 36)
	grid.add_theme_constant_override("v_separation", 6)
	grid.set_meta("asks", asks.size())
	_detail.add_child(grid)
	for ask: Dictionary in asks:
		var label: Label = CareerFifa.body(LocalText.message(str(ask["label"])), 19, UiTokens.INK, 700)
		label.custom_minimum_size.x = 420.0
		grid.add_child(label)
		var figure: String = LocalText.message(str(ask["text"])) if ask.has("text") else (figure_of(ask) if int(ask["need"]) >= 0 else "")
		var middle: Label = _figure(figure, 19, UiTokens.INK)
		middle.custom_minimum_size.x = 220.0
		grid.add_child(middle)
		grid.add_child(CareerFifa.body(verdict_of(ask), 19, _verdict_color(ask), 700))


# --- pieces ---


static func steps(names: Array, current: int) -> HBoxContainer:
	## A ladder of steps: the ones behind plain, the current one in cream, the rest dim.
	## Example: steps(["LVL 1", "LVL 2", "LVL 3"], 1)
	var ladder: HBoxContainer = CareerFifa.row(6)
	ladder.set_meta("current", current)
	for index: int in names.size():
		var fill: Color = UiTokens.ACCENT if index == current else (UiTokens.PAPER_3 if index < current else UiTokens.PAPER)
		var ink: Color = UiTokens.ACCENT_INK if index == current else (UiTokens.INK if index < current else UiTokens.MUTED)
		ladder.add_child(CareerFifa.tag(LocalText.message(str(names[index])), fill, ink, 17))
	return ladder


static func _cap(text: String) -> Label:
	return CareerFifa.title(text, 16, CareerFifa.MUTED_LIGHT, 700)


static func _figure(text: String, size: int, color: Color) -> Label:
	var label: Label = CareerFifa.title(text, size, color, 700)
	label.add_theme_font_override("font", UiTokens.figure_font())
	return label


func _pay(text: String) -> Label:
	## The line of what a deal pays: it wraps inside the panel (longer in Portuguese).
	var label: Label = CareerFifa.body(text, 19, UiTokens.INK, 700)
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.custom_minimum_size.x = DETAIL_WIDTH - 60.0
	return label


func _prose(text: String) -> Label:
	return CareerFifa.wrap(LocalText.message(text), 17, CareerFifa.MUTED_LIGHT, DETAIL_WIDTH - 60.0)


static func _clear(box: Container) -> void:
	for child: Node in box.get_children():
		box.remove_child(child)
		child.queue_free()


static func exclusivity_text(state: CareerState) -> String:
	## What the contract pays and closes, or what the free agent may fight.
	var deal: Dictionary = state.active_contract
	if deal.is_empty():
		return LocalText.message("Every event is open to you. FloGrappling and the UFC BJJ write when your record earns it.")
	var closed: String = ", ".join(CareerMedia.blocked_orgs(state))
	var quest: Dictionary = CareerMedia.flo_quest(state)
	if not quest.is_empty():
		return LocalText.message("PAYS %s / QUEST · PODIUMS %d/%d · %s LEFT · CLOSED: %s") % [
			CareerStyle.money(CareerMedia.flo_pay(deal)), int(quest["progress"]), int(quest["target"]),
			LocalText.months(int(deal["months_left"])), closed,
		]
	return LocalText.message("%d FIGHTS LEFT · %s TO SHOW · %s TO WIN · CLOSED: %s") % [
		int(deal.get("fights_left", 0)), CareerStyle.money(int(deal.get("show", 0))), CareerStyle.money(int(deal.get("win", 0))), closed,
	]


static func brands_of(category: String) -> PackedStringArray:
	## The brands that can hold a category. Example: brands_of("SPORTSWEAR") -> ["Adidas", "Reebok", "Oakley"]
	var names: PackedStringArray = []
	for entry: Dictionary in CareerCatalog.SPONSORS:
		if CareerSponsorship.category(entry) == category:
			names.append(str(entry["name"]))
	return names


static func deal_terms(entry: Dictionary, signed: Dictionary) -> String:
	## "PAYS 700 MC / QUEST · 9 MONTHS LEFT" (plus the followers a global brand gives)
	var months: int = int(signed.get("months_left", CareerSponsorship.term_months(entry)))
	var extra: String = CareerSponsorship.bonus_text(entry)
	var terms: String = LocalText.message("PAYS %s / QUEST · %s LEFT") % [CareerStyle.money(CareerSponsorship.quest_pay(entry, signed)), LocalText.months(months)]
	return terms if extra.is_empty() else "%s · %s" % [terms, extra]


static func standing_text(signed: Dictionary) -> String:
	## "LVL 2 · BRAND IS HAPPY (+10% PAY) · STORE: -50% ON THE BRAND'S GEAR"
	return LocalText.message("%s · BRAND IS %s · STORE: %s") % [CareerSponsorship.level_text(signed), CareerImage.mood_text(signed), store_perk(signed)]


static func store_perk(signed: Dictionary) -> String:
	## What the deal level takes off the brand's STORE gear. Example: "-50% ON THE BRAND'S GEAR".
	var off: int = roundi(float(CareerStore.DISCOUNTS.get(clampi(int(signed.get("level", 1)), 1, CareerSponsorship.MAX_LEVEL), 0.0)) * 100.0)
	return LocalText.message("FREE BRAND GEAR") if off >= 100 else LocalText.message("-%d%% ON THE BRAND'S GEAR") % off


static func _royalties_text(state: CareerState) -> String:
	## The courses recorded; each paid once, on the day (operator 18/12/2026).
	return LocalText.message("BJJ FANATICS   ·   %d COURSES RECORDED") % state.instructionals_owned.size()
