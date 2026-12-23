class_name IbjjfLighting
extends RefCounted
## Event lighting of the IBJJF hall, after the UFC BJJ bowl (operator
## 29/11/2026: "uma iluminação melhor assim como tem nos eventos do ufc bjj",
## then "quero mais detalhismo e luzes"; tools/build_bowl_arena.gd and
## AGENTS.md). The hall stays dim so the eye goes to the bout:
## - main mat (MAT 08): one blurred-shadow key spot from above, a cool rim
##   spot from behind that separates the fighters from the background, and
##   two shadowless fills for the shadow side;
## - every other mat sits in its own pool of light (one spot each), so the
##   hall reads as ten lit competition areas instead of one dark block;
## - washers graze the walls (cool at the back, warm on the sides) and two
##   wide spots light the bleachers, so banners and public are readable.
## Only the key casts shadows (fighters and referee, ShadowBudget). The Mobile
## renderer lights a mesh with at most 8 spots: pools are narrow enough that
## a mat's panels (one MultiMesh per mat, IbjjfMatPanels) see their own pool
## and their neighbours', and the concrete floor is split in strips.
## Example: IbjjfLighting.build(hall_root)

const BACKGROUND: Color = Color("#07080c")
const AMBIENT_COLOR: Color = Color("#aab6d6")
const AMBIENT_ENERGY: float = 0.34
const KEY_HEIGHT_M: float = 9.0
const KEY_ANGLE_DEG: float = 42.0
const KEY_ENERGY: float = 2.8
const FILL_ENERGY: float = 1.3
const RIM_ENERGY: float = 2.2
const RIM_COLOR: Color = Color("#cfe0ff")
const WARM_WHITE: Color = Color("#fff4e6")
const POOL_HEIGHT_M: float = 8.6
const POOL_ANGLE_DEG: float = 30.0
const POOL_ENERGY: float = 1.5
const WASH_COOL: Color = Color("#5f8dff")
const WASH_WARM: Color = Color("#ffd9a8")
const WASH_ENERGY: float = 2.4
## Wall washers: [position, aim point, colour is cool].
const WASHERS: Array = [
	[Vector3(-18.0, 8.6, -23.5), Vector3(-18.0, 4.5, -29.0), true],
	[Vector3(-6.0, 8.6, -23.5), Vector3(-6.0, 4.5, -29.0), true],
	[Vector3(6.0, 8.6, -23.5), Vector3(6.0, 4.5, -29.0), true],
	[Vector3(18.0, 8.6, -23.5), Vector3(18.0, 4.5, -29.0), true],
	[Vector3(-25.0, 8.6, -5.0), Vector3(-29.5, 4.5, -5.0), false],
	[Vector3(26.0, 8.6, -5.0), Vector3(30.5, 4.5, -5.0), false],
]
## Wide spots over the public: [position, aim point].
const CROWD_SPOTS: Array = [
	[Vector3(0.0, 8.8, 5.0), Vector3(0.0, 0.8, 8.2)],
	[Vector3(23.0, 8.8, -5.0), Vector3(27.2, 0.8, -5.0)],
]


## Key offset from the vertical, as the bowl (build_bowl_arena.gd, ~25°).
const KEY_OFFSET_M: Vector3 = Vector3(3.2, 0.0, 2.6)

static func build(root: Node3D) -> void:
	_environment(root)
	_key(root)
	_rim(root)
	_fills(root)
	for center: Vector2 in pool_centers():
		_pool(root, center)
	for index: int in range(WASHERS.size()):
		_washer(root, index)
	for index: int in range(CROWD_SPOTS.size()):
		_crowd_spot(root, index)


static func pool_centers() -> Array[Vector2]:
	## Every mat but the main one (it has the key).
	var centers: Array[Vector2] = []
	for row: float in IbjjfPavilion.MAT_ROWS:
		for column: float in IbjjfPavilion.MAT_COLUMNS:
			if not Vector2(column, row).is_zero_approx():
				centers.append(Vector2(column, row))
	return centers


static func _environment(root: Node3D) -> void:
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = BACKGROUND
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = AMBIENT_COLOR
	environment.ambient_light_energy = AMBIENT_ENERGY
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_white = 4.0
	environment.glow_enabled = true
	environment.glow_intensity = 0.6
	environment.glow_bloom = 0.05
	environment.glow_hdr_threshold = 1.0
	environment.adjustment_enabled = true
	environment.adjustment_contrast = 1.08
	var world: WorldEnvironment = WorldEnvironment.new()
	world.name = "Ambiente"
	world.environment = environment
	root.add_child(world)


static func _spot(root: Node3D, node_name: String, at: Vector3, aim: Vector3) -> SpotLight3D:
	## Shadowless spot at `at` pointed at `aim`; callers set colour and cone.
	var spot: SpotLight3D = SpotLight3D.new()
	spot.name = node_name
	spot.shadow_enabled = false
	var up: Vector3 = Vector3.FORWARD if absf((aim - at).normalized().y) > 0.98 else Vector3.UP
	spot.transform = Transform3D(Basis.looking_at(aim - at, up), at)
	root.add_child(spot)
	return spot


static func _key(root: Node3D) -> void:
	## The bowl's key: off the vertical so the shadows fall beside the fighters
	## (analysis/graphics_gap item 8); FullQualityLook gives it a real size.
	var key: SpotLight3D = _spot(
		root, "LuzPrincipal", KEY_OFFSET_M + Vector3(0.0, KEY_HEIGHT_M, 0.0), Vector3.ZERO
	)
	key.light_color = WARM_WHITE
	key.light_energy = KEY_ENERGY
	key.spot_range = KEY_HEIGHT_M * 2.2
	key.spot_angle = KEY_ANGLE_DEG
	key.spot_angle_attenuation = 0.7
	key.spot_attenuation = 0.5
	key.shadow_enabled = true
	key.shadow_blur = 2.0
	key.light_size = 0.0
	key.shadow_bias = 0.04


static func _rim(root: Node3D) -> void:
	## From behind and above (the back of the hall): a cool edge on shoulders
	## and heads against the dim background, as on a broadcast.
	var rim: SpotLight3D = _spot(root, "LuzContra", Vector3(0.0, 7.4, -7.5), Vector3(0.0, 0.9, 0.0))
	rim.light_color = RIM_COLOR
	rim.light_energy = RIM_ENERGY
	rim.spot_range = 16.0
	rim.spot_angle = 30.0
	rim.spot_angle_attenuation = 0.8
	rim.spot_attenuation = 0.5


static func _fills(root: Node3D) -> void:
	for side: float in [-1.0, 1.0]:
		var fill: OmniLight3D = OmniLight3D.new()
		fill.name = "LuzTatame%d" % int(side)
		fill.light_color = Color("#dfe8ff")
		fill.light_energy = FILL_ENERGY
		fill.omni_range = 11.0
		fill.position = Vector3(side * 4.0, 5.5, side * 3.0)
		root.add_child(fill)


static func _pool(root: Node3D, center: Vector2) -> void:
	var at: Vector3 = Vector3(center.x, POOL_HEIGHT_M, center.y)
	var pool: SpotLight3D = _spot(
		root, "LuzPoca_%d_%d" % [int(center.x), int(center.y)], at, Vector3(center.x, 0.0, center.y)
	)
	pool.light_color = WARM_WHITE
	pool.light_energy = POOL_ENERGY
	pool.spot_range = POOL_HEIGHT_M * 1.6
	pool.spot_angle = POOL_ANGLE_DEG
	pool.spot_angle_attenuation = 0.85
	pool.spot_attenuation = 0.4


static func _washer(root: Node3D, index: int) -> void:
	var cool: bool = WASHERS[index][2]
	var washer: SpotLight3D = _spot(
		root, "LuzParede%d" % index, WASHERS[index][0], WASHERS[index][1]
	)
	washer.light_color = WASH_COOL if cool else WASH_WARM
	washer.light_energy = WASH_ENERGY
	washer.spot_range = 13.0
	washer.spot_angle = 50.0
	washer.spot_angle_attenuation = 0.6
	washer.spot_attenuation = 0.6


static func _crowd_spot(root: Node3D, index: int) -> void:
	var spot: SpotLight3D = _spot(
		root, "LuzPublico%d" % index, CROWD_SPOTS[index][0], CROWD_SPOTS[index][1]
	)
	spot.light_color = WARM_WHITE
	spot.light_energy = 1.6
	spot.spot_range = 16.0
	spot.spot_angle = 55.0
	spot.spot_angle_attenuation = 0.7
	spot.spot_attenuation = 0.5
