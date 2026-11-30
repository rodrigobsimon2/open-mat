class_name AdccWorldsLighting
extends RefCounted
## Spec §4: dark stadium, crimson wash on the bowl, cold white spots cut on the three
## mats. In finals the side mats drop to 25 % so the centre mat carries the picture.
## Example: AdccWorldsLighting.build(geometry, 2)

const PITCH: float = 12.5
const SPOT_HEIGHT_M: float = 13.0
const SPOT_ENERGY: float = 14.0
const SIDE_MAT_SHARE: float = 0.25
const WASH_COLOR: Color = Color("#dc143c")
const WASH_ENERGY: float = 3.2
## The visible shaft is the hot core of the spot (half angle 34°), not its full spill.
const BEAM_SPREAD: float = 0.5
const BEAM_STRENGTH: float = 0.05
const BEAM_SHADER: String = "res://arena/light_beam.gdshader"
const HOUSING: Color = Color("#16151a")


static func build(root: Node3D, active: int) -> void:
	var rig: Node3D = AdccArenaVenue.section(root, "LightingRig")
	rig.add_child(_environment())
	var spots: Node3D = AdccArenaVenue.section(rig, "MatSpots_White")
	var beams: Node3D = AdccArenaVenue.section(rig, "VolumetricBeams_Meshes")
	for number: int in range(1, 4):
		var share: float = mat_share(number, active)
		for side: int in [-1, 1]:
			var lamp: SpotLight3D = _spot(spots, number, side, share)
			lamp.shadow_enabled = number == active and side == -1
			_beam(beams, lamp, share)
	_bowl_wash(AdccArenaVenue.section(rig, "BowlWash_Red"))


## Finals light only the centre mat at full power (spec §6).
static func mat_share(number: int, active: int) -> float:
	return SIDE_MAT_SHARE if active == 2 and number != 2 else 1.0


static func _environment() -> WorldEnvironment:
	var world: WorldEnvironment = WorldEnvironment.new()
	world.name = "WorldEnvironment"
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = Color("#0b070a")
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color("#b9949c")
	environment.ambient_light_energy = 0.15
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.glow_enabled = true
	environment.glow_intensity = 0.45
	environment.glow_bloom = 0.15
	world.environment = environment
	return world


static func _spot(root: Node3D, number: int, side: int, share: float) -> SpotLight3D:
	var z: float = (number - 2) * PITCH
	var lamp: SpotLight3D = SpotLight3D.new()
	lamp.name = "Mat%dSpot%d" % [number, side]
	root.add_child(lamp)
	lamp.position = Vector3(side * 5.8, SPOT_HEIGHT_M, z + side * 2.4)
	lamp.look_at(root.to_global(Vector3(0, 0, z)))
	lamp.spot_range = 22
	lamp.spot_angle = 34
	lamp.spot_attenuation = 0.9
	lamp.light_color = Color("#f1f5ff")
	lamp.light_energy = SPOT_ENERGY * share
	var shell: MeshInstance3D = IbjjfPavilion.box(
		root,
		"LampHousing",
		lamp.position,
		Vector3(0.72, 0.62, 0.82),
		IbjjfPavilion.material(HOUSING)
	)
	shell.basis = lamp.basis
	var lens: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.4)
	lens.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	lens.albedo_color = Color.WHITE.darkened(0.55 * (1.0 - share))
	IbjjfPavilion.box(shell, "Lens", Vector3(0, 0, -0.43), Vector3(0.59, 0.5, 0.035), lens)
	return lamp


## A hollow cone from the lens to the mat, drawn additively (no fog on Mobile).
static func _beam(root: Node3D, lamp: SpotLight3D, share: float) -> void:
	var aim: Vector3 = -lamp.global_basis.z
	var length: float = (SPOT_HEIGHT_M + 0.05) / maxf(0.2, -aim.y)
	var cone: CylinderMesh = CylinderMesh.new()
	cone.top_radius = 0.28
	cone.bottom_radius = length * tan(deg_to_rad(lamp.spot_angle)) * BEAM_SPREAD
	cone.height = length
	cone.radial_segments = 28
	cone.cap_top = false
	cone.cap_bottom = false
	var haze: ShaderMaterial = ShaderMaterial.new()
	haze.shader = load(BEAM_SHADER)
	haze.set_shader_parameter("strength", BEAM_STRENGTH * share)
	cone.material = haze
	var beam: MeshInstance3D = MeshInstance3D.new()
	beam.name = lamp.name + "Beam"
	beam.mesh = cone
	beam.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	root.add_child(beam)
	# The cylinder's axis is local Y with its top at +Y: point -Y along the beam.
	var down: Vector3 = aim.normalized()
	var axis: Basis = Basis(Quaternion(Vector3.DOWN, down))
	beam.global_transform = Transform3D(axis, lamp.global_position + down * length * 0.5)


static func _bowl_wash(root: Node3D) -> void:
	for side: int in [-1, 1]:
		for z: int in [-36, -12, 12, 36]:
			var wash: OmniLight3D = OmniLight3D.new()
			wash.name = "Wash%d_%d" % [side, z]
			wash.position = Vector3(side * 34, 9, z)
			wash.omni_range = 30
			wash.omni_attenuation = 0.9
			wash.light_color = WASH_COLOR
			wash.light_energy = WASH_ENERGY
			wash.shadow_enabled = false
			root.add_child(wash)
