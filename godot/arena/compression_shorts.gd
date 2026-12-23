class_name CompressionShorts
extends RefCounted
## Dark lycra under the fight shorts (operator, 06/12/2026: "os shorts são
## vazados, por debaixo do short é tudo transparente, pode colocar algo de
## compressão por baixo"). Two opaque materials, no per-frame work:
## - lining(): the inside of the shorts, drawn as their back faces;
## - lycra(): the base human's thighs under them (the body's "shorts" slot,
##   HumanAssembler).
## Prototype look, not read from the original.

const LYCRA_COLOR: Color = Color(0.03, 0.03, 0.035)
const LYCRA_ROUGHNESS: float = 0.96
const WHITE_LYCRA_COLOR: Color = Color(0.86, 0.86, 0.84)
const LINING_COLOR: Color = Color(0.012, 0.012, 0.015)

static var _lining: StandardMaterial3D = null
static var _lycra: StandardMaterial3D = null
static var _white: StandardMaterial3D


static func lining() -> StandardMaterial3D:
	## Second pass of the trunks' material: only their back faces, flat and
	## nearly black (unshaded: the inside is in shadow, and it is the cheapest
	## opaque shader). Example: trunks_material.next_pass = CompressionShorts.lining()
	if _lining == null:
		_lining = StandardMaterial3D.new()
		_lining.cull_mode = BaseMaterial3D.CULL_FRONT
		_lining.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
		_lining.albedo_color = LINING_COLOR
	return _lining


static func lycra(colour: String = "") -> StandardMaterial3D:
	## Matte compression fabric, no textures: near-black, or white for white leggings.
	## Example: CompressionShorts.lycra("white")
	if colour == "white":
		if _white == null:
			_white = StandardMaterial3D.new()
			_white.albedo_color = WHITE_LYCRA_COLOR
			_white.roughness = LYCRA_ROUGHNESS
			_white.specular_mode = BaseMaterial3D.SPECULAR_DISABLED
			_white.metallic_specular = 0.0
		return _white
	if _lycra == null:
		_lycra = StandardMaterial3D.new()
		_lycra.albedo_color = LYCRA_COLOR
		_lycra.roughness = LYCRA_ROUGHNESS
		_lycra.specular_mode = BaseMaterial3D.SPECULAR_DISABLED
		_lycra.metallic_specular = 0.0
	return _lycra
