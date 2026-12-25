class_name FullQualityLook
extends RefCounted
## Picture settings for the M4 target (operator 06/12/2026: "gráficos e
## física completos, mire tudo num M4 pra cima"; AGENTS.md). Applied to
## every venue after it is built, so the arenas keep their own light rigs and
## only gain what the Mobile renderer could not afford on the Iris Xe
## (analysis/graphics_gap/README.md, proposals C, D, E, H):
## - SSAO: the dark contact where bodies touch each other and the mat (the
##   original darkens it with yPlaneShadowMap and baked occlusion);
## - SSIL: the mat's light bouncing warm onto the skin in shadow;
## - soft key shadows that open with distance (light_size, PCSS);
## - subsurface scattering on skin (the original's g_f4SSS1..6 terms).
## Prototype strengths tuned against the original's captures in
## analysis/graphics_gap; the original's constants are not decoded.
## Example: FullQualityLook.apply(venue)

const SSAO_RADIUS: float = 0.8
const SSAO_INTENSITY: float = 1.6
const SSAO_POWER: float = 1.4
const SSAO_DETAIL: float = 0.6
const SSAO_DIRECT_LIGHT: float = 0.2
const SSIL_RADIUS: float = 2.0
const SSIL_INTENSITY: float = 0.6
## Size of the key's emitter in metres (spot/omni) or degrees (sun).
const KEY_SIZE_M: float = 0.35
const KEY_ANGULAR_DEG: float = 1.5
## Blur on top of PCSS; the Mobile look used 1.2-2.0 to fake softness.
const KEY_SHADOW_BLUR: float = 0.8


static func apply(venue: Node) -> void:
	for world: Node in venue.find_children("*", "WorldEnvironment", true, false):
		var environment: Environment = (world as WorldEnvironment).environment
		if environment != null:
			apply_environment(environment)
	for light: Node in venue.find_children("*", "Light3D", true, false):
		apply_key(light as Light3D)


static func apply_environment(environment: Environment) -> void:
	## Contact occlusion and bounce light. Example: apply_environment(world.environment)
	environment.ssao_enabled = GraphicsQuality.knob("ssao")  # OPTIONS → GRAPHICS (24/12/2026)
	environment.ssao_radius = SSAO_RADIUS
	environment.ssao_intensity = SSAO_INTENSITY
	environment.ssao_power = SSAO_POWER
	environment.ssao_detail = SSAO_DETAIL
	environment.ssao_light_affect = SSAO_DIRECT_LIGHT
	environment.ssil_enabled = GraphicsQuality.knob("ssil")
	environment.glow_enabled = environment.glow_enabled and bool(GraphicsQuality.knob("glow"))
	environment.ssil_radius = SSIL_RADIUS
	environment.ssil_intensity = SSIL_INTENSITY


static func apply_key(light: Light3D) -> void:
	## Soft shadow from a light of real size; shadowless lights are left alone.
	## Example: apply_key($LuzPrincipal)
	if not light.shadow_enabled or not GraphicsQuality.knob("pcss"):
		return
	if light is DirectionalLight3D:
		light.light_angular_distance = KEY_ANGULAR_DEG
	else:
		light.light_size = KEY_SIZE_M
	light.shadow_blur = KEY_SHADOW_BLUR


static func apply_skin(material: StandardMaterial3D, strength: float) -> void:
	## Light through the skin, reddish at the terminator. Example: apply_skin(material, 0.25)
	material.subsurf_scatter_enabled = true
	material.subsurf_scatter_skin_mode = true
	material.subsurf_scatter_strength = strength
