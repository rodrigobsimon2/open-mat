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
## Player arc angles of the last frames, oldest first (CPU reaction delay).
var _player_angles: Array[float] = []


func _init(model: SubmissionOctagon, attack_attributes: GrapplingAttributes, defense_attributes: GrapplingAttributes, attack_pool: StaminaPool, defense_pool: StaminaPool, hold_kind: String = RouteTags.SUB_ARM) -> void:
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
	octagon.start(attacker_stamina.ratio(), defender_stamina.ratio(), attack_level(), defense_level())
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
	_drain_effort(delta)
	octagon.update_factors(attacker_stamina.ratio(), defender_stamina.ratio(), attack_level(), defense_level())
	var attack_stick: Vector2 = player_stick if player_is_attacker else opponent_stick(delta)
	var defense_stick: Vector2 = opponent_stick(delta) if player_is_attacker else player_stick
	outcome = octagon.step(attack_stick, defense_stick, delta)
	return outcome


func cancel() -> void:
	## Stop immediately on a voluntary release or a bout reset.
	octagon.active = false
	outcome = "cancelled"


func opponent_stick(_delta: float) -> Vector2:
	## The CPU sees the player's arc `reaction_frames()` late (original
	## ReactSway(4): 4 x ((100 - fight IQ) / 100 + 1) frames, GrdAction.lua) and
	## pushes RS away from it when defending, at it when attacking. How the
	## original CPU drives RS in the minigame is not decoded; only the delay is.
	var seen: float = _seen_player_angle()
	if player_is_attacker:
		return Vector2.from_angle(deg_to_rad(seen + 180.0))
	return Vector2.from_angle(deg_to_rad(seen))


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


func _drain_effort(delta: float) -> void:
	attacker_stamina.apply_drain(GrapplingEffort.submission_drain_rate(attacker, true) * delta, GrapplingEffort.max_stamina_drain_ratio(attacker))
	defender_stamina.apply_drain(GrapplingEffort.submission_drain_rate(defender, false) * delta, GrapplingEffort.max_stamina_drain_ratio(defender))
