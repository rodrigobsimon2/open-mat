class_name ArenaHints
extends RefCounted
## Available actions only; shared by presentation and integration tests.


static func for_state(routes: Dictionary) -> PackedStringArray:
	var hints: PackedStringArray = PackedStringArray()
	var slots: PackedStringArray = ["minor", "major", "takedown", "pull", "r1", "sub", "sub_alt", "sub_third", "sub_fourth", "escape"]
	var buttons: PackedStringArray = ["RS", "L1 + RS", "L2 + RS", "L1 + L2 + RS", "R1 + RS", "L1 + X", "L1 + △", "L1 + ○", "L1 + □", "L3"]
	for index: int in range(slots.size()):
		if routes.has(slots[index]):
			hints.append("  • [%s] %s" % [buttons[index], str(routes[slots[index]]["label"])])
	for slot: String in routes:
		if slot.begins_with("cmd"):
			hints.append("  • [%s] %s" % [OriginalRoutes.button(int(slot.trim_prefix("cmd"))), str(routes[slot]["label"])])
	return hints

