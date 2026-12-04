class_name ArenaHints
extends RefCounted
## Available actions only; shared by presentation and integration tests.


static func for_state(routes: Dictionary, standing: bool = false) -> PackedStringArray:
	var hints: PackedStringArray = PackedStringArray()
	var slots: PackedStringArray = ["minor", "major", "takedown", "pull", "r1", "sub", "sub_alt", "sub_third", "sub_fourth", "escape"]
	var buttons: PackedStringArray = ["□" if standing else "□ / RS", "L1 + RS", "L2 + RS ↑" if standing else "L2 + RS", "L1 + L2 + RS", "R1 + RS", "✕ / L1 + X", "L1 + △", "L1 + ○", "L1 + □", "○ / L3"]
	for index: int in range(slots.size()):
		# Standing, RS only shoots: no flick reaches a clinch.
		if standing and slots[index] == "major":
			continue
		if routes.has(slots[index]):
			hints.append("  • [%s] %s" % [buttons[index], str(routes[slots[index]]["label"])])
	for slot: String in routes:
		if not standing and slot.begins_with("cmd"):
			hints.append("  • [%s] %s" % [OriginalRoutes.button(int(slot.trim_prefix("cmd"))), str(routes[slot]["label"])])
	return hints

