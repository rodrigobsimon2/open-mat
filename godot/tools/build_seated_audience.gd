extends SceneTree
## Round the silhouettes of the seated snapshots for close broadcast shots.
## Run headless with -s tools/build_seated_audience.gd. The original triangles
## remain an explicit distance LOD using the same vertex and texture buffers.


func _initialize() -> void:
	for model: int in AdccGrandstand.MODELS:
		var path: String = "res://assets/venues/adcc/seated_%03d.res" % model
		var source: ArrayMesh = load(path)
		var mesh: ArrayMesh = refine(source)
		if (
			ResourceSaver.save(
				mesh, path.replace("seated_", "seated_detail_"), ResourceSaver.FLAG_COMPRESS
			)
			!= OK
		):
			quit(1)
			return
	quit()


static func refine(source: ArrayMesh) -> ArrayMesh:
	var arrays: Array = source.surface_get_arrays(0)
	var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var normals: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	var uv: PackedVector2Array = arrays[Mesh.ARRAY_TEX_UV]
	var original: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var detail: PackedInt32Array = PackedInt32Array()
	var edges: Dictionary = {}
	for i: int in range(0, original.size(), 3):
		var corners: PackedInt32Array = original.slice(i, i + 3)
		var mids: PackedInt32Array = PackedInt32Array()
		for side: int in range(3):
			var a: int = corners[side]
			var b: int = corners[(side + 1) % 3]
			var key: Vector2i = Vector2i(mini(a, b), maxi(a, b))
			if not edges.has(key):
				edges[key] = vertices.size()
				var edge: Vector3 = vertices[b] - vertices[a]
				var curve: Vector3 = (
					normals[b] * edge.dot(normals[b]) - normals[a] * edge.dot(normals[a])
				)
				vertices.append(
					(vertices[a] + vertices[b]) * 0.5 + (curve * 0.125).limit_length(0.008)
				)
				normals.append((normals[a] + normals[b]).normalized())
				uv.append((uv[a] + uv[b]) * 0.5)
			mids.append(edges[key])
		for j: int in range(3):
			detail.append_array(PackedInt32Array([corners[j], mids[j], mids[(j + 2) % 3]]))
		detail.append_array(mids)
	var channels: Array = []
	channels.resize(Mesh.ARRAY_MAX)
	channels[Mesh.ARRAY_VERTEX] = vertices
	channels[Mesh.ARRAY_NORMAL] = normals
	channels[Mesh.ARRAY_TEX_UV] = uv
	channels[Mesh.ARRAY_INDEX] = detail
	var result: ArrayMesh = ArrayMesh.new()
	result.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, channels, [], {0.02: original})
	return result
