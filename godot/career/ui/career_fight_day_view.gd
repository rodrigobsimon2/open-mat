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
## Career UI v2 look: the tournament hall behind the bracket and the referee
## raising the winner's arm behind the summary (photos tournament-hall and
## cj-post-interview), square panels, cyan calls to action.
## Example: hub.open_fight_day(false)

const PANEL_FILL: Color = Color(UiTokens.PAPER, 0.80)

var show_summary: bool = false
var step_button: Button
var continue_button: Button
var interview_buttons: Array[Button] = []
var answered: bool = false
var headline_label: Label


func prompts() -> String:
	if show_summary:
		return CareerFifa.format_pad_prompts(
			["✕ HUMBLE / RESPECTFUL", "□ CALLOUT / TRASH TALK"]
			if not interview_buttons.is_empty()
			else ["✕ CONTINUE"],
			CareerHub.FOOTER_PX
		)
	return CareerFifa.format_pad_prompts(["✕ STEP ON THE MAT"], CareerHub.FOOTER_PX)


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
	CareerFifa.photo(self, "tournament-hall.jpg", Rect2(Vector2.ZERO, size), Vector2(0.5, 0.45))
	CareerFifa.gradient(self, Rect2(Vector2.ZERO, size), Color(CareerFifa.NAVY, 0.82), Color(CareerFifa.NAVY, 0.45), 90.0)
	var tree: PanelContainer = CareerFifa.box(Vector2(size.x * 0.66, size.y), PANEL_FILL)
	tree.size = Vector2(size.x * 0.66, size.y)
	add_child(tree)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	tree.add_child(stack)
	stack.add_child(CareerFifa.section(LocalText.message("TOURNAMENT BRACKET · %s · %s") % [event.name, LocalText.division(event.division(hub.session.profile))], CareerStyle.BLUE, size.x * 0.66 - 36.0))
	var view: CareerBracketView = CareerBracketView.create(cup, Vector2(size.x * 0.66 - 36.0, size.y - 80.0))
	stack.add_child(view)
	_build_opponent(cup)


func _build_opponent(cup: CareerTournament) -> void:
	var width: float = size.x * 0.34 - 16.0
	var side: PanelContainer = CareerFifa.box(Vector2(width, size.y), Color(CareerFifa.DARK, 0.92))
	side.position = Vector2(size.x * 0.66 + 16.0, 0.0)
	side.size = Vector2(width, size.y)
	add_child(side)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	side.add_child(stack)
	var rival: CareerTournament.Entrant = cup.next_opponent()
	stack.add_child(_event_strip(_event(), width - 36.0))
	stack.add_child(CareerFifa.section(LocalText.message("NEXT OPPONENT · %s") % LocalText.message(cup.round_title()), CareerStyle.FOCUS, width - 36.0))
	if rival != null:
		stack.add_child(CareerFifa.text(rival.name, 36, CareerStyle.TEXT, true))
		stack.add_child(CareerFifa.text(LocalText.message("%s · OVR %d · %s") % [rival.gym, rival.overall, LocalText.label(rival.style_name())], 18, CareerStyle.MUTED, false))
		stack.add_child(CareerFifa.wrap(LocalText.message("SCOUTING: %s") % LocalText.message(GamePlan.summary(rival.archetype)), 16, CareerStyle.TEXT, width - 36.0))
		stack.add_child(scouting_traits(rival))
		stack.add_child(CareerFifa.text(rival_condition(rival), 16, CareerStyle.AMBER if rival.stamina_ceiling < 0.9 else CareerStyle.MUTED, true))
		stack.add_child(CareerFifa.text(LocalText.message("YOU: OVR %d · %s") % [hub.session.overall(), str(hub.session.state.gym()["name"])], 18, CareerStyle.BLUE.lightened(0.3), true))
	stack.add_child(CareerFifa.text("YOUR STAMINA CEILING", 18, CareerStyle.MUTED, true))
	var meter: CareerMeter = CareerMeter.create(CareerStyle.GREEN if cup.stamina_ceiling >= 0.9 else CareerStyle.AMBER, Vector2(width - 60.0, 18.0), 100.0)
	meter.set_value(cup.stamina_ceiling * 100.0)
	stack.add_child(meter)
	stack.add_child(CareerFifa.text("%d%%" % roundi(cup.stamina_ceiling * 100.0), 34, CareerStyle.TEXT, true))
	for line: String in _ceiling_reasons(cup):
		stack.add_child(CareerFifa.text(line, 16, CareerStyle.AMBER, true))
	step_button = CareerFifa.option("✕  STEP ON THE MAT", CareerFifa.CYAN, width - 36.0)
	step_button.pressed.connect(hub.step_on_the_mat)
	stack.add_child(step_button)


static func scouting_traits(rival: CareerTournament.Entrant) -> Control:
	## The rival's traits with their level (I / II / III), or "NO TRAITS".
	var row: HBoxContainer = CareerStyle.hbox(10)
	if rival.traits.is_empty():
		row.add_child(CareerFifa.text("TRAITS: NONE", 16, CareerStyle.MUTED, true))
		return row
	row.add_child(CareerFifa.text("TRAITS:", 16, CareerStyle.MUTED, true))
	for id: String in rival.traits:
		var picture: TextureRect = TextureRect.new()
		picture.texture = CareerIcons.texture(FighterTraits.icon(id), 40.0)
		picture.custom_minimum_size = Vector2(40.0, 40.0)
		picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
		picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
		row.add_child(picture)
		row.add_child(CareerFifa.text("%s %s" % [FighterTraits.display_name(id), ["", "I", "II", "III"][int(rival.traits[id])]], 15, CareerStyle.TEXT, true))
	return row


func _event_strip(event: CareerCalendar.CareerEvent, width: float) -> Control:
	## Event banner beside its city, stream and rules: where and what is at stake.
	var row: HBoxContainer = CareerStyle.hbox(18)
	row.add_child(CareerStyle.event_mark(event, Vector2(190.0, 190.0)))
	var text: VBoxContainer = CareerStyle.vbox(6)
	text.alignment = BoxContainer.ALIGNMENT_CENTER
	text.add_child(CareerFifa.wrap(LocalText.proper(event.name), 26, CareerStyle.TEXT, width - 220.0))
	text.add_child(CareerFifa.text("%s  ·  %s %d" % [event.city, LocalText.message(CareerCalendar.month_name(event.month)), event.year], 17, CareerStyle.MUTED, true))
	text.add_child(CareerStyle.logo(str(CareerCatalog.STREAMS[event.stream]["logo"]), Vector2(150.0, 46.0)))
	text.add_child(CareerFifa.wrap(event.rules_text, 15, CareerStyle.MUTED, width - 220.0))
	row.add_child(text)
	return row


static func _live(button: Button) -> bool:
	return button != null and is_instance_valid(button) and button.is_inside_tree()


static func rival_condition(rival: CareerTournament.Entrant) -> String:
	## What the scouting knows about how the rival arrives: his stamina
	## ceiling and why (camp fatigue, bus trip). Example: "RIVAL STAMINA 75%, HEAVY CAMP"
	var reasons: PackedStringArray = []
	if rival.camp_fatigue >= 50:
		reasons.append(LocalText.label("HEAVY CAMP"))
	if rival.travel == "budget":
		reasons.append(LocalText.label("CAME BY BUS"))
	var text: String = LocalText.label("RIVAL STAMINA %d%%") % roundi(rival.stamina_ceiling * 100.0)
	return text if reasons.is_empty() else "%s, %s" % [text, ", ".join(reasons)]


func _ceiling_reasons(cup: CareerTournament) -> PackedStringArray:
	var state: CareerState = hub.session.state
	var lines: PackedStringArray = PackedStringArray()
	if cup.travel == "budget":
		lines.append("PENALTY: -15% FROM BUDGET BUS TRAVEL")
	if state.monthly_fatigue >= 50:
		lines.append(LocalText.message("PENALTY: %s FROM CAMP FATIGUE (%d)") % ["-25%" if state.monthly_fatigue >= CareerWeek.INJURY_FATIGUE else "-10%", state.monthly_fatigue])
	if state.injured:
		lines.append("PENALTY: -10% FROM INJURY")
	if CareerCondition.rusty(state):
		lines.append(LocalText.message("PENALTY: -5%% FROM RUST (NO SPARRING OR BOUT IN %d WEEKS)") % CareerCondition.RUST_WEEKS)
	if cup.bouts_played > 0:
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
	CareerFifa.photo(self, "cj-post-interview.jpg", Rect2(0.0, 0.0, width, size.y), Vector2(0.62, 0.3))
	CareerFifa.gradient(self, Rect2(0.0, 0.0, width, size.y), Color(UiTokens.PAPER, 0.9), Color(UiTokens.PAPER, 0.6), 180.0)
	var card: PanelContainer = CareerFifa.box(Vector2(width, size.y), Color(UiTokens.PAPER, 0.0))
	card.size = Vector2(width, size.y)
	add_child(card)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	card.add_child(stack)
	_fill_result(stack, summary, width - 36.0)
	if _interview_due(summary) and summary.interview_posted.is_empty():
		_build_interview(summary, width)
	else:
		_build_headline_only(summary, width)


func _fill_result(stack: VBoxContainer, summary: CareerResults.Summary, width: float) -> void:
	var event: CareerCalendar.CareerEvent = _event()
	var title: String = LocalText.message("VICTORY · %s" if summary.won else "DEFEAT · %s") % LocalText.message("SUBMISSION" if summary.method == "submission" else summary.method.to_upper())
	stack.add_child(CareerFifa.section(LocalText.message("POST-FIGHT SUMMARY · %s") % event.name, CareerStyle.GREEN if summary.won else CareerStyle.ALERT, width))
	var names: String = LocalText.message("%s DEF. %s") % [hub.session.athlete_name(), summary.opponent] if summary.won else LocalText.message("%s DEF. %s") % [summary.opponent, hub.session.athlete_name()]
	var top: HBoxContainer = CareerStyle.hbox(22)
	top.add_child(CareerStyle.event_mark(event, Vector2(210.0, 210.0)))
	var result: VBoxContainer = CareerStyle.vbox(8)
	result.alignment = BoxContainer.ALIGNMENT_CENTER
	result.add_child(CareerFifa.text(title, 44, CareerStyle.GREEN if summary.won else CareerStyle.ALERT, true))
	result.add_child(CareerFifa.wrap(names.to_upper(), 26, CareerStyle.TEXT, width - 250.0))
	result.add_child(CareerFifa.text("%s, %s" % [LocalText.label(LocalText.division(event.division(hub.session.profile))), event.city], 17, CareerStyle.MUTED, true))
	top.add_child(result)
	stack.add_child(top)
	if summary.event_over and summary.placement > 0:
		var podium: HBoxContainer = CareerStyle.hbox(12)
		podium.add_child(CareerBadge.medal(summary.placement, 44.0))
		var points: String = LocalText.message("  ·  +%d IBJJF PTS") % summary.ranking_points if summary.ranking_points > 0 else ""
		podium.add_child(CareerFifa.text(LocalText.message("%s MEDAL%s") % [["GOLD", "SILVER", "BRONZE"][summary.placement - 1], points], 26, CareerStyle.GOLD, true))
		stack.add_child(podium)
	stack.add_child(_tile("NET EARNINGS", CareerStyle.money(summary.net()), ", ".join(PackedStringArray(summary.earnings.keys())) if not summary.earnings.is_empty() else LocalText.message("No purse at this event"), CareerStyle.GREEN))
	stack.add_child(_tile("SKILL POINTS", LocalText.message("+%d SP") % summary.skill_points, LocalText.message("%d per bout + %d win + %d submission") % [CafProfile.POINTS_PER_BOUT, CafProfile.POINTS_PER_WIN, CafProfile.POINTS_PER_SUBMISSION_WIN], CareerStyle.BLUE.lightened(0.3)))
	stack.add_child(_tile("HYPE", CareerStyle.signed(summary.hype), LocalText.message("Highlight finish" if summary.method == "submission" and summary.won else "Broadcast exposure"), CareerStyle.AMBER))
	continue_button = CareerFifa.option("✕  %s" % LocalText.message("CONTINUE TO NEXT BOUT" if not summary.event_over else "CONTINUE TO NEXT WEEK"), CareerFifa.CYAN, width)
	continue_button.pressed.connect(_continue)
	stack.add_child(continue_button)


func _tile(caption: String, value: String, detail: String, color: Color) -> Control:
	var row: HBoxContainer = CareerStyle.hbox(16)
	var left: VBoxContainer = CareerStyle.vbox(0)
	left.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	left.add_child(CareerFifa.text(caption, 16, CareerStyle.MUTED, true))
	left.add_child(CareerFifa.text(detail, 15, CareerStyle.MUTED))
	row.add_child(left)
	row.add_child(CareerFifa.text(value, 40, color, true))
	var box: PanelContainer = CareerFifa.box(Vector2.ZERO, Color(UiTokens.PAPER, 0.82))
	box.add_child(row)
	return box


func _interview_due(summary: CareerResults.Summary) -> bool:
	## Automatic after the event: podium, a finish, or a main-card bout.
	var event: CareerCalendar.CareerEvent = _event()
	return summary.event_over and (summary.placement > 0 or summary.method == "submission" or event.invite_only)


func _right_panel(width: float) -> VBoxContainer:
	var panel_box: PanelContainer = CareerFifa.box(Vector2(width, size.y), Color(CareerFifa.DARK, 0.96))
	panel_box.position = Vector2(size.x - width, 0.0)
	panel_box.size = Vector2(width, size.y)
	add_child(panel_box)
	var stack: VBoxContainer = CareerStyle.vbox(14)
	panel_box.add_child(stack)
	return stack


func _build_interview(summary: CareerResults.Summary, width: float) -> void:
	var stack: VBoxContainer = _right_panel(width)
	stack.add_child(CareerFifa.section("PUSH PRESS BJJ — POST-EVENT INTERVIEW", CareerStyle.FOCUS, width - 36.0))
	stack.add_child(CareerStyle.logo(CareerCatalog.MEDIA_DIR + "push_press_bjj.png", Vector2(420.0, 96.0)))
	stack.add_child(CareerFifa.wrap("\"%s\"" % CareerMedia.interview_question(summary, _event().name), 26, CareerStyle.TEXT, width - 36.0))
	var humble: Button = CareerFifa.option("✕  HUMBLE / RESPECTFUL", CareerStyle.BLUE, width - 36.0)
	humble.pressed.connect(_answer.bind(true))
	stack.add_child(humble)
	stack.add_child(_talk_line(true, width - 36.0))
	var callout: Button = CareerFifa.option("□  CALLOUT / TRASH TALK", CareerStyle.FOCUS, width - 36.0)
	callout.pressed.connect(_answer.bind(false))
	stack.add_child(callout)
	stack.add_child(_talk_line(false, width - 36.0))
	interview_buttons.assign([humble, callout])
	headline_label = CareerFifa.wrap(LocalText.message("MATFEED HEADLINE PREVIEW: %s") % summary.headline, 18, CareerStyle.MUTED, width - 36.0)
	stack.add_child(headline_label)
	_bout_report(stack, summary, width - 36.0)


func _talk_line(humble: bool, width: float) -> Label:
	## What the answer does to the image, the sponsors and the next bout.
	return CareerFifa.wrap("; ".join(CareerImage.consequences(hub.session.state, humble)), 17, CareerStyle.MUTED, width)


func _build_headline_only(summary: CareerResults.Summary, width: float) -> void:
	var stack: VBoxContainer = _right_panel(width)
	stack.add_child(CareerFifa.section("MATFEED HEADLINE PREVIEW", CareerStyle.BLUE, width - 36.0))
	var outlet: Dictionary = CareerCatalog.OUTLETS[summary.outlet]
	stack.add_child(CareerStyle.logo(str(outlet["logo"]), Vector2(220.0, 90.0)))
	stack.add_child(CareerFifa.text(LocalText.message("%s · JUST NOW") % outlet["name"], 18, CareerStyle.TEXT, true))
	stack.add_child(CareerFifa.wrap("\"%s\"" % summary.headline, 26, CareerStyle.TEXT, width - 36.0))
	if not summary.interview_posted.is_empty():  # answered at the reporter, in the arena
		stack.add_child(CareerFifa.wrap(LocalText.message("POSTED TO MATFEED: %s") % summary.interview_posted, 18, CareerStyle.MUTED, width - 36.0))
	if not summary.event_over and summary.won:
		stack.add_child(CareerFifa.wrap(LocalText.message("Your stamina ceiling recovers only partially before the next match (-5% per fight won today)."), 17, CareerStyle.AMBER, width - 36.0))
	_bout_report(stack, summary, width - 36.0)


static func trait_line(row: Dictionary) -> String:
	## "SWEEPER +2 · 5 / 8 FOR LEVEL II" or "SWEEPER LEVEL II!"
	var id: String = str(row["id"])
	var level: int = int(row["level"])
	var name: String = FighterTraits.display_name(id)
	if bool(row["leveled"]):
		return LocalText.message("%s REACHED LEVEL %s!") % [name, ["", "I", "II", "III"][level]]
	if level >= FighterTraits.MAX_LEVEL:
		return LocalText.message("%s +%d (GOLD)") % [name, int(row["gained"])]
	return LocalText.message("%s +%d  ·  %d / %d FOR LEVEL %s") % [
		name, int(row["gained"]), int(row["progress"]), FighterTraits.next_goal(id, level), ["", "I", "II", "III"][level + 1]
	]


func _bout_report(stack: VBoxContainer, summary: CareerResults.Summary, width: float) -> void:
	## What the fighter did (BoutStats) and what it gave the traits.
	if not summary.action_lines.is_empty():
		stack.add_child(CareerFifa.section("THIS BOUT · DONE / TRIED", CareerStyle.BLUE, width))
		stack.add_child(CareerFifa.wrap("   ".join(PackedStringArray(summary.action_lines.slice(0, 8))), 16, CareerStyle.TEXT, width))
	if not summary.trait_lines.is_empty() or not summary.new_slots.is_empty():
		stack.add_child(CareerFifa.section("TRAIT PROGRESS", CareerStyle.GOLD, width))
		for row: Dictionary in summary.trait_lines:
			stack.add_child(CareerFifa.text(trait_line(row), 17, CareerStyle.GOLD if bool(row["leveled"]) else CareerStyle.TEXT, true))
		for milestone: String in summary.new_slots:
			stack.add_child(CareerFifa.text(LocalText.message("NEW TRAIT SLOT · %s") % CareerState.MILESTONE_TITLES.get(milestone, milestone), 17, CareerStyle.GREEN, true))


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
	if CareerWarmupLobby.due(hub.session, summary):
		CareerWarmupLobby.start(hub.session, hub)  # operator 13/12/2026: wait in the warm-up area
		return
	if summary != null and not summary.event_over:
		hub.session.last_summary = null
		hub.open_fight_day(false)
		return
	hub.close_fight_day()
