shader_type spatial;
// Standard awards podium paint (AwardsPodium): the neutral Tripo texture keeps
// the material detail and the event colours paint sides and tops by the
// object-space normal, so every event gets the same layout (09/12/2026).

uniform sampler2D neutral : source_color, filter_linear_mipmap;
uniform vec3 side_color : source_color = vec3(0.2);
uniform vec3 top_color : source_color = vec3(0.9);
uniform float neutral_level = 0.68; // linear level of the Tripo light gray
uniform float roughness_value = 0.6;

varying float up;

void vertex() {
	up = NORMAL.y;
}

void fragment() {
	vec3 detail = clamp(texture(neutral, UV).rgb / neutral_level, 0.0, 1.25);
	vec3 paint = mix(side_color, top_color, smoothstep(0.55, 0.8, up));
	ALBEDO = paint * detail;
	ROUGHNESS = roughness_value;
}
