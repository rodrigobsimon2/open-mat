class_name SubmissionContest
extends RefCounted
## Playable no-gi chase on the original SUBMIT_LINEAR math (SubmissionOctagon).
## Levels are the submission offense/defense attributes (bytes +0xdc4/+0xdc5 in
## the original). The deterministic training opponent's stick is an adaptation.

var octagon: SubmissionOctagon
var attacker: GrapplingAttributes
var defender: GrapplingAttributes
var attacker_stamina: StaminaPool
var defender_stamina: StaminaPool
var player_is_attacker: bool = true
var outcome: String = "inactive"
## RouteTags.SUB_ARM / SUB_CHOKE / SUB_LEG: CHOKE / ARM / LEG traits and IRON
## DEFENSE change the chase levels (GrapplingAttributes.contest_*_level).
var kind: String = RouteTags.SUB_ARM
## Learn to Play drills: the CPU pushes softer and reads the player worse.
var guided: bool = false
## Position the hold was locked from (SubmissionProfile.POSITION_POWER).
var from_state: String = ""
## What each side brings beyond the level, refreshed every tick.
var attack_profile: SubmissionProfile = SubmissionProfile.new()
var defense_profile: SubmissionProfile = SubmissionProfile.new()
## Stamina points per second each side is paying right now (HUD).
var attack_cost: float = 0.0
var defense_cost: float = 0.0
## Player arc angles of the last frames, oldest first (CPU reaction delay).
var _player_angles: Array[float] = []
var _cpu_clock: float = 0.0


func _init(
	model: SubmissionOctagon,
	attack_attributes: GrapplingAttributes,
	defense_attributes: GrapplingAttributes,
	attack_pool: StaminaPool,
	defense_pool: StaminaPool,
	hold_kind: String = RouteTags.SUB_ARM
) -> void:
	octagon = model
	octagon.player_feel = true  # operator 01/12/2026 adaptations (SubmissionOctagon)
	kind = hold_kind
	attacker = attack_attributes
	defender = defense_attributes
	attacker_stamina = attack_pool
	defender_stamina = defense_pool


func begin(player_attacks: bool = true, carry: float = 0.0) -> void:
	## Begin against AI; pass false for defensive training with the red fighter.
	## `carry`: meter points kept from the previous hold (CHAIN ATTACKER).
	player_is_attacker = player_attacks
	outcome = "active"
	_player_angles.clear()
	_cpu_clock = 0.0
	octagon.start(
		attacker_stamina.ratio(), defender_stamina.ratio(), attack_level(), defense_level()
	)
	refresh_profiles()
	if carry > 0.0:
		octagon.attack_total = carry
		octagon.meter = float(int(carry))


func attack_level() -> float:
	return attacker.contest_attack_level(kind)


func defense_level() -> float:
	return defender.contest_defense_level(kind)


func advance(player_stick: Vector2, delta: float) -> String:
	## Spend effort, refresh scores, and simulate one tick of the chase.
	if not octagon.active or not is_finite(delta) or delta <= 0.0:
		return outcome
	_cpu_clock += delta
	var attack_stick: Vector2 = player_stick if player_is_attacker else opponent_stick(delta)
	var defense_stick: Vector2 = opponent_stick(delta) if player_is_attacker else player_stick
	refresh_profiles()
	_drain_effort(delta, attack_stick, defense_stick)
	octagon.update_factors(
		attacker_stamina.ratio(), defender_stamina.ratio(), attack_level(), defense_level()
	)
	octagon.attacker_assist = (
		SubmissionOctagon.assist_for(attack_level(), attacker_stamina.ratio())
		if player_is_attacker
		else 0.0
	)
	octagon.defender_assist = (
		0.0
		if player_is_attacker
		else SubmissionOctagon.assist_for(defense_level(), defender_stamina.ratio())
	)
	outcome = octagon.step(attack_stick, defense_stick, delta)
	return outcome


func refresh_profiles() -> void:
	## Ratings, both stamina tiers, traits and the position, for both sides.
	attack_profile = SubmissionProfile.build(
		attacker, defender, attacker_stamina, true, kind, from_state
	)
	defense_profile = SubmissionProfile.build(
		defender, attacker, defender_stamina, false, kind, from_state
	)
	octagon.apply_profiles(attack_profile, defense_profile)


func player_profile() -> SubmissionProfile:
	return attack_profile if player_is_attacker else defense_profile


func player_cost() -> float:
	return attack_cost if player_is_attacker else defense_cost


func cancel() -> void:
	## Stop immediately on a voluntary release or a bout reset.
	octagon.active = false
	outcome = "cancelled"


func opponent_stick(_delta: float) -> Vector2:
	## The CPU sees the player's arc `reaction_frames()` late (original
	## ReactSway(4): 4 x ((100 - fight IQ) / 100 + 1) frames, GrdAction.lua) and
	## pushes RS away from it when defending, at it when attacking. How the
	## original CPU drives RS in the minigame is not decoded; only the delay is.
	## Adaptation (operator 03/12/2026, "nunca consigo finalizar / escapar"): it
	## pushes as hard as its rating and stamina allow (cpu_tilt) and misreads by
	## up to cpu_misread_deg, so the chase is winnable from both sides.
	var seen: float = _seen_player_angle()
	var misread: float = sin(_cpu_clock * 2.3) * cpu_misread_deg()
	var aim: float = seen + (180.0 if player_is_attacker else 0.0) + misread
	return Vector2.from_angle(deg_to_rad(aim)) * cpu_tilt()


func cpu_tilt() -> float:
	## How far the CPU pushes RS: its level and stamina, softer in drills.
	## Example: defending at level 50, full stamina -> 0.725 (79% bar speed);
	## attacking pushes 0.1 harder.
	var level: float = defense_level() if player_is_attacker else attack_level()
	var pool: StaminaPool = defender_stamina if player_is_attacker else attacker_stamina
	var base: float = 0.55 if player_is_attacker else 0.65
	var tilt: float = base + 0.35 * clampf(level / 100.0, 0.0, 1.0) * pool.ratio()
	return tilt * (0.8 if guided else 1.0)


func cpu_misread_deg() -> float:
	## Aim wobble; a low fight IQ reads the player worse. Example: IQ 50 -> 20.
	var cpu: GrapplingAttributes = defender if player_is_attacker else attacker
	return 40.0 * (1.0 - clampf(cpu.fight_iq / 100.0, 0.0, 1.0)) + (25.0 if guided else 0.0)


func reaction_frames() -> int:
	## ReactSway(4) of the CPU side. Example: fight IQ 50 -> 6 frames.
	var cpu: GrapplingAttributes = defender if player_is_attacker else attacker
	return roundi(4.0 * ((100.0 - cpu.fight_iq) / 100.0 + 1.0))


func _seen_player_angle() -> float:
	var player_angle: float = (
		octagon.attacker_angle_deg if player_is_attacker else octagon.defender_angle_deg
	)
	_player_angles.append(player_angle)
	var keep: int = reaction_frames() + 1
	while _player_angles.size() > keep:
		_player_angles.remove_at(0)
	return _player_angles[0]


func _drain_effort(delta: float, attack_stick: Vector2, defense_stick: Vector2) -> void:
	## Effort follows the push: steering hard, a stronger rival and a long hold
	## all cost more (SubmissionProfile.effort / push_cost).
	attack_cost = _cost_rate(attacker, attack_profile, attack_stick, true)
	defense_cost = _cost_rate(defender, defense_profile, defense_stick, false)
	attacker_stamina.apply_drain(
		attack_cost * delta, GrapplingEffort.max_stamina_drain_ratio(attacker)
	)
	defender_stamina.apply_drain(
		defense_cost * delta, GrapplingEffort.max_stamina_drain_ratio(defender)
	)


func _cost_rate(
	fighter: GrapplingAttributes, profile: SubmissionProfile, stick: Vector2, attacking: bool
) -> float:
	var tilt: float = clampf(
		inverse_lerp(SubmissionOctagon.FEEL_DEADZONE, SubmissionOctagon.FEEL_FULL_TILT, stick.length()),
		0.0,
		1.0
	)
	return (
		GrapplingEffort.submission_drain_rate(fighter, attacking)
		* profile.effort
		* SubmissionProfile.push_cost(tilt, octagon.elapsed_seconds)
	)
