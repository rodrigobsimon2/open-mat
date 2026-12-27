class_name PracticeLessons
extends RefCounted
## The Learn to Play lessons as one table: where the pair starts, what the
## player does and what completes the drill. Reworked 03/12/2026 (operator:
## "o intuito não é o cara ficar preso e sim ensinar conceitos"): one lesson
## per idea of the game (range, grips, takedowns, passing, taking the back,
## finishing, and from underneath: sweeping, escaping, reversing), not one per
## technique. A step names a route slot, never a button: the coach asks
## ControlScheme for the input, so the card always shows what the pad does.
## Before, the text was typed by hand and three lessons named a gesture that
## the arena read as another move (turtle -> crucifix, side control -> S-mount,
## mount -> side control).
## Lesson order is PracticeCoach's enum. Fields:
##   start / bottom / distance  position, Blue underneath, standing gap (m)
##   intro / outro              plain lines before / after the commands
##   steps                      {"slot", "at", "track", "do"} or {"keys", "do"}; in the gi "clip" alone
##                              finds its slot (slot_of);
##                              "alt" marks another way to do the same step
##   goal / top / via           positions that complete it, Blue's role there
##                              (default on top), position to pass through
##   red_slot                   Red attacks with this route every few seconds
##                              (the R2 drills); "defense": "block" completes
##                              on the first block, otherwise the goal does
## Since 05/12/2026 the browser groups lessons by GROUPS (order()), and lessons
## added later are appended to the table so saved progress keeps its indices.
## The gi has a course of its own, GiLessons.TABLE (course(true)); what takes no course reads TABLE.
## Example: PracticeLessons.cue(PracticeLessons.TABLE[2])

const GROUPS: PackedStringArray = ["ON THE FEET", "ON TOP", "UNDERNEATH", "DEFENSE", "SUBMISSIONS", "FREE PLAY"]
const DEFENSE_GROUP: int = 3
const TABLE: Array[Dictionary] = [
	{"title": "Footwork", "group": 0, "steps": [{"keys": "LS", "do": "Step around the mat. The camera sets the direction."}]},
	{"title": "Take a grip", "group": 0, "goal": ["CLINCH_L_SCT", "CLINCH_OVERUNDER"],
		"steps": [{"keys": "LS", "do": "Close the distance: the C over your stamina bar lights up in range."},
			{"slot": "minor", "do": "Collar tie: one hand behind the neck."},
			{"alt": true, "slot": "major", "do": "Over-under: one arm under, one over."}]},
	{"title": "Double leg", "group": 0, "distance": 2.4,
		"steps": [{"keys": "LS", "do": "Step in until the T over your stamina bar turns green."},
			{"slot": "takedown", "do": "Shoot: drop your level and drive through both legs."}],
		"outro": "A clean shot lands in side control; a scrambled one, in half guard."},
	{"title": "Sprawl", "group": 3, "intro": "Red shoots every few seconds.", "red_slot": "takedown", "defense": "block",
		"steps": [{"keys": "R2", "do": "Squeeze as the shot starts: you sprawl and stay up."}]},
	{"title": "Walk and break the clinch", "group": 0, "start": "CLINCH_L_SCT", "goal": ["NEUTRAL"],
		"steps": [{"keys": "LS", "do": "Walk Red around the mat without letting go."},
			{"slot": "escape", "do": "Push off and break the grip."}]},
	{"title": "Collar tie takedown", "group": 0, "start": "CLINCH_L_SCT", "goal": ["GROUND_SIDECTRL"],
		"intro": "From the single collar tie, step across for the outside reap.",
		"steps": [{"slot": "takedown", "do": "Reap the outside leg (osoto gari)."}]},
	{"title": "Judo throws", "group": 0, "start": "CLINCH_OVERUNDER", "goal": ["GROUND_SIDECTRL", "GROUND_HALFGUARD"],
		"steps": [{"slot": "takedown", "do": "Hip throw: turn in and load Red over your hip."},
			{"alt": true, "slot": "trip", "do": "Inside trip: hook the leg and drive Red back."}]},
	{"title": "Take the back standing", "group": 0, "start": "CLINCH_D_UNDER", "goal": ["GROUND_BACKSIDECTRL"], "via": "CLINCH_BACK",
		"steps": [{"slot": "cmd1006", "do": "Duck under the arm and circle behind Red."},
			{"slot": "cmd1006", "at": "CLINCH_BACK", "do": "Drag Red down. You finish on top of the turtle."}],
		"outro": "From behind, the other takedown is the valley drop to side control."},
	{"title": "Pull guard", "group": 0, "start": "CLINCH_L_SCT", "goal": ["GROUND_OPENGUARDCLINCH"], "top": false,
		"steps": [{"slot": "pull", "do": "Sit down and pull closed guard."}]},
	{"title": "Open and pass the guard", "group": 1, "start": "GROUND_OPENGUARDCLINCH", "goal": ["GROUND_SIDECTRL"], "via": "GROUND_OPENGUARD",
		"steps": [{"slot": "minor", "do": "Posture up and open Red's legs."},
			{"slot": "major", "at": "GROUND_OPENGUARD", "do": "Throw the legs aside and pass to side control."}]},
	{"title": "Pass the half guard", "group": 1, "start": "GROUND_HALFGUARD", "goal": ["GROUND_SIDECTRL"],
		"steps": [{"slot": "minor", "do": "Free the knee and flatten Red in side control."}]},
	{"title": "Side control to mount", "group": 1, "start": "GROUND_SIDECTRL", "goal": ["GROUND_MOUNT"],
		"steps": [{"slot": "major", "do": "Slide your knee across the belly and sit up in full mount."}]},
	{"title": "Mount to the back", "group": 1, "start": "GROUND_MOUNT", "goal": ["GROUND_BACKMOUNTNORMAL"],
		"steps": [{"slot": "major", "do": "Follow as Red turns away and put your hooks in."}]},
	{"title": "Take the back from the turtle", "group": 1, "start": "GROUND_BACKSIDECTRL", "goal": ["GROUND_BACKMOUNTNORMAL"],
		"steps": [{"slot": "major", "do": "Insert your hooks one at a time, chest glued to Red."}]},
	{"title": "Sweep from the guard", "group": 2, "start": "GROUND_OPENGUARDCLINCH", "bottom": true, "goal": ["GROUND_SIDECTRL"],
		"steps": [{"slot": "minor", "do": "Off-balance Red and come up on top."}]},
	{"title": "Sweep from half guard", "group": 2, "start": "GROUND_HALFGUARD", "bottom": true, "goal": ["GROUND_HALFGUARD"],
		"steps": [{"slot": "cmd1011", "do": "Get under Red and roll through. You come up on top."}]},
	{"title": "Escape side control", "group": 2, "start": "GROUND_SIDECTRL", "bottom": true, "goal": ["GROUND_OPENGUARDCLINCH"], "top": false,
		"steps": [{"slot": "cmd1006", "do": "Shrimp away and put Red back in your guard."}]},
	{"title": "Escape the mount", "group": 2, "start": "GROUND_MOUNT", "bottom": true, "goal": ["GROUND_HALFGUARD"], "top": false,
		"steps": [{"slot": "cmd1011", "do": "Trap a leg with your knees: half guard."}]},
	{"title": "Reverse from the turtle", "group": 2, "start": "GROUND_BACKSIDECTRL", "bottom": true, "goal": ["GROUND_SIDECTRL", "GROUND_OPENGUARD"], "top": null,
		"steps": [{"slot": "cmd1011", "do": "Sit through and come out on top in side control."},
			{"alt": true, "slot": "cmd1001", "do": "Or roll to your back and recover the guard."}]},
	{"title": "Escape the back", "group": 2, "start": "GROUND_BACKMOUNTNORMAL", "bottom": true, "goal": ["GROUND_OPENGUARD"],
		"steps": [{"slot": "cmd1011", "do": "Slide your shoulders to the mat and turn in.\nYou come up inside Red's guard."}]},
	{"title": "Finish a submission", "group": 4, "start": "GROUND_SIDECTRL",
		"steps": [{"slot": "sub", "do": "Isolate the arm for the kimura."},
			{"keys": "RS", "do": "Push fully to chase Red's arc with yours.\nEase off to stay on it until Red taps."}]},
	{"title": "Choose a submission", "group": 4, "start": "GROUND_MOUNT", "intro": "Choose either submission from mount.",
		"steps": [{"slot": "sub", "do": "Arm triangle"}, {"alt": true, "slot": "sub_alt", "do": "Armbar"}]},
	{"title": "Chain two submissions", "group": 4, "start": "GROUND_OPENGUARDCLINCH", "bottom": true,
		"steps": [{"slot": "sub", "do": "Lock the triangle."},
			{"slot": "sub_fourth", "at": "SUBMIT_TRIANGLE_GUARD", "track": "A", "do": "Once it is locked, switch to the armbar."}]},
	{"title": "Flying armbar", "group": 4, "start": "CLINCH_L_SCT", "goal": ["SUBMIT_ARMBAR_GUARD"],
		"steps": [{"slot": "sub", "do": "Jump: swing a leg over Red's head and hang on the arm."},
			{"keys": "RS", "do": "Finish it."}]},
	{"title": "Kani basami", "group": 4, "distance": 1.5,
		"steps": [{"keys": "LS", "do": "Keep the A over your stamina bar green."},
			{"slot": "sub_alt", "do": "Scissor Red's legs and fall into the inside heel hook."}]},
	{"title": "Escape a submission", "group": 3, "start": "SUBMIT_KIMURA_SIDE", "bottom": true, "intro": "Red has a kimura locked.",
		"steps": [{"keys": "RS", "do": "Steer your blue arc away from Red's arc.\nA full push runs, a light push adjusts."}],
		"outro": "Win the chase and you escape into your own position, often on top."},
	{"title": "Free practice", "group": 5, "intro": "Play freely with your partner.",
		"steps": [{"keys": "OPTIONS", "do": "Moves lists this position's commands."}]},
	{"title": "Block a pass", "group": 3, "start": "GROUND_SIDECTRL", "bottom": true, "red_slot": "major", "defense": "block",
		"intro": "Red tries to mount you every few seconds.",
		"steps": [{"keys": "R2", "do": "Squeeze as Red moves: you stop it and stay put."}]},
	{"title": "Reverse a move", "group": 3, "start": "GROUND_SIDECTRL", "bottom": true, "red_slot": "major", "goal": ["GROUND_SIDECTRL"],
		"intro": "Red tries to mount you every few seconds.",
		"steps": [{"keys": "R2 + RS", "do": "Use both inputs together at the start to reverse and land on top."}],
		"outro": "A late input only blocks. Reversing costs twice as much stamina."},
	{"title": "Stand back up", "group": 2, "start": "GROUND_OPENGUARD", "bottom": true, "goal": ["NEUTRAL"],
		"steps": [{"slot": "escape", "do": "Post a hand, pull your hips out and stand up."}]},
	{"title": "Leg locks", "group": 4, "start": "GROUND_HALFGUARD", "goal": ["SUBMIT_KNEEBAR", "SUBMIT_TOEHOLD", "SUBMIT_ACHILLES"],
		"intro": "From top half guard, follow the prompts for each leg lock.",
		"steps": [{"slot": "sub_alt", "do": "Kneebar"}, {"alt": true, "slot": "sub_fourth", "do": "Toe hold"},
			{"alt": true, "slot": "sub_page2", "do": "Achilles lock"}]},
	{"title": "Front headlock chokes", "group": 4, "start": "GROUND_SPRAWLNORMAL",
		"goal": ["SUBMIT_GUILLOTINE_SPRAWL", "SUBMIT_LINEAR_GUILLOTINECHOKE", "SUBMIT_LINEAR_PERUVIANNECKTIE", "SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE"],
		"intro": "After a sprawl you hold Red's head. Four chokes from here:",
		"steps": [{"slot": "sub_third", "do": "Peruvian necktie"}, {"alt": true, "slot": "sub", "do": "Anaconda"},
			{"alt": true, "slot": "sub_alt", "do": "Guillotine"}, {"alt": true, "slot": "sub_fourth", "do": "Arm-in guillotine"}]},
	# Operator 19/12/2026: "adicione no learn to play como funciona o ACT pois hoje está
	# implicito" (RangeLetters). Any of the three entries completes it.
	{"title": "Read the range: A C T", "group": 0, "distance": 2.4,
		"intro": "Three letters sit over your stamina bar. Grey: out of reach. Amber: in reach. Green: the ideal distance.",
		"steps": [{"keys": "LS", "do": "Walk in and out and watch each letter change colour."},
			{"slot": "sub_alt", "do": "A, attack: the kani basami, from the longest range."},
			{"alt": true, "slot": "takedown", "do": "T, takedown: the double leg."},
			{"alt": true, "slot": "minor", "do": "C, clinch: the collar tie, from up close."}],
		"outro": "Enter on green: Red gets 4 fewer frames to defend."},
]


static func course(in_gi: bool) -> Array[Dictionary]:
	return GiLessons.TABLE if in_gi else TABLE


static func order(lessons: Array[Dictionary] = TABLE) -> Array[int]:
	## Lesson indices as the browser lists them: by group, then table order.
	var out: Array[int] = []
	for group: int in range(GROUPS.size()):
		out.append_array(in_group(group, lessons))
	return out


static func in_group(group: int, lessons: Array[Dictionary] = TABLE) -> Array[int]:
	var out: Array[int] = []
	for index: int in range(lessons.size()):
		if int(lessons[index]["group"]) == group:
			out.append(index)
	return out


static func shown_clips(lesson: Dictionary, event: String) -> Dictionary:
	## {clip of the route: technique the lesson talks about} (UfcGround.taught).
	## Example: "Knee cut and De La Riva pass" -> {"HA202_00": "GI_51", "HA203_00": "GI_47"}
	var out: Dictionary = {}
	for step: Dictionary in (lesson["steps"] as Array) + [red_step(lesson)]:
		if str(step.get("clip", "")) != "":
			var route: Dictionary = routes_of(lesson, step, event).get(slot_of(lesson, step, event), {})
			out[str(_showing(route, step, lesson).get("clip", ""))] = step["clip"]
	return out


static func red_step(lesson: Dictionary) -> Dictionary:
	## What Red does over and over in a lesson of the defence, as a step.
	return {"slot": lesson.get("red_slot", ""), "clip": lesson.get("clip", ""), "track": "A" if lesson.get("bottom", false) else "B"}


static func slot_of(lesson: Dictionary, step: Dictionary, event: String = "") -> String:
	## The route slot of a step, "" when it asks for none. BeJJ's own moves are numbered when the library
	## is built, so their steps name the technique alone and the slot is the one that shows it.
	## Example: slot_of(lesson, {"clip": "GI_48"}, "ibjjf_gi") -> "cmd1961"
	if step.has("slot") or not step.has("clip"):
		return str(step.get("slot", ""))
	var routes: Dictionary = routes_of(lesson, step, event)
	for slot: String in routes:
		if _shows(routes[slot], step, lesson):
			return slot
	return ""


static func _showing(route: Dictionary, step: Dictionary, lesson: Dictionary) -> Dictionary:
	## Of the holds that share an input of the gi, the one shown by the step's technique.
	for hold: Dictionary in route.get("variants", []):
		if _shows(hold, step, lesson):
			return hold
	return route


static func _shows(route: Dictionary, step: Dictionary, lesson: Dictionary) -> bool:
	var names: Array[String] = [str(step["clip"]), str(step["clip"]) + "_ATTEMPT_00"]
	var clip: String = str(route.get("clip", ""))
	var takes: Array = UfcGround.takes_for(str(step.get("at", start_state(lesson))), track_of(lesson, step), clip, true)
	return clip in names or takes.any(func(take: Dictionary) -> bool: return take["clip"] in names)


static func track_of(lesson: Dictionary, step: Dictionary) -> String:
	return str(step.get("track", "B" if lesson.get("bottom", false) else "A"))


static func routes_of(lesson: Dictionary, step: Dictionary, event: String = "") -> Dictionary:
	## The routes open to who does the step, where he does it, under the rules `event`.
	return GrapplingArena._routes_for_track(str(step.get("at", start_state(lesson))), track_of(lesson, step), event)


static func rows(lesson: Dictionary, event: String = "") -> Array[Dictionary]:
	## The card's command rows: {"keys", "do", "alt", "at"} with the pad input resolved;
	## "at" is the position the command belongs to (the same input does another move
	## elsewhere: L2 + RS ↓ in double underhooks is not the drag from the back).
	var out: Array[Dictionary] = []
	for step: Dictionary in lesson["steps"]:
		var at: String = str(step.get("at", start_state(lesson)))
		out.append({"keys": keys_for(lesson, step, event), "do": str(step["do"]), "alt": bool(step.get("alt", false)), "at": at})
	return out


static func start_state(lesson: Dictionary) -> String:
	return str(lesson.get("start", "NEUTRAL"))


static func keys_for(lesson: Dictionary, step: Dictionary, event: String = "") -> String:
	## Pad input of a step, from ControlScheme ("" when the route is missing).
	if step.has("keys"):
		return str(step["keys"])
	var state: String = str(step.get("at", start_state(lesson)))
	return ControlScheme.glyph(routes_of(lesson, step, event), state, slot_of(lesson, step, event))


static func cue(lesson: Dictionary) -> String:
	## Card text: intro, then one "<input>   <what the body does>" per step.
	var lines: PackedStringArray = PackedStringArray()
	if lesson.has("intro"):
		lines.append(LocalText.message(str(lesson["intro"])))
	for step: Dictionary in lesson["steps"]:
		lines.append("%s   %s" % [keys_for(lesson, step), LocalText.message(str(step["do"]))])
	if lesson.has("outro"):
		lines.append(LocalText.message(str(lesson["outro"])))
	return "\n".join(lines)


static func reached(lesson: Dictionary, state: String, blue_track: String, visited: Dictionary) -> bool:
	## True in a goal position, in the lesson's role, after its "via" position.
	if not lesson.has("goal") or state not in (lesson["goal"] as Array):
		return false
	if lesson.has("via") and not visited.has(lesson["via"]):
		return false
	var top: Variant = lesson.get("top", true)
	return top == null or state == "NEUTRAL" or (blue_track == "A") == bool(top)
