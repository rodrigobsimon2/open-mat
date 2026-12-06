class_name TurtleSide
extends RefCounted
## Persist the attacker's anatomical side independently of the pair's world yaw.
## A rigid pair fit cannot mirror a pose, so one-sided positions need reflected
## clips: turtle/headlock and, since 24/11/2026, side control (HB227 sweeps to
## the mirror of HB226 and used to cut back to HG000's side).

const LIBRARY_PATH: String = "res://assets/turtle/turtle_mirrored.res"
const REFLECTED_CLIPS: PackedStringArray = [
	"HT000_00", "HT200_00", "HT201_00", "HT203_00", "HR000_00", "HR201_00",
	"HG000_00", "HG200_00", "HG203_00", "HG250_00", "LL000_00", "LL020_00", "LL040_00",
]
## Since 24/11/2026 every grappling state keeps the side (MirrorBaker reflects any
## clip on demand); only standing NEUTRAL, whose footwork is canonical, resets it.
## REFLECTED_CLIPS remain pre-baked in LIBRARY_PATH to avoid a first-use bake.
const CANONICAL_STATES: PackedStringArray = ["NEUTRAL"]
var side: int = 1


static func install(rig: FighterRig) -> void:
	if not rig.anim_player.has_animation_library("mirror"):
		rig.anim_player.add_animation_library("mirror", load(LIBRARY_PATH) as AnimationLibrary)


func select_clip(canonical: String, clip_side: int = 1, end_side: int = 1) -> String:
	## Orient a route's clip from the current side, then turn to the side it
	## ends on. The back mount's two releases (HM200 right, HM201 left) are
	## ordinary mirror twins on RS → / ← (ControlScheme) since 05/12/2026.
	## Example: side -1, select_clip("HM200_00") -> "mirror/HM200_00"
	var selected: String = _oriented(canonical, clip_side)
	side *= end_side
	return selected


static func keeps_side(state: String) -> bool:
	return state not in CANONICAL_STATES


func idle_for(state: String, canonical: String) -> String:
	return _oriented(canonical) if keeps_side(state) else canonical


func settle(state: String) -> void:
	## Standing footwork is canonical; e.g. settle("NEUTRAL") resets the side.
	if not keeps_side(state):
		side = 1


func oriented_finish(canonical: String) -> String:
	## Tapout of a mirrored hold, e.g. kimura from the left side control.
	return _oriented(canonical)


func _oriented(canonical: String, clip_side: int = 1) -> String:
	return MirrorBaker.PREFIX + canonical if side * clip_side < 0 and canonical != "" else canonical
