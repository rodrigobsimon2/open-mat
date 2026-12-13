extends RefCounted
## Seating beside the mats that is not a row of the stands.


## A pair of observers at the front of a team canopy, facing the nearest mat:
## two Tripo benches of two seats (inputs/arena_models/team-bench.fbx), each
## observer on the inner seat of one.
## Example: observer_bench(props, tent_center, mat_center).
static func observer_bench(parent: Node3D, center: Vector3, target: Vector2) -> void:
	var bench: Node3D = Node3D.new()
	bench.name = "TeamBench"
	parent.add_child(bench, true)
	bench.position = center
	var toward: Vector2 = target - Vector2(center.x, center.z)
	bench.rotation.y = atan2(toward.x, toward.y)
	var shell: Material = IbjjfPavilion.material(Color("#34383b"), 0.76)
	var quarter: float = VenueProps.size("team-bench").x * 0.25
	for side: int in [-1, 1]:
		# Operator 09/12/2026: the two coaches on 0.72 m centres passed
		# through each other; CornerCoaches.MIN_SPACING_M apart.
		var x: float = side * 0.6
		var pan: MeshInstance3D = IbjjfPavilion.box(
			bench, "AssentoFixoEquipe%d" % side, Vector3(x, 0.42, 0.04), FoldingChairs.SEAT_SIZE, shell
		)
		pan.set_meta("face", target)
		VenueProps.put(bench, "team-bench", Vector3(x + side * quarter, 0, 0))
