class_name FoldingChairs
extends RefCounted
## Tripo folding chairs (inputs/arena_models/folding-chair.fbx) for officials'
## tables and coach corners. Seat nodes ("AssentoFixo*") stay the callers':
## a thin pad at SEAT_Y inside the chair's cushion, where Crowd and
## CornerCoaches sit people.
## Example: FoldingChairs.build(root, "CadeirasMesa", spots, Vector2.RIGHT)

const SIZE: Vector3 = Vector3(0.46, 0.86, 0.5)
const SEAT_Y: float = 0.4
const SEAT_SIZE: Vector3 = Vector3(0.36, 0.06, 0.34)
## Turn that puts the model's front on +Z: the Tripo chair faces +X (measured by where
## its backrest is; with 0.0 every chair sat sideways, operator 17/12/2026).
const MODEL_HEADING: float = -PI / 2.0


static func build(root: Node3D, label: String, spots: Array[Transform3D], front: Vector2) -> void:
	## One chair standing at each spot, its front along `front` (x, z) in the
	## spot's own frame.
	var heading: float = MODEL_HEADING + atan2(front.x, front.y)
	TripoVenueModel.batch(root, "props/folding-chair", label, spots, SIZE, heading)
