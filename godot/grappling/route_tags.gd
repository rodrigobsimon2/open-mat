class_name RouteTags
extends RefCounted
## What kind of grappling action a route is (operator 01/12/2026, AGENTS.md):
## the tag picks which CAF ratings meet in the exchange (GrapplingAttributes.
## attack_score / defense_score), which traits apply (FighterTraits), what
## BoutStats counts and what the CPU game plan prefers (GamePlan).
## Tags come from the positions and roles, not from a hand list, so the curated
## routes and the original command routes (OriginalRoutes) are covered alike.
## On the ground track A is the fighter on top (or holding the back / the front
## headlock) and B the one underneath; `then` is the actor's track afterwards.
## Example: RouteTags.tag_of("GROUND_HALFGUARD", {"next": "GROUND_MOUNT"}, "A") -> "pass"

const GRIP: String = "grip"
const TAKEDOWN: String = "takedown"
const GUARD_PULL: String = "guard_pull"
const PASS: String = "pass"
const ADVANCE: String = "advance"
const BACK_TAKE: String = "back_take"
const SWEEP: String = "sweep"
const GUARD_RECOVERY: String = "guard_recovery"
const ESCAPE: String = "escape"
const SUB_ARM: String = "sub_arm"
const SUB_CHOKE: String = "sub_choke"
const SUB_LEG: String = "sub_leg"
const SUB_CHAIN: String = "sub_chain"
const ENTRY: String = "entry"
const RELEASE: String = "release"
const RESET: String = "reset"
## The De La Riva: the open guard of who passes on his feet.
const STANDING_GUARD: String = "GROUND_DELARIVAGUARD"

const ALL: PackedStringArray = [
	GRIP, TAKEDOWN, GUARD_PULL, PASS, ADVANCE, BACK_TAKE, SWEEP, GUARD_RECOVERY, ESCAPE,
	SUB_ARM, SUB_CHOKE, SUB_LEG, SUB_CHAIN, ENTRY, RELEASE, RESET,
]
const SUBMISSIONS: PackedStringArray = [SUB_ARM, SUB_CHOKE, SUB_LEG]
## Explosive scrambles: EXPLOSION counts, and low cardio pays extra for them.
const DYNAMIC: PackedStringArray = [TAKEDOWN, SWEEP, ESCAPE, BACK_TAKE, ENTRY, GUARD_RECOVERY]
## Tags the defender can block in the defense window (holds and releases cannot).
const BLOCKABLE: PackedStringArray = [
	GRIP, TAKEDOWN, GUARD_PULL, PASS, ADVANCE, BACK_TAKE, SWEEP, GUARD_RECOVERY, ESCAPE, RESET,
]
## Names on screens (post-fight, traits).
const TITLES: Dictionary = {
	GRIP: "GRIP FIGHTING", TAKEDOWN: "TAKEDOWNS", GUARD_PULL: "GUARD PULLS", PASS: "GUARD PASSES",
	ADVANCE: "TOP ADVANCES", BACK_TAKE: "BACK TAKES", SWEEP: "SWEEPS",
	GUARD_RECOVERY: "GUARD RECOVERIES", ESCAPE: "ESCAPES", SUB_ARM: "ARM LOCKS",
	SUB_CHOKE: "CHOKES", SUB_LEG: "LEG LOCKS", SUB_CHAIN: "SUBMISSION CHAINS",
	ENTRY: "DIRECT ENTRIES", RELEASE: "RELEASES", RESET: "RESETS",
}

## Submission families by the words in the hold's state name.
const LEG_WORDS: PackedStringArray = ["BANANASPLIT", "KNEEBAR", "HEELHOOK", "ACHILLES", "TOEHOLD", "ANKLE", "CALF"]
const CHOKE_WORDS: PackedStringArray = [
	"CHOKE", "RNC", "TRIANGLE", "KATAGATAME", "GUILLOTINE", "GOGOPLATA", "DARCE", "ANACONDA",
	"PERUVIAN",
]


static func is_standing(state: String) -> bool:
	return state == "NEUTRAL" or state.begins_with("CLINCH_")


static func position(state: String) -> String:
	## Position family: standing, clinch, closed_guard, open_guard, half_guard,
	## side, mount, back, turtle, front_headlock, submission.
	if state == "NEUTRAL":
		return "standing"
	if state.begins_with("CLINCH_"):
		return "clinch"
	if state.begins_with("SUBMIT_"):
		return "submission"
	if "HALFGUARD" in state:
		return "half_guard"
	if "OPENGUARDCLINCH" in state or "RUBBERGUARD" in state:
		return "closed_guard"
	if "GUARD" in state:
		return "open_guard"
	if "BACKMOUNT" in state:
		return "back"
	if state.begins_with("GROUND_MOUNT") or "SALLAVERY" in state:
		return "mount"
	if "BACKSIDECTRL" in state or "CRUCIFIX" in state:
		return "turtle"
	if "SPRAWL" in state:
		return "front_headlock"
	return "side"


static func is_guard(state: String) -> bool:
	return position(state) in ["closed_guard", "open_guard", "half_guard"]


static func sub_kind(state: String) -> String:
	## SUB_LEG / SUB_CHOKE / SUB_ARM for a hold. Example: "SUBMIT_RNC" -> "sub_choke".
	for word: String in LEG_WORDS:
		if word in state:
			return SUB_LEG
	for word: String in CHOKE_WORDS:
		if word in state:
			return SUB_CHOKE
	return SUB_ARM


static func tag_of(state: String, entry: Dictionary, actor_track: String = "A") -> String:
	## The tag of `entry` played from `state` by the fighter on `actor_track`.
	var next: String = str(entry.get("next", state))
	if state.begins_with("SUBMIT_"):
		return SUB_CHAIN if next.begins_with("SUBMIT_") else RELEASE
	if next.begins_with("SUBMIT_"):
		return ENTRY if is_standing(state) else sub_kind(next)
	if is_standing(state):
		if is_standing(next):
			return GRIP
		return GUARD_PULL if str(entry.get("then", "A")) == "B" else TAKEDOWN
	if is_standing(next):
		return RESET
	var top_before: bool = actor_track == "A"
	var top_after: bool = str(entry.get("then", "A")) == "A"
	if next == state and top_before == top_after:
		return RESET  # side switch or regrip in the same position
	if position(next) == position(state) and top_before == top_after and not is_guard(state):
		return RESET  # e.g. back mount face up <-> body triangle, mount <-> mount clinch
	if next == STANDING_GUARD and position(state) == "open_guard" and top_before and top_after:
		return RESET  # he only got up in the guard he was in
	if top_before and top_after:
		if position(next) == "back" and position(state) != "back":
			return BACK_TAKE
		return PASS if is_guard(state) else ADVANCE
	if not top_before and top_after:
		# Operator 26/12/2026: "reversões não são raspagens! [...] é uma regra universal do
		# BJJ". Only the guard sweeps; turning the mount, the side or the back over is an
		# escape that happens to land on top.
		return SWEEP if is_guard(state) else ESCAPE
	if not top_before:
		if is_guard(next) or is_guard(state):
			return GUARD_RECOVERY
		return ESCAPE
	return RESET


## Position before submission (operator 01/12/2026, "simular real"): rating
## points the position itself adds to an attempt made FROM it. Escaping the
## mount or the back is harder than escaping half guard; the closed guard is
## the hardest guard to pass. Bottom players pay it on escapes, guard
## recoveries and sweeps; passers on passes.
const BOTTOM_EDGE: Dictionary = {
	"back": -10.0, "mount": -8.0, "side": -5.0, "turtle": -5.0, "front_headlock": -4.0,
	"half_guard": 0.0, "open_guard": 0.0, "closed_guard": 0.0,
}
const PASS_EDGE: Dictionary = {"closed_guard": -6.0, "half_guard": -2.0, "open_guard": 0.0}
## How hard each kind of action is against a competent defender, in rating
## points (operator 01/12/2026: "a nível pro ... os placares são apertados").
## Passing a pro guard and mounting are the hardest things in the sport; the
## first takedown and taking the back come next; sweeps and escapes are hard
## already through the bottom position (BOTTOM_EDGE).
const TAG_DIFFICULTY: Dictionary = {
	PASS: -7.0, ADVANCE: -12.0, BACK_TAKE: -6.0, TAKEDOWN: -1.0, SWEEP: 3.0,
}


static func position_edge(tag: String, from_state: String) -> float:
	## Example: position_edge("escape", "GROUND_MOUNT") -> -12.0;
	## position_edge("pass", "GROUND_OPENGUARDCLINCH") -> -14.0
	var where: String = position(from_state)
	var edge: float = float(TAG_DIFFICULTY.get(tag, 0.0))
	if tag in [ESCAPE, GUARD_RECOVERY, SWEEP]:
		edge += float(BOTTOM_EDGE.get(where, 0.0))
	if tag == PASS:
		edge += float(PASS_EDGE.get(where, 0.0))
	return edge


static func pass_style(state: String) -> String:
	## "pressure" from closed and half guard (posture, knee freeing), "speed"
	## from open guard (knee slice, toreando). Used by PRESSURE / SPEED PASSER.
	return "speed" if position(state) == "open_guard" else "pressure"


static func title(tag: String) -> String:
	return str(TITLES.get(tag, tag.to_upper()))
