class_name UfcOpensLighting
extends RefCounted
## Neutral house lighting keeps the stands and floor visible throughout the Open.
## - the octagon in play (OCTAGON 2 as built; EventVenue.play_on moves these over the
##   one the bout is called to): one shadow-casting key from above, a cool rim from
##   the far side and two shadowless fills;
## - every other octagon gets its own pool, so the floor reads as six lit
##   competition areas;
## - two faint cool washes on the long stands keep the crowd readable;
## - the fixtures themselves show as lit boxes on a truss grid over the mats.
## Only the key casts shadows (fighters and referee, ShadowBudget).
## Example: UfcOpensLighting.build(venue_root)

const BACKGROUND: Color = Color("#949ca6")
const AMBIENT_COLOR: Color = Color("#fff8ef")
const AMBIENT_ENERGY: float = 1.0
const RIG_HEIGHT_M: float = 11.0
const KEY_ENERGY: float = 2.6
const KEY_ANGLE_DEG: float = 40.0
const POOL_ENERGY: float = 2.0
const POOL_ANGLE_DEG: float = 36.0
const RIM_ENERGY: float = 2.0
const FILL_ENERGY: float = 1.1
const STAND_WASH_ENERGY: float = 1.8
const RIG_WHITE: Color = Color("#f4f6ff")  # ~6000 K arena LEDs
const RIM_COLOR: Color = Color("#cfe0ff")
const STAND_WASH_COLOR: Color = Color("#f5f6ff")


## Key offset from the vertical, as the bowl (build_bowl_arena.gd, ~25°).
const KEY_OFFSET_M: Vector3 = Vector3(3.2, 0.0, 2.6)

static func build(root: Node3D) -> void:
	var rig: Node3D = Node3D.new()
	rig.name = "Lighting"
	root.add_child(rig)
	_environment(rig)
	_key(rig)
	_rim_and_fills(rig)
	for center: Vector2 in pool_centers():
		_pool(rig, center)
	_stand_washes(rig)
	_fixtures(rig)


static func pool_centers() -> Array[Vector2]:
	## Every octagon but the one in play (it has the key).
	var out: Array[Vector2] = []
	for center: Vector2 in UfcOpensVenue.centers():
		if not center.is_zero_approx():
			out.append(center)
	return out


static func _environment(rig: Node3D) -> void:
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = BACKGROUND
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = AMBIENT_COLOR
	environment.ambient_light_energy = AMBIENT_ENERGY
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_white = 5.0
	environment.glow_enabled = true
	environment.glow_intensity = 0.5
	environment.glow_bloom = 0.04
	environment.glow_hdr_threshold = 1.1
	environment.adjustment_enabled = true
	environment.adjustment_contrast = 1.06
	var world: WorldEnvironment = WorldEnvironment.new()
	world.name = "Environment"
	world.environment = environment
	rig.add_child(world)


static func _spot(rig: Node3D, node_name: String, at: Vector3, aim: Vector3) -> SpotLight3D:
	## Shadowless spot at `at` pointed at `aim`; callers set colour and cone.
	var spot: SpotLight3D = SpotLight3D.new()
	spot.name = node_name
	spot.shadow_enabled = false
	var up: Vector3 = Vector3.FORWARD if absf((aim - at).normalized().y) > 0.98 else Vector3.UP
	spot.transform = Transform3D(Basis.looking_at(aim - at, up), at)
	rig.add_child(spot)
	return spot


static func _key(rig: Node3D) -> void:
	## The bowl's key: off the vertical so the shadows fall beside the fighters
	## (analysis/graphics_gap item 8); FullQualityLook gives it a real size.
	var key: SpotLight3D = _spot(rig, "Key", KEY_OFFSET_M + Vector3(0.0, RIG_HEIGHT_M, 0.0), Vector3.ZERO)
	key.light_color = RIG_WHITE
	key.light_energy = KEY_ENERGY
	key.spot_range = RIG_HEIGHT_M * 2.0
	key.spot_angle = KEY_ANGLE_DEG
	key.spot_angle_attenuation = 0.7
	key.spot_attenuation = 0.5
	key.shadow_enabled = true
	key.shadow_blur = 2.0
	key.light_size = 0.0
	key.shadow_bias = 0.04


static func _rim_and_fills(rig: Node3D) -> void:
	var rim: SpotLight3D = _spot(rig, "Rim", Vector3(0.0, 8.0, -8.0), Vector3(0.0, 0.9, 0.0))
	rim.light_color = RIM_COLOR
	rim.light_energy = RIM_ENERGY
	rim.spot_range = 17.0
	rim.spot_angle = 30.0
	rim.spot_angle_attenuation = 0.8
	for side: float in [-1.0, 1.0]:
		var fill: OmniLight3D = OmniLight3D.new()
		fill.name = "Fill%d" % int(side)
		fill.light_color = Color("#e6ecff")
		fill.light_energy = FILL_ENERGY
		fill.omni_range = 11.0
		fill.position = Vector3(side * 4.0, 5.5, side * 3.0)
		rig.add_child(fill)


static func _pool(rig: Node3D, center: Vector2) -> void:
	var pool: SpotLight3D = _spot(
		rig,
		"Pool%d" % UfcOpensVenue.number_of(center),
		Vector3(center.x, RIG_HEIGHT_M, center.y),
		Vector3(center.x, 0.0, center.y)
	)
	pool.light_color = RIG_WHITE
	pool.light_energy = POOL_ENERGY
	pool.spot_range = RIG_HEIGHT_M * 1.5
	pool.spot_angle = POOL_ANGLE_DEG
	pool.spot_angle_attenuation = 0.8
	pool.spot_attenuation = 0.4


static func _stand_washes(rig: Node3D) -> void:
	## Just enough on the two long banks to tell people from seats.
	for side: float in [-1.0, 1.0]:
		var z: float = 20.0 if side > 0.0 else -32.0
		var wash: SpotLight3D = _spot(
			rig, "StandWash%d" % int(side), Vector3(0.0, 14.0, z - side * 9.0), Vector3(0.0, 2.5, z + side * 2.0)
		)
		wash.light_color = STAND_WASH_COLOR
		wash.light_energy = STAND_WASH_ENERGY
		wash.spot_range = 34.0
		wash.spot_angle = 62.0
		wash.spot_angle_attenuation = 0.5
		wash.spot_attenuation = 0.3


static func fixture_spots() -> Array[Transform3D]:
	## Four lamp heads over each octagon, on the truss grid.
	var out: Array[Transform3D] = []
	for center: Vector2 in UfcOpensVenue.centers():
		for corner: Vector2 in [Vector2(-1, -1), Vector2(1, -1), Vector2(-1, 1), Vector2(1, 1)]:
			out.append(
				Transform3D(Basis(), Vector3(center.x + corner.x * 2.2, RIG_HEIGHT_M + 0.4, center.y + corner.y * 2.2))
			)
	return out


static func _fixtures(rig: Node3D) -> void:
	var lamp: StandardMaterial3D = IbjjfPavilion.material(RIG_WHITE, 1.0)
	lamp.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	lamp.albedo_color = RIG_WHITE * 1.8
	IbjjfPavilion.multi(
		rig, "LampHeads", IbjjfPavilion.box_mesh(Vector3(0.7, 0.12, 0.7), lamp), fixture_spots()
	)
	# Tripo high-bays over the lit plates, on Tripo box trusses (13/12/2026).
	var bodies: Array[Transform3D] = []
	for spot: Transform3D in fixture_spots():
		bodies.append(spot.translated(Vector3.UP * 0.06))
	VenueProps.scatter(rig, "highbay-light", "LampBodies", bodies, Vector3(0.4, 0.3, 1.0))
	for row: float in UfcOpensVenue.ROWS:
		for offset: float in [-2.2, 2.2]:
			var z: float = row + offset
			var y: float = RIG_HEIGHT_M + 0.7
			VenueProps.truss(rig, "Trusses", Vector3(-20.0, y, z), Vector3(20.0, y, z))
