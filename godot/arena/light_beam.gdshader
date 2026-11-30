shader_type spatial;
// Fake volumetric beam for the Worlds mat spots (spec §6: Fresnel cones in place of
// VolumetricFog, which the Mobile renderer does not draw). The cone fades toward
// its silhouette and toward the floor, so it reads as lit haze, not as geometry.
render_mode unshaded, blend_add, cull_disabled, depth_draw_never, shadows_disabled, fog_disabled;

uniform vec4 beam_color : source_color = vec4(0.86, 0.9, 1.0, 1.0);
uniform float strength : hint_range(0.0, 1.0) = 0.07;
uniform float edge_power : hint_range(0.5, 6.0) = 2.2;
// Faces closer than this to the camera fade out: from inside a cone it would veil the screen.
uniform float near_fade_m = 12.0;

void fragment() {
	float facing = abs(dot(normalize(NORMAL), normalize(VIEW)));
	float core = pow(facing, edge_power);
	// UV.y runs 0 at the lamp to 1 at the mat: bright near the source, softer at the floor.
	float along = mix(1.0, 0.35, UV.y) * smoothstep(0.0, 0.08, UV.y);
	float near = smoothstep(near_fade_m * 0.4, near_fade_m, length(VERTEX));
	ALBEDO = beam_color.rgb * core * along * near * strength;
}
