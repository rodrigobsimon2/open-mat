class_name CareerOfficeTab
extends CareerTab
## OFFICE (spec v2 §3.4 / UX §2.4), 48% | 52%:
## - CONTRACTS & SPONSORS: current status, the contract offers with SIGN
##   (exclusivity spelled out), the active sponsors and instructional income;
## - PUSH PRESS BJJ · POST-EVENT INTERVIEW: the last interview and its hype;
## - INBOX & COACH NOTES: invites first (✕ opens the decision card), then the
##   MatFeed posts; ✕ on a post marks it read and updates the global counter.
##   Each post carries its own "read" flag (CareerState.post); posts saved
##   before it count as unread while they are among the newest unread_feed.
## Photos: contract-sign, cj-post-interview. Example: CareerOfficeTab.unread_count(state)

var selected_post: Dictionary = {}
var inbox_scroll: ScrollContainer

var offer_buttons: Array[Button] = []
var invite_buttons: Array[Button] = []
var post_buttons: Array[Button] = []


func build() -> void:
	pass


static func post_unread(state: CareerState, index: int) -> bool:
	var post: Dictionary = state.feed[index]
	return not bool(post["read"]) if post.has("read") else index < state.unread_feed


static func unread_count(state: CareerState) -> int:
	## Unread posts plus pending invites: the OFFICE badge and NOTIFICATIONS.
	var count: int = state.invites.size()
	for index: int in range(state.feed.size()):
		count += int(post_unread(state, index))
	return count


static func mark_read(state: CareerState, index: int) -> void:
	for older: int in range(state.feed.size()):
		if not state.feed[older].has("read"):
			state.feed[older]["read"] = not post_unread(state, older)
	state.feed[index]["read"] = true
	var left: int = 0
	for post: Dictionary in state.feed:
		left += int(not bool(post["read"]))
	state.unread_feed = left


func refresh() -> void:
	clear()
	offer_buttons.clear()
	invite_buttons.clear()
	post_buttons.clear()
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [0.48, 0.52])
	var rows: PackedFloat32Array = CareerFifa.split(size.y, [0.52, 0.48])
	var right_x: float = columns[0] + CareerFifa.GAP
	_contracts(Rect2(0.0, 0.0, columns[0], size.y))
	var reader_rect: Rect2 = Rect2(right_x, 0.0, columns[1], rows[0])
	if selected_post.is_empty() or not hub.session.state.feed.has(selected_post):
		_interview(reader_rect)
	else:
		_article(reader_rect)
	_inbox(Rect2(right_x, rows[0] + CareerFifa.GAP, columns[1], rows[1]))
	_link_focus()


func focus_default() -> void:
	var first: Array[Button] = invite_buttons + post_buttons + offer_buttons
	if not first.is_empty():
		first[0].grab_focus()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ OPEN / SIGN")


func _contracts(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.DARK)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.photo(tile, "contract-sign.jpg", Rect2(Vector2.ZERO, rect.size), Vector2(0.5, 0.5))
	var overlay: ColorRect = ColorRect.new()
	overlay.color = Color(UiTokens.PAPER, 0.86)
	CareerFifa.place(tile, overlay, Vector2.ZERO, rect.size)
	CareerFifa.place(tile, CareerFifa.title("CONTRACTS & SPONSORS", 44, UiTokens.INK), Vector2(24.0, 18.0))
	var status: Control = CareerFifa.panel(Vector2(rect.size.x - 48.0, 48.0), Color(UiTokens.INK, 0.07))
	CareerFifa.place(tile, status, Vector2(24.0, 82.0))
	CareerFifa.place(status, CareerFifa.title("CURRENT STATUS:", 22, UiTokens.INK, 700), Vector2(14.0, 10.0))
	var value: Label = CareerFifa.title(status_text(state), 22, UiTokens.INK_2, 700)
	value.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(status, value, Vector2(14.0, 10.0), Vector2(rect.size.x - 76.0, 28.0))
	var y: float = 146.0
	var offers: Array[Dictionary] = CareerMedia.contract_offers(state, hub.session.career_wins())
	for offer: Dictionary in offers:
		offer_buttons.append(_offer(tile, offer, Rect2(24.0, y, rect.size.x - 48.0, 76.0)))
		y += 84.0
	if offers.is_empty() and state.is_free_agent():
		var hint: Label = CareerFifa.body(LocalText.message("UFC BJJ roster: qualifying gold, 2 Fight Night wins, then %s hype with %d+ pro wins (now %s hype · %d wins).") % [CareerHeader._thousands(CareerMedia.CONTRACT_HYPE), CareerMedia.CONTRACT_WINS, CareerHeader._thousands(state.hype), hub.session.career_wins()], 15, CareerFifa.MUTED_LIGHT, 600)
		hint.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		CareerFifa.place(tile, hint, Vector2(24.0, y), Vector2(rect.size.x - 48.0, 0.0))
	_sponsors(tile, rect)


static func status_text(state: CareerState) -> String:
	if state.is_free_agent():
		return LocalText.message("%s · FREE AGENT") % state.athlete_label()
	return LocalText.message("%s EXCLUSIVE · %d FIGHTS LEFT") % [state.active_contract["org"], int(state.active_contract.get("fights_left", 0))]


func _offer(tile: Control, offer: Dictionary, rect: Rect2) -> Button:
	var button: Button = CareerFifa.tile(rect.size, Color(UiTokens.PAPER, 0.9))
	CareerFifa.place(tile, button, rect.position, rect.size)
	var accent: ColorRect = ColorRect.new()
	accent.color = CareerFifa.RED
	CareerFifa.place(button, accent, Vector2.ZERO, Vector2(4.0, rect.size.y))
	CareerFifa.place(button, CareerFifa.title(str(offer["org"]), 28, UiTokens.INK), Vector2(18.0, 8.0))
	var details: String = LocalText.message("Exclusive · %d Fights · %s / bout · %d months · Fight Nights only") % [int(offer["fights_left"]), CareerStyle.money(int(offer["show"])), int(offer["months"])]
	CareerFifa.place(button, CareerFifa.body(details, 14, UiTokens.INK, 600), Vector2(18.0, 44.0))
	var sign: PanelContainer = CareerFifa.tag("✕ SIGN", CareerFifa.RED, UiTokens.INK, 20)
	CareerFifa.place(button, sign, Vector2(rect.size.x - 104.0, 20.0))
	button.pressed.connect(_sign.bind(offer))
	return button


func _sign(offer: Dictionary) -> void:
	CareerMedia.sign_contract(hub.session.state, offer)
	hub.session.save()
	hub.refresh_all()
	focus_default()


func _sponsors(tile: Control, rect: Rect2) -> void:
	var width: float = rect.size.x - 48.0
	var partners: Button = CareerFifa.option("SPONSORS & PARTNERSHIPS", CareerFifa.RED, width)
	var results: Button = CareerFifa.option("CAREER RESULTS", CareerFifa.RED, width)
	CareerFifa.place(tile, partners, Vector2(24, rect.size.y - 166), Vector2(width, 58))
	CareerFifa.place(tile, results, Vector2(24, rect.size.y - 94), Vector2(width, 58))
	partners.pressed.connect(func() -> void: hub.open_modal(CareerPartnersModal.create(hub)))
	results.pressed.connect(func() -> void: hub.open_modal(CareerRecordModal.create(hub)))
	offer_buttons.append_array([partners, results])


static func last_interview(state: CareerState) -> Dictionary:
	return state.latest_interview


func _interview(rect: Rect2) -> void:
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	var photo_width: float = rect.size.x * 0.78
	CareerFifa.photo(tile, "cj-post-interview.jpg", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.54, 0.16))
	CareerFifa.gradient(tile, Rect2(0.0, 0.0, rect.size.x * 0.75, rect.size.y), UiTokens.PAPER_2, Color(UiTokens.PAPER, 0.0), 90.0)
	var post: Dictionary = last_interview(hub.session.state)
	var bottom: VBoxContainer = CareerFifa.column(6)
	bottom.add_child(CareerFifa.title("PUSH PRESS BJJ · POST-EVENT INTERVIEW", 20, UiTokens.INK_2, 700))
	var width: float = rect.size.x * 0.56
	var headline: Label = CareerFifa.title('"%s"' % str(post["text"]) if not post.is_empty() else "NO INTERVIEW YET", 34, UiTokens.INK)
	headline.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	headline.custom_minimum_size = Vector2(width, 0.0)
	headline.max_lines_visible = 3
	bottom.add_child(headline)
	var sub: String = "Reach an event podium to sit down with Push Press BJJ."
	if not post.is_empty():
		sub = "%s Hype · %s" % [CareerStyle.signed(int(post.get("hype", 0))), CareerImage.image_text(hub.session.state)]
	var sub_label: Label = CareerFifa.title(sub, 24, UiTokens.INK, 600, false)
	sub_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	sub_label.custom_minimum_size = Vector2(width, 0.0)
	bottom.add_child(sub_label)
	CareerFifa.place(tile, bottom, Vector2(24.0, rect.size.y * 0.42), Vector2(width, 0.0))


func _article(rect: Rect2) -> void:
	## Show the full selected article above the inbox.
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.DARK)
	CareerFifa.place(self, tile, rect.position)
	var outlet_id: String = str(selected_post["outlet"])
	var athlete: String = hub.session.state.athlete_label()
	if MediaLayouts.build(tile, outlet_id, Rect2(Vector2.ZERO, rect.size), str(selected_post["text"]), athlete):
		return
	var outlet: Dictionary = CareerCatalog.OUTLETS.get(outlet_id, {})
	var column: VBoxContainer = CareerFifa.column(18)
	CareerFifa.place(tile, column, Vector2(24, 24), Vector2(rect.size.x - 48, 0))
	column.add_child(CareerFifa.title(str(outlet.get("name", "NEWS")), 24, UiTokens.INK_2))
	column.add_child(CareerFifa.wrap(str(selected_post["text"]), 30, UiTokens.INK, rect.size.x - 48))


func _inbox(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("INBOX & COACH NOTES", 40, CareerFifa.CRIMSON), Vector2(24.0, 14.0))
	var hint: Label = CareerFifa.title("SELECT MESSAGE", 18, CareerFifa.MUTED_DARK, 700)
	hint.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, hint, Vector2(24.0, 26.0), Vector2(rect.size.x - 48.0, 24.0))
	inbox_scroll = ScrollContainer.new()
	inbox_scroll.follow_focus = true
	inbox_scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	CareerFifa.place(tile, inbox_scroll, Vector2(24, 72), rect.size - Vector2(48, 84))
	var list: VBoxContainer = CareerFifa.column(6)
	list.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	inbox_scroll.add_child(list)
	var row_height: float = 52.0
	var row: Rect2 = Rect2(0, 0, rect.size.x - 70, row_height)
	for invite: Dictionary in state.invites:
		var title: String = LocalText.message("%s, %d wk left") % [str(invite["title"]), int(invite["weeks_left"])]
		var mark: Control = CareerStyle.invite_mark(invite, Vector2(64, row_height - 10), true)
		invite_buttons.append(_message(list, row, title, str(invite.get("desc", "")), true, mark))
		invite_buttons[-1].pressed.connect(_open_invite.bind(invite))
	for index: int in range(state.feed.size()):
		var post: Dictionary = state.feed[index]
		var outlet_entry: Dictionary = CareerCatalog.OUTLETS.get(str(post["outlet"]), {"name": "FEED"})
		var outlet: String = str(outlet_entry["name"])
		var post_mark: Control = CareerStyle.logo(str(outlet_entry.get("logo", "")), Vector2(64.0, row_height - 10.0)) if outlet_entry.has("logo") else null
		post_buttons.append(_message(list, row, outlet, str(post["text"]), post_unread(state, index), post_mark))
		post_buttons[-1].pressed.connect(_read.bind(index))


func _message(tile: Control, rect: Rect2, head: String, text: String, unread: bool, mark: Control = null) -> Button:
	var button: Button = CareerFifa.tile(rect.size, UiTokens.PAPER_3)
	CareerFifa.place(tile, button, rect.position, rect.size)
	if unread:
		var accent: ColorRect = ColorRect.new()
		accent.color = UiTokens.ACCENT  # unread
		CareerFifa.place(button, accent, Vector2.ZERO, Vector2(4.0, rect.size.y))
	var inset: float = 16.0
	if mark != null:
		CareerFifa.place(button, mark, Vector2(12.0, 5.0), Vector2(64.0, rect.size.y - 10.0))
		inset = 86.0
	CareerFifa.place(button, CareerFifa.body(head, 16, UiTokens.INK if unread else UiTokens.MUTED, 700 if unread else 500), Vector2(inset, 4.0), Vector2(rect.size.x - inset - 16.0, 20.0))
	var body: Label = CareerFifa.body(text, 16, UiTokens.INK_2, 500)
	body.clip_text = true
	body.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(button, body, Vector2(inset, 24.0), Vector2(rect.size.x - inset - 16.0, 20.0))
	return button


func _open_invite(invite: Dictionary) -> void:
	hub.open_modal(CareerDecisionModal.create(hub, invite))


func _read(index: int) -> void:
	selected_post = hub.session.state.feed[index]
	var offset: int = inbox_scroll.scroll_vertical
	mark_read(hub.session.state, index)
	hub.session.save()
	hub.refresh_all()
	if index < post_buttons.size():
		post_buttons[index].grab_focus()
		inbox_scroll.set_deferred("scroll_vertical", offset)


func _link_focus() -> void:
	var inbox: Array[Button] = invite_buttons + post_buttons
	for index: int in range(inbox.size()):
		var up: Control = inbox[index - 1] if index > 0 else inbox[index]
		var down: Control = inbox[index + 1] if index < inbox.size() - 1 else inbox[index]
		CareerCentralTab._neighbours(inbox[index], up, down, offer_buttons[0] if not offer_buttons.is_empty() else null, null)
	for index: int in range(offer_buttons.size()):
		var up: Control = offer_buttons[index - 1] if index > 0 else offer_buttons[index]
		var down: Control = offer_buttons[index + 1] if index < offer_buttons.size() - 1 else offer_buttons[index]
		CareerCentralTab._neighbours(offer_buttons[index], up, down, null, inbox[0] if not inbox.is_empty() else null)
