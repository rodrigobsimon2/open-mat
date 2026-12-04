class_name EventKits
extends RefCounted
## Event uniforms (operator 03/12/2026): at a UFC BJJ bout both athletes wear
## the event's Hayabusa rash guard and shorts in their corner colour, over
## whatever kit they own. The kits are entries of the garment manifests with
## "event" and "corner" (CafKitCatalog.event_kit); the STORE never sells them.
## Athletes with their own model (colours {"keep_materials": true}) keep it.
## Example: fighter_b.setup(tint, character, EventKits.dress(colors, "ufc_bjj", true))

const UFC_BJJ: String = "ufc_bjj"


static func event_of(ruleset: String) -> String:
	## Uniformed event of a ruleset, "" for the rest (IBJJF, ADCC).
	## Example: event_of("ufc_bjj_title") -> "ufc_bjj"
	## Only the UFC BJJ rulesets themselves: BoutRules.named() falls back to
	## UFC BJJ for unknown ids, which must stay unbranded.
	if not (BoutRules.RULESETS.has(ruleset) and ruleset.begins_with(UFC_BJJ)):
		return ""
	return UFC_BJJ if BoutRules.named(ruleset).venue == BoutRules.VENUE_BOWL else ""


static func dress(appearance: Dictionary, ruleset: String, red: bool) -> Dictionary:
	## A copy of `appearance` with the event's kits for that corner.
	var out: Dictionary = appearance.duplicate()
	var event: String = event_of(ruleset)
	if event.is_empty() or bool(out.get("keep_materials", false)):
		return out
	var corner: String = "red" if red else "blue"
	var rash: String = CafRashKits.catalog.event_kit(event, corner)
	var trunks: String = CafTrunksKits.catalog.event_kit(event, corner)
	if not rash.is_empty():
		out["rashguard_kit"] = rash
	if not trunks.is_empty():
		out["trunks_kit"] = trunks
	return out
