class_name TripoVenueModel
extends RefCounted
## Fit imported static meshes to the footprint of the arena furniture they replace.

const ROOT: String = "res://assets/venues/tripo/"


static func podium_id(rules: BoutRules) -> String:
	match rules.venue:
		BoutRules.VENUE_ADCC_WORLDS:
			return "adcc-world"
		BoutRules.VENUE_ADCC_MAT:
			return "adcc-open" if rules.id.begins_with(BoutRules.ADCC_OPEN) else "adcc-trials"
		BoutRules.VENUE_IBJJF_MAT:
			return "ibjjf-open" if rules.id == "ibjjf_open" else "ibjjf-world"
		BoutRules.VENUE_UFC_OPENS:
			return "ufc-bjj-open"
	return ""


static func place(
	parent: Node3D, asset: String, at: Transform3D, size: Vector3, heading: float = 0.0
) -> Node3D:
	var scene: PackedScene = load(ROOT + asset + ".glb") as PackedScene
	var model: Node3D = scene.instantiate() as Node3D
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
		var local: Transform3D = _relative_transform(mesh, holder)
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
		var local: Transform3D = _relative_transform(mesh, sample)
		var placements: Array[Transform3D] = []
		for spot: Transform3D in spots:
			placements.append(spot * local)
		IbjjfPavilion.multi(parent, label, mesh.mesh, placements)
	sample.free()


static func _relative_transform(node: Node3D, holder: Node3D) -> Transform3D:
	var local: Transform3D = node.transform
	var ancestor: Node3D = node.get_parent() as Node3D
	while ancestor != holder:
		local = ancestor.transform * local
		ancestor = ancestor.get_parent() as Node3D
	return local
