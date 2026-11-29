class_name CareerHubTab
extends CareerTab
## HUB, the weekly panel (spec "composicao" §3.1), three columns 28/44/28:
## - FIGHTER CARD: name, weight class, OVR, CREONTE seal, record, skill points,
##   active gym (logo, city, bonus, loyalty months/12), contract, fixed cost,
##   HIGH INJURY RISK from fatigue 75;
## - WEEKLY SCHEDULE: SLOT 1-3, ✕ opens the action modal (slot 1 locked with
##   the gym icon while teaching);
## - UPCOMING & ALERTS: next registered event (weeks left, entry, travel,
##   stream, rules), pending alerts that jump to their tab, and the △ ADVANCE
##   WEEK / FIGHT DAY call, red when the three blocks are planned.
## Example: hub.tabs[0].slot_buttons[2].pressed.emit()

const COLUMN_GAP: float = 16.0

var slot_buttons: Array[Button] = []
var advance_button: Button
var _fighter: VBoxContainer
var _slots_box: VBoxContainer
var _upcoming: VBoxContainer


func build() -> void:
	var widths: PackedFloat32Array = _column_widths()
	var x: float = 0.0
	var holders: Array[VBoxContainer] = []
	for index: int in range(3):
		var column: PanelContainer = CareerStyle.panel(Vector2(widths[index], size.y))
		column.position = Vector2(x, 0.0)
		column.size = Vector2(widths[index], size.y)
		add_child(column)
		var stack: VBoxContainer = CareerStyle.vbox(12)
		column.add_child(stack)
		holders.append(stack)
		x += widths[index] + COLUMN_GAP
	_fighter = holders[0]
	_slots_box = holders[1]
	_upcoming = holders[2]


func _column_widths() -> PackedFloat32Array:
	var usable: float = size.x - COLUMN_GAP * 2.0
	return PackedFloat32Array([usable * 0.28, usable * 0.44, usable * 0.28])


func refresh() -> void:
	for holder: VBoxContainer in [_fighter, _slots_box, _upcoming]:
		for child: Node in holder.get_children():
			holder.remove_child(child)
			child.queue_free()
	_build_fighter_card()
	_build_schedule()
	_build_upcoming()


func prompts() -> String:
	var fight: bool = hub.session.fight_event() != null
	return "✕ ASSIGN BLOCK    ○ BACK    △ %s    □ CLEAR SLOT" % ("FIGHT DAY" if fight else "ADVANCE WEEK")


func _build_fighter_card() -> void:
	var state: CareerState = hub.session.state
	var profile: CafProfile = hub.session.profile
	var width: float = _column_widths()[0] - 36.0
	_fighter.add_child(CareerStyle.header("FIGHTER CARD", CareerStyle.FOCUS, width))
	var top: HBoxContainer = CareerStyle.hbox(14)
	var names: VBoxContainer = CareerStyle.vbox(2)
	names.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	names.add_child(CareerStyle.label(hub.session.athlete_name().to_upper(), 30, CareerStyle.TEXT, true))
	names.add_child(CareerStyle.label(profile.weight_class().to_upper(), 17, CareerStyle.MUTED, true))
	top.add_child(names)
	var ovr: VBoxContainer = CareerStyle.vbox(0)
	ovr.add_child(CareerStyle.label("OVR", 15, CareerStyle.MUTED, true))
	ovr.add_child(CareerStyle.label(str(hub.session.overall()), 44, CareerStyle.TEXT, true))
	top.add_child(ovr)
	_fighter.add_child(top)
	if state.creonte_flag:
		var seal: CareerBadge = CareerBadge.tag("⚠ CREONTE TAG · %d MO TO CLEAR" % maxi(0, CareerLoyalty.CLEAR_MONTHS - state.creonte_months), CareerStyle.ALERT, Vector2(width, 32.0))
		_fighter.add_child(seal)
	if state.monthly_fatigue >= CareerWeek.HIGH_FATIGUE or state.injured:
		_fighter.add_child(CareerStyle.label("⚠ HIGH INJURY RISK" if not state.injured else "⚠ INJURED · BOOK PHYSIO", 18, CareerStyle.ALERT, true))
	_fighter.add_child(_pair("PRO RECORD", "%s (%d SUB)" % [profile.record_text(), state.season_subs]))
	_fighter.add_child(_pair("SKILL POINTS", "%d SP" % profile.skill_points))
	_fighter.add_child(_gym_card(state, width))
	_fighter.add_child(_pair("CONTRACT", "FREE AGENT" if state.is_free_agent() else str(state.active_contract["org"])))
	_fighter.add_child(_pair("FIXED COST", "-%s/mo" % CareerStyle.money(CareerWeek.fixed_cost(state))))
	_build_season(state, width)


func _build_season(state: CareerState, width: float) -> void:
	## Lower half of the card: where the season stands (it used to be empty).
	_fighter.add_child(CareerStyle.header("SEASON %d" % state.year, CareerStyle.GOLD, width))
	var rows: Array[Dictionary] = IbjjfRanking.leaderboard(hub.session.athlete_name(), str(state.gym()["name"]), state.ibjjf_results, state.year)
	var position: int = IbjjfRanking.player_position(rows)
	var points: int = IbjjfRanking.athlete_points(state.ibjjf_results, state.year)
	var ranking: HBoxContainer = CareerStyle.hbox(12)
	ranking.add_child(CareerBadge.medal(position, 46.0))
	var text: VBoxContainer = CareerStyle.vbox(0)
	text.add_child(CareerStyle.label("IBJJF RANKING · #%d OF %d" % [position, rows.size()], 20, CareerStyle.TEXT, true))
	text.add_child(CareerStyle.label("%d PTS  ·  TOP 3 PAID AT MONTH 12" % points, 15, CareerStyle.MUTED, true))
	ranking.add_child(text)
	_fighter.add_child(ranking)
	_fighter.add_child(_pair("SEASON WINS / SUBMISSIONS", "%d / %d" % [state.season_wins, state.season_subs]))
	_fighter.add_child(_pair("PODIUMS", str(state.season_podiums)))
	_fighter.add_child(_pair("SPONSORS", "%d / 3 SLOTS" % state.sponsors.size()))
	_fighter.add_child(_pair("INSTRUCTIONALS", str(state.instructionals_owned.size())))


func _gym_card(state: CareerState, width: float) -> Control:
	var box: VBoxContainer = CareerStyle.vbox(6)
	box.add_child(CareerStyle.label("ACTIVE GYM · VERBAL BOND", 15, CareerStyle.MUTED, true))
	var row: HBoxContainer = CareerStyle.hbox(12)
	row.add_child(CareerStyle.gym_mark(state.active_gym_id, 56.0))
	var text: VBoxContainer = CareerStyle.vbox(0)
	text.add_child(CareerStyle.label(str(state.gym()["name"]).to_upper(), 21, CareerStyle.TEXT, true))
	text.add_child(CareerStyle.label("%s · %s" % [state.gym()["city"], state.gym()["bonus_text"]], 15, CareerStyle.MUTED))
	row.add_child(text)
	box.add_child(row)
	var loyalty: HBoxContainer = CareerStyle.hbox(10)
	loyalty.add_child(CareerStyle.label("LOYALTY", 15, CareerStyle.MUTED, true))
	var meter: CareerMeter = CareerMeter.create(CareerStyle.BLUE, Vector2(width - 190.0, 12.0), CareerLoyalty.LOYAL_MONTHS)
	meter.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	meter.set_value(mini(state.months_at_current_gym, CareerLoyalty.LOYAL_MONTHS))
	loyalty.add_child(meter)
	loyalty.add_child(CareerStyle.label("%d / 12 MO" % state.months_at_current_gym, 15, CareerStyle.TEXT, true))
	box.add_child(loyalty)
	return box


func _pair(caption: String, value: String) -> HBoxContainer:
	var row: HBoxContainer = CareerStyle.hbox(8)
	var left: Label = CareerStyle.label(caption, 16, CareerStyle.MUTED, true)
	left.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(left)
	row.add_child(CareerStyle.label(value, 20, CareerStyle.TEXT, true))
	return row


func _build_schedule() -> void:
	var state: CareerState = hub.session.state
	var width: float = _column_widths()[1] - 36.0
	_slots_box.add_child(CareerStyle.header("WEEKLY SCHEDULE · 3 ACTION BLOCKS", CareerStyle.BLUE, width))
	slot_buttons.clear()
	for index: int in range(CareerState.SLOT_COUNT):
		var button: Button = _slot_button(state, index, width)
		_slots_box.add_child(button)
		slot_buttons.append(button)
	_slots_box.add_child(_week_projection(state, width))
	var note: Label = CareerStyle.label("FATIGUE 50+ = -10% STAMINA CEILING  ·  80+ = -25% & INJURY RISK", 16, CareerStyle.AMBER, true)
	_slots_box.add_child(note)
	_slots_box.add_child(CareerStyle.label("Focus an action in the picker to preview its impact on the bars above.", 16, CareerStyle.MUTED))


static func week_total(state: CareerState) -> CareerWeek.Delta:
	## Sum of the planned blocks' previews (what △ ADVANCE WEEK will apply).
	var total: CareerWeek.Delta = CareerWeek.Delta.new()
	for action_id: String in state.slots:
		if action_id.is_empty():
			continue
		var delta: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action(action_id))
		total.cash += delta.cash
		total.energy += delta.energy
		total.fatigue += delta.fatigue
		total.sp += delta.sp
		total.hype += delta.hype
	return total


func _week_projection(state: CareerState, width: float) -> Control:
	## Five figures under the slots: the week as planned so far.
	var total: CareerWeek.Delta = week_total(state)
	var box: PanelContainer = CareerStyle.panel(Vector2(width, 0.0), Color(0.07, 0.085, 0.11, 0.75))
	var row: HBoxContainer = CareerStyle.hbox(0)
	box.add_child(row)
	var figures: Array = [
		["CASH", ("+" if total.cash > 0 else "") + CareerStyle.money(total.cash), CareerStyle.GREEN if total.cash >= 0 else CareerStyle.ALERT],
		["ENERGY", CareerStyle.signed(total.energy), CareerStyle.BLUE.lightened(0.35)],
		["FATIGUE", CareerStyle.signed(total.fatigue), CareerStyle.AMBER],
		["SKILL PTS", CareerStyle.signed(total.sp), CareerStyle.TEXT],
		["HYPE", CareerStyle.signed(total.hype), CareerStyle.TEXT],
	]
	for figure: Array in figures:
		var cell: VBoxContainer = CareerStyle.vbox(0)
		cell.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		cell.add_child(CareerStyle.label("WEEK " + str(figure[0]), 14, CareerStyle.MUTED, true))
		cell.add_child(CareerStyle.label(str(figure[1]), 30, figure[2], true))
		row.add_child(cell)
	return box


func _slot_button(state: CareerState, index: int, width: float) -> Button:
	var button: Button = CareerStyle.card_button(Vector2(width, 150.0))
	var stack: VBoxContainer = CareerStyle.vbox(8)
	stack.position = Vector2(20.0, 14.0)
	stack.size = Vector2(width - 40.0, 120.0)
	button.add_child(stack)
	stack.add_child(CareerStyle.label(CareerState.SLOT_TITLES[index], 17, CareerStyle.MUTED, true))
	var action_id: String = state.slots[index]
	if index == CareerWeek.locked_slot(state):
		stack.add_child(_slot_line("teaching", "TEACHING AT %s" % str(state.gym()["name"]).to_upper(), "LOCKED · MONTHLY FEE WAIVED"))
	elif action_id.is_empty():
		stack.add_child(CareerStyle.label("+  ASSIGN ACTION (PRESS ✕)", 24, CareerStyle.TEXT, true))
	else:
		var entry: Dictionary = CareerCatalog.action(action_id)
		stack.add_child(_slot_line(str(entry["icon"]), str(entry["name"]).to_upper(), delta_text(CareerWeek.preview(state, entry))))
	CareerStyle.ignore_mouse(button)
	button.pressed.connect(_on_slot_pressed.bind(index))
	return button


func _slot_line(icon_id: String, title: String, detail: String) -> HBoxContainer:
	var row: HBoxContainer = CareerStyle.hbox(14)
	row.add_child(CareerBadge.icon(icon_id, 54.0))
	var text: VBoxContainer = CareerStyle.vbox(2)
	text.add_child(CareerStyle.label(title, 24, CareerStyle.TEXT, true))
	text.add_child(CareerStyle.label(detail, 18, CareerStyle.MUTED, true))
	row.add_child(text)
	return row


static func delta_text(delta: CareerWeek.Delta) -> String:
	var parts: PackedStringArray = PackedStringArray()
	if delta.cash != 0:
		parts.append(("+" if delta.cash > 0 else "") + CareerStyle.money(delta.cash))
	parts.append(CareerStyle.signed(delta.energy, " EN"))
	parts.append(CareerStyle.signed(delta.fatigue, " FAT"))
	if delta.sp != 0:
		parts.append(CareerStyle.signed(delta.sp, " SP"))
	if delta.hype != 0:
		parts.append(CareerStyle.signed(delta.hype, " HYPE"))
	return "  |  ".join(parts)


func _on_slot_pressed(index: int) -> void:
	if index == CareerWeek.locked_slot(hub.session.state):
		hub.toast("SLOT 1 IS LOCKED WHILE YOU TEACH (GYM & SKILLS)")
		return
	hub.open_modal(CareerActionModal.create(hub, index))


func secondary() -> void:
	## □ clears the focused slot.
	for index: int in range(slot_buttons.size()):
		if slot_buttons[index].has_focus() and index != CareerWeek.locked_slot(hub.session.state):
			hub.session.state.slots[index] = ""
			hub.refresh_all()
			slot_buttons[index].grab_focus()
			return


func _build_upcoming() -> void:
	var session: CareerSession = hub.session
	var width: float = _column_widths()[2] - 36.0
	_upcoming.add_child(CareerStyle.header("UPCOMING & ALERTS", CareerStyle.AMBER, width))
	var next: CareerCalendar.CareerEvent = session.next_registered()
	if next == null:
		_upcoming.add_child(CareerStyle.wrap("No event registered. Open the CALENDAR (R1) to sign up for an IBJJF Open or a UFC BJJ Open.", 18, CareerStyle.MUTED, width))
	else:
		_upcoming.add_child(_next_event(next, width))
	_upcoming.add_child(CareerStyle.label("PENDING ALERTS (%d)" % _alerts().size(), 18, CareerStyle.TEXT, true))
	for alert: Array in _alerts():
		_upcoming.add_child(_alert_button(alert, width))
	var fight: bool = session.fight_event() != null
	var ready: bool = fight or CareerWeek.slots_full(session.state)
	advance_button = CareerStyle.action_button("△  %s" % ("FIGHT DAY" if fight else "ADVANCE WEEK"), CareerStyle.FOCUS if ready else CareerStyle.DIM, width)
	advance_button.pressed.connect(hub.advance_or_fight)
	_upcoming.add_child(advance_button)


func _alert_button(alert: Array, width: float) -> Button:
	## Icon by kind + text; ✕ jumps to the tab that resolves it.
	var button: Button = CareerStyle.card_button(Vector2(width, 54.0))
	var row: HBoxContainer = CareerStyle.hbox(12)
	row.position = Vector2(10.0, 8.0)
	row.size = Vector2(width - 20.0, 38.0)
	button.add_child(row)
	var icon: CareerBadge = CareerBadge.picture_of(str(alert[3]), 38.0)
	if icon != null:
		row.add_child(icon)
	var text: Label = CareerStyle.label(str(alert[0]), 17, alert[2], true)
	text.clip_text = true
	text.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	text.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(text)
	CareerStyle.ignore_mouse(button)
	button.pressed.connect(switch_to.bind(int(alert[1])))
	return button


func switch_to(tab_index: int) -> void:
	hub.switch_tab(tab_index)


func _next_event(event: CareerCalendar.CareerEvent, width: float) -> Control:
	var session: CareerSession = hub.session
	var box: VBoxContainer = CareerStyle.vbox(6)
	var weeks: int = session.weeks_until(event)
	box.add_child(CareerStyle.label("NEXT EVENT · %s" % ("THIS WEEK" if weeks == 0 else "IN %d WEEKS" % weeks), 16, CareerStyle.AMBER, true))
	var row: HBoxContainer = CareerStyle.hbox(12)
	row.add_child(CareerStyle.event_mark(event, Vector2(96.0, 96.0)))
	row.add_child(CareerStyle.wrap(event.name, 22, CareerStyle.TEXT, width - 110.0))
	box.add_child(row)
	var travel: String = str(session.state.registrations.get(event.id, "local"))
	var travel_text: String = {"budget": "BUS (-15% STAMINA)", "pro": "FLIGHT + HOTEL", "local": "LOCAL"}.get(travel, travel)
	box.add_child(CareerStyle.label("ENTRY: PAID  ·  TRAVEL: %s" % travel_text, 16, CareerStyle.MUTED, true))
	var stream: HBoxContainer = CareerStyle.hbox(10)
	stream.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(90.0, 28.0)))
	stream.add_child(CareerStyle.label(event.rules_text, 14, CareerStyle.MUTED))
	box.add_child(stream)
	return box


func _alerts() -> Array:
	## [text, tab, colour, CareerIcons name] per alert.
	var state: CareerState = hub.session.state
	var alerts: Array = []
	for invite: Dictionary in state.invites:
		var icon: String = "icon_offer" if invite.has("sponsor") else "icon_invite"
		alerts.append(["%s · %d WK LEFT" % [invite["title"], int(invite["weeks_left"])], 4, CareerStyle.TEXT, icon])
	if state.cash < 0:
		alerts.append(["DEBT %s · ENTRIES BLOCKED" % CareerStyle.money(state.cash), 3, CareerStyle.ALERT, "icon_money"])
	elif state.week >= 3:
		alerts.append(["RENT DUE IN %d WEEK%s" % [5 - state.week, "S" if state.week == 3 else ""], 3, CareerStyle.AMBER, "icon_money"])
	var offers: int = CareerMedia.contract_offers(state, hub.session.career_wins()).size()
	if offers > 0:
		alerts.append(["%d ORGANIZATION CONTRACT OFFER%s" % [offers, "" if offers == 1 else "S"], 3, CareerStyle.TEXT, "icon_contract"])
	return alerts
