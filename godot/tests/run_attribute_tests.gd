extends SceneTree
## Deterministic checks of no-gi attribute/effort adaptations and stamina coupling.

const ATTRIBUTES: Script = preload("res://grappling/grappling_attributes.gd")
const EFFORT: Script = preload("res://grappling/grappling_effort.gd")

var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	_test_rating_bounds()
	_test_submission_scores()
	_test_transition_scores()
	_test_conditioning()
	_test_effort_costs()
	_test_fight_badges()
	_test_positional_efficiency()
	_test_recovery_and_drain()
	_test_two_tier_integration()
	_test_original_round_stamina()
	print("Godot attribute tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _test_rating_bounds() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	var names: PackedStringArray = [
		"strength",
		"fight_iq",
		"submission_offense",
		"submission_defense",
		"grappling_offense",
		"grappling_defense",
		"cardio"
	]
	for field: String in names:
		ratings.set(field, 150.0)
		_expect(float(ratings.get(field)) == 100.0, "%s caps at 100" % field)
		ratings.set(field, -5.0)
		_expect(float(ratings.get(field)) == 0.0, "%s floors at zero" % field)
		ratings.set(field, NAN)
		_expect(
			float(ratings.get(field)) == 50.0, "%s rejects NaN through neutral fallback" % field
		)
	_expect(ATTRIBUTES.bounded_rating(INF) == 50.0, "infinite rating normalizes")
	_expect(ATTRIBUTES.bounded_rating(73.0) == 73.0, "valid rating survives normalization")


func _test_submission_scores() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	_expect(is_equal_approx(ratings.submission_attack_score(1.0), 0.5), "neutral attack score")
	_expect(is_equal_approx(ratings.submission_defense_score(0.5), 0.25), "stamina scales defense")
	_expect(
		ratings.submission_attack_score(0.0) == 0.0, "zero stamina removes initial attack score"
	)
	_expect(ratings.submission_defense_score(NAN) == 0.0, "nonfinite stamina cannot produce NaN")
	_expect(ratings.submission_attack_score(2.0) == 0.5, "stamina ratio caps at one")
	_expect(ratings.submission_defense_score(-1.0) == 0.0, "negative stamina clamps")
	ratings.submission_offense = 100.0
	_expect(
		ratings.submission_attack_score(1.0) > 0.5, "offensive technique increases attack score"
	)
	_expect(
		is_equal_approx(ratings.submission_defense_score(1.0), 0.5),
		"offense does not silently improve defense"
	)
	ratings.submission_defense = 100.0
	_expect(
		ratings.submission_defense_score(1.0) > 0.5, "defensive technique increases defense score"
	)
	ratings.fight_iq = 100.0
	ratings.strength = 100.0
	_expect(
		is_equal_approx(ratings.submission_attack_score(1.0), 1.0), "maximum attack bounded at one"
	)
	_expect(
		is_equal_approx(ratings.submission_defense_score(1.0), 1.0),
		"maximum defense bounded at one"
	)


func _test_transition_scores() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	_expect(is_equal_approx(ratings.transition_attack_score(), 0.5), "neutral transition attack")
	_expect(is_equal_approx(ratings.transition_defense_score(), 0.5), "neutral transition defense")
	ratings.grappling_offense = 100.0
	_expect(ratings.transition_attack_score() > 0.5, "passing technique improves attack")
	_expect(
		is_equal_approx(ratings.transition_defense_score(), 0.5),
		"passing technique does not improve defense"
	)
	ratings.grappling_defense = 100.0
	_expect(ratings.transition_defense_score() > 0.5, "guard retention improves defense")
	ratings.strength = 100.0
	ratings.fight_iq = 100.0
	_expect(is_equal_approx(ratings.transition_attack_score(), 1.0), "maximum transition attack")
	_expect(is_equal_approx(ratings.transition_defense_score(), 1.0), "maximum transition defense")


func _test_conditioning() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	_expect(
		is_equal_approx(ratings.stamina_capacity(), 100.0),
		"neutral capacity equals original prototype pool"
	)
	_expect(
		is_equal_approx(ratings.endurance_factor(), 1.0), "neutral endurance leaves costs unchanged"
	)
	ratings.cardio = 0.0
	_expect(is_equal_approx(ratings.stamina_capacity(), 80.0), "minimum cardio retains usable pool")
	_expect(is_equal_approx(ratings.endurance_factor(), 0.75), "minimum endurance stays positive")
	ratings.cardio = 100.0
	_expect(is_equal_approx(ratings.stamina_capacity(), 120.0), "maximum cardio enlarges pool")
	_expect(is_equal_approx(ratings.endurance_factor(), 1.25), "maximum endurance remains finite")


func _test_fight_badges() -> void:
	## The old build badges are now traits; their 25% is the gold (III) value
	## and levels I / II give 40% / 70% of it (docs/traits.md).
	var fighter: CafProfile = CafProfile.new()
	fighter.career_build = true
	var base: GrapplingAttributes = fighter.build_attributes()
	for level: int in [1, 2, 3]:
		var saving: float = 0.25 * FighterTraits.share(level)
		for id: String in ["scrambler", "framer", "finisher"]:
			var attrs: GrapplingAttributes = fighter.build_attributes()
			attrs.traits = {id: level}
			var move: float = 1.0 - saving if id == "scrambler" else 1.0
			var block: float = 1.0 - saving if id == "framer" else 1.0
			var sub: float = 1.0 - saving if id == "finisher" else 1.0
			_expect(
				is_equal_approx(EFFORT.transition_cost(attrs), EFFORT.transition_cost(base) * move),
				"%s %d move cost" % [id, level]
			)
			_expect(
				is_equal_approx(EFFORT.defense_cost(attrs), EFFORT.defense_cost(base) * block),
				"%s %d block cost" % [id, level]
			)
			_expect(
				is_equal_approx(
					EFFORT.submission_drain_rate(attrs, true),
					EFFORT.submission_drain_rate(base, true) * sub
				),
				"%s %d attack drain" % [id, level]
			)
			_expect(
				is_equal_approx(
					EFFORT.submission_drain_rate(attrs, false),
					EFFORT.submission_drain_rate(base, false)
				),
				"submission defense keeps its cost"
			)
	_expect(CafProfile.from_dict({}).traits.is_empty(), "legacy saves have no traits")
	var migrated: CafProfile = CafProfile.from_dict({"career_build": true, "badge": 3})
	_expect(
		migrated.trait_level("finisher") == 1 and "finisher" in migrated.equipped,
		"the old FINISHER badge becomes an owned, equipped level I trait"
	)
	_expect(
		CafProfile.from_dict({"career_build": true, "badge": 42}).traits.is_empty(),
		"unknown badges are dropped"
	)


func _test_effort_costs() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	_expect(is_equal_approx(EFFORT.transition_cost(ratings), 5.0), "neutral transition cost")
	_expect(is_equal_approx(EFFORT.defense_cost(ratings), 4.0), "neutral defensive cost")
	_expect(EFFORT.transition_cost(ratings, -2.0) == 0.0, "negative costs cannot restore stamina")
	_expect(EFFORT.defense_cost(ratings, INF) == 0.0, "nonfinite costs cannot corrupt stamina")
	ratings.cardio = 100.0
	ratings.fight_iq = 100.0
	ratings.grappling_offense = 100.0
	_expect(
		is_equal_approx(EFFORT.transition_cost(ratings), 2.0), "efficient transitions spend less"
	)
	ratings.grappling_defense = 100.0
	ratings.strength = 100.0
	_expect(is_equal_approx(EFFORT.defense_cost(ratings), 1.6), "efficient defense spends less")
	_expect(
		is_equal_approx(EFFORT.max_stamina_drain_ratio(ratings, 0.008), 0.006),
		"cardio reduces ceiling erosion"
	)
	_expect(EFFORT.max_stamina_drain_ratio(ratings, NAN) == 0.0, "nonfinite erosion is rejected")


func _test_positional_efficiency() -> void:
	var specialist: GrapplingAttributes = ATTRIBUTES.new()
	specialist.grappling_offense = 80.0
	_expect(is_equal_approx(EFFORT.transition_cost(specialist), 4.1), "passing skill saves effort")
	_expect(is_equal_approx(EFFORT.defense_cost(specialist), 4.0), "passing skill only aids attack")
	specialist.grappling_defense = 80.0
	_expect(is_equal_approx(EFFORT.defense_cost(specialist), 3.28), "retention skill saves effort")


func _test_recovery_and_drain() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	_expect(
		is_equal_approx(EFFORT.regeneration_rate(ratings), 8.0),
		"neutral recovery eight points per second"
	)
	_expect(
		EFFORT.regeneration_rate(ratings, true) == 0.0, "no free recovery during active grappling"
	)
	_expect(
		is_equal_approx(EFFORT.submission_drain_rate(ratings, true), 1.8),
		"neutral attacking effort"
	)
	_expect(
		is_equal_approx(EFFORT.submission_drain_rate(ratings, false), 1.4),
		"neutral defending effort"
	)
	ratings.submission_offense = 90.0
	_expect(EFFORT.submission_drain_rate(ratings, true) < 1.3, "specialist sustains the attack")
	_expect(
		is_equal_approx(EFFORT.submission_drain_rate(ratings, false), 1.4), "role-specific effort"
	)
	ratings.submission_defense = 90.0
	_expect(EFFORT.submission_drain_rate(ratings, false) < 1.0, "specialist sustains the defense")
	ratings.submission_defense = 50.0
	ratings.cardio = 100.0
	_expect(EFFORT.regeneration_rate(ratings) > 8.0, "cardio improves resting recovery")
	_expect(EFFORT.submission_drain_rate(ratings, true) < 1.8, "cardio reduces submission fatigue")
	ratings.cardio = 0.0
	_expect(
		EFFORT.submission_drain_rate(ratings, false) > 1.4, "low cardio increases defensive fatigue"
	)


func _test_two_tier_integration() -> void:
	var ratings: GrapplingAttributes = ATTRIBUTES.new()
	var pool: StaminaPool = StaminaPool.new(ratings.stamina_capacity())
	pool.apply_drain(EFFORT.transition_cost(ratings), EFFORT.max_stamina_drain_ratio(ratings))
	_expect(pool.current < pool.current_max, "transition consumes short-term stamina")
	_expect(pool.current_max < pool.base_max, "transition also erodes long-term ceiling")
	var previous: float = pool.current
	pool.regenerate(1.0, EFFORT.regeneration_rate(ratings, true))
	_expect(pool.current == previous, "active grappling cannot cancel expenditure through recovery")
	pool.regenerate(100.0, EFFORT.regeneration_rate(ratings))
	_expect(is_equal_approx(pool.current, pool.current_max), "rest fills only eroded ceiling")
	_expect(pool.current < pool.base_max, "rest cannot erase long-term fatigue")


func _test_original_round_stamina() -> void:
	## Original rules (docs/estamina_rounds.md): the ceiling wears down and only
	## part of it comes back between rounds.
	var pool: StaminaPool = StaminaPool.new(100.0)
	pool.apply_drain(10.0, 0.5)
	# 10 spent at ratio 0.9 after the spend: 10 x (1 + 0.2 x 0.9) x 0.5 = 5.9
	_expect(
		absf(pool.current_max - 94.1) < 0.2, "erosion = spent x (1 + 0.2 ratio) x technique ratio"
	)
	var empty: StaminaPool = StaminaPool.new(100.0)
	empty.current = 5.0
	empty.apply_drain(25.0, 0.0)
	_expect(is_equal_approx(empty.current_max, 80.0), "spending past zero comes out of the ceiling")
	empty.apply_drain(500.0, 0.0)
	_expect(is_equal_approx(empty.current_max, 30.0), "ceiling floor C005 = 30% of base")
	var tired: StaminaPool = StaminaPool.new(100.0)
	for _i: int in range(20):
		tired.apply_drain(5.0, 0.4)
		tired.regenerate(1.0, 5.0)
	var lost: float = 100.0 - tired.current_max
	tired.round_break(50.0, 0)
	_expect(tired.current_max < 100.0, "the round break does not restore a full tank")
	_expect(
		100.0 - tired.current_max < lost * 0.6, "the round break gives back a good part of the loss"
	)
	_expect(is_equal_approx(tired.current, tired.current_max), "reserve refills up to the ceiling")
	var later: StaminaPool = StaminaPool.new(100.0)
	later.apply_drain(60.0, 0.4)
	var early: StaminaPool = StaminaPool.new(100.0)
	early.apply_drain(60.0, 0.4)
	early.round_break(50.0, 0)
	later.round_break(50.0, 2)
	_expect(later.current_max < early.current_max, "late rounds recover less (C004)")
	_expect(
		StaminaErosion.ratio_for("59000_00", "GROUND_OPENGUARD") > StaminaErosion.DEFAULT_RATIO,
		"ground submission entries erode more (catalog 0.64)"
	)
