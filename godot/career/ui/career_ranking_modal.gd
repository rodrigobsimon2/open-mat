class_name CareerRankingModal
extends CareerModal
## IBJJF No-Gi ranking leaderboard (operator mockup "IBJJF RANKING", weight
## division only): season prizes strip, the table with the player's row in
## blue, and the formula line.
## Example: hub.open_modal(CareerRankingModal.create(hub))


static func create(owner_hub: CareerHub) -> CareerRankingModal:
	var modal: CareerRankingModal = CareerRankingModal.new()
	var year: int = owner_hub.session.state.year
	modal.setup(owner_hub, "%d–%d IBJJF NO-GI RANKING · BLACK BELT · %s" % [year, year + 1, owner_hub.session.profile.weight_class().to_upper()], 1000.0, CareerStyle.BLUE)
	return modal


func build() -> void:
	var prizes: HBoxContainer = CareerStyle.hbox(12)
	for index: int in range(3):
		var tile: PanelContainer = CareerStyle.panel(Vector2(310.0, 0.0), Color(1, 1, 1, 0.08))
		var row: HBoxContainer = CareerStyle.hbox(10)
		row.add_child(CareerBadge.medal(index + 1, 30.0))
		row.add_child(CareerStyle.label("%s PLACE AWARD   %s" % [["1ST", "2ND", "3RD"][index], CareerStyle.money(IbjjfRanking.SEASON_PRIZES[index])], 19, CareerStyle.TEXT, true))
		tile.add_child(row)
		prizes.add_child(tile)
	body.add_child(prizes)
	var session: CareerSession = hub.session
	var rows: Array[Dictionary] = IbjjfRanking.leaderboard(session.athlete_name(), str(session.state.gym()["name"]), session.state.ibjjf_results, session.state.year)
	for row: Dictionary in rows:
		body.add_child(_row(row))
	body.add_child(CareerStyle.label("FORMULA: PLACEMENT (9/3/1) × EVENT STARS (7★/4★/1★) × SEASON (×3 / ×2 / ×1)  ·  POINTS FOLLOW THE ATHLETE ACROSS GYMS", 15, CareerStyle.MUTED, true))
	var close_button: Button = CareerStyle.action_button("○  CLOSE", CareerStyle.BLUE, 260.0)
	close_button.pressed.connect(close)
	body.add_child(close_button)


func _row(row: Dictionary) -> Control:
	var player: bool = bool(row["is_player"])
	var tile: PanelContainer = CareerStyle.panel(Vector2(964.0, 0.0), Color(0.12, 0.25, 0.55, 0.9) if player else Color(0.95, 0.96, 0.98, 0.95))
	var line: HBoxContainer = CareerStyle.hbox(20)
	var text_color: Color = CareerStyle.TEXT if player else Color("#0f172a")
	var position_label: Label = CareerStyle.label(str(row["position"]), 26, CareerStyle.TEXT if player else Color("#1e50a2"), true)
	position_label.custom_minimum_size.x = 40.0
	line.add_child(position_label)
	var name_label: Label = CareerStyle.label("%s%s  ·  %s" % [str(row["name"]).to_upper(), " (YOU)" if player else "", row["gym"]], 20, text_color, true)
	name_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	line.add_child(name_label)
	line.add_child(CareerStyle.label("%d PTS" % int(row["points"]), 22, text_color, true))
	tile.add_child(line)
	return tile
