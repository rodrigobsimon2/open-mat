extends SceneTree
## Officials, coaches and corner crew (HumanStaff) on the base human: who is
## sent to each event, what each wears, and clothes that hold in the clips
## they play.

const STRETCH_X: float = 4.5
## Triangle edges past STRETCH_X allowed per clip, in meshes of 5 to 30 thousand edges.
const STRETCH_EDGES: int = 20
const OFFICIAL_CLIPS: PackedStringArray = ["JA000_00_A", "JA020_00_A", "JA050_00_A", "JA411_00_A", "JA418_00_A"]
const COACH_CLIPS: PackedStringArray = ["MX_SIT", "MX_SIT_YELL", "MX_SIT_ANGRY", "MX_HAPPY_IDLE"]

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_event_officials()
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLACK)
	ExtraMotion.install(rig, Referee.LIBRARY_PATH)
	MixamoMotion.install(rig)
	await process_frame
	for id: String in HumanStaff.TABLE:
		if not id in HumanStaff.WARMUP_ATHLETES and not id in HumanStaff.FLOOR_ATHLETES:  # they wear the fight uniform, not street clothes
			_test_dressed(rig, id)
	for outfit: String in ["suit", "official"]:
		_test_holds(rig, outfit, OFFICIAL_CLIPS)
	for outfit: String in ["shirt", "striped", "jacket", "white_tee", "woman_tee"]:
		_test_holds(rig, outfit, COACH_CLIPS)
	_test_corners()
	rig.free()
	print("Godot referee asset tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_event_officials() -> void:
	_expect(HumanStaff.official(BoutRules.named("adcc_open"), 0) == "adcc", "the ADCC has its official")
	_expect(HumanStaff.official(BoutRules.named("ufc_bjj"), 0) != HumanStaff.official(BoutRules.named("ufc_bjj_opens"), 0), "the bowl and the Opens have different officials")
	var suits: Dictionary = {}
	for draw: int in 15:
		suits[HumanStaff.official(BoutRules.named("ibjjf_open"), draw)] = true
	_expect(suits.size() == 5, "five officials take turns at the IBJJF")
	var skins: Dictionary = {}
	for id: String in HumanStaff.IBJJF_OFFICIALS:
		_expect(HumanStaff.named(id).outfit == "suit", "%s wears the suit" % id)
		skins[HumanStaff.named(id).skin] = true
	_expect(skins.size() == 5, "of different ethnicities")
	# Operator 13/12/2026: women referee too, black women among them; the clipboard staff are women.
	for pool: PackedStringArray in [HumanStaff.IBJJF_OFFICIALS, HumanStaff.ADCC_OFFICIALS, HumanStaff.OPENS_OFFICIALS, HumanStaff.BOWL_OFFICIALS]:
		var women: int = 0
		for id: String in pool:
			women += 1 if HumanStaff.named(id).sex == "female" else 0
		_expect(women >= 1 and women < pool.size(), "%s: men and women referee" % pool[0])
	_expect(HumanStaff.named("ibjjf-5").sex == "female" and "african" in HumanStaff.named("ibjjf-5").skin, "a black woman referees the IBJJF")
	for id: String in HumanStaff.REGISTRARS:
		_expect(HumanStaff.named(id).sex == "female", "%s, with the clipboard, is a woman" % id)


func _test_dressed(rig: FighterRig, id: String) -> void:
	var look: HumanAppearance = HumanStaff.named(id)
	_expect(HumanOutfits.exists(look.outfit), "%s has an outfit (%s)" % [id, look.outfit])
	HumanAssembler.dress(rig, look)
	for node: String in ["HumanOutfit", "HumanShoes", HumanAssembler.BODY_NODE]:
		_expect(rig.skeleton.has_node(node), "%s wears %s" % [id, node])
	_expect(not rig.skeleton.has_node("HumanShorts"), "%s does not wear the fight shorts" % id)
	var cloth: StandardMaterial3D = (rig.skeleton.get_node("HumanOutfit") as MeshInstance3D).material_override as StandardMaterial3D
	_expect(cloth.albedo_texture != null, "%s has his clothes' texture" % id)
	_expect(ResourceLoader.exists(HumanMaterials.DIR + "skin_%s.png" % look.skin), "%s has his skin" % id)
	var body: ArrayMesh = (rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D).mesh as ArrayMesh
	_expect(body.surface_find_by_name("hands") >= 0 and body.surface_find_by_name("legs") < 0, "%s shows his hands, not his legs" % id)


func _test_holds(rig: FighterRig, outfit: String, clips: PackedStringArray) -> void:
	for id: String in HumanOutfits.parts(outfit):
		var part: HumanPart = HumanAssembler.part(id)
		var mesh: ArrayMesh = part.mixed({})
		var skin: Skin = HumanAssembler.bound_skin(part.skin, rig.skeleton)
		rig.skeleton.reset_bone_poses()
		_expect(SkinStretch.torn_edges(mesh, skin, rig.skeleton, 1.1) == 0, "%s rests undeformed" % id)
		for clip: String in clips:
			_expect(rig.has_clip(clip), "%s is installed" % clip)
			rig.pose_clip_at(clip, true, 0.5)
			var stretched: int = SkinStretch.torn_edges(mesh, skin, rig.skeleton, STRETCH_X)
			_expect(stretched <= STRETCH_EDGES, "%s holds in %s (%d edges over %.1fx)" % [id, clip, stretched, STRETCH_X])
	rig.skeleton.reset_bone_poses()


func _test_corners() -> void:
	_expect(HumanStaff.corner(0, true).outfit == "corner_blue" and HumanStaff.corner(0, false).outfit == "corner_red", "the corner crew wears its fighter's colour")
