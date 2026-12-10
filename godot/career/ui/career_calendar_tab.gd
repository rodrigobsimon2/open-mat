class_name CareerCalendarTab
extends CareerTab
## CALENDAR (spec v2 §3.3 / UX §2.3), 66% | 34%:
## - the month as a FIFA 21 grid of 7 x 4 days on a graphite panel: camp days
##   dark slate, planned recovery deep green with a neon caption, event days
##   light plates with the org's logo and a strip in its colour (operator,
##   30/11/2026: the blue cells fought the IBJJF and ADCC logos, and the UFC
##   BJJ mark uses its light-plate variant). The career runs a week at a time,
##   so an event of week n sits on that week's Saturday (CareerEvent.week);
## - the inspector: the hero picture, the organization badge, DIVISION,
##   RULESET, ENTRY / PURSE and STATUS of the day under the cursor, and the
##   REGISTER / UNREGISTER call. ✕ on an event registers (away events ask for
##   the travel, CareerTravelModal) or unregisters; L2 / R2 change the month.
## Event and camp photographs follow the selected day (UFC BJJ events: the
## operator's Fuji-mat photo). Opening the tab lands on the current week
## (operator, 30/11/2026): the cursor on its Monday, a white frame around its
## row and a THIS WEEK tag by the month (TODAY · W n MONTH on other months).
## Example: calendar.month_step(1)

const MONTHS_AHEAD: int = 12
const COLUMNS: int = 7
const WEEKS: int = 4
const WEEKDAYS: PackedStringArray = ["MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"]
const EVENT_WEEKDAY: int = 6
const MONTHS: PackedStringArray = [
	"JANUARY", "FEBRUARY", "MARCH", "APRIL", "MAY", "JUNE", "JULY", "AUGUST", "SEPTEMBER",
	"OCTOBER", "NOVEMBER", "DECEMBER",
]
const PANEL_FROM: Color = Color("#1C2029")
const PANEL_TO: Color = Color("#12151C")
const CAMP_FILL: Color = UiTokens.PAPER_3
const REST_FILL: Color = Color("#1d3a2c")  # rest days: a green-tinted desk (SUCCESS caption)
const EVENT_FILL: Color = Color("#EEF0F4")
const SPONSOR_FILL: Color = Color("#EBDDFA")
const EVENT_STRIP: float = 7.0
const INSPECTOR_FILL: Color = UiTokens.PAPER_2
const WEEK_FRAME: Color = Color(UiTokens.INK, 0.9)

var view_year: int = 0
var view_month: int = 0
var month_label: Label
var day_buttons: Array[Button] = []
var event_buttons: Array[Button] = []
var focused_event: CareerCalendar.CareerEvent = null
var focused_day: int = 1
var register_button: Button
var week_frame: Panel
var today_tag: Control
var _inspector: Control
var _events_by_day: Dictionary = {}
var _sponsors_by_day: Dictionary = {}


func build() -> void:
	pass


func refresh() -> void:
	var state: CareerState = hub.session.state
	if view_month == 0 or _before_today(view_year, view_month):
		view_year = state.year
		view_month = state.month
	var keep: int = focused_day
	clear()
	day_buttons.clear()
	event_buttons.clear()
	_schedule_cells(state)
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [0.66, 0.34])
	_grid(Rect2(0.0, 0.0, columns[0], size.y))
	_inspector = CareerFifa.panel(Vector2(columns[1], size.y), INSPECTOR_FILL)
	CareerFifa.place(self, _inspector, Vector2(columns[0] + CareerFifa.GAP, 0.0))
	show_day(keep)


func _schedule_cells(state: CareerState) -> void:
	_events_by_day.clear()
	_sponsors_by_day.clear()
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(view_year, view_month):
		var day: int = day_of(event)
		while _events_by_day.has(day):
			day += 1  # two events on one weekend: Saturday and Sunday (Friday may hold a brand)
		_events_by_day[day] = event
	if viewing_today():
		for call: Dictionary in CareerSponsorAgenda.month_plan(state):
			_sponsors_by_day[int(call["day"])] = call


func entered() -> void:
	## Back to today: the current month with the cursor on this week's Monday.
	var state: CareerState = hub.session.state
	view_year = state.year
	view_month = state.month
	focused_day = (state.week - 1) * COLUMNS + 1


func viewing_today() -> bool:
	var state: CareerState = hub.session.state
	return view_year == state.year and view_month == state.month


func _before_today(year: int, month: int) -> bool:
	var state: CareerState = hub.session.state
	return year * 12 + month < state.year * 12 + state.month


static func day_of(event: CareerCalendar.CareerEvent) -> int:
	## Day of the 28-day grid: the Saturday of the event's week.
	return (event.week - 1) * COLUMNS + EVENT_WEEKDAY


func _day_shown(event: CareerCalendar.CareerEvent) -> int:
	for day: int in _events_by_day:
		if (_events_by_day[day] as CareerCalendar.CareerEvent).id == event.id:
			return day
	return day_of(event)


func _planned_action(day: int) -> String:
	var state: CareerState = hub.session.state
	var week: int = (day - 1) / COLUMNS + 1
	if not viewing_today() or state.week != week:
		return ""
	return state.slots[CareerState.slot_for_weekday((day - 1) % COLUMNS)]


func _recovery_day(day: int) -> bool:
	return _planned_action(day) in ["rest", "physio"]


func focus_default() -> void:
	var index: int = clampi(focused_day - 1, 0, day_buttons.size() - 1)
	if not day_buttons.is_empty():
		day_buttons[index].grab_focus()


func focus_event(event: CareerCalendar.CareerEvent) -> void:
	## Open the event's month with the cursor on it (CENTRAL > NEXT EVENT).
	view_year = event.year
	view_month = event.month
	refresh()
	focused_day = _day_shown(event)
	show_day(focused_day)
	focus_default()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ SELECT", "L2 R2 MONTH")


func month_step(step: int) -> void:
	var index: int = view_year * 12 + view_month - 1 + step
	var state: CareerState = hub.session.state
	# From the current month to a season ahead (there is nothing to plan later).
	var today: int = state.year * 12 + state.month - 1
	index = clampi(index, today, today + MONTHS_AHEAD)
	view_year = index / 12
	view_month = index % 12 + 1
	refresh()
	focus_default()


func _grid(rect: Rect2) -> void:
	var panel: Control = CareerFifa.panel(rect.size, PANEL_FROM)
	CareerFifa.place(self, panel, rect.position)
	CareerFifa.gradient(panel, Rect2(Vector2.ZERO, rect.size), PANEL_FROM, PANEL_TO, 135.0)
	month_label = CareerFifa.title("%s %d" % [LocalText.message(MONTHS[view_month - 1]), view_year], 46, UiTokens.INK)
	CareerFifa.place(panel, month_label, Vector2(24.0, 16.0))
	_legend(panel, rect)
	var cell_width: float = (rect.size.x - 48.0 - CareerFifa.GAP * (COLUMNS - 1)) / COLUMNS
	var top: float = 104.0
	var cell_height: float = (rect.size.y - top - 20.0 - CareerFifa.GAP * (WEEKS - 1)) / WEEKS
	for column: int in range(COLUMNS):
		CareerFifa.place(panel, CareerFifa.title(WEEKDAYS[column], 17, Color(UiTokens.INK, 0.7), 700), Vector2(24.0 + column * (cell_width + CareerFifa.GAP), top - 26.0))
	for day: int in range(1, COLUMNS * WEEKS + 1):
		var at: Vector2 = Vector2(24.0 + ((day - 1) % COLUMNS) * (cell_width + CareerFifa.GAP), top + ((day - 1) / COLUMNS) * (cell_height + CareerFifa.GAP))
		day_buttons.append(_cell(panel, day, Rect2(at, Vector2(cell_width, cell_height))))
	_link_grid()
	_mark_today(panel, top, cell_width, cell_height)


func _mark_today(panel: Control, top: float, cell_width: float, cell_height: float) -> void:
	## THIS WEEK by the month title, and a white frame around the week's row
	## (white: cyan is only the D-pad focus).
	var state: CareerState = hub.session.state
	var text: String = LocalText.message("THIS WEEK · W%d") % state.week
	if not viewing_today():
		text = LocalText.message("TODAY · W%d %s") % [state.week, LocalText.message(CareerCalendar.month_name(state.month))]
	today_tag = CareerFifa.tag(text, UiTokens.PAPER_3, UiTokens.INK, 18)
	var title_width: float = month_label.get_minimum_size().x
	CareerFifa.place(panel, today_tag, Vector2(24.0 + title_width + 18.0, 30.0))
	week_frame = null
	if not viewing_today():
		return
	var row: float = top + (state.week - 1) * (cell_height + CareerFifa.GAP)
	var outset: float = CareerFifa.GAP * 0.5
	week_frame = Panel.new()
	week_frame.name = "ThisWeekFrame"
	week_frame.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = CareerFifa.flat(Color.TRANSPARENT, WEEK_FRAME, 3)
	week_frame.add_theme_stylebox_override("panel", style)
	var width: float = COLUMNS * cell_width + (COLUMNS - 1) * CareerFifa.GAP
	CareerFifa.place(panel, week_frame, Vector2(24.0 - outset, row - outset), Vector2(width + outset * 2.0, cell_height + outset * 2.0))


func _legend(panel: Control, rect: Rect2) -> void:
	var legend: HBoxContainer = CareerFifa.row(14)
	for pair: Array in [[REST_FILL, "REST DAY"], [CAMP_FILL, "TRAINING"], [EVENT_FILL, "COMPETITION"], [SPONSOR_FILL, "BRAND"]]:
		var swatch: ColorRect = ColorRect.new()
		swatch.color = pair[0]
		swatch.custom_minimum_size = Vector2(16.0, 16.0)
		swatch.size_flags_vertical = Control.SIZE_SHRINK_CENTER
		legend.add_child(swatch)
		legend.add_child(CareerFifa.title(LocalText.message(str(pair[1])), 18, UiTokens.INK, 700))
	panel.add_child(legend)
	legend.position = Vector2(rect.size.x - legend.get_combined_minimum_size().x - 24.0, 28.0)


func _cell(panel: Control, day: int, rect: Rect2) -> Button:
	var event: CareerCalendar.CareerEvent = _events_by_day.get(day) as CareerCalendar.CareerEvent
	var sponsor: Dictionary = _sponsors_by_day.get(day, {})
	var booked_day: bool = event != null or not sponsor.is_empty()
	var recovery: bool = _recovery_day(day)
	var fill: Color = (EVENT_FILL if event != null else SPONSOR_FILL) if booked_day else (REST_FILL if recovery else CAMP_FILL)
	var ink: Color = UiTokens.ACCENT_INK if booked_day else UiTokens.INK  # booked days sit on a light plate (logos)
	var caption_ink: Color = ink if booked_day else (CareerFifa.NEON if recovery else CareerFifa.MUTED_LIGHT)
	var button: Button = CareerFifa.tile(rect.size, fill)
	CareerFifa.place(panel, button, rect.position, rect.size)
	CareerFifa.place(button, CareerFifa.title(str(day), 30, ink), Vector2(10.0, 6.0))
	var caption: String = "REST DAY" if recovery else "TRAINING"
	if booked_day:
		caption = _cell_booking(button, rect.size, event, sponsor)
	var label: Label = CareerFifa.title(LocalText.message(caption), 15, caption_ink, 700)
	label.clip_text = true
	var caption_y: float = rect.size.y - (32.0 if booked_day else 26.0)
	CareerFifa.place(button, label, Vector2(10.0, caption_y), Vector2(rect.size.x - 16.0, 20.0))
	var registered: bool = event != null and hub.session.state.registrations.has(event.id)
	if registered or sponsor.get("status") == "COMPLETED":
		CareerFifa.place(button, CareerFifa.tag("✓", UiTokens.PAPER, UiTokens.INK, 14), Vector2(rect.size.x - 30.0, 8.0))
	button.focus_entered.connect(show_day.bind(day))
	button.pressed.connect(_on_day_pressed.bind(day))
	if event != null:
		event_buttons.append(button)
	return button


func _cell_booking(button: Button, cell: Vector2, event: CareerCalendar.CareerEvent, sponsor: Dictionary) -> String:
	var mark_size: Vector2 = Vector2(cell.x - 24.0, cell.y - 92.0)
	var mark: Control
	var strip: ColorRect = ColorRect.new()
	strip.mouse_filter = Control.MOUSE_FILTER_IGNORE
	if event != null:
		mark = CareerStyle.org_mark(event.org, mark_size, true)
		strip.color = CareerCatalog.ORGS.get(event.org, {}).get("color", CareerFifa.GRAPHITE)
	else:
		mark = CareerStyle.sponsor_mark(str(sponsor["sponsor"]), mark_size)
		strip.color = UiTokens.INK_2  # sponsor duty: neutral rule, red/blue are the corners
	CareerFifa.place(button, mark, Vector2(12.0, 44.0), mark_size)
	CareerFifa.place(button, strip, Vector2(0.0, cell.y - EVENT_STRIP), Vector2(cell.x, EVENT_STRIP))
	return event_line(event) if event != null else str(CareerSponsorship.CALLS[sponsor["call"]]["title"])


static func event_line(event: CareerCalendar.CareerEvent) -> String:
	## Short caption of an event cell, with the city if needed.
	var name: String = event.name.replace("INTERNATIONAL ", "").replace("IBJJF ", "")
	var city: String = event.city
	return name if city.to_upper() in name.to_upper() else "%s · %s" % [name, city]


func _link_grid() -> void:
	for index: int in range(day_buttons.size()):
		var column: int = index % COLUMNS
		var up: int = index - COLUMNS if index >= COLUMNS else index
		var down: int = index + COLUMNS if index + COLUMNS < day_buttons.size() else index
		var left: int = index - 1 if column > 0 else index
		var right: int = index + 1 if column < COLUMNS - 1 else index
		CareerCentralTab._neighbours(day_buttons[index], day_buttons[up], day_buttons[down], day_buttons[left], day_buttons[right])


static func hero_photo(event: CareerCalendar.CareerEvent, rest: bool) -> Array:
	## [file in assets/career/backgrounds, focal point] of the inspector's photo.
	## Operator 04/12/2026: IBJJF events show the no-gi match on the blue mat and
	## ADCC events the Fabricio Andrey photo that IBJJF used until then.
	## hero_photo(null, true) -> ["fabricio-andrey.jpg", Vector2(0.38, 0.36)]
	if event == null:
		if rest:
			return ["fabricio-andrey.jpg", Vector2(0.38, 0.36)]
		return ["lachlan-giles-teaching.jpg", Vector2(0.75, 0.77)]
	match event.org:
		"IBJJF":
			return ["ibjjf-nogi-match.jpg", Vector2(0.45, 0.42)]
		"UFC BJJ":
			return ["ufc-bjj-event.jpg", Vector2(0.5, 0.6)]
	return ["fabricio-andrey.jpg", Vector2(0.38, 0.36)]


func show_day(day: int) -> void:
	## Fill the inspector with the day under the cursor.
	focused_day = clampi(day, 1, COLUMNS * WEEKS)
	focused_event = _events_by_day.get(focused_day) as CareerCalendar.CareerEvent
	register_button = null
	for child: Node in _inspector.get_children():
		_inspector.remove_child(child)
		child.queue_free()
	var width: float = _inspector.size.x
	var hero: float = _inspector.size.y * 0.39
	var picture: Array = hero_photo(focused_event, _recovery_day(focused_day))
	var sponsor: Dictionary = _sponsors_by_day.get(focused_day, {})
	if not sponsor.is_empty():
		picture = [CareerDecisionModal.SPONSOR_PHOTO, Vector2(0.5, 0.5)]
	var file: String = picture[0]
	var focal: Vector2 = picture[1]
	CareerFifa.photo(_inspector, file, Rect2(0.0, 0.0, width, hero), focal)
	CareerFifa.gradient(_inspector, Rect2(0.0, hero * 0.55, width, hero * 0.45), Color(INSPECTOR_FILL, 0.0), INSPECTOR_FILL, 180.0)
	if focused_event != null:
		_inspect_event(focused_event, width, hero)
	elif not sponsor.is_empty():
		_inspect_sponsor(sponsor, width, hero)
	else:
		_inspect_day(focused_day, width, hero)


func _inspect_event(event: CareerCalendar.CareerEvent, width: float, hero: float) -> void:
	CareerFifa.place(_inspector, CareerFifa.tag("%s · %s" % [event.org, CareerCentralTab.event_tier(event)], UiTokens.PAPER_3, UiTokens.INK, 18), Vector2(14.0, 14.0))
	var mark_size: Vector2 = Vector2(150.0, 90.0)
	CareerFifa.place(_inspector, CareerStyle.org_mark(event.org, mark_size), Vector2(width - mark_size.x - 16.0, hero - mark_size.y - 14.0), mark_size)
	var name: Label = CareerFifa.title(LocalText.proper(event.name), 34, UiTokens.INK)
	name.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	CareerFifa.place(_inspector, name, Vector2(24.0, hero + 6.0), Vector2(width - 48.0, 0.0))
	var stream: String = str(CareerCatalog.STREAMS.get(event.stream, {}).get("name", event.stream))
	CareerFifa.place(_inspector, CareerFifa.body(LocalText.message("Broadcast: %s · %s") % [stream, event.city], 15, UiTokens.INK_2, 700), Vector2(24.0, hero + 78.0))
	var reason: String = hub.session.register_block_reason(event)
	var rows: Array = [
		["DIVISION", LocalText.division(event.division(hub.session.profile))],
		["RULESET", event.rules_text],
		["ENTRY / PURSE", _money_line(event)],
		["WEAR", LocalText.message("-%d ENERGY · +%d FATIGUE / BOUT") % [CareerWeek.EVENT_ENERGY, CareerWeek.BOUT_FATIGUE]],
		["STATUS", "OPEN" if reason.is_empty() else reason],
	]
	_rows(rows, width, hero + 108.0)
	if reason == "FIGHT CONFIRMED":
		_call(reason, width, false)
		return
	var registered: bool = hub.session.state.registrations.has(event.id)
	# Feedback lives here, not in a toast (operator 30/11/2026).
	var fight_week: bool = registered and hub.session.fight_event() != null and hub.session.fight_event().id == event.id
	var call: String = "FIGHT WEEK · REGISTERED" if fight_week else ("UNREGISTER" if registered else ("REGISTER" if reason.is_empty() else reason))
	_call(call, width, (registered and not fight_week) or reason.is_empty())


func _inspect_sponsor(call: Dictionary, width: float, hero: float) -> void:
	var tag: Control = CareerFifa.tag(LocalText.message("SPONSOR"), SPONSOR_FILL, CareerFifa.GRAPHITE, 18)
	CareerFifa.place(_inspector, tag, Vector2(14.0, 14.0))
	var mark_size: Vector2 = Vector2(150.0, 76.0)
	var mark: Control = CareerStyle.sponsor_mark(str(call["sponsor"]), mark_size)
	CareerFifa.place(_inspector, mark, Vector2(width - mark_size.x - 16.0, hero - mark_size.y - 14.0), mark_size)
	var title: Label = CareerFifa.title(CareerSponsorship.call_title(call), 34, UiTokens.INK)
	title.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	CareerFifa.place(_inspector, title, Vector2(24.0, hero + 6.0), Vector2(width - 48.0, 0.0))
	var details: Label = CareerFifa.wrap(CareerSponsorship.call_description(call), 17, UiTokens.INK, width - 48.0)
	CareerFifa.place(_inspector, details, Vector2(24.0, hero + 84.0))
	var kind: String = str(call["call"])
	_rows([
		["PAYS", CareerSponsorship.reward_text(kind)],
		["WEAR", CareerSponsorship.cost_text(kind)],
		["BLOCK", CareerState.SLOT_TITLES[CareerSponsorAgenda.block_of(call)]],
		["STATUS", call["status"]],
	], width, hero + 156.0)
	if call["status"] == "PENDING":
		_call(LocalText.message("VIEW COMMITMENT"), width, true)


func _money_line(event: CareerCalendar.CareerEvent) -> String:
	if event.invite_only:
		return "INVITE ONLY · CONTRACT PURSE"
	var points: String = LocalText.message("%d★ RANK PTS") % event.stars if event.stars > 0 else LocalText.message("PRIZE PURSE")
	return LocalText.message("-%s ENTRY · %s") % [CareerStyle.money(event.fee), points]


func _inspect_day(day: int, width: float, hero: float) -> void:
	var rest: bool = _recovery_day(day)
	CareerFifa.place(_inspector, CareerFifa.tag("REST DAY" if rest else "CAMP DAY", UiTokens.SUCCESS if rest else UiTokens.PAPER_3, UiTokens.INK, 18), Vector2(14.0, 14.0))
	var weekday: String = WEEKDAYS[(day - 1) % COLUMNS]
	CareerFifa.place(_inspector, CareerFifa.title("%s %d %s" % [LocalText.message(weekday), day, LocalText.message(MONTHS[view_month - 1])], 40, UiTokens.INK), Vector2(24.0, hero + 6.0), Vector2(width - 48.0, 46.0))
	var state: CareerState = hub.session.state
	var week: int = (day - 1) / COLUMNS + 1
	var rows: Array = [["WEEK", "W%d · %s %d" % [week, LocalText.message(CareerCalendar.month_name(view_month)), view_year]]]
	var slot: int = CareerState.slot_for_weekday((day - 1) % COLUMNS)
	rows.append(["BLOCK", CareerState.SLOT_TITLES[slot]])
	var action_id: String = _planned_action(day)
	var active_week: bool = viewing_today() and week == state.week
	var plan: String = "FREE BLOCK" if active_week else "PLANNED ON THAT WEEK"
	if not action_id.is_empty():
		plan = str(CareerCatalog.action(action_id)["name"])
	rows.append(["PLAN", plan])
	_rows(rows, width, hero + 60.0)


func _rows(rows: Array, width: float, top: float) -> void:
	var stack: VBoxContainer = CareerFifa.column(0)
	for pair: Array in rows:
		var line: HBoxContainer = CareerFifa.row(10)
		line.custom_minimum_size = Vector2(width - 48.0, 40.0)
		var key: Label = CareerFifa.title(LocalText.message(str(pair[0])), 19, CareerFifa.MUTED_LIGHT, 700)
		key.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		key.size_flags_vertical = Control.SIZE_SHRINK_CENTER
		line.add_child(key)
		var value: Label = CareerFifa.title(LocalText.message(str(pair[1])), 19, UiTokens.INK, 700)
		value.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		value.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		value.size_flags_vertical = Control.SIZE_SHRINK_CENTER
		value.custom_minimum_size = Vector2((width - 48.0) * 0.68, 0.0)
		line.add_child(value)
		stack.add_child(line)
		var rule: ColorRect = ColorRect.new()
		rule.color = Color(UiTokens.INK, 0.12)
		rule.custom_minimum_size = Vector2(width - 48.0, 1.0)
		stack.add_child(rule)
	CareerFifa.place(_inspector, stack, Vector2(24.0, top))


func _call(text: String, width: float, enabled: bool) -> void:
	## What ✕ does on the focused day. It takes no focus, so it is dark at rest
	## (a cyan bar here read as a second cursor next to the focused cell).
	register_button = CareerFifa.tile(Vector2(width - 48.0, 58.0), CareerFifa.NAVY if enabled else CareerFifa.OVR_GREY)
	register_button.focus_mode = Control.FOCUS_NONE
	register_button.add_theme_stylebox_override("normal", CareerFifa.flat(CareerFifa.NAVY if enabled else CareerFifa.OVR_GREY, Color(UiTokens.INK, 0.55) if enabled else Color.TRANSPARENT, 2 if enabled else 0))
	var caption: RichTextLabel = CareerFifa.glyph_text(("✕ " if enabled else "") + LocalText.message(text), 24, UiTokens.INK, 800)
	caption.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	caption.fit_content = false
	CareerFifa.place(register_button, caption, Vector2.ZERO, Vector2(width - 48.0, 58.0))
	CareerFifa.place(_inspector, register_button, Vector2(24.0, _inspector.size.y - 82.0), Vector2(width - 48.0, 58.0))


func _on_day_pressed(day: int) -> void:
	var event: CareerCalendar.CareerEvent = _events_by_day.get(day) as CareerCalendar.CareerEvent
	if event != null:
		_on_register(event)
		return
	var call: Dictionary = _sponsors_by_day.get(day, {})
	if call.get("status") != "PENDING":
		return
	for invite: Dictionary in hub.session.state.invites:
		if invite["id"] == call["id"]:
			hub.open_modal(CareerDecisionModal.create(hub, invite))
			return


func _on_register(event: CareerCalendar.CareerEvent) -> void:
	focused_day = _day_shown(event)
	if hub.session.state.registrations.has(event.id):
		hub.session.unregister(event)  # refused in fight week (the call says so)
		hub.refresh_all()
		focus_default()
		return
	var reason: String = hub.session.register_block_reason(event)
	if not reason.is_empty():
		return
	if event.invite_only:
		if hub.session.register(event, "local"):
			hub.refresh_all()
			focus_default()
		return
	# Local events too: the entry fee and the event's wear show before paying.
	hub.open_modal(CareerTravelModal.create(hub, event))
