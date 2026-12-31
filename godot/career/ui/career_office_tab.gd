class_name CareerOfficeTab
extends CareerTab
## OFFICE, 38% | 62% (operator 16/12/2026: the inbox becomes "tipo uma rede
## social/mensagens"; Hallmark app-screen rules inside DESIGN.md):
## - MESSAGES: one row per sender (CareerThreads), the ones waiting for an answer
##   first, with the contract status and the ENDORSEMENTS & DEALS and FIGHT
##   RECORD buttons under the list;
## - the conversation under the cursor (CareerConversation). ✕ on a row goes to
##   its ready replies (or opens its magazine cover); ✕ on a reply sends it.
## Nothing here holds the week: a message that expires unanswered just goes away.
## Example: (hub.tabs[CareerHeader.OFFICE_TAB] as CareerOfficeTab).thread_buttons[0].grab_focus()

const LIST_SHARE: float = 0.38
const ROW_HEIGHT: float = 76.0
const PAD: float = 24.0

var threads: Array[Dictionary] = []
var thread_buttons: Array[Button] = []
var office_buttons: Array[Button] = []
var conversation: CareerConversation
var list_scroll: ScrollContainer
## Sender of the conversation on screen, kept across refreshes.
var open_sender: String = ""


func build() -> void:
	pass


func entered() -> void:
	open_sender = ""  # each visit opens on who waits for an answer, not on the last one read


func refresh() -> void:
	clear()
	thread_buttons.clear()
	office_buttons.clear()
	var state: CareerState = hub.session.state
	threads = CareerThreads.all(state)
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [LIST_SHARE, 1.0 - LIST_SHARE])
	_messages(Rect2(0.0, 0.0, columns[0], size.y))
	conversation = CareerConversation.create(Vector2(columns[1], size.y), hub.session.profile)
	CareerFifa.place(self, conversation, Vector2(columns[0] + CareerFifa.GAP, 0.0))
	conversation.answered.connect(_answer)
	conversation.revealed.connect(_on_revealed)
	_link_focus()
	_open(maxi(0, _index_of(open_sender)), false)


func focus_default() -> void:
	var first: Array[Button] = thread_buttons + office_buttons
	if not first.is_empty():
		first[clampi(_index_of(open_sender), 0, first.size() - 1)].grab_focus()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), _select_prompt())


func _select_prompt() -> String:
	if conversation == null or get_viewport() == null:
		return "✕ SELECT"
	var focused: Control = get_viewport().gui_get_focus_owner()
	if focused in conversation.reply_buttons:
		return "✕ SEND"
	if focused in office_buttons:
		return "✕ OPEN"
	if not conversation.invite.is_empty():
		return "✕ REPLY"
	return "✕ SEE THE COVER" if not conversation.cover.is_empty() else "✕ SELECT"


func _index_of(sender: String) -> int:
	for index: int in range(threads.size()):
		if str(threads[index]["sender"]) == sender:
			return index
	return -1


func _messages(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("MESSAGES", UiTokens.SECTION, UiTokens.INK), Vector2(PAD, 14.0))
	var waiting: Label = CareerFifa.body(waiting_text(state), UiTokens.CAPTION, UiTokens.INK_2, 500)
	waiting.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, waiting, Vector2(PAD, 30.0), Vector2(rect.size.x - PAD * 2.0, 24.0))
	var foot: float = _office(tile, rect.size)
	list_scroll = ScrollContainer.new()
	list_scroll.follow_focus = true
	list_scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	CareerFifa.place(tile, list_scroll, Vector2(PAD, 76.0), Vector2(rect.size.x - PAD * 2.0, foot - 76.0 - 16.0))
	var list: VBoxContainer = CareerFifa.column(0)
	list.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	list_scroll.add_child(list)
	for index: int in range(threads.size()):
		thread_buttons.append(_row(list, threads[index], rect.size.x - PAD * 2.0 - 12.0))
		thread_buttons[index].focus_entered.connect(_open.bind(index, true))
		thread_buttons[index].pressed.connect(_press.bind(index))
	if threads.is_empty():
		CareerFifa.place(tile, CareerFifa.wrap("No messages yet.", UiTokens.BODY, UiTokens.INK_2, rect.size.x - PAD * 2.0), Vector2(PAD, 84.0))


static func waiting_text(state: CareerState) -> String:
	## "2 WAITING FOR YOUR ANSWER" / "NOTHING TO ANSWER"
	var waiting: int = CareerThreads.waiting_count(state)
	if waiting == 0:
		return LocalText.message("NOTHING TO ANSWER")
	return LocalText.message("1 WAITING FOR YOUR ANSWER") if waiting == 1 else LocalText.message("%d WAITING FOR YOUR ANSWER") % waiting


func _row(list: VBoxContainer, thread: Dictionary, width: float) -> Button:
	## A typographic line under a rule (DESIGN.md: lists are lines, not boxes): the
	## sender's mark, the name and what waits or was said last.
	var sender: String = str(thread["sender"])
	var unread: bool = int(thread["unread"]) > 0
	var button: Button = CareerFifa.tile(Vector2(width, ROW_HEIGHT), UiTokens.PAPER_2)
	list.add_child(button)
	var rule: ColorRect = ColorRect.new()
	rule.color = UiTokens.RULE
	CareerFifa.place(button, rule, Vector2(0.0, ROW_HEIGHT - 1.0), Vector2(width, UiTokens.RULE_WIDTH))
	if unread:
		var bar: ColorRect = ColorRect.new()
		bar.color = UiTokens.INK  # unread; cream is the focus colour only
		CareerFifa.place(button, bar, Vector2.ZERO, Vector2(8.0, ROW_HEIGHT - 1.0))
	var mark: Vector2 = Vector2(72.0, ROW_HEIGHT - 24.0)
	CareerFifa.place(button, CareerStyle.sender_mark(sender, mark, hub.session.state), Vector2(20.0, 12.0), mark)
	var inset: float = 20.0 + mark.x + 16.0
	var waits: bool = not (thread["invite"] as Dictionary).is_empty()
	var name_width: float = width - inset - (132.0 if waits else 16.0)
	var name_label: Label = CareerFifa.body(LocalText.label(CareerCatalog.sender_label(sender)), UiTokens.CAPTION, UiTokens.INK if unread else UiTokens.INK_2, 700 if unread else 500)
	name_label.clip_text = true
	CareerFifa.place(button, name_label, Vector2(inset, 10.0), Vector2(name_width, 24.0))
	var last: Label = CareerFifa.body(CareerThreads.preview(thread), UiTokens.BODY, UiTokens.INK_2, 500)
	last.clip_text = true
	last.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(button, last, Vector2(inset, 36.0), Vector2(width - inset - 16.0, 30.0))
	if waits:
		CareerFifa.place(button, CareerFifa.tag("REPLY", UiTokens.PAPER_3, UiTokens.INK, UiTokens.CAPTION), Vector2(width - 116.0, 8.0))
	return button


func _office(tile: Control, box: Vector2) -> float:
	## The contract status and the two office buttons under the list; returns their top.
	var width: float = box.x - PAD * 2.0
	var top: float = box.y - 58.0 * 2.0 - 12.0 - PAD - 44.0
	var status: Label = CareerFifa.body(status_text(hub.session.state), UiTokens.CAPTION, UiTokens.INK_2, 700)
	status.clip_text = true
	CareerFifa.place(tile, status, Vector2(PAD, top + 8.0), Vector2(width, 24.0))
	var partners: Button = CareerFifa.option("ENDORSEMENTS & DEALS", CareerFifa.CYAN, width)
	var record: Button = CareerFifa.option("FIGHT RECORD", CareerFifa.CYAN, width)
	CareerFifa.place(tile, partners, Vector2(PAD, top + 44.0), Vector2(width, 58.0))
	CareerFifa.place(tile, record, Vector2(PAD, top + 44.0 + 70.0), Vector2(width, 58.0))
	partners.pressed.connect(func() -> void: hub.open_modal(CareerPartnersModal.create(hub)))
	record.pressed.connect(func() -> void: hub.open_modal(CareerRecordModal.create(hub)))
	office_buttons.append_array([partners, record])
	for button: Button in office_buttons:
		button.focus_entered.connect(_show_prompts)
	return top


static func status_text(state: CareerState) -> String:
	## "NAME · FREE AGENT", "UFC BJJ EXCLUSIVE · 3 FIGHTS LEFT", "FLOGRAPPLING EXCLUSIVE · 9 MONTHS LEFT"
	if state.is_free_agent():
		return LocalText.message("%s · FREE AGENT") % state.athlete_label()
	var deal: Dictionary = state.active_contract
	if deal.has("months_left"):
		return LocalText.message("%s EXCLUSIVE · %s LEFT") % [deal["org"], LocalText.months(int(deal["months_left"]))]
	return LocalText.message("%s EXCLUSIVE · %d FIGHTS LEFT") % [deal["org"], int(deal.get("fights_left", 0))]


func _open(index: int, animate: bool) -> void:
	## The conversation follows the cursor.
	if index < 0 or index >= threads.size():
		conversation.show_thread({}, hub.session.state, false)
		return
	var sender: String = str(threads[index]["sender"])
	if animate and sender == open_sender and conversation.sender == sender:
		_show_prompts()
		return
	open_sender = sender
	conversation.show_thread(threads[index], hub.session.state, animate)
	_show_prompts()


func _show_prompts() -> void:
	hub.footer_label.text = prompts()


func _on_revealed(sender: String) -> void:
	## What was shown is read: the row loses its mark at the next refresh.
	if sender.is_empty() or CareerThreads.unread_count(hub.session.state) == CareerThreads.waiting_count(hub.session.state):
		return
	CareerThreads.mark_read(hub.session.state, sender)
	hub.session.save()
	hub.header.refresh(hub.session.state, hub.active_tab)


func _press(index: int) -> void:
	## ✕ on a row: skip the typing, then go to the replies, or open the cover.
	if conversation.typing:
		conversation.finish_typing()
	if not conversation.reply_buttons.is_empty():
		conversation.reply_buttons[0].grab_focus()
		_show_prompts()
	elif not conversation.cover.is_empty():
		hub.open_modal(CareerCoverModal.create(hub, conversation.cover))


func _answer(invite_id: String, first: bool) -> void:
	CareerMedia.resolve_invite(hub.session.state, invite_id, first)
	hub.session.save()
	hub.refresh_all()
	focus_default()


func _link_focus() -> void:
	var rows: Array[Button] = thread_buttons + office_buttons
	for index: int in range(rows.size()):
		var up: Control = rows[maxi(0, index - 1)]
		var down: Control = rows[mini(rows.size() - 1, index + 1)]
		CareerCentralTab._neighbours(rows[index], up, down, null, null)
