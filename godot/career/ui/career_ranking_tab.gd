class_name CareerRankingTab
extends CareerTab
## RANKING (spec v2 §3.5 / UX §2.5), 62% | 38%:
## - the official IBJJF table of the athlete's weight division (no open
##   class): royal-blue header with the season prizes, zebra rows, the
##   athlete's row in cyan (IbjjfRanking: fictional rivals, no real athletes);
## - on the right, in place of the prototype's Division Rival / UFC BJJ
##   Champion spotlights (operator 29/11/2026: adapt them, the game has no
##   real athletes): SEASON AWARDS (position, points, the gap to the next place
##   and to the podium, the prize if the season closed now) and SEASON RESULTS
##   (the IBJJF podiums that score this season).
## Two rankings, every division (operator 19/12/2026: "o ranking é só da minha categoria,
## faça dois rankings também o da ibjjf e o da flograppling"): ▲ ▼ changes the ranking
## (IBJJF, FLOGRAPPLING) and ◀ ▶ the division, with ABSOLUTE after the last one on the
## IBJJF table and POUND FOR POUND on FloGrappling's. Each row has the athlete's record,
## age, rating and potential as a letter (CareerRoster, CareerCircuit).
## The right side stays on the athlete's own IBJJF season.
## Example: CareerRankingTab.standing(session) -> Vector2i(4, 36)

const SEASON_LABEL: String = "%d OFFICIAL STANDINGS (WEIGHT DIVISION ONLY)"
const OPEN_LABEL: String = "%d OFFICIAL STANDINGS"
const TABLE_ROWS: int = 10
const BOARDS: PackedStringArray = ["IBJJF", "FLOGRAPPLING", "UFC BJJ", "GRAPPLER OF THE YEAR", "BREAKTHROUGH GRAPPLER", "SUBMISSION OF THE YEAR"]
const UFC_BOARD: int = 2
## From here on, FloGrappling's nominees for each award of FloAward.AWARDS, with the vote
## as it stands (operator 25/12/2026: "fechar uma lista igual no 2K e no site da flo").
const AWARD_BOARD: int = 3
const AWARD_LABEL: String = "%d NOMINEES · THE VOTE AS IT STANDS TODAY"
const POUND_FOR_POUND: String = "POUND FOR POUND"

var table_rows: Array[Control] = []
## The ranking on the table (index of BOARDS) and its division (-1 = the athlete's own;
## one past the last division = pound for pound, FloGrappling only).
var board: int = 0
var division_index: int = -1


func build() -> void:
	pass


static func rows_for(session: CareerSession) -> Array[Dictionary]:
	var state: CareerState = session.state
	return IbjjfRanking.leaderboard(session.athlete_name(), str(state.gym()["name"]), state.ibjjf_results, state.year, state.month, state.week, session.profile.division_name(), state)


func division_names() -> PackedStringArray:
	## The divisions of the ranking on the table.
	if board == UFC_BOARD:
		return CareerUfcBjj.names()
	if board >= AWARD_BOARD:
		return PackedStringArray([BOARDS[board]])
	var names: PackedStringArray = CareerRoster.divisions()
	names.append(POUND_FOR_POUND if board == 1 else IbjjfRanking.ABSOLUTE)
	return names


func shown_division() -> String:
	var names: PackedStringArray = division_names()
	if board >= AWARD_BOARD:
		return BOARDS[board]
	if division_index < 0:
		return _ufc_division() if board == UFC_BOARD else hub.session.profile.division_name()
	return names[mini(division_index, names.size() - 1)]


func _ufc_division() -> String:
	return CareerUfcBjj.division_for(hub.session.profile.weight_lbs * CafProfile.LBS_TO_KG)


func shown_rows() -> Array[Dictionary]:
	## The table on screen: the chosen ranking and division.
	var session: CareerSession = hub.session
	var state: CareerState = session.state
	var own: String = session.profile.division_name()
	var division: String = shown_division()
	var rows: Array[Dictionary]
	if board >= AWARD_BOARD:
		rows = FloAward.nominees(state, FloAward.AWARDS[board - AWARD_BOARD], session.athlete_name(), session.overall())
	elif board == UFC_BOARD:
		rows = CareerUfcBjj.table(state, division, session.athlete_name(), division == _ufc_division(), session.overall())
	elif board == 1:
		rows = FloRanking.leaderboard(state, session.athlete_name(), own, FloRanking.POUND_FOR_POUND if division == POUND_FOR_POUND else division, session.overall())
	else:
		rows = IbjjfRanking.leaderboard(session.athlete_name(), str(state.gym()["name"]), state.ibjjf_results, state.year, state.month, state.week, division, state, division == own or division == IbjjfRanking.ABSOLUTE)
	for row: Dictionary in rows:
		if bool(row["is_player"]):
			row["record"] = "%d-%d" % [session.profile.wins, session.profile.losses]
			row["overall"] = session.overall()
			row["age"] = state.age()
	return rows


func step(boards: int, divisions: int) -> void:
	## ▲ ▼ and ◀ ▶. Example: step(1, 0) goes from the IBJJF table to FloGrappling's.
	var names: PackedStringArray = division_names()
	var at: int = names.find(shown_division())
	var own_lists: bool = board >= UFC_BOARD
	board = posmod(board + boards, BOARDS.size())
	if boards != 0 and (own_lists or board >= UFC_BOARD):
		division_index = -1  # UFC BJJ has its own divisions: in and out of it, the athlete's own
	else:
		division_index = posmod(at + divisions, division_names().size()) if boards == 0 else mini(at, division_names().size() - 1)
	refresh()


func _unhandled_input(event: InputEvent) -> void:
	if not is_visible_in_tree() or not hub.modals.is_empty():
		return
	var boards: int = int(event.is_action_pressed(&"ui_down")) - int(event.is_action_pressed(&"ui_up"))
	var divisions: int = int(event.is_action_pressed(&"ui_right")) - int(event.is_action_pressed(&"ui_left"))
	if boards == 0 and divisions == 0:
		return
	get_viewport().set_input_as_handled()
	UiAudio.cue(UiAudio.Cue.SWITCH)
	step(boards, divisions)


static func table_rows_for(rows: Array[Dictionary]) -> Array[Dictionary]:
	## The top of the table, with the athlete on the last line when below it.
	var shown: Array[Dictionary] = rows.slice(0, TABLE_ROWS)
	var position: int = IbjjfRanking.player_position(rows)
	if position > TABLE_ROWS and shown.size() == TABLE_ROWS:
		shown[TABLE_ROWS - 1] = rows[position - 1]
	return shown


static func standing(session: CareerSession) -> Vector2i:
	## (position, points) of the athlete in the current season.
	var rows: Array[Dictionary] = rows_for(session)
	return Vector2i(
		IbjjfRanking.player_position(rows),
		IbjjfRanking.athlete_points(session.state.ibjjf_results, session.state.year)
	)


func refresh() -> void:
	clear()
	table_rows.clear()
	var columns: PackedFloat32Array = CareerFifa.split(size.x, [0.62, 0.38])
	var right: PackedFloat32Array = CareerFifa.split(size.y, [0.5, 0.5])
	_table(Rect2(0.0, 0.0, columns[0], size.y))
	var right_x: float = columns[0] + CareerFifa.GAP
	_awards(Rect2(right_x, 0.0, columns[1], right[0]))
	_results(Rect2(right_x, right[0] + CareerFifa.GAP, columns[1], right[1]))


func focus_default() -> void:
	pass  # nothing to pick: L1 / R1 and the shortcuts still work


func prompts() -> String:
	return CareerHub.pad_prompts(hub.session.advance_action(), "◀ ▶ DIVISION", "▲ ▼ RANKING")


func _table(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	var head: Control = CareerFifa.panel(Vector2(rect.size.x, 96.0), UiTokens.PAPER_2)
	CareerFifa.place(tile, head, Vector2.ZERO)
	var open_class: bool = shown_division() in [IbjjfRanking.ABSOLUTE, POUND_FOR_POUND] or board >= UFC_BOARD
	var label: String = AWARD_LABEL if board >= AWARD_BOARD else (OPEN_LABEL if open_class else SEASON_LABEL)
	CareerFifa.place(head, CareerFifa.title(LocalText.message(label) % state.year, 18, UiTokens.MUTED, 600), Vector2(20.0, 12.0))
	var heading_text: String = ["IBJJF ADULT BLACK BELT NO-GI · %s", "FLOGRAPPLING NO-GI · %s", "UFC BJJ · %s", "FLOGRAPPLING · %s"][mini(board, AWARD_BOARD)]
	CareerFifa.place(head, CareerFifa.title(LocalText.message(heading_text) % LocalText.message(shown_division()), 40, UiTokens.INK), Vector2(20.0, 36.0))
	if board == 0 and not open_class:  # the season prize is the weight division's
		var prizes: PackedInt32Array = IbjjfRanking.SEASON_PRIZES
		var prize_tag: PanelContainer = CareerFifa.tag(LocalText.message("1ST %s · 2ND %s · 3RD %s") % [CareerStyle.money(prizes[0]), CareerStyle.money(prizes[1]), CareerStyle.money(prizes[2])], UiTokens.PAPER_3, UiTokens.INK, 19)
		CareerFifa.place(head, prize_tag, Vector2(rect.size.x - 360.0, 12.0))
	var columns_y: float = 96.0
	var heading: Control = CareerFifa.panel(Vector2(rect.size.x, 42.0), UiTokens.PAPER_3)
	CareerFifa.place(tile, heading, Vector2(0.0, columns_y))
	var finishes: bool = board >= AWARD_BOARD and FloAward.AWARDS[board - AWARD_BOARD] == FloAward.SUBMISSION
	_cells(heading, ["#", "ATHLETE", "FINISH" if finishes else "ACADEMY", "" if finishes else "RECORD", "" if finishes else "AGE", "OVR", "POT", "VOTES" if board >= AWARD_BOARD else "POINTS"], rect.size.x, UiTokens.MUTED, 17, true)
	var rows: Array[Dictionary] = table_rows_for(shown_rows())
	var top: float = columns_y + 42.0
	if rows.is_empty():  # January: no event behind yet, so no finish to vote on
		CareerFifa.place(tile, CareerFifa.body(LocalText.message("No nominees yet: the season's first events are still ahead."), 20, UiTokens.MUTED), Vector2(20.0, top + 24.0))
		return
	var height: float = (rect.size.y - top) / maxi(TABLE_ROWS if board >= AWARD_BOARD else 1, rows.size())
	for index: int in range(rows.size()):
		var row: Dictionary = rows[index]
		var player: bool = bool(row["is_player"])
		# The player's row is a lighter desk with an ink edge: the table takes
		# no focus and cream is only the D-pad focus.
		var fill: Color = UiTokens.PAPER_3 if player else (UiTokens.PAPER_2 if index % 2 == 0 else Color(UiTokens.PAPER, 0.6))
		var line: Control = CareerFifa.panel(Vector2(rect.size.x, height), fill)
		CareerFifa.place(tile, line, Vector2(0.0, top + index * height))
		var name: String = LocalText.message("%s (YOU)") % row["name"] if player else str(row["name"]) + str(row.get("relation", ""))
		if bool(row.get("champion", false)):
			name += " · " + LocalText.label("Champion")
		if finishes:  # the hold and who tapped, and under it the minute, the event and the comeback
			var wide: float = rect.size.x - 320.0 - rect.size.x * 0.36 - 16.0
			var hold: Label = CareerFifa.title(str(row["gym"]).to_upper(), 20, UiTokens.INK, 700)
			hold.clip_text = true
			CareerFifa.place(line, hold, Vector2(rect.size.x * 0.36, height * 0.5 - 26.0), Vector2(wide, 26.0))
			var when: Label = CareerFifa.body(str(row["when"]).to_upper(), 15, UiTokens.MUTED, 600)
			when.clip_text = true
			CareerFifa.place(line, when, Vector2(rect.size.x * 0.36, height * 0.5 + 2.0), Vector2(wide, 22.0))
		_cells(line, [str(row["position"]), name, "" if finishes else str(row["gym"]), "" if finishes else str(row.get("record", "")), "" if finishes else str(row.get("age", "")), str(row.get("overall", "")),
			CareerCircuit.grade(int(row["potential"])) if row.has("potential") else "", str(row["points"])], rect.size.x, UiTokens.INK, 22, false)
		var brand: String = CareerSponsorship.signed_in(state, "FIGHTWEAR") if player else str(row.get("sponsor", ""))
		if not brand.is_empty() and not finishes:
			var mark: Vector2 = Vector2(MARK_WIDTH, height - 8.0)
			CareerFifa.place(line, CareerStyle.sponsor_mark(brand, mark), Vector2(rect.size.x - 500.0 - MARK_WIDTH - 16.0, 4.0), mark)
		if player:
			var edge: ColorRect = ColorRect.new()
			edge.color = UiTokens.INK
			CareerFifa.place(line, edge, Vector2.ZERO, Vector2(4.0, height))
		table_rows.append(line)


static func _cells(line: Control, texts: Array, width: float, ink: Color, size: int, heading: bool) -> void:
	var stops: PackedFloat32Array = [20.0, 96.0, width * 0.36, width - 500.0, width - 390.0, width - 320.0, width - 250.0, width - 160.0]
	for index: int in range(texts.size()):
		var points: bool = index == texts.size() - 1
		var color: Color = ROYAL_INK if points and not heading else ink
		var label: Label = CareerFifa.body(str(texts[index]), size, color, 600) if heading else CareerFifa.title(str(texts[index]), size, color, 700)
		if not heading:
			label.text = str(texts[index]).to_upper()  # names in capitals like every label
		label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		label.clip_text = true
		label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
		if points:
			label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		var span: float = (stops[index + 1] if index + 1 < stops.size() else width - 20.0) - stops[index] - 10.0
		if index == 2 and not heading:
			span -= MARK_WIDTH + 12.0  # the sponsor's logo closes the column
		CareerFifa.place(line, label, Vector2(stops[index], 0.0), Vector2(span if not points else 140.0, line.size.y))


## The brand that sponsors the athlete, at the end of the academy column.
const MARK_WIDTH: float = 74.0
const ROYAL_INK: Color = UiTokens.INK


func _awards(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("SEASON AWARDS", 20, UiTokens.MUTED, 600), Vector2(24.0, 18.0))
	var spot: Vector2i = standing(hub.session)
	CareerFifa.place(tile, CareerFifa.title(LocalText.message("#%d IBJJF · %d PTS") % [spot.x, spot.y], 46, UiTokens.INK), Vector2(24.0, 44.0))
	var lines: VBoxContainer = CareerFifa.column(6)
	for text: String in award_lines(hub.session) + vote_lines(hub.session):
		lines.add_child(CareerFifa.body(text, 20, UiTokens.INK, 500))
	CareerFifa.place(tile, lines, Vector2(24.0, 112.0))
	var months: int = 12 - state.month
	var payout: String = LocalText.message("PAID AT THE MONTH-12 CLOSE · TIME LEFT: %s") % LocalText.months(months)
	CareerFifa.place(tile, CareerFifa.body(payout, 14, CareerFifa.MUTED_LIGHT, 700), Vector2(24.0, rect.size.y - 34.0))


static func vote_lines(session: CareerSession) -> PackedStringArray:
	## FloGrappling's Grappler of the Year: where the vote stands today, and the last winner.
	var state: CareerState = session.state
	var out: PackedStringArray = []
	var rows: Array[Dictionary] = FloAward.ballot(state, session.athlete_name(), session.overall())
	var place: int = FloAward.player_place(rows)
	if place > 0:
		out.append((LocalText.message("Grappler of the Year vote today: #%d, %d votes") % [place, int(rows[place - 1]["votes"])]).to_upper())
	else:
		out.append((LocalText.message("Grappler of the Year vote today: %s leads") % rows[0]["name"]).to_upper())
	var kept: Dictionary = FloAward.last(state)
	if not kept.is_empty():
		out.append((LocalText.message("Grappler of the Year %d: %s") % [int(kept["year"]), kept["podium"][0]["name"]]).to_upper())
	return out


static func award_lines(session: CareerSession) -> PackedStringArray:
	## Gap to the next place and to the podium, and the prize as it stands.
	var rows: Array[Dictionary] = rows_for(session)
	var position: int = IbjjfRanking.player_position(rows)
	var points: int = int(rows[position - 1]["points"])
	var out: PackedStringArray = []
	if position > 1:
		var above: Dictionary = rows[position - 2]
		out.append(LocalText.message("Next place: +%d pts to pass %s") % [int(above["points"]) - points + 1, above["name"]])
	else:
		out.append("Leading the division")
	if position > 3:
		out.append(LocalText.message("Podium: +%d pts to reach #3") % (int(rows[2]["points"]) - points + 1))
	var prize: int = IbjjfRanking.season_prize(position)
	out.append(LocalText.message("Prize if the season closed now: %s") % (CareerStyle.money(prize) if prize > 0 else LocalText.message("none")))
	out.append(window_text(session.state))
	return out


static func window_text(state: CareerState) -> String:
	## Where the points come from: the year starts with the last seasons at a lower weight.
	## "2026 ×3: 27 pts · 2025 ×2: 18 pts · 2024 ×1: 0 pts"
	var parts: PackedStringArray = []
	for seasons_ago: int in range(IbjjfRanking.SEASON_WEIGHTS.size()):
		var year: int = state.year - seasons_ago
		var points: int = IbjjfRanking.season_points(state.ibjjf_results, year, state.year)
		parts.append(LocalText.message("%d ×%d: %d pts") % [year, IbjjfRanking.SEASON_WEIGHTS[seasons_ago], points])
	return " · ".join(parts)


func _results(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("SEASON RESULTS", 20, UiTokens.INK_2, 700), Vector2(24.0, 18.0))
	var list: VBoxContainer = CareerFifa.column(8)
	var scoring: Array[Dictionary] = []
	for result: Dictionary in state.ibjjf_results:
		if IbjjfRanking.points(int(result["placement"]), int(result["stars"]), state.year - int(result["season"])) > 0:
			scoring.append(result)
	if scoring.is_empty():
		var hint: Label = CareerFifa.title("No podium yet in the ranking window.\nIBJJF Opens score 1★, Grand Slams 4★, Worlds 7★.", 22, UiTokens.INK, 600, false)
		list.add_child(hint)
	for result: Dictionary in scoring.slice(maxi(scoring.size() - 5, 0)):
		var pts: int = IbjjfRanking.points(int(result["placement"]), int(result["stars"]), state.year - int(result["season"]))
		var medal: String = ["", "GOLD", "SILVER", "BRONZE"][clampi(int(result["placement"]), 0, 3)]
		list.add_child(CareerFifa.title("%s · %s %d · %d★ · %d PTS" % [str(result.get("event", "IBJJF")), medal, int(result["season"]), int(result["stars"]), pts], 21, UiTokens.INK, 700))
	CareerFifa.place(tile, list, Vector2(24.0, 54.0), Vector2(rect.size.x - 48.0, 0.0))
