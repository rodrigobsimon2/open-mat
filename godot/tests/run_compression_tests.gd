extends SceneTree
## Compression shorts under the fight shorts (CompressionShorts): the inside of
## the shorts and the thighs they cover are opaque from every side. How it
## looks stays the operator's review.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_fighter("fighter_blue", {})
	_test_fighter("face_04", {"trunks_kit": CafTrunksKits.ids()[0]})
	_test_fighter("face_00", {"standard_uniform": true})
	_test_lycra_mesh()
	_test_redress_and_build()
	await _test_background()
	print("Godot compression tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _dressed(character: String, appearance: Dictionary) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, character, appearance)
	return rig


func _worn(rig: FighterRig, node_name: String) -> MeshInstance3D:
	return rig.skeleton.get_node_or_null(node_name) as MeshInstance3D


func _opaque_and_dark(material: StandardMaterial3D) -> bool:
	return (
		material != null
		and material.transparency == BaseMaterial3D.TRANSPARENCY_DISABLED
		and material.albedo_texture == null
		and material.albedo_color.v < 0.08
		and is_equal_approx(material.albedo_color.a, 1.0)
	)


func _test_fighter(character: String, appearance: Dictionary) -> void:
	var rig: FighterRig = _dressed(character, appearance)
	var outside: StandardMaterial3D = _worn(rig, "HumanShorts").material_override as StandardMaterial3D
	var inside: StandardMaterial3D = outside.next_pass as StandardMaterial3D
	_expect(outside.cull_mode == BaseMaterial3D.CULL_BACK, "%s: the shorts' print stays on the outside" % character)
	_expect(_opaque_and_dark(inside), "%s: the shorts have an opaque dark inside" % character)
	_expect(inside != null and inside.cull_mode == BaseMaterial3D.CULL_FRONT, "%s: the inside is the shorts' back faces" % character)
	var lycra: StandardMaterial3D = _worn(rig, HumanAssembler.LYCRA_NODE).material_override as StandardMaterial3D
	_expect(_opaque_and_dark(lycra) and lycra.specular_mode == BaseMaterial3D.SPECULAR_DISABLED, "%s: plain dark matte lycra" % character)
	rig.free()


func _test_lycra_mesh() -> void:
	## On both thighs, from the waist down to just above the hem, at rest.
	var body: HumanPart = HumanAssembler.part("body")
	var lycra: AABB = body.mixed({}, ["shorts"]).get_aabb()
	var shorts: AABB = HumanAssembler.part("shorts").mixed({}).get_aabb()
	_expect(lycra.position.y > shorts.position.y and lycra.position.y < shorts.position.y + 0.08, "lycra ends just above the hem (%.3f, hem %.3f)" % [lycra.position.y, shorts.position.y])
	_expect(absf(lycra.position.x + lycra.end.x) < 0.01, "both thighs are covered")
	_expect(shorts.grow(0.005).encloses(AABB(lycra.position, Vector3(lycra.size.x, 0.1, lycra.size.z))), "lycra stays inside the shorts")


func _test_redress_and_build() -> void:
	var rig: FighterRig = _dressed("fighter_blue", {})
	HumanAssembler.dress(rig, HumanLooks.for_character("face_03", {"trunks_kit": CafTrunksKits.ids()[0]}))
	var before: Mesh = _worn(rig, HumanAssembler.LYCRA_NODE).mesh
	_expect(HumanAssembler.reshape(rig, 1.0, 1.0), "the build still reshapes")
	_expect(_worn(rig, HumanAssembler.LYCRA_NODE).mesh != before, "the lycra is reshaped with the body")
	rig.free()


func _test_background() -> void:
	## Background bouts (IbjjfBackgroundBouts.simplify) drop both pieces.
	var rig: FighterRig = _dressed("fighter_red", {})
	IbjjfBackgroundBouts.simplify(rig)
	await process_frame
	_expect(_worn(rig, HumanAssembler.LYCRA_NODE) == null, "background fighters wear no lycra mesh")
	var shorts: StandardMaterial3D = _worn(rig, "HumanShorts").material_override as StandardMaterial3D
	_expect(shorts.next_pass == null, "background shorts keep one pass")
	rig.free()
