class_name CornerAdviceHud
extends Control
## Between-round corner analysis graphic in the UFC BJJ broadcast style.
## Mirrors the original Interval Advice subsystem (game_x.mpc:sys/IAdvTbl,
## giwy/giwy_interval_advice.bin, 0x82c37368 and 0x82d222c8 in
## analysis/motion_assets/interval_advice_probe): during REST / CHAMPIONSHIP_REST,
## the Blue corner evaluates the completed round with a round reading, a
## POSITIVE observation (what went well) and a NEGATIVE / TO IMPROVE coaching
## instruction using controller-only prompts.
## Example: corner_advice_hud.refresh(bout)

const PANEL_WIDTH: float = 1000.0
const BODY_WIDTH: float = 780.0
const HEADER_HEIGHT: float = 42.0
const BODY_HEIGHT: float = 196.0
const TOP_Y: float = 44.0
const CANVAS_WIDTH: float = 1920.0
const POSITIVE_COLOR: Color = Color(0.46, 0.88, 0.56)
const IMPROVE_COLOR: Color = Color(0.98, 0.74, 0.32)
const MUTED_COLOR: Color = Color(0.76, 0.78, 0.82)

var title_label: Label
var reading_label: Label
var stats_label: Label
var positive_label: Label
var improve_label: RichTextLabel
var _header: ColorRect
var _body: PanelContainer
var _photo: TextureRect


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	visible = false
	_build_header()
	_build_body()


func _build_header() -> void:
	var left: float = (CANVAS_WIDTH - PANEL_WIDTH) * 0.5
	_header = BroadcastStyle.plate(self, Rect2(left, TOP_Y, PANEL_WIDTH, HEADER_HEIGHT), BroadcastStyle.DESK)
	BroadcastStyle.plate(_header, Rect2(0, 0, PANEL_WIDTH, 3), BroadcastStyle.EDGE_BLUE)
	BroadcastStyle.mark(_header, BroadcastStyle.Mark.COACH, Vector2(16, 10), BroadcastStyle.EDGE_BLUE)
	title_label = BroadcastStyle.label("BLUE CORNER — ROUND 1 REPORT", 22, Color.WHITE, true)
	title_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	title_label.position = Vector2(51.0, 0.0)
	title_label.size = Vector2(PANEL_WIDTH * 0.5, HEADER_HEIGHT)
	_header.add_child(title_label)
	reading_label = BroadcastStyle.label("", 20, POSITIVE_COLOR, true)
	reading_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	reading_label.position = Vector2(PANEL_WIDTH * 0.56, 0.0)
	reading_label.size = Vector2(PANEL_WIDTH * 0.44 - 28.0, HEADER_HEIGHT)
	_header.add_child(reading_label)


func _build_body() -> void:
	var left: float = (CANVAS_WIDTH - PANEL_WIDTH) * 0.5
	_body = _make_box()
	_body.position = Vector2(left, TOP_Y + HEADER_HEIGHT + 3.0)
	_body.custom_minimum_size = Vector2(BODY_WIDTH, BODY_HEIGHT)
	_body.size = Vector2(BODY_WIDTH, BODY_HEIGHT)
	add_child(_body)
	var picture: Rect2 = Rect2(left + BODY_WIDTH, _body.position.y, PANEL_WIDTH - BODY_WIDTH, BODY_HEIGHT)
	_photo = BroadcastStyle.photo(self, BroadcastStyle.BOWL_PHOTO, picture)
	_body.resized.connect(func() -> void: _photo.size.y = _body.size.y)
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 8)
	_body.add_child(rows)
	stats_label = _line_label(17, MUTED_COLOR, true)
	positive_label = _line_label(19, Color.WHITE, false)
	improve_label = PadGlyphs.rich("", 19, Color.WHITE, BroadcastStyle.font(false))
	improve_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	improve_label.custom_minimum_size = Vector2(BODY_WIDTH - 60.0, 0.0)
	rows.add_child(stats_label)
	rows.add_child(_section_tag("WHAT WENT WELL (POSITIVE)", POSITIVE_COLOR))
	rows.add_child(positive_label)
	rows.add_child(_section_tag("POINTS TO IMPROVE (CORNER ADVICE)", IMPROVE_COLOR))
	rows.add_child(improve_label)


static func _make_box() -> PanelContainer:
	var box: PanelContainer = PanelContainer.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = BroadcastStyle.DESK
	style.border_width_left = 4
	style.border_color = BroadcastStyle.EDGE_BLUE
	style.content_margin_left = 24.0
	style.content_margin_right = 24.0
	style.content_margin_top = 12.0
	style.content_margin_bottom = 12.0
	box.add_theme_stylebox_override("panel", style)
	return box


static func _section_tag(text: String, color: Color) -> Label:
	var tag: Label = BroadcastStyle.label(text, 16, color, true)
	tag.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	return tag


static func _line_label(font_size: int, color: Color, bold: bool) -> Label:
	var line: Label = BroadcastStyle.label("", font_size, color, bold)
	line.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	line.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	return line


func refresh(director: BoutDirector) -> void:
	if director == null or director.stats.size() < 2:
		visible = false
		return
	var resting: bool = (
		director.phase == BoutDirector.Phase.REST
		or director.phase == BoutDirector.Phase.CHAMPIONSHIP_REST
	)
	visible = resting
	if not resting:
		return
	if director.arena != null:
		var photo: Texture2D = BroadcastStyle.venue_photo(director.arena.ruleset)
		if _photo.texture != photo:
			_photo.texture = photo
	_update_report(director)


func _update_report(director: BoutDirector) -> void:
	var blue: RoundJudging.FighterRound = director.stats[0]
	var red: RoundJudging.FighterRound = director.stats[1]
	var stamina: StaminaPool = (
		director.arena.state_machine.stamina_a if director.arena != null else null
	)
	title_label.text = LocalText.message("BLUE CORNER — ROUND %d REPORT") % director.round_number
	reading_label.text = round_reading_text(director, blue, red)
	stats_label.text = round_stats_text(blue, stamina)
	positive_label.text = positive_feedback(blue, red)
	PadGlyphs.set_text(improve_label, improvement_feedback(blue, red, stamina))


static func round_reading_text(
	director: BoutDirector, blue: RoundJudging.FighterRound, red: RoundJudging.FighterRound
) -> String:
	var pick: int = RoundJudging.round_winner(blue, red, RoundJudging.JUDGES[1])
	if director != null and not director.round_cards.is_empty():
		var cards: Array = director.round_cards[director.round_cards.size() - 1]
		var votes: int = 0
		for card: PackedInt32Array in cards:
			votes += 1 if card[0] > card[1] else (-1 if card[1] > card[0] else 0)
		pick = 0 if votes > 0 else (1 if votes < 0 else -1)
	if pick == 0:
		return "CORNER READING: YOU TOOK THE ROUND"
	if pick == 1:
		return "CORNER READING: RED EDGED THE ROUND"
	return "CORNER READING: EVEN ROUND"


static func _best_attempt(fighter: RoundJudging.FighterRound) -> float:
	var best: float = 0.0
	for progress: float in fighter.attempts:
		best = maxf(best, progress)
	return best


static func _ceiling_ratio(stamina: StaminaPool) -> float:
	if stamina == null or stamina.base_max <= 0.0:
		return 1.0
	return clampf(stamina.current_max / stamina.base_max, 0.0, 1.0)


static func round_stats_text(blue: RoundJudging.FighterRound, stamina: StaminaPool) -> String:
	var peak: int = roundi(_best_attempt(blue) * 100.0)
	var ceiling: int = roundi(_ceiling_ratio(stamina) * 100.0)
	var fmt: String = (
		LocalText.message("SUB ATTEMPTS %d (%d%% PEAK)  ·  TAKEDOWNS %d  ·  PASSES %d")
		+ LocalText.message("  ·  SWEEPS %d  ·  TOP CONTROL %ds  ·  STAMINA CAP %d%%")
	)
	return (
		fmt
		% [
			blue.attempts.size(),
			peak,
			blue.takedowns,
			blue.passes,
			blue.sweeps,
			roundi(blue.control_seconds),
			ceiling,
		]
	)


static func positive_feedback(
	blue: RoundJudging.FighterRound, red: RoundJudging.FighterRound
) -> String:
	## Original IAdvTbl positive bucket (flags & 4 != 0, 0x82c368d8): highest-priority strengths.
	var points: PackedStringArray = PackedStringArray()
	if blue.near_finish():
		points.append(LocalText.message("Keep trying — you almost finished the submission."))
	elif blue.submission_value() > 0.0:
		points.append(LocalText.message("Your submission attempts have been chosen well."))
	if blue.takedowns > 0:
		points.append(LocalText.message("Excellent control with the takedown (%d landed).") % blue.takedowns)
	if blue.sweeps > 0:
		points.append(LocalText.message("Great sweeps from the ground position (%d reversal(s)).") % blue.sweeps)
	if blue.passes > 0:
		points.append(LocalText.message("Good job passing guard to advance position (%d pass(es)).") % blue.passes)
	if blue.control_seconds >= 15.0 or blue.control_seconds > red.control_seconds + 5.0:
		points.append(
			LocalText.message("Strong top control dictating the pace (%ds on top).") % roundi(blue.control_seconds)
		)
	if red.takedowns == 0 and red.passes == 0 and red.attempts.is_empty() and blue.actions() > 0:
		points.append(LocalText.message("Good job stopping your opponent's transitions."))
	if points.is_empty():
		return LocalText.message("Stay patient. Opportunity will come — look for your opening.")
	return " ".join(points.slice(0, 2))


static func improvement_feedback(
	blue: RoundJudging.FighterRound, red: RoundJudging.FighterRound, stamina: StaminaPool
) -> String:
	## Original IAdvTbl negative bucket + coaching instruction (0x82c368b0, controller-only).
	var points: PackedStringArray = PackedStringArray()
	if not red.attempts.is_empty():
		points.append(
			LocalText.message("Don't get caught in submissions: defend early with RS or press R1 to escape.")
		)
	if red.takedowns > 0:
		points.append(LocalText.message("You are being taken down too easily: press R2 on Red's shots to sprawl."))
	if red.passes > 0 or red.sweeps > 0:
		points.append(
			LocalText.message("You need to block his transitions: time R2 in the window to stop passes and sweeps.")
		)
	if red.control_seconds > blue.control_seconds + 10.0:
		points.append(
			LocalText.message("Work to reverse from the bottom: use RS or L1 + RS to sweep and reclaim top position.")
		)
	if blue.takedowns == 0 and blue.control_seconds < 10.0:
		points.append(
			LocalText.message("Take the fight to the ground: shoot with L2 + RS or pull guard with RS ↓ from the clinch.")
		)
	if blue.attempts.is_empty():
		points.append(
			LocalText.message("Go for more submissions: attack with L1 + X / △ / ○ / □ after stabilizing control.")
		)
	if _ceiling_ratio(stamina) < 0.75:
		points.append(
			LocalText.message("You're getting gassed too easily: pace transitions to preserve your stamina cap.")
		)
	if points.is_empty():
		return LocalText.message("I don't see any bad areas — keep the pressure on and look for L1 + X / △ / ○ / □.")
	return " ".join(points.slice(0, 2))
