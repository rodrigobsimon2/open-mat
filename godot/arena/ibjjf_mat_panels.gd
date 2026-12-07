class_name IbjjfMatPanels
extends RefCounted
## The IBJJF tatami as real mat panels instead of one painted plane (operator
## 29/11/2026: "tatames com malhas melhores"): competition mats are 1 x 2 m
## vinyl panels laid side by side, so each row of 1 m cells is merged into 2 m
## panels of one colour (1 m pieces fill what is left, rows start staggered
## like bricks). Every panel is a mesh with a chamfered edge: the seams are
## geometry that catches the event lights, not a dark line in a texture.
## - colour per cell: yellow on the 1 m warning band of each mat, royal blue on
##   the combat area and on the margins (IbjjfPavilion), slightly varied per
##   panel like mats from different batches;
## - the grid runs half a cell past the 50 x 20 m block so the band edges
##   (3.5 m and 4.5 m from each centre) fall on panel seams;
## - one MultiMesh per mat and panel length (20 draw calls): the Mobile
##   renderer lights each mesh with at most 8 spots and 8 omnis, and every mat
##   has its own lights (IbjjfLighting).
## Example: IbjjfMatPanels.build(hall_root)

const GRID_MIN: Vector2 = Vector2(-25.5, -15.5)
const GRID_COLUMNS: int = 51
const GRID_ROWS: int = 21
const BEVEL_M: float = 0.008
const SEAM_SHADE: float = 0.4
const TINT_SPREAD: float = 0.035
const BLUE: int = 0
const YELLOW: int = 1


class MatPanel:
	## One mat panel: centre on the floor plane, length along x (1 or 2 m), colour id.
	var center: Vector2 = Vector2.ZERO
	var length_m: int = 1
	var color_id: int = BLUE


static func build(root: Node3D) -> void:
	var by_group: Dictionary = {}
	for panel: MatPanel in layout():
		var key: Vector2i = Vector2i(mat_index(panel.center), panel.length_m)
		if not by_group.has(key):
			by_group[key] = []
		(by_group[key] as Array).append(panel)
	var meshes: Dictionary = {1: panel_mesh(1.0), 2: panel_mesh(2.0)}
	for key: Vector2i in by_group:
		root.add_child(_batch(key, meshes[key.y], by_group[key]))


static func cell_color(center: Vector2) -> int:
	## Yellow when the cell lies on the warning band of the nearest mat.
	var column: float = clampf(roundf(center.x / IbjjfPavilion.MODULE_M), -2.0, 2.0)
	var row: float = -1.0 if center.y < -IbjjfPavilion.MODULE_M * 0.5 else 0.0
	var local: Vector2 = center - Vector2(column, row) * IbjjfPavilion.MODULE_M
	var reach: float = maxf(absf(local.x), absf(local.y))
	if reach > IbjjfPavilion.COMBAT_HALF_M and reach < IbjjfPavilion.PLAY_HALF_M:
		return YELLOW
	return BLUE


static func mat_index(center: Vector2) -> int:
	## 0..9 = MAT 01..MAT 10 (back row first), the mat whose module holds the point.
	var column: int = clampi(roundi(center.x / IbjjfPavilion.MODULE_M) + 2, 0, 4)
	return column + (0 if center.y < -IbjjfPavilion.MODULE_M * 0.5 else 5)


static func row_runs(colors: PackedInt32Array, staggered: bool) -> Array[Vector2i]:
	## Cells of one row -> panels as (first cell, length 1 or 2). Neighbours of
	## the same colour pair up; a staggered row opens with a single cell.
	var runs: Array[Vector2i] = []
	var cell: int = 0
	if staggered and not colors.is_empty():
		runs.append(Vector2i(0, 1))
		cell = 1
	while cell < colors.size():
		var paired: bool = cell + 1 < colors.size() and colors[cell + 1] == colors[cell]
		runs.append(Vector2i(cell, 2 if paired else 1))
		cell += 2 if paired else 1
	return runs


static func layout() -> Array[MatPanel]:
	var panels: Array[MatPanel] = []
	for row: int in range(GRID_ROWS):
		var z: float = GRID_MIN.y + row + 0.5
		var colors: PackedInt32Array = PackedInt32Array()
		for column: int in range(GRID_COLUMNS):
			colors.append(cell_color(Vector2(GRID_MIN.x + column + 0.5, z)))
		for run: Vector2i in row_runs(colors, row % 2 == 1):
			var panel: MatPanel = MatPanel.new()
			panel.length_m = run.y
			panel.color_id = colors[run.x]
			panel.center = Vector2(GRID_MIN.x + run.x + run.y * 0.5, z)
			panels.append(panel)
	return panels


static func panel_color(panel: MatPanel) -> Color:
	## Base colour with a small brightness spread, stable per panel position.
	var base: Color = IbjjfPavilion.YELLOW if panel.color_id == YELLOW else IbjjfPavilion.ROYAL_BLUE
	var seed_value: int = (
		int(panel.center.x * 2.0) * 73856093 ^ int(panel.center.y * 2.0) * 19349663
	)
	var spread: float = (float(absi(seed_value) % 1000) / 999.0 - 0.5) * 2.0 * TINT_SPREAD
	return base.lightened(spread) if spread > 0.0 else base.darkened(-spread)


static func panel_mesh(length_m: float, flat_faces: bool = false) -> ArrayMesh:
	## Top face inset by the bevel plus four chamfers going down to the seam.
	var half: Vector2 = Vector2(length_m * 0.5, 0.5)
	var inner: Vector2 = half - Vector2(BEVEL_M, BEVEL_M)
	var tool: SurfaceTool = SurfaceTool.new()
	tool.begin(Mesh.PRIMITIVE_TRIANGLES)
	if flat_faces:
		tool.set_smooth_group(-1)
	var corners: PackedVector2Array = [
		Vector2(-1, -1), Vector2(1, -1), Vector2(1, 1), Vector2(-1, 1)
	]
	var top: PackedVector3Array = PackedVector3Array()
	var shoulder: PackedVector3Array = PackedVector3Array()
	var rim: PackedVector3Array = PackedVector3Array()
	for corner: Vector2 in corners:
		top.append(Vector3(corner.x * inner.x, 0.0, corner.y * inner.y))
		shoulder.append(Vector3(corner.x * (half.x - BEVEL_M * 0.32), -BEVEL_M * 0.27, corner.y * (half.y - BEVEL_M * 0.32)))
		rim.append(Vector3(corner.x * half.x, -BEVEL_M, corner.y * half.y))
	_quad(tool, [top[0], top[1], top[2], top[3]], [1.0, 1.0, 1.0, 1.0])
	for side: int in range(4):
		var next: int = (side + 1) % 4
		_quad(
			tool, [rim[side], rim[next], shoulder[next], shoulder[side]], [SEAM_SHADE, SEAM_SHADE, 0.86, 0.86]
		)
		_quad(tool, [shoulder[side], shoulder[next], top[next], top[side]], [0.86, 0.86, 1.0, 1.0])
	tool.generate_normals()
	tool.generate_tangents()
	var mesh: ArrayMesh = tool.commit()
	mesh.surface_set_material(0, IbjjfTatamiSurface.material())
	return mesh


static func _quad(tool: SurfaceTool, points: Array, shades: Array) -> void:
	## Two triangles facing up (clockwise seen from above); UV in metres.
	for index: int in [0, 1, 2, 0, 2, 3]:
		var point: Vector3 = points[index]
		var shade: float = shades[index]
		tool.set_color(Color(shade, shade, shade))
		tool.set_uv(Vector2(point.x, point.z))
		tool.add_vertex(point)


static func _batch(key: Vector2i, mesh: Mesh, panels: Array) -> MultiMeshInstance3D:
	var batch: MultiMesh = MultiMesh.new()
	batch.transform_format = MultiMesh.TRANSFORM_3D
	batch.use_colors = true
	batch.mesh = mesh
	batch.instance_count = panels.size()
	for index: int in range(panels.size()):
		var panel: MatPanel = panels[index]
		var at: Vector3 = Vector3(panel.center.x, IbjjfPavilion.MAT_TOP_Y, panel.center.y)
		batch.set_instance_transform(index, Transform3D(Basis(), at))
		batch.set_instance_color(index, panel_color(panel))
	var instance: MultiMeshInstance3D = MultiMeshInstance3D.new()
	instance.name = "Tatame%02d_%dm" % [key.x + 1, key.y]
	instance.multimesh = batch
	return instance
