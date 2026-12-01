class_name CareerTrainingTab
extends CareerTab
## TRAINING (spec v2 §3.2 / UX §2.2), two columns 51% | 49%:
## - WEEKLY CAMP: the three blocks 01-03. ✕ on a block switches it straight
##   to the next activity it can take (no stacked modals), skipping those the
##   week does not allow (CareerWeek.block_reason); the footer projects the
##   week (energy, skill points, cash, hype) and RUN CAMP & ADVANCE WEEK runs it;
## - FIGHTER HYPE & MILESTONES: hype, the next milestones and the academy
##   (✕ opens the academy directory, where teaching is switched on and off);
## - TRAITS: the equipped traits and the slots (01/12/2026, docs/traits.md);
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
		slot_buttons[keep].grab_focus.call_deferred()


func _focused() -> int:
	for index: int in range(slot_buttons.size()):
		if is_instance_valid(slot_buttons[index]) and slot_buttons[index].has_focus():
			return index
	return _focused_slot


func focus_default() -> void:
	if not slot_buttons.is_empty():
		slot_buttons[0].grab_focus()


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), "✕ CHANGE DRILL")


func _camp(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, CareerFifa.DARK)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.photo(tile, "roger-gracie-adcc.jpg", Rect2(Vector2.ZERO, rect.size), Vector2(0.64, 0.5))
	CareerFifa.gradient(tile, Rect2(Vector2.ZERO, rect.size), Color(0.05, 0.06, 0.10, 0.94), Color(0.55, 0.06, 0.14, 0.55), 90.0)
	CareerFifa.place(tile, CareerFifa.title("WEEKLY CAMP", 46, Color("#FF3B57")), Vector2(24.0, 18.0))
	var planned: int = 0
	for action_id: String in state.slots:
		planned += int(not action_id.is_empty())
	CareerFifa.place(tile, CareerFifa.glyph_text("(%d/3 BLOCKS) · ✕ ON A BLOCK CHANGES THE DRILL" % planned, 24, Color(1, 1, 1, 0.85), 700), Vector2(24.0, 70.0))
	var row_height: float = minf(96.0, (rect.size.y - 330.0) / 3.0)
	for index: int in range(CareerState.SLOT_COUNT):
		slot_buttons.append(_slot(tile, index, Rect2(24.0, 190.0 + index * (row_height + 10.0), rect.size.x - 48.0, row_height)))
	_projection(tile, rect)


func _slot(tile: Control, index: int, rect: Rect2) -> Button:
	var state: CareerState = hub.session.state
	var button: Button = CareerFifa.tile(rect.size, Color(0.04, 0.05, 0.09, 0.78))
	CareerFifa.place(tile, button, rect.position, rect.size)
	var accent: ColorRect = ColorRect.new()
	accent.color = Color("#FF3B57")  # cyan is only the focus
	CareerFifa.place(button, accent, Vector2.ZERO, Vector2(4.0, rect.size.y))
	CareerFifa.place(button, CareerFifa.title("%02d" % (index + 1), 46, Color.WHITE), Vector2(20.0, rect.size.y * 0.5 - 28.0))
	var locked: bool = index == CareerWeek.locked_slot(state)
	var event: CareerCalendar.CareerEvent = CareerWeek.week_event(state) if index == CareerWeek.event_slot(state) else null
	var action_id: String = state.slots[index] if event == null else ""
	var entry: Dictionary = CareerCatalog.action(action_id) if not action_id.is_empty() else {}
	var name: String = "TEACHING AT THE GYM" if locked else (str(entry["name"]) if not entry.is_empty() else "FREE BLOCK")
	if event != null:
		name = "EVENT · %s" % event.name
	CareerFifa.place(button, CareerFifa.title(name, 30, Color.WHITE), Vector2(100.0, 12.0), Vector2(rect.size.x - 120.0, 34.0))
	var meta: String = CareerState.SLOT_TITLES[index]
	if not entry.is_empty():
		meta = "%s · %s" % [meta, delta_text(CareerWeek.preview(state, entry))]
	elif event != null:
		meta = "%s · TRAVEL, WEIGH-IN, BOUTS · -%d ENERGY · +%d FATIGUE PER BOUT" % [meta, CareerWeek.EVENT_ENERGY, CareerWeek.BOUT_FATIGUE]
	elif locked:
		meta = "%s · LOCKED WHILE YOU TEACH" % meta
	else:
		meta = "%s · ✕ PICK A DRILL" % meta
	CareerFifa.place(button, CareerFifa.glyph_text(meta.to_upper(), 15, CareerFifa.MUTED_LIGHT, 700, false), Vector2(100.0, 48.0))
	var ratio: float = 0.0 if entry.is_empty() else clampf(absf(float(entry["energy"])) / 40.0, 0.1, 1.0)
	if event != null:
		ratio = clampf(CareerWeek.EVENT_ENERGY / 40.0, 0.1, 1.0)
	CareerFifa.place(button, CareerFifa.bar(Vector2(rect.size.x * 0.6, 4.0), ratio, Color.WHITE, Color(1, 1, 1, 0.18)), Vector2(100.0, rect.size.y - 14.0))
	button.pressed.connect(cycle_slot.bind(index))
	return button


static func delta_text(delta: CareerWeek.Delta) -> String:
	## "+2 SP · -25 ENERGY · +$120" for a block or a whole week.
	var parts: PackedStringArray = []
	if delta.sp != 0:
		parts.append("%s SP" % CareerStyle.signed(delta.sp))
	parts.append("%s ENERGY" % CareerStyle.signed(delta.energy))
	if delta.cash != 0:
		parts.append(CareerStyle.signed(delta.cash).replace("+", "+$").replace("-", "-$"))
	if delta.hype != 0:
		parts.append("%s HYPE" % CareerStyle.signed(delta.hype))
	return " · ".join(parts)


static func week_total(state: CareerState) -> CareerWeek.Delta:
	## Sum of the planned blocks' previews (what RUN CAMP & ADVANCE WEEK applies).
	var total: CareerWeek.Delta = CareerWeek.Delta.new()
	if CareerWeek.event_slot(state) >= 0:
		total.energy -= CareerWeek.EVENT_ENERGY
	for index: int in range(CareerState.SLOT_COUNT):
		var action_id: String = state.slots[index]
		if action_id.is_empty() or index == CareerWeek.event_slot(state):
			continue
		var delta: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action(action_id))
		total.cash += delta.cash
		total.energy += delta.energy
		total.fatigue += delta.fatigue
		total.sp += delta.sp
		total.hype += delta.hype
	return total


static func next_action(state: CareerState, slot: int) -> String:
	## The activity after the slot's current one that the week allows, in
	## catalog order, ending on a free block. Example: "" -> "drill".
	var cycle: PackedStringArray = PackedStringArray()
	for entry: Dictionary in CareerCatalog.ACTIONS:
		cycle.append(str(entry["id"]))
	cycle.append("")
	var start: int = cycle.find(state.slots[slot])
	for step: int in range(1, cycle.size() + 1):
		var candidate: String = cycle[(start + step) % cycle.size()]
		if candidate.is_empty() or CareerWeek.block_reason(state, slot, CareerCatalog.action(candidate)).is_empty():
			return candidate
	return ""


func cycle_slot(index: int) -> void:
	var state: CareerState = hub.session.state
	if CareerWeek.reserved(state, index) or CareerWeek.camp_done(state):
		return
	var action_id: String = next_action(state, index)
	if action_id.is_empty():
		state.slots[index] = ""
	elif not CareerWeek.assign(state, index, action_id):
		return
	_focused_slot = index
	hub.refresh_all()


func _projection(tile: Control, rect: Rect2) -> void:
	var line: ColorRect = ColorRect.new()
	line.color = Color(1, 1, 1, 0.18)
	CareerFifa.place(tile, line, Vector2(24.0, rect.size.y - 96.0), Vector2(rect.size.x - 48.0, 1.0))
	var total: CareerWeek.Delta = week_total(hub.session.state)
	var text: String = "PROJECTED: %s" % delta_text(total)
	CareerFifa.place(tile, CareerFifa.title(text, 24, Color.WHITE, 700), Vector2(24.0, rect.size.y - 74.0), Vector2(rect.size.x - 450.0, 30.0))
	# Dark call to action at rest, solid cyan only under the D-pad; □ is its shortcut.
	var action: String = hub.session.advance_action()
	var caption: String = {"FIGHT DAY": "FIGHT DAY", "RUN CAMP": "RUN CAMP · THEN FIGHT DAY"}.get(action, "RUN CAMP & ADVANCE WEEK")
	run_button = CareerFifa.option("□  " + caption, Color("#FF3B57"), 390.0)
	run_button.alignment = HORIZONTAL_ALIGNMENT_CENTER
	CareerFifa.place(tile, run_button, Vector2(rect.size.x - 414.0, rect.size.y - 86.0), Vector2(390.0, 58.0))
	run_button.pressed.connect(hub.advance_or_fight)


func _hype(rect: Rect2) -> Button:
	var state: CareerState = hub.session.state
	var tile: Button = CareerFifa.tile(rect.size, CareerFifa.BLACK)
	CareerFifa.place(self, tile, rect.position, rect.size)
	var photo_width: float = rect.size.x * 0.52
	CareerFifa.photo(tile, "diogo-baby-shark.png", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.5, 0.28))
	CareerFifa.gradient(tile, Rect2(rect.size.x - photo_width, 0.0, photo_width * 0.6, rect.size.y), CareerFifa.BLACK, Color(CareerFifa.BLACK, 0.0), 90.0)
	CareerFifa.place(tile, CareerFifa.title("FIGHTER HYPE &\nMILESTONES", 40, Color.WHITE), Vector2(24.0, 18.0))
	CareerFifa.place(tile, CareerFifa.title(hype_line(state), 24, CareerFifa.CYAN, 700), Vector2(24.0, 112.0))
	var bullets: VBoxContainer = CareerFifa.column(4)
	for text: String in milestones(hub.session):
		bullets.add_child(CareerFifa.body("•  " + text, 15, Color.WHITE, 500))
	CareerFifa.place(tile, bullets, Vector2(24.0, 150.0), Vector2(rect.size.x - photo_width - 10.0, 0.0))
	CareerFifa.place(tile, CareerFifa.glyph_text("ACADEMY: %s  ·  ✕ CHANGE ACADEMY" % str(state.gym()["name"]).to_upper(), 16, CareerFifa.MUTED_LIGHT, 700, false), Vector2(24.0, rect.size.y - 40.0))
	tile.pressed.connect(func() -> void: hub.open_modal(CareerGymModal.create(hub)))
	return tile


static func hype_line(state: CareerState) -> String:
	var status: String = state.athlete_label().to_upper() if state.is_free_agent() else "%s CONTRACT" % state.active_contract["org"]
	return "HYPE %s · %s" % [CareerHeader._thousands(state.hype), status]


static func milestones(session: CareerSession) -> PackedStringArray:
	## The next goals the save can reach, from the rules that pay them.
	var state: CareerState = session.state
	var out: PackedStringArray = []
	var standing: Vector2i = CareerRankingTab.standing(session)
	out.append("Next Milestone: Top 3 IBJJF Weight Division (now #%d)" % standing.x if standing.x > 3 else "IBJJF Top 3: season prize %s" % CareerStyle.money(IbjjfRanking.season_prize(standing.x)))
	var push_press: int = 0
	for post: Dictionary in state.feed:
		if str(post.get("outlet", "")) == "push_press":
			push_press += int(post.get("hype", 0))
	out.append("Push Press BJJ Interviews: %s Hype" % CareerStyle.signed(push_press))
	if state.is_free_agent():
		out.append("Contract offers at %s hype and %d pro wins (%s / %d)" % [CareerHeader._thousands(CareerMedia.CONTRACT_HYPE), CareerMedia.CONTRACT_WINS, CareerHeader._thousands(state.hype), session.career_wins()])
	out.append("Season: %d wins · %d submissions · %d podiums" % [state.season_wins, state.season_subs, state.season_podiums])
	for id: String in CareerState.SLOT_MILESTONES:
		if not id in state.milestones:
			out.append("Next trait slot: %s (%d / %d open)" % [CareerState.MILESTONE_TITLES[id], state.trait_slots(), FighterTraits.MAX_SLOTS])
			break
	return out


func _traits(rect: Rect2) -> Button:
	var profile: CafProfile = hub.session.profile
	var state: CareerState = hub.session.state
	var tile: Button = CareerFifa.tile(rect.size, Color("#0B1424"))
	CareerFifa.place(self, tile, rect.position, rect.size)
	CareerFifa.place(tile, CareerFifa.title("TRAITS", 34, Color.WHITE), Vector2(24.0, 12.0))
	CareerFifa.place(tile, CareerFifa.title("EQUIPPED %d / %d  ·  OWNED %d / %d" % [profile.equipped.size(), state.trait_slots(), profile.traits.size(), FighterTraits.CATALOG.size()], 20, CareerFifa.CYAN, 700), Vector2(200.0, 22.0))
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


func _drill_focus(rect: Rect2) -> Button:
	var profile: CafProfile = hub.session.profile
	var tile: Button = CareerFifa.tile(rect.size, Color("#0D121D"))
	CareerFifa.place(self, tile, rect.position, rect.size)
	var photo_width: float = rect.size.x * 0.5
	CareerFifa.photo(tile, "pawel-training.jpg", Rect2(rect.size.x - photo_width, 0.0, photo_width, rect.size.y), Vector2(0.5, 0.18))
	CareerFifa.gradient(tile, Rect2(rect.size.x - photo_width, 0.0, photo_width * 0.5, rect.size.y), Color("#0D121D"), Color(0.05, 0.07, 0.11, 0.0), 90.0)
	CareerFifa.place(tile, CareerFifa.title("DRILL FOCUS", 40, Color.WHITE), Vector2(24.0, 18.0))
	var ratings: Dictionary = profile.ratings()
	var width: float = rect.size.x - photo_width - 48.0
	for index: int in range(DRILL_RATINGS.size()):
		var y: float = 72.0 + index * 52.0
		CareerFifa.place(tile, CareerFifa.title(str(DRILL_RATINGS[index][0]), 26, Color.WHITE, 700), Vector2(24.0, y))
		var value: Label = CareerFifa.title(str(int(ratings[DRILL_RATINGS[index][1]])), 26, Color.WHITE, 800)
		value.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		CareerFifa.place(tile, value, Vector2(24.0, y), Vector2(width, 30.0))
		CareerFifa.place(tile, CareerFifa.bar(Vector2(width, 6.0), float(ratings[DRILL_RATINGS[index][1]]) / 100.0, Color.WHITE, Color(1, 1, 1, 0.18)), Vector2(24.0, y + 36.0))
	CareerFifa.place(tile, CareerFifa.glyph_text("SKILL POINTS: %d  ·  ✕ ALL 13 RATINGS" % profile.skill_points, 16, CareerFifa.MUTED_LIGHT, 700, false), Vector2(24.0, rect.size.y - 40.0))
	tile.pressed.connect(func() -> void: hub.open_modal(CareerRatingsModal.create(hub)))
	return tile


func _link_focus() -> void:
	for index: int in range(slot_buttons.size()):
		var up: Control = slot_buttons[index - 1] if index > 0 else slot_buttons[index]
		var down: Control = slot_buttons[index + 1] if index < slot_buttons.size() - 1 else run_button
		CareerCentralTab._neighbours(slot_buttons[index], up, down, null, [hype_tile, traits_tile, drill_tile][index])
	CareerCentralTab._neighbours(run_button, slot_buttons[slot_buttons.size() - 1], null, null, drill_tile)
	CareerCentralTab._neighbours(hype_tile, null, traits_tile, slot_buttons[0], null)
	CareerCentralTab._neighbours(traits_tile, hype_tile, drill_tile, slot_buttons[1], null)
	CareerCentralTab._neighbours(drill_tile, traits_tile, null, run_button, null)
