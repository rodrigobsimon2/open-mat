class_name SubmissionHud
extends Control
## Octagon chase display in the broadcast style (BroadcastStyle: charcoal
## slanted panels, Barlow type, red/blue corner colours): the attacker's arc in
## his corner colour, the defender's in the other; parent injects the model.

const CENTER: Vector2 = Vector2(170.0, 196.0)
const ATTACK_COLOR: Color = BroadcastStyle.BLUE
const DEFENSE_COLOR: Color = BroadcastStyle.RED
const HEADER_HEIGHT: float = 40.0
const METER_RECT: Rect2 = Rect2(24.0, 330.0, 292.0, 16.0)
## The attacker's reserve under the meter (SubmissionOctagon.attacker_reserve):
## the chaser runs out even on the target, so time matters as much as the meter.
const RESERVE_RECT: Rect2 = Rect2(24.0, 348.0, 292.0, 5.0)
var model: SubmissionOctagon
var player_attacks: bool = true
var status: Label
var progress: ProgressBar
var instructions: RichTextLabel
var title: Label
var state_tag: Label
## The player's SubmissionProfile, as three readouts under the meter.
var factors: Array[Label] = []
const FACTOR_TOP: float = 358.0
const FACTOR_NAMES: PackedStringArray = ["SPEED", "POWER", "EFFORT"]
const BETTER: Color = Color(0.45, 0.90, 0.55)
const WORSE: Color = Color(1.0, 0.55, 0.45)
const EVEN: Color = Color(0.82, 0.83, 0.86)


func configure(octagon: SubmissionOctagon) -> void:
	## Inject the contest model before displaying the UI.
	model = octagon
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
	position = Vector2(get_viewport_rect().size.x - 360.0, 110.0)
	size = Vector2(340.0, 474.0)
	var header: BroadcastPanel = BroadcastPanel.new()
	header.stripe = BroadcastStyle.RED
	header.shade = BroadcastStyle.RED_SHADE
	header.position = Vector2.ZERO
	header.size = Vector2(size.x, HEADER_HEIGHT)
	add_child(header)
	title = BroadcastStyle.label("SUBMISSION", 24, Color.WHITE, true)
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	title.position = Vector2(22.0, 0.0)
	title.size = Vector2(200.0, HEADER_HEIGHT)
	header.add_child(title)
	var tag_panel: BroadcastPanel = BroadcastPanel.new()
	tag_panel.fill = Color(BroadcastStyle.RED, 0.95)
	tag_panel.position = Vector2(size.x - 140.0, 7.0)
	tag_panel.size = Vector2(122.0, HEADER_HEIGHT - 14.0)
	header.add_child(tag_panel)
	state_tag = BroadcastStyle.label("STRUGGLE", 16, Color.WHITE, true)
	state_tag.size = tag_panel.size
	tag_panel.add_child(state_tag)
	status = BroadcastStyle.label("", 16, Color(0.82, 0.83, 0.86))
	status.position = Vector2(18.0, HEADER_HEIGHT + 4.0)
	status.size = Vector2(304.0, 24.0)
	add_child(status)
	instructions = PadGlyphs.rich("", 15, Color.WHITE, BroadcastStyle.font(false))
	instructions.fit_content = false
	instructions.position = Vector2(14.0, 388.0)
	instructions.size = Vector2(312.0, 84.0)
	instructions.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	add_child(instructions)
	for index: int in range(FACTOR_NAMES.size()):
		var readout: Label = BroadcastStyle.label("", 15, EVEN, true)
		readout.position = Vector2(14.0 + index * 104.0, FACTOR_TOP)
		readout.size = Vector2(104.0, 26.0)
		add_child(readout)
		factors.append(readout)
	progress = ProgressBar.new()  # value holder for tests; drawn by _draw_meter
	progress.max_value = 200.0
	progress.visible = false
	add_child(progress)
	visible = false


static func factor_color(value: float, higher_is_better: bool) -> Color:
	## Green when the factor helps the player, red when it hurts (3% dead band).
	if absf(value - 1.0) < 0.03:
		return EVEN
	return BETTER if (value > 1.0) == higher_is_better else WORSE


func show_factors(profile: SubmissionProfile, cost_per_second: float) -> void:
	## What the player's ratings, stamina and traits are doing to this chase:
	## arc speed and meter speed in percent, stamina spent per second.
	## Example: hud.show_factors(contest.player_profile(), contest.player_cost())
	var values: Array[float] = [profile.cursor, profile.power, profile.effort]
	for index: int in range(factors.size()):
		factors[index].add_theme_color_override("font_color", factor_color(values[index], index < 2))
	factors[0].text = LocalText.message("SPEED %d%%") % roundi(profile.cursor * 100.0)
	factors[1].text = LocalText.message("POWER %d%%") % roundi(profile.power * 100.0)
	factors[2].text = LocalText.message("EFFORT %.1f/s") % cost_per_second


func refresh(show_contest: bool, attacking: bool, final_result: String = "") -> void:
	## Update after simulation, including the terminal tapout/escape result.
	visible = show_contest
	player_attacks = attacking
	if not visible or model == null:
		return
	state_tag.text = final_result if final_result != "" else "STRUGGLE"
	status.text = (
		LocalText.message("STAGE %02d/19  ·  CONTACT %.0f%%")
		% [model.linear_stage_index(), model.overlap_fraction() * 100.0]
	)
	# The player's arc is always drawn blue (_draw swaps the colours).
	(
		PadGlyphs
		. set_text(
			instructions,
			(
				"YOU: BLUE ARC, ATTACKING\nRS  Full push catches Red's arc, a light push stays on it.\nL3  Release"
				if attacking
				else "YOU: BLUE ARC, DEFENDING\nRS  Steer away from Red's arc. Full push runs, light push adjusts."
			)
		)
	)
	progress.value = model.meter + 100.0
	queue_redraw()


func _draw() -> void:
	if model == null:
		return
	draw_rect(
		Rect2(Vector2(0.0, HEADER_HEIGHT), size - Vector2(0.0, HEADER_HEIGHT)), BroadcastStyle.PANEL
	)
	var attack: Color = ATTACK_COLOR if player_attacks else DEFENSE_COLOR
	var defense: Color = DEFENSE_COLOR if player_attacks else ATTACK_COLOR
	_draw_arc(0.0, 360.0, 103.0, Color(0.24, 0.24, 0.26), 16.0)
	_draw_arc(model.defender_angle_deg, model.defender_bar_width_deg, 103.0, defense, 12.0)
	_draw_arc(model.attacker_angle_deg, model.attacker_bar_width_deg, 123.0, attack, 12.0)
	draw_circle(CENTER, 5.0, Color.WHITE)
	_draw_meter(attack, defense)


func _draw_meter(attack: Color, defense: Color) -> void:
	## Slanted meter: the attacker's colour fills from the centre toward the tap.
	var skew: float = BroadcastStyle.SKEW_PX * 0.5
	var rect: Rect2 = METER_RECT
	draw_colored_polygon(_slant(rect, skew), Color(0.24, 0.24, 0.26))
	var middle: float = rect.position.x + rect.size.x * 0.5
	var share: float = clampf(model.meter / 100.0, -1.0, 1.0)
	var fill: Rect2 = Rect2(middle, rect.position.y, rect.size.x * 0.5 * absf(share), rect.size.y)
	if share < 0.0:
		fill.position.x = middle - fill.size.x
	if fill.size.x > 0.5:
		draw_colored_polygon(_slant(fill, skew), attack if share > 0.0 else defense)
	draw_line(
		Vector2(middle, rect.position.y - 3.0), Vector2(middle, rect.end.y + 3.0), Color.WHITE, 2.0
	)
	_draw_reserve(attack)


func _draw_reserve(attack: Color) -> void:
	## Shrinks from the right as the attacker's hold runs out.
	draw_rect(RESERVE_RECT, Color(0.24, 0.24, 0.26))
	var left: Rect2 = RESERVE_RECT
	left.size.x *= clampf(model.attacker_reserve(), 0.0, 1.0)
	if left.size.x > 0.5:
		draw_rect(left, attack.lerp(Color.WHITE, 0.35))


static func _slant(rect: Rect2, skew: float) -> PackedVector2Array:
	return PackedVector2Array(
		[
			Vector2(rect.position.x + skew, rect.position.y),
			Vector2(rect.end.x + skew, rect.position.y),
			Vector2(rect.end.x - skew, rect.end.y),
			Vector2(rect.position.x - skew, rect.end.y),
		]
	)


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
