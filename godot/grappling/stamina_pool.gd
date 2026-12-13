class_name StaminaPool
extends RefCounted
## Two-tier grappling stamina model mirroring 0x82c79db8 and 0x82c7b748.
##
## Tracks short-term stamina (+0xf20) clamped to [0, current_max] and long-term
## max ceiling (+0xf1c) eroded by max_drain_ratio (wdat+0x28).
## Original rules (REA 27/11/2026, AGENTS.md; values from
## static_x:sys/prtb through the parameter table 0x83576fd0):
## - 0x82c79db8: ceiling loss = spent x (1 + C007 0.2 x current/ceiling) x the
##   technique's ratio; spending past zero takes the excess from the ceiling;
##   every ceiling loss accumulates in +0xfe8;
## - 0x82c79b98 / 0x82ede500: the ceiling never drops below C005 = 30% of base;
## - 0x82c7b668 (round start, from 0x82c7c128): the ceiling gets back
##   C009 = 50% of the accumulated loss, then (ceiling at the previous round
##   start - ceiling) x C001 1.3 x A x B x C (0x82ee7c20), and the short-term
##   reserve refills only up to that ceiling. What is not recovered stays lost.

## sys/prtb values (record 0, the default game mode).
const OWN_RATIO_EROSION: float = 0.2  # C007
const ROUND_REFUND_SHARE: float = 0.5  # C009
const ROUND_RECOVERY_SCALE: float = 1.3  # C001
const RECOVERY_ATTRIBUTE_PIVOT: float = 60.0  # C002[1]
const RECOVERY_ATTRIBUTE_SLOPE: float = 0.007  # C002[0]
const RECOVERY_RATIO_BASE: float = 0.3  # C003[0]
const RECOVERY_RATIO_SLOPE: float = 0.2  # C003[1]
const RECOVERY_ROUND_DECAY: float = 0.1  # C004

var base_max: float
var current_max: float
var current: float
var min_ceiling_ratio: float
var gassed_threshold: float
var exhausted_threshold: float
## +0xfe8: ceiling lost and not yet given back between rounds.
var lost_ceiling: float = 0.0
## +0xf14: ceiling at the start of the current round.
var round_start_ceiling: float


func _init(
	p_base_max: float = 100.0,
	p_min_ceiling_ratio: float = 0.30,
	p_gassed_threshold: float = 0.20,
	p_exhausted_threshold: float = 0.35
) -> void:
	base_max = maxf(p_base_max, 1.0)
	current_max = base_max
	current = base_max
	min_ceiling_ratio = clampf(p_min_ceiling_ratio, 0.05, 1.0)
	gassed_threshold = clampf(p_gassed_threshold, 0.0, 1.0)
	exhausted_threshold = clampf(p_exhausted_threshold, 0.0, 1.0)
	round_start_ceiling = base_max


func start_at_ceiling(share: float) -> void:
	## Career fight day: camp fatigue / budget travel start the bout below a full
	## ceiling (spec v1.5: 50-79 fatigue -10%, 80+ -25%, budget travel -15%).
	## Not part of the lost ceiling, so round breaks do not give it back.
	current_max = clampf(base_max * share, base_max * min_ceiling_ratio, base_max)
	current = current_max
	round_start_ceiling = current_max


func ratio() -> float:
	## Return current / current_max in [0.0, 1.0].
	if current_max <= 0.0:
		return 0.0
	return clampf(current / current_max, 0.0, 1.0)


func is_gassed(in_linear_submission: bool = false) -> bool:
	## Temporary exhaustion flag (+0x2c8c); suppressed during SUBMIT_LINEAR (0xe).
	if in_linear_submission:
		return false
	return ratio() <= gassed_threshold


func is_exhausted() -> bool:
	## Permanent max-stamina exhaustion flag (+0x2c90).
	return (current_max / base_max) <= exhausted_threshold


## Share of every cost this fighter pays (WeightEdge.stamina_scale: the heavier pays more).
var drain_scale: float = 1.0


func apply_drain(cost: float, max_drain_ratio: float = 0.0) -> void:
	## Drain short-term stamina and erode current_max when max_drain_ratio > 0
	## (0x82c79db8). Cost beyond what is left comes out of the ceiling.
	cost *= drain_scale
	if cost <= 0.0:
		return
	var before: float = current
	var overspend: float = maxf(0.0, cost - current)
	current = clampf(current - cost, 0.0, current_max)
	if overspend > 0.0:
		_lower_ceiling(overspend)
	var spent: float = before - current
	if max_drain_ratio > 0.0 and spent > 0.0:
		_lower_ceiling(spent * (1.0 + OWN_RATIO_EROSION * ratio()) * max_drain_ratio)


func _lower_ceiling(amount: float) -> void:
	## 0x82c79b98: ceiling floor = C005 30% of base; the loss accumulates (+0xfe8).
	var floor_value: float = base_max * min_ceiling_ratio
	var before: float = current_max
	current_max = clampf(current_max - amount, floor_value, base_max)
	lost_ceiling += before - current_max
	current = minf(current, current_max)


func round_break(recovery_attribute: float, rounds_done: int, freshness: float = 0.5) -> void:
	## 0x82c7b668 at the start of a round: part of the lost ceiling comes back,
	## then the short-term reserve refills only up to the ceiling.
	## recovery_attribute: the fighter's 0..100 rating read by 0x82ede318 (the
	## prototype passes cardio); freshness: the ratio 0x82ede3c0 reads (its source
	## is not decoded: 0.5 by default); rounds_done drives C004 (assumption).
	var refund: float = minf(lost_ceiling * ROUND_REFUND_SHARE, base_max - current_max)
	current_max += refund
	lost_ceiling -= refund
	var attribute: float = (
		(recovery_attribute - RECOVERY_ATTRIBUTE_PIVOT) * RECOVERY_ATTRIBUTE_SLOPE + 1.0
	)
	var ratio_factor: float = (
		clampf(freshness, 0.0, 1.0) * RECOVERY_RATIO_SLOPE + RECOVERY_RATIO_BASE
	)
	var round_factor: float = maxf(0.0, 1.0 - float(rounds_done) * RECOVERY_ROUND_DECAY)
	var recovery: float = (
		maxf(0.0, round_start_ceiling - current_max)
		* ROUND_RECOVERY_SCALE
		* attribute
		* ratio_factor
		* round_factor
	)
	var before: float = current_max
	current_max = minf(base_max, current_max + recovery)
	lost_ceiling = maxf(0.0, lost_ceiling - (current_max - before))
	current = current_max
	round_start_ceiling = current_max


func regenerate(delta_seconds: float, rate_per_second: float = 12.0) -> void:
	## Recover short-term stamina up to current_max.
	if delta_seconds <= 0.0 or rate_per_second <= 0.0:
		return
	current = minf(current + rate_per_second * delta_seconds, current_max)
