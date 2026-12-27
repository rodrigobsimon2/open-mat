class_name GiSubmissions
extends RefCounted
## The submissions of a gi bout on the four R3 inputs of the no-gi game (operator 27/12/2026: "Alguns
## comandos ficam dificeis, tipo as finalizações, precisamos deixar os controles parelhos entre si para que
## não fique parecendo outro game"; until then the gi reached eight, half of them with RS to the side).
## R3 and L1 + R3 ask for what they ask without the gi, L2 + R3 is always the collar and L1 + L2 + R3 the
## other hold the cloth gives. Holds of the same kind share an input and take turns (UfcGround.variant).
## A position that is not here has its four holds or fewer as they come.
## Example: PLAN["GROUND_SIDECTRL|A"][2] -> ["GI_COLLARCHOKE_SIDE"]

const PREFIX: String = "SUBMIT_"
const NAMES_SHOWN: int = 2
## "position|role" -> holds of each input, in the order of ControlScheme.SUB_SLOTS.
const PLAN: Dictionary = {
	"GROUND_OPENGUARD|A": [["KNEEBAR"], ["ARMBAR_MOUNT"], ["ACHILLES"], ["TOEHOLD"]],
	"GROUND_OPENGUARD|B": [["TRIANGLE_GUARD"], ["KIMURA_GUARD", "ARMBAR_GUARD"], ["OMOPLATA", "TOEHOLD"], ["LINEAR_GOGOPLATA_FROM_B", "LINEAR_GUILLOTINECHOKE"]],
	"GROUND_RIVASPIDERGUARD|A": [["GI_TRIANGLE_MOUNT"], [], ["ACHILLES"], ["TOEHOLD"]],
	"GROUND_RIVASPIDERGUARD|B": [["KNEEBAR"], ["GI_INVERTED_ARMLOCK_GUARD"], ["ACHILLES"], []],
	"GROUND_OPENGUARDCLINCH|B": [
		["TRIANGLE_GUARD", "OMOPLATA"], ["KIMURA_GUARD", "ARMBAR_GUARD", "GI_INVERTED_ARMLOCK_GUARD"], ["GI_COLLARCHOKE_GUARD"], ["GI_EZEKIELCHOKE_GUARD", "GI_WRISTLOCK_GUARD"],
	],
	"GROUND_HALFGUARD|A": [
		["KIMURA_HALF", "LINEAR_AMERICANA_FROM_HALFGUARD_A"], ["KNEEBAR", "TOEHOLD", "ACHILLES"],
		["GI_COLLARCHOKE_HALF", "GI_BASEBALLCHOKE_HALF"], ["GI_EZEKIELCHOKE_HALF", "GI_WRISTLOCK_HALF", "LINEAR_DARCECHORKE", "KATAGATAME_MOUNT"],
	],
	"GROUND_HALFGUARD|B": [["LINEAR_KIMURA_FROM_HALF_GUALD_B"], ["ARMBAR_GUARD"], ["GI_BASEBALLCHOKE_BOTTOM"], ["GI_BANANASPLIT_HALF"]],
	"GROUND_HALFGUARDCLINCH|A": [
		["KIMURA_HALF"], ["LINEAR_AMERICANA_FROM_HALFGUARD_A"],
		["GI_COLLARCHOKE_HALF", "GI_BASEBALLCHOKE_HALF"], ["GI_EZEKIELCHOKE_HALF", "GI_WRISTLOCK_HALF"],
	],
	"GROUND_HALFGUARDCLINCH|B": [["LINEAR_KIMURA_FROM_HALF_GUALD_B"], [], ["GI_BASEBALLCHOKE_BOTTOM"], ["GI_BANANASPLIT_HALF"]],
	"GROUND_SIDECTRL|A": [
		["KIMURA_SIDE", "LINEAR_AMERICANA_FROM_SIDECONTROL_A", "ARMBAR_MOUNT"], ["KATAGATAME_MOUNT", "INVERTED_TRIANGLE_SIDE", "LINEAR_GUILLOTINECHOKE"],
		["GI_COLLARCHOKE_SIDE"], ["GI_EZEKIELCHOKE_SIDE"],
	],
	"GROUND_BACKSIDECTRL|A": [
		["LINEAR_REA_NAKEDCHOKE_FACING_UPWARD", "LINEAR_ARMTRAPREARNAKEDCHOKE", "LINEAR_PIGGYBACKCHOKE"], ["ARMBAR_GUARD", "ARMBAR_MOUNT"],
		["GI_CLOCKCHOKE_TURTLE"], ["GI_CRUCIFIXCHOKE_TURTLE", "GUILLOTINE_SPRAWL", "LINEAR_PERUVIANNECKTIE"],
	],
	"GROUND_BACKMOUNTNORMAL|A": [["RNC", "LINEAR_ARMTRAPREARNAKEDCHOKE", "LINEAR_PIGGYBACKCHOKE"], ["ARMBAR_MOUNT", "ARMBAR_GUARD"], [], []],
	"GROUND_BACKMOUNTFACEUP|A": [
		["LINEAR_REA_NAKEDCHOKE_FACING_UPWARD", "LINEAR_ARMTRAPREARNAKEDCHOKE"], ["ARMBAR_MOUNT", "ARMBAR_GUARD"],
		["GI_COLLARCHOKE_BACK", "GI_BOWANDARROWCHOKE_BACK"], ["GI_TRIANGLE_BACK"],
	],
	"GROUND_BACKMOUNTFACEUPBODYTRIANGLE|A": [
		["LINEAR_REA_NAKEDCHOKE_FACING_UPWARD", "LINEAR_ARMTRAPREARNAKEDCHOKE"], ["ARMBAR_MOUNT", "ARMBAR_GUARD"],
		["GI_COLLARCHOKE_BACK", "GI_BOWANDARROWCHOKE_BACK"], ["GI_TRIANGLE_BACK"],
	],
	"GROUND_MOUNT|A": [
		["KATAGATAME_MOUNT", "GI_TRIANGLE_MOUNT", "LINEAR_GOGOPLATA_FROM_A"], ["ARMBAR_MOUNT", "LINEAR_AMERICANA_FROM_SIDECONTROL_A"],
		["GI_COLLARCHOKE_MOUNT"], ["GI_EZEKIELCHOKE_MOUNT", "GI_WRISTLOCK_MOUNT"],
	],
	"GROUND_MOUNTCLINCH|A": [
		["KATAGATAME_MOUNT", "GI_TRIANGLE_MOUNT"], ["ARMBAR_MOUNT", "ARMBAR_GUARD"],
		["GI_COLLARCHOKE_MOUNT"], ["GI_EZEKIELCHOKE_MOUNT", "GI_WRISTLOCK_MOUNT"],
	],
}


static func arrange(routes: Dictionary, spare: Array[Dictionary], state: String, role: String) -> void:
	## Puts the position's submissions, placed in `routes` or left out for want of a slot, where the plan
	## wants them.
	var plan: Array = PLAN.get("%s|%s" % [state, role], [])
	if plan.is_empty():
		return
	var holds: Dictionary = _holds_of(routes, spare)
	for index: int in plan.size():
		var sharing: Array = (plan[index] as Array).filter(func(name: String) -> bool: return holds.has(PREFIX + name))
		if not sharing.is_empty():
			routes[ControlScheme.SUB_SLOTS[index]] = _shared(sharing.map(func(name: String) -> Dictionary: return holds[PREFIX + name]))


static func _holds_of(routes: Dictionary, spare: Array[Dictionary]) -> Dictionary:
	## Takes them off their slots: hold -> entry.
	var holds: Dictionary = {}
	for slot: String in ControlScheme.SUB_SLOTS:
		if routes.has(slot):
			holds[str(routes[slot]["next"])] = routes[slot]
			routes.erase(slot)
	for entry: Dictionary in spare:
		holds.get_or_add(str(entry["next"]), entry)
	return holds


static func _shared(sharing: Array) -> Dictionary:
	## One input for several holds: named after all of them.
	if sharing.size() == 1:
		return sharing[0]
	var entry: Dictionary = (sharing[0] as Dictionary).duplicate()
	entry["variants"] = sharing
	return entry


static func label(entry: Dictionary) -> String:
	## "Kimura / Armbar", each name in the player's language and no more than fit in a row of the Moves
	## list; "" for an input with one hold.
	var names: PackedStringArray = []
	for one: Dictionary in entry.get("variants", []):
		var name: String = LocalText.message(OriginalRoutes.title(str(one["next"])))
		if name not in names:
			names.append(name)
	return " / ".join(names.slice(0, NAMES_SHOWN)) + (" / …" if names.size() > NAMES_SHOWN else "")
