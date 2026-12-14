shader_type spatial;

uniform sampler2D clothing : source_color, filter_linear_mipmap_anisotropic, repeat_enable;

void vertex() {
	// Displace shoulders and head while the hips stay planted on the chair.
	// Each person on his own beat (operator 13/12/2026: "faça ela se mexer"; the sway was
	// 2.6 cm): he leans, shifts in the seat and now and then sits up to look.
	float phase = dot(MODEL_MATRIX[3].xz, vec2(1.73, 0.91)) + float(INSTANCE_ID) * 2.399;
	float lean = smoothstep(0.45, 1.25, VERTEX.y);
	float look = smoothstep(0.6, 1.0, sin(TIME * 0.31 + phase * 0.37));
	VERTEX.x += lean * (0.07 * sin(TIME * 0.85 + phase) + 0.03 * sin(TIME * 2.3 + phase * 2.1));
	VERTEX.z += lean * (0.05 * sin(TIME * 1.12 + phase * 1.7) - 0.10 * look);
	VERTEX.y += lean * 0.05 * look;
}

void fragment() {
	ALBEDO = texture(clothing, UV).rgb;
	ROUGHNESS = 0.92;
}
