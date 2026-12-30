class_name MoveCatalog
extends RefCounted
## Every animation each command of MoveTable can have, and what the career asks for the ones that are
## not basic. Operator 28/12/2026: "podemos trabalhar assim como no 2K, trabalhar com animações,
## comprar animações e substituir", "eu gostaria que tudo básico existisse", "quem não é leglocker
## consegue pular e dar uma leglock com kani basami, isso não deveria ser permitido até comprar essa
## animação e ter um certo atributo".
## Three kinds: the basic one of each command, free for everyone; other versions of it, that go to
## the same place; and the specials, on R1. The rivals and BoutSim do not pass through here.
## Example: MoveCatalog.commands("GROUND_HALFGUARD", "B")["L1 + RS ↑"][1].id -> "BJ_94"

## Mat Coins and least ratings: calibration, approved by the operator on 28/12/2026 and lowered on
## 29/12/2026 ("diminua os atributos para pegar as animações"): 60 in the area for a version, 75 and 70
## for a special. No build starts with a special, and every one gets there without training a cap.
const SPECIAL_PRICE: int = 6000
const VERSION_PRICE: int = 2000
const VERSION_RATING: int = 60
const SPECIALS: Array[Dictionary] = [
	{
		"id": "kani_basami",
		"title": "Kani Basami",
		"input": "R1 + R3",
		"at": ["NEUTRAL|A"],
		"clips": ["59000_00"],
		"needs": {"submission_offense": 75, "explosion": 70}
	},
	{
		"id": "flying_heel_hook",
		"title": "Flying Heel Hook",
		"input": "R1 + R3",
		"at": ["CLINCH_OVERUNDER|A", "CLINCH_OVERUNDER|B"],
		"clips": ["CE800_00", "CE810_00"],
		"needs": {"submission_offense": 75, "explosion": 70}
	},
	{
		"id": "flying_armbar",
		"title": "Flying Armbar",
		"input": "R1 + R3",
		"at": ["CLINCH_L_SCT|A", "CLINCH_L_SCT|B"],
		"clips": ["CB800_00", "CB810_00"],
		"needs": {"submission_offense": 75, "bottom_offense": 70}
	},
	{
		"id": "banana_split",
		"title": "Banana Split",
		"input": "R1 + R3",
		"at": ["GROUND_BACKSIDECTRL|A"],
		"clips": ["BJ_109_ATTEMPT_00"],
		"needs": {"submission_offense": 75, "top_offense": 70}
	},
	{
		"id": "back_triangle",
		"title": "Triangle from the Back",
		"input": "R1 + R3",
		"at": ["GROUND_BACKMOUNTFACEUP|A", "GROUND_BACKMOUNTFACEUPBODYTRIANGLE|A"],
		"clips": ["BJ_160_ATTEMPT_00"],
		"needs": {"submission_offense": 75, "bottom_offense": 70}
	},
	{
		"id": "jumping_triangle",
		"title": "Jumping Triangle",
		"input": "R1 + R3",
		"at": ["GROUND_OPENGUARD|A", "GROUND_DELARIVAGUARD|A"],
		"clips": ["BJ_56_ATTEMPT_00"],
		"needs": {"submission_offense": 75, "top_offense": 70}
	},
	{
		"id": "jumping_armbar",
		"title": "Jumping Armbar",
		"input": "R1 + R3",
		"at": ["GROUND_OPENGUARD|A", "GROUND_DELARIVAGUARD|A"],
		"clips": ["BJ_57_ATTEMPT_00"],
		"needs": {"submission_offense": 75, "top_offense": 70}
	},
	{
		"id": "deep_half_pull",
		"title": "Deep Half Guard Pull",
		"input": "R1 + RS ↓",
		"at": ["CLINCH_OVERUNDER|A"],
		"clips": ["BJ_18"],
		"needs": {"bottom_offense": 75}
	},
	{
		"id": "uchi_mata",
		"title": "Uchi Mata",
		"input": "R1 + RS ↑",
		"at": ["CLINCH_L_SCT|A"],
		"clips": ["BJ_8"],
		"needs": {"takedown_offense": 75, "clinch_offense": 70}
	},
	{
		"id": "tai_otoshi",
		"title": "Tai Otoshi",
		"input": "R1 + RS ↑",
		"at": ["CLINCH_L_SCT|A"],
		"clips": ["BJ_11"],
		"needs": {"takedown_offense": 75, "clinch_offense": 70}
	},
	{
		"id": "o_goshi",
		"title": "O Goshi",
		"input": "R1 + RS ↑",
		"at": ["CLINCH_L_SCT|A"],
		"clips": ["BJ_13"],
		"needs": {"takedown_offense": 75, "clinch_offense": 70}
	},
	{
		"id": "berimbolo",
		"title": "Berimbolo",
		"input": "R1 + RS ↑",
		"at": ["GROUND_DELARIVAGUARD|B"],
		"clips": ["BJ_53"],
		"needs": {"bottom_offense": 75, "explosion": 70}
	},
	{
		"id": "omoplata_sweep",
		"title": "Omoplata Sweep",
		"input": "R1 + RS ↑",
		"at": ["GROUND_OPENGUARDCLINCH|B"],
		"clips": ["BJ_65"],
		"needs": {"bottom_offense": 75, "submission_offense": 70}
	},
]
## Specials the game had before the STORE sold them: a career from then keeps them.
const OLD_SPECIALS: PackedStringArray = ["kani_basami", "flying_heel_hook", "flying_armbar"]
const TITLES: Dictionary = {
	"BJ_1": "Power Double Leg",
	"BJ_2": "Single Leg",
	"BJ_9": "Ouchi Gari",
	"BJ_10": "Kouchi Gari",
	"BJ_16": "Pull Open Guard",
	"BJ_19": "Pull Half Guard",
	"BJ_30": "Butterfly Hook Sweep",
	"BJ_61": "Kimura Sweep to Mount",
	"BJ_79": "Take the Back from the Guard",
	"BJ_81": "Deep Half Sweep",
	"BJ_84": "Deep Half Knee Sweep",
	"BJ_85": "Deep Half Knee Sweep, Version 2",
	"BJ_86": "Knee Cut Pass",
	"BJ_88": "Reverse Pass",
	"BJ_89": "Underhook to Mount",
	"BJ_94": "Old School Sweep",
	"BJ_98": "Old School Sweep, Version 2",
	"BJ_95": "Underhook to the Turtle",
	"BJ_111": "Take the Back from Half Guard",
	"BJ_28": "De La Riva Sweep",
	"BJ_29": "De La Riva Back Sweep",
	"BJ_31": "Trash Can Sweep",
	"BJ_32": "Tripod Sweep",
	"BJ_54": "X-Guard Sweep",
	"BJ_55": "X-Guard Back Sweep",
	"BJ_48": "Toreando Pass",
	"BJ_49": "Stack Pass",
	"BJ_50": "Leg Drag Pass",
	"BJ_51": "Knee Slice Pass",
	"BJ_60": "Scissor Sweep",
	"BJ_62": "Heel Pull Sweep",
	"BJ_63": "Knee Squeeze Sweep",
	"BJ_64": "Double Ankle Sweep",
	"BJ_66": "Leg Hug Sweep",
	"BJ_67": "Pendulum Sweep",
	"BJ_106": "Half Guard Pass, Version 3",
	"BJ_107": "Reverse Half Guard Pass",
	"BJ_108": "Half Guard Knee Slice",
	"BJ_77": "Knee in the Middle",
	"BJ_77_UP": "Stand Up in the Guard",
	"BJ_78": "Stand Up and Open the Guard",
	"BJ_92": "Take the Back from Deep Half",
	"BJ_AWAY": "Back Away from the Legs",
	"BJ_UP": "Get Back to the Feet",
	"UG_TRANS_DOM_GUARD_SIDECONTROL": "Guard Pass to Side Control, Version 2",
	"UG_TRANS_DOM_GUARD_HALFGUARD": "Guard Pass to Half Guard, Version 2",
	"UG_TRANS_DOM_HALFGUARD_SIDECONTROL": "Half Guard Pass, Version 2",
	"UG_TRANS_DOM_HALFGUARD_MOUNT": "Half Guard to Mount, Version 2",
	"UG_TRANS_HALFGUARD_GUARD": "Half Guard to Guard, Version 2",
	"UG_TRANS_SUB_HALFGUARD_GUARD": "Half Guard to Guard, Version 3",
	"UG_TRANS_SUB_MOUNT_HALFGUARD": "Mount Escape, Version 2",
	"UG_TRANS_SUB_SIDECONTROL_HALFGUARD": "Side Control to Half Guard, Version 2",
	"UG_TRANS_SIDECONTROL_GUARD": "Side Control to Guard, Version 2",
	"UG_TRANS_SUB_SIDECONTROL_SIDECONTROL": "Side Control Reversal, Version 2",
}
## Moves that stay free on a command that has another basic one: each was the first of its own command
## until it was found to land with the others, the De La Riva sweep in the side control and the leg hug
## sweep in the mount (29/12/2026).
const FREE: PackedStringArray = ["BJ_28", "BJ_66"]
## The double leg whose clean finish has another animation (DoubleLegFinish.opening).
const POWER_DOUBLE: String = "BJ_1"
static var _known: Dictionary = {}
static var _sale: Array[Dictionary] = []


static func commands(state: String, role: String, event: String = "") -> Dictionary:
	## {"RS ↑": [MoveOption, …]} of a position, the basic one first. Holds have a list of their own.
	var key: String = "%s|%s|%s" % [state, role, event]
	if not _known.has(key):
		_known[key] = _build(state, role, event)
	return _known[key]


static func holds(state: String, role: String, event: String = "") -> Array[MoveOption]:
	## The submissions of a position, any of which may go on R3, L1 + R3 and L2 + R3.
	var table: Dictionary = _table(state, role, event)
	var found: Array[MoveOption] = []
	for slot: String in ControlScheme.SUB_SLOTS:
		if table.has(slot) and _special_of(state, role, str(table[slot]["clip"])).is_empty():
			var option: MoveOption = MoveOption.new(
				str(table[slot]["clip"]), str(table[slot]["label"]), slot
			)
			option.plays.assign([table[slot]])
			option.basic = true
			found.append(option)
	return found


static func family(clip: String) -> String:
	## A clip's name with its side left out. family("UG_TRANS_DOM_GUARD_MOUNT_LEFT_00") -> "UG_TRANS_DOM_GUARD_MOUNT"
	var name: String = clip.trim_suffix("_00")
	return (
		name.trim_suffix("_LEFT").trim_suffix("_RIGHT")
		if clip.begins_with(UfcGround.PREFIX)
		else name
	)


static func special(id: String) -> Dictionary:
	for row: Dictionary in SPECIALS:
		if row["id"] == id:
			return row
	return {}


static func on_sale() -> Array[Dictionary]:
	## What the STORE sells: {"id", "title", "special", "price", "needs", "at" (first position), "input"},
	## specials first.
	if _sale.is_empty():
		var seen: Dictionary = {}
		for wanted: bool in [true, false]:
			for place: String in MoveTable.COMMANDS:
				_list_sale(place.get_slice("|", 0), place.get_slice("|", 1), wanted, seen)
	return _sale


static func item(id: String) -> Dictionary:
	for row: Dictionary in on_sale():
		if row["id"] == id:
			return row
	return {}


static func missing(row: Dictionary, ratings: Dictionary) -> Dictionary:
	## The ratings the athlete still lacks for it: {"submission_offense": 75}, {} when none.
	var short: Dictionary = {}
	for rating: String in row["needs"]:
		if int(ratings.get(rating, 0)) < int(row["needs"][rating]):
			short[rating] = row["needs"][rating]
	return short


static func before_the_store() -> PackedStringArray:
	## What every career had when all the moves were open (operator 28/12/2026: "não mude carreiras
	## que já estão funcionais"): all but the techniques that came with the STORE.
	var had: PackedStringArray = OLD_SPECIALS.duplicate()
	for row: Dictionary in on_sale():
		if not row["special"] and not BejjMoves.is_own(str(row["id"])):
			had.append(str(row["id"]))
	return had


static func _list_sale(state: String, role: String, specials: bool, seen: Dictionary) -> void:
	var table: Dictionary = commands(state, role)
	for input: String in MoveTable.ORDER:
		for option: MoveOption in table.get(input, []):
			if option.basic or option.special != specials or seen.has(option.id):
				continue
			seen[option.id] = true
			(
				_sale
				. append(
					{
						"id": option.id,
						"title": option.title,
						"special": specials,
						"state": state,
						"role": role,
						"input": input,
						"price": SPECIAL_PRICE if specials else VERSION_PRICE,
						"needs":
						(
							special(option.id)["needs"]
							if specials
							else _version_needs(state, role, option)
						),
					}
				)
			)


static func _version_needs(state: String, role: String, option: MoveOption) -> Dictionary:
	var tag: String = RouteTags.tag_of(state, option.plays[0], role)
	return {str(GrapplingAttributes.TAG_AREAS.get(tag, ["fight_iq"])[0]): VERSION_RATING}


static func _table(state: String, role: String, event: String) -> Dictionary:
	## The position's routes with the player's own techniques added.
	var table: Dictionary = GrapplingArena._routes_for_track(state, role, event)
	for route: Dictionary in BejjMoves.routes(state, role):
		if not IbjjfScoring.prohibited(event, route):
			table[BejjMoves.slot_of(route)] = BejjMoves.entry_of(route)
	return table


static func _build(state: String, role: String, event: String) -> Dictionary:
	var table: Dictionary = _table(state, role, event)
	var goals: Dictionary = MoveTable.commands(state, role)
	var found: Dictionary = {}
	for input: String in goals:
		var options: Array[MoveOption] = _for_goal(state, role, table, str(goals[input]))
		if not options.is_empty():
			found[input] = options
	for row: Dictionary in SPECIALS:
		if MoveTable.place(state, role) in row["at"]:
			_add_special(found, state, role, table, row)
	return found


static func _for_goal(
	state: String, role: String, table: Dictionary, goal: String
) -> Array[MoveOption]:
	## The animations that go where the command says: the game's own as one, then the others.
	var options: Array[MoveOption] = []
	for slot: String in ControlScheme.ordered_slots(table):
		var entry: Dictionary = table[slot]
		var clip: String = str(entry["clip"])
		if (
			slot == "escape"
			or slot in ControlScheme.SUB_SLOTS
			or not MoveTable.leads_to(entry, goal)
		):
			continue
		if not _special_of(state, role, clip).is_empty() or clip == POWER_DOUBLE:
			continue
		if not UfcGround.is_own(clip):
			_play(options, "own", str(entry["label"]), slot, entry, {})
		for take: Dictionary in _takes(state, role, clip):
			if _special_of(state, role, str(take["clip"])).is_empty():
				_play(options, family(str(take["clip"])), "", slot, entry, take)
	if state == "NEUTRAL" and table.has("takedown") and MoveTable.leads_to(table["takedown"], goal):
		_add_power_double(options, table)
	for option: MoveOption in options:
		option.basic = option == options[0] or option.id in FREE
	return options


static func _takes(state: String, role: String, clip: String) -> Array:
	## Clips measured in place of a route's own, of both banks. The rivals only draw UFC Mobile's.
	var found: Array = UfcGround.takes_for(state, role, clip)
	return found if BejjMoves.is_own(clip) else found + BejjMoves.takes_for(state, role, clip)


static func _play(
	options: Array[MoveOption],
	id: String,
	label: String,
	slot: String,
	entry: Dictionary,
	take: Dictionary
) -> void:
	var play: Dictionary = entry.duplicate()
	play["take"] = take
	for option: MoveOption in options:
		if option.id == id:
			option.plays.append(play)
			return
	var option: MoveOption = MoveOption.new(
		id, str(TITLES.get(id, label if label != "" else entry["label"])), slot
	)
	option.plays.append(play)
	options.append(option)


static func _add_power_double(options: Array[MoveOption], table: Dictionary) -> void:
	for route: Dictionary in BejjMoves.routes("NEUTRAL", "A"):
		if str(route["clip"]) == POWER_DOUBLE:
			_play(options, POWER_DOUBLE, "", "takedown", table["takedown"], {})
			options[-1].plays[0]["clean"] = BejjMoves.entry_of(route)


static func _special_of(state: String, role: String, clip: String) -> Dictionary:
	for row: Dictionary in SPECIALS:
		if clip in row["clips"] and MoveTable.place(state, role) in row["at"]:
			return row
	return {}


static func _add_special(
	found: Dictionary, state: String, role: String, table: Dictionary, row: Dictionary
) -> void:
	var option: MoveOption = MoveOption.new(str(row["id"]), str(row["title"]), "")
	option.special = true
	for slot: String in table:
		var clip: String = str(table[slot]["clip"])
		if clip in row["clips"]:
			option.slot = slot
			option.plays.append(table[slot])
		for take: Dictionary in _takes(state, role, clip):
			if str(take["clip"]) in row["clips"] and str(take["clip"]) != clip:
				var play: Dictionary = (table[slot] as Dictionary).duplicate()
				play.merge({"take": take, "label": row["title"]}, true)
				option.slot = "r1_%s" % row["id"]
				option.plays.append(play)
	if not option.plays.is_empty():
		(found.get_or_add(row["input"], [] as Array[MoveOption]) as Array).append(option)
