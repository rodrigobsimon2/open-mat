class_name CareerCalendarTab
extends CareerTab
## CALENDAR (spec "composicao" §3.2): left 65% the month's four weeks with
## event cards (organization logo + status badge: OPEN, REGISTERED, INVITE
## ONLY, LOCKED, IN DEVELOPMENT, COMPLETED, PAST), L2 / R2 change month;
## right 35% the Event Inspector of the focused event: organization and
## stream logos, BoutRules summary, fee, ranking weight and the REGISTER
## button (or why not). Away events open the travel modal. □ opens the IBJJF
## ranking.
## Example: hub.tabs[1].month_step(1)

const LEFT_SHARE: float = 0.65
const GAP: float = 16.0

var view_year: int = CareerState.START_YEAR
var view_month: int = 1
var event_buttons: Array[Button] = []
var month_label: Label
var focused_event: CareerCalendar.CareerEvent = null
const WEEK_ROW_HEIGHT: float = 176.0
const WEEK_TAG_WIDTH: float = 96.0

var _grid: VBoxContainer
var _inspector: VBoxContainer
var _register: Button


func build() -> void:
	var left_width: float = (size.x - GAP) * LEFT_SHARE
	var left: PanelContainer = CareerStyle.panel(Vector2(left_width, size.y))
	left.size = Vector2(left_width, size.y)
	add_child(left)
	var left_stack: VBoxContainer = CareerStyle.vbox(10)
	left.add_child(left_stack)
	var title: HBoxContainer = CareerStyle.hbox(14)
	title.add_child(CareerStyle.label("L2", 18, CareerStyle.MUTED, true))
	month_label = CareerStyle.label("", 30, CareerStyle.TEXT, true)
	title.add_child(month_label)
	title.add_child(CareerStyle.label("R2", 18, CareerStyle.MUTED, true))
	var legend: Label = CareerStyle.label("   IBJJF · UFC BJJ · ADCC · ONE   ·   WEIGHT DIVISION ONLY (NO OPEN CLASS)", 16, CareerStyle.MUTED, true)
	title.add_child(legend)
	left_stack.add_child(title)
	_grid = CareerStyle.vbox(8)
	left_stack.add_child(_grid)
	var right: PanelContainer = CareerStyle.panel(Vector2(size.x - left_width - GAP, size.y))
	right.position = Vector2(left_width + GAP, 0.0)
	right.size = Vector2(size.x - left_width - GAP, size.y)
	add_child(right)
	_inspector = CareerStyle.vbox(12)
	right.add_child(_inspector)


func refresh() -> void:
	if view_year * 12 + view_month < hub.session.state.year * 12 + hub.session.state.month:
		view_year = hub.session.state.year
		view_month = hub.session.state.month
	month_label.text = "%s %d" % [CareerCalendar.month_name(view_month), view_year]
	_build_weeks()
	_inspect(focused_event if focused_event != null else _first_event())


func prompts() -> String:
	return "✕ REGISTER    L2 / R2 MONTH    △ ADVANCE WEEK    □ IBJJF RANKING"


func month_step(step: int) -> void:
	var index: int = view_year * 12 + (view_month - 1) + step
	var now: int = hub.session.state.year * 12 + hub.session.state.month - 1
	index = clampi(index, now, now + 23)
	view_year = index / 12
	view_month = index % 12 + 1
	focused_event = null
	refresh()
	focus_default()


func secondary() -> void:
	hub.open_modal(CareerRankingModal.create(hub))


func _first_event() -> CareerCalendar.CareerEvent:
	var events: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in(view_year, view_month)
	return events[0] if not events.is_empty() else null


func _build_weeks() -> void:
	for child: Node in _grid.get_children():
		_grid.remove_child(child)
		child.queue_free()
	event_buttons.clear()
	var state: CareerState = hub.session.state
	for week: int in range(1, 5):
		var row: HBoxContainer = CareerStyle.hbox(10)
		row.custom_minimum_size.y = WEEK_ROW_HEIGHT
		var current: bool = view_year == state.year and view_month == state.month and week == state.week
		var tag: Label = CareerStyle.label("WEEK %d%s" % [week, "\nNOW" if current else ""], 18, CareerStyle.AMBER if current else CareerStyle.MUTED, true)
		tag.custom_minimum_size = Vector2(WEEK_TAG_WIDTH, WEEK_ROW_HEIGHT)
		row.add_child(tag)
		var events: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in_week(view_year, view_month, week)
		var width: float = card_width(events.size())
		for event: CareerCalendar.CareerEvent in events:
			row.add_child(_event_card(event, width))
		if events.is_empty():
			row.add_child(_free_week(width, current))
		_grid.add_child(row)


func card_width(events_in_week: int) -> float:
	## The week's events share the whole row (it used to be one narrow column
	## with the rest of the panel empty).
	var available: float = (size.x - GAP) * LEFT_SHARE - WEEK_TAG_WIDTH - 36.0 - 10.0
	var count: int = maxi(events_in_week, 1)
	return (available - 10.0 * (count - 1)) / float(count)


func _free_week(width: float, current: bool) -> Control:
	var box: PanelContainer = CareerStyle.panel(Vector2(width, WEEK_ROW_HEIGHT - 8.0), Color(0.07, 0.085, 0.11, 0.55))
	var text: String = "NO EVENT THIS WEEK  ·  TRAIN, WORK OR RECOVER (HUB)" if current else "NO EVENT"
	var label: Label = CareerStyle.label(text, 17, CareerStyle.DIM, true)
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	box.add_child(label)
	return box


func _event_card(event: CareerCalendar.CareerEvent, width: float) -> Button:
	## [org mark] [name / city and stars / status tag] [stream mark]
	var button: Button = CareerStyle.card_button(Vector2(width, WEEK_ROW_HEIGHT - 8.0))
	var row: HBoxContainer = CareerStyle.hbox(18)
	row.position = Vector2(18.0, 14.0)
	row.size = Vector2(width - 36.0, WEEK_ROW_HEIGHT - 36.0)
	button.add_child(row)
	row.add_child(CareerStyle.org_mark(event.org, Vector2(150.0, 110.0)))
	var stack: VBoxContainer = CareerStyle.vbox(6)
	stack.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	stack.add_child(CareerStyle.wrap(event.name, 24, CareerStyle.TEXT, 120.0))
	stack.add_child(CareerStyle.label(event_line(event), 16, CareerStyle.MUTED, true))
	var status: Array = status_of(event)
	var tag: CareerBadge = CareerBadge.tag(str(status[0]), status[1], Vector2(230.0, 30.0))
	tag.size_flags_horizontal = Control.SIZE_SHRINK_BEGIN
	stack.add_child(tag)
	row.add_child(stack)
	if width > 700.0:
		row.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(170.0, 80.0)))
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(_inspect.bind(event))
	button.pressed.connect(_on_register.bind(event))
	event_buttons.append(button)
	return button


static func event_line(event: CareerCalendar.CareerEvent) -> String:
	## "ORLANDO · 1★ RANKING · 8 ATHLETES" under the event name.
	var parts: PackedStringArray = PackedStringArray([event.city.to_upper()])
	if event.stars > 0:
		parts.append("%d★ RANKING" % event.stars)
	parts.append("%d ATHLETES" % event.bracket_size if event.bracket_size > 2 else "SUPERFIGHT")
	return "  ·  ".join(parts)


func status_of(event: CareerCalendar.CareerEvent) -> Array:
	## [badge text, colour] for the event card.
	var reason: String = hub.session.register_block_reason(event)
	match reason:
		"":
			return ["OPEN · %s" % ("FREE" if event.fee == 0 else CareerStyle.money(event.fee)), CareerStyle.GREEN.darkened(0.2)]
		"REGISTERED":
			return ["REGISTERED", CareerStyle.BLUE]
		"COMPLETED":
			return ["COMPLETED", CareerStyle.DIM]
		"INVITE ONLY":
			return ["INVITE ONLY", Color("#7c3aed")]
		"LOCKED BY CONTRACT":
			return ["🔒 LOCKED", CareerStyle.ALERT]
		"RULESET IN DEVELOPMENT":
			return ["IN DEVELOPMENT", CareerStyle.DIM]
	return [reason, CareerStyle.AMBER.darkened(0.3)]


func _inspect(event: CareerCalendar.CareerEvent) -> void:
	focused_event = event
	for child: Node in _inspector.get_children():
		_inspector.remove_child(child)
		child.queue_free()
	var width: float = size.x * (1.0 - LEFT_SHARE) - 52.0
	_inspector.add_child(CareerStyle.header("EVENT INSPECTOR", CareerStyle.BLUE, width))
	if event == null:
		return
	var logos: HBoxContainer = CareerStyle.hbox(20)
	logos.add_child(CareerStyle.org_mark(event.org, Vector2(200.0, 90.0)))
	logos.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(170.0, 70.0)))
	_inspector.add_child(logos)
	_inspector.add_child(CareerStyle.wrap(event.name, 30, CareerStyle.TEXT, width))
	_inspector.add_child(CareerStyle.label("%s · %s %d · WEEK %d" % [event.city.to_upper(), CareerCalendar.month_name(event.month), event.year, event.week], 18, CareerStyle.MUTED, true))
	_inspector.add_child(CareerStyle.label("STREAM: %s" % CareerCatalog.STREAMS[event.stream]["name"], 18, CareerStyle.TEXT, true))
	_inspector.add_child(CareerStyle.wrap("RULES: " + event.rules_text, 18, CareerStyle.TEXT, width))
	var format: String = "BRACKET: %d ATHLETES" % event.bracket_size if event.bracket_size > 1 else "SINGLE BOUT · MAIN CARD"
	_inspector.add_child(CareerStyle.label(format, 18, CareerStyle.MUTED, true))
	if event.stars > 0:
		_inspector.add_child(CareerStyle.label("IBJJF RANKING: %d★  ·  GOLD = %d PTS" % [event.stars, IbjjfRanking.points(1, event.stars, 0)], 18, CareerStyle.GOLD, true))
	_inspector.add_child(CareerStyle.label("ENTRY FEE: %s" % ("—" if event.invite_only else CareerStyle.money(event.fee)), 22, CareerStyle.TEXT, true))
	var reason: String = hub.session.register_block_reason(event)
	_register = CareerStyle.action_button("✕  REGISTER" if reason.is_empty() else reason, CareerStyle.FOCUS if reason.is_empty() else CareerStyle.DIM, width)
	_register.focus_mode = Control.FOCUS_NONE
	_inspector.add_child(_register)


func _on_register(event: CareerCalendar.CareerEvent) -> void:
	var reason: String = hub.session.register_block_reason(event)
	if not reason.is_empty():
		hub.toast(reason)
		return
	if event.local() or event.invite_only:
		if hub.session.register(event, "local"):
			hub.toast("REGISTERED · %s" % event.name)
			hub.refresh_all()
			focus_default()
		return
	hub.open_modal(CareerTravelModal.create(hub, event))
