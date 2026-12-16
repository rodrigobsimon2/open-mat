shader_type spatial;
render_mode cull_disabled, skip_vertex_transform;
// Hair as ribbons (HumanStrands): the mesh has no shape of its own, every vertex reads its
// curve point by VERTEX_ID. Two highlights run along each strand (Kajiya-Kay with the
// shifted lobes of Marschner), so light slides over the hair when the head turns.

// Whole numbers: a place inside the box HumanStrands.BOUNDS in 65535ths, and a head vertex.
uniform usampler2D curve_points : filter_nearest, repeat_disable;
uniform vec3 box_corner;
uniform vec3 box_size;
uniform sampler2D head_rest : filter_nearest, repeat_disable;
uniform sampler2D head_now : filter_nearest, repeat_disable;
uniform sampler2D head_normals : filter_nearest, repeat_disable;
uniform int rungs = 6;
uniform int strands = 1;
uniform float root_width = 0.0003;
uniform vec4 hair_color : source_color = vec4(0.06, 0.045, 0.035, 1.0);
// A strand is never drawn thinner than this many pixels; past it, strands are dropped
// instead, so the hair keeps its density from afar.
uniform float least_pixels = 0.6;
uniform float shadow_width = 0.0008;

// 0 where the strand leaves the skin, 1 past ROOT_SHADE metres of it.
varying float outside;
varying float chance;
// 1 up close, 0 where a pixel holds several strands: one pixel then stands for a lock, so
// the differences and the glints of single strands fade (they sparkled at fight distance).
varying float fine;
varying vec3 strand_dir;

const int ROW = 1024;
const float ROOT_SHADE = 0.022;

float hash(float n) {
	return fract(sin(n * 12.9898) * 43758.5453);
}

vec4 curve(int index) {
	uvec4 stored = texelFetch(curve_points, ivec2(index % ROW, index / ROW), 0);
	return vec4(box_corner + vec3(stored.xyz) / 65535.0 * box_size, float(stored.w));
}

vec3 carried(vec4 point) {
	// The movement of the nearest head vertex, from the plain head to this person's.
	int vertex = int(point.w + 0.5);
	ivec2 at = ivec2(vertex % ROW, vertex / ROW);
	return point.xyz + texelFetch(head_now, at, 0).xyz - texelFetch(head_rest, at, 0).xyz;
}

void vertex() {
	int rung = (VERTEX_ID / 2) % rungs;
	int strand = (VERTEX_ID / 2) / rungs;
	int first = strand * rungs;
	float side = (VERTEX_ID % 2 == 0) ? -1.0 : 1.0;
	vec4 raw = curve(first + rung);
	vec3 here = carried(raw);
	vec3 before = rung > 0 ? carried(curve(first + rung - 1)) : here;
	vec3 after = rung < rungs - 1 ? carried(curve(first + rung + 1)) : here;
	vec3 direction = normalize(after - before + vec3(1e-7));
	float along = float(rung) / float(rungs - 1);
	chance = hash(float(strand) + 0.37);
	vec3 root = carried(curve(first));
	float reach = distance(root, carried(curve(first + rungs - 1)));
	outside = smoothstep(0.0, 1.0, distance(root, here) / clamp(0.7 * reach, 0.001, ROOT_SHADE));

	vec3 shown = (MODELVIEW_MATRIX * vec4(here, 1.0)).xyz;
	strand_dir = normalize((MODELVIEW_MATRIX * vec4(direction, 0.0)).xyz);
	bool parallel = PROJECTION_MATRIX[3][3] > 0.5;
	vec3 view = parallel ? vec3(0.0, 0.0, 1.0) : normalize(-shown);
	vec3 across = normalize(cross(strand_dir, view) + vec3(1e-7));
	// A sun's shadow map is too coarse for one hair: its ribbons are drawn wider.
	// Forward+ draws upside down: its [1][1] is negative, the one of OpenGL is not.
	float pixel = parallel ? shadow_width : 2.0 * abs(shown.z / (PROJECTION_MATRIX[1][1] * VIEWPORT_SIZE.y)) * least_pixels;
	float taper = mix(1.0, 0.25, along * along);
	float drawn = max(root_width * mix(0.75, 1.25, chance) * taper, pixel);
	fine = parallel ? 1.0 : clamp(1.35 - 0.35 * pixel / root_width, 0.0, 1.0);
	float kept = clamp(1.8 * root_width / max(pixel, root_width), 0.12, 1.0);
	// The first ones stay, the same the mesh's own levels of detail keep.
	if (float(strand) > kept * float(strands)) {
		drawn = 0.0;
	}
	int vertex = int(raw.w + 0.5);
	vec3 scalp = texelFetch(head_normals, ivec2(vertex % ROW, vertex / ROW), 0).xyz;
	scalp = normalize((MODELVIEW_MATRIX * vec4(scalp, 0.0)).xyz);
	VERTEX = shown + across * side * drawn * 0.5;
	// The volume is lit as the head is, rounded a little across each strand.
	NORMAL = normalize(scalp + across * side * 0.35 + view * 0.15);
}

void fragment() {
	// Darker at the root, where strands shade each other, and no two strands alike.
	float shade = mix(0.45, 1.12, outside) * mix(1.0, mix(0.72, 1.3, chance), mix(0.3, 1.0, fine));
	ALBEDO = (hair_color.rgb * 2.0 + 0.011) * shade;
	ROUGHNESS = 0.6;
	SPECULAR = 0.5 * fine;
	AO = mix(0.5, 1.0, outside);
}

float lobe(vec3 tangent, vec3 halfway, float power) {
	float cosine = dot(tangent, halfway);
	return pow(max(1.0 - cosine * cosine, 0.0), power * 0.5);
}

void light() {
	vec3 tangent = normalize(strand_dir);
	float facing = dot(NORMAL, LIGHT);
	// A lock is part lit and part in the shade of its own strands: one hair per pixel, all
	// lit or all dark, made a black beard look grey from afar.
	float reached = mix(mix(0.25, 0.65, ATTENUATION), ATTENUATION, fine);
	float lit = clamp((facing + 0.35) / 1.35, 0.0, 1.0);
	float cosine = dot(tangent, LIGHT);
	float round_light = sqrt(max(1.0 - cosine * cosine, 0.0));
	DIFFUSE_LIGHT += reached * LIGHT_COLOR * lit * mix(0.55, 1.0, round_light) / PI;
	vec3 halfway = normalize(LIGHT + VIEW);
	float jitter = (chance - 0.5) * 0.12;
	float white = lobe(normalize(tangent + NORMAL * (0.06 + jitter)), halfway, 90.0);
	float tinted = lobe(normalize(tangent - NORMAL * (0.1 + jitter)), halfway, 22.0);
	float front = smoothstep(-0.1, 0.4, facing);
	vec3 glow = vec3(0.045) * white + (ALBEDO * 2.0 + 0.012) * tinted;
	SPECULAR_LIGHT += reached * LIGHT_COLOR * glow * front * mix(0.08, 1.0, fine);
}
