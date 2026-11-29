class_name CareerFightDayView
extends CareerTab
## FIGHT DAY (spec "composicao" §4, "UX e fluxo" §4):
## - TOURNAMENT BRACKET: the 8 / 16-man tree with the player's path in blue
##   and red, the next opponent (name, gym, OVR, archetype), the stamina
##   ceiling left (fatigue, travel and wear of earlier fights) and
##   ✕ STEP ON THE MAT -> loading screen -> arena;
## - POST-FIGHT SUMMARY: broadcast result card (result, method, net earnings,
##   skill points, hype) and, at the end of the event (podium or finish), the
##   PUSH PRESS BJJ post-event interview: ✕ HUMBLE / RESPECTFUL or □ CALLOUT /
##   TRASH TALK, which posts the MatFeed headline at once.
## Example: hub.open_fight_day(false)

var show_summary: bool = false
var step_button: Button
var continue_button: Button
var interview_buttons: Array[Button] = []
var answered: bool = false
var headline_label: Label


func prompts() -> String:
	if show_summary:
		return "✕ SELECT    □ CALLOUT / TRASH TALK" if not interview_buttons.is_empty() else "✕ CONTINUE"
	return "✕ STEP ON THE MAT"


func refresh() -> void:
	clear()
	step_button = null
	continue_button = null
	interview_buttons.clear()
	answered = false
	if show_summary and hub.session.last_summary != null:
		_build_summary()
	elif hub.session.cup != null:
		_build_bracket()


func primary() -> void:
	pass


func secondary() -> void:
	if show_summary and not interview_buttons.is_empty() and not answered:
		_answer(false)


func _event() -> CareerCalendar.CareerEvent:
	return CareerCalendar.event_by_id(hub.session.event_id)


func _build_bracket() -> void:
	var cup: CareerTournament = hub.session.cup
	var event: CareerCalendar.CareerEvent = _event()
	var tree: PanelContainer = CareerStyle.panel(Vector2(size.x * 0.66, size.y))
	tree.size = Vector2(size.x * 0.66, size.y)
	add_child(tree)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	tree.add_child(stack)
	stack.add_child(CareerStyle.header("TOURNAMENT BRACKET · %s · %s" % [event.name, hub.session.profile.event_weight_class(event.org)], CareerStyle.BLUE, size.x * 0.66 - 36.0))
	var view: CareerBracketView = CareerBracketView.create(cup, Vector2(size.x * 0.66 - 36.0, size.y - 80.0))
	stack.add_child(view)
	_build_opponent(cup)


func _build_opponent(cup: CareerTournament) -> void:
	var width: float = size.x * 0.34 - 16.0
	var side: PanelContainer = CareerStyle.panel(Vector2(width, size.y))
	side.position = Vector2(size.x * 0.66 + 16.0, 0.0)
	side.size = Vector2(width, size.y)
	add_child(side)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	side.add_child(stack)
	var rival: CareerTournament.Entrant = cup.next_opponent()
	stack.add_child(_event_strip(_event(), width - 36.0))
	stack.add_child(CareerStyle.header("NEXT OPPONENT · %s" % cup.round_title(), CareerStyle.FOCUS, width - 36.0))
	if rival != null:
		stack.add_child(CareerStyle.label(rival.name.to_upper(), 36, CareerStyle.TEXT, true))
		stack.add_child(CareerStyle.label("%s · OVR %d · %s ARCHETYPE" % [rival.gym.to_upper(), rival.overall, rival.archetype.to_upper()], 18, CareerStyle.MUTED, true))
		stack.add_child(CareerStyle.label("YOU: OVR %d · %s" % [hub.session.overall(), str(hub.session.state.gym()["name"]).to_upper()], 18, CareerStyle.BLUE.lightened(0.3), true))
	stack.add_child(CareerStyle.label("YOUR STAMINA CEILING", 18, CareerStyle.MUTED, true))
	var meter: CareerMeter = CareerMeter.create(CareerStyle.GREEN if cup.stamina_ceiling >= 0.9 else CareerStyle.AMBER, Vector2(width - 60.0, 18.0), 100.0)
	meter.set_value(cup.stamina_ceiling * 100.0)
	stack.add_child(meter)
	stack.add_child(CareerStyle.label("%d%%" % roundi(cup.stamina_ceiling * 100.0), 34, CareerStyle.TEXT, true))
	for line: String in _ceiling_reasons(cup):
		stack.add_child(CareerStyle.label(line, 16, CareerStyle.AMBER, true))
	step_button = CareerStyle.action_button("✕  STEP ON THE MAT", CareerStyle.FOCUS, width - 36.0)
	step_button.pressed.connect(hub.step_on_the_mat)
	stack.add_child(step_button)


func _event_strip(event: CareerCalendar.CareerEvent, width: float) -> Control:
	## Event banner beside its city, stream and rules: where and what is at stake.
	var row: HBoxContainer = CareerStyle.hbox(18)
	row.add_child(CareerStyle.event_mark(event, Vector2(190.0, 190.0)))
	var text: VBoxContainer = CareerStyle.vbox(6)
	text.alignment = BoxContainer.ALIGNMENT_CENTER
	text.add_child(CareerStyle.wrap(event.name, 26, CareerStyle.TEXT, width - 220.0))
	text.add_child(CareerStyle.label("%s  ·  %s %d" % [event.city.to_upper(), CareerCalendar.month_name(event.month), event.year], 17, CareerStyle.MUTED, true))
	text.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(150.0, 46.0)))
	text.add_child(CareerStyle.wrap(event.rules_text, 15, CareerStyle.MUTED, width - 220.0))
	row.add_child(text)
	return row


static func _live(button: Button) -> bool:
	return button != null and is_instance_valid(button) and button.is_inside_tree()


func _ceiling_reasons(cup: CareerTournament) -> PackedStringArray:
	var state: CareerState = hub.session.state
	var lines: PackedStringArray = PackedStringArray()
	if cup.travel == "budget":
		lines.append("PENALTY: -15% FROM BUDGET BUS TRAVEL")
	if state.monthly_fatigue >= 50:
		lines.append("PENALTY: %s FROM CAMP FATIGUE (%d)" % ["-25%" if state.monthly_fatigue >= CareerWeek.INJURY_FATIGUE else "-10%", state.monthly_fatigue])
	if state.injured:
		lines.append("PENALTY: -10% FROM INJURY")
	if cup.rounds.size() > 1:
		lines.append("WEAR: -5% PER FIGHT ALREADY WON TODAY")
	return lines


func focus_default() -> void:
	if not is_inside_tree():
		return
	if _live(continue_button) and interview_buttons.is_empty():
		continue_button.grab_focus()
	elif not interview_buttons.is_empty():
		interview_buttons[0].grab_focus()
	elif _live(step_button):
		step_button.grab_focus()


func _build_summary() -> void:
	var summary: CareerResults.Summary = hub.session.last_summary
	var width: float = size.x * 0.5 - 8.0
	var card: PanelContainer = CareerStyle.panel(Vector2(width, size.y))
	card.size = Vector2(width, size.y)
	add_child(card)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	card.add_child(stack)
	_fill_result(stack, summary, width - 36.0)
	if _interview_due(summary):
		_build_interview(summary, width)
	else:
		_build_headline_only(summary, width)


func _fill_result(stack: VBoxContainer, summary: CareerResults.Summary, width: float) -> void:
	var event: CareerCalendar.CareerEvent = _event()
	var title: String = ("VICTORY · " if summary.won else "DEFEAT · ") + ("SUBMISSION" if summary.method == "submission" else summary.method.to_upper())
	stack.add_child(CareerStyle.header("POST-FIGHT SUMMARY · %s" % event.name, CareerStyle.GREEN if summary.won else CareerStyle.ALERT, width))
	var names: String = "%s DEF. %s" % [hub.session.athlete_name().to_upper(), summary.opponent.to_upper()] if summary.won else "%s DEF. %s" % [summary.opponent.to_upper(), hub.session.athlete_name().to_upper()]
	var top: HBoxContainer = CareerStyle.hbox(22)
	top.add_child(CareerStyle.event_mark(event, Vector2(210.0, 210.0)))
	var result: VBoxContainer = CareerStyle.vbox(8)
	result.alignment = BoxContainer.ALIGNMENT_CENTER
	result.add_child(CareerStyle.label(title, 44, CareerStyle.GREEN if summary.won else CareerStyle.ALERT, true))
	result.add_child(CareerStyle.wrap(names, 26, CareerStyle.TEXT, width - 250.0))
	result.add_child(CareerStyle.label("%s  ·  %s" % [hub.session.profile.event_weight_class(event.org), event.city.to_upper()], 17, CareerStyle.MUTED, true))
	top.add_child(result)
	stack.add_child(top)
	if summary.event_over and summary.placement > 0:
		var podium: HBoxContainer = CareerStyle.hbox(12)
		podium.add_child(CareerBadge.medal(summary.placement, 44.0))
		var points: String = "  ·  +%d IBJJF PTS" % summary.ranking_points if summary.ranking_points > 0 else ""
		podium.add_child(CareerStyle.label("%s MEDAL%s" % [["GOLD", "SILVER", "BRONZE"][summary.placement - 1], points], 26, CareerStyle.GOLD, true))
		stack.add_child(podium)
	stack.add_child(_tile("NET EARNINGS", CareerStyle.money(summary.net()), ", ".join(PackedStringArray(summary.earnings.keys())) if not summary.earnings.is_empty() else "No purse at this event", CareerStyle.GREEN))
	stack.add_child(_tile("SKILL POINTS", "+%d SP" % summary.skill_points, "3 base + 2 win + 1 submission", CareerStyle.BLUE.lightened(0.3)))
	stack.add_child(_tile("HYPE", CareerStyle.signed(summary.hype), "Highlight finish" if summary.method == "submission" and summary.won else "Broadcast exposure", CareerStyle.AMBER))
	continue_button = CareerStyle.action_button("✕  %s" % ("CONTINUE TO NEXT BOUT" if not summary.event_over and summary.won else "RETURN TO CAREER HUB"), CareerStyle.FOCUS, width)
	continue_button.pressed.connect(_continue)
	stack.add_child(continue_button)


func _tile(caption: String, value: String, detail: String, color: Color) -> Control:
	var row: HBoxContainer = CareerStyle.hbox(16)
	var left: VBoxContainer = CareerStyle.vbox(0)
	left.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	left.add_child(CareerStyle.label(caption, 16, CareerStyle.MUTED, true))
	left.add_child(CareerStyle.label(detail, 15, CareerStyle.MUTED))
	row.add_child(left)
	row.add_child(CareerStyle.label(value, 40, color, true))
	var box: PanelContainer = CareerStyle.panel(Vector2.ZERO, Color(0.07, 0.085, 0.11, 0.75))
	box.add_child(row)
	return box


func _interview_due(summary: CareerResults.Summary) -> bool:
	## Automatic after the event: podium, a finish, or a main-card bout.
	var event: CareerCalendar.CareerEvent = _event()
	return summary.event_over and (summary.placement > 0 or summary.method == "submission" or event.invite_only)


func _right_panel(width: float) -> VBoxContainer:
	var panel_box: PanelContainer = CareerStyle.panel(Vector2(width, size.y))
	panel_box.position = Vector2(size.x - width, 0.0)
	panel_box.size = Vector2(width, size.y)
	add_child(panel_box)
	var stack: VBoxContainer = CareerStyle.vbox(14)
	panel_box.add_child(stack)
	return stack


func _build_interview(summary: CareerResults.Summary, width: float) -> void:
	var stack: VBoxContainer = _right_panel(width)
	stack.add_child(CareerStyle.header("PUSH PRESS BJJ — POST-EVENT INTERVIEW", CareerStyle.FOCUS, width - 36.0))
	stack.add_child(CareerStyle.logo(CareerCatalog.MEDIA_DIR + "push_press_bjj.png", Vector2(420.0, 96.0)))
	stack.add_child(CareerStyle.wrap("\"%s\"" % CareerMedia.interview_question(summary, _event().name), 26, CareerStyle.TEXT, width - 36.0))
	var humble: Button = CareerStyle.action_button("✕  HUMBLE / RESPECTFUL", CareerStyle.BLUE, width - 36.0)
	humble.pressed.connect(_answer.bind(true))
	stack.add_child(humble)
	var callout: Button = CareerStyle.action_button("□  CALLOUT / TRASH TALK", CareerStyle.FOCUS, width - 36.0)
	callout.pressed.connect(_answer.bind(false))
	stack.add_child(callout)
	interview_buttons.assign([humble, callout])
	headline_label = CareerStyle.wrap("MATFEED HEADLINE PREVIEW: " + summary.headline, 18, CareerStyle.MUTED, width - 36.0)
	stack.add_child(headline_label)


func _build_headline_only(summary: CareerResults.Summary, width: float) -> void:
	var stack: VBoxContainer = _right_panel(width)
	stack.add_child(CareerStyle.header("MATFEED HEADLINE PREVIEW", CareerStyle.BLUE, width - 36.0))
	var outlet: Dictionary = CareerCatalog.OUTLETS[summary.outlet]
	stack.add_child(CareerStyle.logo(str(outlet["logo"]), Vector2(220.0, 90.0)))
	stack.add_child(CareerStyle.label("%s · JUST NOW" % outlet["name"], 18, CareerStyle.TEXT, true))
	stack.add_child(CareerStyle.wrap("\"%s\"" % summary.headline, 26, CareerStyle.TEXT, width - 36.0))
	if not summary.event_over and summary.won:
		stack.add_child(CareerStyle.wrap("Your stamina ceiling recovers only partially before the next match (-5% per fight won today).", 17, CareerStyle.AMBER, width - 36.0))


func _answer(humble: bool) -> void:
	if answered:
		return
	answered = true
	var text: String = CareerMedia.answer_interview(hub.session.state, hub.session.last_summary, humble)
	hub.session.save()
	headline_label.text = "POSTED TO MATFEED: " + text
	for button: Button in interview_buttons:
		button.disabled = true
		button.focus_mode = Control.FOCUS_NONE
	interview_buttons.clear()
	hub.footer_label.text = prompts()
	hub.header.refresh(hub.session.state, -1)
	continue_button.grab_focus()


func _continue() -> void:
	var summary: CareerResults.Summary = hub.session.last_summary
	if summary != null and not summary.event_over and summary.won:
		hub.session.last_summary = null
		hub.open_fight_day(false)
		return
	hub.close_fight_day()
