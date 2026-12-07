shader_type spatial;

uniform sampler2D clothing : source_color, filter_linear_mipmap_anisotropic, repeat_enable;

void vertex() {
	// Displace shoulders and head while the hips stay planted on the chair.
	float phase = dot(MODEL_MATRIX[3].xz, vec2(1.73, 0.91));
	float lean = smoothstep(0.60, 1.25, VERTEX.y);
	VERTEX.x += lean * 0.026 * sin(TIME * 0.85 + phase);
	VERTEX.z += lean * 0.018 * sin(TIME * 1.12 + phase * 1.7);
}

void fragment() {
	ALBEDO = texture(clothing, UV).rgb;
	ROUGHNESS = 0.92;
}
