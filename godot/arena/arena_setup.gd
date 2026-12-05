class_name ArenaSetup
extends RefCounted
## Builds GrapplingArena's two fighters: rigs, created/roster profiles, bout
## gear, the CPU driver and the motion libraries. Split from
## grappling_arena.gd (05/12/2026).

## Generic CAF characters (docs/modelos_genericos.md): no real roster fighter on the mat.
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
	var profile: CafProfile = arena.caf_profile
	if profile != null:
		arena.fighter_a.setup(
			BLUE_COLOR,
			profile.character(),
			bout_appearance(arena, profile.appearance(), false, arena.blue_gym_id)
		)
	else:
		arena.fighter_a.setup(
			BLUE_COLOR, BLUE_CHARACTER, bout_appearance(arena, {}, false, arena.blue_gym_id)
		)
	_apply_caf_profile(arena)
	if BoutRules.named(arena.ruleset).is_adcc():
		var entered_weight: float = profile.weight_lbs if profile != null else 155.0
		arena.weight_class = AdccScoring.division(
			entered_weight, not arena.ruleset.begins_with(BoutRules.ADCC_OPEN)
		)


static func bout_appearance(
	arena: GrapplingArena, base: Dictionary, red: bool, gym_id: String
) -> Dictionary:
	var light: bool = (
		red
		and (arena.caf_profile == null or arena.caf_profile.gear_color("rashguard").v < 0.6)
	)
	var out: Dictionary = CafStandardUniform.appearance(base, light, gym_id)
	return EventKits.dress(out, arena.ruleset, red) if arena.event_uniform else out


static func _setup_red_fighter(arena: GrapplingArena) -> void:
	var athlete: RosterAthlete = (
		AthleteRoster.by_id(arena.red_athlete_id) if not arena.red_athlete_id.is_empty() else null
	)
	if athlete == null:
		arena.fighter_b.setup(
			RED_COLOR, RED_CHARACTER, bout_appearance(arena, {}, true, arena.red_gym_id)
		)
		return
	var appearance: Dictionary = AthleteAssets.appearance(athlete)
	appearance.erase("rashguard")
	appearance.erase("trunks")
	arena.fighter_b.setup(
		RED_COLOR,
		AthleteAssets.character(athlete),
		bout_appearance(arena, appearance, true, athlete.gym_id)
	)
	var profile: CafProfile = athlete.to_profile()
	if not AthleteAssets.has_model(athlete.id):
		profile.apply_to(arena.fighter_b)  # generic body: the athlete's height and build
	arena.attributes_b = profile.build_attributes()
	arena.red_name = athlete.name
	arena.red_country = athlete.flag_code()


static func _apply_caf_profile(arena: GrapplingArena) -> void:
	## Physique, height and bout-card identity of the created fighter (docs/criar_lutador.md).
	var profile: CafProfile = arena.caf_profile
	if profile == null:
		return
	profile.apply_to(arena.fighter_a)
	arena.attributes_a = profile.build_attributes()
	if not profile.display_name().is_empty():
		arena.blue_name = profile.display_name()
	arena.blue_country = profile.country
	arena.weight_class = profile.weight_class()
