extends SceneTree
## The one awards podium (AwardsPodium) in every career venue: same mesh, its
## own texture, standing on the hall floor with nothing between it and the
## ceremony camera. Evidence: AGENTS.md (Premiação da carreira); the old
## per-event podiums sat 0.5 m inside the ADCC Worlds deck and behind the
## IBJJF mat banners.

## Stage the ceremony needs, in podium space: podium, banner and camera.
const STAGE: AABB = AABB(Vector3(-2.8, 0.06, -0.9), Vector3(5.6, 3.2, 6.2))
## Floor prints (mat numbers, tape) may lie inside the stage.
const FLAT_M: float = 0.02
const RULESETS: Array[String] = [
	"ibjjf_open", "ibjjf_grand_slam", "ufc_bjj_opens", "adcc_open", "adcc_trials", "adcc_worlds"
]

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_awards_podium_steps()
	for id: String in RULESETS:
		await _test_awards_podium_venue(id)
	print("Godot awards podium tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_awards_podium_steps() -> void:
	var holder: Node3D = Node3D.new()
	var podium: Node3D = AwardsPodium.place(holder, Transform3D.IDENTITY)
	var heights: Array[float] = []
	for slot: int in range(3):
		heights.append(AwardsPodium.step_height(podium, (slot - 1) * AwardsPodium.SIZE.x / 3.0))
	_expect(heights[1] > heights[0] and heights[0] > heights[2] and heights[2] > 0.1, "steps rise 2nd < 1st > 3rd: %s" % [heights])
	_expect(absf(heights[1] - AwardsPodium.SIZE.y) < 0.02, "first step reaches the podium height: %.3f" % heights[1])
	holder.free()


func _test_awards_podium_venue(id: String) -> void:
	var parent: Node3D = Node3D.new()
	root.add_child(parent)
	var rules: BoutRules = BoutRules.named(id)
	EventVenue.install(parent, rules)
	await process_frame
	var podiums: Array[Node] = get_nodes_in_group(AwardsPodium.GROUP).filter(func(node: Node) -> bool: return parent.is_ancestor_of(node))
	_expect(podiums.size() == 1, "%s has one awards podium, found %d" % [id, podiums.size()])
	if podiums.size() == 1:
		var podium: Node3D = podiums[0] as Node3D
		_expect_skin(podium, id, rules)
		var title: Label3D = podium.find_child("EventAwardsTitle", true, false) as Label3D
		_expect(podium.find_child("EventAwardsBanner", true, false) != null and podium.find_child("EventAwardsBannerBack", true, false) != null and title != null and title.get_meta("full_title", "") == rules.event_title, "%s backdrop writes the event title" % id)
		var seal: Sprite3D = podium.find_child("EventAwardsSeal", true, false) as Sprite3D
		_expect((seal != null) == (AwardsPodium.skin(rules) == "ibjjf"), "%s hangs the Black Belt League seal only on IBJJF" % id)
		if seal != null:
			_expect(seal.texture.get_image().get_pixel(0, 0).a == 0.0, "%s seal paper is cut away" % id)
		_expect(_intrusions(parent, podium).is_empty(), "%s stage is clear: %s" % [id, _intrusions(parent, podium)])
		_expect(absf(_floor_under(parent, podium) - podium.global_position.y) < 0.01, "%s podium stands on the floor at %.3f, floor %.3f" % [id, podium.global_position.y, _floor_under(parent, podium)])
	parent.free()
	await process_frame


func _expect_skin(podium: Node3D, id: String, rules: BoutRules) -> void:
	var mesh: MeshInstance3D = podium.find_children("*", "MeshInstance3D", true, false)[0]
	var paint: ShaderMaterial = mesh.material_override as ShaderMaterial
	var look: Array = AwardsPodium.PAINTS[AwardsPodium.skin(rules)]
	var neutral: Texture2D = paint.get_shader_parameter("neutral") if paint != null else null
	_expect(neutral != null and paint.get_shader_parameter("side_color") == look[0] and paint.get_shader_parameter("top_color") == look[1], "%s podium wears the %s paint over the neutral texture" % [id, AwardsPodium.skin(rules)])


func _intrusions(venue: Node3D, podium: Node3D) -> PackedStringArray:
	var hits: PackedStringArray = []
	var to_podium: Transform3D = podium.global_transform.affine_inverse()
	for item: Node in venue.find_children("*", "GeometryInstance3D", true, false):
		var geometry: GeometryInstance3D = item as GeometryInstance3D
		if podium.is_ancestor_of(geometry) or not geometry.is_visible_in_tree():
			continue
		for box: AABB in _pieces(geometry):
			var local: AABB = to_podium * (geometry.global_transform * box)
			if local.size.y > FLAT_M and local.intersects(STAGE):
				hits.append(String(geometry.name))
				break
	return hits


func _pieces(geometry: GeometryInstance3D) -> Array[AABB]:
	# Headless MultiMeshes report an empty AABB: test each instance instead.
	var multi: MultiMeshInstance3D = geometry as MultiMeshInstance3D
	if multi == null:
		return [geometry.get_aabb()] if geometry.get_aabb().size != Vector3.ZERO else []
	var boxes: Array[AABB] = []
	if multi.multimesh == null or multi.multimesh.mesh == null:
		return boxes
	var shape: AABB = multi.multimesh.mesh.get_aabb()
	var placements: Array = multi.get_meta(IbjjfPavilion.PLACEMENTS_META, [])
	for placement: Transform3D in placements:
		boxes.append(placement * shape)
	return boxes


func _floor_under(venue: Node3D, podium: Node3D) -> float:
	# Highest wide flat surface under the podium centre.
	var top: float = -INF
	var at: Vector3 = podium.global_position
	for item: Node in venue.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		if podium.is_ancestor_of(mesh):
			continue
		var box: AABB = mesh.global_transform * mesh.get_aabb()
		var wide: bool = box.size.x * box.size.z > 12.0 and box.size.y < 0.7
		if wide and box.position.x < at.x and box.end.x > at.x and box.position.z < at.z and box.end.z > at.z and box.end.y < at.y + 0.3:
			top = maxf(top, box.end.y)
	return top
