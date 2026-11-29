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
	var events: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in(view_year, view_month)
	var state: CareerState = hub.session.state
	for week: int in range(1, 5):
		var row: HBoxContainer = CareerStyle.hbox(10)
		row.custom_minimum_size.y = 168.0
		var current: bool = view_year == state.year and view_month == state.month and week == state.week
		var tag: Label = CareerStyle.label("WEEK %d%s" % [week, "\nNOW" if current else ""], 18, CareerStyle.AMBER if current else CareerStyle.MUTED, true)
		tag.custom_minimum_size = Vector2(90.0, 160.0)
		row.add_child(tag)
		for event: CareerCalendar.CareerEvent in events:
			if event.week == week:
				row.add_child(_event_card(event))
		_grid.add_child(row)


func _event_card(event: CareerCalendar.CareerEvent) -> Button:
	var button: Button = CareerStyle.card_button(Vector2(370.0, 160.0))
	var stack: VBoxContainer = CareerStyle.vbox(6)
	stack.position = Vector2(14.0, 10.0)
	stack.size = Vector2(342.0, 140.0)
	button.add_child(stack)
	stack.add_child(CareerStyle.org_mark(event.org, Vector2(110.0, 46.0)))
	stack.add_child(CareerStyle.wrap(event.name, 19, CareerStyle.TEXT, 342.0))
	var status: Array = status_of(event)
	stack.add_child(CareerBadge.tag(str(status[0]), status[1], Vector2(190.0, 26.0)))
	CareerStyle.ignore_mouse(button)
	button.focus_entered.connect(_inspect.bind(event))
	button.pressed.connect(_on_register.bind(event))
	event_buttons.append(button)
	return button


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
