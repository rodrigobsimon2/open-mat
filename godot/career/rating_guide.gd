class_name RatingGuide
extends RefCounted
## What each of the 13 CAF ratings improves and where it acts in a bout
## (operator 07/12/2026: "pra cada atributo tinha que rolar uma explicação do
## que ele melhora e onde ele age"). Every line follows the rules as coded:
## GrapplingAttributes.TAG_AREAS / TAG_WEIGHTS (which rating meets in each
## exchange), GrapplingEffort and StaminaPool (cardio), SubmissionProfile and
## SubmissionOctagon (the submission chase).
## Example: RatingGuide.explain("top_offense") -> "Guard passes, top advances and back takes..."

const TEXT: Dictionary = {
	"strength": "Grip fights and pressure passing. Weighs in every exchange and in the submission grip; a stronger rival is harder to finish.",
	"cardio": "Size of the stamina pool, how fast it refills and how much each move costs. Low cardio pays extra for scrambles: takedowns, sweeps, escapes and back takes.",
	"explosion": "Scrambles: takedowns, sweeps, escapes, back takes, guard recoveries and direct entries. Does not help in slow pressure exchanges.",
	"clinch_offense": "Standing grips: collar tie, over-under and winning the clinch exchange before a takedown.",
	"clinch_defense": "Breaking the rival's standing grips and stopping guard pulls from the clinch.",
	"takedown_offense": "Taking the fight down: double leg, trips and throws, standing or from the clinch.",
	"takedown_defense": "Sprawling and stopping takedowns; also slows a direct jump into a submission from standing.",
	"top_offense": "Guard passes, top advances (side control, mount) and back takes from on top.",
	"top_defense": "Staying on top: stops the bottom fighter's sweeps, escapes and guard recoveries.",
	"bottom_offense": "From underneath: sweeps, escapes, recovering the guard and pulling guard.",
	"bottom_defense": "Guard retention: stops the top fighter's passes, advances and back takes.",
	"submission_offense": "Entering and finishing holds (arm locks, chokes, leg locks) and the attacker's side of the submission chase.",
	"submission_defense": "Defending holds: the escaping side of the submission chase and resisting chains of attacks.",
}


static func explain(key: String) -> String:
	## The translated explanation of one rating key ("" = unknown key).
	return LocalText.message(str(TEXT.get(key, ""))) if TEXT.has(key) else ""
