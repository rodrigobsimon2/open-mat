extends SceneTree
## Writes FaceMesh for the processor (processor/mesh.py reads it). Set the
## server's MESH_VERSION to the version printed.
## Usage: godot --headless --path godot -s tools/export_face_mesh.gd -- <out dir>


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.is_empty():
		push_error("usage: export_face_mesh.gd -- <out dir>, got %s" % [args])
		quit(1)
		return
	var out: String = args[0]
	DirAccess.make_dir_recursive_absolute(out)
	var mesh: Dictionary = FaceMesh.data()
	var blobs: Dictionary = (mesh["blobs"] as Dictionary).merged(FaceMesh.eyes())
	for file: String in blobs:
		FileAccess.open(out.path_join(file), FileAccess.WRITE).store_buffer(blobs[file])
	# The eyes of the preview, in the colour a scan gets in the game.
	HumanMaterials.texture("eye_" + HumanAppearance.new().eyes).get_image().save_png(out.path_join("eyes.png"))
	var meta: Dictionary = {"mesh_version": mesh["version"], "vertices": mesh["vertices"], "morphs": Array(mesh["morphs"]),
		"surface": mesh["surface"]}
	FileAccess.open(out.path_join("mesh.json"), FileAccess.WRITE).store_string(JSON.stringify(meta, "  "))
	print("%s: %s, %d vertices, %d slider morphs" % [out, mesh["version"], mesh["vertices"], mesh["morphs"].size()])
	quit()
