shader_type spatial;
render_mode blend_mix, cull_back, depth_draw_never;
// Clipped hair over the scalp of the base human (human_hair_buzz): UV.y runs
// (Blender v, so 1 - UV.y here) from 0 at the hairline to 1 well inside it (tools/blender/human_garments.py).

uniform vec4 hair_color : source_color = vec4(0.03, 0.025, 0.02, 1.0);
uniform float density : hint_range(0.0, 1.0) = 0.88;

varying vec3 rest;

float hash(vec3 p) {
	p = fract(p * 0.3183099 + 0.1);
	p *= 17.0;
	return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

float grain(vec3 p) {
	vec3 i = floor(p);
	vec3 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	vec4 low = vec4(hash(i), hash(i + vec3(1.0, 0.0, 0.0)), hash(i + vec3(0.0, 1.0, 0.0)), hash(i + vec3(1.0, 1.0, 0.0)));
	vec4 high = vec4(hash(i + vec3(0.0, 0.0, 1.0)), hash(i + vec3(1.0, 0.0, 1.0)), hash(i + vec3(0.0, 1.0, 1.0)), hash(i + vec3(1.0)));
	vec4 mid = mix(low, high, f.z);
	return mix(mix(mid.x, mid.y, f.x), mix(mid.z, mid.w, f.x), f.y);
}

void vertex() {
	rest = VERTEX;
}

void fragment() {
	float speckle = grain(rest * 900.0);
	float edge = smoothstep(0.05, 0.75, (1.0 - UV.y) + (grain(rest * 220.0) - 0.5) * 0.35);
	ALBEDO = hair_color.rgb * (0.75 + 0.5 * speckle);
	ALPHA = edge * density * (0.82 + 0.18 * speckle);
	ROUGHNESS = 0.95;
	SPECULAR = 0.15;
}
