class_name RoundJudging
extends RefCounted
## 10-Point Must judging of a UFC BJJ round (BoutRules "ten_point_must").
## Official criteria, in order: 1) initiation of bout-ending techniques
## ("effective submission attempts which require meaningful defense"),
## 2) initiation of action (takedowns, guard passes, sweeps), 3) duration of
## control. 10-9 close margin, 10-8 overwhelmingly dominant, 10-7 completely
## dominant including near-bout-ending techniques.
## Prototype quantities (the rules give no numbers): how an attempt is valued,
## the margins that decide each criterion, the 10-8/10-7 thresholds, the three
## judges' small differences, and 10-10 for a round with nothing to separate.
## Example: RoundJudging.score_round(blue, red, RoundJudging.JUDGES[0]) -> [10, 9]

## Contest meter share that counts as "meaningful defense" / "near bout ending".
const MEANINGFUL_PROGRESS: float = 0.2
const NEAR_FINISH_PROGRESS: float = 0.75
## Three judges: the margins at which each criterion decides, and the weights
## of the fallback when none decides on its own.
const JUDGES: Array[Dictionary] = [
	{"submission_margin": 0.5, "action_margin": 1.0, "control_margin": 8.0, "action_weight": 2.2},
	{"submission_margin": 0.5, "action_margin": 1.0, "control_margin": 10.0, "action_weight": 2.0},
	{"submission_margin": 0.6, "action_margin": 1.0, "control_margin": 12.0, "action_weight": 1.8},
]


class FighterRound:
	## What one fighter did in one round.
	var attempts: PackedFloat32Array = PackedFloat32Array()  # best contest progress per attempt
	var takedowns: int = 0
	var passes: int = 0
	var sweeps: int = 0
	## Mount and back taken (progression toward a finish).
	var advances: int = 0
	var control_seconds: float = 0.0
	## Points the referee took off this round (illegal guard pull, UFC BJJ).
	var deductions: int = 0

	func submission_value() -> float:
		var value: float = 0.0
		for progress: float in attempts:
			value += (1.0 + progress) if progress >= MEANINGFUL_PROGRESS else 0.25
		return value

	func actions() -> int:
		return takedowns + passes + sweeps + advances

	func near_finish() -> bool:
		for progress: float in attempts:
			if progress >= NEAR_FINISH_PROGRESS:
				return true
		return false

	func is_empty() -> bool:
		return attempts.is_empty() and actions() == 0 and control_seconds <= 0.0


static func round_winner(blue: FighterRound, red: FighterRound, judge: Dictionary) -> int:
	## 0 = blue, 1 = red, -1 = nothing separates them. Criteria in official order.
	var submission: float = blue.submission_value() - red.submission_value()
	if absf(submission) >= float(judge["submission_margin"]):
		return 0 if submission > 0.0 else 1
	var action: int = blue.actions() - red.actions()
	if absi(action) >= int(judge["action_margin"]):
		return 0 if action > 0 else 1
	var control: float = blue.control_seconds - red.control_seconds
	if absf(control) >= float(judge["control_margin"]):
		return 0 if control > 0.0 else 1
	var weight: float = float(judge["action_weight"])
	var overall: float = (
		4.0 * submission + weight * float(action) + control / float(judge["control_margin"])
	)
	if is_zero_approx(overall):
		return -1
	return 0 if overall > 0.0 else 1


static func loser_points(winner: FighterRound, loser: FighterRound) -> int:
	## 7 / 8 / 9 for the loser of the round.
	var shut_out: bool = loser.attempts.is_empty() and loser.actions() == 0
	var control_share: float = (
		winner.control_seconds / maxf(winner.control_seconds + loser.control_seconds, 1.0)
	)
	var leads_all: bool = (
		winner.submission_value() >= loser.submission_value()
		and winner.actions() >= loser.actions()
		and winner.control_seconds >= loser.control_seconds
	)
	if shut_out and winner.near_finish() and control_share >= 0.75:
		return 7
	if (
		leads_all
		and (
			winner.submission_value() - loser.submission_value() >= 2.0
			or winner.actions() - loser.actions() >= 3
		)
	):
		return 8
	return 9


static func score_round(
	blue: FighterRound, red: FighterRound, judge: Dictionary
) -> PackedInt32Array:
	var card: PackedInt32Array = PackedInt32Array([10, 10])
	match round_winner(blue, red, judge):
		0:
			card = PackedInt32Array([10, loser_points(blue, red)])
		1:
			card = PackedInt32Array([loser_points(red, blue), 10])
	card[0] -= blue.deductions
	card[1] -= red.deductions
	return card


static func decision(cards: Array[PackedInt32Array]) -> Dictionary:
	## Judges' totals -> {"winner": 0/1/-1, "kind": "unanimous"/"split"/"majority"/"draw"}.
	var blue: int = 0
	var red: int = 0
	for card: PackedInt32Array in cards:
		if card[0] > card[1]:
			blue += 1
		elif card[1] > card[0]:
			red += 1
	var winner: int = 0 if blue > red else (1 if red > blue else -1)
	var votes: int = maxi(blue, red)
	if winner < 0 or votes * 2 <= cards.size():
		return {"winner": -1, "kind": "draw"}
	var kind: String = "unanimous" if votes == cards.size() else "majority"
	if mini(blue, red) > 0:
		kind = "split"
	return {"winner": winner, "kind": kind}
