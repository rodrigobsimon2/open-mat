class_name CareerTrainingTab
extends CareerTab
## TRAINING (spec v2 §3.2 / UX §2.2), two columns 51% | 49%:
## - WEEKLY CAMP: pick and preview an activity in the block's modal;
## - FIGHTER HYPE & MILESTONES: hype, the next milestones and the academy
##   (✕ opens the academy directory, where teaching is switched on and off);
## - TRAITS: the equipped traits and the slots (01/12/2026, AGENTS.md);
##   ✕ opens the trait shop (CareerTraitsModal);
## - DRILL FOCUS: PASSING (ground top offense), SUBMISSIONS and TAKEDOWNS
##   ratings; ✕ opens all 13 ratings to spend skill points.
## Photos: roger-gracie-adcc, diogo-baby-shark, pawel-training.
## Example: (hub.tabs[1] as CareerTrainingTab).slot_buttons[0].pressed.emit()

const DRILL_RATINGS: Array = [
	["PASSING", "top_offense"], ["SUBMISSIONS", "submission_offense"], ["TAKEDOWNS", "takedown_offense"]
]

var slot_buttons: Array[Button] = []
var run_button: Button
var hype_tile: Button
var traits_tile: Button
var drill_tile: Button
var _focused_slot: int = -1


func build() -> void:
	pass


func refresh() -> void:
	var keep: int = _focused()
	clear()
	slot_buttons.clear()
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [0.51, 0.49])
	var rows: PackedFloat32Array = CareerFifa.split(size.y, [0.38, 0.24, 0.38])
	var right_x: float = columns[0] + CareerFifa.GAP
	_camp(Rect2(0.0, 0.0, columns[0], size.y))
	hype_tile = _hype(Rect2(right_x, 0.0, columns[1], rows[0]))
	traits_tile = _traits(Rect2(right_x, rows[0] + CareerFifa.GAP, columns[1], rows[1]))
	drill_tile = _drill_focus(Rect2(right_x, rows[0] + rows[1] + CareerFifa.GAP * 2.0, columns[1], rows[2]))
	_link_focus()
	if keep >= 0 and keep < slot_buttons.size():
		_focused_slot = keep


func _focused() -> int:
	for index: int in range(slot_buttons.size()):
		if is_instance_valid(slot_buttons[index]) and slot_buttons[index].has_focus():
			return index
	return _focused_slot


func focus_default() -> void:
	if not slot_buttons.is_empty():
		slot_buttons[maxi(0, _focused_slot)].grab_focus()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ CHOOSE ACTIVITY")


func _camp(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.DARK)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.photo(tile, "roger-gracie-adcc.jpg", Rect2(Vector2.ZERO, rect.size), Vector2(0.64, 0.5))
	CareerFifa.gradient(tile, Rect2(Vector2.ZERO, rect.size), Color(UiTokens.PAPER, 0.94), Color(UiTokens.PAPER_3, 0.55), 90.0)
	CareerFifa.place(tile, CareerFifa.title("WEEKLY CAMP", 46, UiTokens.INK), Vector2(24.0, 18.0))
	var planned: int = 0
	for index: int in range(CareerState.SLOT_COUNT):
		planned += int(not state.slots[index].is_empty() or CareerWeek.reserved(state, index))
	var fill: String = LocalText.message("(%d/%d BLOCKS) · ✕ CHOOSE AN ACTIVITY") % [planned, CareerState.SLOT_COUNT]
	CareerFifa.place(tile, CareerFifa.glyph_text(fill, 24, Color(UiTokens.INK, 0.85), 700), Vector2(24.0, 70.0))
	_condition_line(tile, rect.size.x)
	var event: CareerCalendar.CareerEvent = CareerWeek.week_event(state)
	var rows: int = CareerState.SLOT_COUNT + int(event != null)
	var top: float = 124.0
	var row_gap: float = 8.0
	var row_height: float = minf(96.0, (rect.size.y - top - 112.0 - row_gap * (rows - 1)) / rows)
	for index: int in range(CareerState.SLOT_COUNT):
		var position: Vector2 = Vector2(24.0, top + index * (row_height + row_gap))
		slot_buttons.append(_slot(tile, index, Rect2(position, Vector2(rect.size.x - 48.0, row_height))))
	if event != null:
		var position: Vector2 = Vector2(24.0, top + CareerState.SLOT_COUNT * (row_height + row_gap))
		_event_row(tile, event, Rect2(position, Vector2(rect.size.x - 48.0, row_height)))
	_projection(tile, rect)


func _condition_line(tile: Control, width: float) -> void:
	## Fatigue now and where this plan leaves the athlete next week (CareerCondition).
	var state: CareerState = hub.session.state
	var next: Vector2i = CareerCondition.projection(state, week_total(state))
	var text: String = LocalText.message("FATIGUE %d · NEXT WEEK: FATIGUE %d, ENERGY %d") % [state.monthly_fatigue, next.x, next.y]
	var ink: Color = CareerStyle.AMBER if next.y < CareerState.FULL_ENERGY else UiTokens.INK_2
	var label: Label = CareerFifa.title(text, 20, ink, 700)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	CareerFifa.place(tile, label, Vector2(260.0, 32.0), Vector2(width - 284.0, 26.0))


func _event_row(tile: Control, event: CareerCalendar.CareerEvent, rect: Rect2) -> void:
	var row: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_3)
	CareerFifa.place(tile, row, rect.position)
	var name: Label = CareerFifa.title(LocalText.proper(event.name), 30, UiTokens.INK)
	name.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(row, name, Vector2(20, 8), Vector2(rect.size.x - 40, 34))
	var wear: String = LocalText.message("EVENT WEEKEND   ·   -%d ENERGY   ·   +%d FATIGUE PER BOUT") % [CareerWeek.EVENT_ENERGY, CareerCondition.bout_fatigue(hub.session.state)]
	CareerFifa.place(row, CareerFifa.title(wear, 18, CareerFifa.MUTED_LIGHT), Vector2(20, 48))


func _slot(tile: Control, index: int, rect: Rect2) -> Button:
	var state: CareerState = hub.session.state
	var button: Button = CareerFifa.tile(rect.size, Color(UiTokens.PAPER, 0.78))
	CareerFifa.place(tile, button, rect.position, rect.size)
	var accent: ColorRect = ColorRect.new()
	accent.color = UiTokens.INK  # cyan is only the focus
	CareerFifa.place(button, accent, Vector2.ZERO, Vector2(4.0, rect.size.y))
	CareerFifa.place(button, CareerFifa.title("%02d" % (index + 1), 46, UiTokens.INK), Vector2(20.0, rect.size.y * 0.5 - 28.0))
	var locked: bool = index == CareerWeek.locked_slot(state)
	var call: Dictionary = CareerSponsorAgenda.block_call(state, index)
	if not call.is_empty():
		return _brand_slot(button, call, index, rect.size)
	var action_id: String = state.slots[index]
	var entry: Dictionary = CareerCatalog.action(action_id) if not action_id.is_empty() else {}
	var name: String = "TEACHING AT THE GYM" if locked else (str(entry["name"]) if not entry.is_empty() else "FREE BLOCK")
	CareerFifa.place(button, CareerFifa.title(LocalText.message(name), 30, UiTokens.INK), Vector2(100.0, 12.0), Vector2(rect.size.x - 120.0, 34.0))
	var meta: String = LocalText.message(CareerState.SLOT_TITLES[index])
	if not entry.is_empty():
		meta = "%s · %s" % [meta, delta_text(CareerCondition.block_delta(state, index, entry), true)]
		if locked and not CareerWeek.camp_done(state):
			meta += " · " + LocalText.message("✕ MANAGE CLASSES")
	else:
		meta = LocalText.message("%s · ✕ CHOOSE ACTIVITY") % meta
	CareerFifa.place(button, CareerFifa.glyph_text(meta, 15, CareerFifa.MUTED_LIGHT, 700, false), Vector2(100.0, 48.0))
	var ratio: float = 0.0 if entry.is_empty() else clampf(absf(float(entry["energy"])) / 40.0, 0.1, 1.0)
	CareerFifa.place(button, CareerFifa.bar(Vector2(rect.size.x * 0.6, 4.0), ratio, UiTokens.INK, Color(UiTokens.INK, 0.18)), Vector2(100.0, rect.size.y - 14.0))
	button.pressed.connect(open_block.bind(index))
	return button


func _brand_slot(button: Button, call: Dictionary, index: int, box: Vector2) -> Button:
	## A block held by a brand commitment: what it costs and pays.
	var mark_size: Vector2 = Vector2(92.0, box.y - 36.0)
	CareerFifa.place(button, CareerStyle.sponsor_mark(str(call["sponsor"]), mark_size), Vector2(box.x - mark_size.x - 16.0, 18.0), mark_size)
	CareerFifa.place(button, CareerFifa.title(CareerSponsorship.call_title(call), 30, UiTokens.INK), Vector2(100.0, 12.0), Vector2(box.x - 250.0, 34.0))
	var hint: String = LocalText.message("✕ ANSWER THE BRAND" if call["status"] == "PENDING" else str(call["status"]))
	var work: String = delta_text(CareerSponsorship.call_delta(str(call["call"])), true)
	var meta: String = "%s · %s · %s" % [LocalText.message(CareerState.SLOT_TITLES[index]), work, hint]
	CareerFifa.place(button, CareerFifa.glyph_text(meta, 15, CareerFifa.MUTED_LIGHT, 700, false), Vector2(100.0, 48.0))
	button.pressed.connect(open_block.bind(index))
	return button


static func delta_text(delta: CareerWeek.Delta, show_fatigue: bool = false) -> String:
	## "+2 SP · -25 ENERGY · +$120" for a block or a whole week.
	var parts: PackedStringArray = []
	if delta.sp_exact > 0:
		parts.append(LocalText.message("+%s SP") % String.num(delta.sp_exact, 1).trim_suffix(".0"))
	parts.append(LocalText.message("%s ENERGY") % CareerStyle.signed(delta.energy))
	if show_fatigue and delta.fatigue != 0:
		parts.append(LocalText.message("%s FATIGUE") % CareerStyle.signed(delta.fatigue))
	if delta.cash != 0:
		parts.append(CareerStyle.signed(delta.cash).replace("+", "+$").replace("-", "-$"))
	if delta.hype != 0:
		parts.append(LocalText.message("%s HYPE") % CareerStyle.signed(delta.hype))
	return ", ".join(parts)


static func week_total(state: CareerState) -> CareerWeek.Delta:
	## Sum of the planned blocks' previews (what RUN CAMP & ADVANCE WEEK applies).
	var total: CareerWeek.Delta = CareerWeek.Delta.new()
	if CareerWeek.week_event(state) != null:
		total.energy -= CareerWeek.EVENT_ENERGY
	for index: int in range(CareerState.SLOT_COUNT):
		var action_id: String = state.slots[index]
		if action_id == "instructional" and index > 0:
			continue
		if action_id.is_empty():
			continue
		CareerWeek._add(total, CareerCondition.block_delta(state, index, CareerCatalog.action(action_id)))
	for status: String in ["PENDING", "CONFIRMED"]:
		for call: Dictionary in CareerSponsorAgenda.week_calls(state, status):
			CareerWeek._add(total, CareerSponsorship.call_delta(str(call["call"])))
	total.sp = roundi(total.sp_exact)
	return total


func open_block(index: int) -> void:
	var state: CareerState = hub.session.state
	if CareerWeek.camp_done(state):
		return
	_focused_slot = index
	var call: Dictionary = CareerSponsorAgenda.block_call(state, index)
	if not call.is_empty():
		_answer_brand(call)
		return
	if CareerWeek.reserved(state, index):
		hub.open_modal(CareerGymModal.create(hub))
		return
	hub.open_modal(CareerActivityModal.create(hub, index))


func _answer_brand(call: Dictionary) -> void:
	for invite: Dictionary in hub.session.state.invites:
		if invite["id"] == call["id"]:
			hub.open_modal(CareerDecisionModal.create(hub, invite))
			return


func _projection(tile: Control, rect: Rect2) -> void:
	var line: ColorRect = ColorRect.new()
	line.color = Color(UiTokens.INK, 0.18)
	CareerFifa.place(tile, line, Vector2(24.0, rect.size.y - 96.0), Vector2(rect.size.x - 48.0, 1.0))
	var total: CareerWeek.Delta = week_total(hub.session.state)
	var text: String = LocalText.message("PROJECTED: %s") % delta_text(total, true)
	var projection: Label = CareerFifa.title(text, 22, UiTokens.INK, 700)
	projection.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	CareerFifa.place(tile, projection, Vector2(24.0, rect.size.y - 74.0), Vector2(rect.size.x - 560.0, 0.0))
	# Dark call to action at rest, solid cyan only under the D-pad; □ is its shortcut.
	var action: String = hub.session.advance_action()
	var caption: String = {"FIGHT DAY": "Go to the arena", "RUN CAMP": "Run camp, then go to the arena"}.get(action, "Run camp and advance week")
	run_button = CareerFifa.option("□  " + LocalText.message(caption), UiTokens.INK, 390.0)
	run_button.alignment = HORIZONTAL_ALIGNMENT_CENTER
	var width: float = run_width(run_button)
	CareerFifa.place(tile, run_button, Vector2(rect.size.x - width - 24.0, rect.size.y - 86.0), Vector2(width, 58.0))
	run_button.pressed.connect(hub.advance_or_fight)


static func run_width(button: Button) -> float:
	## Wide enough for the whole caption in any language (operator 07/12/2026:
	## "FAZER O CAMP E AVANÇAR A SEMANA" was cut), never narrower than 390 px.
	## Example: run_width(run_button) -> 486.0 for the Portuguese caption
	var font: Font = button.get_theme_font("font")
	var size: int = button.get_theme_font_size("font_size")
	var text_width: float = font.get_string_size(button.text, HORIZONTAL_ALIGNMENT_LEFT, -1, size).x
	return maxf(390.0, ceilf(text_width) + 56.0)


func _hype(rect: Rect2) -> Button:
	var state: CareerState = hub.session.state
	var tile: Button = CareerFifa.tile(rect.size, CareerFifa.BLACK)
	CareerFifa.place(self, tile, rect.position, rect.size)
	var photo_width: float = rect.size.x * 0.52
	CareerFifa.photo(tile, "diogo-baby-shark.png", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.5, 0.28))
	CareerFifa.gradient(tile, Rect2(rect.size.x - photo_width, 0.0, photo_width * 0.6, rect.size.y), CareerFifa.BLACK, Color(CareerFifa.BLACK, 0.0), 90.0)
	CareerFifa.place(tile, CareerFifa.title("FIGHTER HYPE &\nMILESTONES", 40, UiTokens.INK), Vector2(24.0, 18.0))
	CareerFifa.place(tile, CareerFifa.title(hype_line(state), 24, UiTokens.INK_2, 700), Vector2(24.0, 112.0))
	var bullets: VBoxContainer = CareerFifa.column(4)
	for text: String in milestones(hub.session):
		bullets.add_child(CareerFifa.body("•  " + LocalText.message(text), 15, UiTokens.INK, 500))
	CareerFifa.place(tile, bullets, Vector2(24.0, 150.0), Vector2(rect.size.x - photo_width - 10.0, 0.0))
	CareerFifa.place(tile, CareerFifa.glyph_text("%s      %s" % [LocalText.message("Academy: %s") % str(state.gym()["name"]), LocalText.prompt("✕ Team and teaching")], 16, CareerFifa.MUTED_LIGHT, 700, false), Vector2(24.0, rect.size.y - 40.0))
	tile.pressed.connect(func() -> void: hub.open_modal(CareerGymModal.create(hub)))
	return tile


static func hype_line(state: CareerState) -> String:
	var status: String = state.athlete_label() if state.is_free_agent() else LocalText.message("%s CONTRACT") % state.active_contract["org"]
	return "Hype %s, %s" % [CareerHeader._thousands(state.hype), status]


static func milestones(session: CareerSession) -> PackedStringArray:
	## The next goals the save can reach, from the rules that pay them.
	var state: CareerState = session.state
	var out: PackedStringArray = []
	var standing: Vector2i = CareerRankingTab.standing(session)
	out.append(LocalText.message("Next Milestone: Top 3 IBJJF Weight Division (now #%d)") % standing.x if standing.x > 3 else LocalText.message("IBJJF Top 3: season prize %s") % CareerStyle.money(IbjjfRanking.season_prize(standing.x)))
	out.append(CareerImage.image_text(state))
	if state.is_free_agent():
		out.append(LocalText.message("UFC BJJ roster: qualifying gold, 2 Fight Night wins, %s hype and %d pro wins (%s / %d)") % [CareerHeader._thousands(CareerMedia.CONTRACT_HYPE), CareerMedia.CONTRACT_WINS, CareerHeader._thousands(state.hype), session.career_wins()])
	out.append(LocalText.message("Season: %d wins · %d submissions · %d podiums") % [state.season_wins, state.season_subs, state.season_podiums])
	for id: String in CareerState.SLOT_MILESTONES:
		if not id in state.milestones:
			out.append(LocalText.message("Next trait slot: %s (%d / %d open)") % [LocalText.message(str(CareerState.MILESTONE_TITLES[id])), state.trait_slots(), FighterTraits.MAX_SLOTS])
			break
	return out


func _traits(rect: Rect2) -> Button:
	var profile: CafProfile = hub.session.profile
	var state: CareerState = hub.session.state
	var tile: Button = CareerFifa.tile(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position, rect.size)
	# Operator 05/12/2026: the Legion leg entanglement photo behind the card.
	CareerFifa.photo(tile, "legion-leg-entanglement.jpg", Rect2(Vector2.ZERO, rect.size), Vector2(0.5, 0.45))
	CareerFifa.gradient(tile, Rect2(Vector2.ZERO, rect.size), Color(UiTokens.PAPER, 0.94), Color(UiTokens.PAPER, 0.45), 90.0)
	_add_trait_heading(tile, profile, state)
	var icons: HBoxContainer = CareerFifa.row(12)
	for id: String in profile.equipped:
		var picture: TextureRect = TextureRect.new()
		picture.texture = CareerIcons.texture(FighterTraits.icon(id), 52.0)
		picture.custom_minimum_size = Vector2(52.0, 52.0)
		picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
		picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
		icons.add_child(picture)
	if profile.equipped.is_empty():
		icons.add_child(CareerFifa.body("No trait equipped yet: buy one with skill points.", 18, CareerFifa.MUTED_LIGHT, 600))
	CareerFifa.place(tile, icons, Vector2(24.0, 60.0))
	CareerFifa.place(tile, CareerFifa.glyph_text("✕ BUY, EQUIP AND LEVEL UP TRAITS", 16, CareerFifa.MUTED_LIGHT, 700, false), Vector2(24.0, rect.size.y - 34.0))
	tile.pressed.connect(func() -> void: hub.open_modal(CareerTraitsModal.create(hub)))
	return tile


static func _add_trait_heading(tile: Button, profile: CafProfile, state: CareerState) -> void:
	var heading: HBoxContainer = CareerFifa.row(20)
	heading.add_child(CareerFifa.title("TRAITS", 34, UiTokens.INK))
	var summary: String = LocalText.message("EQUIPPED %d / %d  ·  OWNED %d / %d") % [
		profile.equipped.size(), state.trait_slots(), profile.traits.size(), FighterTraits.CATALOG.size(),
	]
	heading.add_child(CareerFifa.title(summary, 20, UiTokens.INK_2, 700))
	CareerFifa.place(tile, heading, Vector2(24.0, 12.0))


func _drill_focus(rect: Rect2) -> Button:
	var profile: CafProfile = hub.session.profile
	var tile: Button = CareerFifa.tile(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position, rect.size)
	var photo_width: float = rect.size.x * 0.5
	CareerFifa.photo(tile, "pawel-training.jpg", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.5, 0.18))
	CareerFifa.gradient(tile, Rect2(rect.size.x - photo_width, 0.0, photo_width * 0.5, rect.size.y), UiTokens.PAPER_2, Color(UiTokens.PAPER, 0.0), 90.0)
	CareerFifa.place(tile, CareerFifa.title("DRILL FOCUS", 40, UiTokens.INK), Vector2(24.0, 18.0))
	var ratings: Dictionary = profile.ratings()
	var width: float = rect.size.x - photo_width - 48.0
	for index: int in range(DRILL_RATINGS.size()):
		var y: float = 72.0 + index * 52.0
		CareerFifa.place(tile, CareerFifa.title(str(DRILL_RATINGS[index][0]), 26, UiTokens.INK, 700), Vector2(24.0, y))
		var value: Label = CareerFifa.title(str(int(ratings[DRILL_RATINGS[index][1]])), 26, UiTokens.INK, 800)
		value.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		CareerFifa.place(tile, value, Vector2(24.0, y), Vector2(width, 30.0))
		CareerFifa.place(tile, CareerFifa.bar(Vector2(width, 6.0), float(ratings[DRILL_RATINGS[index][1]]) / 100.0, UiTokens.INK, Color(UiTokens.INK, 0.18)), Vector2(24.0, y + 36.0))
	CareerFifa.place(tile, CareerFifa.glyph_text(LocalText.message("SKILL POINTS: %d  ·  ✕ ALL 13 RATINGS") % profile.skill_points, 16, CareerFifa.MUTED_LIGHT, 700, false), Vector2(24.0, rect.size.y - 40.0))
	tile.pressed.connect(func() -> void: hub.open_modal(CareerRatingsModal.create(hub)))
	return tile


func _link_focus() -> void:
	var side: Array[Button] = [hype_tile, traits_tile, drill_tile]
	for index: int in range(slot_buttons.size()):
		var up: Control = slot_buttons[index - 1] if index > 0 else slot_buttons[index]
		var down: Control = slot_buttons[index + 1] if index < slot_buttons.size() - 1 else run_button
		var right: Button = side[index * side.size() / slot_buttons.size()]
		CareerCentralTab._neighbours(slot_buttons[index], up, down, null, right)
	CareerCentralTab._neighbours(run_button, slot_buttons[slot_buttons.size() - 1], null, null, drill_tile)
	CareerCentralTab._neighbours(hype_tile, null, traits_tile, slot_buttons[0], null)
	CareerCentralTab._neighbours(traits_tile, hype_tile, drill_tile, slot_buttons[2], null)
	CareerCentralTab._neighbours(drill_tile, traits_tile, null, slot_buttons[CareerState.WEEKEND_SLOT], null)
