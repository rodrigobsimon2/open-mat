class_name VenueProps
extends RefCounted
## The Tripo furniture of the arenas (operator 13/12/2026: "gere modelos 3d
## para tudo que é montado lá"): the real size of each prop and the turn that
## puts its front on +Z. Sources in inputs/arena_models/<name>.fbx, converted
## by tools/blender/tripo_prop_glb.py.
## Example: VenueProps.put(hall, "trash-bin", Vector3(4, 0, 9))

## Tripo models face +X; this turn brings the front to +Z.
const FROM_X: float = -PI / 2.0
## asset -> [size (width, height, depth) in metres, heading]
const SPEC: Dictionary = {
	"box-truss": [Vector3(2.0, 0.3, 0.3), FROM_X],
	"yellow-barricade": [Vector3(1.8, 1.05, 0.6), FROM_X],
	"bleacher": [Vector3(4.0, 1.45, 3.0), FROM_X],
	"stadium-seat": [Vector3(0.48, 0.82, 0.5), 0.0],
	"stadium-seat-far": [Vector3(0.48, 0.82, 0.5), 0.0],
	"led-light-bank": [Vector3(1.3, 0.8, 0.7), FROM_X],
	"moving-head": [Vector3(0.4, 0.7, 0.72), FROM_X],
	"hanging-speaker": [Vector3(0.75, 0.8, 0.57), FROM_X],
	"highbay-light": [Vector3(2.4, 1.0, 0.8), FROM_X],
	"scoring-table": [Vector3(1.6, 1.25, 1.05), FROM_X],
	"cable-ramp": [Vector3(0.9, 0.08, 0.42), 0.0],
	"team-bench": [Vector3(1.06, 1.0, 0.64), FROM_X],
	"exit-wall": [Vector3(5.0, 3.2, 0.48), FROM_X],
	"mat-stack": [Vector3(2.0, 0.9, 1.1), 0.0],
	"tv-stand": [Vector3(1.5, 1.7, 0.55), FROM_X],
	"studio-camera": [Vector3(1.1, 1.6, 1.05), FROM_X],
	"trash-bin": [Vector3(0.5, 0.65, 0.5), 0.0],
	"flight-case": [Vector3(1.1, 0.72, 0.6), 0.0],
	"weigh-scale": [Vector3(0.6, 1.1, 0.56), FROM_X],
	"drinks-cooler": [Vector3(0.62, 0.7, 0.5), FROM_X],
	"medic-station": [Vector3(0.85, 0.86, 0.47), FROM_X],
	"speaker-tripod": [Vector3(0.5, 1.9, 0.5), FROM_X],
	"pipe-drape": [Vector3(3.0, 2.6, 0.6), FROM_X],
	# The strength gym of the career (operator 16/12/2026, GymRoom).
	"gym-barbell": [Vector3(2.2, 0.45, 0.45), FROM_X],
	"gym-kettlebell": [Vector3(0.21, 0.27, 0.18), FROM_X],
	"gym-squat-rack": [Vector3(1.3, 2.3, 1.5), 0.0],
	"gym-dumbbell-rack": [Vector3(2.0, 1.0, 0.6), FROM_X],
	"gym-plate-tree": [Vector3(0.76, 1.15, 1.0), 0.0],
	"gym-plyo-boxes": [Vector3(1.8, 0.85, 0.63), FROM_X],
	"gym-medball-rack": [Vector3(1.2, 1.6, 0.4), FROM_X],
	"gym-pullup-rig": [Vector3(2.35, 2.7, 1.55), FROM_X],
	"gym-lockers": [Vector3(2.2, 1.8, 0.6), FROM_X],
	"gym-floor-fan": [Vector3(0.94, 1.0, 0.5), FROM_X],
	# The academy of the career (DojoRoom).
	"dojo-grappling-dummy": [Vector3(0.9, 0.95, 0.8), FROM_X],
	"dojo-cubby-shelf": [Vector3(1.8, 1.4, 0.45), FROM_X],
	"dojo-trophy-shelf": [Vector3(1.4, 1.05, 0.3), FROM_X],
	"dojo-interval-timer": [Vector3(0.7, 0.33, 0.12), FROM_X],
	"dojo-water-fountain": [Vector3(0.48, 1.2, 0.48), FROM_X],
	"dojo-stall-bars": [Vector3(0.9, 2.4, 0.3), FROM_X],
	"dojo-cleaning-cart": [Vector3(0.75, 1.1, 0.8), FROM_X],
}


## Size of a prop, in metres. Example: VenueProps.size("bleacher").z
static func size(asset: String) -> Vector3:
	return SPEC[asset][0]


## Where a prop stands: its bottom centre and the turn of its front from +Z.
static func spot(at: Vector3, yaw: float = 0.0) -> Transform3D:
	return Transform3D(Basis(Vector3.UP, yaw), at)


## One prop standing at `at`; `stretch` scales its real size per axis.
static func put(
	parent: Node3D, asset: String, at: Vector3, yaw: float = 0.0, stretch: Vector3 = Vector3.ONE
) -> Node3D:
	return TripoVenueModel.place(
		parent, "props/" + asset, spot(at, yaw), size(asset) * stretch, SPEC[asset][1]
	)


## The same prop at every spot, in one draw call per mesh.
static func scatter(
	parent: Node3D,
	asset: String,
	label: String,
	spots: Array[Transform3D],
	stretch: Vector3 = Vector3.ONE
) -> void:
	TripoVenueModel.batch(
		parent, "props/" + asset, label, spots, size(asset) * stretch, SPEC[asset][1]
	)


## A truss run from `start` to `end` (centre line), in whole segments.
## Example: VenueProps.truss(frame, "Truss", Vector3(-5, 6, 0), Vector3(5, 6, 0))
static func truss(parent: Node3D, label: String, start: Vector3, end: Vector3) -> void:
	var run: Vector3 = end - start
	var count: int = maxi(1, roundi(run.length() / size("box-truss").x))
	var along: Vector3 = run.normalized()
	var basis: Basis = Basis(Quaternion(Vector3.RIGHT, along))
	var drop: Vector3 = basis * Vector3.DOWN * size("box-truss").y * 0.5
	var spots: Array[Transform3D] = []
	for index: int in count:
		spots.append(Transform3D(basis, start + run * ((index + 0.5) / count) + drop))
	var stretch: Vector3 = Vector3(run.length() / count / size("box-truss").x, 1.0, 1.0)
	scatter(parent, "box-truss", label, spots, stretch)


## Seat planks of the bleacher model, front first, as fractions of its height.
const BLEACHER_PLANK_TOPS: PackedFloat32Array = [0.35, 0.56, 0.78, 1.0]


## A run of bleacher units centred on `at`, the low side on its +Z.
## Example: VenueProps.bleacher(hall, "Bleacher", VenueProps.spot(Vector3(0, 0, 9), PI), 24, 1.7, 0.75)
static func bleacher(
	parent: Node3D, label: String, at: Transform3D, length: float, depth: float, height: float
) -> void:
	var base: Vector3 = size("bleacher")
	var units: int = maxi(1, roundi(length / base.x))
	var spots: Array[Transform3D] = []
	for index: int in units:
		var along: float = (index - (units - 1) * 0.5) * length / units
		spots.append(at.translated_local(Vector3(along, 0, 0)))
	scatter(parent, "bleacher", label, spots, Vector3(length / units, height, depth) / base)


## Where plank `row` (0 = front) of a bleacher is, in its frame: (z, top).
static func bleacher_plank(row: int, depth: float, height: float) -> Vector2:
	return Vector2(depth * (0.375 - 0.25 * row), height * BLEACHER_PLANK_TOPS[row])


## Sections of pipe and drape end to end from `start` to `end`, `height` tall.
static func drape(parent: Node3D, label: String, start: Vector3, end: Vector3, height: float) -> void:
	var run: Vector3 = end - start
	var base: Vector3 = size("pipe-drape")
	var count: int = maxi(1, roundi(run.length() / base.x))
	var turn: Basis = Basis(Vector3.UP, atan2(-run.z, run.x))
	var spots: Array[Transform3D] = []
	for index: int in count:
		spots.append(Transform3D(turn, start + run * ((index + 0.5) / count)))
	scatter(
		parent, "pipe-drape", label, spots, Vector3(run.length() / count, height, base.z) / base
	)


## Height of a stand seat's pan over its foot: the callers' seat transforms.
const SEAT_PAN_M: float = 0.41


## Tinted stadium seats of a stand, one per pan transform (front on +Z). The
## light copy of the model: a stand has thousands, mostly under the fans.
## Example: VenueProps.seats(sector, "SeatPans", pans, Color("#8f1d2c"))
static func seats(parent: Node3D, label: String, pans: Array[Transform3D], tint: Color) -> void:
	var spots: Array[Transform3D] = []
	for pan: Transform3D in pans:
		spots.append(pan.translated_local(Vector3.DOWN * SEAT_PAN_M))
	scatter(parent, "stadium-seat-far", label, spots)
	var batch: MultiMeshInstance3D = parent.get_node(label) as MultiMeshInstance3D
	var shell: StandardMaterial3D = batch.multimesh.mesh.surface_get_material(0).duplicate()
	shell.albedo_color = tint
	batch.material_override = shell
