class_name SubmissionContest
extends RefCounted
## Playable no-gi chase around the recovered SUBMIT_LINEAR structure.
## The deterministic training opponent and balance weights are adaptations.

var octagon: SubmissionOctagon
var attacker: GrapplingAttributes
var defender: GrapplingAttributes
var attacker_stamina: StaminaPool
var defender_stamina: StaminaPool
var player_is_attacker: bool = true
var outcome: String = "inactive"


func _init(model: SubmissionOctagon, attack_attributes: GrapplingAttributes, defense_attributes: GrapplingAttributes, attack_pool: StaminaPool, defense_pool: StaminaPool) -> void:
	octagon = model
	attacker = attack_attributes
	defender = defense_attributes
	attacker_stamina = attack_pool
	defender_stamina = defense_pool


func begin(player_attacks: bool = true) -> void:
	## Begin against AI; pass false for defensive training with the red fighter.
	player_is_attacker = player_attacks
	outcome = "active"
	octagon.start(attacker_stamina.ratio(), defender_stamina.ratio(), attacker.submission_attack_score(attacker_stamina.ratio()), defender.submission_defense_score(defender_stamina.ratio()))


func advance(player_stick: Vector2, delta: float) -> String:
	## Spend effort, refresh scores, and simulate one tick of the chase.
	if not octagon.active or not is_finite(delta) or delta <= 0.0:
		return outcome
	_drain_effort(delta)
	octagon.update_factors(attacker_stamina.ratio(), defender_stamina.ratio(), attacker.submission_attack_score(attacker_stamina.ratio()), defender.submission_defense_score(defender_stamina.ratio()))
	var attack_stick: Vector2 = player_stick if player_is_attacker else opponent_stick(delta)
	var defense_stick: Vector2 = opponent_stick(delta) if player_is_attacker else player_stick
	outcome = octagon.step(attack_stick, defense_stick, delta)
	return outcome


func cancel() -> void:
	## Stop immediately on a voluntary release or a bout reset.
	octagon.active = false
	outcome = "cancelled"


func opponent_stick(delta: float) -> Vector2:
	## Deterministic bounded reaction, never instant knowledge of player input.
	var current: float = octagon.defender_angle_deg if player_is_attacker else octagon.attacker_angle_deg
	var target: float = octagon.attacker_angle_deg + 150.0 + sin(octagon.elapsed_seconds * 1.6) * 90.0
	var iq: float = defender.fight_iq
	if not player_is_attacker:
		target = octagon.defender_angle_deg
		iq = attacker.fight_iq
	var offset: float = wrapf(target - current, -180.0, 180.0)
	var maximum_step: float = (65.0 + iq * 0.9) * maxf(delta, 0.0)
	return Vector2.from_angle(deg_to_rad(current + clampf(offset, -maximum_step, maximum_step)))


func _drain_effort(delta: float) -> void:
	attacker_stamina.apply_drain(GrapplingEffort.submission_drain_rate(attacker, true) * delta, GrapplingEffort.max_stamina_drain_ratio(attacker))
	defender_stamina.apply_drain(GrapplingEffort.submission_drain_rate(defender, false) * delta, GrapplingEffort.max_stamina_drain_ratio(defender))
