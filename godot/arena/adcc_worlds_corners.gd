class_name AdccWorldsCorners
extends RefCounted
## Coaches sit at diagonal corners of each Worlds mat, on the black deck margin
## (operator 30/11/2026: "no adcc os corners ficam sentados em cadeiras nas pontas").
## Seats named "AssentoFixo*" are always filled by Crowd, facing their mat.
## Example: AdccWorldsCorners.build(platform, PackedFloat32Array([-12.5, 0.0, 12.5]))

const SEAT_OFFSET: Vector2 = Vector2(5.75, 4.3)
const DECK_TOP_Y: float = -0.05
const SHELL: Color = Color("#1d1f24")


static func build(platform: Node3D, mat_z: PackedFloat32Array) -> void:
	## Tripo folding chairs turned to their mat; the pad is where the coach sits.
	var feet: Array[Transform3D] = []
	var cushion: Material = IbjjfPavilion.material(SHELL, 0.53)
	for mat: int in range(mat_z.size()):
		var center: Vector2 = Vector2(0, mat_z[mat])
		for side: int in [-1, 1]:
			var point: Vector2 = center + SEAT_OFFSET * side
			var angle: float = atan2(center.x - point.x, center.y - point.y)
			var foot: Transform3D = Transform3D(
				Basis(Vector3.UP, angle), Vector3(point.x, DECK_TOP_Y, point.y)
			)
			var seat: MeshInstance3D = IbjjfPavilion.box(
				platform,
				"AssentoFixoCorner_%02d_%d" % [mat + 1, side],
				foot.origin + Vector3.UP * FoldingChairs.SEAT_Y,
				FoldingChairs.SEAT_SIZE,
				cushion
			)
			seat.rotation.y = angle
			var world: Vector3 = platform.to_global(Vector3(center.x, 0, center.y))
			seat.set_meta("face", Vector2(world.x, world.z))
			feet.append(foot)
	FoldingChairs.build(platform, "CornerChairs", feet, Vector2(0, 1))
