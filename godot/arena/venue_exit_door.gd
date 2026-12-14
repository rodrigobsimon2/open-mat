class_name VenueExitDoor
extends RefCounted
## A way out of a walkable arena: the Tripo wall with its double door built in
## (operator 14/12/2026: "gere no tripo as portas nas paredes e não blocos"),
## painted like the wall or stand it stands against, under an EXIT sign.
## Sources: inputs/arena_models/exit-wall.fbx, tools/blender/exit_wall_glb.py.
## Example: VenueExitDoor.build(venue, Vector3(30, 0, 7), -PI / 2, IbjjfPavilion.WALL_LOW)

const NODE: String = "ExitDoor"
## Mean linear albedo of the generated concrete: the tint divides it out.
const TEXTURE_LINEAR: float = 0.2
## The sign over the lamp of the model, just off the wall face.
const SIGN_AT: Vector3 = Vector3(0.0, 2.8, 0.14)
const SIGN_HEIGHT_M: float = 0.32


static func build(parent: Node3D, at: Vector3, yaw: float, wall: Color) -> Node3D:
	## `at` is the floor under the wall's middle; the door faces +Z turned by `yaw`.
	var door: Node3D = Node3D.new()
	door.name = NODE
	door.transform = VenueProps.spot(at, yaw)
	parent.add_child(door, true)
	_paint(VenueProps.put(door, "exit-wall", Vector3.ZERO), tint_for(wall))
	AdccHallProps.venue_label(door, "EXIT", SIGN_AT, SIGN_HEIGHT_M, Color(0.5, 1.6, 0.7))
	return door


static func tint_for(wall: Color) -> Color:
	## The albedo that turns the grey concrete into `wall`.
	var linear: Color = wall.srgb_to_linear() * (1.0 / TEXTURE_LINEAR)
	return Color(minf(linear.r, 1.0), minf(linear.g, 1.0), minf(linear.b, 1.0)).linear_to_srgb()


static func _paint(model: Node3D, tint: Color) -> void:
	for item: Node in model.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		for surface: int in mesh.mesh.get_surface_count():
			var paint: StandardMaterial3D = mesh.mesh.surface_get_material(surface).duplicate()
			paint.albedo_color *= tint
			mesh.set_surface_override_material(surface, paint)
