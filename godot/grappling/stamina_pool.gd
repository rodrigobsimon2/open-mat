class_name StaminaPool
extends RefCounted
## Two-tier grappling stamina model mirroring 0x82c79db8 and 0x82c7b748.
##
## Tracks short-term stamina (+0xf20) clamped to [0, current_max] and long-term
## max ceiling (+0xf1c) eroded by max_drain_ratio (wdat+0x28).

var base_max: float
var current_max: float
var current: float
var min_ceiling_ratio: float
var gassed_threshold: float
var exhausted_threshold: float


func _init(
	p_base_max: float = 100.0,
	p_min_ceiling_ratio: float = 0.25,
	p_gassed_threshold: float = 0.20,
	p_exhausted_threshold: float = 0.35
) -> void:
	base_max = maxf(p_base_max, 1.0)
	current_max = base_max
	current = base_max
	min_ceiling_ratio = clampf(p_min_ceiling_ratio, 0.05, 1.0)
	gassed_threshold = clampf(p_gassed_threshold, 0.0, 1.0)
	exhausted_threshold = clampf(p_exhausted_threshold, 0.0, 1.0)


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


func apply_drain(cost: float, max_drain_ratio: float = 0.0) -> void:
	## Drain short-term stamina and erode current_max when max_drain_ratio > 0.
	if cost <= 0.0:
		return
	var before: float = current
	current = clampf(current - cost, 0.0, current_max)
	var spent: float = before - current
	if max_drain_ratio > 0.0 and spent > 0.0:
		var ceiling_loss: float = spent * (1.0 + ratio()) * max_drain_ratio
		var floor_value: float = base_max * min_ceiling_ratio
		current_max = clampf(current_max - ceiling_loss, floor_value, base_max)
		current = minf(current, current_max)


func regenerate(delta_seconds: float, rate_per_second: float = 12.0) -> void:
	## Recover short-term stamina up to current_max.
	if delta_seconds <= 0.0 or rate_per_second <= 0.0:
		return
	current = minf(current + rate_per_second * delta_seconds, current_max)
