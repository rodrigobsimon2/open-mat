class_name PracticeLessons
extends RefCounted
## The Learn to Play lessons as one table: what each one is about, where the pair starts, what the
## player does and what counts as done. Redone on 29/12/2026 (operator: "separando por conceitos,
## começando pelo básico, mais intuitivo, ensinando para uma pessoa que seja leiga em grappling
## mesmo, coloque para repetir o mesmo movimento 3x"): one move a lesson, REPS times, the concepts
## in the order someone who never saw the sport needs them. No text names a button: the coach asks
## the player's MoveLoadout, so the card and the pad beside it always show what the pad does.
## Three courses: this table is the basic one, every position follows it (PracticePositions, operator
## 29/12/2026) and the free practice ends the list. `all` is the whole of it, `groups` its concepts.
## Fields:
##   id                         name kept in the saved progress and used by the academy's drills
##   idea                       what it is and why, for who never heard of it
##   start / bottom             position, Blue underneath
##   distances                  standing gap (m) of each repetition
##   steps                      {"to": next position} or {"slot"} (submissions, let go) or {"keys"},
##                              with "do", what the body does, and "at" when it is another position
##   goal / top                 positions that count as done, Blue's role there (default on top;
##                              null either)
##   via                        position to pass through
##   rule                       done some other way (PracticeRules)
##   slow                       Red's move runs in slow motion until the answer (PracticeCoach)
##   red_slot                   Red tries this route every few seconds; "defense": "block" counts
##                              the first block, otherwise the goal does
## Example: PracticeLessons.rows(PracticeLessons.named("mount"))

const REPS: int = 3
const FREE: String = "free"
## The concepts, in teaching order: [name, what it is about].
const GROUPS: Array[Dictionary] = [
	{"title": "FIRST STEPS", "idea": "Get close, grab and let go."},
	{"title": "TAKEDOWNS", "idea": "Bring Red to the mat and land on top."},
	{"title": "ON TOP", "idea": "Climb from the legs to the back, one position at a time."},
	{"title": "UNDERNEATH", "idea": "On your back the fight goes on. Get out or turn it around."},
	{"title": "DEFENSE", "idea": "Red attacks too. Stop the move as it starts."},
	{"title": "SUBMISSIONS", "idea": "Make Red tap and the fight is over."},
	{"title": "SPECIAL MOVES", "idea": "The flashiest ones have a button of their own."},
]
const FREE_GROUP: Dictionary = {"title": "FREE PRACTICE", "idea": "No lesson, just you and a partner."}
## The three courses, as the browser's tabs.
enum Course { BASIC, POSITIONS, FREE }
const TABLE: Array[Dictionary] = [
	{"id": "walk", "title": "Move around", "group": 0, "rule": "walk",
		"idea": "You attack from up close and rest from afar.",
		"steps": [{"keys": "LS", "do": "Walk around the mat."}]},
	{"id": "grab", "title": "Grab Red", "group": 0, "goal": ["CLINCH_OVERUNDER"],
		"idea": "Nobody goes down without a grip. Two fighters holding each other on their feet are in the clinch.",
		"steps": [{"to": "CLINCH_OVERUNDER", "do": "Reach in: one arm under, one arm over."}]},
	{"id": "neck", "title": "Same gesture, other move", "group": 0, "goal": ["CLINCH_L_SCT"],
		"idea": "Holding a button on the shoulder of the pad changes what the gesture does. Here it grabs the neck.",
		"steps": [{"to": "CLINCH_L_SCT", "do": "Put a hand behind Red's neck: the collar tie."}]},
	{"id": "let_go", "title": "Let go", "group": 0, "start": "CLINCH_L_SCT", "goal": ["NEUTRAL"],
		"idea": "Bad grip? Push away and start again.",
		"steps": [{"slot": "escape", "do": "Push off and break the grip."}]},
	{"id": "distance", "title": "Read the distance", "group": 0, "rule": "range", "distances": [2.4, 1.0, 2.9],
		"idea": "The letters over your stamina bar say what reaches Red: A attack, C clinch, T takedown. Grey does not reach, amber reaches, green is perfect.",
		"steps": [{"keys": "LS", "do": "Walk until the T turns green and stay there."}]},
	{"id": "double_leg", "title": "Double leg", "group": 1, "rule": "takedown", "distances": [2.4],
		"idea": "The most common takedown: duck under the arms and take both legs.",
		"steps": [{"keys": "LS", "do": "Step in until the T turns green."},
			{"slot": "takedown", "do": "Shoot and drive through both legs."}]},
	{"id": "reap", "title": "Reap the leg", "group": 1, "start": "CLINCH_L_SCT", "goal": ["GROUND_SIDECTRL"],
		"idea": "With a hand on the neck, sweep the leg that holds Red up.",
		"steps": [{"slot": "takedown", "do": "Step across and reap the outside leg."}]},
	{"id": "hip_throw", "title": "Hip throw", "group": 1, "start": "CLINCH_OVERUNDER", "goal": ["GROUND_SIDECTRL"],
		"idea": "With one arm under and one over, your hip is the lever.",
		"steps": [{"slot": "takedown", "do": "Turn in, load Red on your hip and throw."}]},
	{"id": "inside_trip", "title": "Inside trip", "group": 1, "start": "CLINCH_OVERUNDER", "goal": ["GROUND_HALFGUARD"],
		"idea": "Same grip, the opposite gesture: now Red falls backwards.",
		"steps": [{"to": "GROUND_HALFGUARD", "do": "Hook the leg from inside and push."}]},
	{"id": "back_standing", "title": "Get behind Red", "group": 1, "start": "CLINCH_D_UNDER", "via": "CLINCH_BACK", "goal": ["GROUND_BACKSIDECTRL"],
		"idea": "With both arms under Red's, walk to the back: from there Red cannot grab you.",
		"steps": [{"to": "CLINCH_BACK", "do": "Duck under the arm and go behind."},
			{"to": "GROUND_BACKSIDECTRL", "at": "CLINCH_BACK", "do": "Drag Red to the mat."}]},
	{"id": "pull_guard", "title": "Pull guard", "group": 1, "start": "CLINCH_L_SCT", "goal": ["GROUND_OPENGUARDCLINCH"], "top": false,
		"idea": "You may also go down on purpose, with your legs around Red. That is the guard, and you can attack from it.",
		"steps": [{"slot": "pull", "do": "Sit down and close your legs around Red."}]},
	{"id": "pull_open", "title": "Pull open guard", "group": 1, "start": "CLINCH_L_SCT", "goal": ["GROUND_DELARIVAGUARD"], "top": false,
		"idea": "The same grip on the neck, another guard: sit down with your feet on Red.",
		"steps": [{"to": "GROUND_DELARIVAGUARD", "do": "Hold the neck, sit down and hook the leg."}]},
	{"id": "pull_half", "title": "Pull half guard", "group": 1, "start": "CLINCH_OVERUNDER", "goal": ["GROUND_HALFGUARD"], "top": false,
		"idea": "With an arm under Red's you sit into the half guard: one of Red's legs trapped between yours.",
		"steps": [{"to": "GROUND_HALFGUARD", "do": "Sit to the side and catch the leg."}]},
	{"id": "open_guard", "title": "Open the legs", "group": 2, "start": "GROUND_OPENGUARDCLINCH", "goal": ["GROUND_DELARIVAGUARD"],
		"idea": "Red's legs locked around you are the closed guard. You go nowhere until they open.",
		"steps": [{"to": "GROUND_DELARIVAGUARD", "do": "Trap a hand, stand up and the legs open."}]},
	{"id": "pass_open", "title": "Pass the legs", "group": 2, "start": "GROUND_DELARIVAGUARD", "goal": ["GROUND_SIDECTRL"],
		"idea": "Getting past the legs is passing the guard. You land in side control: chest on chest.",
		"steps": [{"to": "GROUND_SIDECTRL", "do": "Throw the legs aside and go around."}]},
	{"id": "pass_guard", "title": "Open and pass", "group": 2, "start": "GROUND_OPENGUARDCLINCH", "via": "GROUND_DELARIVAGUARD", "goal": ["GROUND_SIDECTRL"],
		"idea": "Now both in a row. A good attack never stops at the first move.",
		"steps": [{"to": "GROUND_DELARIVAGUARD", "do": "Stand up and open the legs."},
			{"to": "GROUND_SIDECTRL", "at": "GROUND_DELARIVAGUARD", "do": "Throw them aside and pass."}]},
	{"id": "half_pass", "title": "Free your leg", "group": 2, "start": "GROUND_HALFGUARD", "goal": ["GROUND_SIDECTRL"],
		"idea": "Red holds only one of your legs: that is the half guard. Free it and you are past.",
		"steps": [{"to": "GROUND_SIDECTRL", "do": "Pull the knee out and flatten Red."}]},
	{"id": "mount", "title": "Mount", "group": 2, "start": "GROUND_SIDECTRL", "goal": ["GROUND_MOUNT"],
		"idea": "Sitting on Red's belly is the mount, one of the two best places there are.",
		"steps": [{"to": "GROUND_MOUNT", "do": "Slide your knee across the belly and sit up."}]},
	{"id": "mount_to_back", "title": "Take the back", "group": 2, "start": "GROUND_MOUNT", "goal": ["GROUND_BACKMOUNTNORMAL"],
		"idea": "The other best place is the back: Red cannot see you nor reach you.",
		"steps": [{"to": "GROUND_BACKMOUNTNORMAL", "do": "Follow as Red turns and put your feet inside."}]},
	{"id": "turtle_back", "title": "Attack the turtle", "group": 2, "start": "GROUND_BACKSIDECTRL", "goal": ["GROUND_BACKMOUNTNORMAL"],
		"idea": "Red on the knees, curled up, is the turtle. The back is right there.",
		"steps": [{"to": "GROUND_BACKMOUNTNORMAL", "do": "Put your feet inside, chest glued to Red."}]},
	{"id": "hold", "title": "Hold the position", "group": 2, "start": "GROUND_SIDECTRL", "red_slot": "cmd1006", "defense": "block",
		"idea": "Getting there is half the work. Red tries to leave every few seconds.",
		"steps": [{"keys": "R2", "do": "Squeeze as Red moves and nothing changes."}]},
	{"id": "sweep", "title": "Sweep", "group": 3, "start": "GROUND_OPENGUARDCLINCH", "bottom": true, "goal": ["GROUND_SIDECTRL"],
		"idea": "With your legs around Red you are in the guard. A sweep turns Red over and you end on top.",
		"steps": [{"to": "GROUND_SIDECTRL", "do": "Take the balance away and roll on top."}]},
	{"id": "recover", "title": "Bring the guard back", "group": 3, "start": "GROUND_SIDECTRL", "bottom": true, "goal": ["GROUND_OPENGUARDCLINCH"], "top": false,
		"idea": "Red passed your legs. Put them back between you two.",
		"steps": [{"to": "GROUND_OPENGUARDCLINCH", "do": "Slide your hips away and close your legs around Red."}]},
	{"id": "mount_escape", "title": "Escape the mount", "group": 3, "start": "GROUND_MOUNT", "bottom": true, "goal": ["GROUND_HALFGUARD"], "top": false,
		"idea": "Red sits on you: do not stay there. Catch one leg and breathe.",
		"steps": [{"to": "GROUND_HALFGUARD", "do": "Trap a leg between your knees."}]},
	{"id": "half_sweep", "title": "Turn the half guard", "group": 3, "start": "GROUND_HALFGUARD", "bottom": true, "goal": ["GROUND_HALFGUARD"],
		"idea": "Holding one leg you can still turn Red over.",
		"steps": [{"to": "GROUND_HALFGUARD", "do": "Get under Red and roll through."}]},
	{"id": "turtle_escape", "title": "Out of the turtle", "group": 3, "start": "GROUND_BACKSIDECTRL", "bottom": true, "goal": ["GROUND_SIDECTRL"],
		"idea": "You are on your knees with Red on your back. Move before the feet come in.",
		"steps": [{"to": "GROUND_SIDECTRL", "do": "Sit through and come out on top."}]},
	{"id": "back_escape", "title": "Escape the back", "group": 3, "start": "GROUND_BACKMOUNTNORMAL", "bottom": true, "goal": ["GROUND_OPENGUARD"],
		"idea": "The worst place to be. Get your back on the mat and turn to face Red.",
		"steps": [{"to": "GROUND_OPENGUARD", "do": "Slide your shoulders to the mat and turn in."}]},
	{"id": "stand_up", "title": "Stand up", "group": 3, "start": "GROUND_OPENGUARD", "bottom": true, "goal": ["NEUTRAL"],
		"idea": "When the ground is going badly, go back to your feet.",
		"steps": [{"slot": "escape", "do": "Put a hand on the mat, pull your hips out and stand."}]},
	{"id": "sprawl", "title": "Stop the takedown", "group": 4, "red_slot": "takedown", "defense": "block",
		"idea": "Red dives at your legs every few seconds. Throwing your legs back is the sprawl.",
		"steps": [{"keys": "R2", "do": "Squeeze as the shot starts."}]},
	{"id": "block_pass", "title": "Block a move", "group": 4, "start": "GROUND_SIDECTRL", "bottom": true, "red_slot": "major", "defense": "block",
		"idea": "The same button stops moves on the ground. Red tries to mount you.",
		"steps": [{"keys": "R2", "do": "Squeeze as Red moves and stay where you are."}]},
	{"id": "reverse", "title": "Block and reverse", "group": 4, "start": "GROUND_SIDECTRL", "bottom": true, "red_slot": "major", "slow": true, "goal": ["GROUND_SIDECTRL"],
		"idea": "Better than stopping is ending on top. It has to be early, so here Red moves in slow motion. It costs twice the stamina.",
		"steps": [{"keys": "R2 + RS", "do": "Both together, right at the start of the move."}]},
	{"id": "choke", "title": "Rear naked choke", "group": 5, "rule": "tap", "start": "GROUND_BACKMOUNTNORMAL", "hold": ["SUBMIT_RNC"],
		"idea": "The most famous submission, from the back. Blue chases red on the ring: keep them together until Red taps.",
		"steps": [{"slot": "sub", "do": "Slide the arm under the chin."},
			{"keys": "RS", "at": "SUBMIT_RNC", "do": "Push to run after the red arc. Ease off to stay on it."}]},
	{"id": "kimura", "title": "Kimura", "group": 5, "rule": "tap", "start": "GROUND_SIDECTRL", "hold": ["SUBMIT_KIMURA_SIDE"],
		"idea": "A lock on the shoulder, from side control. The same button always starts a submission.",
		"steps": [{"slot": "sub", "do": "Trap the arm and bend it."},
			{"keys": "RS", "at": "SUBMIT_KIMURA_SIDE", "do": "Run after the red arc until Red taps."}]},
	{"id": "armbar", "title": "Armbar", "group": 5, "start": "GROUND_MOUNT", "goal": ["SUBMIT_ARMBAR_MOUNT"],
		"idea": "Each position has up to three submissions. This one stretches the elbow.",
		"steps": [{"slot": "sub_alt", "do": "Swing a leg over the head and fall back with the arm."}]},
	{"id": "triangle", "title": "Triangle", "group": 5, "start": "GROUND_OPENGUARDCLINCH", "bottom": true, "goal": ["SUBMIT_TRIANGLE_GUARD"],
		"idea": "Who is underneath attacks too: your legs close around the neck and one arm.",
		"steps": [{"slot": "sub", "do": "Lock your legs around the neck."}]},
	{"id": "chain", "title": "One attack into another", "group": 5, "start": "GROUND_OPENGUARDCLINCH", "bottom": true, "via": "SUBMIT_TRIANGLE_GUARD",
		"goal": ["SUBMIT_ARMBAR_GUARD"], "idea": "Red defends the first one and leaves the arm for the second.",
		"steps": [{"slot": "sub", "do": "Lock the triangle."},
			{"slot": "sub_fourth", "at": "SUBMIT_TRIANGLE_GUARD", "track": "A", "do": "Switch to the arm."}]},
	{"id": "kneebar", "title": "Kneebar", "group": 5, "start": "GROUND_HALFGUARD", "goal": ["SUBMIT_KNEEBAR"],
		"idea": "Legs can be attacked too. This one stretches the knee.",
		"steps": [{"slot": "sub_alt", "do": "Turn, hug the leg and fall back."}]},
	{"id": "guillotine", "title": "Guillotine", "group": 5, "start": "GROUND_SPRAWLNORMAL", "goal": ["SUBMIT_LINEAR_GUILLOTINECHOKE"],
		"idea": "After you stop a takedown, Red's head is under your chest. Take the neck.",
		"steps": [{"slot": "sub_alt", "do": "Wrap the neck and squeeze."}]},
	{"id": "survive", "title": "Escape a submission", "group": 5, "rule": "slip", "start": "SUBMIT_KIMURA_SIDE", "bottom": true,
		"idea": "Now Red has your arm. You are still blue, but this time you run.",
		"steps": [{"keys": "RS", "do": "Keep your blue arc away from the red one."}]},
	{"id": "flying_armbar", "title": "Flying armbar", "group": 6, "start": "CLINCH_L_SCT", "goal": ["SUBMIT_ARMBAR_GUARD"],
		"idea": "Special moves are risky and beautiful. In the career you buy them in the STORE.",
		"steps": [{"slot": "sub", "do": "Jump, throw a leg over the head and hang on the arm."}]},
	{"id": "kani_basami", "title": "Kani basami", "group": 6, "distances": [1.5], "goal": ["SUBMIT_INSIDE_HEELHOOK"],
		"idea": "A scissor on the legs that falls straight into a leg lock. The A over your bar must be green.",
		"steps": [{"slot": "sub_alt", "do": "Scissor Red's legs and take the foot."}]},
	{"id": "pull_deep", "title": "Pull deep half guard", "group": 6, "start": "CLINCH_OVERUNDER", "goal": ["GROUND_DEEPHALFGUARD"], "top": false,
		"idea": "From the underhook too, but all the way under Red's hips. It is a special move.",
		"steps": [{"to": "GROUND_DEEPHALFGUARD", "do": "Slide under Red and hug the leg."}]},
]
const FREE_PRACTICE: Dictionary = {"id": FREE, "title": "Free practice",
	"idea": "Use what you learned. Moves, in the pause menu, lists what each position offers.",
	"steps": [{"keys": "OPTIONS", "do": "Pause and open Moves."}]}
static var _all: Array[Dictionary] = []


static func all() -> Array[Dictionary]:
	## Every lesson, in the order they follow one another.
	if _all.is_empty():
		_all.assign(TABLE)
		_all.append_array(PracticePositions.lessons(GROUPS.size()))
		_all.append(FREE_PRACTICE.merged({"group": groups().size() - 1}))
	return _all


static func groups() -> Array[Dictionary]:
	var out: Array[Dictionary] = []
	out.assign(GROUPS + PracticePositions.GROUPS + [FREE_GROUP])
	return out


static func course_of(group: int) -> Course:
	if group < GROUPS.size():
		return Course.BASIC
	return Course.POSITIONS if group < GROUPS.size() + PracticePositions.GROUPS.size() else Course.FREE


static func in_course(course: Course) -> Array[Dictionary]:
	return all().filter(func(entry: Dictionary) -> bool: return course_of(int(entry["group"])) == course)


static func finished(course: Course, done: Dictionary) -> int:
	## How many lessons of a course are done.
	return in_course(course).filter(func(entry: Dictionary) -> bool: return done.has(entry["id"])).size()


static func first_missing(done: Dictionary) -> int:
	## Where he goes on: the first lesson he has not done, the free practice when there is none.
	return all().find_custom(func(entry: Dictionary) -> bool: return not done.has(entry["id"]))


static func title(entry: Dictionary) -> String:
	## In the player's language; a position says which side of it. title(…) -> "Half Guard · on top"
	var name: String = LocalText.message(str(entry["title"]))
	if not entry.has("every") or start_state(entry) == "NEUTRAL":
		return name
	return name + LocalText.message(" · bottom" if entry["bottom"] else " · on top")


static func index(id: String) -> int:
	return all().find_custom(func(entry: Dictionary) -> bool: return entry["id"] == id)


static func named(id: String) -> Dictionary:
	return all()[index(id)]


static func in_group(group: int) -> Array[int]:
	var out: Array[int] = []
	for at: int in range(all().size()):
		if int(all()[at]["group"]) == group:
			out.append(at)
	return out


static func start_state(lesson: Dictionary) -> String:
	return str(lesson.get("start", "NEUTRAL"))


static func distance(lesson: Dictionary, rep: int = 0) -> float:
	var all: Array = lesson.get("distances", [StandingEntry.DEFENDER_IDLE_GAP_M])
	return float(all[rep % all.size()])


static func rows(lesson: Dictionary, loadout: MoveLoadout = null) -> Array[Dictionary]:
	## The card's command rows: {"keys", "do", "at"} with the pad input resolved; "at" is the
	## position the command belongs to (the same input does another move elsewhere).
	if lesson.has("every"):
		return PracticePositions.rows(lesson, loadout)
	var out: Array[Dictionary] = []
	for step: Dictionary in lesson["steps"]:
		out.append({"keys": keys_for(lesson, step, loadout), "do": str(step["do"]), "at": _place(lesson, step)})
	return out


static func _place(lesson: Dictionary, step: Dictionary) -> String:
	return str(step.get("at", start_state(lesson)))


static func slot_for(lesson: Dictionary, step: Dictionary, loadout: MoveLoadout = null) -> String:
	## The route a step asks for: its own slot, or the command that leads to the position it names
	## with Blue in the lesson's role. "" when the pad does not reach it.
	if step.has("slot"):
		return str(step["slot"])
	var routes: Dictionary = _routes(lesson, step, loadout)
	var bottom: bool = lesson.get("top", true) == false and str(step["to"]) in (lesson["goal"] as Array)
	for slot: String in routes:
		var entry: Dictionary = routes[slot]
		if entry.has("input") and str(entry["next"]) == str(step["to"]) and str(entry.get("then", "A")) == ("B" if bottom else "A"):
			return slot
	return ""


static func _routes(lesson: Dictionary, step: Dictionary, loadout: MoveLoadout) -> Dictionary:
	var track: String = str(step.get("track", "B" if lesson.get("bottom", false) else "A"))
	return (loadout if loadout != null else MoveLoadout.new()).routes(_place(lesson, step), track)


static func keys_for(lesson: Dictionary, step: Dictionary, loadout: MoveLoadout = null) -> String:
	## Pad input of a step, from ControlScheme ("" when the route is missing).
	if step.has("keys"):
		return str(step["keys"])
	return ControlScheme.glyph(_routes(lesson, step, loadout), _place(lesson, step), slot_for(lesson, step, loadout))


static func reached(lesson: Dictionary, state: String, blue_track: String, visited: Dictionary) -> bool:
	## True in a goal position, in the lesson's role, after its "via" position.
	if not lesson.has("goal") or state not in (lesson["goal"] as Array):
		return false
	if lesson.has("via") and not visited.has(lesson["via"]):
		return false
	var top: Variant = lesson.get("top", true)
	return top == null or state == "NEUTRAL" or (blue_track == "A") == bool(top)


static func strayed(lesson: Dictionary, state: String, blue_track: String) -> bool:
	## He did some other move: the pair is where the lesson never goes.
	var known: Array = [start_state(lesson), str(lesson.get("via", ""))] + (lesson.get("goal", []) as Array) + (lesson.get("hold", []) as Array)
	if state not in known:
		return true
	var bottom: bool = lesson.get("bottom", false)
	return state == start_state(lesson) and state != "NEUTRAL" and not state.begins_with("SUBMIT_") and (blue_track == "B") != bottom
