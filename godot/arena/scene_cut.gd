class_name SceneCut
extends CanvasLayer
## A cut between two scenes: the picture goes black at once and fades back in.
## The original game does not animate the fighters getting up after a finish;
## its end-of-bout state (0x82e41f80) only has standing actions, so the change
## from the hold on the mat to the standing scene is a cut. The prototype used
## to morph the bodies from the ground pose to standing over 0.9 s (operator
## 29/11/2026: "ainda é mecânica").
## Example:
##   var cut: SceneCut = SceneCut.create(ceremony)
##   cut.dip()  # right after the scene was rearranged

const FADE_IN_SEC: float = 0.35

var _shade: ColorRect
var _left: float = 0.0


static func create(parent: Node) -> SceneCut:
	var cut: SceneCut = SceneCut.new()
	cut.name = "SceneCut"
	cut.layer = 4  # under the HUD and the replay banner
	parent.add_child(cut)
	return cut


static func shade_alpha(seconds_left: float) -> float:
	## Black at the cut, clear FADE_IN_SEC later. Example: shade_alpha(0.0) -> 0.0
	return clampf(seconds_left / FADE_IN_SEC, 0.0, 1.0)


func _ready() -> void:
	_shade = ColorRect.new()
	_shade.color = Color.BLACK
	_shade.set_anchors_preset(Control.PRESET_FULL_RECT)
	_shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	_shade.modulate.a = 0.0
	add_child(_shade)
	set_process(false)


func dip() -> void:
	_left = FADE_IN_SEC
	_shade.modulate.a = 1.0
	set_process(true)


func active() -> bool:
	return _left > 0.0


func _process(delta: float) -> void:
	_left = maxf(_left - delta, 0.0)
	_shade.modulate.a = shade_alpha(_left)
	if _left <= 0.0:
		set_process(false)
