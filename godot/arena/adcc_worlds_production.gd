class_name AdccWorldsProduction
extends RefCounted
## Stage, technical positions and the broadcast lighting package of the Worlds.

const BLACK: Color = Color("#16151a")
const LED: String = "res://assets/venues/adcc/worlds_led.svg"
## White silhouette of the ADCC mark: the red art disappears on the red LED walls.
const WHITE_MARK: String = "res://assets/venues/adcc/adcc_white.png"


static func build(root: Node3D, active: int) -> void:
	var stage: Node3D = AdccArenaVenue.section(root, "MainLED_Stage")
	var dark: Material = IbjjfPavilion.material(BLACK, 0.66)
	var red: StandardMaterial3D = _glow(Color("#cc2238"), 1.5)
	var screen: StandardMaterial3D = led_wall()
	_stage(stage, dark, screen)
	_walkout(stage, dark, red)
	_rig(root, dark, screen)
	_broadcast(root, dark, red)
	_camera_riser(root, dark)
	AdccWorldsLighting.build(root, active)


## LED panels are light sources: unshaded, so the red wash and the spots never grey them.
static func led_wall() -> StandardMaterial3D:
	var screen: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.25)
	screen.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	screen.albedo_texture = load(LED)
	return screen


static func _screen_mark(
	parent: Node3D, label: String, asset: String, at: Vector3, span: Vector2
) -> MeshInstance3D:
	var plate: MeshInstance3D = AdccArenaVenue.mark(parent, label, asset, at, span)
	var surface: StandardMaterial3D = (plate.mesh as QuadMesh).material as StandardMaterial3D
	surface.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	return plate


static func _glow(color: Color, energy: float) -> StandardMaterial3D:
	var surface: StandardMaterial3D = IbjjfPavilion.material(color, 0.42)
	surface.emission_enabled = true
	surface.emission = color
	surface.emission_energy_multiplier = energy
	return surface


static func _stage(root: Node3D, black: Material, screen: Material) -> void:
	IbjjfPavilion.box(root, "LEDHousing", Vector3(0, 6.3, -34.2), Vector3(24.4, 8.9, 0.8), black)
	IbjjfPavilion.box(root, "VideoWall", Vector3(0, 6.25, -33.74), Vector3(24, 8.5, 0.10), screen)
	_screen_mark(root, "StageCrest", WHITE_MARK, Vector3(0, 7.5, -33.66), Vector2(7.4, 3.5))
	AdccHallProps.venue_label(
		root, "WORLD CHAMPIONSHIP", Vector3(0, 4.15, -33.65), 1.0, Color.WHITE
	)
	for side: float in [-1.0, 1.0]:
		IbjjfPavilion.box(
			root, "StageWing", Vector3(side * 6.8, 0.77, -34.3), Vector3(10, 2.54, 3.6), black
		)
		_screen_mark(
			root,
			"StageFuji",
			AdccArenaVenue.FUJI_MARK,
			Vector3(side * 9.0, 6.2, -33.66),
			Vector2(2.5, 1.5)
		)


static func _walkout(root: Node3D, black: Material, red: Material) -> void:
	var ramp: Node3D = AdccArenaVenue.section(root, "Walkout_Ramp")
	ramp.position = Vector3(0, 0.10, -27.5)
	ramp.rotation.x = atan2(0.46, 11)
	IbjjfPavilion.box(
		ramp,
		"Runway",
		Vector3.ZERO,
		Vector3(3.2, 0.16, 11.04),
		IbjjfPavilion.material(Color("#a51f33"), 0.5)
	)
	for side: float in [-1.0, 1.0]:
		IbjjfPavilion.box(
			ramp, "EdgeLight", Vector3(side * 1.53, 0.095, 0), Vector3(0.065, 0.04, 11), red
		)
		for z: int in range(-5, 6, 2):
			IbjjfPavilion.box(
				ramp, "Footlight", Vector3(side * 1.82, 0, z), Vector3(0.25, 0.25, 0.32), black
			)


static func _rig(root: Node3D, black: Material, screen: Material) -> void:
	var rig: Node3D = AdccArenaVenue.section(root, "Jumbotron_Ceiling")
	rig.position.y = 15.5
	for side: int in range(8):
		var frame: Node3D = AdccArenaVenue.section(rig, "Face%d" % side)
		frame.rotation.y = side * PI / 4
		IbjjfPavilion.box(frame, "Cabinet", Vector3(0, 0, 3.7), Vector3(3.18, 5.5, 0.34), black)
		IbjjfPavilion.box(frame, "LED", Vector3(0, 0, 3.89), Vector3(3.0, 4.85, 0.045), screen)
		_screen_mark(frame, "Mark", WHITE_MARK, Vector3(0, 0.4, 3.94), Vector2(2.85, 1.65))
		AdccHallProps.venue_label(frame, "MAT 02", Vector3(0, -1.15, 3.94), 0.48, Color.WHITE)
		IbjjfPavilion.box(
			frame, "Suspension", Vector3(0, 6.3, 3.4), Vector3(0.06, 8.4, 0.06), black
		)
	for z: int in range(-54, 55, 9):
		IbjjfPavilion.box(root, "Catwalk", Vector3(0, 25, z), Vector3(95, 0.4, 0.62), black)
	IbjjfPavilion.box(root, "Roof", Vector3(0, 27, 0), Vector3(106, 0.35, 140), black)


static func _broadcast(root: Node3D, black: Material, red: Material) -> void:
	for side: int in [-1, 1]:
		for bay: int in range(-2, 3):
			var ribbon: Node3D = AdccArenaVenue.section(root, "Ribbon")
			ribbon.position = Vector3(side * 16, 0, bay * 8.3)
			ribbon.rotation.y = -side * PI / 2
			IbjjfPavilion.box(ribbon, "Fascia", Vector3.ZERO, Vector3(8.16, 1, 0.2), black)
			IbjjfPavilion.box(
				ribbon, "LEDTrim", Vector3(0, 0.40, 0.12), Vector3(8.16, 0.085, 0.04), red
			)
			AdccHallProps.venue_label(
				ribbon, "ADCC  •  WORLD CHAMPIONSHIP", Vector3(0, -0.02, 0.12), 0.35, Color.WHITE
			)
		for mat: int in range(3):
			_desk(root, side, mat, black)


static func _desk(root: Node3D, side: int, mat: int, black: Material) -> void:
	var desk: Node3D = AdccArenaVenue.section(root, "BroadcastPosition")
	desk.position = Vector3(side * 12, -0.50, (mat - 1) * 12.5)
	desk.rotation.y = -side * PI / 2
	preload("res://arena/ringside_details.gd").scoring_kit(desk, Transform3D(Basis.IDENTITY, Vector3.UP * 0.84), 0.84)
	IbjjfPavilion.box(desk, "Desk", Vector3(0, 0.42, 0), Vector3(2.35, 0.84, 0.88), black)
	for x: float in [-0.62, 0.62]:
		IbjjfPavilion.box(desk, "Monitor", Vector3(x, 1.12, 0.03), Vector3(0.64, 0.43, 0.11), black)
		var seat: MeshInstance3D = IbjjfPavilion.box(
			desk, "AssentoFixoOficial", Vector3(x, 0.42, -0.86), Vector3(0.5, 0.09, 0.47), black
		)
		seat.name = "AssentoFixoOficial%d" % int(x > 0)
		seat.set_meta("face", Vector2(0, desk.global_position.z))
		IbjjfPavilion.box(
			desk, "Backrest", Vector3(x, 0.67, -1.08), Vector3(0.5, 0.43, 0.07), black
		)
	var camera: Node3D = AdccArenaVenue.section(desk, "BroadcastCamera")
	camera.position = Vector3(2.3, 0, 0)
	var tripod: Material = IbjjfPavilion.material(Color("#68686b"), 0.42)
	for leg: int in range(3):
		var yaw: float = leg * TAU / 3
		var post: MeshInstance3D = IbjjfPavilion.box(
			camera,
			"Tripod",
			Vector3(sin(yaw) * 0.17, 0.69, cos(yaw) * 0.17),
			Vector3(0.045, 1.4, 0.045),
			tripod
		)
		post.rotation = Vector3(-0.23, yaw, 0)
	IbjjfPavilion.box(camera, "Body", Vector3(0, 1.48, 0), Vector3(0.28, 0.32, 0.63), black)
	IbjjfPavilion.box(camera, "LensHood", Vector3(0, 1.48, 0.38), Vector3(0.26, 0.23, 0.21), tripod)


## South end camera riser facing the stage (reference render: black box behind the deck).
static func _camera_riser(root: Node3D, black: Material) -> void:
	var riser: Node3D = AdccArenaVenue.section(root, "SouthCameraRiser")
	riser.position = Vector3(0, -0.5, 27.5)
	IbjjfPavilion.box(riser, "Platform", Vector3(0, 0.6, 0), Vector3(6, 1.2, 3.2), black)
	IbjjfPavilion.box(riser, "Rail", Vector3(0, 1.75, -1.55), Vector3(6, 0.06, 0.06), black)
	for x: float in [-1.6, 1.6]:
		var camera: Node3D = AdccArenaVenue.section(riser, "HardCamera")
		camera.position = Vector3(x, 1.2, -0.4)
		camera.rotation.y = PI
		IbjjfPavilion.box(camera, "Head", Vector3(0, 0.95, 0), Vector3(0.34, 0.36, 0.8), black)
		IbjjfPavilion.box(camera, "Pedestal", Vector3(0, 0.4, 0), Vector3(0.12, 0.8, 0.12), black)
