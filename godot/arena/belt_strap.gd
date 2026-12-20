class_name BeltStrap
extends Node3D
## The title belt as a strap that bends: the Tripo belt unrolled by BeltStrapMesh
## (tools/build_belt_strap.gd) on the nine bones of the original belt. Its origin is
## the original `root`: the middle of the plate, +X out of it, the strap along Y.
## Example:
##   var belt: BeltStrap = BeltStrap.create(self)
##   belt.bend(BeltStrap.turns_of(shape))

const MESH_PATH: String = "res://assets/belt_ceremony/belt_strap.res"
const SOURCE: String = "belts/ufc-bjj-champion"
## Where each bone sits in its parent, the same in every shape of caf/belt.pac (m).
const REACH_M: PackedFloat32Array = [0.12962, 0.13444, 0.11994, 0.12]

var skeleton: Skeleton3D


static func create(parent: Node) -> BeltStrap:
	var belt: BeltStrap = BeltStrap.new()
	belt.name = "BeltStrap"
	parent.add_child(belt)
	belt._build()
	return belt


static func source_material() -> Material:
	var loop: Node = TripoVenueModel.scene_of(SOURCE).instantiate()
	var mesh: MeshInstance3D = loop.find_children("*", "MeshInstance3D", true, false)[0]
	var material: Material = mesh.mesh.surface_get_material(0)
	loop.free()
	return material


static func turns_of(shape: Dictionary) -> Dictionary:
	## Bone -> Quaternion from a shape of the exporter: {bone: [x, y, z, qx, qy, qz, qw]}.
	var turns: Dictionary = {}
	for bone: String in shape:
		var row: Array = shape[bone]
		turns[bone] = Quaternion(row[3], row[4], row[5], row[6]).normalized()
	return turns


static func between(from: Dictionary, to: Dictionary, share: float) -> Dictionary:
	## The turns part of the way from one shape to another.
	var turns: Dictionary = {}
	for bone: String in from:
		turns[bone] = (from[bone] as Quaternion).slerp(to.get(bone, from[bone]), share)
	return turns


func _build() -> void:
	skeleton = Skeleton3D.new()
	add_child(skeleton)
	skeleton.add_bone("root")
	for side: int in [-1, 1]:
		for link: int in range(REACH_M.size()):
			var bone: int = skeleton.add_bone(BeltStrapMesh.BONES[skeleton.get_bone_count()])
			skeleton.set_bone_parent(bone, 0 if link == 0 else bone - 1)
			skeleton.set_bone_rest(bone, _rest(side, link))
	skeleton.reset_bone_poses()
	var mesh: MeshInstance3D = MeshInstance3D.new()
	mesh.mesh = load(MESH_PATH)
	mesh.material_override = source_material()
	skeleton.add_child(mesh)
	mesh.skin = skeleton.create_skin_from_rest_transforms()


static func _rest(side: int, link: int) -> Transform3D:
	## Flat: the first bone of a side points its X along the strap, the others follow it.
	if link > 0:
		return Transform3D(Basis.IDENTITY, Vector3(REACH_M[link], 0.0, 0.0))
	return Transform3D(Basis(Vector3.BACK, side * PI * 0.5), Vector3(0.0, side * REACH_M[0], 0.0))


func bend(turns: Dictionary) -> void:
	## Turns each strap bone; the plate (`root`) is placed by whoever holds the belt.
	for bone: int in range(1, skeleton.get_bone_count()):
		var name_of: String = skeleton.get_bone_name(bone)
		if turns.has(name_of):
			skeleton.set_bone_pose_rotation(bone, turns[name_of])


func tip(side: String) -> Vector3:
	## Where a side of the strap ends, in the world. Example: belt.tip("l")
	var last: int = skeleton.find_bone("%s_belt_03" % side)
	return skeleton.global_transform * skeleton.get_bone_global_pose(last) * Vector3(REACH_M[3], 0.0, 0.0)
