class_name IbjjfScoring
extends RefCounted
## IBJJF No-Gi rules, gameplay version (operator spec
## "regras_ranking_e_hud_ibjjf_no_gi", 29/11/2026; AGENTS.md):
## - points need 3 s of stabilization: mount / back 4, guard pass (side control
##   or north-south reached from a guard) 3, takedown / sweep 2;
## - advantage (ADV, 1st tie-break): a real submission attempt (contest meter
##   past 20% without a tap) or a near-score (the position was reached but lost
##   before the 3 s);
## - penalty (PEN, 2nd tie-break): 20 s without progress; ladder 1 warning,
##   2 = +1 ADV to the opponent, 3 = +2 PTS to the opponent, 4 = DQ;
## - result order: submission, DQ, points, advantages, fewer penalties,
##   referee's decision (more initiative and real attacks).
## Adapted from the rulebook (29/11/2026 review, operator: "regras tem que ser
## melhor adaptadas"):
## - passing the guard straight into the mount scores both (3 + 4);
## - lack of combativeness has exceptions: nobody is called for stalling in
##   the mount or on the back, and the fighter under side control or
##   north-south is defending, not stalling (only the top fighter must
##   progress there);
## - the referee warns first ("LUTE!", STALL_WARNING_SECONDS) and penalizes
##   at STALL_SECONDS.
## Knee on belly scores 2 in the rulebook but the game has no such position.
## Rule review against the IBJJF Rules Book v6.1 (June 2024), 01/12/2026:
## - back control needs both heels inside the thighs; the body triangle
##   (figure-four) is only an advantage (4.5, 5.6.5);
## - a takedown that leaves the opponent on all fours scores only once the
##   back is controlled (4.1.2): landing in the front headlock is not yet a
##   takedown;
## - "Sallavery" (high / S-mount posture) is a mount, not a guard.
## Example: IbjjfScoring.score_for("GROUND_OPENGUARD", "GROUND_SIDECTRL", true) -> 3

const STABILIZE_SECONDS: float = 3.0
const STALL_SECONDS: float = 20.0
const STALL_WARNING_SECONDS: float = 12.0
const ADVANTAGE_PROGRESS: float = 0.2
const DQ_PENALTIES: int = 4
const MOUNT_POINTS: int = 4
const BACK_POINTS: int = 4
const PASS_POINTS: int = 3
const TAKEDOWN_POINTS: int = 2
const SWEEP_POINTS: int = 2
const GUARD_MARKERS: PackedStringArray = ["GUARD"]
const PASS_STATES: PackedStringArray = ["GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL"]


class Card:
	## One fighter's line on the scoreboard.
	var points: int = 0
	var advantages: int = 0
	var penalties: int = 0
	## Referee's-decision evidence: initiated actions and real submission attacks.
	var initiative: int = 0
	var attacks: int = 0

	func disqualified() -> bool:
		return penalties >= DQ_PENALTIES


static func is_guard(state: String) -> bool:
	if not state.begins_with("GROUND_"):
		return false
	for marker: String in GUARD_MARKERS:
		if marker in state:
			return true
	return false


static func is_mount(state: String) -> bool:
	return state.begins_with("GROUND_MOUNT") or "SALLAVERY" in state


static func is_back(state: String) -> bool:
	## Back control that scores: hooks in, no body triangle (IBJJF 4.5).
	return is_back_family(state) and not is_body_triangle(state)


static func is_back_family(state: String) -> bool:
	## On the opponent's back, hooks or body triangle.
	return state.begins_with("GROUND_BACKMOUNT")


static func is_body_triangle(state: String) -> bool:
	return "BODYTRIANGLE" in state


static func is_front_headlock(state: String) -> bool:
	return "SPRAWL" in state


static func controls_back(state: String) -> bool:
	## Back controlled with at least one knee down, hooks not needed (IBJJF
	## 4.1.2): the turtle ride, the crucifix or any back mount.
	return is_back_family(state) or "BACKSIDECTRL" in state or "CRUCIFIX" in state


static func position_points(
	previous: String, current: String, pass_points: int = PASS_POINTS
) -> int:
	## Points the top fighter earns for holding `current` (reached from `previous`).
	## `pass_points`: value of the guard pass in this event (UFC BJJ Opens: 2).
	if is_mount(current) and not is_mount(previous):
		return MOUNT_POINTS + (pass_points if is_guard(previous) else 0)
	if is_back(current) and not is_back_family(previous):
		return BACK_POINTS
	if current in PASS_STATES and is_guard(previous):
		return pass_points
	return 0


static func score_for(previous: String, current: String, initiator_on_top: bool) -> int:
	## Points of one transition for the fighter on top afterwards; 0 = nothing.
	## Standing -> ground with the initiator on top is a takedown (a guard pull
	## scores nothing); a bottom -> top reversal is a sweep (scored by the caller,
	## who knows who was on top before).
	if not current.begins_with("GROUND_"):
		return 0
	if not previous.begins_with("GROUND_"):
		if not initiator_on_top or is_front_headlock(current):
			return 0  # a guard pull, or the opponent on all fours without back control
		return TAKEDOWN_POINTS
	return position_points(previous, current)


static func can_stall(state: String, on_top: bool) -> bool:
	## Whether this fighter can be called for lack of combativeness here.
	## Nobody in the mount or on the back, body triangle included (operator 13/12/2026:
	## "montada, costas não dão stalling count para quem está montado ou pegou as costas").
	if is_mount(state) or is_back_family(state):
		return false
	if state in PASS_STATES:
		return on_top
	return true


static func penalty_effect(penalties: int) -> Dictionary:
	## What the n-th penalty gives the opponent: {"advantages", "points", "dq"}.
	match penalties:
		2:
			return {"advantages": 1, "points": 0, "dq": false}
		3:
			return {"advantages": 0, "points": 2, "dq": false}
	return {"advantages": 0, "points": 0, "dq": penalties >= DQ_PENALTIES}


static func apply_penalty(offender: Card, opponent: Card) -> bool:
	## Adds one penalty to `offender`; returns true when it disqualifies.
	offender.penalties += 1
	var effect: Dictionary = penalty_effect(offender.penalties)
	opponent.advantages += int(effect["advantages"])
	opponent.points += int(effect["points"])
	return bool(effect["dq"])


static func decision(blue: Card, red: Card) -> Dictionary:
	## Time is up: {"winner": 0 blue / 1 red, "kind": points|advantages|penalties|referee}.
	if blue.points != red.points:
		return {"winner": 0 if blue.points > red.points else 1, "kind": "points"}
	if blue.advantages != red.advantages:
		return {"winner": 0 if blue.advantages > red.advantages else 1, "kind": "advantages"}
	if blue.penalties != red.penalties:
		return {"winner": 0 if blue.penalties < red.penalties else 1, "kind": "penalties"}
	return {"winner": referee_pick(blue, red), "kind": "referee"}


static func behind(mine: Card, theirs: Card) -> bool:
	## Losing right now on points, then advantages (penalties and the referee
	## are left out: the fighter cannot read them as a deficit).
	if mine.points != theirs.points:
		return mine.points < theirs.points
	return mine.advantages < theirs.advantages


static func referee_pick(blue: Card, red: Card) -> int:
	## Total tie: the referee picks who attacked more, then who took more initiative.
	## A perfect tie goes to the blue corner (prototype choice: IBJJF has no draws).
	if blue.attacks != red.attacks:
		return 0 if blue.attacks > red.attacks else 1
	if blue.initiative != red.initiative:
		return 0 if blue.initiative > red.initiative else 1
	return 0


# Adult No-Gi. Identify the motion, since a slam and a legal escape can
# share both endpoints. The three 032 counters lift the attacker off the
# floor. Conservatively exclude the high dumps and head-first throws too.
# CE800 and CE810 are the same scissor jump from the over-under clinch, into the
# inside heel hook (operator 24/12/2026: "eu estou conseguindo entrar em kanibasami
# na ibjjf quando eu estou no clinch, bloqueie isso").
# KG031 dumps the standing guillotine attacker into open guard, and KF031 falls
# back on whoever holds the standing rear naked choke (operator 26/12/2026: "gera
# um slam, isso é desclassificação"). Without them the guillotine ends in the
# attacker's KG040 release and the choke in the defender's KF030, both standing.
const PROHIBITED_MOTIONS: PackedStringArray = [
	"59000", "CE800", "CE810", "KF031", "KG031", "LF032", "LH032", "LJ032", "HR223", "12101", "13100", "13101",
]


## In the gi the rules are the no-gi's without the heel hook (operator 27/12/2026: "regras
## são as mesmas da IBJJF sem kimono menos chave de calcanhar").
const HEEL_HOOKS: PackedStringArray = ["SUBMIT_HEELHOOK", "SUBMIT_INSIDE_HEELHOOK"]


static func prohibited(ruleset: String, entry: Dictionary) -> bool:
	## Whether this route is a foul in the event.
	## Example: prohibited("ibjjf_gi_open", {"next": "SUBMIT_HEELHOOK"}) -> true
	if ruleset not in BoutRules.IBJJF_RULESETS:
		return false
	if BoutRules.is_gi(ruleset) and str(entry.get("next", "")) in HEEL_HOOKS:
		return true
	var motion: String = str(entry.get("clip", "")).get_file().get_slice("_", 0)
	if motion in PROHIBITED_MOTIONS or entry.get("adcc_foul", "") == "slam":
		return true
	var label: String = str(entry.get("label", "")).to_lower().replace(" ", "")
	return "slam" in label or "kanibasami" in label
