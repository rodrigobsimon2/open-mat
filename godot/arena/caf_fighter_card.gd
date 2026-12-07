class_name CafFighterCard
extends PanelContainer
## Top-right card of the standalone Create A Fighter screen, after the original
## (frame of DAT/mov/mode_car.wmv at 0 s): nickname, name, flag and country.
## The original's weight class and OVERALL are career only (operator
## 30/11/2026); the New Career build shows them in CafBuildView.
## Example: card.refresh(profile)

const WIDTH: float = 470.0

var name_label: Label
var nickname_label: Label
var flag_rect: TextureRect
var country_label: Label


func _ready() -> void:
	## Hallmark redesign (07/12/2026): desk panel, no corner stripe; the
	## name is the one display head, the rest body text.
	custom_minimum_size = Vector2(WIDTH, 0.0)
	add_theme_stylebox_override("panel", UiTokens.box(Color(UiTokens.PAPER_2, 0.92), UiTokens.RULE, UiTokens.RULE_WIDTH, UiTokens.SPACE_LG))
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", int(UiTokens.SPACE_XS))
	add_child(stack)
	nickname_label = _line(stack, UiTokens.text("", UiTokens.BODY, UiTokens.INK_2, 500))
	name_label = _line(stack, UiTokens.head("", UiTokens.SECTION, UiTokens.INK, 700))
	var country_row: HBoxContainer = HBoxContainer.new()
	country_row.alignment = BoxContainer.ALIGNMENT_END
	country_row.add_theme_constant_override("separation", int(UiTokens.SPACE_SM))
	stack.add_child(country_row)
	country_label = _line(country_row, UiTokens.text("", UiTokens.BODY, UiTokens.INK_2, 500))
	country_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	flag_rect = TextureRect.new()
	flag_rect.custom_minimum_size = Vector2(48.0, 32.0)
	flag_rect.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	flag_rect.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	country_row.add_child(flag_rect)


static func _line(parent: Control, label: Label) -> Label:
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	label.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	label.clip_text = true
	parent.add_child(label)
	return label


func refresh(profile: CafProfile) -> void:
	nickname_label.text = "“%s”" % profile.nickname if not profile.nickname.is_empty() else ""
	nickname_label.visible = not profile.nickname.is_empty()
	name_label.text = profile.display_name().to_upper()
	flag_rect.texture = BroadcastStyle.flag(profile.country)
	country_label.text = LocalText.label(String(CafEditRows.COUNTRY_NAMES.get(profile.country, profile.country.to_upper())))
