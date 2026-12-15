extends SceneTree
## The two ends of tools/strands in the game's own format: `head` writes the plain
## head the strands are tied to; `build` turns the styles it made into HumanStrands.
## Usage: godot --headless --path godot -s tools/build_strands.gd -- head|build <folder>

const OUT: String = "res://assets/humans/strands/"


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 2 or not args[0] in ["head", "build"]:
		push_error("usage: build_strands.gd -- head|build <folder>, got %s" % [args])
		quit(1)
		return
	if args[0] == "head":
		_write_head(args[1])
	else:
		_build(args[1])
	quit()


func _write_head(folder: String) -> void:
	DirAccess.make_dir_recursive_absolute(folder)
	var body: HumanPart = HumanAssembler.part("body")
	var arrays: Array = body.surfaces[body.slot_index("head")]
	var blobs: Dictionary = {
		"head_positions.f32": (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).to_byte_array(),
		"head_normals.f32": (arrays[Mesh.ARRAY_NORMAL] as PackedVector3Array).to_byte_array(),
		"head_uv.f32": (arrays[Mesh.ARRAY_TEX_UV] as PackedVector2Array).to_byte_array(),
		"head_triangles.i32": (arrays[Mesh.ARRAY_INDEX] as PackedInt32Array).to_byte_array(),
	}
	for file: String in blobs:
		FileAccess.open(folder.path_join(file), FileAccess.WRITE).store_buffer(blobs[file])
	print("head: %d vertices" % (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size())


func _build(folder: String) -> void:
	DirAccess.make_dir_recursive_absolute(OUT)
	var styles: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(folder.path_join("styles.json")))
	for id: String in styles:
		var style: Dictionary = styles[id]
		var bytes: PackedByteArray = FileAccess.get_file_as_bytes(folder.path_join(id + ".bin"))
		var groom: HumanStrands = HumanStrands.new()
		groom.strands = int(style["strands"])
		groom.per_strand = int(style["per_strand"])
		groom.width = float(style["width"])
		var height: int = ceili(groom.strands * groom.per_strand / float(HumanStrands.ROW))
		bytes.resize(HumanStrands.ROW * height * 16)
		groom.points = ImageTexture.create_from_image(Image.create_from_data(HumanStrands.ROW, height, false, Image.FORMAT_RGBAF, bytes))
		var coat: Image = Image.load_from_file(folder.path_join(id + ".png"))
		coat.convert(Image.FORMAT_LA8)
		groom.coat = coat
		var failure: Error = ResourceSaver.save(groom, OUT + id + ".res", ResourceSaver.FLAG_COMPRESS)
		print("%s: %d strands of %d points (error %d)" % [id, groom.strands, groom.per_strand, failure])
