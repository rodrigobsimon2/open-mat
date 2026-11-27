class_name ScoreboardHud
extends Control
## Top-centre bout scoreboard: ruleset, round and clock, and the result at
## the end. Judges' cards appear during rests only with open scoring.
## Example: hud.refresh(director)

var headline: Label
var detail: Label


func _ready() -> void:
	# Centred under the stamina bars (the parent CanvasLayer is not a Control).
	anchor_left = 0.5
	anchor_right = 0.5
	offset_left = -360.0
	offset_right = 360.0
	offset_top = 50.0
	offset_bottom = 120.0
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	headline = _label(22, 0.0)
	detail = _label(16, 34.0)


func _label(font_size: int, top: float) -> Label:
	var label: Label = Label.new()
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	label.position = Vector2(0.0, top)
	label.size = Vector2(720.0, 30.0)
	label.add_theme_font_size_override("font_size", font_size)
	label.add_theme_color_override("font_outline_color", Color.BLACK)
	label.add_theme_constant_override("outline_size", 6)
	add_child(label)
	return label


func refresh(director: BoutDirector) -> void:
	if director == null or headline == null:
		return
	headline.text = director.headline()
	## Closed scoring: no cards on screen during the bout; the decision line
	## (BoutDirector.result_text) reads the totals at the end.
	var resting: bool = (
		director.phase == BoutDirector.Phase.REST
		or director.phase == BoutDirector.Phase.CHAMPIONSHIP_REST
	)
	detail.text = director.last_cards_text() if resting and director.rules.open_scoring else ""
