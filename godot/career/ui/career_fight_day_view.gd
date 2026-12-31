class_name CareerFightDayView
extends CareerTab
## FIGHT DAY (spec "composicao" §4, "UX e fluxo" §4):
## - TOURNAMENT BRACKET: the 8 / 16-man tree with the player's path in blue
##   and red, the next opponent (name, gym, OVR, archetype), the stamina
##   ceiling left (fatigue and wear of earlier fights) and
##   ✕ STEP ON THE MAT -> loading screen -> arena;
##   A UFC BJJ title bout shows its poster (TitlePoster) instead of the tree;
## - EVENT SUMMARY (operator 24/12/2026: "nesse pós eventos do menu da carreira vai ter
##   quanto embolsamos do evento, qual performance de cada luta"): the result, what the
##   event paid line by line, the followers and one row per bout with its grade; with the
##   event over, the athlete's own post (CareerSocial) in place of the Push Press
##   interview, which is only given at the reporter, in the arena.
## Career UI v2 look: the tournament hall behind the bracket and the referee
## raising the winner's arm behind the summary (photos tournament-hall and
## cj-post-interview), square panels, cyan calls to action.
## Example: hub.open_fight_day(false)

const PANEL_FILL: Color = Color(UiTokens.PAPER, 0.80)

var show_summary: bool = false
var step_button: Button
var continue_button: Button
var post_buttons: Array[Button] = []
var bout_rows: Array[Control] = []
var headline_label: Label
## The call of a title bout, in place of the bracket.
var poster: TitlePoster


func prompts() -> String:
	var summary_prompt: String = "✕ POST" if not post_buttons.is_empty() else "✕ CONTINUE"
	return CareerFifa.format_pad_prompts([summary_prompt if show_summary else "✕ STEP ON THE MAT"], CareerHub.FOOTER_PX)


func refresh() -> void:
	clear()
	poster = null
	step_button = null
	continue_button = null
	post_buttons.clear()
	bout_rows.clear()
	if show_summary and hub.session.last_summary != null:
		_build_summary()
	elif hub.session.cup != null:
		_build_bracket()


func primary() -> void:
	pass


func secondary() -> void:
	pass


func _event() -> CareerCalendar.CareerEvent:
	return CareerCalendar.event_by_id(hub.session.event_id)


func _build_bracket() -> void:
	var cup: CareerTournament = hub.session.cup
	var event: CareerCalendar.CareerEvent = _event()
	CareerFifa.photo(self, "ufc-bjj-match.jpg" if cup.title_bout else "tournament-hall.jpg", Rect2(Vector2.ZERO, size), Vector2(0.5, 0.45))
	CareerFifa.gradient(self, Rect2(Vector2.ZERO, size), Color(CareerFifa.NAVY, 0.82), Color(CareerFifa.NAVY, 0.45), 90.0)
	if cup.title_bout:
		_build_poster(event)
	else:
		_build_tree(cup, event)
	_build_opponent(cup)


func _build_poster(event: CareerCalendar.CareerEvent) -> void:
	## One bout for the belt has no bracket to show: its call takes the place.
	poster = TitlePoster.create(TitlePoster.facts(hub.session, event), hub.session.profile, size.y)
	poster.position = Vector2((size.x * 0.66 - poster.size.x) * 0.5, 0.0)
	add_child(poster)


func _build_tree(cup: CareerTournament, event: CareerCalendar.CareerEvent) -> void:
	var tree: PanelContainer = CareerFifa.box(Vector2(size.x * 0.66, size.y), PANEL_FILL)
	tree.size = Vector2(size.x * 0.66, size.y)
	add_child(tree)
	var stack: VBoxContainer = CareerStyle.vbox(12)
	tree.add_child(stack)
	stack.add_child(CareerFifa.section(LocalText.message("TOURNAMENT BRACKET · %s · %s") % [event.name, LocalText.division(event.division(hub.session.profile))], CareerStyle.BLUE, size.x * 0.66 - 36.0))
	var view: CareerBracketView = CareerBracketView.create(cup, Vector2(size.x * 0.66 - 36.0, size.y - 80.0))
	stack.add_child(view)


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
		stack.add_child(CareerFifa.text(LocalText.message("%s · OVR %d · %s") % [rival.gym, rival.overall, LocalText.label(rival.style_name())] + CareerRelations.tag(hub.session.state, rival.roster_id), 18, CareerStyle.MUTED, false))
		var brand: String = RivalSponsors.brand_of(hub.session.state, rival.roster_id)
		if not brand.is_empty():
			stack.add_child(CareerFifa.text(LocalText.message("SPONSOR: %s") % str(CareerCatalog.sponsor(brand)["name"]).to_upper(), 16, CareerStyle.MUTED, true))
		stack.add_child(CareerFifa.wrap(LocalText.message("SCOUTING: %s") % LocalText.message(GamePlan.summary(rival.archetype)) + "\n" + FightStyle.scouting(rival.style, rival.archetype), 16, CareerStyle.TEXT, width - 36.0))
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
	var row: HFlowContainer = HFlowContainer.new()
	row.add_theme_constant_override("h_separation", 10)
	row.add_theme_constant_override("v_separation", 4)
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
	## ceiling and the camp behind it. Example: "RIVAL STAMINA 75%, HEAVY CAMP"
	var text: String = LocalText.label("RIVAL STAMINA %d%%") % roundi(rival.stamina_ceiling * 100.0)
	return "%s, %s" % [text, LocalText.label("HEAVY CAMP")] if rival.camp_fatigue >= 50 else text


func _ceiling_reasons(cup: CareerTournament) -> PackedStringArray:
	var state: CareerState = hub.session.state
	var lines: PackedStringArray = PackedStringArray()
	if state.monthly_fatigue >= 50:
		lines.append(LocalText.message("PENALTY: %s FROM CAMP FATIGUE (%d)") % ["-25%" if state.monthly_fatigue >= CareerWeek.INJURY_FATIGUE else "-10%", state.monthly_fatigue])
	if state.injured:
		lines.append(LocalText.message("PENALTY: -%d%% FROM INJURY (%s)") % [roundi(CareerInjury.ceiling_loss(state) * 100.0), CareerInjury.title(state)])
	if CareerCondition.rusty(state):
		lines.append(LocalText.message("PENALTY: -5%% FROM RUST (NO SPARRING OR BOUT IN %d WEEKS)") % CareerCondition.RUST_WEEKS)
	if cup.bouts_played > 0:
		lines.append("WEAR: -5% PER FIGHT ALREADY WON TODAY")
	return lines


func focus_default() -> void:
	if not is_inside_tree():
		return
	if not post_buttons.is_empty():
		post_buttons[0].grab_focus()
	elif _live(continue_button):
		continue_button.grab_focus()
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
	if summary.event_over and summary.social_posted.is_empty():
		_build_post(summary, width)
	else:
		_build_headline_only(summary, width)


func _fill_result(stack: VBoxContainer, summary: CareerResults.Summary, width: float) -> void:
	var event: CareerCalendar.CareerEvent = _event()
	var title: String = LocalText.message("VICTORY · %s" if summary.won else "DEFEAT · %s") % LocalText.message("SUBMISSION" if summary.method == "submission" else summary.method.to_upper())
	stack.add_child(CareerFifa.section(LocalText.message("EVENT SUMMARY · %s" if summary.event_over else "POST-FIGHT SUMMARY · %s") % event.name, CareerStyle.GREEN if summary.won else CareerStyle.ALERT, width))
	var names: String = LocalText.message("%s DEF. %s") % [hub.session.athlete_name(), summary.opponent] if summary.won else LocalText.message("%s DEF. %s") % [summary.opponent, hub.session.athlete_name()]
	var top: HBoxContainer = CareerStyle.hbox(22)
	top.add_child(CareerStyle.event_mark(event, Vector2(150.0, 150.0)))
	var result: VBoxContainer = CareerStyle.vbox(6)
	result.alignment = BoxContainer.ALIGNMENT_CENTER
	result.add_child(CareerFifa.text(title, 40, CareerStyle.GREEN if summary.won else CareerStyle.ALERT, true))
	result.add_child(CareerFifa.wrap(names.to_upper(), 22, CareerStyle.TEXT, width - 190.0))
	result.add_child(CareerFifa.text("%s, %s" % [LocalText.label(LocalText.division(event.division(hub.session.profile))), event.city], 17, CareerStyle.MUTED, true))
	if summary.event_over and summary.placement > 0:
		var podium: HBoxContainer = CareerStyle.hbox(12)
		podium.add_child(CareerBadge.medal(summary.placement, 36.0))
		var points: String = LocalText.message("  ·  +%d IBJJF PTS") % summary.ranking_points if summary.ranking_points > 0 else ""
		podium.add_child(CareerFifa.text(LocalText.message("%s MEDAL%s") % [LocalText.message(["GOLD", "SILVER", "BRONZE"][summary.placement - 1]), points], 24, CareerStyle.GOLD, true))
		result.add_child(podium)
	top.add_child(result)
	stack.add_child(top)
	var bouts: Array[Dictionary] = CareerResults.event_bouts(hub.session.state)
	_fill_takings(stack, summary, bouts, width)
	_fill_bouts(stack, bouts, width)
	var onward: String = "CONTINUE TO NEXT BOUT" if not summary.event_over else ("CONTINUE WITHOUT POSTING" if summary.social_posted.is_empty() else "CONTINUE TO NEXT WEEK")
	continue_button = CareerFifa.option("✕  %s" % LocalText.message(onward), CareerFifa.CYAN, width)
	continue_button.pressed.connect(_continue)
	stack.add_child(continue_button)


func _fill_takings(stack: VBoxContainer, summary: CareerResults.Summary, bouts: Array[Dictionary], width: float) -> void:
	## What the event paid, line by line, and what it did to the followers.
	var lines: Dictionary = CareerResults.event_earnings(bouts)
	var details: PackedStringArray = []
	var cash: int = 0
	var followers: int = 0
	for key: String in lines:
		var line: String = LocalText.label("%s QUEST") % key.trim_suffix(" QUEST") if key.ends_with(" QUEST") else LocalText.label(key)
		details.append("%s %s" % [line, CareerStyle.money(lines[key])])
	for bout: Dictionary in bouts:
		cash += int(bout.get("cash", 0))
		followers += int(bout.get("followers", 0))
	stack.add_child(_tile("POCKETED AT THE EVENT", CareerStyle.money(cash), "  ·  ".join(details) if not details.is_empty() else LocalText.message("No purse at this event"), CareerStyle.GREEN, width))
	stack.add_child(_tile("FOLLOWERS", CareerStyle.signed(followers), summary.gesture_line() if not summary.gesture.is_empty() else LocalText.message("Highlight finish" if summary.method == "submission" and summary.won else "Broadcast exposure"), CareerStyle.AMBER, width))


func _fill_bouts(stack: VBoxContainer, bouts: Array[Dictionary], width: float) -> void:
	## One row per bout of the event: result, rival, how, the grade and what it paid.
	stack.add_child(CareerFifa.section("BOUT BY BOUT · GRADE · MC", CareerStyle.BLUE, width))
	var tight: bool = bouts.size() > 5  # a division and its Absolute: up to eight rows
	var table: VBoxContainer = CareerStyle.vbox(0 if tight else 6)
	var box: PanelContainer = CareerFifa.box(Vector2.ZERO, Color(UiTokens.PAPER, 0.82))  # over the photo
	box.add_child(table)
	stack.add_child(box)
	for bout: Dictionary in bouts:
		var won: bool = bool(bout.get("won", false))
		var method: String = str(bout.get("method", ""))
		var row: HBoxContainer = CareerStyle.hbox(14)
		row.add_child(_cell(LocalText.label("WIN" if won else "LOSS"), 96.0, CareerStyle.GREEN if won else CareerStyle.ALERT, tight))
		var rival: Label = _cell(str(bout.get("opponent", "")).to_upper(), 0.0, CareerStyle.TEXT, tight)
		rival.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		rival.clip_text = true
		row.add_child(rival)
		row.add_child(_cell(LocalText.message("SUBMISSION" if method == "submission" else method.to_upper()), 190.0, CareerStyle.MUTED, tight))
		row.add_child(_cell(str(bout.get("grade", "")) if not str(bout.get("grade", "")).is_empty() else "-", 46.0, CareerStyle.GOLD, tight))
		var paid: Label = _cell(CareerStyle.money(int(bout.get("cash", 0))), 130.0, CareerStyle.TEXT, tight)
		paid.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		row.add_child(paid)
		bout_rows.append(row)
		table.add_child(row)


static func _cell(content: String, width: float, color: Color, tight: bool) -> Label:
	var label: Label = CareerFifa.text(content, 16 if tight else 18, color, true)
	label.custom_minimum_size.x = width
	return label


func _tile(caption: String, value: String, detail: String, color: Color, width: float) -> Control:
	var row: HBoxContainer = CareerStyle.hbox(16)
	var left: VBoxContainer = CareerStyle.vbox(0)
	left.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	left.add_child(CareerFifa.text(caption, 16, CareerStyle.MUTED, true))
	left.add_child(CareerFifa.wrap(detail, 15, CareerStyle.MUTED, width - 300.0))
	row.add_child(left)
	row.add_child(CareerFifa.text(value, 36, color, true))
	var box: PanelContainer = CareerFifa.box(Vector2.ZERO, Color(UiTokens.PAPER, 0.82))
	box.add_child(row)
	return box


func _right_panel(width: float) -> VBoxContainer:
	var panel_box: PanelContainer = CareerFifa.box(Vector2(width, size.y), Color(CareerFifa.DARK, 0.96))
	panel_box.position = Vector2(size.x - width, 0.0)
	panel_box.size = Vector2(width, size.y)
	add_child(panel_box)
	var stack: VBoxContainer = CareerStyle.vbox(14)
	panel_box.add_child(stack)
	return stack


func _build_post(summary: CareerResults.Summary, width: float) -> void:
	## The athlete's own post about the event (CareerSocial), each with what it does.
	var stack: VBoxContainer = _right_panel(width)
	var state: CareerState = hub.session.state
	stack.add_child(CareerFifa.section("MATFEED · POST ABOUT THE EVENT", CareerStyle.FOCUS, width - 36.0))
	for kind: String in CareerSocial.kinds(state):
		var button: Button = CareerFifa.option(str(CareerSocial.TITLES[kind]), CareerStyle.BLUE if kind != CareerSocial.CALLOUT else CareerStyle.FOCUS, width - 36.0)
		button.pressed.connect(_post.bind(kind))
		stack.add_child(button)
		stack.add_child(CareerFifa.wrap("; ".join(CareerSocial.consequences(state, summary, kind)), 17, CareerStyle.MUTED, width - 36.0))
		post_buttons.append(button)
	headline_label = CareerFifa.wrap(LocalText.message("MATFEED HEADLINE PREVIEW: %s") % summary.headline, 18, CareerStyle.MUTED, width - 36.0)
	stack.add_child(headline_label)
	_bout_report(stack, summary, width - 36.0)


func _build_headline_only(summary: CareerResults.Summary, width: float) -> void:
	var stack: VBoxContainer = _right_panel(width)
	stack.add_child(CareerFifa.section("MATFEED HEADLINE PREVIEW", CareerStyle.BLUE, width - 36.0))
	var outlet: Dictionary = CareerCatalog.OUTLETS[summary.outlet]
	stack.add_child(CareerStyle.logo(str(outlet["logo"]), Vector2(220.0, 90.0)))
	stack.add_child(CareerFifa.text(LocalText.message("%s · JUST NOW") % outlet["name"], 18, CareerStyle.TEXT, true))
	stack.add_child(CareerFifa.wrap("\"%s\"" % summary.headline, 26, CareerStyle.TEXT, width - 36.0))
	for posted: String in [summary.interview_posted, summary.social_posted]:  # at the reporter, and his own
		if not posted.is_empty():
			stack.add_child(CareerFifa.wrap(LocalText.message("POSTED TO MATFEED: %s") % posted, 18, CareerStyle.MUTED, width - 36.0))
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


func _post(kind: String) -> void:
	if post_buttons.is_empty():
		return
	var text: String = CareerSocial.publish(hub.session.state, hub.session.last_summary, kind)
	hub.session.save()
	headline_label.text = LocalText.message("POSTED TO MATFEED: %s") % text
	for button: Button in post_buttons:
		button.disabled = true
		button.focus_mode = Control.FOCUS_NONE
	post_buttons.clear()
	continue_button.text = LocalText.label("CONTINUE TO NEXT WEEK")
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
