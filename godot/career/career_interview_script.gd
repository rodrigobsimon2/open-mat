class_name CareerInterviewScript
extends RefCounted
## What is said in a Push Press BJJ interview (operator 13/12/2026: "aumente as frases, as
## perguntas, tá tudo muito pobre"): three questions, about the result, the road to it and
## what comes next, each with a humble and a provoking answer. The first question follows the
## result (gold by submission, gold, another medal, a win, a loss); the lines of each slot
## are picked by `pick`, so two interviews in a row do not read the same. Every line is
## English here and translated by LocalText.
## Example: CareerInterviewScript.rounds(summary, "Pan No-Gi", 7)[0]["question"]

const ROUNDS: int = 3
## First question by result; "%s" is the event.
const RESULT_QUESTIONS: Dictionary = {
	"gold_finish": [
		"Gold at %s, and you closed it with a submission. Take us through that finish.",
		"Nobody heard the final bell against you at %s. Was finishing the plan all along?",
		"That last submission at %s came fast. When did you feel it was there?",
	],
	"gold": [
		"Gold at %s after a hard final. Where did you win that match?",
		"You stood on top of the podium at %s. What made the difference today?",
		"A long day at %s, and you closed it out on the scoreboard. How did you manage it?",
	],
	"medal": [
		"You leave %s with a medal, but not the one you came for. What was missing?",
		"So close at %s. What do you take from the match that got away?",
		"A podium at %s. How do you rate your own day?",
	],
	"finish": ["That finish at %s was nasty. Who do you want next?"],
	"win": ["Tough one at %s. How did you break him down?"],
	"loss": ["Not your day at %s. What happened out there?"],
}
const ROAD_QUESTIONS: PackedStringArray = [
	"What did the camp for this one look like?",
	"Who do you owe this result to?",
	"People say this division is deeper than ever. Do you agree?",
	"You looked tired between matches. How was the body holding up?",
]
const NEXT_QUESTIONS: PackedStringArray = [
	"What is next for you?",
	"Is there a name in this division you want across the mat?",
	"Any message for whoever is watching at home?",
	"The season is long. Where do you want to be at the end of it?",
]
## Answers by question slot: [humble lines, provoking lines].
const ANSWERS: Array = [
	[
		[
			"I just followed what we drilled. My opponent was tough, all respect to him.",
			"I stayed patient and took what the match gave me. Nothing fancy.",
			"It was a good fight. I am grateful I got to compete today.",
		],
		[
			"I told everybody what would happen. Nobody in this bracket is on my level.",
			"Too easy. Find me somebody who can make me sweat.",
			"I broke him. You all saw it, he did not want to be there anymore.",
		],
	],
	[
		[
			"It is all the team. My coaches and training partners did the hard part.",
			"Boring answer: I showed up every day and did the work.",
			"My family and my gym carried me here. I only had to fight.",
		],
		[
			"I train harder than any of them, and it shows on the mat.",
			"My camp was a war. The others are playing a different sport.",
			"I do not need luck. I need opponents.",
		],
	],
	[
		[
			"Back to the gym on Monday. There is a lot to fix.",
			"Whoever they put in front of me. I just want to keep getting better.",
			"Thank you to everyone who came out. See you at the next one.",
		],
		[
			"Run it back with anyone, any time. Same result.",
			"The top names know where to find me. Stop hiding.",
			"Give me the best in the division. I will take his spot.",
		],
	],
]


static func result_key(summary: CareerResults.Summary) -> String:
	## Which first question the result asks for. Example: result_key(gold_by_points) -> "gold"
	var finish: bool = summary.won and summary.method == "submission"
	if summary.placement == 1:
		return "gold_finish" if finish else "gold"
	if summary.placement > 1:
		return "medal"
	if finish:
		return "finish"
	return "win" if summary.won else "loss"


static func opening(summary: CareerResults.Summary, event_name: String, pick: int = 0) -> String:
	## The first question, translated, with the event's name in it.
	var pool: Array = RESULT_QUESTIONS[result_key(summary)]
	return LocalText.message(str(pool[posmod(pick, pool.size())])) % event_name


static func rounds(summary: CareerResults.Summary, event_name: String, pick: int = 0, relation: String = "") -> Array[Dictionary]:
	## The interview: ROUNDS of {"question", "humble", "callout"}, translated.
	var questions: PackedStringArray = [
		opening(summary, event_name, pick),
		LocalText.message(ROAD_QUESTIONS[posmod(pick, ROAD_QUESTIONS.size())]),
		LocalText.message(NEXT_QUESTIONS[posmod(pick / 2, NEXT_QUESTIONS.size())]),
	]
	var talk: Array[Dictionary] = []
	for slot: int in range(ROUNDS):
		var humble: Array = ANSWERS[slot][0]
		var callout: Array = ANSWERS[slot][1]
		talk.append({
			"question": questions[slot],
			"humble": LocalText.message(str(humble[posmod(pick + slot, humble.size())])),
			"callout": LocalText.message(str(callout[posmod(pick + 2 * slot, callout.size())])),
		})
	if relation in ["FRIEND", "RIVAL"]:
		var friend := relation == "FRIEND"
		talk[-1] = {
			"question": LocalText.message("You and %s are friends. Would you take a rematch?" if friend else "Is the rivalry with %s settled?") % summary.opponent,
			"humble": LocalText.message("Any time. We make each other better." if friend else "We left it on the mat. I respect him."),
			"callout": LocalText.message("He knows my game. Next time I will tap him anyway." if friend else "Settled? Give us a superfight and I will settle it."),
		}
	return talk


static func lines() -> PackedStringArray:
	## Every English line, for the translation check.
	var all: PackedStringArray = []
	for pool: Array in RESULT_QUESTIONS.values():
		all.append_array(PackedStringArray(pool))
	all.append_array(ROAD_QUESTIONS)
	all.append_array(NEXT_QUESTIONS)
	for slot: Array in ANSWERS:
		for tone: Array in slot:
			all.append_array(PackedStringArray(tone))
	return all
