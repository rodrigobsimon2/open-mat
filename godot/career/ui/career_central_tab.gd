class_name CareerCentralTab
extends CareerTab
## CENTRAL, the hub (spec v2 §3.1 / UX §2.1), two columns 48% | 52%:
## - left: ADVANCE (33%: WEEK n | MON YYYY and the Mon-Fri strip; ✕ runs the
##   week, FIGHT DAY in an event week; △ skips the weeks to the registered event),
##   then NOTIFICATIONS (unread posts and
##   invites, ✕ OFFICE) and RANKING (#n IBJJF · pts, ✕ RANKING);
## - right: NEXT EVENT (65%: the registered event, or the next one open;
##   ✕ CALENDAR) and the red TRAINING banner (35%, ✕ TRAINING).
## Photos: john-danaher-gordon-ryan, ibjjf-medals, nogi-tournament, nogi-training.
## Example: (hub.tabs[0] as CareerCentralTab).advance_tile.pressed.emit()

const DAYS: PackedStringArray = ["Mon", "Tue", "Wed", "Thu", "Fri"]

var advance_tile: Button
var notifications_tile: Button
var ranking_tile: Button
var event_tile: Button
var training_tile: Button


func build() -> void:
	pass


func refresh() -> void:
	clear()
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [0.48, 0.52])
	var left: PackedFloat32Array = CareerFifa.split(size.y, [0.33, 0.67])
	var right: PackedFloat32Array = CareerFifa.split(size.y, [0.65, 0.35])
	var bottom: PackedFloat32Array = CareerFifa.split(columns[0], [0.5, 0.5])
	var right_x: float = columns[0] + CareerFifa.GAP
	advance_tile = _advance(Rect2(0.0, 0.0, columns[0], left[0]))
	var low_y: float = left[0] + CareerFifa.GAP
	notifications_tile = _notifications(Rect2(0.0, low_y, bottom[0], left[1]))
	ranking_tile = _ranking(Rect2(bottom[0] + CareerFifa.GAP, low_y, bottom[1], left[1]))
	event_tile = _next_event(Rect2(right_x, 0.0, columns[1], right[0]))
	training_tile = _training(Rect2(right_x, right[0] + CareerFifa.GAP, columns[1], right[1]))
	_link_focus()


func focus_default() -> void:
	if advance_tile != null:
		advance_tile.grab_focus()


func prompts() -> String:
	var reason: String = hub.session.skip_stop_reason()
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ SELECT", "", "△ SKIP TO EVENT" if reason.is_empty() else "△ MESSAGES")


func tertiary() -> void:
	## △ skips to the event while nothing needs the athlete, else opens the messages.
	if hub.session.skip_stop_reason().is_empty():
		hub.skip_to_event()
	else:
		super.tertiary()


func _tile(rect: Rect2, fill: Color) -> Button:
	var button: Button = CareerFifa.tile(rect.size, fill)
	CareerFifa.place(self, button, rect.position, rect.size)
	return button


func _advance(rect: Rect2) -> Button:
	var state: CareerState = hub.session.state
	var fight: CareerCalendar.CareerEvent = hub.session.fight_event()
	var tile: Button = _tile(rect, UiTokens.PAPER_2)
	var title: String = {"FIGHT DAY": "GO TO THE ARENA", "RUN CAMP": "RUN CAMP"}.get(hub.session.advance_action(), "ADVANCE")
	CareerFifa.place(tile, CareerFifa.title(title, 44, CareerFifa.CRIMSON), Vector2(24.0, 16.0))
	var date: HBoxContainer = CareerFifa.row(10)
	date.alignment = BoxContainer.ALIGNMENT_END
	date.add_child(CareerFifa.title(LocalText.message("WEEK %d") % state.week, 28, CareerFifa.CRIMSON))
	date.add_child(CareerFifa.title("|", 28, CareerFifa.MUTED_DARK, 600))
	date.add_child(CareerFifa.title("%s %d" % [LocalText.message(CareerCalendar.month_name(state.month)), state.year], 28, UiTokens.INK))
	CareerFifa.place(tile, date, Vector2(rect.size.x - 424.0, 22.0), Vector2(400.0, 34.0))
	if fight != null:
		CareerFifa.place(tile, CareerFifa.title(LocalText.proper(fight.name), 24, UiTokens.INK, 700), Vector2(24.0, 70.0), Vector2(rect.size.x - 48.0, 28.0))
	var line: ColorRect = ColorRect.new()
	line.color = UiTokens.RULE
	CareerFifa.place(tile, line, Vector2(24.0, rect.size.y * 0.55), Vector2(rect.size.x - 48.0, 2.0))
	_day_strip(tile, Rect2(24.0, rect.size.y * 0.55 + 10.0, rect.size.x - 48.0, rect.size.y * 0.45 - 26.0))
	tile.pressed.connect(hub.advance_or_fight)
	return tile


func _day_strip(tile: Control, rect: Rect2) -> void:
	## Mon-Fri of the current week (the career moves a week at a time: the
	## week's first day is the current one).
	var state: CareerState = hub.session.state
	var width: float = rect.size.x / DAYS.size()
	for index: int in range(DAYS.size()):
		var today: bool = index == 0
		var cell: Control = CareerFifa.panel(Vector2(width - 8.0, rect.size.y), Color(CareerFifa.GRAPHITE, 0.10) if today else Color.TRANSPARENT)
		CareerFifa.place(tile, cell, rect.position + Vector2(width * index, 0.0))
		CareerFifa.place(cell, CareerFifa.body(DAYS[index], 14, CareerFifa.MUTED_DARK, 600), Vector2(10.0, 6.0))
		CareerFifa.place(cell, CareerFifa.title(str((state.week - 1) * 7 + index + 1), 32, UiTokens.INK), Vector2(10.0, 24.0))
		if today:
			var mark: ColorRect = ColorRect.new()
			mark.color = UiTokens.INK  # today; cream is only the focus
			CareerFifa.place(cell, mark, Vector2(0.0, rect.size.y - 4.0), Vector2(width - 8.0, 4.0))


func _light_photo_tile(rect: Rect2, file: String, photo_share: float, focal: Vector2) -> Button:
	## Light tile with the photo in its lower part fading in from the top.
	var tile: Button = _tile(rect, UiTokens.PAPER_2)
	var photo_rect: Rect2 = Rect2(0.0, rect.size.y * (1.0 - photo_share), rect.size.x, rect.size.y * photo_share)
	CareerFifa.photo(tile, file, photo_rect, focal)
	CareerFifa.gradient(tile, Rect2(photo_rect.position, Vector2(photo_rect.size.x, photo_rect.size.y * 0.35)), CareerFifa.LIGHT, Color(CareerFifa.LIGHT, 0.0), 180.0)
	return tile


func _notifications(rect: Rect2) -> Button:
	var tile: Button = _light_photo_tile(rect, "john-danaher-gordon-ryan.jpg", 0.68, Vector2(0.58, 0.14))
	CareerFifa.place(tile, CareerFifa.title("NOTIFICATIONS", 40, CareerFifa.CRIMSON), Vector2(22.0, 16.0))
	CareerFifa.place(tile, CareerFifa.body("Messages and news", 20, UiTokens.INK_2, 500), Vector2(22.0, 62.0))
	var unread: int = CareerThreads.unread_count(hub.session.state)
	var news: String = LocalText.message("1 new") if unread == 1 else LocalText.message("%d new") % unread
	var count: PanelContainer = CareerFifa.tag(news if unread > 0 else "All read", UiTokens.ACCENT if unread > 0 else UiTokens.PAPER_3, UiTokens.ACCENT_INK, 17)
	CareerFifa.place(tile, count, Vector2(22.0, 98.0))
	tile.pressed.connect(hub.switch_tab.bind(CareerHeader.OFFICE_TAB))
	return tile


func _ranking(rect: Rect2) -> Button:
	var tile: Button = _light_photo_tile(rect, "ibjjf-medals.jpg", 0.66, Vector2(0.5, 0.5))
	CareerFifa.place(tile, CareerFifa.title("RANKING", 40, CareerFifa.CRIMSON), Vector2(22.0, 16.0))
	CareerFifa.place(tile, CareerFifa.body("IBJJF division and season awards", 20, UiTokens.INK_2, 500), Vector2(22.0, 62.0))
	var standing: Vector2i = CareerRankingTab.standing(hub.session)
	var pill: PanelContainer = CareerFifa.tag(LocalText.message("#%d IBJJF, %d pts") % [standing.x, standing.y], UiTokens.PAPER_3, UiTokens.INK, 19)
	CareerFifa.place(tile, pill, Vector2(18.0, rect.size.y - 50.0))
	tile.pressed.connect(hub.switch_tab.bind(4))
	return tile


func shown_event() -> CareerCalendar.CareerEvent:
	## The registered event, else the next one the athlete can enter.
	var next: CareerCalendar.CareerEvent = hub.session.next_registered()
	if next != null:
		return next
	var state: CareerState = hub.session.state
	for offset: int in range(0, 3):
		var month: int = (state.month - 1 + offset) % 12 + 1
		var year: int = state.year + (state.month - 1 + offset) / 12
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(year, month):
			if hub.session.weeks_until(event) >= 0 and not event.id in state.fought_events and not event.invite_only:
				return event
	return null


static func next_event_photo(event: CareerCalendar.CareerEvent) -> Array:
	## [file, focal point] behind NEXT EVENT, by organization (operator 19/12/2026: the
	## UFC BJJ had the IBJJF tournament photo). next_event_photo(null)[0] -> "nogi-tournament.jpg"
	if event != null and event.is_gi():
		return [CareerCalendarTab.GI_PHOTO, CareerCalendarTab.GI_FOCAL]
	match event.org if event != null else "":
		"ADCC":
			return ["luta-adcc.jpg", Vector2(0.5, 0.46)]
		"UFC BJJ":
			return [CareerCalendarTab.UFC_BJJ_PHOTO, CareerCalendarTab.UFC_BJJ_FOCAL]
	return ["nogi-tournament.jpg", Vector2(0.5, 0.46)]


func _next_event(rect: Rect2) -> Button:
	var tile: Button = _tile(rect, CareerFifa.NAVY)
	var event: CareerCalendar.CareerEvent = shown_event()
	var picture: Array = next_event_photo(event)
	CareerFifa.photo(tile, str(picture[0]), Rect2(Vector2.ZERO, rect.size), picture[1])
	CareerFifa.gradient(tile, Rect2(Vector2.ZERO, rect.size), Color(CareerFifa.NAVY, 0.94), Color(CareerFifa.NAVY, 0.15), 135.0)
	CareerFifa.place(tile, CareerFifa.title("Next event", 28, UiTokens.INK_2, 600), Vector2(24.0, 18.0))
	if event == null:
		CareerFifa.place(tile, CareerFifa.title("No event open", 54, UiTokens.INK), Vector2(24.0, 58.0))
		tile.pressed.connect(hub.switch_tab.bind(2))
		return tile
	CareerFifa.place(tile, CareerFifa.title(LocalText.proper(event.name), 54, UiTokens.INK), Vector2(24.0, 58.0), Vector2(rect.size.x - 220.0, 60.0))
	# The organization's logo; event banners are for the arenas only.
	var mark_size: Vector2 = Vector2(160.0, 90.0)
	CareerFifa.place(tile, CareerStyle.org_mark(event.org, mark_size), Vector2(rect.size.x - mark_size.x - 24.0, 22.0), mark_size)
	var details: VBoxContainer = CareerFifa.column(4)
	var stream: String = str(CareerCatalog.STREAMS.get(event.stream, {}).get("name", event.stream))
	var division: String = LocalText.division(event.division(hub.session.profile))
	details.add_child(CareerFifa.body(LocalText.message("%s broadcast, %s") % [stream, event.city], 18, UiTokens.INK, 500))
	details.add_child(CareerFifa.body(LocalText.label(division.get_slice(" / ", 0)) + division.trim_prefix(division.get_slice(" / ", 0)), 18, UiTokens.INK, 500))
	details.add_child(CareerFifa.body(_bracket_text(event), 18, UiTokens.INK, 500))
	details.add_child(CareerFifa.body(_countdown(event), 18, UiTokens.INK, 600))
	CareerFifa.place(tile, details, Vector2(24.0, 126.0))
	var tags: HBoxContainer = CareerFifa.row(8)
	tags.add_child(CareerFifa.tag(event_tier(event), UiTokens.PAPER_3, UiTokens.INK, 20))
	tags.add_child(CareerFifa.tag(_status(event), UiTokens.PAPER_3, UiTokens.INK, 20))
	CareerFifa.place(tile, tags, Vector2(24.0, rect.size.y - 56.0))
	tile.pressed.connect(_open_calendar.bind(event))
	return tile


static func event_tier(event: CareerCalendar.CareerEvent) -> String:
	## "4★ GRAND SLAM", "1★ OPEN", "7★ WORLDS" or "Fight Night, invite only"
	## (shown in sentence case by the tag, LocalText.label).
	if event.invite_only:
		return "Fight Night, invite only"
	if event.org == "ADCC":
		return "TRIALS" if event.ruleset == BoutRules.ADCC_TRIALS else "Open, adult advanced"
	if event.stars >= 7:
		return LocalText.message("%d★ WORLDS") % event.stars
	if event.stars >= 4:
		return "%d★ GRAND SLAM" % event.stars
	return "%d★ OPEN" % event.stars if event.stars > 0 else event.org


static func _bracket_text(event: CareerCalendar.CareerEvent) -> String:
	return LocalText.message("Bracket: %d athletes") % event.bracket_size if event.bracket_size > 1 else LocalText.message("Single bout")


func _countdown(event: CareerCalendar.CareerEvent) -> String:
	var weeks: int = hub.session.weeks_until(event)
	if weeks <= 0:
		return LocalText.message("This Week")
	return LocalText.message("1 week out") if weeks == 1 else LocalText.message("%d weeks out") % weeks


func _status(event: CareerCalendar.CareerEvent) -> String:
	var reason: String = hub.session.register_block_reason(event)
	return "OPEN FOR REGISTRATION" if reason.is_empty() else reason


func _open_calendar(event: CareerCalendar.CareerEvent) -> void:
	hub.switch_tab(2)
	var calendar: CareerCalendarTab = hub.tabs[2] as CareerCalendarTab
	calendar.focus_event(event)


func _training(rect: Rect2) -> Button:
	## Desk tile with the training photo on its right, melting into the desk.
	var tile: Button = _tile(rect, UiTokens.PAPER_2)
	var photo_width: float = rect.size.x * 0.62
	CareerFifa.photo(tile, "nogi-training.jpg", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.48, 0.22))
	CareerFifa.gradient(tile, Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), UiTokens.PAPER_2, Color(UiTokens.PAPER_2, 0.2), 90.0)
	CareerFifa.place(tile, CareerFifa.title("TRAINING", 44, UiTokens.INK), Vector2(UiTokens.SPACE_LG, rect.size.y * 0.24))
	CareerFifa.place(tile, CareerFifa.body("Grow attributes, stamina and fight IQ in five blocks a week.", 20, UiTokens.INK_2, 500), Vector2(UiTokens.SPACE_LG, rect.size.y * 0.24 + 56.0))
	tile.pressed.connect(hub.switch_tab.bind(1))
	return tile


func _link_focus() -> void:
	## Explicit D-pad neighbours (spec §5).
	_neighbours(advance_tile, null, notifications_tile, null, event_tile)
	_neighbours(notifications_tile, advance_tile, null, null, ranking_tile)
	_neighbours(ranking_tile, advance_tile, null, notifications_tile, training_tile)
	_neighbours(event_tile, null, training_tile, advance_tile, null)
	_neighbours(training_tile, event_tile, null, ranking_tile, null)


static func _neighbours(tile: Control, up: Control, down: Control, left: Control, right: Control) -> void:
	for pair: Array in [[SIDE_TOP, up], [SIDE_BOTTOM, down], [SIDE_LEFT, left], [SIDE_RIGHT, right]]:
		var target: Control = pair[1]
		tile.set_focus_neighbor(pair[0], tile.get_path_to(target) if target != null else tile.get_path_to(tile))
