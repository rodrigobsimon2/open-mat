class_name SubmissionHud
extends Control
## The live grappling readout keeps the blue player arc distinct from red.
## Progress toward a tap and the attacker's reserve have separate tracks.
## Slimmed on 18/12/2026 (operator: "tem muito texto e muitas informações, fora que
## estão se extrapolando os textos"): the header, the octagon, the two tracks and one
## line of glyphs. The stage line, the three factor readouts and the paragraph are gone.

const CENTER: Vector2 = Vector2(170.0, 186.0)
const ATTACK_COLOR: Color = BroadcastStyle.EDGE_BLUE
const DEFENSE_COLOR: Color = BroadcastStyle.EDGE_RED
const HEADER_HEIGHT: float = 48.0
const METER_RECT: Rect2 = Rect2(24.0, 320.0, 292.0, 16.0)
## The attacker's reserve under the meter (SubmissionOctagon.attacker_reserve):
## the chaser runs out even on the target, so time matters as much as the meter.
const RESERVE_RECT: Rect2 = Rect2(24.0, 338.0, 292.0, 5.0)
const HINT_TOP: float = 354.0
const PANEL: Vector2 = Vector2(340.0, 398.0)
const TOP_PX: float = 110.0
const TITLE_LEFT: float = 47.0
const HEADER_PAD: float = 18.0
const SUB_INK: Color = Color("#e2eded")
var model: SubmissionOctagon
var player_attacks: bool = true
var progress: ProgressBar
## One line of glyphs: what the pad does in this chase.
var instructions: RichTextLabel
var title: Label
var state_tag: Label


func configure(octagon: SubmissionOctagon) -> void:
	## Inject the contest model before displaying the UI.
	model = octagon
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
	var canvas_width: float = get_viewport_rect().size.x if is_inside_tree() else 1920.0
	position = Vector2(canvas_width - 360.0, TOP_PX)
	size = PANEL
	var header: ColorRect = BroadcastStyle.plate(self, Rect2(0, 0, size.x, HEADER_HEIGHT), BroadcastStyle.CLOCK_PAPER)
	BroadcastStyle.mark(header, BroadcastStyle.Mark.GRIP, Vector2(14, 12), BroadcastStyle.CLOCK_INK)
	title = BroadcastStyle.label("SUBMISSION", 24, BroadcastStyle.CLOCK_INK, true)
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	title.clip_text = true
	title.position = Vector2(TITLE_LEFT, 0.0)
	header.add_child(title)
	state_tag = BroadcastStyle.label("", 18, BroadcastStyle.CLOCK_INK)
	state_tag.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	header.add_child(state_tag)
	instructions = PadGlyphs.rich("", 17, SUB_INK, BroadcastStyle.font(false), HORIZONTAL_ALIGNMENT_CENTER)
	instructions.fit_content = false
	instructions.autowrap_mode = TextServer.AUTOWRAP_OFF
	instructions.position = Vector2(24.0, HINT_TOP)
	instructions.size = Vector2(292.0, 30.0)
	add_child(instructions)
	progress = ProgressBar.new()  # value holder for tests; drawn by _draw_meter
	progress.max_value = 200.0
	progress.visible = false
	add_child(progress)
	visible = false


func _fit_header() -> void:
	## The role takes the width its text needs, on the right; the title has the rest,
	## so neither runs over the other in any language.
	var tag_px: float = ceilf(state_tag.get_theme_font("font").get_string_size(state_tag.text, HORIZONTAL_ALIGNMENT_LEFT, -1, state_tag.get_theme_font_size("font_size")).x) + 2.0
	state_tag.size = Vector2(tag_px, HEADER_HEIGHT)
	state_tag.position = Vector2(size.x - HEADER_PAD - tag_px, 0.0)
	title.size = Vector2(state_tag.position.x - TITLE_LEFT - 8.0, HEADER_HEIGHT)


func refresh(show_contest: bool, attacking: bool, final_result: String = "") -> void:
	## Update after simulation, including the terminal tapout/escape result.
	visible = show_contest
	player_attacks = attacking
	if not visible or model == null:
		return
	var role: String = "Attacking" if attacking else "Defending"
	state_tag.text = LocalText.message(final_result if not final_result.is_empty() else role)
	_fit_header()
	# The player's arc is always drawn blue (_draw swaps the colours).
	PadGlyphs.set_text(instructions, UiKit.prompt_text([["RS", "CHASE"], ["L3", "RELEASE"]] if attacking else [["RS", "ESCAPE"]]))
	progress.value = model.meter + 100.0
	queue_redraw()


func _draw() -> void:
	if model == null:
		return
	draw_rect(
		Rect2(Vector2(0.0, HEADER_HEIGHT), size - Vector2(0.0, HEADER_HEIGHT)), BroadcastStyle.DESK
	)
	var attack: Color = ATTACK_COLOR if player_attacks else DEFENSE_COLOR
	var defense: Color = DEFENSE_COLOR if player_attacks else ATTACK_COLOR
	_draw_arc(0.0, 360.0, 103.0, BroadcastStyle.DESK_RIM, 12.0)
	_draw_arc(0.0, 360.0, 123.0, BroadcastStyle.DESK_RIM, 12.0)
	_draw_arc(model.defender_angle_deg, model.defender_bar_width_deg, 103.0, defense, 12.0)
	_draw_arc(model.attacker_angle_deg, model.attacker_bar_width_deg, 123.0, attack, 12.0)
	draw_line(CENTER - Vector2(13, 0), CENTER + Vector2(13, 0), BroadcastStyle.READOUT, 2, true)
	draw_line(CENTER - Vector2(0, 13), CENTER + Vector2(0, 13), BroadcastStyle.READOUT, 2, true)
	_draw_meter(attack, defense)


func _draw_meter(attack: Color, defense: Color) -> void:
	## Attack progress pushes from the centre toward the tap.
	var rect: Rect2 = METER_RECT
	draw_rect(rect, BroadcastStyle.DESK_RIM)
	var middle: float = rect.position.x + rect.size.x * 0.5
	var share: float = clampf(model.meter / 100.0, -1.0, 1.0)
	var fill: Rect2 = Rect2(middle, rect.position.y, rect.size.x * 0.5 * absf(share), rect.size.y)
	if share < 0.0:
		fill.position.x = middle - fill.size.x
	if fill.size.x > 0.5:
		draw_rect(fill, attack if share > 0.0 else defense)
	draw_line(
		Vector2(middle, rect.position.y - 3.0), Vector2(middle, rect.end.y + 3.0), Color.WHITE, 2.0
	)
	_draw_reserve(attack)


func _draw_reserve(attack: Color) -> void:
	## Shrinks from the right as the attacker's hold runs out.
	draw_rect(RESERVE_RECT, BroadcastStyle.DESK_RIM)
	var left: Rect2 = RESERVE_RECT
	left.size.x *= clampf(model.attacker_reserve(), 0.0, 1.0)
	if left.size.x > 0.5:
		draw_rect(left, attack.lerp(Color.WHITE, 0.35))


func _draw_arc(angle: float, width: float, radius: float, color: Color, thickness: float) -> void:
	var points: PackedVector2Array = PackedVector2Array()
	var samples: int = maxi(2, ceili(width / 3.0))
	for index: int in range(samples + 1):
		points.append(
			CENTER + ring_point(angle - width * 0.5 + width * float(index) / samples, radius)
		)
	draw_polyline(points, color, thickness, true)


static func ring_point(angle_degrees: float, radius: float) -> Vector2:
	## Intersect the ray with an octagon; also used by geometric tests.
	var angle: float = deg_to_rad(fposmod(angle_degrees, 360.0))
	var sector_angle: float = wrapf(angle + PI / 8.0, -PI / 8.0, PI / 8.0)
	return Vector2.from_angle(angle) * radius * cos(PI / 8.0) / cos(sector_angle)
