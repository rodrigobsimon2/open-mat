extends Node2D
## RunSheet demo target (group "runsheet_target"): moves `count` dots across the window at `speed`
## pixels per second, bouncing at the edges. Implements RunSheet's two optional methods.

@export var count: int = 50
@export var speed: float = 100.0

var _positions: PackedVector2Array = []
var _directions: PackedVector2Array = []
var _bounces := 0


func _ready() -> void:
	# Whole numbers are printed without ".0" (speed=100)
	print("demo ready: count=%d speed=%s" % [count, String.num(speed).trim_suffix(".0")])
	var rng := RandomNumberGenerator.new()
	rng.seed = 12345
	var size := get_viewport_rect().size
	for i in count:
		_positions.append(Vector2(rng.randf() * size.x, rng.randf() * size.y))
		_directions.append(Vector2.from_angle(rng.randf() * TAU))


func _process(delta: float) -> void:
	var size := get_viewport_rect().size
	for i in _positions.size():
		var p := _positions[i] + _directions[i] * speed * delta
		var d := _directions[i]
		if p.x < 0.0 or p.x > size.x:
			d.x = -d.x
			_bounces += 1
		if p.y < 0.0 or p.y > size.y:
			d.y = -d.y
			_bounces += 1
		_positions[i] = p.clamp(Vector2.ZERO, size)
		_directions[i] = d
	queue_redraw()


func _draw() -> void:
	for p in _positions:
		draw_circle(p, 4.0, Color(0.4, 0.8, 1.0))


## RunSheet: called when the warm-up ends
func start_test_measurement() -> void:
	_bounces = 0


## RunSheet: called when the measured time ends; each key becomes a column of the summary
func get_test_metrics() -> Dictionary:
	return { "dots": _positions.size(), "bounces": _bounces }
