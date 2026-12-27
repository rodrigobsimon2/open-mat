class_name ArenaSetup
extends RefCounted
## Builds GrapplingArena's two fighters: rigs, the created fighter profile, bout
## gear, the CPU driver and the motion libraries. Split from
## grappling_arena.gd (05/12/2026).

## Generic CAF characters (AGENTS.md): no real roster fighter on the mat.
const BLUE_CHARACTER: String = "fighter_blue"
const RED_CHARACTER: String = "fighter_red"
const BLUE_COLOR: Color = Color(0.18, 0.42, 0.82)
const RED_COLOR: Color = Color(0.82, 0.22, 0.22)


static func build_fighters(arena: GrapplingArena) -> void:
	arena.fighter_a = _add_rig(arena, "FighterA")
	_setup_blue_fighter(arena)
	arena.fighter_a.clip_finished.connect(arena._on_fighter_a_clip_finished)
	arena.fighter_b = _add_rig(arena, "FighterB")
	_setup_red_fighter(arena)
	arena.locomotion.setup(arena.fighter_a, arena.fighter_b)
	var plan: GamePlan = GamePlan.for_archetype(arena.opponent_archetype, arena.attributes_b.traits, arena.attributes_b.style)
	arena.opponent = OpponentDriver.new(
		arena, OpponentBrain.new(arena.opponent_level, null, plan)
	)
	for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
		if GraphicsQuality.level == GraphicsQuality.HIGH:
			_filter_fighter_textures(fighter)
		_install_motion(fighter, BoutRules.is_gi(arena.ruleset))
	arena.ground.gi = BoutRules.is_gi(arena.ruleset)


static func _filter_fighter_textures(fighter: FighterRig) -> void:
	# Keep the more expensive oblique sampling on the two featured athletes.
	for part: String in [HumanAssembler.BODY_NODE, "HumanRashGuard", "HumanShorts", "HumanGi", "HumanGiChest"]:
		var mesh := fighter.skeleton.get_node_or_null(part) as MeshInstance3D
		if mesh != null:
			var material := mesh.material_override as StandardMaterial3D
			material.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC


static func _add_rig(arena: GrapplingArena, rig_name: String) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	rig.name = rig_name
	arena.grapple_anchor.add_child(rig)
	return rig


static func _install_motion(fighter: FighterRig, in_gi: bool) -> void:
	SubmissionFinish.install(fighter)
	TurtleSide.install(fighter)
	for library: String in ExtraMotion.LIBRARY_PATHS + (ExtraMotion.GI_LIBRARY_PATHS if in_gi else [] as Array[String]):
		ExtraMotion.install(fighter, library)
	MirrorBaker.alias_all(fighter)  # after every library: no additions mid-fight


static func _setup_blue_fighter(arena: GrapplingArena) -> void:
	dress_like_blue(arena, arena.fighter_a)
	_apply_caf_profile(arena)
	var profile: CafProfile = arena.caf_profile
	if BoutRules.named(arena.ruleset).is_adcc():
		var entered_weight: float = profile.weight_lbs if profile != null else 155.0
		arena.weight_class = AdccScoring.division(
			entered_weight, not arena.ruleset.begins_with(BoutRules.ADCC_OPEN)
		)


static func dress_like_blue(arena: GrapplingArena, rig: FighterRig) -> void:
	## Character and kit of the blue fighter. Example: dress_like_blue(arena, rig)
	var profile: CafProfile = arena.caf_profile
	var character: String = profile.character() if profile != null else BLUE_CHARACTER
	var base: Dictionary = profile.appearance() if profile != null else {}
	rig.setup(BLUE_COLOR, character, bout_appearance(arena, base, false, arena.blue_gym_id))


static func _uniform_style(arena: GrapplingArena, red: bool, gym_id: String) -> int:
	## The created fighter wears the chosen standard uniform; the opponent, the one of
	## their gym, never the same.
	var blue: int = arena.caf_profile.uniform_style if arena.caf_profile != null else 0
	return CafStandardUniform.red_style(blue, gym_id) if red else blue


static func bout_appearance(
	arena: GrapplingArena, base: Dictionary, red: bool, gym_id: String
) -> Dictionary:
	var out: Dictionary = CafStandardUniform.appearance(base, _uniform_style(arena, red, gym_id))
	if BoutRules.is_gi(arena.ruleset):  # over everything: no rash guard, leggings or brand kit shows
		out[HumanClothes.GI] = GiWear.rival_colour(base.get("name", arena.red_name), arena.blue_gi) if red else GiWear.valid(arena.blue_gi)
		return out
	if arena.blue_shirtless and not red:
		out[HumanClothes.SHIRTLESS] = true
	var tights: String = arena.red_leggings if red else arena.blue_leggings
	if tights != "":
		out[HumanClothes.LEGGINGS] = tights
	return EventKits.dress(out, arena.ruleset, red) if arena.event_uniform else out


static func _setup_red_fighter(arena: GrapplingArena) -> void:
	if arena.red_name.is_empty() or arena.caf_profile == null:
		arena.fighter_b.setup(RED_COLOR, RED_CHARACTER, bout_appearance(arena, {}, true, arena.red_gym_id))
		return
	dress_rival(arena, arena.fighter_b, arena.red_name, arena.weight_kg_b, arena.red_gym_id, arena.red_kits, arena.red_roster_id)


static func dress_rival(arena: GrapplingArena, rig: FighterRig, name: String, weight_kg: float, gym_id: String, kits: Dictionary = {}, roster_id: String = "") -> void:
	## A career rival has his own face, height and build (RivalBody), the same in the
	## bout and on the podium (operator 19/12/2026: "os atletas do pódio não refletem
	## quem eu lutei": the podium dressed a face by the bracket's number).
	var body: Dictionary = RivalBody.of(name, weight_kg, CareerRoster.look_for(roster_id))
	var base: Dictionary = body.duplicate()
	base.erase("character")
	base.erase("height_cm")
	base["name"] = name
	# `kits`: a brand's kit of his own, unless it is the very one the player wears.
	if not kits.is_empty() and (arena.caf_profile == null or kits.get("rashguard_kit") != arena.caf_profile.rashguard_kit):
		base.merge(kits)
	rig.setup(RED_COLOR, str(body["character"]), bout_appearance(arena, base, true, gym_id))
	RivalBody.apply(rig, body)


static func _apply_caf_profile(arena: GrapplingArena) -> void:
	## Physique, height and bout-card identity of the created fighter (AGENTS.md).
	var profile: CafProfile = arena.caf_profile
	if profile == null:
		return
	profile.apply_to(arena.fighter_a)
	arena.attributes_a = profile.build_attributes()
	if not profile.display_name().is_empty():
		arena.blue_name = profile.display_name()
	arena.blue_country = profile.country
	arena.weight_class = profile.weight_class()
	arena.weight_kg_a = profile.weight_lbs * CafProfile.LBS_TO_KG
