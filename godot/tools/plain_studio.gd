class_name PlainStudio
extends RefCounted
## The arena's fighters on a flat blue mat with one light and no venue (operator
## 11/12/2026: pictures of single holds took ~50 s each with the venue's shadows,
## SSAO, MSAA and crowd in software Vulkan; this takes ~2 s). The ragdolls, the
## separation pass and the clips are the arena's own; only the drawing is plain.
## Example: PlainStudio.install(root, arena)  # in a tool run with a software renderer


static func install(window: Window, arena: GrapplingArena) -> void:
	for child: Node in arena.get_children():
		if child is CanvasLayer:
			(child as CanvasLayer).visible = false
		elif child is Node3D and child.get_class() == "Node3D" and child.get_child_count() > 8 and child.name != &"ContactShade":
			(child as Node3D).visible = false  # the venue: the only plain Node3D with a crowd of children
	window.msaa_3d = Viewport.MSAA_DISABLED
	var world: WorldEnvironment = WorldEnvironment.new()
	world.environment = Environment.new()
	world.environment.background_mode = Environment.BG_COLOR
	world.environment.background_color = Color(0.55, 0.57, 0.62)
	world.environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	world.environment.ambient_light_color = Color.WHITE
	world.environment.ambient_light_energy = 0.55
	window.add_child(world)
	var sun: DirectionalLight3D = DirectionalLight3D.new()
	sun.rotation_degrees = Vector3(-50.0, 30.0, 0.0)
	window.add_child(sun)
	window.add_child(_mat())


static func _mat() -> MeshInstance3D:
	var mat: MeshInstance3D = MeshInstance3D.new()
	var plane: PlaneMesh = PlaneMesh.new()
	plane.size = Vector2(20.0, 20.0)
	mat.mesh = plane
	var paint: StandardMaterial3D = StandardMaterial3D.new()
	paint.albedo_color = Color(0.1, 0.25, 0.7)
	mat.material_override = paint
	return mat
