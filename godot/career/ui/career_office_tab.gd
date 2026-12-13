class_name CareerOfficeTab
extends CareerTab
## OFFICE (spec v2 §3.4 / UX §2.4), 48% | 52%:
## - CONTRACTS & SPONSORS: current status, the contract offers with SIGN
##   (exclusivity spelled out), the active sponsors and instructional income;
## - the reader: the headline of the focused inbox row with its date and the
##   hype it moved, or the last PUSH PRESS BJJ interview while the focus is
##   elsewhere. Text only (operator 13/12/2026), same layout for both;
## - INBOX & NEWS: invites first (✕ opens the decision card), then the
##   MatFeed posts; ✕ on a post marks it read and updates the global counter.
##   Each post carries its own "read" flag (CareerState.post); posts saved
##   before it count as unread while they are among the newest unread_feed.
## Photo: contract-sign. Example: CareerOfficeTab.unread_count(state)

var selected_post: Dictionary = {}
var inbox_scroll: ScrollContainer
var reader: Control
var position_label: Label

## The reader takes a third of the column: a headline is one or two sentences
## and the list is what scrolls (Impeccable review 13/12/2026, F5).
const READER_SHARE: float = 0.36
const ROW_HEIGHT: float = 64.0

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
	var rows: PackedFloat32Array = CareerFifa.split(size.y, [READER_SHARE, 1.0 - READER_SHARE])
	var right_x: float = columns[0] + CareerFifa.GAP
	_contracts(Rect2(0.0, 0.0, columns[0], size.y))
	reader = CareerFifa.panel(Vector2(columns[1], rows[0]), UiTokens.PAPER_2)
	CareerFifa.place(self, reader, Vector2(right_x, 0.0))
	_show_reader()
	_inbox(Rect2(right_x, rows[0] + CareerFifa.GAP, columns[1], rows[1]))
	_link_focus()


func focus_default() -> void:
	var first: Array[Button] = invite_buttons + post_buttons + offer_buttons
	if not first.is_empty():
		first[0].grab_focus()


func prompts() -> String:
	# ✕ says what it does on the focused row (Impeccable review F11): a headline
	# is only marked read, an invite or an offer opens its card.
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ OPEN / SIGN" if selected_post.is_empty() else "✕ MARK AS READ")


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


func _show_reader() -> void:
	## Redraw only the reader: the focused headline, or the last interview.
	for child: Node in reader.get_children():
		reader.remove_child(child)
		child.queue_free()
	if selected_post.is_empty() or not hub.session.state.feed.has(selected_post):
		var post: Dictionary = last_interview(hub.session.state)
		var quote: String = '"%s"' % str(post["text"]) if not post.is_empty() else "Reach an event podium to sit down with Push Press BJJ."
		var image: String = CareerImage.image_text(hub.session.state) if not post.is_empty() else ""
		_story("PUSH PRESS BJJ · POST-EVENT INTERVIEW", quote, image, int(post.get("hype", 0)))
		return
	var outlet: Dictionary = CareerCatalog.OUTLETS.get(str(selected_post["outlet"]), {})
	_story(str(outlet.get("name", "NEWS")), str(selected_post["text"]), stamp_text(int(selected_post.get("stamp", 0))), int(selected_post.get("hype", 0)))


func _story(source: String, text: String, note: String, hype: int) -> void:
	## One layout for every story: who says it, what it says, and on the last
	## line when it ran and the hype it moved (stored but never shown, F2).
	var width: float = reader.size.x - 48.0
	var column: VBoxContainer = CareerFifa.column(12)
	CareerFifa.place(reader, column, Vector2(24.0, 20.0), Vector2(width, 0.0))
	column.add_child(CareerFifa.title(source, UiTokens.LEAD, UiTokens.INK_2))
	var body: Label = CareerFifa.wrap(text, 32, UiTokens.INK, width)
	body.max_lines_visible = 4
	column.add_child(body)
	var foot: HBoxContainer = CareerStyle.hbox(24)
	CareerFifa.place(reader, foot, Vector2(24.0, reader.size.y - 52.0))
	if hype != 0:
		var moved: Label = CareerFifa.body("%s HYPE", UiTokens.BODY, UiTokens.SUCCESS if hype > 0 else UiTokens.ERROR, 700)
		moved.text = moved.text % CareerStyle.signed(hype)
		moved.add_theme_font_override("font", UiTokens.figure_font(700))
		foot.add_child(moved)
	if not note.is_empty():
		foot.add_child(CareerFifa.body(note, UiTokens.BODY, UiTokens.INK_2, 500))


static func stamp_text(stamp: int) -> String:
	## A post's stamp (CareerState.stamp, weeks since the career started) as
	## its date. Example: stamp_text(5) -> "WEEK 2 · FEB 2026"
	var month: int = (stamp / 4) % 12 + 1
	return LocalText.message("WEEK %d · %s %d") % [stamp % 4 + 1, LocalText.message(CareerCalendar.month_name(month)), CareerState.START_YEAR + stamp / 48]


func _preview(post_index: int, row: int) -> void:
	## The reader follows the focus (F1): a headline row shows its story, any
	## other control brings the interview back. ✕ still marks the post read.
	var feed: Array = hub.session.state.feed
	selected_post = feed[post_index] if post_index >= 0 and post_index < feed.size() else {}
	if is_instance_valid(position_label):
		position_label.text = "%d / %d" % [row + 1, invite_buttons.size() + post_buttons.size()] if row >= 0 else ""
	hub.footer_label.text = prompts()
	_show_reader()


func _inbox(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("INBOX & NEWS", 40, CareerFifa.CRIMSON), Vector2(24.0, 14.0))
	# Where the focus is in the list; the prompt bar already says what ✕ does (F9).
	position_label = CareerFifa.body("", UiTokens.CAPTION, UiTokens.INK_2, 500)
	position_label.add_theme_font_override("font", UiTokens.figure_font(500))
	position_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, position_label, Vector2(24.0, 26.0), Vector2(rect.size.x - 48.0, 24.0))
	inbox_scroll = ScrollContainer.new()
	inbox_scroll.follow_focus = true
	inbox_scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	CareerFifa.place(tile, inbox_scroll, Vector2(24, 72), rect.size - Vector2(48, 84))
	var list: VBoxContainer = CareerFifa.column(6)
	list.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	inbox_scroll.add_child(list)
	var row_height: float = ROW_HEIGHT
	var row: Rect2 = Rect2(0, 0, rect.size.x - 70, row_height)
	for invite: Dictionary in state.invites:
		var title: String = LocalText.message("%s, %d wk left") % [str(invite["title"]), int(invite["weeks_left"])]
		var mark: Control = CareerStyle.invite_mark(invite, Vector2(64, row_height - 10), true)
		invite_buttons.append(_message(list, row, title, str(invite.get("desc", "")), true, mark))
		invite_buttons[-1].pressed.connect(_open_invite.bind(invite))
		invite_buttons[-1].focus_entered.connect(_preview.bind(-1, invite_buttons.size() - 1))
	for index: int in range(state.feed.size()):
		var post: Dictionary = state.feed[index]
		var outlet_entry: Dictionary = CareerCatalog.OUTLETS.get(str(post["outlet"]), {"name": "FEED"})
		var outlet: String = str(outlet_entry["name"])
		var post_mark: Control = CareerStyle.logo(str(outlet_entry.get("logo", "")), Vector2(64.0, row_height - 10.0)) if outlet_entry.has("logo") else null
		post_buttons.append(_message(list, row, outlet, str(post["text"]), post_unread(state, index), post_mark))
		post_buttons[-1].pressed.connect(_read.bind(index))
		post_buttons[-1].focus_entered.connect(_preview.bind(index, invite_buttons.size() + index))
	if invite_buttons.is_empty() and post_buttons.is_empty():
		# An empty list says why and when it fills (review F12).
		CareerFifa.place(tile, CareerFifa.wrap("No messages yet. News and offers arrive after your events.", UiTokens.BODY, UiTokens.INK_2, rect.size.x - 48.0), Vector2(24.0, 84.0))


func _message(tile: Control, rect: Rect2, head: String, text: String, unread: bool, mark: Control = null) -> Button:
	var button: Button = CareerFifa.tile(rect.size, UiTokens.PAPER_3)
	CareerFifa.place(tile, button, rect.position, rect.size)
	if unread:
		var accent: ColorRect = ColorRect.new()
		accent.color = UiTokens.INK  # unread; cream is the focus colour only (F6)
		CareerFifa.place(button, accent, Vector2.ZERO, Vector2(8.0, rect.size.y))
	var inset: float = 86.0  # one text edge, with or without a mark (F8)
	if mark != null:
		CareerFifa.place(button, mark, Vector2(14.0, 8.0), Vector2(60.0, rect.size.y - 16.0))
	CareerFifa.place(button, CareerFifa.body(head, UiTokens.CAPTION, UiTokens.INK if unread else UiTokens.INK_2, 700 if unread else 500), Vector2(inset, 6.0), Vector2(rect.size.x - inset - 16.0, 22.0))
	var body: Label = CareerFifa.body(text, UiTokens.BODY, UiTokens.INK_2, 500)
	body.clip_text = true
	body.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(button, body, Vector2(inset, 30.0), Vector2(rect.size.x - inset - 16.0, 28.0))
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
		offer_buttons[index].focus_entered.connect(_preview.bind(-1, -1))
