class_name RangeArc
extends Node3D
## Range cue for the standing entries: a thin half-moon on the mat under the
## player's feet, opened toward the opponent and cut in three segments, left to
## right clinch grip, double leg and kani basami. A segment is red out of
## reach, dim amber inside the reach and lit green at the distance the entry
## was authored for (StandingRange). No text and no glyphs. Third version of
## 03/12-04/12/2026: the operator rejected the RANGE panel, then the bars with
## glyphs under the opponent ("deixe barrinhas ou uma meia lua embaixo do
## personagem"), with the NBA 2K foot ring as reference.
## Example: arc.refresh(true, blue_feet, red_feet, arena.routes_for("NEUTRAL"))  # only x, z matter

const SLOTS: PackedStringArray = ["minor", "takedown", "sub_alt"]
const INNER_M: float = 0.46
const OUTER_M: float = 0.53
## Half opening of the whole moon and the gap between segments (radians).
const HALF_ANGLE: float = 1.25
const GAP_ANGLE: float = 0.10
const STEPS: int = 10
## Height of the band above the mat top (world y = 0). It followed the rig, whose y
## swings from -1.3 cm to +0.3 cm with the feet (MatContact), so the 1.2 cm band sank
## under the mat now and then and the half-moon came and went (operator 11/12/2026:
## "tem vezes que ela aparece e tem vezes que não"). 2.5 cm clears the mat's bevels
## and prints in every venue.
const LIFT_M: float = 0.025
const GOOD: Color = Color(0.36, 0.92, 0.50, 0.90)
const EDGE: Color = Color(1.0, 0.78, 0.30, 0.40)
const OFF: Color = Color(0.95, 0.12, 0.17, 0.55)

var qualities: Array[StandingRange.Quality] = []
var _materials: Array[StandardMaterial3D] = []


func _ready() -> void:
	for index: int in range(SLOTS.size()):
		var material: StandardMaterial3D = StandardMaterial3D.new()
		material.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
		material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
		material.cull_mode = BaseMaterial3D.CULL_DISABLED
		material.albedo_color = OFF
		var part: MeshInstance3D = MeshInstance3D.new()
		var span: Vector2 = segment_span(index)
		part.mesh = sector_mesh(span.x, span.y)
		part.material_override = material
		part.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		add_child(part)
		_materials.append(material)
		qualities.append(StandingRange.Quality.TOO_FAR)
	visible = false


static func color_for(measure: StandingRange.Quality) -> Color:
	match measure:
		StandingRange.Quality.GOOD:
			return GOOD
		StandingRange.Quality.EDGE:
			return EDGE
	return OFF


static func segment_span(index: int) -> Vector2:
	## (from, to) angle of segment `index` around +Z, left to right.
	## segment_span(1) is centred on 0: the middle segment points at the opponent.
	var width: float = (HALF_ANGLE * 2.0 - GAP_ANGLE * (SLOTS.size() - 1)) / SLOTS.size()
	var from: float = HALF_ANGLE - index * (width + GAP_ANGLE)
	return Vector2(from, from - width)


static func sector_mesh(from: float, to: float) -> ArrayMesh:
	## Flat annular sector between two angles, centred on the local origin.
	var vertices: PackedVector3Array = PackedVector3Array()
	for step: int in range(STEPS):
		var a0: float = lerpf(from, to, float(step) / STEPS)
		var a1: float = lerpf(from, to, float(step + 1) / STEPS)
		var d0: Vector3 = Vector3(sin(a0), 0.0, cos(a0))
		var d1: Vector3 = Vector3(sin(a1), 0.0, cos(a1))
		vertices.append_array([d0 * INNER_M, d0 * OUTER_M, d1 * OUTER_M, d0 * INNER_M, d1 * OUTER_M, d1 * INNER_M])
	var arrays: Array = []
	arrays.resize(Mesh.ARRAY_MAX)
	arrays[Mesh.ARRAY_VERTEX] = vertices
	var result: ArrayMesh = ArrayMesh.new()
	result.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
	return result


func refresh(standing: bool, player: Vector3, opponent: Vector3, routes: Dictionary) -> void:
	## Feet positions on the mat (their y is ignored: the band lies at LIFT_M); hidden
	## unless both stand apart.
	visible = standing
	if not standing:
		return
	var toward: Vector3 = Vector3(opponent.x - player.x, 0.0, opponent.z - player.z)
	global_position = Vector3(player.x, LIFT_M, player.z)
	global_rotation = Vector3(0.0, atan2(toward.x, toward.z), 0.0)
	for index: int in range(SLOTS.size()):
		var slot: String = SLOTS[index]
		var measure: StandingRange.Quality = StandingRange.Quality.TOO_FAR
		if routes.has(slot):
			measure = StandingRange.quality(slot, routes[slot] as Dictionary, toward.length())
		qualities[index] = measure
		_materials[index].albedo_color = color_for(measure)
