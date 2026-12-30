extends SceneTree
## Walkable career venues (VenueWalkway, operator 09/12/2026): every area is
## clear of props, the warm-up area reaches the mat in play and the front of
## the awards podium, and no step on the way is higher than a stair.

const RULESETS: Array[String] = ["ibjjf_open", "ufc_bjj_opens", "adcc_open", "adcc_worlds"]
## Props lower than this above the floor (prints, tape, mat seams) are walked over.
const LOW_M: float = 0.06
const HEAD_M: float = 2.0
const CELL_M: float = 0.2
const STEP_M: float = 0.3
## Walked over or through: meshes tagged walk_over (the runway and its
## light strip) and the visible light beams.
const WALK_OVER_META: StringName = &"walk_over"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_step_slides_along_edges()
	_test_open_floor()
	_test_adcc_corners_and_press()
	_test_bowl_has_no_walkway()
	_test_mixamo_idle_stands_like_the_fighters()
	_test_podium_gear()
	for id: String in RULESETS:
		await _test_venue(id)
	await _test_walk_in_to_the_mat()
	print("Godot venue walkway tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_step_slides_along_edges() -> void:
	var way: VenueWalkway = VenueWalkway.new()
	way.add_area("a", Vector2(0, 0), Vector2(4, 1))
	_expect(way.step(Vector2(1, 0.5), Vector2(1.2, 0.6)) == Vector2(1.2, 0.6), "free step inside")
	var slid: Vector2 = way.step(Vector2(1, 0.5), Vector2(1.2, 1.4))
	_expect(slid == Vector2(1.2, 0.5), "slides along the edge (%s)" % slid)
	# Operator 13/12/2026: "muitos pontos de colisão invisíveis", "a navegação não está fluida".
	var open: VenueWalkway = VenueWalkway.new()
	open.add_area("floor", Vector2(-5, -5), Vector2(5, 5))
	open.blocked.append(Rect2(-0.4, -0.4, 0.8, 0.8))
	var at: Vector2 = Vector2(-0.3, -1.0)
	for _tick: int in range(240):
		at = open.step(at, at + Vector2(0.15, 1.0).normalized() * 0.03)
	_expect(at.y > 0.5, "pushing past the corner of something in the way, he slides round it (%s)" % at)
	open.blocked.clear()
	open.block_mats([Vector2(0, 3)], 2.0)
	_expect(not open.contains(Vector2(1.8, 4.8)), "a square combat area shuts its corners")
	open.octagons = true
	_expect(open.contains(Vector2(1.8, 4.8)) and not open.contains(Vector2(0, 3)) and not open.contains(Vector2(1.9, 3)), "an octagon leaves its corners to walk on")
	way.add_level(Vector2(0, 0), Vector2(4, 1), 0.0, 1.0)
	_expect(absf(way.floor_y(Vector2(2, 0.25)) - 0.25) < 0.001, "ramp height interpolates on z")


## Operator 10/12/2026 ("estão todos tortos"): the retarget aimed each limb at
## a fat bone and both legs leaned ~19 degrees to one side (knees 8 and 12 cm
## off the hips; the Mixamo Idle keeps them within 5 cm).
func _test_podium_gear() -> void:
	## Operator 17/12/2026: sneakers and sunglasses go on by the bag, and "só não dá pra
	## entrar no tatame com isso". 
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, "face_01", {})
	var way: VenueWalkway = VenueWalkway.for_rules(BoutRules.named("ibjjf_open"))
	var rows: Array[Dictionary] = [CareerGear.entry("sneakers", "reebok_shaqnosis_low"), CareerGear.entry("eyewear", "oakley_suture_coat")]
	_expect(PodiumGear.install(root, rig, way, [], func() -> bool: return true) == null, "an empty bag offers nothing")
	var gear: PodiumGear = PodiumGear.install(root, rig, way, rows, func() -> bool: return true)
	var mat: Vector2 = (way.areas[VenueWalkway.MAT] as Rect2).get_center()
	var warmup: Vector2 = WarmupArea.mats_rect(way).get_center()
	rig.global_position = Vector3(gear.bag.x, 0.0, gear.bag.y)
	_expect(gear.at_bag() and not gear.dressed() and way.contains(mat) and way.contains(warmup), "at the bag in fight gear, the mats open")
	var barefoot: float = MatContact.new(rig).lift()
	gear.change()
	# Operator 19/12/2026: in sneakers he stood in the podium and the mat up to the shin.
	_expect(absf(MatContact.new(rig).lift() - barefoot) < 0.005, "in sneakers he still stands on his soles (%.3f m from barefoot)" % (MatContact.new(rig).lift() - barefoot))
	var held: Array[Node] = rig.skeleton.get_children().filter(func(node: Node) -> bool: return node is BoneAttachment3D and node.is_in_group(PodiumGear.GROUP))
	_expect(gear.dressed() and held.size() == 3, "two shoes and the sunglasses on his bones (%d)" % held.size())
	_expect(not way.contains(mat) and not way.contains(warmup), "dressed, no mat takes his step")
	for node: Node in held:
		var box: Node3D = node.get_child(0) as Node3D
		var at: Vector3 = (node as BoneAttachment3D).global_position
		var size: float = (box.get_child(0) as Node3D).basis.get_scale().length()
		_expect(size > 0.0 and is_finite(size) and at.y < 2.0, "%s sized on his body" % (node as BoneAttachment3D).bone_name)
	for row: Dictionary in CareerGear.entries():
		var own: Vector3 = PodiumGear.model_size(row)
		# A shoe is longer than wide, sunglasses wider than tall: the heading of the row is right.
		_expect(own.z > own.x * 1.8 if str(row["kind"]) == "sneakers" else own.x > own.y * 2.5, "%s faces +Z (%s)" % [row["id"], own])
	var head: BoneAttachment3D = held.filter(func(node: Node) -> bool: return (node as BoneAttachment3D).bone_name == PodiumGear.HEAD_BONE)[0]
	var glasses: Vector3 = (head.get_child(0) as Node3D).global_position
	_expect(glasses.y > 1.5 and glasses.y < 1.85 and absf(glasses.x - rig.global_position.x) < 0.03, "the sunglasses sit at eye height, centred (%s)" % glasses)
	var again: PodiumGear = PodiumGear.install(root, rig, VenueWalkway.for_rules(BoutRules.named("ibjjf_open")), [], func() -> bool: return true)
	_expect(again != null and again.dressed() and not again.way.contains(mat), "after the podium he is still dressed, the mats still shut")
	gear.change()
	_expect(not gear.dressed() and way.contains(mat), "back in fight gear, the mat open")
	var body: MeshInstance3D = rig.skeleton.get_node(HumanAssembler.BODY_NODE)
	_expect("feet" in ((body.get_meta(HumanAssembler.PART_META) as Array)[1] as PackedStringArray), "bare feet drawn again")
	PodiumGear.wear(rig, rows)
	_expect(not "feet" in ((body.get_meta(HumanAssembler.PART_META) as Array)[1] as PackedStringArray), "no toes drawn inside the sneakers")
	var look: HumanAppearance = HumanAssembler.look_of(rig)
	var feet: ArrayMesh = HumanAssembler.mixed_mesh("body", ["feet"], look.morph_weights(), look.residual_file)
	var ankle: ArrayMesh = PodiumGear.above(feet, 0.09)
	var lowest: float = INF
	for index: int in ankle.surface_get_arrays(0)[Mesh.ARRAY_INDEX]:
		lowest = minf(lowest, (ankle.surface_get_arrays(0)[Mesh.ARRAY_VERTEX] as PackedVector3Array)[index].y)
	_expect(lowest > 0.09 and PodiumGear.above(feet, 9.0).get_surface_count() == 0, "above() keeps only the skin over the collar (%.3f)" % lowest)
	var flat: Dictionary = GlassesFit.relief(PackedVector3Array([Vector3(0, 0, 0.1), Vector3(0.02, 0, 0.1), Vector3(0, 0.02, 0.3)]), PackedInt32Array([0, 1, 2]))
	_expect(float(flat[Vector2i(0, 0)]) >= 0.1 and float(flat[Vector2i(0, 0)]) < 0.125 and float(flat[Vector2i(0, 7)]) > 0.27 and not flat.has(Vector2i(7, 7)), "relief(): the furthest forward skin of each cell a triangle covers")
	var flank: Dictionary = GlassesFit.relief(PackedVector3Array([Vector3(-0.07, 0, 0), Vector3(-0.07, 0, 0.02), Vector3(-0.09, 0.02, 0)]), PackedInt32Array([0, 1, 2]), true)
	_expect(float(flank[Vector2i(0, 0)]) >= 0.07 and float(flank[Vector2i(0, 7)]) > 0.085 and not flank.has(Vector2i(7, 7)), "relief(flank): the furthest out skin of each cell of depth and height")
	var rod: PackedVector3Array = []
	var block: PackedVector3Array = []
	for step: int in 12:
		rod.append_array([Vector3(0.06, 0.0, -0.005 - step * 0.01), Vector3(0.065, 0.004, -0.005 - step * 0.01)])
		block.append_array([Vector3(0.07, 0.03, -0.005 - step * 0.01), Vector3(0.07, 0.002, -0.005 - step * 0.01)])
	block.append_array([Vector3(0.078, 0.012, -0.085), Vector3(0.078, -0.03, -0.085)])
	var bend: Dictionary = GlassesFit.temple_bend(rod, block, 0.0, 0.0)
	var shift: PackedFloat32Array = bend.shift
	var lift: PackedFloat32Array = bend.lift
	_expect(int(bend.rest) == 8 and is_equal_approx(shift[1], 0.013) and is_equal_approx(lift[9], 0.01) and is_equal_approx(lift[3], 0.01 / 3.0), "temple_bend(): out to the side of the head and, in a straight line from the hinge, up to the ear under the temple (rest %d, shift %.4f, lift %.4f)" % [bend.rest, shift[1], lift[9]])
	_expect(int(GlassesFit.temple_bend(rod, PackedVector3Array([Vector3(0.07, 0.03, -0.01)]), 0.0, 0.0).rest) == -1, "temple_bend(): no ear, no lift")
	PodiumGear.stow(rig)
	_expect(rig.skeleton.get_children().filter(func(node: Node) -> bool: return node.is_in_group(PodiumGear.GROUP)).is_empty(), "nothing left on his bones")
	again.queue_free()
	gear.queue_free()
	rig.queue_free()
	# Operator 17/12/2026: "ou ele fica um pouco mais alto ou atravessa a orelha ou fica um
	# pouco mais descolado do rosto". Both pairs on every face and on a heavy body.
	var people: Array = [["face_05", {"build": Vector2(0.3, 1.0)}]]
	for index: int in 12:
		people.append(["face_%02d" % index, {}])
	for person: Array in people:
		for item: String in ["oakley_plantaris_sq", "oakley_suture_coat"]:
			var wearer: FighterRig = FighterRig.new()
			root.add_child(wearer)
			wearer.setup(Color.BLUE, person[0], person[1])
			PodiumGear.wear(wearer, [CareerGear.entry("eyewear", item)])
			var fit: Dictionary = PodiumGear.glasses_report(wearer)
			var said: String = "%s on %s%s" % [item, person[0], " (heavy)" if not (person[1] as Dictionary).is_empty() else ""]
			_expect(int(fit.get("inside", 1)) == 0, "%s: nothing under the skin (%d points)" % [said, fit.get("inside", -1)])
			_expect(float(fit.pads) > 0.0 and float(fit.pads) < 0.004, "%s: the pads sit on the nose (%.1f mm)" % [said, float(fit.pads) * 1000.0])
			_expect(float(fit.brow) > 0.0005 and float(fit.brow) < 0.005 and float(fit.cheek) > 0.002 and float(fit.cheek) < 0.012, "%s: the frame lies close to brow and cheek (%.1f and %.1f mm)" % [said, float(fit.brow) * 1000.0, float(fit.cheek) * 1000.0])
			_expect(absf(float(fit.lens)) < 0.0065, "%s: the lenses are over the eyes (%.1f mm)" % [said, float(fit.lens) * 1000.0])
			_expect(float(fit.temple) > 0.001 and float(fit.temple) < 0.005, "%s: the temples run along the head (%.1f mm off it)" % [said, float(fit.temple) * 1000.0])
			_expect(float(fit.ear) > -0.0035 and float(fit.ear) < 0.0005, "%s: the temples rest on the ears (%.1f mm)" % [said, float(fit.ear) * 1000.0])
			wearer.free()


func _test_mixamo_idle_stands_like_the_fighters() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, "face_01", {})
	var skeleton: Skeleton3D = rig.find_children("*", "Skeleton3D", true, false)[0]
	var idle: Animation = (load(MixamoMotion.LIBRARY_PATH) as AnimationLibrary).get_animation("MX_IDLE")
	for track: int in idle.get_track_count():
		if idle.track_get_type(track) == Animation.TYPE_ROTATION_3D:
			var bone: int = skeleton.find_bone(str(idle.track_get_path(track)).get_slice(":", 1))
			skeleton.set_bone_pose_rotation(bone, idle.rotation_track_interpolate(track, 0.0))
	for side: String in ["L", "R"]:
		var lean: float = _bone_origin(skeleton, "Bip %s Calf" % side).x - _bone_origin(skeleton, "Bip %s Thigh" % side).x
		_expect(absf(lean) < 0.07, "MX_IDLE %s knee %.3f m sideways of the hip (limit 0.07)" % [side, lean])
		# Same day, "pescoço, tronco e braços ainda estão ruins": the shoulder
		# joint sat 3.4 cm below its rest under the chest and the head 13
		# degrees down.
		var clavicle: int = skeleton.find_bone("Bip %s Clavicle" % side)
		var turn: float = skeleton.get_bone_pose_rotation(clavicle).angle_to(skeleton.get_bone_rest(clavicle).basis.get_rotation_quaternion())
		_expect(turn < deg_to_rad(2.0), "MX_IDLE %s clavicle %.1f degrees off its rest (limit 2)" % [side, rad_to_deg(turn)])
	var head_up: Vector3 = _bone_pose(skeleton, "Bip Head").basis * skeleton.get_bone_global_rest(skeleton.find_bone("Bip Head")).basis.inverse() * Vector3.UP
	var tilt: float = rad_to_deg(atan2(head_up.z, head_up.y))
	_expect(absf(tilt) < 5.0, "MX_IDLE head tilted %.1f degrees forward (limit 5)" % tilt)
	rig.free()


## Skeleton-space origin composed from the local poses (headless,
## get_bone_global_pose lags the poses just set).
func _bone_origin(skeleton: Skeleton3D, name: String) -> Vector3:
	return _bone_pose(skeleton, name).origin


func _bone_pose(skeleton: Skeleton3D, name: String) -> Transform3D:
	var bone: int = skeleton.find_bone(name)
	var pose: Transform3D = skeleton.get_bone_pose(bone)
	while skeleton.get_bone_parent(bone) >= 0:
		bone = skeleton.get_bone_parent(bone)
		pose = skeleton.get_bone_pose(bone) * pose
	return pose


func _test_open_floor() -> void:
	## Operator 14/12/2026: "remova colisões invisíveis". Floor with nothing on it is
	## walkable outside the traced lanes; a baked obstacle, a fight area and a ledge are not.
	var way: VenueWalkway = VenueWalkway.new()
	way.add_area("lane", Vector2(-1, -1), Vector2(1, 1))
	_expect(not way.contains(Vector2(3, 0)), "with no open floor only the traced lane is walkable")
	way.floors.append(Rect2(-5, -5, 10, 10))
	_expect(way.obstructed(Vector2(3, 0)) and not way.contains(Vector2(3, 0)), "a floor with no baked map stays shut")
	way.obstacles = BitMap.new()
	way.obstacles.create(Vector2i(50, 50))
	way.obstacle_origin = Vector2(-5, -5)
	way.obstacles.set_bitv(Vector2i(40, 25), true)  # the cell at x 3.0..3.2, z 0.0..0.2
	_expect(way.contains(Vector2(2.5, 0.1)) and not way.in_areas(Vector2(2.5, 0.1)), "open floor outside the lanes is walkable")
	_expect(way.obstructed(Vector2(3.1, 0.1)) and not way.contains(Vector2(3.1, 0.1)), "a baked obstacle is not")
	_expect(way.obstructed(Vector2(6, 0)) and not way.contains(Vector2(6, 0)), "nor a point outside the baked map")
	way.fight_areas.append(Rect2(-4, -4, 2, 2))
	_expect(not way.contains(Vector2(-3, -3)), "another mat's combat area stays shut on open floor")
	way.add_level(Vector2(-5, 2), Vector2(5, 5), 0.5)
	_expect(way.step(Vector2(0, 1.9), Vector2(0, 2.1)).y < 2.0, "a ledge higher than %.1f m stops the walker" % VenueWalkway.LEDGE_M)
	_expect(VenueWalkway.obstacle_path(BoutRules.named("ibjjf_open")).ends_with("walkway/ibjjf_mat.res"), "each venue has its baked map")


func _test_adcc_corners_and_press() -> void:
	## Operator 19/12/2026: "as cadeiras do adcc open estão atravessando, a barra do push
	## press bjj (e está atravessável também) está em cima do tatame bem como o
	## entrevistador [...] está com tenis pisando em metade do tatame".
	var chair: Vector2 = AdccHallProps.CHAIR_OFFSET
	var feet_m: float = (chair.x + chair.y) / sqrt(2.0) - 0.6
	_expect(AdccArenaVenue.CORNER_FACE_M > 4.0 * sqrt(2.0) and AdccArenaVenue.CORNER_FACE_M < feet_m - 0.3, "ADCC: the fighters' limit crosses each corner past the combat area and short of the coach's feet (%.2f m, feet at %.2f)" % [AdccArenaVenue.CORNER_FACE_M, feet_m])
	var apothem: float = OctagonBoundary.apothem_m
	var scale: float = OctagonBoundary.diagonal_scale
	OctagonBoundary.apothem_m = AdccMatch.HARD_LIMIT_M + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = AdccArenaVenue.CORNER_FACE_M / OctagonBoundary.apothem_m
	var held: Vector3 = OctagonBoundary.clamp_inside(Vector3(chair.x, 0.0, chair.y))
	_expect(Vector2(held.x, held.z).distance_to(chair) > 0.9, "a fighter pushed to the chair's place is held %.2f m short of it" % Vector2(held.x, held.z).distance_to(chair))
	_expect(OctagonBoundary.clamp_inside(Vector3(3.6, 0.0, 3.6)).is_equal_approx(Vector3(3.6, 0.0, 3.6)), "and still reaches the corner of the combat area")
	OctagonBoundary.apothem_m = apothem
	OctagonBoundary.diagonal_scale = scale
	var way: VenueWalkway = VenueWalkway.for_hall(BoutRules.named("adcc_open"))
	var south_edge: float = AdccArenaVenue.ISLAND_SIZE.y * 0.5 - AdccArenaVenue.ACTIVE_CENTER.y
	var mark: Vector2 = PushPressReporter.mark(way)
	var prints: Array[Rect2] = PushPressReporter.footprints(way)
	_expect(way.contains(mark) and mark.y > south_edge + 0.5, "ADCC: the athlete talks to the press on the concrete (%.1f m past the mats)" % (mark.y - south_edge))
	for print: Rect2 in prints:
		_expect(print.position.y > south_edge + 0.3 and not print.has_point(mark), "ADCC: the reporter and his board stand off the mats (%s)" % print)
	way.blocked.append_array(prints)
	_expect(not way.contains(prints[1].get_center()) and not way.contains(prints[0].get_center()) and way.contains(mark), "and neither can be walked through")
	for id: String in RULESETS:
		var hall: VenueWalkway = VenueWalkway.for_hall(BoutRules.named(id))
		var taken: Array[Rect2] = hall.blocked.duplicate()
		for print: Rect2 in PushPressReporter.footprints(hall):
			_expect(not taken.any(func(other: Rect2) -> bool: return other.intersects(print)), "%s: the press stands clear of the people and the furniture (%s)" % [id, print])
	var pavilion: VenueWalkway = VenueWalkway.for_hall(BoutRules.named("ibjjf_open"))
	for print: Rect2 in PushPressReporter.footprints(pavilion):
		# Operator 19/12/2026: the board crossed "uma pontinha do tatame e uma grade amarela".
		_expect(print.position.y > IbjjfPavilionProps.FRONT_BARRICADE_Z + 0.4, "IBJJF: the press stands behind the yellow barricade line, off the mats (%s)" % print)
	for center: Vector2 in AdccArenaVenue.centers():
		for side: float in [-1.0, 1.0]:
			var seat: Vector2 = center - AdccArenaVenue.ACTIVE_CENTER + chair * side
			_expect(not way.contains(seat - Vector2(side, side) * 0.45), "ADCC: nobody walks through the knees of the coach at %s" % seat)
	for number: int in range(1, 13):
		var rules: BoutRules = BoutRules.named("adcc_open")
		rules.mat_label = "MAT %02d" % number
		var called: VenueWalkway = VenueWalkway.for_rules(rules)
		var press: Vector2 = PushPressReporter.mark(called)
		_expect(called.contains(press) and called.walks_to(called.near_start(press, 4.0), press), "ADCC mat %d: the press is on floor he can walk to (%s)" % [number, press])


func _test_bowl_has_no_walkway() -> void:
	_expect(VenueWalkway.for_rules(BoutRules.named("ufc_bjj")) == null, "the UFC BJJ bowl is not walkable (operator 09/12/2026)")


func _test_venue(id: String) -> void:
	var rules: BoutRules = BoutRules.named(id)
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	var venue: Node3D = EventVenue.install(holder, rules)
	await process_frame
	var way: VenueWalkway = VenueWalkway.for_rules(rules)
	_expect(way != null, "%s has a walkway" % id)
	if way == null:
		holder.queue_free()
		return
	for label: String in way.areas:
		var hits: PackedStringArray = _intrusions(venue, way, way.areas[label] as Rect2)
		_expect(hits.is_empty(), "%s area %s is clear: %s" % [id, label, hits])
	_check_life(id, venue, rules, way)
	# Operator 18/12/2026: after the last bout "todo mundo ficou congelado". With the arena
	# stopped (podium, warm-up), everybody of the hall still has somebody posing him.
	holder.process_mode = Node.PROCESS_MODE_DISABLED
	CareerWarmupLobby.keep_venue_alive(holder)
	var frozen: PackedStringArray = []
	for node: Node in venue.find_children("*", "FighterRig", true, false):
		if not node.get_parent().can_process():
			frozen.append(str(venue.get_path_to(node)))
	_expect(frozen.is_empty(), "%s nobody stands frozen in a stopped arena: %s" % [id, frozen])
	holder.process_mode = Node.PROCESS_MODE_INHERIT
	_expect(IbjjfBackgroundBouts.pose_step_sec(0.5) > IbjjfBackgroundBouts.pose_step_sec(0.7) and IbjjfBackgroundBouts.pose_step_sec(0.5) < 0.2, "the background bouts go on posing with the picture scaled down, slower")
	_expect(way.obstacles != null and not way.floors.is_empty(), "%s has an open floor and its baked obstacles (tools/build_walkway_obstacles.gd)" % id)
	_expect(way.contains(way.warmup_start), "%s walk-in starts inside the warm-up area" % id)
	var reach: Dictionary = _reachable(way, way.warmup_start)
	if id == "ibjjf_open":
		_expect(way.shop_mark.is_finite() and reach.has(_cell(way.shop_mark)), "the all-brand shop is reachable from warm-up")
	else:
		_expect(not way.shop_mark.is_finite(), "no IBJJF shop in other venues")
	_expect(reach.has(_cell(Vector2.ZERO)), "%s warm-up reaches the mat in play" % id)
	_check_mats(id, venue, rules, way)
	var open: int = 0
	for cell: Vector2i in reach:
		open += 0 if way.in_areas(Vector2(cell) * CELL_M) else 1
	_expect(open * CELL_M * CELL_M > 100.0, "%s he walks the floor beyond the traced lanes (%.0f m2; operator 14/12/2026)" % [id, open * CELL_M * CELL_M])
	_expect(reach.has(_cell(way.podium_mark)), "%s warm-up reaches the podium front %s" % [id, way.podium_mark])
	_expect(way.exit_marks.size() == 2, "%s has a way out at each end (operator 13/12/2026): %s" % [id, way.exit_marks])
	for door: Vector2 in way.exit_marks:
		_expect(way.contains(door) and reach.has(_cell(door)), "%s the athlete can walk to the exit door %s (operator 14/12/2026)" % [id, door])
	if way.exit_marks.size() == 2:
		var apart: float = way.exit_marks[0].distance_to(way.exit_marks[1])
		_expect(apart > 20.0, "%s the two doors are at opposite ends (%.1f m apart)" % [id, apart])
	_expect(_podium_mark_faces_podium(venue, way), "%s podium mark stands in front of the podium" % id)
	_expect(not way.fight_areas.is_empty() and _onto_other_mats(way, reach) == 0, "%s the walk never enters another mat's combat area (operator 09/12/2026)" % id)
	holder.queue_free()
	await process_frame


func _check_life(id: String, venue: Node3D, rules: BoutRules, way: VenueWalkway) -> void:
	## Operator 13/12/2026: people and clutter round every walkable arena, never in the walker's way.
	var life: Node3D = venue.find_child(VenueLife.NODE, true, false) as Node3D
	var people: Array = VenueLife.PEOPLE[rules.venue]
	var staff: VenueStaff = life.get_node(VenueLife.STAFF_NODE) as VenueStaff
	_expect(people.size() >= 8 and staff.rigs.size() == people.size(), "%s has %d people around the floor" % [id, staff.rigs.size()])
	_expect(life.get_child_count() - 1 == (VenueLife.PROPS[rules.venue] as Array).size(), "%s has its detail props" % id)
	var others: Array[AABB] = []
	for item: Node in venue.find_children("*", "GeometryInstance3D", true, false):
		if life.is_ancestor_of(item) or not (item as Node3D).is_visible_in_tree():
			continue
		for box: AABB in _pieces(item as GeometryInstance3D):
			others.append((item as Node3D).global_transform * box)
	var crowded: PackedStringArray = []
	for rect: Rect2 in VenueLife.footprints(rules):
		var spot: Vector2 = rect.get_center()
		if way.contains(spot):
			crowded.append("walkable %s" % spot)
		var ground: float = way.floor_y(spot)
		var body: AABB = AABB(Vector3(spot.x - 0.2, ground + LOW_M, spot.y - 0.2), Vector3(0.4, HEAD_M - LOW_M, 0.4))
		for other: AABB in others:
			if other.intersects(body) and other.size.x * other.size.z < 400.0:
				crowded.append("inside something %s" % spot)
				break
	_expect(crowded.is_empty(), "%s life stands on free floor: %s" % [id, crowded])


func _onto_other_mats(way: VenueWalkway, reach: Dictionary) -> int:
	## Reachable cells lying in another mat's combat square.
	var inside: int = 0
	for cell: Variant in reach:
		var point: Vector2 = Vector2(cell as Vector2i) * CELL_M
		for rect: Rect2 in way.fight_areas:
			var octagon: bool = way.octagons and BowlGeometry.apothem_distance(point - rect.get_center()) >= rect.size.x * 0.5
			inside += int(rect.has_point(point) and not octagon)
	return inside


func _intrusions(venue: Node3D, way: VenueWalkway, area: Rect2) -> PackedStringArray:
	var hits: PackedStringArray = []
	for item: Node in venue.find_children("*", "GeometryInstance3D", true, false):
		var geometry: GeometryInstance3D = item as GeometryInstance3D
		# The athletes stretching on the mats leave the walking to the player's steering.
		var standing: bool = false
		for people: String in ["WarmupAthletes", "AbsoluteRegistrar", VenueLife.STAFF_NODE]:
			var group: Node = venue.find_child(people, true, false)
			standing = standing or (group != null and group.is_ancestor_of(geometry))
		if standing:
			continue
		if not geometry.is_visible_in_tree() or geometry.get_meta(WALK_OVER_META, false) or String(geometry.name).ends_with("Beam"):
			continue
		for box: AABB in _pieces(geometry):
			var world: AABB = geometry.global_transform * box
			if _fenced(way, world):
				continue
			var flat: Rect2 = Rect2(Vector2(world.position.x, world.position.z), Vector2(world.size.x, world.size.z))
			if not flat.intersects(area):
				continue
			var ground: float = way.floor_y(flat.intersection(area).get_center())
			if world.end.y > ground + LOW_M and world.position.y < ground + HEAD_M:
				hits.append("%s@%s" % [geometry.name, flat.intersection(area).get_center()])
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
	for placement: Transform3D in multi.get_meta(IbjjfPavilion.PLACEMENTS_META, []):
		boxes.append(placement * shape)
	return boxes


static func _cell(point: Vector2) -> Vector2i:
	return Vector2i(roundi(point.x / CELL_M), roundi(point.y / CELL_M))


func _reachable(way: VenueWalkway, start: Vector2) -> Dictionary:
	## Grid flood fill over the walkable union; a step higher than STEP_M blocks.
	var seen: Dictionary = {_cell(start): true}
	var queue: Array[Vector2i] = [_cell(start)]
	while not queue.is_empty():
		var cell: Vector2i = queue.pop_back()
		var here: Vector2 = Vector2(cell) * CELL_M
		for offset: Vector2i in [Vector2i.LEFT, Vector2i.RIGHT, Vector2i.UP, Vector2i.DOWN]:
			var next: Vector2i = cell + offset
			var there: Vector2 = Vector2(next) * CELL_M
			if seen.has(next) or not way.contains(there):
				continue
			if absf(way.floor_y(there) - way.floor_y(here)) > STEP_M:
				continue
			seen[next] = true
			queue.append(next)
	return seen


func _podium_mark_faces_podium(venue: Node3D, way: VenueWalkway) -> bool:
	for node: Node in venue.find_children("*", "Node3D", true, false):
		if not node.is_in_group(AwardsPodium.GROUP):
			continue
		var podium: Node3D = node as Node3D
		var local: Vector3 = podium.to_local(Vector3(way.podium_mark.x, podium.global_position.y, way.podium_mark.y))
		return local.z > AwardsPodium.SIZE.z * 0.5 and local.z < AwardsPodium.SIZE.z * 0.5 + 1.5 and absf(local.x) < 1.0
	return false


func _press(stroll: VenueStroll, action: StringName) -> void:
	var event: InputEventJoypadButton = InputEventJoypadButton.new()
	event.button_index = JOY_BUTTON_A if action == &"ui_accept" else JOY_BUTTON_B
	event.pressed = true
	stroll._unhandled_input(event)


func _test_walk_in_to_the_mat() -> void:
	## Career intro in the IBJJF hall: he starts in the warm-up area, LS walks
	## him, the walkway holds him in, ✕ only works in his corner's ring.
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = "ibjjf_open"
	arena.play_pre_fight_intro = true
	root.add_child(arena)
	await process_frame
	var stroll: VenueStroll = arena.get_node_or_null("VenueStroll") as VenueStroll
	_expect(arena.intro.phase == BoutIntro.Phase.WALK_IN and stroll != null, "the IBJJF bout opens with the walk-in")
	if stroll == null:
		arena.queue_free()
		return
	_expect(stroll.rig == arena.fighter_a and arena.fighter_a.mode == FighterRig.Mode.WALK, "the fighter himself walks, no second rig")
	arena._physics_process(1.0 / 60.0)
	_expect(stroll.way.contains(stroll.ground_point()), "the arena leaves him where he walks")
	# Operator 18/12/2026: "estou tendo que andar muito para lutar" (it was 21 m from the warm-up area).
	var to_corner: float = stroll.ground_point().distance_to(stroll.target)
	_expect(to_corner <= VenueWalkway.NEAR_START_M + 0.05 and not (stroll.way.areas[VenueWalkway.MAT] as Rect2).has_point(stroll.ground_point()), "he starts a few steps from the mat, off it (%.1f m)" % to_corner)
	var board: ArenaQuests = stroll.get_node_or_null("ArenaQuests") as ArenaQuests
	_expect(board != null and board.shown().size() == 1 and board.current().text.contains(arena.event_rules().mat_label), "the board says which mat he fights on: %s" % (board.current().text if board != null else "none"))
	_expect(board.metres() == roundi(to_corner) and absf(board.turn()) < 0.1, "with the metres to his corner and the arrow ahead (%d m, %.2f rad)" % [board.metres(), board.turn()])
	stroll.camera_yaw += PI * 0.5
	_expect(absf(absf(board.turn()) - PI * 0.5) < 0.2, "the camera turned left and the arrow turns right: %.2f" % board.turn())
	stroll.camera_yaw -= PI * 0.5
	board._unhandled_input(_button(JOY_BUTTON_LEFT_STICK))
	board._process(0.0)
	_expect(board.folded and board._rows.get_child_count() == 2, "L3 folds the board to the marked line and its hint")
	board._unhandled_input(_button(JOY_BUTTON_DPAD_DOWN))
	_expect(board.marked == 0, "▼ with one line stays on it")
	_expect(stroll.camera.current, "the follow camera frames the walk")
	var bowed_at_start: bool = stroll.bowed
	var start: Vector2 = stroll.ground_point()
	for frame: int in range(60):
		stroll.walk(Vector2(0, -1), 1.0 / 60.0)
	var walked: float = stroll.ground_point().distance_to(start)
	_expect(walked > 1.0 and walked < 1.8, "full LS walks about the cycle speed in a second: %.2f m" % walked)
	for frame: int in range(1200):
		stroll.walk(Vector2(0, 1), 1.0 / 60.0)
	_expect(stroll.way.contains(stroll.ground_point()), "the walkway holds him inside: %s" % stroll.ground_point())
	var floor: float = stroll.way.floor_y(stroll.ground_point())
	_expect(stroll.rig.global_position.y > floor - 0.1 and stroll.rig.global_position.y < floor + 0.15, "his feet stand on the floor (rig y %.3f, floor %.3f)" % [stroll.rig.global_position.y, floor])
	_press(stroll, &"ui_accept")
	_expect(arena.intro.phase == BoutIntro.Phase.WALK_IN, "✕ away from the ring does nothing")
	# Operator 09/12/2026: "o bow pode ser antes de entrar no tatame".
	var mat: Rect2 = stroll.way.areas[VenueWalkway.MAT]
	_expect(stroll.bow_area == mat and not bowed_at_start, "the walk-in bows before stepping on the mat")
	stroll.bowed = false  # the long walk above may have crossed the mat, now a few steps away
	stroll.bowing = false
	stroll.place(Vector2(mat.position.x - 0.05, mat.get_center().y), Vector2(1, 0))
	stroll.camera_yaw = PI / 2.0
	stroll.walk(Vector2(0, -1), 0.1)
	_expect(stroll.bowing and stroll.rig.current_clip() in VenueStroll.BOW_CLIPS and not mat.has_point(stroll.ground_point()), "at the edge of the mat he stops and bows (%s)" % stroll.rig.current_clip())
	stroll.rig.anim_player.seek(stroll.rig.anim_player.current_animation_length, true)
	stroll._physics_process(0.0)
	stroll.walk(Vector2(0, -1), 0.1)
	_expect(not stroll.bowing and mat.has_point(stroll.ground_point()) and stroll.rig.current_clip() == VenueStroll.WALK_CLIP, "after the bow he walks onto the mat")
	stroll.place(stroll.target, Vector2(1, 0))
	_expect(stroll.at_target(), "in his corner, ✕ steps on the mat")
	stroll.place(start, Vector2(1, 0))
	board._unhandled_input(_button(JOY_BUTTON_DPAD_RIGHT))
	_expect(arena.intro.phase == BoutIntro.Phase.RED_CORNER and arena.fighter_a.mode == FighterRig.Mode.GRAPPLE, "▶ on the board hands over to the presentation from where he stands (operator 30/12/2026)")
	stroll.skip()  # the walk is over: nothing starts twice
	arena.queue_free()
	await process_frame


static func _fenced(way: VenueWalkway, world: AABB) -> bool:
	## Warm-up furniture is fine where the walkway blocks its floor.
	var flat: Rect2 = Rect2(Vector2(world.position.x, world.position.z), Vector2(world.size.x, world.size.z))
	for rect: Rect2 in way.blocked + way.fight_areas:
		if rect.grow(0.05).encloses(flat):
			return true
	return false


static func _button(index: JoyButton) -> InputEventJoypadButton:
	var event: InputEventJoypadButton = InputEventJoypadButton.new()
	event.button_index = index
	event.pressed = true
	return event


func _check_mats(id: String, venue: Node3D, rules: BoutRules, way: VenueWalkway) -> void:
	## Operator 18/12/2026: "estou tendo que andar muito para lutar", "mude os mats que eu
	## tenho que lutar também, tá sempre no mesmo".
	for corner: Vector2 in [Vector2(-CornerTeam.REST_APOTHEM_M, 0.0), Vector2(CornerTeam.REST_APOTHEM_M, 0.0)]:
		var start: Vector2 = way.near_start(corner)
		_expect(start != way.warmup_start and start.distance_to(corner) <= VenueWalkway.NEAR_START_M + 0.01, "%s the walk to the mat starts near it (%.1f m; the warm-up is %.1f m away)" % [id, start.distance_to(corner), way.warmup_start.distance_to(corner)])
		_expect(way.contains(start) and way.walks_to(start, corner), "%s and walking straight at the corner gets there from %s" % [id, start])
	var labels: PackedStringArray = BoutRules.mat_labels(rules.venue)
	if labels.is_empty():
		return
	var printed: Dictionary[String, int] = {}
	for node: Node in venue.find_children("*", "Label3D", true, false):
		printed[(node as Label3D).text] = int(printed.get((node as Label3D).text, 0)) + 1
	var missing: Array = Array(labels).filter(func(label: String) -> bool: return not printed.has(label))
	_expect(missing.is_empty() and labels.has(rules.mat_label), "%s every mat a bout may be called to is printed in the hall: %s missing" % [id, missing])
	# Operator 18/12/2026 (third batch): "o octagon muda mas continua no mesmo lugar", "a
	# luta vai pra aquele espaço". The hall moves under the bout and keeps its numbers.
	for other: String in [labels[0] if labels[0] != rules.mat_label else labels[1], labels[-1] if labels[-1] != rules.mat_label else labels[-2]]:
		var called: BoutRules = BoutRules.named(id)
		called.mat_label = other
		var mat: Vector2 = EventVenue.mat_center(called)
		# Worlds builds the shifted deck and walkway directly, relative to MAT 01.
		if rules.venue == BoutRules.VENUE_ADCC_WORLDS:
			mat = Vector2(0, (other.right(2).to_int() - 1) * AdccWorldsVenue.PITCH)
		var there: VenueWalkway = VenueWalkway.for_rules(called)
		_expect(not mat.is_zero_approx() and EventVenue.mat_center(rules).is_zero_approx(), "%s %s is another mat of the hall, %s from the default" % [id, other, mat])
		_expect((there.areas[VenueWalkway.MAT] as Rect2).get_center().is_zero_approx() and there.contains(Vector2.ZERO), "%s called to %s, the mat in play is under the bout" % [id, other])
		_expect(there.warmup_start.is_equal_approx(way.warmup_start - mat) and there.exit_marks[0].is_equal_approx(way.exit_marks[0] - mat), "%s and the hall's places lie where the hall is now" % id)
		_expect(there.contains(there.warmup_start) and _reachable(there, there.warmup_start).has(_cell(Vector2.ZERO)), "%s the warm-up still reaches the mat in play (%s)" % [id, other])
		var was_fenced: bool = not way.contains(mat)
		_expect(not was_fenced or not there.contains(-mat), "%s the default mat is a neighbour's now, fenced" % id)
		for corner: Vector2 in [Vector2(-CornerTeam.REST_APOTHEM_M, 0.0), Vector2(CornerTeam.REST_APOTHEM_M, 0.0)]:
			_expect(there.walks_to(there.near_start(corner), corner), "%s the walk-in gets to the corner on %s" % [id, other])
	var moved: Node3D = Node3D.new()
	var truss: Node3D = Node3D.new()
	truss.name = "BroadcastTruss"
	moved.add_child(truss)
	EventVenue.play_on(moved, Vector2(-12.0, 3.0))
	_expect(moved.position.is_equal_approx(Vector3(12.0, 0.0, -3.0)) and (moved.position + truss.position).is_zero_approx(), "the hall moves under the bout and the truss stays over it")
	moved.free()
