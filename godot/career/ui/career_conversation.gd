class_name CareerConversation
extends Control
## One conversation of the OFFICE messages (CareerThreads): who writes on top, the
## exchange in balloons (theirs on the left, the athlete's on the right) and, while
## a message waits for an answer, the two ready replies at the bottom. A message
## not seen yet arrives after the sender "types" for TYPING_SEC (operator
## 16/12/2026: "com digitação de quem contacta (...)"); with Reduce motion it is
## there at once. Designed inside DESIGN.md with the Hallmark app-screen rules: one
## surface, lines and balloons without nested cards, cream only on the focused reply.
## Example:
##   var talk: CareerConversation = CareerConversation.create(Vector2(1100, 840), profile)
##   talk.show_thread(CareerThreads.all(state)[0], state, true)

signal answered(invite_id: String, first: bool)
## The typing ended and the new messages are on screen.
signal revealed(sender: String)

const SCROLL_PX_PER_SEC: float = 900.0
const SCROLL_DEADZONE: float = 0.25
const TYPING_SEC: float = 1.0
const TYPING_FRAMES: PackedStringArray = [".", "..", "..."]
const PAD: float = 24.0
const HEADER_HEIGHT: float = 96.0
const REPLY_HEIGHT: float = 96.0
const BALLOON_SHARE: float = 0.72
const COVER_HEIGHT: float = 300.0

var profile: CafProfile
var sender: String = ""
var invite: Dictionary = {}
var reply_buttons: Array[Button] = []
var typing: bool = false
## The newest cover of the open conversation ({} = none): ✕ opens it large.
var cover: Dictionary = {}
var scroll: ScrollContainer
## "RS" at the top right of the header, only while the conversation rolls.
var _roll_hint: RichTextLabel
var _list: VBoxContainer
var _typing_label: Label
var _typing_time: float = 0.0
var _held: Array[Control] = []
var _settle_frames: int = 0


static func create(panel_size: Vector2, athlete: CafProfile) -> CareerConversation:
	var talk: CareerConversation = CareerConversation.new()
	talk.add_to_group(PhonePad.FULL_CONTROLS)
	talk.name = "Conversation"
	talk.profile = athlete
	talk.size = panel_size
	talk.custom_minimum_size = panel_size
	talk.clip_contents = true
	return talk


func show_thread(thread: Dictionary, state: CareerState, animate: bool) -> void:
	## Draws the conversation. `animate`: the messages not read yet come after the
	## typing balloon.
	_clear()
	sender = str(thread.get("sender", ""))
	invite = thread.get("invite", {})
	add_child(CareerFifa.panel(size, UiTokens.PAPER_2))
	if sender.is_empty():
		_empty()
		return
	_header(state)
	_build_list()
	var fresh: bool = animate and not UiTokens.reduce_motion()
	for post: Dictionary in thread["messages"]:
		_post(post, fresh and not bool(post.get("read", true)))
	if not invite.is_empty():
		_invite(state, fresh and not bool(invite.get("seen", false)))
	_replies()
	_start_typing()


func _clear() -> void:
	for child: Node in get_children():
		remove_child(child)
		child.queue_free()
	reply_buttons.clear()
	_held.clear()
	cover = {}
	typing = false
	_typing_label = null


func _empty() -> void:
	var text: String = "No messages yet. News, invitations and offers arrive after your events."
	CareerFifa.place(self, CareerFifa.wrap(text, UiTokens.BODY, UiTokens.INK_2, size.x - PAD * 2.0), Vector2(PAD, PAD))


func _header(state: CareerState) -> void:
	var who: Dictionary = CareerCatalog.sender(sender)
	var mark: Vector2 = Vector2(112.0, HEADER_HEIGHT - 32.0)
	CareerFifa.place(self, CareerStyle.sender_mark(sender, mark, state), Vector2(PAD, 16.0), mark)
	# The logo says the brand; beside it, who writes and what they do there (operator
	# 18/12/2026: the brand's name again after its logo was "redundante").
	var has_person: bool = who.has("person")
	var text_width: float = size.x - mark.x - PAD * 2.0 - 20.0
	var name_label: Label = CareerFifa.title(CareerCatalog.sender_label(sender), UiTokens.TITLE, UiTokens.INK)
	name_label.clip_text = true
	CareerFifa.place(self, name_label, Vector2(PAD + mark.x + 20.0, 14.0 if has_person else 26.0), Vector2(text_width, 40.0))
	if has_person:
		var role: Label = CareerFifa.body(str(who["role"]), UiTokens.CAPTION, UiTokens.INK_2, 500)
		role.clip_text = true
		CareerFifa.place(self, role, Vector2(PAD + mark.x + 20.0, 56.0), Vector2(text_width, 24.0))
	var rule: ColorRect = ColorRect.new()
	rule.color = UiTokens.RULE
	CareerFifa.place(self, rule, Vector2(0.0, HEADER_HEIGHT), Vector2(size.x, UiTokens.RULE_WIDTH))
	_roll_hint = CareerFifa.pad_prompt(["RS SCROLL"], 15)
	_roll_hint.visible = false
	CareerFifa.place(self, _roll_hint, Vector2(size.x - PAD - 150.0, HEADER_HEIGHT - 30.0), Vector2(150.0, 24.0))


func _build_list() -> void:
	scroll = ScrollContainer.new()
	scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	var bottom: float = REPLY_HEIGHT if not invite.is_empty() else PAD
	CareerFifa.place(self, scroll, Vector2(PAD, HEADER_HEIGHT + 16.0), Vector2(size.x - PAD * 2.0, size.y - HEADER_HEIGHT - 16.0 - bottom))
	_list = CareerFifa.column(14)
	_list.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	scroll.add_child(_list)


func _post(post: Dictionary, fresh: bool) -> void:
	var note: PackedStringArray = [CareerThreads.stamp_text(int(post.get("stamp", 0)))]
	var moved: int = int(post.get("followers", 0))
	if moved != 0:
		note.append(LocalText.message("%s FOLLOWERS") % CareerStyle.signed(moved))
	_hold(_balloon(str(post.get("text", "")), false, ", ".join(note), moved), fresh)
	if post.has("cover"):
		cover = post["cover"]
		_hold(_cover_line(post["cover"]), fresh)
	if post.has("reply"):
		_hold(_balloon(str(post["reply"]), true), fresh)


func _invite(state: CareerState, fresh: bool) -> void:
	var weeks: int = maxi(0, int(invite.get("expires_at", state.stamp())) - state.stamp())
	var note: String = LocalText.message("ANSWER THIS WEEK") if weeks <= 1 else LocalText.message("ANSWER WITHIN %d WEEKS") % weeks
	var text: String = "%s\n%s" % [LocalText.label(str(invite.get("title", ""))), str(invite.get("desc", ""))]
	_hold(_balloon(text, false, note), fresh)


func _hold(row: Control, fresh: bool) -> void:
	## A fresh message stays hidden until the typing ends.
	_list.add_child(row)
	if fresh:
		row.visible = false
		_held.append(row)


func _balloon(text: String, mine: bool, note: String = "", moved: int = 0) -> Control:
	## A message: theirs on a raised plate at the left, the athlete's outlined at the right.
	var width: float = (size.x - PAD * 2.0) * BALLOON_SHARE
	var row: VBoxContainer = CareerFifa.column(4)
	row.size_flags_horizontal = Control.SIZE_SHRINK_END if mine else Control.SIZE_SHRINK_BEGIN
	var plate: PanelContainer = PanelContainer.new()
	var fill: Color = UiTokens.PAPER if mine else UiTokens.PAPER_3
	plate.add_theme_stylebox_override("panel", UiTokens.box(fill, UiTokens.INK_2 if mine else UiTokens.RULE, UiTokens.RULE_WIDTH, 16.0))
	plate.add_child(CareerFifa.wrap(text, UiTokens.BODY, UiTokens.INK, width - 32.0))
	row.add_child(plate)
	if not note.is_empty():
		var ink: Color = UiTokens.MUTED if moved == 0 else (UiTokens.SUCCESS if moved > 0 else UiTokens.ERROR)
		var caption: Label = CareerFifa.body(note, UiTokens.CAPTION, ink, 500)
		caption.add_theme_font_override("font", UiTokens.figure_font(500))
		row.add_child(caption)
	return row


func _cover_line(data: Dictionary) -> Control:
	## The cover itself, small, in the conversation (✕ on the conversation opens it).
	var row: HBoxContainer = CareerFifa.row(16)
	row.add_child(MagazineCover.create(data, profile, COVER_HEIGHT))
	var prompt: RichTextLabel = CareerFifa.glyph_text("✕ SEE THE COVER", UiTokens.CAPTION, UiTokens.INK_2, 700, false)
	prompt.size_flags_vertical = Control.SIZE_SHRINK_END
	row.add_child(prompt)
	return row


func _replies() -> void:
	if invite.is_empty():
		return
	var width: float = (size.x - PAD * 2.0 - 16.0) * 0.5
	for index: int in range(2):
		var label: String = str(invite.get("a_label" if index == 0 else "b_label", ""))
		var button: Button = CareerFifa.option(label, CareerFifa.CYAN, width)
		button.clip_text = true
		CareerFifa.place(self, button, Vector2(PAD + index * (width + 16.0), size.y - REPLY_HEIGHT + 18.0), Vector2(width, 58.0))
		button.pressed.connect(_answer.bind(index == 0))
		reply_buttons.append(button)
	for index: int in range(2):
		var other: Button = reply_buttons[1 - index]
		reply_buttons[index].set_focus_neighbor(SIDE_RIGHT if index == 0 else SIDE_LEFT, reply_buttons[index].get_path_to(other))
		for side: Side in [SIDE_TOP, SIDE_BOTTOM]:
			reply_buttons[index].set_focus_neighbor(side, reply_buttons[index].get_path_to(reply_buttons[index]))


func _answer(first: bool) -> void:
	if not typing:
		answered.emit(str(invite["id"]), first)


func _start_typing() -> void:
	_settle_frames = 3
	if _held.is_empty():
		revealed.emit(sender)
		return
	typing = true
	_typing_time = 0.0
	_typing_label = CareerFifa.title(TYPING_FRAMES[0], UiTokens.TITLE, UiTokens.INK_2)
	var plate: PanelContainer = PanelContainer.new()
	plate.name = "Typing"
	plate.size_flags_horizontal = Control.SIZE_SHRINK_BEGIN
	plate.custom_minimum_size = Vector2(84.0, 0.0)
	plate.add_theme_stylebox_override("panel", UiTokens.box(UiTokens.PAPER_3, UiTokens.RULE, UiTokens.RULE_WIDTH, 16.0))
	plate.add_child(_typing_label)
	_list.add_child(plate)
	for button: Button in reply_buttons:
		button.disabled = true


func roll(stick_y: float, delta: float) -> void:
	## RS up and down rolls a conversation longer than its panel (operator 18/12/2026:
	## "nas conversas com mais de uma mensagem, deixe eu rolar elas com RS").
	## Example: talk.roll(-1.0, 0.1) -> SCROLL_PX_PER_SEC / 10 px toward the older messages
	if is_instance_valid(scroll) and absf(stick_y) >= SCROLL_DEADZONE:
		scroll.scroll_vertical += int(stick_y * SCROLL_PX_PER_SEC * delta)


func rolls() -> bool:
	## There is more conversation than fits.
	return is_instance_valid(scroll) and scroll.get_v_scroll_bar().max_value > scroll.size.y + 1.0


func _process(delta: float) -> void:
	if _settle_frames > 0 and is_instance_valid(scroll):
		# The list is laid out a frame after it is built: keep the newest message in view.
		_settle_frames -= 1
		scroll.scroll_vertical = int(scroll.get_v_scroll_bar().max_value)
		if _settle_frames == 0 and is_instance_valid(_roll_hint):
			_roll_hint.visible = rolls()
	elif is_visible_in_tree():
		roll(PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y).y, delta)
	if not typing:
		return
	_typing_time += delta
	_typing_label.text = TYPING_FRAMES[int(_typing_time / TYPING_SEC * 6.0) % TYPING_FRAMES.size()]
	if _typing_time >= TYPING_SEC:
		finish_typing()


func finish_typing() -> void:
	## Shows what was being typed (the timer's end, or ✕ to skip it).
	if not typing:
		return
	typing = false
	_typing_label.get_parent().queue_free()
	_typing_label = null
	for row: Control in _held:
		row.visible = true
	_held.clear()
	for button: Button in reply_buttons:
		button.disabled = false
	_settle_frames = 3
	if not invite.is_empty():
		invite["seen"] = true
	revealed.emit(sender)
