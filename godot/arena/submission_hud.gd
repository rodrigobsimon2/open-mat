class_name SubmissionHud
extends Control
## Octagon chase display: blue attack, red defense; parent injects the model.

const CENTER: Vector2 = Vector2(170.0, 180.0)
const ATTACK_COLOR: Color = Color(0.2, 0.55, 1.0)
const DEFENSE_COLOR: Color = Color(1.0, 0.3, 0.25)
var model: SubmissionOctagon
var player_attacks: bool = true
var status: Label
var progress: ProgressBar
var instructions: Label


func configure(octagon: SubmissionOctagon) -> void:
	## Inject the contest model before displaying the UI.
	model = octagon
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
	position = Vector2(get_viewport_rect().size.x - 360.0, 126.0)
	size = Vector2(340.0, 430.0)
	status = _make_label(Vector2(12.0, 12.0), Vector2(316.0, 44.0))
	instructions = _make_label(Vector2(12.0, 348.0), Vector2(316.0, 78.0))
	progress = ProgressBar.new()
	progress.position = Vector2(20.0, 316.0)
	progress.size = Vector2(300.0, 22.0)
	progress.max_value = 200.0
	progress.show_percentage = false
	add_child(progress)
	visible = false


func refresh(show_contest: bool, attacking: bool, final_result: String = "") -> void:
	## Update after simulation, including the terminal tapout/escape result.
	visible = show_contest
	player_attacks = attacking
	if not visible or model == null:
		return
	status.text = "FINALIZAÇÃO — %s\nEstágio %02d/19 · contato %.0f%%" % [final_result if final_result != "" else "DISPUTA", model.linear_stage_index(), model.overlap_fraction() * 100.0]
	instructions.text = "AZUL caça · VERMELHO foge\n%s\nL3: soltar · Menu: reiniciar" % ("Você: AZUL · RS para perseguir" if attacking else "Você: VERMELHO · RS para fugir")
	progress.value = model.meter + 100.0
	queue_redraw()


func _make_label(at: Vector2, dimensions: Vector2) -> Label:
	var label: Label = Label.new()
	label.position = at
	label.size = dimensions
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(label)
	return label


func _draw() -> void:
	if model == null:
		return
	draw_style_box(_panel_style(), Rect2(Vector2.ZERO, size))
	_draw_arc(0.0, 360.0, 103.0, Color(0.25, 0.29, 0.35), 16.0)
	_draw_arc(model.defender_angle_deg, model.defender_bar_width_deg, 103.0, DEFENSE_COLOR, 12.0)
	_draw_arc(model.attacker_angle_deg, model.attacker_bar_width_deg, 123.0, ATTACK_COLOR, 12.0)
	draw_circle(CENTER, 5.0, Color.WHITE)


func _draw_arc(angle: float, width: float, radius: float, color: Color, thickness: float) -> void:
	var points: PackedVector2Array = PackedVector2Array()
	var samples: int = maxi(2, ceili(width / 3.0))
	for index: int in range(samples + 1):
		points.append(CENTER + ring_point(angle - width * 0.5 + width * float(index) / samples, radius))
	draw_polyline(points, color, thickness, true)


static func ring_point(angle_degrees: float, radius: float) -> Vector2:
	## Intersect the ray with an octagon; also used by geometric tests.
	var angle: float = deg_to_rad(fposmod(angle_degrees, 360.0))
	var sector_angle: float = wrapf(angle + PI / 8.0, -PI / 8.0, PI / 8.0)
	return Vector2.from_angle(angle) * radius * cos(PI / 8.0) / cos(sector_angle)


func _panel_style() -> StyleBoxFlat:
	var panel: StyleBoxFlat = StyleBoxFlat.new()
	panel.bg_color = Color(0.035, 0.045, 0.065, 0.94)
	panel.set_corner_radius_all(12)
	return panel
