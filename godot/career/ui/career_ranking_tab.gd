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
## Example: CareerRankingTab.standing(session) -> Vector2i(4, 36)

const SEASON_LABEL: String = "%d OFFICIAL STANDINGS (WEIGHT DIVISION ONLY)"
const TABLE_ROWS: int = 10

var table_rows: Array[Control] = []


func build() -> void:
	pass


static func rows_for(session: CareerSession) -> Array[Dictionary]:
	var state: CareerState = session.state
	return IbjjfRanking.leaderboard(session.athlete_name(), str(state.gym()["name"]), state.ibjjf_results, state.year, state.month, state.week)


static func table_rows_for(rows: Array[Dictionary]) -> Array[Dictionary]:
	## The top of the table, with the athlete on the last line when below it.
	var shown: Array[Dictionary] = rows.slice(0, TABLE_ROWS)
	var position: int = IbjjfRanking.player_position(rows)
	if position > TABLE_ROWS:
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
	return CareerHub.pad_prompts(hub.session.advance_action())


func _table(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	var head: Control = CareerFifa.panel(Vector2(rect.size.x, 96.0), UiTokens.PAPER_2)
	CareerFifa.place(tile, head, Vector2.ZERO)
	CareerFifa.place(head, CareerFifa.title(LocalText.message(SEASON_LABEL) % state.year, 18, UiTokens.MUTED, 600), Vector2(20.0, 12.0))
	var division: String = hub.session.profile.division_name()
	CareerFifa.place(head, CareerFifa.title(LocalText.message("IBJJF ADULT BLACK BELT NO-GI · %s") % LocalText.message(division), 40, UiTokens.INK), Vector2(20.0, 36.0))
	var prizes: PackedInt32Array = IbjjfRanking.SEASON_PRIZES
	var prize_tag: PanelContainer = CareerFifa.tag(LocalText.message("1ST %s · 2ND %s · 3RD %s") % [CareerStyle.money(prizes[0]), CareerStyle.money(prizes[1]), CareerStyle.money(prizes[2])], UiTokens.PAPER_3, UiTokens.INK, 19)
	CareerFifa.place(head, prize_tag, Vector2(rect.size.x - 360.0, 46.0))
	var columns_y: float = 96.0
	var heading: Control = CareerFifa.panel(Vector2(rect.size.x, 42.0), UiTokens.PAPER_3)
	CareerFifa.place(tile, heading, Vector2(0.0, columns_y))
	_cells(heading, ["#", "ATHLETE", "ACADEMY", "POINTS"], rect.size.x, UiTokens.MUTED, 17, true)
	var rows: Array[Dictionary] = table_rows_for(rows_for(hub.session))
	var top: float = columns_y + 42.0
	var height: float = (rect.size.y - top) / rows.size()
	for index: int in range(rows.size()):
		var row: Dictionary = rows[index]
		var player: bool = bool(row["is_player"])
		# The player's row is a lighter desk with an ink edge: the table takes
		# no focus and cream is only the D-pad focus.
		var fill: Color = UiTokens.PAPER_3 if player else (UiTokens.PAPER_2 if index % 2 == 0 else Color(UiTokens.PAPER, 0.6))
		var line: Control = CareerFifa.panel(Vector2(rect.size.x, height), fill)
		CareerFifa.place(tile, line, Vector2(0.0, top + index * height))
		var name: String = LocalText.message("%s (YOU)") % row["name"] if player else str(row["name"])
		_cells(line, [str(row["position"]), name, str(row["gym"]), str(row["points"])], rect.size.x, UiTokens.INK, 22, false)
		if player:
			var edge: ColorRect = ColorRect.new()
			edge.color = UiTokens.INK
			CareerFifa.place(line, edge, Vector2.ZERO, Vector2(4.0, height))
		table_rows.append(line)


static func _cells(line: Control, texts: Array, width: float, ink: Color, size: int, heading: bool) -> void:
	var stops: PackedFloat32Array = [20.0, 96.0, width * 0.52, width - 160.0]
	for index: int in range(texts.size()):
		var points: bool = index == texts.size() - 1
		var color: Color = ROYAL_INK if points and not heading else ink
		var label: Label = CareerFifa.body(str(texts[index]), size, color, 600) if heading else CareerFifa.title(str(texts[index]), size, color, 700)
		if not heading:
			label.text = str(texts[index]).to_upper()  # names in capitals like every label
		label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		label.clip_text = true
		if points:
			label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		var span: float = (stops[index + 1] if index + 1 < stops.size() else width - 20.0) - stops[index] - 10.0
		CareerFifa.place(line, label, Vector2(stops[index], 0.0), Vector2(span if not points else 140.0, line.size.y))


const ROYAL_INK: Color = UiTokens.INK


func _awards(rect: Rect2) -> void:
	var state: CareerState = hub.session.state
	var tile: Control = CareerFifa.panel(rect.size, UiTokens.PAPER_2)
	CareerFifa.place(self, tile, rect.position)
	CareerFifa.place(tile, CareerFifa.title("SEASON AWARDS", 20, UiTokens.MUTED, 600), Vector2(24.0, 18.0))
	var spot: Vector2i = standing(hub.session)
	CareerFifa.place(tile, CareerFifa.title(LocalText.message("#%d IBJJF · %d PTS") % [spot.x, spot.y], 46, UiTokens.INK), Vector2(24.0, 44.0))
	var lines: VBoxContainer = CareerFifa.column(6)
	for text: String in award_lines(hub.session):
		lines.add_child(CareerFifa.body(text, 20, UiTokens.INK, 500))
	CareerFifa.place(tile, lines, Vector2(24.0, 112.0))
	var months: int = 12 - state.month
	var payout: String = LocalText.message("PAID AT THE MONTH-12 CLOSE · TIME LEFT: %s") % LocalText.months(months)
	CareerFifa.place(tile, CareerFifa.body(payout, 14, CareerFifa.MUTED_LIGHT, 700), Vector2(24.0, rect.size.y - 34.0))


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
