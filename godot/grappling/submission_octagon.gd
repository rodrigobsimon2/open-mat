class_name SubmissionOctagon
extends RefCounted
## Reconstructed structure: REA 0x82cf5420 (RS/deadzone), 0x82cf5d50
## (fractional overlap), 0x82cf5b58 (shrinking arc), 0x82cf3450 (endpoints),
## 0x82e32408 (20 stages). Rates/widths below are prototype tuning: original
## runtime-loaded coefficients are not established statically.

const STICK_DEADZONE: float = 0.7
const METER_LIMIT: float = 100.0
const SMOOTH_FRAMES: float = 10.0
const MIN_ATTACK_WIDTH_DEG: float = 20.0

var attacker_angle_deg: float = 0.0
var defender_angle_deg: float = 180.0
var attacker_bar_width_deg: float = 60.0
var defender_bar_width_deg: float = 45.0
var meter: float = 0.0
var smoothed_progress: float = 0.0
var active: bool = false
var elapsed_seconds: float = 0.0
var attack_rate: float = 42.0
var escape_rate: float = 32.0
var shrink_rate: float = 3.0


func start(attacker_stamina: float, defender_stamina: float, attack_score: float = 0.5, defense_score: float = 0.5) -> void:
	## Start a chase; normalized attribute scores, e.g. start(0.8, 0.5, 0.65, 0.4).
	attacker_angle_deg = 0.0
	defender_angle_deg = 180.0
	var skill_gap: float = clampf(attack_score - defense_score, -1.0, 1.0)
	attacker_bar_width_deg = clampf(45.0 + attacker_stamina * 35.0 + (1.0 - defender_stamina) * 20.0 + skill_gap * 25.0, 25.0, 120.0)
	defender_bar_width_deg = clampf(35.0 + defender_stamina * 35.0 - skill_gap * 15.0, 20.0, 90.0)
	meter = 0.0
	smoothed_progress = 0.0
	elapsed_seconds = 0.0
	active = true
	update_factors(attacker_stamina, defender_stamina, attack_score, defense_score)


func update_factors(attacker_stamina: float, defender_stamina: float, attack_score: float, defense_score: float) -> void:
	## Refresh pressure as stamina is spent, preserving meter and current arcs.
	attack_rate = 28.0 + 20.0 * clampf(attack_score, 0.0, 1.0) + 8.0 * clampf(attacker_stamina, 0.0, 1.0)
	escape_rate = 24.0 + 16.0 * clampf(defense_score, 0.0, 1.0) + 8.0 * clampf(defender_stamina, 0.0, 1.0)
	shrink_rate = 2.0 + 2.0 * clampf(defense_score, 0.0, 1.0)


func step(attacker_stick: Vector2, defender_stick: Vector2, delta_seconds: float) -> String:
	## Chase/escape with RS; returns active, tapout, escape, or inactive.
	if not active:
		return "inactive"
	if not is_finite(delta_seconds) or delta_seconds <= 0.0:
		return "active"
	attacker_angle_deg = _stick_to_angle_deg(attacker_stick, attacker_angle_deg)
	defender_angle_deg = _stick_to_angle_deg(defender_stick, defender_angle_deg)
	elapsed_seconds += delta_seconds
	attacker_bar_width_deg = maxf(MIN_ATTACK_WIDTH_DEG, attacker_bar_width_deg - shrink_rate * delta_seconds)
	var fraction: float = overlap_fraction()
	meter = clampf(meter + (attack_rate * fraction - escape_rate * (1.0 - fraction)) * delta_seconds, -METER_LIMIT, METER_LIMIT)
	var smoothing: float = 1.0 - pow(1.0 - 1.0 / SMOOTH_FRAMES, delta_seconds * 60.0)
	smoothed_progress = lerpf(smoothed_progress, meter / METER_LIMIT, smoothing)
	if absf(meter) < METER_LIMIT:
		return "active"
	active = false
	smoothed_progress = meter / METER_LIMIT
	return "tapout" if meter >= METER_LIMIT else "escape"


func overlap_fraction() -> float:
	## Shared arc length divided by smaller width (0x82cf5d50).
	var smaller_width: float = minf(attacker_bar_width_deg, defender_bar_width_deg)
	if smaller_width <= 0.0:
		return 0.0
	var distance: float = absf(wrapf(attacker_angle_deg - defender_angle_deg, -180.0, 180.0))
	var start: float = maxf(-attacker_bar_width_deg * 0.5, distance - defender_bar_width_deg * 0.5)
	var finish: float = minf(attacker_bar_width_deg * 0.5, distance + defender_bar_width_deg * 0.5)
	return clampf((finish - start) / smaller_width, 0.0, 1.0)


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
