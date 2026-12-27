class_name SubmissionOctagon
extends RefCounted
## SUBMIT_LINEAR chase ported from the original (REA/Ghidra, Xenon; recortes
## sub_octagon_math_probe, submission_octagon_probe, sub_meter_announce_probe,
## sub_meter2_probe; godot/arena/AGENTS.md "Finalizações").
## Every tuning value is the original sys/prtb parameter copied by the loader
## 0x82edc01c into the globals 0x8333b7xx/0x8333b9xx (key[sub] noted beside it):
## - 0x82cf4810 start: bar angles, widths and per-frame gains;
## - 0x82e341e8 per frame: attacker arc shrink (0x82cf5b58), bar motion
##   (0x82cf55f0 attacker, 0x82cf58c0 defender, 0x82cf7bd8 defender speed);
## - 0x82cf7898 / 0x82cf79f8 meter accumulators, 0x82cf45c0 meter = sum of the
##   attacker's minus the defender's, clamped to +-100 (0x82cf3450).
## Levels are 0..100 attributes: the attacker's submission offense (byte +0xdc4)
## and the defender's submission defense (+0xdc5 / 0x82ee6308). Per-technique
## coefficients from the runtime table 0x83576fd8 (0x82cf35d8, field 0x1f) and the
## opening bias of 0x82cf3ff8 are not decoded and count as 0.
## Adaptations (operator 01/12/2026: "estou sendo finalizado muito fácil mesmo
## sendo guard player, a barrinha gira muito devagar, se estiver na ponta o
## tempo deve correr mais devagar"): the caught slowdown grows with how deep
## the arcs overlap and the defense gap may soften it down to CAUGHT_SLOW_MIN;
## the meter gain grows with the square of the overlap and the elapsed-time
## term only counts in proportion to it, so a tip contact barely moves it.
## Only the playable chase turns them on (`player_feel`, SubmissionContest):
## BoutSim keeps the original math its ~45% finish calibration rests on
## (sim_matchups 01/12/2026: 42% submissions before, 18% with them on).

const FRAME_RATE: float = 60.0
const STICK_DEADZONE: float = 0.7  ## 0x8333b824
const METER_LIMIT: float = 100.0
const SMOOTH_FRAMES: float = 10.0
const ATTACKER_START_DEG: float = 270.0  ## N418[0]
const DEFENDER_START_DEG: float = 90.0  ## N418[1]
const DEFENDER_WIDTH_DEG: float = 75.0  ## N415[0]
const ATTACK_WIDTH_RANK: float = 10.0  ## N425[2] x technique rank (1 when unset)
const ATTACK_WIDTH_OWN_STAMINA: float = 70.0  ## N425[0]
const ATTACK_WIDTH_TARGET_FATIGUE: float = 60.0  ## N425[3]
const ATTACK_WIDTH_LEVEL_GAP: float = 1.5  ## N425[1]
const MIN_START_WIDTH_DEG: float = 80.0  ## N425[4]
const MAX_ATTACK_WIDTH_DEG: float = 130.0  ## N425[5]
const MIN_ATTACK_WIDTH_DEG: float = 13.0  ## N426[3]
const SHRINK_DEG_PER_FRAME: float = 0.123  ## N426[0]; N426[1] 0.12 when the defender is empty
const SHRINK_EMPTY_DEG_PER_FRAME: float = 0.12
## The chaser runs out (operator 06/12/2026, playing the original: "o
## perseguidor esgota até se estiver em cima do alvo"): once the attacker's
## arc is down to MIN_ATTACK_WIDTH_DEG, 0x82cf5b58 drains the octagon's +0x74
## by the frame time, and 0x82e341e8 ends the hold when 0x82cf35b8 finds it at
## 0, whatever the overlap. Start value N426[4] = 10 (0x8333b990, set by
## 0x82cf4810; sys/prtb, int).
const HOLD_SECONDS_AT_MIN: float = 10.0
## Playable chase only (prototype values): below this share of the smaller arc
## the contact is a graze, and the defender recovers at this share of the rate.
const GRAZE_OVERLAP: float = 0.20
const GRAZE_REGAIN: float = 0.5
const ATTACK_SPEED_BASE: float = 1.75  ## N419[0], degrees per frame
const ATTACK_SPEED_STAMINA: float = 0.6  ## N419[1]
const ATTACK_SPEED_LEVEL: float = 0.006  ## N419[2]
const ATTACK_SPEED_NARROW: float = 0.55  ## N419[6] at <= 80 deg
const ATTACK_SPEED_WIDE: float = -0.1  ## N419[5] at 130 deg
const ATTACK_ACCEL_FRAMES: float = 30.0  ## N429[0]
const ATTACK_ACCEL_MIN_WIDTH: float = 16.0  ## N429[1]
const DEFEND_SPEED_BASE: float = 2.15  ## N420[0]
const DEFEND_SPEED_STAMINA: float = 0.65  ## N420[1]
const DEFEND_SPEED_LEVEL: float = 0.008  ## N420[2]
const DEFEND_ACCEL_FRAMES: float = 10.0  ## N430[0]
const CAUGHT_OVERLAP: float = 0.05  ## N433[5] %
const CAUGHT_SLOW: float = -1.7  ## N433[0] and N433[3]
const CAUGHT_SLOW_MAX: float = -1.85  ## N433[4]
const CAUGHT_SLOW_MIN: float = -1.1  ## adaptation: the original clamps at -1.7
const CAUGHT_FULL_OVERLAP: float = 0.6  ## adaptation: full slowdown from 60% overlap
const CAUGHT_SLOW_LEVEL_GAP: float = -0.01  ## N433[1]
const CAUGHT_SLOW_RANK: float = -0.05  ## N433[2]
const CAUGHT_GRACE_FRAMES: float = 40.0  ## N433[6]
const CAUGHT_RECOVERY: float = 0.0125  ## N433[7] per frame after the grace
const GAIN_MIN: float = 0.01  ## N416[0]
const GAIN_MAX: float = 0.17  ## N416[1]
const GAIN_PER_ELAPSED_FRAME: float = 0.0002  ## N416[2]
const GAIN_BASE: float = 1.05  ## N405[0] (param 0x293)
const GAIN_LEVEL: float = 0.012  ## N405[2] (param 0x295)
const REGAIN_MIN: float = 0.175  ## N417[0]
const REGAIN_MAX: float = 0.21  ## N417[1]
const REGAIN_RAMP_FRAMES: float = 40.0  ## N417[2]
const REGAIN_BASE: float = 1.0  ## N405[1] (param 0x294)
const REGAIN_LEVEL: float = 0.012  ## N405[3] (param 0x296)
## Playable feel (operator 03/12/2026, "balanço entre velocidade e ajuste, tipo
## arremesso no NBA 2K"): stick tilt sets the bar speed, so a full push chases
## and a light push fine-tunes; the player's own ratings and stamina pull the
## bar a little toward (attack) or away from (defense) the other arc.
const FEEL_DEADZONE: float = 0.3
const FEEL_FULL_TILT: float = 0.95
const FEEL_MIN_SPEED: float = 0.4
const ASSIST_MAX_DEG: float = 0.6  ## per frame at level 100 and full stamina
const DIR_NEGATIVE: int = 0
const DIR_POSITIVE: int = 1
const DIR_NONE: int = 3

var attacker_angle_deg: float = ATTACKER_START_DEG
var defender_angle_deg: float = DEFENDER_START_DEG
var attacker_bar_width_deg: float = MAX_ATTACK_WIDTH_DEG
var defender_bar_width_deg: float = DEFENDER_WIDTH_DEG
var meter: float = 0.0
var smoothed_progress: float = 0.0
var active: bool = false
var elapsed_seconds: float = 0.0
var attacker_stamina: float = 1.0
var defender_stamina: float = 1.0
var attacker_level: float = 50.0
var defender_level: float = 50.0
var technique_rank: float = 1.0
## Seconds the attacker still has once his arc is at its narrowest (+0x74).
var hold_seconds_left: float = HOLD_SECONDS_AT_MIN
## Arc width at the start, for attacker_reserve().
var start_width_deg: float = MAX_ATTACK_WIDTH_DEG
## Operator adaptations on (tip contact, depth-scaled slowdown); see header.
var player_feel: bool = false
## Degrees per frame the player's bar is pulled while the arcs touch (player_feel).
var attacker_assist: float = 0.0
var defender_assist: float = 0.0
## SubmissionProfile multipliers of the playable chase (1.0 = original math):
## arc speed and meter speed of each side, and the attacker's arc shrink.
var attacker_cursor: float = 1.0
var defender_cursor: float = 1.0
var attacker_power: float = 1.0
var defender_power: float = 1.0
var attacker_grip: float = 1.0
var attack_total: float = 0.0
var defense_total: float = 0.0
var _attacker: BarMotion = BarMotion.new()
var _defender: BarMotion = BarMotion.new()
var _frame_debt: float = 0.0
var _elapsed_frames: float = 0.0
var _caught_frames: float = 0.0
var _free_frames: float = 0.0
var _slow: float = 0.0


class BarMotion:
	extends RefCounted
	## Velocity state of one bar (0x82cf55f0 / 0x82cf58c0).
	var velocity: float = 0.0
	var direction: int = DIR_NONE
	var same_direction_frames: float = 0.0


func start(
	attacker_ratio: float,
	defender_ratio: float,
	attack_level: float = 50.0,
	defense_level: float = 50.0
) -> void:
	## Opens a chase (0x82cf4810). Ratios are stamina current/ceiling, levels
	## 0..100. Example: start(0.9, 0.4, 80.0, 60.0) -> attacker arc 128 deg.
	update_factors(attacker_ratio, defender_ratio, attack_level, defense_level)
	attacker_angle_deg = ATTACKER_START_DEG
	defender_angle_deg = DEFENDER_START_DEG
	attacker_bar_width_deg = start_attack_width(
		attacker_stamina, defender_stamina, attacker_level, defender_level, technique_rank
	)
	start_width_deg = attacker_bar_width_deg
	hold_seconds_left = HOLD_SECONDS_AT_MIN
	defender_bar_width_deg = DEFENDER_WIDTH_DEG
	meter = 0.0
	smoothed_progress = 0.0
	elapsed_seconds = 0.0
	attack_total = 0.0
	defense_total = 0.0
	_attacker = BarMotion.new()
	_defender = BarMotion.new()
	_frame_debt = 0.0
	_elapsed_frames = 0.0
	_caught_frames = 0.0
	_free_frames = 0.0
	_slow = 0.0
	apply_profiles(null, null)
	active = true


static func start_attack_width(
	attacker_ratio: float,
	defender_ratio: float,
	attack_level: float,
	defense_level: float,
	rank: float = 1.0
) -> float:
	## 0x82cf4810: N425 terms, clamped to [80, 130] degrees.
	## Example: start_attack_width(1.0, 1.0, 50.0, 50.0) -> 80.0
	var width: float = (
		ATTACK_WIDTH_RANK * rank
		+ attacker_ratio * ATTACK_WIDTH_OWN_STAMINA
		+ (1.0 - defender_ratio) * ATTACK_WIDTH_TARGET_FATIGUE
		+ (attack_level - defense_level) * ATTACK_WIDTH_LEVEL_GAP
	)
	return clampf(width, MIN_START_WIDTH_DEG, MAX_ATTACK_WIDTH_DEG)


func update_factors(
	attacker_ratio: float, defender_ratio: float, attack_level: float, defense_level: float
) -> void:
	## Refresh the live inputs each tick; arcs and meter are kept.
	attacker_stamina = clampf(attacker_ratio, 0.0, 1.0)
	defender_stamina = clampf(defender_ratio, 0.0, 1.0)
	attacker_level = clampf(attack_level, 0.0, 100.0)
	defender_level = clampf(defense_level, 0.0, 100.0)


func apply_profiles(attack: SubmissionProfile, defense: SubmissionProfile) -> void:
	## Playable chase only; null keeps the original math (BoutSim).
	attacker_cursor = attack.cursor if attack != null else 1.0
	attacker_power = attack.power if attack != null else 1.0
	attacker_grip = attack.grip if attack != null else 1.0
	defender_cursor = defense.cursor if defense != null else 1.0
	defender_power = defense.power if defense != null else 1.0


func step(attacker_stick: Vector2, defender_stick: Vector2, delta_seconds: float) -> String:
	## Advance whole 60 Hz frames; returns active, tapout, escape or inactive.
	if not active:
		return "inactive"
	if not is_finite(delta_seconds) or delta_seconds <= 0.0:
		return "active"
	elapsed_seconds += delta_seconds
	_frame_debt += delta_seconds * FRAME_RATE
	while _frame_debt >= 1.0 - 0.000001 and active:
		_frame_debt -= 1.0
		_tick(attacker_stick, defender_stick)
	var smoothing: float = 1.0 - pow(1.0 - 1.0 / SMOOTH_FRAMES, delta_seconds * FRAME_RATE)
	smoothed_progress = lerpf(smoothed_progress, meter / METER_LIMIT, smoothing)
	if active:
		return "active"
	smoothed_progress = meter / METER_LIMIT
	return "tapout" if meter >= METER_LIMIT else "escape"


func _tick(attacker_stick: Vector2, defender_stick: Vector2) -> void:
	_elapsed_frames += 1.0
	var shrink: float = (
		SHRINK_DEG_PER_FRAME if defender_stamina > 0.0 else SHRINK_EMPTY_DEG_PER_FRAME
	)
	attacker_bar_width_deg = maxf(
		MIN_ATTACK_WIDTH_DEG, attacker_bar_width_deg - shrink * attacker_grip
	)
	if attacker_bar_width_deg <= MIN_ATTACK_WIDTH_DEG:
		hold_seconds_left = maxf(0.0, hold_seconds_left - 1.0 / FRAME_RATE)
	var deadzone: float = FEEL_DEADZONE if player_feel else STICK_DEADZONE
	attacker_angle_deg = _move_bar(
		_attacker,
		attacker_angle_deg,
		attacker_stick,
		attacker_speed() * tilt_scale(attacker_stick) * attacker_cursor,
		attacker_accel_frames(),
		ATTACK_ACCEL_FRAMES,
		deadzone
	)
	_slow = _caught_slow()
	defender_angle_deg = _move_bar(
		_defender,
		defender_angle_deg,
		defender_stick,
		defender_speed() * tilt_scale(defender_stick) * defender_cursor,
		DEFEND_ACCEL_FRAMES,
		DEFEND_ACCEL_FRAMES,
		deadzone
	)
	if player_feel and overlap_fraction() > 0.0:
		var gap: float = wrapf(defender_angle_deg - attacker_angle_deg, -180.0, 180.0)
		attacker_angle_deg = fposmod(
			attacker_angle_deg + clampf(gap, -attacker_assist, attacker_assist), 360.0
		)
		defender_angle_deg = fposmod(
			defender_angle_deg + (defender_assist if gap >= 0.0 else -defender_assist), 360.0
		)
	_accumulate(overlap_fraction())
	meter = clampf(float(int(attack_total - defense_total)), -METER_LIMIT, METER_LIMIT)
	if absf(meter) >= METER_LIMIT or hold_seconds_left <= 0.0:
		active = false


func attacker_reserve() -> float:
	## What the chaser has left, 1 at the start and 0 when the hold runs out:
	## the first half is the arc shrinking to its minimum, the second the
	## HOLD_SECONDS_AT_MIN that follow. Example: attacker_reserve() -> 0.5 at the minimum.
	var span: float = maxf(start_width_deg - MIN_ATTACK_WIDTH_DEG, 0.001)
	var arc: float = clampf((attacker_bar_width_deg - MIN_ATTACK_WIDTH_DEG) / span, 0.0, 1.0)
	return 0.5 * arc + 0.5 * hold_seconds_left / HOLD_SECONDS_AT_MIN


func tilt_scale(stick: Vector2) -> float:
	## Speed share for this stick tilt; 1.0 outside the playable feel.
	## Example: tilt_scale(Vector2(0.5, 0)) -> 0.59 with player_feel.
	if not player_feel:
		return 1.0
	var tilt: float = clampf(inverse_lerp(FEEL_DEADZONE, FEEL_FULL_TILT, stick.length()), 0.0, 1.0)
	return lerpf(FEEL_MIN_SPEED, 1.0, tilt)


static func assist_for(level: float, stamina_ratio: float) -> float:
	## Player aim help per frame. Example: assist_for(100.0, 1.0) -> 0.6.
	return ASSIST_MAX_DEG * clampf(level / 100.0, 0.0, 1.0) * clampf(stamina_ratio, 0.0, 1.0)


func attacker_speed() -> float:
	## 0x82cf5b58: degrees per frame; a wide arc moves slower.
	var wide: float = clampf(
		(
			(attacker_bar_width_deg - MIN_START_WIDTH_DEG)
			/ (MAX_ATTACK_WIDTH_DEG - MIN_START_WIDTH_DEG)
		),
		0.0,
		1.0
	)
	return (
		ATTACK_SPEED_BASE
		+ attacker_stamina * ATTACK_SPEED_STAMINA
		+ attacker_level * ATTACK_SPEED_LEVEL
		+ lerpf(ATTACK_SPEED_NARROW, ATTACK_SPEED_WIDE, wide)
	)


func attacker_accel_frames() -> float:
	## 0x82cf55f0: reversal sluggishness grows with the arc (0 = instant).
	var frames: float = (
		(attacker_bar_width_deg - ATTACK_ACCEL_MIN_WIDTH)
		/ (MAX_ATTACK_WIDTH_DEG - ATTACK_ACCEL_MIN_WIDTH)
		* ATTACK_ACCEL_FRAMES
	)
	return frames if frames >= 1.0 else 0.0


func defender_speed() -> float:
	## 0x82cf7bd8: fresher and better defenders move faster; caught, much slower.
	var speed: float = (
		DEFEND_SPEED_BASE
		+ defender_stamina * DEFEND_SPEED_STAMINA
		+ defender_level * DEFEND_SPEED_LEVEL
		+ _slow
	)
	return maxf(0.0, speed)


func _caught_slow() -> float:
	var fraction: float = overlap_fraction()
	if fraction <= CAUGHT_OVERLAP:
		_caught_frames = 0.0
		return 0.0
	var slow: float = (
		CAUGHT_SLOW
		+ (attacker_level - defender_level) * CAUGHT_SLOW_LEVEL_GAP
		+ CAUGHT_SLOW_RANK * technique_rank
	)
	if player_feel:
		slow = clampf(slow, CAUGHT_SLOW_MAX, CAUGHT_SLOW_MIN) * caught_depth(fraction)
	else:
		slow = clampf(slow, CAUGHT_SLOW_MAX, CAUGHT_SLOW)
	if _caught_frames > CAUGHT_GRACE_FRAMES:
		slow = minf(0.0, CAUGHT_RECOVERY * (_caught_frames - CAUGHT_GRACE_FRAMES) + slow)
	_caught_frames += 1.0
	return slow


static func caught_depth(fraction: float) -> float:
	## Share of the caught slowdown at this overlap: 0 at the tip, 1 from
	## CAUGHT_FULL_OVERLAP. Example: caught_depth(0.6) -> 1.0.
	return clampf(inverse_lerp(CAUGHT_OVERLAP, CAUGHT_FULL_OVERLAP, fraction), 0.0, 1.0)


static func overlap_gain(fraction: float) -> float:
	## 0x82cf7898 gain factor, squared on the overlap (adaptation): a tip
	## contact feeds the meter far less. Example: overlap_gain(1.0) -> 0.17.
	return GAIN_MIN + (GAIN_MAX - GAIN_MIN) * fraction * fraction


func grip_threshold() -> float:
	## Overlap the attacker needs before the hold counts. The original (and the
	## CPU-vs-CPU sim) count any contact; in the playable chase a tip contact
	## kept the attacker alive, since it froze the defender's recovery over more
	## than half the circle (operator 04/12/2026: "mesmo ele pegando na pontinha
	## continua vivo"). Example: grip_threshold() -> 0.2 with player_feel.
	return GRAZE_OVERLAP if player_feel else 0.0


func _accumulate(fraction: float) -> void:
	## 0x82cf7898 while the arcs overlap, 0x82cf79f8 while they are apart.
	if fraction > grip_threshold():
		_free_frames = 0.0
		var gain: float = (
			overlap_gain(fraction) if player_feel else GAIN_MIN + (GAIN_MAX - GAIN_MIN) * fraction
		)
		var elapsed: float = (
			_elapsed_frames * GAIN_PER_ELAPSED_FRAME * (fraction if player_feel else 1.0)
		)
		attack_total += (
			(GAIN_BASE * gain + elapsed + attacker_level * GAIN_LEVEL * gain) * attacker_power
		)
		return
	var regain: float = REGAIN_MIN + (REGAIN_MAX - REGAIN_MIN) * (_free_frames / REGAIN_RAMP_FRAMES)
	# A graze (some contact, below the threshold) only slows the defender down.
	var share: float = GRAZE_REGAIN if fraction > 0.0 else 1.0
	defense_total += (
		(REGAIN_BASE * regain + defender_level * REGAIN_LEVEL * regain) * defender_power * share
	)
	_free_frames = minf(_free_frames + share, REGAIN_RAMP_FRAMES)


static func _move_bar(
	bar: BarMotion,
	angle: float,
	stick: Vector2,
	speed: float,
	accel_frames: float,
	snap_frames: float,
	deadzone: float = STICK_DEADZONE
) -> float:
	## 0x82cf55f0 / 0x82cf58c0: chase the stick angle; reversing decelerates over
	## `accel_frames`; after `snap_frames` in one direction the bar may overshoot.
	var target: float = fposmod(rad_to_deg(atan2(stick.y, stick.x)), 360.0)
	var offset: float = wrapf(target - angle, -180.0, 180.0)
	var step: float = speed / accel_frames if accel_frames > 0.0 else INF
	if stick.length() + 0.000001 < deadzone:
		bar.velocity = (
			0.0 if absf(bar.velocity) <= step else bar.velocity - signf(bar.velocity) * step
		)
	elif offset > 0.0:
		var keep: bool = accel_frames == 0.0 or bar.direction == DIR_POSITIVE
		bar.velocity = speed if keep else bar.velocity + step
	elif offset < 0.0:
		var keep_back: bool = accel_frames == 0.0 or bar.direction == DIR_NEGATIVE
		bar.velocity = -speed if keep_back else bar.velocity - step
	var previous: int = bar.direction
	bar.direction = (
		DIR_NONE if bar.velocity == 0.0 else (DIR_POSITIVE if bar.velocity > 0.0 else DIR_NEGATIVE)
	)
	bar.same_direction_frames = (
		bar.same_direction_frames + 1.0 if previous == bar.direction else 0.0
	)
	var may_snap: bool = (
		accel_frames == 0.0 or bar.direction == DIR_NONE or bar.same_direction_frames <= snap_frames
	)
	var overshoots: bool = (
		(offset > 0.0 and offset < bar.velocity) or (offset < 0.0 and bar.velocity < offset)
	)
	if may_snap and overshoots:
		bar.velocity = 0.0
		bar.direction = DIR_NONE
		return target
	return fposmod(angle + bar.velocity, 360.0)


func overlap_fraction() -> float:
	## Shared arc length divided by smaller width (0x82cf5d50).
	var smaller_width: float = minf(attacker_bar_width_deg, defender_bar_width_deg)
	if smaller_width <= 0.0:
		return 0.0
	var distance: float = absf(wrapf(attacker_angle_deg - defender_angle_deg, -180.0, 180.0))
	var start_deg: float = maxf(
		-attacker_bar_width_deg * 0.5, distance - defender_bar_width_deg * 0.5
	)
	var finish: float = minf(attacker_bar_width_deg * 0.5, distance + defender_bar_width_deg * 0.5)
	return clampf((finish - start_deg) / smaller_width, 0.0, 1.0)


func is_overlapping() -> bool:
	## Touching endpoints gives no positive overlap.
	return overlap_fraction() > 0.0


func linear_stage_index() -> int:
	## Map smoothed progress to original stages 00..19 (0x82e32408).
	return clampi(int(smoothed_progress * 10.0 + 10.0), 0, 19)


static func _stick_to_angle_deg(stick: Vector2, fallback_deg: float) -> float:
	if stick.length() + 0.000001 < STICK_DEADZONE:
		return fallback_deg
	return fposmod(rad_to_deg(atan2(stick.y, stick.x)), 360.0)
