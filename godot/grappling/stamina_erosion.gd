class_name StaminaErosion
extends RefCounted
## Original per-technique ceiling erosion ratio (wdat+0x28 via the catalog's
## max_stamina_drain_clinch / max_stamina_drain_ground; 0x82dc7138 and
## 0x82db7ef0 pick the clinch or ground value by context). Clips without a
## catalog record use the median original clinch ratio.
## Example: StaminaErosion.ratio_for("HA250_00", "GROUND_OPENGUARD") -> 0.1

const CATALOG_PATH: String = "res://assets/grappling_catalog.json"
## Median of the 1,277 non-zero max_stamina_drain_clinch values (0.1).
const DEFAULT_RATIO: float = 0.1

static var _by_variant: Dictionary = {}
static var _loaded: bool = false


static func preload_catalog() -> void:
	## Parse the 700 KB catalog at load time, not on the first transition (a
	## mid-fight frame spike).
	_load()


static func ratio_for(variant: String, start_state: String) -> float:
	_load()
	var record: Vector2 = _by_variant.get(variant, Vector2.ZERO)
	var ground: bool = start_state.begins_with("GROUND_") or start_state.begins_with("SUBMIT_")
	if ground and record.y > 0.0:
		return record.y
	if record.x > 0.0:
		return record.x
	return DEFAULT_RATIO


static func _load() -> void:
	if _loaded:
		return
	_loaded = true
	var catalog: Dictionary = (
		JSON.parse_string(FileAccess.get_file_as_string(CATALOG_PATH)) as Dictionary
	)
	if catalog == null:
		push_error("StaminaErosion: unreadable %s" % CATALOG_PATH)
		return
	for technique: Dictionary in catalog.get("techniques", []):
		var variant: String = str(technique.get("variant", ""))
		var record: Vector2 = Vector2(
			float(technique.get("max_stamina_drain_clinch", 0.0)),
			float(technique.get("max_stamina_drain_ground", 0.0))
		)
		var known: Vector2 = _by_variant.get(variant, Vector2.ZERO)
		_by_variant[variant] = Vector2(maxf(known.x, record.x), maxf(known.y, record.y))
