class_name PostBoutClips
extends RefCounted
## The original post-bout fighter clips (common_9.mpc J/B, sys/acno 900-919) and
## which ones the game draws from, read from its code (REA post_bout_probe /
## post_bout2_probe, 28/11/2026, AGENTS.md).
## Example: PostBoutClips.choose_clear(frame, other, PostBoutClips.WALK_AWAY_CLIPS, "JB050_00_A", rng)

## Actions 900/901: the winner lowers his guard before celebrating.
const SETTLE_CLIPS: PackedStringArray = ["JB000_00_A", "JB001_00_A"]
## Actions 908-913 (0x82b96d70).
const SUBMISSION_CELEBRATIONS: PackedStringArray = [
	"JB051_00_A", "JB052_00_A", "JB053_00_A", "JB054_00_A", "JB055_00_A", "JB056_00_A"
]
## Actions 914, 915, 917, 918, 919 (0x82b96cc8; 916 = JB152 is never picked).
const DECISION_CELEBRATIONS: PackedStringArray = [
	"JB150_00_A", "JB151_00_A", "JB153_00_A", "JB154_00_A", "JB155_00_A"
]
## Time up, actions 911-913 (0x82b9e800): each fighter a different one.
const WALK_AWAY_CLIPS: PackedStringArray = ["JB054_00_A", "JB055_00_A", "JB056_00_A"]
## Actions 902/903: waiting in place; the original's pair used when there is
## no room to walk away. After the celebration the wait is Mixamo's
## (operator 09/12/2026: "os idles são pra serem usados no pódio e na espera").
const WAIT_CLIPS: PackedStringArray = ["JB050_00_A", "JB050_01_A"]
## Action 904: the fighter who did not win the decision.
const DECISION_LOSER_CLIP: String = "JB100_00_A"
const IDLE_CLIP: String = "MX_IDLE"
const HAPPY_IDLE_CLIP: String = "MX_HAPPY_IDLE"
## Bip floor offset at the end of each clip in the rig frame (m), measured on
## the rig 27/11/2026 (+Z = forward).
const CLIP_TRAVEL: Dictionary = {
	"JB050_00_A": Vector2(-0.06, -0.10),
	"JB050_01_A": Vector2(0.02, 0.19),
	"JB051_00_A": Vector2(0.41, -0.07),
	"JB052_00_A": Vector2(-0.34, -0.11),
	"JB053_00_A": Vector2(0.45, 0.36),
	"JB054_00_A": Vector2(-0.13, -1.49),
	"JB055_00_A": Vector2(0.68, -2.80),
	"JB056_00_A": Vector2(-0.37, -3.04),
	"JB150_00_A": Vector2(0.42, -0.43),
	"JB151_00_A": Vector2(0.45, 0.36),
	"JB153_00_A": Vector2(-0.13, -1.49),
	"JB154_00_A": Vector2(0.20, -2.35),
	"JB155_00_A": Vector2(-0.75, -2.28),
}
const WALL_MARGIN_M: float = 0.8


static func without(pool: PackedStringArray, taken: String) -> PackedStringArray:
	## The pool minus the clip the other fighter already plays: 0x82b9e800
	## redraws until the two differ. Example: without(["A", "B"], "A") -> ["B"]
	var left: PackedStringArray = PackedStringArray()
	for clip: String in pool:
		if clip != taken:
			left.append(clip)
	return left if not left.is_empty() else pool


static func choose_clear(
	frame: Transform3D,
	other: Vector2,
	pool: PackedStringArray,
	fallback: String,
	rng: RandomNumberGenerator
) -> String:
	## A random clip of `pool` whose travel keeps the fighter inside the flat
	## centre and clear of the other fighter; `fallback` when none fits. Stands
	## in for the original "restricted" lists (0x82d68000), which drop the clips
	## that walk 1.5-3 m back.
	var fitting: PackedStringArray = PackedStringArray()
	for clip: String in pool:
		var travel: Vector2 = CLIP_TRAVEL.get(clip, Vector2.ZERO)
		var end: Vector3 = frame * Vector3(travel.x, 0.0, travel.y)
		var end_floor: Vector2 = Vector2(end.x, end.z)
		if BowlGeometry.apothem_distance(end_floor) > BowlGeometry.CENTER_APOTHEM_M - WALL_MARGIN_M:
			continue
		if end_floor.distance_to(other) < 1.0:
			continue
		fitting.append(clip)
	if fitting.is_empty():
		return fallback
	return fitting[rng.randi_range(0, fitting.size() - 1)]


static func settle(rig: FighterRig, calm: bool = false) -> void:
	## Blend into the waiting loop: Happy Idle, or Idle when `calm` (the
	## fighter without the win, the other medallists).
	MixamoMotion.install(rig)
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	var before: Vector3 = rig.get_bip_world_position()
	rig.crossfade_to(IDLE_CLIP if calm else HAPPY_IDLE_CLIP, true, 0.0)
	rig.anim_player.seek(rig.animation_cycle.start_seconds, true)
	var after: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(before.x - after.x, 0.0, before.z - after.z)
	rig.blend_from_world(visible, 0.3)
