class_name AdccHallLighting
extends RefCounted
## Neutral gym lighting. Ambient fill and fifteen short-range ceiling pools
## keep the Mobile renderer within its per-mesh light budget.


static func build(root: Node3D) -> void:
	var group: Node3D = AdccArenaVenue.section(root, "LightingRig")
	_ambient(group)
	var daylight: DirectionalLight3D = DirectionalLight3D.new()
	daylight.name = "ClerestoryDaylight"
	daylight.rotation_degrees = Vector3(-22, 90, 0)
	daylight.light_color = Color("#deebfc")
	daylight.light_energy = 0.28
	group.add_child(daylight)
	_key(group)
	var shells: Array[Transform3D] = []
	var strips: Array[Transform3D] = []
	var rods: Array[Transform3D] = []
	var panel: StandardMaterial3D = IbjjfPavilion.material(Color("#eef4ff"))
	panel.emission_enabled = true
	panel.emission = Color("#eaf4ff")
	panel.emission_energy_multiplier = 1.3
	for x: float in [-13.0, 0.0, 13.0]:
		for z: float in [-28.0, -14.0, 0.0, 14.0, 28.0]:
			var at: Transform3D = Transform3D(Basis.IDENTITY, Vector3(x, 15.8, z))
			shells.append(at)
			for lane: float in [-0.34, 0.0, 0.34]:
				for module: float in [-0.95, 0.95]:
					strips.append(at.translated_local(Vector3(module, -0.12, lane)))
			for hanger: float in [-1.58, 1.58]:
				rods.append(at.translated_local(Vector3(hanger, 0.94, 0)))
			_pool(group, at.origin)
	var metal: Material = IbjjfPavilion.material(Color("#3c434e"), 0.42)
	# Tripo linear high-bays (inputs/arena_models/highbay-light.fbx) over the lit strips.
	var bays: Array[Transform3D] = []
	for shell: Transform3D in shells:
		bays.append(shell.translated(Vector3.DOWN * 0.115))
	VenueProps.scatter(group, "highbay-light", "LuminaireHousings", bays, Vector3(1.65, 1.0, 1.3))
	IbjjfPavilion.multi(
		group, "LEDDiffusers", IbjjfPavilion.box_mesh(Vector3(1.78, 0.045, 0.22), panel), strips
	)
	IbjjfPavilion.multi(
		group, "FixtureHangers", IbjjfPavilion.box_mesh(Vector3(0.048, 1.85, 0.048), metal), rods
	)


static func _ambient(root: Node3D) -> void:
	var world: WorldEnvironment = WorldEnvironment.new()
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = Color("#414853")
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color("#d8e2f0")
	environment.ambient_light_energy = 0.38
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_white = 4.0
	world.environment = environment
	root.add_child(world)


static func _key(root: Node3D) -> void:
	var key: DirectionalLight3D = DirectionalLight3D.new()
	key.name = "SoftOverheadKey"
	key.rotation_degrees = Vector3(-48, -32, 0)
	key.light_energy = 1.16
	key.light_color = Color("#fff7ef")
	key.shadow_enabled = true
	key.directional_shadow_mode = DirectionalLight3D.SHADOW_PARALLEL_2_SPLITS
	key.directional_shadow_max_distance = 28.0
	key.shadow_blur = 1.2
	root.add_child(key)
	var rim: SpotLight3D = SpotLight3D.new()
	rim.name = "Mat03CrossLight"
	var center: Vector2 = AdccArenaVenue.ACTIVE_CENTER
	rim.position = Vector3(center.x + 6, 8.2, center.y - 5)
	root.add_child(rim)
	rim.look_at_from_position(rim.global_position, root.to_global(Vector3(center.x, 0, center.y)))
	rim.spot_range = 18.0
	rim.spot_angle = 32.0
	rim.light_color = Color("#e3edff")
	rim.light_energy = 2.4


static func _pool(root: Node3D, at: Vector3) -> void:
	var spot: SpotLight3D = SpotLight3D.new()
	spot.position = at - Vector3.UP * 0.16
	spot.rotation_degrees.x = -90.0
	spot.spot_angle = 40.0
	spot.spot_range = 23.0
	spot.spot_attenuation = 0.85
	spot.light_color = Color("#fff5ea")
	spot.light_energy = 0.72
	root.add_child(spot)
