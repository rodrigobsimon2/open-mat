class_name IbjjfScoreboardHud
extends Control
## IBJJF broadcast scoreboard (operator wireframe "regras_ranking_e_hud_ibjjf_no_gi"
## and mockup "ibjjf_broadcast_hud_ranking_mockup", 29/11/2026), bottom of the
## 1920x1080 canvas:
##   [ stream pill: FloGrappling (Grand Slams) / YouTube (Opens) ]
##   [ event banner: "IBJJF PAN NO-GI CHAMPIONSHIP | MAT 08" ]
##   /[blue edge] NAME | ADV | PEN | PTS | clock | PTS | ADV | PEN | NAME [white edge]\
## The created (blue) fighter is on the left with the royal-blue edge, the
## opponent on the right with the white edge; points in a white box with a
## black number, ADV gold, PEN red, countdown in the middle. The latest call
## (+2 TAKEDOWN, ADVANTAGE, PENALTY) flashes above the scorer's side and the
## banner reads the result at the end. A stream watermark sits top-right.
## While points are being stabilized, a "+N · 3-SECOND COUNT" bar fills over
## the scorer's name (IbjjfMatch.stabilizing_share), like the referee's count.
## Stamina bars go just above each name (StaminaHud.place, flat). Everything
## here is square: the slanted UFC panel left its tips past the blue and
## white edges (operator, 30/11/2026: "tem pontas sobrando").
## UFC BJJ Opens (operator 03/12/2026) reuse the strip until the event gets its
## own HUD: no advantages there, so the ADV boxes hide and PEN reads NEG
## (negative points, already taken off PTS) - use_opens_columns().
## Example: hud.refresh(director)

const STRIP_WIDTH: float = 1400.0
const STRIP_HEIGHT: float = 58.0
const STRIP_TOP: float = 1080.0 - 40.0 - STRIP_HEIGHT
const EDGE_WIDTH: float = 16.0
const BOX_ADV: float = 50.0
const BOX_PEN: float = 50.0
const BOX_PTS: float = 66.0
const CLOCK_WIDTH: float = 136.0
const BANNER_HEIGHT: float = 30.0
const BANNER_WIDTH: float = 640.0
const PILL_HEIGHT: float = 30.0
const CALL_SECONDS: float = 2.6
const ROYAL_BLUE: Color = BroadcastStyle.EDGE_BLUE
const GOLD: Color = Color("#443820")
const PEN_RED: Color = Color("#4a2629")  # penalty plate; CORNER_RED text on it reads 5.0:1
const GOLD_INK: Color = Color("#ffe0a0")
const STREAM_LOGOS: Dictionary = {
	"flograppling": "res://assets/career/media/flograppling.png",
	"youtube": "res://assets/career/media/youtube_one.png",
}
const STREAM_TITLES: Dictionary = {
	"flograppling": "FLO | GRAPPLING", "youtube": "▶ YOUTUBE LIVE", "ufc_fight_pass": "UFC FIGHT PASS"
}

var clock_label: Label
var banner_label: Label
var stream_label: Label
var call_label: Label
## [blue, red] name, points, advantages and penalties labels.
var name_labels: Array[Label] = []
var points_labels: Array[Label] = []
var advantage_labels: Array[Label] = []
var penalty_labels: Array[Label] = []
var advantage_boxes: Array[ColorRect] = []
var penalty_captions: Array[Label] = []
var watermark: TextureRect
## The white plate a dark stream mark sits on (operator 19/12/2026: the YouTube mark).
var watermark_plate: Panel
var count_box: ColorRect
var count_fill: ColorRect
var count_label: Label
var _banner_text: String = ""
var _shown_call: String = ""
var _call_age: float = 0.0


static func left_edge() -> float:
	return (1920.0 - STRIP_WIDTH) * 0.5


static func name_rect(blue_side: bool) -> Rect2:
	## Name area of one fighter (stamina bars sit just above it).
	var name_width: float = (STRIP_WIDTH - CLOCK_WIDTH) * 0.5 - BOX_ADV - BOX_PEN - BOX_PTS
	var x: float = left_edge() if blue_side else 1920.0 - left_edge() - name_width
	return Rect2(x, STRIP_TOP, name_width, STRIP_HEIGHT)


static func stamina_rect(blue_side: bool) -> Rect2:
	## Strip above the outer part of a name, from the strip's outer edge to
	## just short of the centred banner.
	var start: float = left_edge()
	var width: float = (1920.0 - BANNER_WIDTH) * 0.5 - 12.0 - start
	var x: float = start if blue_side else 1920.0 - start - width
	return Rect2(x, STRIP_TOP, width, STRIP_HEIGHT)


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	_build_strip()
	_build_banner()
	_build_watermark()
	call_label = BroadcastStyle.label("", 24, Color.WHITE, true)
	call_label.add_theme_color_override("font_outline_color", Color.BLACK)
	call_label.add_theme_constant_override("outline_size", 6)
	call_label.size = Vector2(name_rect(true).size.x, 34.0)
	add_child(call_label)
	_build_count()
	configure("youtube", "IBJJF NO-GI OPEN", "MAT 01")
	set_fighters("BLUE", "RED")


func _build_strip() -> void:
	var strip: ColorRect = _box(self, Rect2(left_edge(), STRIP_TOP, STRIP_WIDTH, STRIP_HEIGHT), BroadcastStyle.DESK)
	_box(strip, Rect2(0.0, 0.0, EDGE_WIDTH, STRIP_HEIGHT), ROYAL_BLUE)
	_box(strip, Rect2(STRIP_WIDTH - EDGE_WIDTH, 0.0, EDGE_WIDTH, STRIP_HEIGHT), Color.WHITE)
	var middle: float = STRIP_WIDTH * 0.5
	var clock_box: ColorRect = _box(
		strip, Rect2(middle - CLOCK_WIDTH * 0.5, 0.0, CLOCK_WIDTH, STRIP_HEIGHT), BroadcastStyle.CLOCK_PAPER
	)
	BroadcastStyle.mark(clock_box, BroadcastStyle.Mark.CLOCK, Vector2(12, 17), BroadcastStyle.CLOCK_INK)
	clock_label = BroadcastStyle.label("10:00", 36, BroadcastStyle.CLOCK_INK, true)
	clock_label.position.x = 36
	clock_label.size = clock_box.size - Vector2(40, 0)
	clock_box.add_child(clock_label)
	_build_side(strip, true, middle - CLOCK_WIDTH * 0.5)
	_build_side(strip, false, middle + CLOCK_WIDTH * 0.5)


func _build_side(strip: Control, blue_side: bool, inner_x: float) -> void:
	## Boxes run outward from the clock: PTS, then PEN and ADV (mirrored per side).
	var sign_x: float = -1.0 if blue_side else 1.0
	var x: float = inner_x
	var pts_box: ColorRect = _box(strip, _span(x, BOX_PTS, sign_x), BroadcastStyle.DESK_RIM)
	x += sign_x * BOX_PTS
	var first: Array = [BOX_PEN, PEN_RED, "PEN"] if blue_side else [BOX_ADV, GOLD, "ADV"]
	var second: Array = [BOX_ADV, GOLD, "ADV"] if blue_side else [BOX_PEN, PEN_RED, "PEN"]
	var first_box: ColorRect = _box(strip, _span(x, first[0], sign_x), first[1])
	x += sign_x * float(first[0])
	var second_box: ColorRect = _box(strip, _span(x, second[0], sign_x), second[1])
	x += sign_x * float(second[0])
	var pts: Label = BroadcastStyle.label("0", 40, Color.WHITE, true)
	pts.size = pts_box.size
	pts_box.add_child(pts)
	var adv_box: ColorRect = second_box if blue_side else first_box
	var pen_box: ColorRect = first_box if blue_side else second_box
	var adv: Label = _counter(adv_box, "Adv", GOLD_INK)
	var pen: Label = _counter(pen_box, "Pen", BroadcastStyle.EDGE_RED)
	advantage_boxes.append(adv_box)
	penalty_captions.append(pen_box.get_child(0) as Label)
	var name_width: float = absf(x - (EDGE_WIDTH if blue_side else STRIP_WIDTH - EDGE_WIDTH))
	var name: Label = BroadcastStyle.label("", 28, Color.WHITE, true)
	name.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	name.position = Vector2(EDGE_WIDTH if blue_side else x, 0.0)
	name.size = Vector2(name_width, STRIP_HEIGHT)
	strip.add_child(name)
	name_labels.append(name)
	points_labels.append(pts)
	advantage_labels.append(adv)
	penalty_labels.append(pen)


static func _span(x: float, width: float, sign_x: float) -> Rect2:
	return Rect2(x - width if sign_x < 0.0 else x, 0.0, width, STRIP_HEIGHT)


func _counter(box: ColorRect, caption: String, caption_color: Color) -> Label:
	var tag: Label = BroadcastStyle.label(caption, 13, caption_color, true)
	tag.position = Vector2(0.0, 4.0)
	tag.size = Vector2(box.size.x, 14.0)
	box.add_child(tag)
	var value: Label = BroadcastStyle.label("0", 28, Color.WHITE, true)
	value.position = Vector2(0.0, 16.0)
	value.size = Vector2(box.size.x, STRIP_HEIGHT - 18.0)
	box.add_child(value)
	return value


static func _box(parent: Control, rect: Rect2, color: Color) -> ColorRect:
	var box: ColorRect = ColorRect.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	box.color = color
	box.position = rect.position
	box.size = rect.size
	parent.add_child(box)
	return box


func _build_banner() -> void:
	var banner: ColorRect = _box(
		self,
		Rect2(
			(1920.0 - BANNER_WIDTH) * 0.5, STRIP_TOP - BANNER_HEIGHT, BANNER_WIDTH, BANNER_HEIGHT
		),
		BroadcastStyle.DESK_RIM
	)
	banner_label = BroadcastStyle.label("", 18, Color(0.89, 0.91, 0.94), true)
	banner_label.size = banner.size
	banner_label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	banner.add_child(banner_label)
	var pill_width: float = 260.0
	var pill: ColorRect = _box(
		self,
		Rect2(
			(1920.0 - pill_width) * 0.5,
			banner.position.y - PILL_HEIGHT,
			pill_width,
			PILL_HEIGHT
		),
		BroadcastStyle.DESK
	)
	stream_label = BroadcastStyle.label("", 15, Color.WHITE, true)
	stream_label.size = pill.size
	pill.add_child(stream_label)


func _build_watermark() -> void:
	watermark_plate = Panel.new()
	watermark_plate.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var plate: StyleBoxFlat = StyleBoxFlat.new()
	plate.bg_color = UiTokens.LOGO_PLATE
	plate.set_corner_radius_all(UiTokens.LOGO_PLATE_RADIUS)
	watermark_plate.add_theme_stylebox_override("panel", plate)
	watermark_plate.position = Vector2(1920.0 - 48.0 - 150.0 - 12.0, 32.0 - 6.0)
	watermark_plate.size = Vector2(150.0 + 24.0, 64.0 + 12.0)
	watermark_plate.visible = false
	add_child(watermark_plate)
	watermark = TextureRect.new()
	watermark.mouse_filter = Control.MOUSE_FILTER_IGNORE
	watermark.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	watermark.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	watermark.position = Vector2(1920.0 - 48.0 - 150.0, 32.0)
	watermark.size = Vector2(150.0, 64.0)
	watermark.modulate = Color(1, 1, 1, 0.85)
	add_child(watermark)


func _build_count() -> void:
	count_box = _box(self, Rect2(0.0, 0.0, 300.0, 30.0), Color(0.05, 0.06, 0.08, 0.92))
	count_fill = _box(count_box, Rect2(0.0, 26.0, 0.0, 4.0), GOLD)
	count_label = BroadcastStyle.label("", 17, Color.WHITE, true)
	count_label.size = Vector2(300.0, 26.0)
	count_box.add_child(count_label)
	count_box.visible = false


func show_count(match_state: IbjjfMatch) -> void:
	var share: float = match_state.stabilizing_share()
	count_box.visible = match_state.pending_fighter >= 0
	if not count_box.visible:
		return
	var rect: Rect2 = stamina_rect(match_state.pending_fighter == 0)
	count_box.position = Vector2(rect.get_center().x - 150.0, STRIP_TOP - 58.0)
	count_label.text = LocalText.message("+%d  ·  3-SECOND COUNT") % match_state.pending_points
	count_fill.size.x = 300.0 * share


func configure(stream: String, event_title: String, mat_label: String) -> void:
	## Stream id ("flograppling" / "youtube") and the event banner.
	stream_label.text = str(STREAM_TITLES.get(stream, stream.to_upper()))
	var logo_path: String = str(STREAM_LOGOS.get(stream, ""))
	watermark.texture = load(logo_path) as Texture2D if ResourceLoader.exists(logo_path) else null
	var plated: bool = watermark.texture != null and CareerCatalog.is_dark_logo(logo_path)
	watermark_plate.visible = plated
	watermark.modulate = Color(1, 1, 1, 1.0 if plated else 0.85)
	_banner_text = event_title.to_upper()
	if not mat_label.is_empty():
		_banner_text += "  |  " + mat_label.to_upper()
	banner_label.text = _banner_text


func use_opens_columns() -> void:
	## UFC BJJ Opens board: points and negative points only.
	for box: ColorRect in advantage_boxes:
		box.visible = false
	for caption: Label in penalty_captions:
		caption.text = "NEG"


static func period_line(director: BoutDirector) -> String:
	## What an Opens gold medal final is in right now ("" for other bouts).
	## Example: period_line(director) -> "REGULATION · SUBMISSION ONLY"
	if not director.rules.submission_only_regulation:
		return ""
	match director.phase:
		BoutDirector.Phase.ROUND:
			return "REGULATION · SUBMISSION ONLY"
		BoutDirector.Phase.CHAMPIONSHIP_REST:
			return "REST · OVERTIME WITH POINTS NEXT"
		BoutDirector.Phase.CHAMPIONSHIP:
			return "OVERTIME · POINTS"
	return ""


func set_fighters(blue: String, red: String) -> void:
	name_labels[0].text = blue.to_upper()
	name_labels[1].text = red.to_upper()


func show_cards(match_cards: Array[IbjjfScoring.Card]) -> void:
	for side: int in range(2):
		points_labels[side].text = str(match_cards[side].points)
		advantage_labels[side].text = str(match_cards[side].advantages)
		penalty_labels[side].text = str(match_cards[side].penalties)


func refresh(director: BoutDirector, delta: float = 0.0) -> void:
	if director == null or director.points == null:
		return
	var arena: GrapplingArena = director.arena
	if arena != null and name_labels[0].text != arena.blue_name.to_upper():
		set_fighters(arena.blue_name, arena.red_name)
	show_cards(director.points.cards)
	clock_label.text = director.clock_text()
	var over: bool = director.phase == BoutDirector.Phase.OVER
	var period: String = period_line(director)
	banner_label.text = _banner_text if period.is_empty() else "UFC BJJ OPENS  |  " + LocalText.message(period)
	if over and arena != null:
		banner_label.text = _named_result(director, arena)
	_show_call(director.points, delta)
	show_count(director.points)


func _named_result(director: BoutDirector, arena: GrapplingArena) -> String:
	var text: String = director.result_text()
	text = text.replace("BLUE", "\u0001").replace("RED", "\u0002")
	return text.replace("\u0001", arena.blue_name.to_upper()).replace(
		"\u0002", arena.red_name.to_upper()
	)


func _show_call(match_state: IbjjfMatch, delta: float) -> void:
	if match_state.last_call != _shown_call:
		_shown_call = match_state.last_call
		_call_age = 0.0
	else:
		_call_age += delta
	var live: bool = not _shown_call.is_empty() and _call_age < CALL_SECONDS
	call_label.visible = live
	if not live:
		return
	var rect: Rect2 = name_rect(match_state.last_call_fighter != 1)
	call_label.text = _shown_call
	call_label.position = Vector2(rect.position.x, STRIP_TOP - BANNER_HEIGHT - PILL_HEIGHT - 40.0)
	call_label.size.x = rect.size.x
	call_label.modulate.a = clampf((CALL_SECONDS - _call_age) / 0.4, 0.0, 1.0)
