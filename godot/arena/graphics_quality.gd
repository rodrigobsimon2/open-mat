class_name GraphicsQuality
extends RefCounted
## OPTIONS → GRAPHICS (operator 24/12/2026: "temos que melhorar a performance em windows
## base como esse que eu estou jogando, tá jogável mas bem lento"). HIGH is the picture of
## the M4 target, untouched (FullQualityLook). MEDIUM and LOW take away what the
## measurement on the operator's laptop showed as cost (tools/measure_quality_cost.gd).
## AUTOMATIC picks by the graphics adapter: an integrated chip that is not Apple's gets LOW,
## everything else HIGH.
## Knobs of TABLE: msaa and fxaa (edges), shadow (atlas size) and soft (filter), ssao, ssil,
## scatter (skin), pcss (key light of real size), focus (BroadcastFocus), lod (pixels of
## error the mesh LODs may show), floor (how far RenderBudget may lower the 3D resolution)
## and half_rate (RenderBudget may settle for 30 frames a second), glow (bloom), crowd
## (share of the fans seated) and bouts (share of the background bouts kept, nearest first).
## LOW keeps what the fighters are made of and drops the rest (operator 25/12/2026: "remova
## qualquer coisa referente ao blur", "foque na qualidade dos modelos 3d somente", "diminua
## a torcida e outras lutas também"): nothing that softens the picture (no depth of field,
## no bloom, no FXAA, the 3D resolution never under 70%), the meshes at full detail, a
## third of the crowd and of the background bouts.
## Example: GraphicsQuality.choose(GraphicsQuality.LOW, get_viewport())

const AUTO: String = "auto"
const HIGH: String = "high"
const MEDIUM: String = "medium"
const LOW: String = "low"
const CHOICES: PackedStringArray = [AUTO, HIGH, MEDIUM, LOW]
const NAMES: Dictionary = {AUTO: "Automatic", HIGH: "High", MEDIUM: "Medium", LOW: "Low"}
const TABLE: Dictionary = {
	HIGH: {
		"msaa": Viewport.MSAA_4X, "fxaa": false, "shadow": 8192, "soft": RenderingServer.SHADOW_QUALITY_SOFT_HIGH,
		"ssao": true, "ssil": true, "scatter": true, "pcss": true, "focus": true, "lod": 1.0, "floor": 0.6, "half_rate": false,
		"glow": true, "crowd": 1.0, "bouts": 1.0,
	},
	MEDIUM: {
		"msaa": Viewport.MSAA_2X, "fxaa": false, "shadow": 4096, "soft": RenderingServer.SHADOW_QUALITY_SOFT_LOW,
		"ssao": true, "ssil": false, "scatter": true, "pcss": false, "focus": true, "lod": 2.0, "floor": 0.6, "half_rate": false,
		"glow": true, "crowd": 1.0, "bouts": 1.0,
	},
	LOW: {
		"msaa": Viewport.MSAA_DISABLED, "fxaa": false, "shadow": 2048, "soft": RenderingServer.SHADOW_QUALITY_SOFT_VERY_LOW,
		"ssao": false, "ssil": false, "scatter": false, "pcss": false, "focus": false, "lod": 1.0, "floor": 0.7, "half_rate": true,
		"glow": false, "crowd": 0.35, "bouts": 0.34,
	},
}

## What OPTIONS holds (may be AUTO) and the level in use (never AUTO).
static var choice: String = AUTO
static var level: String = HIGH


static func knob(id: String) -> Variant:
	## Example: GraphicsQuality.knob("ssao") -> true on HIGH
	return TABLE[level][id]


static func pick(adapter: String, kind: RenderingDevice.DeviceType) -> String:
	## The level AUTOMATIC means on a graphics adapter.
	## Example: pick("Intel(R) Iris(R) Xe Graphics", RenderingDevice.DEVICE_TYPE_INTEGRATED_GPU) -> "low"
	# An Apple chip reports itself as integrated. A software renderer stays on HIGH: it is
	# what the offscreen tools draw with, and nobody plays on one.
	var integrated: bool = kind == RenderingDevice.DEVICE_TYPE_INTEGRATED_GPU and "apple" not in adapter.to_lower()
	return LOW if integrated else HIGH


static func choose(wanted: String, viewport: Viewport) -> void:
	## Sets the choice and puts its level on the picture. The knobs of an arena
	## (ssao, ssil, pcss, focus) are read when the arena is built.
	choice = wanted if wanted in CHOICES else AUTO
	level = pick(RenderingServer.get_video_adapter_name(), RenderingServer.get_video_adapter_type()) if choice == AUTO else choice
	apply(viewport)


static func apply(viewport: Viewport) -> void:
	viewport.msaa_3d = knob("msaa")
	viewport.screen_space_aa = Viewport.SCREEN_SPACE_AA_FXAA if knob("fxaa") else Viewport.SCREEN_SPACE_AA_DISABLED
	viewport.mesh_lod_threshold = knob("lod")
	viewport.positional_shadow_atlas_size = knob("shadow")
	RenderingServer.directional_shadow_atlas_set_size(knob("shadow"), true)
	RenderingServer.directional_soft_shadow_filter_set_quality(knob("soft"))
	RenderingServer.positional_soft_shadow_filter_set_quality(knob("soft"))
	RenderingServer.sub_surface_scattering_set_quality(
		RenderingServer.SUB_SURFACE_SCATTERING_QUALITY_MEDIUM if knob("scatter") else RenderingServer.SUB_SURFACE_SCATTERING_QUALITY_DISABLED
	)
