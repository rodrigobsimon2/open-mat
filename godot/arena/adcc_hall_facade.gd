class_name AdccHallFacade
extends RefCounted
## Clerestory bays above the top terraces, with backlit glazing and metal mullions.


static func build(root: Node3D) -> void:
	var frames: Array[Transform3D] = []
	var panes: Array[Transform3D] = []
	for side: float in [-1.0, 1.0]:
		for bay: int in range(-4, 5):
			var side_wall: Transform3D = Transform3D(
				Basis(Vector3.UP, -side * PI * 0.5), Vector3(side * 42.22, 13.35, bay * 8.15)
			)
			_window(side_wall, frames, panes)
			var end_wall: Transform3D = Transform3D(
				Basis(Vector3.UP, PI if side > 0 else 0.0), Vector3(bay * 8.6, 10.8, side * 38.7)
			)
			_window(end_wall, frames, panes)
	var frame: StandardMaterial3D = IbjjfPavilion.material(Color("#414a54"), 0.38)
	frame.metallic = 0.65
	IbjjfPavilion.multi(root, "WindowFrames", IbjjfPavilion.box_mesh(Vector3.ONE, frame), frames)
	IbjjfPavilion.multi(
		root, "ClerestoryGlazing", IbjjfPavilion.box_mesh(Vector3(7.4, 2.7, 0.08), _glass()), panes
	)


static func _window(
	bay: Transform3D, frames: Array[Transform3D], panes: Array[Transform3D]
) -> void:
	panes.append(bay)
	for x: float in [-3.7, -1.85, 0.0, 1.85, 3.7]:
		frames.append(
			bay * Transform3D(Basis.from_scale(Vector3(0.10, 2.9, 0.16)), Vector3(x, 0, 0.09))
		)
	for y: float in [-1.38, 0.54, 1.38]:
		frames.append(
			bay * Transform3D(Basis.from_scale(Vector3(7.55, 0.12, 0.24)), Vector3(0, y, 0.09))
		)


static func _glass() -> StandardMaterial3D:
	var gradient: Gradient = Gradient.new()
	gradient.colors = PackedColorArray([Color("#85adc7"), Color("#dcdfd0")])
	var sky: GradientTexture2D = GradientTexture2D.new()
	sky.gradient = gradient
	sky.fill_to = Vector2(0, 1)
	var glass: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.26)
	glass.albedo_texture = sky
	glass.emission_enabled = true
	glass.emission_texture = sky
	glass.emission_energy_multiplier = 0.46
	return glass
