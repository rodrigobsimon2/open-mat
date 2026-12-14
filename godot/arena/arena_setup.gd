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
	var plan: GamePlan = GamePlan.for_archetype(arena.opponent_archetype, arena.attributes_b.traits)
	arena.opponent = OpponentDriver.new(
		arena, OpponentBrain.new(arena.opponent_level, null, plan)
	)
	for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
		_install_motion(fighter)


static func _add_rig(arena: GrapplingArena, rig_name: String) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	rig.name = rig_name
	arena.grapple_anchor.add_child(rig)
	return rig


static func _install_motion(fighter: FighterRig) -> void:
	SubmissionFinish.install(fighter)
	TurtleSide.install(fighter)
	for library: String in ExtraMotion.LIBRARY_PATHS:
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
	return EventKits.dress(out, arena.ruleset, red) if arena.event_uniform else out


static func _setup_red_fighter(arena: GrapplingArena) -> void:
	if arena.red_name.is_empty() or arena.caf_profile == null:
		arena.fighter_b.setup(RED_COLOR, RED_CHARACTER, bout_appearance(arena, {}, true, arena.red_gym_id))
		return
	# A career rival has his own face, height and build (RivalBody).
	var body: Dictionary = RivalBody.of(arena.red_name, arena.weight_kg_b)
	var base: Dictionary = {"build": body["build"], "hair_style": body["hair_style"], "beard": body["beard"]}
	arena.fighter_b.setup(RED_COLOR, str(body["character"]), bout_appearance(arena, base, true, arena.red_gym_id))
	RivalBody.apply(arena.fighter_b, body)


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
