class_name PodiumGear
extends Node
## The athlete's sneakers and sunglasses (CareerGear) on his own body, and the bag by the
## free bench of the warm-up area where he puts them on and away (operator 17/12/2026: "ao
## ir pra area do podio, podemos trocar de outfit colocando os oculos e tenis [...] só não
## dá pra entrar no tatame com isso"). □ by the bag dresses him for the podium or back for
## the fight; dressed, the mat in play and the warm-up mats refuse his step. The models
## are rigid Tripo meshes on the foot and head bones, sized from this person's own feet,
## eyes and head (morphs and Face Scan included); the foot stays drawn inside the
## shoe, which is sized to hold it (hiding the skin left a gap at the ankle). Nothing of it exists in a bout: a new arena builds a new rig.
## Example: PodiumGear.install(lobby, rig, way, CareerGear.packed(profile, state), walking)

const GROUP: StringName = &"podium_gear"
const WORN_META: StringName = &"podium_gear"
const DRESS_PROMPT: String = "□  DRESS FOR THE PODIUM"
const STOW_PROMPT: String = "□  BACK TO FIGHT GEAR"
const REACH_M: float = 1.6
const FEET_SLOT: String = "feet"
const FOOT_BONES: PackedStringArray = ["Bip L Foot", "Bip R Foot"]
const TOE_BONES: PackedStringArray = ["Bip L Toe0", "Bip R Toe0"]
const HEAD_BONE: String = "Bip Head"
## Room the shoe leaves round the foot.
const SHOE_LENGTH: float = 1.22
const SHOE_WIDTH: float = 1.22
## The ankle skin starts this far below the top of the shoe.
const COLLAR_TUCK_M: float = 0.02
## A band this tall at eye height gives the width of the face and the bridge of the nose.
const EYE_BAND_M: float = 0.012
const TEMPLE_DEPTH_M: float = 0.06
const BRIDGE_HALF_M: float = 0.035
const LENS_GAP_M: float = 0.004
## The frame stands this much wider than the face at the eyes.
const FRAME_SPARE_M: float = 0.004

var rig: FighterRig
var way: VenueWalkway
var entries: Array[Dictionary] = []
var bag: Vector2
## Says whether he walks freely (no interview, bracket, bench or presentation).
var free: Callable
var _label: RichTextLabel
var _shut: Array[Rect2] = []


static func install(host: Node, walker: FighterRig, walkway: VenueWalkway, packed: Array[Dictionary], walking: Callable) -> PodiumGear:
	## Null when the bag holds nothing and he wears nothing.
	if walkway == null or (packed.is_empty() and worn(walker).is_empty()):
		return null
	var gear: PodiumGear = PodiumGear.new()
	gear.name = "PodiumGear"
	gear.rig = walker
	gear.way = walkway
	gear.entries = packed if not packed.is_empty() else worn(walker)
	gear.free = walking
	gear.bag = WarmupArea.bag_mark(walkway)
	host.add_child(gear)
	return gear


func _ready() -> void:
	var layer: CanvasLayer = CanvasLayer.new()
	layer.layer = 10
	add_child(layer)
	_label = PadGlyphs.rich("", 26, Color.WHITE, BroadcastStyle.font(true))
	# Above the prompt of the place and the lobby's notice: the bench is beside the bag.
	_label.position = Vector2(80.0, 880.0)
	_label.size = Vector2(900.0, 60.0)
	_label.hide()
	layer.add_child(_label)
	if dressed():
		_shut_mats()


func dressed() -> bool:
	return not worn(rig).is_empty()


func at_bag() -> bool:
	var here: Vector2 = Vector2(rig.global_position.x, rig.global_position.z)
	return free.call() and here.distance_to(bag) <= REACH_M


func _physics_process(_delta: float) -> void:
	_label.visible = at_bag()
	if _label.visible:
		PadGlyphs.set_text(_label, LocalText.prompt(STOW_PROMPT if dressed() else DRESS_PROMPT))


func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventJoypadButton and event.pressed and event.button_index == JOY_BUTTON_X and at_bag():
		get_viewport().set_input_as_handled()
		change()


func change() -> void:
	## □ by the bag: on for the podium, or away for the mat.
	if dressed():
		stow(rig)
		for rect: Rect2 in _shut:
			way.blocked.erase(rect)
		_shut.clear()
		return
	wear(rig, entries)
	_shut_mats()


func _shut_mats() -> void:
	## No sneakers on a mat: the one in play and the warm-up ones.
	_shut.assign([way.areas[VenueWalkway.MAT], WarmupArea.mats_rect(way)])
	way.blocked.append_array(_shut)


static func worn(walker: FighterRig) -> Array[Dictionary]:
	var rows: Array[Dictionary] = []
	if walker != null and walker.has_meta(WORN_META):
		rows.assign(walker.get_meta(WORN_META))
	return rows


static func wear(walker: FighterRig, rows: Array[Dictionary]) -> void:
	## Puts every row on the rig. Example: PodiumGear.wear(rig, [CareerGear.entry("eyewear", "oakley_holbrook")])
	stow(walker)
	var look: HumanAppearance = HumanAssembler.look_of(walker)
	if look == null or rows.is_empty():
		return
	var weights: Dictionary = look.morph_weights()
	for row: Dictionary in rows:
		if str(row["kind"]) == "eyewear":
			_glasses(walker.skeleton, look, weights, row)
		else:
			_hide_feet(walker, look, weights, _sneakers(walker.skeleton, look, weights, row))
	walker.set_meta(WORN_META, rows)


static func stow(walker: FighterRig) -> void:
	if walker == null or not walker.has_meta(WORN_META):
		return
	walker.remove_meta(WORN_META)
	var look: HumanAppearance = HumanAssembler.look_of(walker)
	if look != null:
		_hide_feet(walker, look, look.morph_weights(), -INF)
	for node: Node in walker.skeleton.get_children():
		if node.is_in_group(GROUP):
			walker.skeleton.remove_child(node)
			node.free()


static func _hide_feet(walker: FighterRig, look: HumanAppearance, weights: Dictionary, collar: float) -> void:
	## The skin of the feet below `collar` (bind pose height) is not drawn: toes showed through
	## the shoe (operator 17/12/2026: "tem dedos escapando"). The ankle above it stays, as a
	## piece of its own that leaves with the gear. -INF draws the whole foot again.
	var body: MeshInstance3D = walker.skeleton.get_node_or_null(HumanAssembler.BODY_NODE) as MeshInstance3D
	if body == null:
		return
	var slots: PackedStringArray = ((body.get_meta(HumanAssembler.PART_META) as Array)[1] as PackedStringArray).duplicate()
	var at: int = slots.find(FEET_SLOT)
	if collar == -INF and at < 0:
		slots.append(FEET_SLOT)
	elif collar != -INF and at >= 0:
		slots.remove_at(at)
	else:
		return
	body.mesh = HumanAssembler.mixed_mesh("body", slots, weights, look.residual_file)
	body.set_meta(HumanAssembler.PART_META, ["body", slots])
	if collar == -INF:
		return
	var ankles: MeshInstance3D = MeshInstance3D.new()
	ankles.mesh = above(HumanAssembler.mixed_mesh("body", [FEET_SLOT], weights, look.residual_file), collar)
	ankles.skin = body.skin
	ankles.custom_aabb = body.custom_aabb
	ankles.material_override = body.material_override
	ankles.add_to_group(GROUP)
	walker.skeleton.add_child(ankles)
	ankles.skeleton = NodePath("..")
	# Operator 19/12/2026: in sneakers he sank into the podium and the mat "na canela".
	# MatContact stands the body on its lowest drawn skin, and that was the ankle.
	var soles: MeshInstance3D = MeshInstance3D.new()
	soles.mesh = HumanAssembler.mixed_mesh("body", [FEET_SLOT], weights, look.residual_file)
	soles.skin = body.skin
	soles.visible = false
	soles.set_meta(MatContact.SOLE_META, true)
	soles.add_to_group(GROUP)
	walker.skeleton.add_child(soles)
	soles.skeleton = NodePath("..")


static func above(mesh: ArrayMesh, height: float) -> ArrayMesh:
	## The triangles of `mesh` that stand wholly above `height`. Example: above(feet, 0.09)
	var arrays: Array = mesh.surface_get_arrays(0)
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var indices: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var kept: PackedInt32Array = []
	for corner: int in range(0, indices.size(), 3):
		if minf(points[indices[corner]].y, minf(points[indices[corner + 1]].y, points[indices[corner + 2]].y)) > height:
			kept.append_array(indices.slice(corner, corner + 3))
	var out: ArrayMesh = ArrayMesh.new()
	if kept.is_empty():
		return out
	arrays[Mesh.ARRAY_INDEX] = kept
	out.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
	return out


static func _points(id: String, slots: PackedStringArray, look: HumanAppearance, weights: Dictionary) -> PackedVector3Array:
	## Bind-pose vertices of a part of this person.
	var mesh: ArrayMesh = HumanAssembler.mixed_mesh(id, slots, weights, look.residual_file if id == "body" else "")
	var out: PackedVector3Array = []
	for surface: int in mesh.get_surface_count():
		out.append_array(mesh.surface_get_arrays(surface)[Mesh.ARRAY_VERTEX])
	return out


## On the holder of a pair of sunglasses: what GlassesFit.seat was given.
const FIT_META: StringName = &"glasses_fit"


static func _hold(skeleton: Skeleton3D, bone: String, row: Dictionary, rest: Transform3D, size: Vector3) -> Node3D:
	## The model on `bone`, standing at `rest` (skeleton space, bind pose) in a box of `size`.
	var holder: BoneAttachment3D = BoneAttachment3D.new()
	skeleton.add_child(holder)
	holder.bone_name = bone
	holder.add_to_group(GROUP)
	var at: Transform3D = skeleton.get_bone_global_rest(skeleton.find_bone(bone)).affine_inverse() * rest
	return TripoVenueModel.place(holder, str(row["asset"]), at, size, float(row.get("heading", 0.0)))


static func model_size(row: Dictionary) -> Vector3:
	## The model's own box once its front is turned onto +Z: it is scaled whole, never
	## squeezed. Example: model_size(row).z -> 1.0 for a shoe one unit long
	var model: Node3D = TripoVenueModel.scene_of(str(row["asset"])).instantiate() as Node3D
	var turn: Transform3D = Transform3D(Basis(Vector3.UP, float(row.get("heading", 0.0))), Vector3.ZERO)
	var bounds: AABB = AABB()
	var first: bool = true
	for item: Node in model.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		var box: AABB = turn * (TripoVenueModel.relative_transform(mesh, model) * mesh.get_aabb())
		bounds = box if first else bounds.merge(box)
		first = false
	model.free()
	return bounds.size


static func _sneakers(skeleton: Skeleton3D, look: HumanAppearance, weights: Dictionary, row: Dictionary) -> float:
	## One shoe per foot, along the foot (ankle to toe joint), its sole on the floor of the
	## bind pose. The model is the right shoe: the left one is its mirror image. Returns the
	## height below which the shoe hides the foot.
	var collar: float = INF
	var feet: PackedVector3Array = _points("body", [FEET_SLOT], look, weights)
	for side: int in FOOT_BONES.size():
		var ankle: Vector3 = skeleton.get_bone_global_rest(skeleton.find_bone(FOOT_BONES[side])).origin
		var toe: Vector3 = skeleton.get_bone_global_rest(skeleton.find_bone(TOE_BONES[side])).origin
		var along: Vector3 = ((toe - ankle) * Vector3(1.0, 0.0, 1.0)).normalized()
		var across: Vector3 = Vector3.UP.cross(along)
		var low: Vector3 = Vector3(INF, INF, INF)
		var high: Vector3 = -low
		for point: Vector3 in feet:
			if signf(point.x) != signf(ankle.x):
				continue
			var local: Vector3 = Vector3(point.dot(across), point.y, point.dot(along))
			low = low.min(local)
			high = high.max(local)
		var middle: Vector3 = (low + high) * 0.5
		var own: Vector3 = model_size(row)
		var size: Vector3 = own * maxf((high.x - low.x) * SHOE_WIDTH / own.x, (high.z - low.z) * SHOE_LENGTH / own.z)
		var mirror: float = -1.0 if ankle.x * across.x > 0.0 else 1.0  # shortcut: assumes the right foot is at -X of `across`; flip when the first real shoe shows inverted
		var basis: Basis = Basis(across * mirror, Vector3.UP, along)
		_hold(skeleton, FOOT_BONES[side], row, Transform3D(basis, across * middle.x + along * middle.z + Vector3.UP * low.y), size)
		collar = minf(collar, low.y + size.y - COLLAR_TUCK_M)
	return collar


static func _glasses(skeleton: Skeleton3D, look: HumanAppearance, weights: Dictionary, row: Dictionary) -> void:
	## At eye height, as wide as the face there, the lenses just off the bridge of the nose.
	var eyes: PackedVector3Array = _points("eyes", [], look, weights)
	var head: PackedVector3Array = HumanAssembler.head_points(look, weights)
	if eyes.is_empty() or head.is_empty():
		return
	var centre: Vector3 = Vector3.ZERO
	for point: Vector3 in eyes:
		centre += point / eyes.size()
	var skull: Vector3 = Vector3.ZERO
	for point: Vector3 in head:
		skull += point / head.size()
	var forward: float = signf(centre.z - skull.z)
	var half_width: float = 0.0
	var bridge: float = centre.z * forward
	for point: Vector3 in head:
		if absf(point.y - centre.y) > EYE_BAND_M:
			continue
		var ahead: float = (point.z - centre.z) * forward
		if ahead > -TEMPLE_DEPTH_M:
			half_width = maxf(half_width, absf(point.x - centre.x))
		if absf(point.x - centre.x) < BRIDGE_HALF_M:
			bridge = maxf(bridge, point.z * forward)
	var own: Vector3 = model_size(row)
	var size: Vector3 = own * ((half_width * 2.0 + FRAME_SPARE_M) / own.x)
	var front: float = bridge + LENS_GAP_M
	var at: Vector3 = Vector3(centre.x, centre.y - size.y * 0.5, (front - size.z * 0.5) * forward)
	var placed: Node3D = _hold(skeleton, HEAD_BONE, row, Transform3D(Basis(Vector3.UP, 0.0 if forward > 0.0 else PI), at), size)
	var bone: Transform3D = skeleton.get_bone_global_rest(skeleton.find_bone(HEAD_BONE))
	var face: Transform3D = Transform3D(Basis.from_scale(Vector3(1.0, 1.0, forward)), Vector3(-centre.x, 0.0, 0.0))
	var corners: PackedInt32Array = HumanAssembler.mixed_mesh("body", [FaceMesh.SLOT], weights, look.residual_file).surface_get_arrays(0)[Mesh.ARRAY_INDEX]
	var fit: Array = [placed, face * bone, face * head, corners, face * centre]
	GlassesFit.seat.callv(fit)
	placed.get_parent().set_meta(FIT_META, fit)


static func glasses_report(walker: FighterRig) -> Dictionary:
	## How the sunglasses the rig wears sit on its face (see GlassesFit.report); {} without any.
	## Example: PodiumGear.glasses_report(rig).inside -> 0
	for node: Node in walker.skeleton.get_children():
		if node.has_meta(FIT_META):
			return GlassesFit.report.callv(node.get_meta(FIT_META))
	return {}
