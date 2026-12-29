class_name PracticePositions
extends RefCounted
## The complete course of Learn to Play, after the basic one (operator 29/12/2026: "após terminar o
## curso básico, vamos pro curso completo escolhendo por posição", "tem que ser todas"): one lesson
## for each position and each side of it, a list of every command the pad has there. The commands come
## from MoveTable and the player's MoveLoadout, so a new move of the game is in the course by itself.
## Each one is done once, in any order (PracticeChecklist).
## Example: PracticePositions.rows(PracticeLessons.named("GROUND_HALFGUARD|B")).size() -> 9

const GROUPS: Array[Dictionary] = [
	{
		"title": "STANDING",
		"idea": "On your feet: apart, or holding each other in the clinch.",
		"states":
		[
			"NEUTRAL",
			"CLINCH_OVERUNDER",
			"CLINCH_L_SCT",
			"CLINCH_MUE",
			"CLINCH_D_UNDER",
			"CLINCH_BODYLOCK",
			"CLINCH_BACK"
		],
	},
	{
		"title": "GUARDS",
		"idea": "The legs of who is underneath are between the two of you.",
		"states":
		[
			"GROUND_OPENGUARDCLINCH",
			"GROUND_OPENGUARD",
			"GROUND_DELARIVAGUARD",
			"GROUND_BUTTERFLYGUARDCLINCH",
			"GROUND_RUBBERGUARDCLINCH"
		],
	},
	{
		"title": "HALF GUARD",
		"idea": "One leg is trapped: halfway to the pass, halfway to the sweep.",
		"states": ["GROUND_HALFGUARD", "GROUND_HALFGUARDCLINCH", "GROUND_DEEPHALFGUARD"],
	},
	{
		"title": "SIDE CONTROL",
		"idea": "The legs were passed. Chest on chest, across the body.",
		"states": ["GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL"],
	},
	{
		"title": "MOUNT",
		"idea": "Sitting on the belly, the best place to attack from above.",
		"states": ["GROUND_MOUNT", "GROUND_MOUNTCLINCH", "GROUND_SALLAVERYCLINCH"],
	},
	{
		"title": "BACK AND TURTLE",
		"idea": "Behind, or over someone on hands and knees.",
		"states":
		[
			"GROUND_BACKMOUNTNORMAL",
			"GROUND_BACKMOUNTFACEUP",
			"GROUND_BACKMOUNTFACEUPBODYTRIANGLE",
			"GROUND_BACKSIDECTRL",
			"GROUND_SPRAWLNORMAL"
		],
	},
]
## Short names, for the list; the others use OriginalRoutes.title.
const NAMES: Dictionary = {
	"CLINCH_BODYLOCK": "Body lock",
	"CLINCH_BACK": "Behind, standing",
	"GROUND_HALFGUARDCLINCH": "Half guard, head held",
	"GROUND_MOUNTCLINCH": "Low mount",
	"GROUND_SALLAVERYCLINCH": "S-mount",
	"GROUND_BACKMOUNTFACEUP": "Back, face up",
	"GROUND_BACKMOUNTFACEUPBODYTRIANGLE": "Back, body triangle",
	"GROUND_BACKSIDECTRL": "Turtle",
}
const IDEAS: Dictionary = {
	"NEUTRAL": "Nobody holds anybody yet. What reaches Red depends on the distance.",
	"CLINCH_OVERUNDER":
	"One arm under and one arm over on each side. It is even: who moves first gains the grip.",
	"CLINCH_L_SCT":
	"A hand behind the neck steers the head, and where the head goes the body follows.",
	"CLINCH_MUE": "Both hands behind the neck, pulling the head down.",
	"CLINCH_D_UNDER": "Both arms under the other's: the strongest grip from the front.",
	"CLINCH_BODYLOCK": "Hands locked around the waist, ready to drag someone down.",
	"CLINCH_BACK": "One is behind the other, on their feet. The mat is close.",
	"GROUND_OPENGUARDCLINCH":
	"The legs are locked around the waist. Who is on top has to open them first.",
	"GROUND_OPENGUARD":
	"The legs are no longer locked. On your knees there, pass or stand up: waiting is stalling.",
	"GROUND_DELARIVAGUARD":
	"Who passes is standing, and the one underneath hooks a leg. The open guard starts here.",
	"GROUND_BUTTERFLYGUARDCLINCH": "The feet hook under the thighs, to lift who is on top.",
	"GROUND_RUBBERGUARDCLINCH": "A leg hugged up high keeps who is on top bent down.",
	"GROUND_HALFGUARD": "Who is on top has one leg trapped between the other's two.",
	"GROUND_HALFGUARDCLINCH": "Half guard chest to chest, with the head held. Less room for both.",
	"GROUND_DEEPHALFGUARD": "Who is underneath slid all the way under the hips, hugging the leg.",
	"GROUND_SIDECTRL": "Chest on chest, across the body, with no legs in the way.",
	"GROUND_NORTHSOUTHNORMAL": "Chest on chest, each one facing the other way.",
	"GROUND_MOUNT": "Sitting on the belly, with a knee on each side.",
	"GROUND_MOUNTCLINCH": "The mount with the chest down: harder to leave, slower to attack.",
	"GROUND_SALLAVERYCLINCH": "The mount with a knee up high, trapping an elbow.",
	"GROUND_BACKMOUNTNORMAL": "Behind, with both feet hooked inside the thighs.",
	"GROUND_BACKMOUNTFACEUP": "Back control with both of you facing the ceiling.",
	"GROUND_BACKMOUNTFACEUPBODYTRIANGLE":
	"The legs lock in a triangle around the waist, tighter than the hooks.",
	"GROUND_BACKSIDECTRL": "Curled up on knees and elbows, with the other one on top.",
	"GROUND_SPRAWLNORMAL": "What comes after a stopped takedown: the head stays under the chest.",
}


static func lessons(first_group: int) -> Array[Dictionary]:
	## The entries that go after the basic course; `first_group` is the place of GROUPS[0].
	var out: Array[Dictionary] = []
	for group: int in GROUPS.size():
		for state: String in GROUPS[group]["states"]:
			for role: String in ["A", "B"]:
				if not MoveTable.commands(state, role).is_empty():
					out.append(_entry(state, role, first_group + group))
	return out


static func _entry(state: String, role: String, group: int) -> Dictionary:
	return {
		"id": MoveTable.place(state, role),
		"title": str(NAMES.get(state, OriginalRoutes.title(state))),
		"group": group,
		"start": state,
		"bottom": role == "B",
		"every": true,
		"idea": IDEAS[state],
	}


static func rows(lesson: Dictionary, loadout: MoveLoadout = null) -> Array[Dictionary]:
	## Every command of the position, in the order of the table: {"keys", "do", "at", "slot", "gap"},
	## with the distance it is best from.
	var state: String = str(lesson["start"])
	var played: MoveLoadout = loadout if loadout != null else MoveLoadout.new()
	var routes: Dictionary = played.routes(state, "B" if lesson["bottom"] else "A")
	var out: Array[Dictionary] = []
	for slot: String in routes:
		var entry: Dictionary = routes[slot]
		if entry.has("input"):
			var gap: float = _gap(state, slot, entry)
			var line: Dictionary = {"keys": entry["input"], "do": entry["label"], "at": state}
			line.merge({"slot": slot, "gap": gap})
			out.append(line)
	out.sort_custom(
		func(one: Dictionary, other: Dictionary) -> bool:
			return MoveTable.ORDER.find(one["keys"]) < MoveTable.ORDER.find(other["keys"])
	)
	return out


static func _gap(state: String, slot: String, entry: Dictionary) -> float:
	if state != "NEUTRAL":
		return StandingEntry.DEFENDER_IDLE_GAP_M
	var sweet: Vector2 = StandingRange.sweet_spot(slot, entry)
	return (sweet.x + sweet.y) * 0.5
