class_name CareerFeedTab
extends CareerTab
## MATFEED (spec "composicao" §3.5): left 60% the scrolling timeline (outlet
## logo, outlet, how long ago, headline, hype tag) from BJJ Heroes, GracieMag,
## FloGrappling News, VF Comunica, Push Press BJJ clips...; right 40% INBOX &
## INVITES with deadlines; ✕ on an invite opens its two-answer decision card.
## The CREONTE seal repeats in the header while the tag is active.
## Example: hub.tabs[4].invite_buttons[0].pressed.emit()

var post_buttons: Array[Button] = []
var invite_buttons: Array[Button] = []
var _timeline: VBoxContainer
var _inbox: VBoxContainer
var _title_row: HBoxContainer


func build() -> void:
	var left_width: float = (size.x - 16.0) * 0.6
	var left: PanelContainer = CareerStyle.panel(Vector2(left_width, size.y))
	left.size = Vector2(left_width, size.y)
	add_child(left)
	var left_stack: VBoxContainer = CareerStyle.vbox(10)
	left.add_child(left_stack)
	_title_row = CareerStyle.hbox(16)
	left_stack.add_child(_title_row)
	var scroll: ScrollContainer = ScrollContainer.new()
	scroll.custom_minimum_size = Vector2(left_width - 36.0, size.y - 90.0)
	scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	scroll.follow_focus = true
	left_stack.add_child(scroll)
	_timeline = CareerStyle.vbox(10)
	scroll.add_child(_timeline)
	var right: PanelContainer = CareerStyle.panel(Vector2(size.x - left_width - 16.0, size.y))
	right.position = Vector2(left_width + 16.0, 0.0)
	right.size = Vector2(size.x - left_width - 16.0, size.y)
	add_child(right)
	_inbox = CareerStyle.vbox(12)
	right.add_child(_inbox)


func prompts() -> String:
	return "✕ OPEN INVITE    ↕ SCROLL FEED    ○ BACK    △ ADVANCE WEEK"


func refresh() -> void:
	for holder: Container in [_title_row, _timeline, _inbox]:
		for child: Node in holder.get_children():
			holder.remove_child(child)
			child.queue_free()
	var state: CareerState = hub.session.state
	var width: float = (size.x - 16.0) * 0.6 - 36.0
	_title_row.add_child(CareerStyle.header("MATFEED — GRAPPLING NEWS & SOCIAL · LIVE TIMELINE", CareerStyle.FOCUS, width - (250.0 if state.creonte_flag else 0.0)))
	if state.creonte_flag:
		_title_row.add_child(CareerBadge.tag("⚠ CREONTE", CareerStyle.ALERT, Vector2(230.0, 38.0)))
	post_buttons.clear()
	for post: Dictionary in state.feed:
		_timeline.add_child(_post(post, width - 20.0))
	_build_inbox()


func _post(post: Dictionary, width: float) -> Button:
	var button: Button = CareerStyle.card_button(Vector2(width, 112.0))
	var row: HBoxContainer = CareerStyle.hbox(16)
	row.position = Vector2(14.0, 10.0)
	row.size = Vector2(width - 28.0, 92.0)
	button.add_child(row)
	var outlet: Dictionary = CareerCatalog.OUTLETS.get(str(post["outlet"]), {"name": "FEED", "logo": ""})
	row.add_child(CareerStyle.logo(str(outlet["logo"]), Vector2(150.0, 70.0)))
	var text: VBoxContainer = CareerStyle.vbox(4)
	var meta: HBoxContainer = CareerStyle.hbox(14)
	meta.add_child(CareerStyle.label(str(outlet["name"]), 16, CareerStyle.TEXT, true))
	meta.add_child(CareerStyle.label(_ago(int(post["stamp"])), 15, CareerStyle.MUTED, true))
	if int(post["hype"]) != 0:
		meta.add_child(CareerStyle.label(CareerStyle.signed(int(post["hype"]), " HYPE"), 15, CareerStyle.GREEN if int(post["hype"]) > 0 else CareerStyle.ALERT, true))
	text.add_child(meta)
	text.add_child(CareerStyle.wrap(str(post["text"]), 18, CareerStyle.TEXT, width - 220.0))
	row.add_child(text)
	CareerStyle.ignore_mouse(button)
	post_buttons.append(button)
	return button


func _ago(stamp: int) -> String:
	var weeks: int = hub.session.state.stamp() - stamp
	if weeks <= 0:
		return "THIS WEEK"
	return "%dW AGO" % weeks


func _build_inbox() -> void:
	var state: CareerState = hub.session.state
	var width: float = (size.x - 16.0) * 0.4 - 36.0
	_inbox.add_child(CareerStyle.header("INBOX & INVITES · DECISIONS AFFECT HYPE", CareerStyle.BLUE, width))
	invite_buttons.clear()
	if state.invites.is_empty():
		_inbox.add_child(CareerStyle.wrap("No invites. Podcasts call from 400 hype; covers follow Grand Slam golds; sponsors watch your hype.", 17, CareerStyle.MUTED, width))
	for invite: Dictionary in state.invites:
		var button: Button = CareerStyle.card_button(Vector2(width, 120.0))
		var stack: VBoxContainer = CareerStyle.vbox(4)
		stack.position = Vector2(16.0, 10.0)
		stack.size = Vector2(width - 32.0, 100.0)
		button.add_child(stack)
		stack.add_child(CareerStyle.label(str(invite["title"]).to_upper(), 19, CareerStyle.TEXT, true))
		stack.add_child(CareerStyle.wrap(str(invite["desc"]), 15, CareerStyle.MUTED, width - 32.0))
		stack.add_child(CareerStyle.label("%d WK LEFT  ·  ✕ VIEW" % int(invite["weeks_left"]), 15, CareerStyle.AMBER, true))
		CareerStyle.ignore_mouse(button)
		button.pressed.connect(_open.bind(invite))
		_inbox.add_child(button)
		invite_buttons.append(button)


func _open(invite: Dictionary) -> void:
	hub.open_modal(CareerDecisionModal.create(hub, invite))


func focus_default() -> void:
	if not invite_buttons.is_empty():
		invite_buttons[0].grab_focus()
	elif not post_buttons.is_empty():
		post_buttons[0].grab_focus()
