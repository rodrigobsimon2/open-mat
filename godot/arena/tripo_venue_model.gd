class_name TripoVenueModel
extends RefCounted
## Fit imported static meshes to the footprint of the arena furniture they replace.

const ROOT: String = "res://assets/venues/tripo/"


## Scenes already read, by asset: without it every copy of a prop read its GLB again
## (an arena places hundreds; operator 14/12/2026: the suites "demoram muito").
static var _scenes: Dictionary[String, PackedScene] = {}


static func scene_of(asset: String) -> PackedScene:
	## Example: scene_of("props/box-truss").instantiate()
	if not _scenes.has(asset):
		_scenes[asset] = load(ROOT + asset + ".glb") as PackedScene
	return _scenes[asset]


static func place(
	parent: Node3D, asset: String, at: Transform3D, size: Vector3, heading: float = 0.0
) -> Node3D:
	var model: Node3D = scene_of(asset).instantiate() as Node3D
	var holder: Node3D = Node3D.new()
	holder.name = asset.get_file().replace("-", "_")
	parent.add_child(holder, true)
	holder.transform = at
	holder.add_child(model)
	model.rotation.y = heading
	var bounds: AABB = AABB()
	var first: bool = true
	for item: Node in model.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		var local: Transform3D = relative_transform(mesh, holder)
		var box: AABB = local * mesh.get_aabb()
		bounds = box if first else bounds.merge(box)
		first = false
	var fit: Vector3 = size / bounds.size
	var bottom: Vector3 = bounds.get_center()
	bottom.y = bounds.position.y
	model.basis = Basis.from_scale(fit) * model.basis
	model.position = -bottom * fit
	return holder


static func batch(
	parent: Node3D, asset: String, label: String, spots: Array[Transform3D], size: Vector3, heading: float
) -> void:
	# Fit a single copy and instance its mesh across the perimeter.
	var sample: Node3D = place(parent, asset, Transform3D.IDENTITY, size, heading)
	var meshes: Array[Node] = sample.find_children("*", "MeshInstance3D", true, false)
	for item: Node in meshes:
		var mesh: MeshInstance3D = item as MeshInstance3D
		var local: Transform3D = relative_transform(mesh, sample)
		var placements: Array[Transform3D] = []
		for spot: Transform3D in spots:
			placements.append(spot * local)
		IbjjfPavilion.multi(parent, label, mesh.mesh, placements)
	sample.free()


## Transform of node in the frame of holder, an ancestor (works outside the tree).
static func relative_transform(node: Node3D, holder: Node3D) -> Transform3D:
	var local: Transform3D = node.transform
	var ancestor: Node3D = node.get_parent() as Node3D
	while ancestor != holder:
		local = ancestor.transform * local
		ancestor = ancestor.get_parent() as Node3D
	return local
