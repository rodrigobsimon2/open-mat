class_name MedalLace
extends Resource
## How a medal hangs on the base human: every point of the ribbon, and the patch of chest
## behind the disc, tied to a triangle of the body, so one lace fits every build (operator
## 15/12/2026: "ajuste melhor as medalhas nos bustos dos atletas"; the Tripo model's own loop
## is one rigid piece, which sank into the heavier chests and stopped short of the neck).
## Written by tools/build_medal_laces.gd.
## Example: (load("res://assets/venues/tripo/medals/lace_0.res") as MedalLace).points(body, weights)

## HumanPart slot of each point and its triangle there (three vertices a point).
@export var slots: PackedInt32Array = []
@export var corners: PackedInt32Array = []
@export var shares: PackedVector3Array = []
## Metres off the skin.
@export var heights: PackedFloat32Array = []
## The ribbon: the first `uvs.size()` points. The rest lie behind the disc, the first of them
## where it hangs from.
@export var uvs: PackedVector2Array = []
@export var triangles: PackedInt32Array = []


class Placed:
	## The points on one body, in the bind pose, with the bones each one follows.
	var points: PackedVector3Array = []
	var normals: PackedVector3Array = []
	var bones: PackedInt32Array = []
	var weights: PackedFloat32Array = []


func placed(body: HumanPart, morphs: Dictionary) -> Placed:
	## Every point on the body those morphs make.
	var out: Placed = Placed.new()
	var mixed: Dictionary[int, Array] = {}
	for index: int in slots.size():
		if not mixed.has(slots[index]):
			mixed[slots[index]] = body.mixed_arrays(slots[index], morphs)
		_place(out, mixed[slots[index]], index)
	return out


func _place(out: Placed, arrays: Array, index: int) -> void:
	var positions: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var turns: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	var at: Vector3 = Vector3.ZERO
	var normal: Vector3 = Vector3.ZERO
	var nearest: int = 0
	for corner: int in 3:
		var vertex: int = corners[index * 3 + corner]
		at += positions[vertex] * shares[index][corner]
		normal += turns[vertex] * shares[index][corner]
		nearest = corner if shares[index][corner] > shares[index][nearest] else nearest
	normal = normal.normalized()
	out.points.append(at + normal * heights[index])
	out.normals.append(normal)
	var first: int = corners[index * 3 + nearest] * 4
	out.bones.append_array((arrays[Mesh.ARRAY_BONES] as PackedInt32Array).slice(first, first + 4))
	out.weights.append_array((arrays[Mesh.ARRAY_WEIGHTS] as PackedFloat32Array).slice(first, first + 4))
