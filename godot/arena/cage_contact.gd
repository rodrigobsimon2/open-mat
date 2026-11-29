class_name CageContact
extends RefCounted
## Kinematic wall response for animation-driven rigs (YCX Areas are sensors).

const FACE_THICKNESS_M: float = 0.10
const CLEARANCE_M: float = 0.015


static func inner_face_m() -> float:
	## Limit for contact spheres in the active venue (cage face or bowl ramp top).
	return OctagonBoundary.apothem_m - FACE_THICKNESS_M


static func constrain(first: FighterRig, second: FighterRig, anchor: Node3D, independent: bool) -> void:
	## Standing fighters slide independently; paired clips keep their shared pose.
	if independent:
		_slide(first, first)
		_slide(second, second)
		return
	for _pass: int in range(4):
		_slide(first, anchor)
		_slide(second, anchor)


static func _slide(fighter: FighterRig, mover: Node3D) -> void:
	var spheres: Array[Vector4] = fighter.get_contact_world_spheres()
	var shift: Vector2 = Vector2.ZERO
	for _pass: int in range(4):
		for normal: Vector2 in OctagonBoundary.WALL_NORMALS:
			var depth: float = _penetration(spheres, normal, shift)
			if depth > 0.0:
				shift -= normal * depth
	mover.global_position += Vector3(shift.x, 0.0, shift.y)


static func _penetration(spheres: Array[Vector4], normal: Vector2, shift: Vector2) -> float:
	var depth: float = 0.0
	for sphere: Vector4 in spheres:
		var extent: float = (Vector2(sphere.x, sphere.z) + shift).dot(normal) + sphere.w
		var face: float = OctagonBoundary.face_limit(normal) - FACE_THICKNESS_M
		depth = maxf(depth, extent - face + CLEARANCE_M)
	return depth
