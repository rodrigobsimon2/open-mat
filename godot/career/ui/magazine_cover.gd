class_name MagazineCover
extends Control
## A magazine cover with the player's own fighter (operator 16/12/2026: "vamos usar o
## hallmark e o impeccable para desenvolver as capas das revistas tipo as imagens
## anexadas", a basketball game's cover and a GracieMag). The athlete is rendered
## live (CafPreview) between the printed layers: masthead, the title won, the name
## and three facts of the career (CareerMedia.cover_data). One layout per magazine:
## GRACIEMAG is a night cover with the athlete at the right and the callouts down
## the left; JIU-JITSU MAGAZINE is a paper cover with the name on a black band.
## No arena photo, no sponsor and no other game's brand (operator 13/12/2026).
## The colours are the printed object's own, as the medals keep theirs (DESIGN.md).
## Example: add_child(MagazineCover.create(state.covers[-1], profile, 800.0))

const BASE: Vector2 = Vector2(900.0, 1200.0)
const NIGHT: Color = Color("#0b1626")
const GRACIE_BLUE: Color = Color("#5aa2f0")
const PRINT_PAPER: Color = Color("#ece8df")
const PRINT_BLACK: Color = Color("#111111")
const PRINT_RED: Color = Color("#d8232a")
const PRINT_WHITE: Color = Color("#ffffff")
## How far the camera closes on the athlete (0 = whole body, 1 = head).
const FRAMING: float = 0.3
const TURN_RAD: float = 0.4
const SETTLE_FRAMES: int = 3
const LAYOUTS: Dictionary = {
	"graciemag": {
		"paper": NIGHT, "ink": PRINT_WHITE, "accent": GRACIE_BLUE, "band": Color(NIGHT, 0.0),
		"masthead": Rect2(44.0, 36.0, 400.0, 280.0), "issue": Rect2(560.0, 48.0, 296.0, 80.0),
		"fighter": Rect2(210.0, 150.0, 720.0, 1050.0), "callouts": Rect2(48.0, 400.0, 270.0, 0.0),
		"headline": Rect2(48.0, 880.0, 804.0, 280.0),
	},
	"jj_magazine": {
		"paper": PRINT_PAPER, "ink": PRINT_BLACK, "accent": PRINT_RED, "band": PRINT_BLACK,
		"masthead": Rect2(60.0, 40.0, 780.0, 200.0), "issue": Rect2(60.0, 250.0, 780.0, 40.0),
		"fighter": Rect2(-40.0, 230.0, 720.0, 970.0), "callouts": Rect2(590.0, 360.0, 262.0, 0.0),
		"headline": Rect2(48.0, 930.0, 804.0, 240.0),
	},
}

var data: Dictionary = {}
var profile: CafProfile
var canvas: Control
var preview: CafPreview
var _frames: int = 0


static func create(cover: Dictionary, athlete: CafProfile, height: float) -> MagazineCover:
	var page: MagazineCover = MagazineCover.new()
	page.name = "MagazineCover"
	page.data = cover
	page.profile = athlete
	page.custom_minimum_size = BASE * (height / BASE.y)
	page.size = page.custom_minimum_size
	page.clip_contents = true
	page.mouse_filter = Control.MOUSE_FILTER_IGNORE
	page._build(height / BASE.y)
	return page


static func layout_of(cover: Dictionary) -> Dictionary:
	## The magazine's layout; an unknown outlet prints as the first one.
	return LAYOUTS.get(str(cover.get("outlet", "")), LAYOUTS["graciemag"])


func _build(scale_by: float) -> void:
	var layout: Dictionary = layout_of(data)
	canvas = Control.new()
	canvas.size = BASE
	canvas.scale = Vector2(scale_by, scale_by)
	canvas.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(canvas)
	var paper: ColorRect = ColorRect.new()
	paper.color = layout["paper"]
	CareerFifa.place(canvas, paper, Vector2.ZERO, BASE)
	_masthead(layout)
	_fighter(layout["fighter"])
	_band(layout)
	_callouts(layout)
	_headline(layout)


func _masthead(layout: Dictionary) -> void:
	var outlet: Dictionary = CareerCatalog.OUTLETS.get(str(data.get("outlet", "")), {})
	var rect: Rect2 = layout["masthead"]
	if outlet.has("logo"):
		var mark: TextureRect = TextureRect.new()
		mark.texture = CareerStyle.cached_texture(str(outlet["logo"]))
		mark.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
		mark.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT
		CareerFifa.place(canvas, mark, rect.position, rect.size)
	var issue: Label = _print(LocalText.message("ISSUE %d, %s") % [int(data.get("issue", 0)), str(data.get("date", ""))], 30, layout["ink"], 700)
	issue.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	var issue_rect: Rect2 = layout["issue"]
	CareerFifa.place(canvas, issue, issue_rect.position, issue_rect.size)


func _fighter(rect: Rect2) -> void:
	## The athlete, three quarters to the camera. Without a profile (a save being
	## read by a tool) the cover prints without the picture.
	if profile == null:
		return
	preview = CafPreview.create(canvas, profile, rect)
	preview.turn(TURN_RAD)
	preview.frame(FRAMING)


func _band(layout: Dictionary) -> void:
	## What keeps the headline readable over the picture: a black band on the paper
	## cover, the night rising from the foot on the other.
	var rect: Rect2 = layout["headline"]
	var band: Color = layout["band"]
	if band.a > 0.0:
		var plate: ColorRect = ColorRect.new()
		plate.color = band
		CareerFifa.place(canvas, plate, Vector2(0.0, rect.position.y - 24.0), Vector2(BASE.x, BASE.y - rect.position.y + 24.0))
		return
	var paper: Color = layout["paper"]
	CareerFifa.gradient(canvas, Rect2(0.0, rect.position.y - 260.0, BASE.x, BASE.y - rect.position.y + 260.0), Color(paper, 0.0), paper, 180.0)


func _callouts(layout: Dictionary) -> void:
	var rect: Rect2 = layout["callouts"]
	var column: VBoxContainer = CareerFifa.column(10)
	CareerFifa.place(canvas, column, rect.position, Vector2(rect.size.x, 0.0))
	for line: Variant in data.get("lines", []):
		var rule: ColorRect = ColorRect.new()
		rule.color = layout["accent"]
		rule.custom_minimum_size = Vector2(72.0, 6.0)
		rule.size_flags_horizontal = Control.SIZE_SHRINK_BEGIN
		column.add_child(rule)
		var fact: Label = _print(str(line), 34, layout["ink"], 700)
		fact.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		fact.custom_minimum_size = Vector2(rect.size.x, 0.0)
		column.add_child(fact)
		column.add_child(_gap(14.0))


func _headline(layout: Dictionary) -> void:
	## The title won over the athlete's name, the largest thing on the cover.
	var rect: Rect2 = layout["headline"]
	var on_band: bool = (layout["band"] as Color).a > 0.0
	var column: VBoxContainer = CareerFifa.column(0)
	CareerFifa.place(canvas, column, rect.position, Vector2(rect.size.x, 0.0))
	var title: Label = _print(LocalText.message("CHAMPION OF %s") % str(data.get("event", "")), 40, layout["accent"], 800)
	title.clip_text = true
	title.custom_minimum_size = Vector2(rect.size.x, 0.0)
	column.add_child(title)
	var athlete: Label = _print(str(data.get("name", "")), 128, PRINT_WHITE if on_band else layout["ink"], 800)
	athlete.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	athlete.max_lines_visible = 2
	athlete.add_theme_constant_override("line_spacing", -22)
	athlete.custom_minimum_size = Vector2(rect.size.x, 0.0)
	column.add_child(athlete)


static func _print(text: String, size: int, ink: Color, weight: int) -> Label:
	## Cover type: Barlow Condensed capitals, as the screens' titles.
	var label: Label = CareerFifa.title(text.to_upper(), size, ink, weight)
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return label


static func _gap(height: float) -> Control:
	var gap: Control = Control.new()
	gap.custom_minimum_size = Vector2(0.0, height)
	return gap


func _process(_delta: float) -> void:
	## The picture is taken once: the pose needs a few frames to settle (a rig does
	## not move before its first frame), then the viewport stops rendering.
	if preview == null or _frames > SETTLE_FRAMES:
		return
	_frames += 1
	preview.advance(1.0 / 60.0)
	preview.frame(FRAMING)
	if _frames > SETTLE_FRAMES:
		(preview.get_child(0) as SubViewport).render_target_update_mode = SubViewport.UPDATE_ONCE
