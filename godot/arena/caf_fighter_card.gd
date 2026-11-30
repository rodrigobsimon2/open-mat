class_name CafFighterCard
extends PanelContainer
## Top-right card of the Create A Fighter screen, after the original (weight
## class in yellow, first name, nickname, last name, flag, home, OVERALL; frame
## of DAT/mov/mode_car.wmv at 0 s), plus the Open Mat record and skill points.
## Example: card.refresh(profile)

const WIDTH: float = 470.0
const CLASS_COLOR: Color = Color(1.0, 0.80, 0.30)

var class_label: Label
var name_label: Label
var nickname_label: Label
var flag_rect: TextureRect
var country_label: Label
var overall_label: Label


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(0.03, 0.03, 0.045, 0.78)
	style.border_width_right = 6
	style.border_color = BroadcastStyle.RED
	style.set_content_margin_all(20.0)
	add_theme_stylebox_override("panel", style)
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 4)
	add_child(stack)
	class_label = _line(stack, 20, CLASS_COLOR)
	nickname_label = _line(stack, 20, Color(0.80, 0.82, 0.86))
	name_label = _line(stack, 34, Color.WHITE)
	flag_rect = TextureRect.new()
	flag_rect.custom_minimum_size = Vector2(54.0, 36.0)
	flag_rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	flag_rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT
	flag_rect.size_flags_horizontal = Control.SIZE_SHRINK_END
	stack.add_child(flag_rect)
	country_label = _line(stack, 18, Color(0.80, 0.82, 0.86))
	overall_label = _line(stack, 22, Color.WHITE)


static func _line(parent: Control, size: int, color: Color) -> Label:
	var label: Label = BroadcastStyle.label("", size, color, true)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	label.clip_text = true
	parent.add_child(label)
	return label


func refresh(profile: CafProfile) -> void:
	class_label.text = profile.weight_class().to_upper()
	nickname_label.text = '"%s"' % profile.nickname.to_upper() if not profile.nickname.is_empty() else ""
	name_label.text = profile.display_name().to_upper()
	flag_rect.texture = BroadcastStyle.flag(profile.country)
	country_label.text = String(CafEditRows.COUNTRY_NAMES.get(profile.country, profile.country.to_upper()))
	overall_label.text = "OVERALL %d   ·   %s   ·   %d PTS" % [
		profile.overall(), profile.record_text(), profile.skill_points
	]
