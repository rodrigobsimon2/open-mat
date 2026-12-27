class_name PodiumMedal
extends MeshInstance3D
## The medal on a medallist's neck (operator 13/12/2026: "peça ao tripo para gerar as
## medalhas dos eventos, ouro, prata e bronze com as fitas e no pódio as medalhas no
## pescoço, caso tenha absoluto as duas"). The disc is the Tripo model's (one model, textured
## again by the Tripo in gold and in silver; inputs/medal_models/*.fbx ->
## tools/blender/tripo_prop_glb.py --max-faces 8000). The ribbon is a MedalLace: it goes round
## the neck and lies on the chest of each build, with the disc against the chest below it
## (operator 15/12/2026: "ajuste melhor as medalhas nos bustos dos atletas"). Both are skinned
## to the body, so they move with it. A second medal hangs lower, on a longer ribbon.
## Example: PodiumMedal.hang(rig, 1)  # gold

const ASSETS: Dictionary = {1: "medal-gold", 2: "medal-silver", 3: "medal-bronze"}
const ROOT: String = "res://assets/venues/tripo/medals/"
const LACE: String = ROOT + "lace_%d.res"
## The same two laid over the jacket of the gi.
const GI_LACE: String = ROOT + "gi_lace_%d.res"
const LACES: int = 2
## The model is 1 unit tall, its face to +X: the disc with its ring ends at RING_Y and is
## 0.36 wide; above is the model's own ribbon, left out.
const RING_Y: float = 0.42
const RING: Vector3 = Vector3(0.065, 0.405, 0.0)
const BACK_X: float = 0.05
## An 88 mm disc.
const SCALE: float = 0.088 / 0.36
const CLEAR_M: float = 0.0015
## The last rows of each half bend from the chest out to the ring.
const BENT_ROWS: int = 7
## Passes that even the ribbon out along its length: each point keeps its own height over
## the skin, which changes from one triangle to the next.
const SMOOTHED: int = 3

static var _discs: Dictionary[int, Array] = {}
static var _ribbon: StandardMaterial3D


static func hang(wearer: FighterRig, placement: int, nth: int = 0) -> PodiumMedal:
	## Puts the medal of a placement (1 gold, 2 silver, 3 bronze) on the rig; `nth` 1 is a
	## second medal below the first. Null for a placement with no medal.
	var look: HumanAppearance = HumanAssembler.look_of(wearer)
	if not ASSETS.has(placement) or look == null:
		return null
	var body: HumanPart = HumanAssembler.part(part_of(look))
	var lace: MedalLace = load(lace_path(look, nth)) as MedalLace
	var weights: Dictionary = look.morph_weights()
	weights.erase(HumanAssembler.UNDER_GI)  # the ribbon lies on the chest and the lapels, not on the skin sunk under them
	var on: MedalLace.Placed = lace.placed(body, weights)
	var medal: PodiumMedal = PodiumMedal.new()
	medal.name = "PodiumMedal%d" % nth
	medal.mesh = ArrayMesh.new()
	var stands: Transform3D = disc_place(lace, on)
	_add_ribbon(medal.mesh, lace, on, stands * RING)
	_add_disc(medal.mesh, placement, on, lace.uvs.size(), stands)
	medal.skin = HumanAssembler.bound_skin(body.skin, wearer.skeleton)
	medal.custom_aabb = HumanAssembler.BODY_AABB
	wearer.skeleton.add_child(medal)
	medal.skeleton = NodePath("..")
	return medal


static func part_of(look: HumanAppearance) -> String:
	## What the ribbon is tied to: the skin, or the jacket of a gi, which moves on its own.
	return "body" if HumanClothes.gi_colour(look.clothes) == "" else "gi"


static func lace_path(look: HumanAppearance, nth: int) -> String:
	## Example: lace_path(a look with {"gi": "blue"}, 0) -> ".../gi_lace_0.res"
	return (LACE if part_of(look) == "body" else GI_LACE) % clampi(nth, 0, LACES - 1)


static func worn(wearer: FighterRig) -> int:
	## How many medals hang on the rig.
	return wearer.skeleton.find_children("PodiumMedal*", "", false, false).size()


static func disc_place(lace: MedalLace, on: MedalLace.Placed) -> Transform3D:
	## The model's place on the body in the bind pose: upright, flat on the chest behind it and
	## off its highest point.
	var first: int = lace.uvs.size()
	var out: Vector3 = Vector3.ZERO
	for index: int in range(first + 1, on.points.size()):
		out += on.normals[index]
	out = Vector3(0.0, out.y, out.z).normalized()
	var up: Vector3 = (Vector3.UP - out * out.y).normalized()
	var turned: Basis = Basis(out, up, out.cross(up)) * Basis.from_scale(Vector3.ONE * SCALE)
	var place: Transform3D = Transform3D(turned, on.points[first] - turned * RING)
	var proud: float = -INF
	for index: int in range(first + 1, on.points.size()):
		proud = maxf(proud, (on.points[index] - place * Vector3(BACK_X, 0.0, 0.0)).dot(out))
	place.origin += out * (proud + CLEAR_M)
	return place


static func _add_ribbon(into: ArrayMesh, lace: MedalLace, on: MedalLace.Placed, ring: Vector3) -> void:
	var count: int = lace.uvs.size()
	var points: PackedVector3Array = on.points.slice(0, count)
	var normals: PackedVector3Array = on.normals.slice(0, count)
	var half: int = count / 2
	for _pass: int in SMOOTHED:
		_smooth(points, half)
		_smooth(normals, half)
	var bend: Vector3 = ring - on.points[count]
	for index: int in count:
		var left: int = (half - 1 - index % half) / 3
		points[index] += bend * smoothstep(0.0, 1.0, 1.0 - float(left) / BENT_ROWS) if left < BENT_ROWS else Vector3.ZERO
	var arrays: Array = []
	arrays.resize(Mesh.ARRAY_MAX)
	arrays[Mesh.ARRAY_VERTEX] = points
	arrays[Mesh.ARRAY_NORMAL] = normals
	arrays[Mesh.ARRAY_TEX_UV] = lace.uvs
	arrays[Mesh.ARRAY_INDEX] = lace.triangles
	arrays[Mesh.ARRAY_BONES] = on.bones.slice(0, count * 4)
	arrays[Mesh.ARRAY_WEIGHTS] = on.weights.slice(0, count * 4)
	into.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
	into.surface_set_material(0, _ribbon_material())


static func _smooth(points: PackedVector3Array, half: int) -> void:
	## Each place of a half between its neighbours three points before and after.
	var before: PackedVector3Array = points.duplicate()
	for index: int in points.size():
		if index % half >= 3 and index % half < half - 3:
			points[index] = before[index] * 0.5 + (before[index - 3] + before[index + 3]) * 0.25


static func _add_disc(into: ArrayMesh, placement: int, on: MedalLace.Placed, anchor: int, stands: Transform3D) -> void:
	## The disc follows the bones of the place it hangs from, all of it the same.
	if not _discs.has(placement):
		_discs[placement] = _cut_disc(placement)
	var arrays: Array = (_discs[placement][0] as Array).duplicate()
	var points: PackedVector3Array = (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).duplicate()
	var normals: PackedVector3Array = (arrays[Mesh.ARRAY_NORMAL] as PackedVector3Array).duplicate()
	var tangents: PackedFloat32Array = (arrays[Mesh.ARRAY_TANGENT] as PackedFloat32Array).duplicate()
	var bones: PackedInt32Array = []
	var weights: PackedFloat32Array = []
	var turn: Basis = stands.basis.orthonormalized()
	for index: int in points.size():
		points[index] = stands * points[index]
		normals[index] = turn * normals[index]
		var along: Vector3 = turn * Vector3(tangents[index * 4], tangents[index * 4 + 1], tangents[index * 4 + 2])
		for axis: int in 3:
			tangents[index * 4 + axis] = along[axis]
		bones.append_array(on.bones.slice(anchor * 4, anchor * 4 + 4))
		weights.append_array(on.weights.slice(anchor * 4, anchor * 4 + 4))
	arrays[Mesh.ARRAY_VERTEX] = points
	arrays[Mesh.ARRAY_NORMAL] = normals
	arrays[Mesh.ARRAY_TANGENT] = tangents
	arrays[Mesh.ARRAY_BONES] = bones
	arrays[Mesh.ARRAY_WEIGHTS] = weights
	into.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
	into.surface_set_material(1, _discs[placement][1])


static func _cut_disc(placement: int) -> Array:
	## [arrays, material] of the model without its ribbon.
	var scene: Node = (load(ROOT + str(ASSETS[placement]) + ".glb") as PackedScene).instantiate()
	var model: MeshInstance3D = scene.find_children("*", "MeshInstance3D", true, false)[0] as MeshInstance3D
	var source: Array = model.mesh.surface_get_arrays(0)
	var material: Material = model.get_active_material(0)
	scene.free()
	var points: PackedVector3Array = source[Mesh.ARRAY_VERTEX]
	var tool: SurfaceTool = SurfaceTool.new()
	tool.begin(Mesh.PRIMITIVE_TRIANGLES)
	var index: PackedInt32Array = source[Mesh.ARRAY_INDEX]
	for first: int in range(0, index.size(), 3):
		if maxf(points[index[first]].y, maxf(points[index[first + 1]].y, points[index[first + 2]].y)) > RING_Y:
			continue
		for corner: int in 3:
			var vertex: int = index[first + corner]
			tool.set_normal((source[Mesh.ARRAY_NORMAL] as PackedVector3Array)[vertex])
			tool.set_uv((source[Mesh.ARRAY_TEX_UV] as PackedVector2Array)[vertex])
			tool.add_vertex(points[vertex])
	tool.index()
	tool.generate_tangents()
	return [tool.commit_to_arrays(), material]


static func _ribbon_material() -> StandardMaterial3D:
	## Blue satin with a white stripe near each edge, the colours of the model's own ribbon.
	if _ribbon != null:
		return _ribbon
	var stripes: Gradient = Gradient.new()
	stripes.interpolation_mode = Gradient.GRADIENT_INTERPOLATE_CONSTANT
	stripes.offsets = PackedFloat32Array([0.0, 0.1, 0.2, 0.8, 0.9])
	var blue: Color = Color(0.015, 0.06, 0.42)
	var white: Color = Color(0.82, 0.84, 0.88)
	stripes.colors = PackedColorArray([blue, white, blue, white, blue])
	var weave: GradientTexture1D = GradientTexture1D.new()
	weave.gradient = stripes
	weave.width = 128
	_ribbon = StandardMaterial3D.new()
	_ribbon.albedo_texture = weave
	_ribbon.roughness = 0.5
	_ribbon.cull_mode = BaseMaterial3D.CULL_DISABLED
	return _ribbon
