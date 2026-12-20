extends SceneTree
## Writes the title belt as a flat strap skinned to the original belt's bones
## (BeltStrapMesh), from the Tripo loop in assets/venues/tripo/belts.
## Run: godot --headless --path godot -s tools/build_belt_strap.gd


func _init() -> void:
	var loop: Node = TripoVenueModel.scene_of(BeltStrap.SOURCE).instantiate()
	var source: MeshInstance3D = loop.find_children("*", "MeshInstance3D", true, false)[0]
	var mesh: ArrayMesh = BeltStrapMesh.unrolled(source.mesh.surface_get_arrays(0))
	var failed: Error = ResourceSaver.save(mesh, BeltStrap.MESH_PATH, ResourceSaver.FLAG_COMPRESS)
	print("belt strap: %d vertices, %s" % [mesh.surface_get_array_len(0), "saved" if failed == OK else "error %d" % failed])
	loop.free()
	quit(0 if failed == OK else 1)
