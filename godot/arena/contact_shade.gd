class_name ContactShade
extends Node3D
## Soft dark patches on the mat under the parts of a fighter that are on it
## or just over it (operator 08/12/2026: "parece que estamos flutuando nos
## tatames"). Measured that day: the soles were 0.8 mm over the mat, but the
## only shadowed light is the tilted key, whose shadow lands beside the body,
## and the fills light the mat under it, so nothing darkened where skin meets
## mat. The original draws a planar shadow there (yPlaneShadowMap). A patch
## fades and widens as its part rises and is gone REACH_M above the mat.
## Example: ContactShade.install(arena, arena.fighter_a)

const BONES: PackedStringArray = [
	"Bip L Foot", "Bip R Foot", "Bip L Toe0", "Bip R Toe0", "Bip L Calf", "Bip R Calf",
	"Bip L Hand", "Bip R Hand", "Bip L Forearm", "Bip R Forearm", "Bip Pelvis", "Bip Spine2",
	"Bip Head",
]
## Distance from each bone's origin to the skin around it, metres.
const RADII_M: PackedFloat32Array = [
	0.08, 0.08, 0.05, 0.05, 0.06, 0.06, 0.05, 0.05, 0.05, 0.05, 0.13, 0.14, 0.10,
]
const REACH_M: float = 0.18
## At 0.7 the patch dropped the mat's luminance by 0.28 at most and washed
## out under the bowl lights (same pose drawn with and without it).
const STRENGTH: float = 1.0
## Patch radius over the part's own: at 1.5 the patch hid under the foot.
const SPREAD: float = 2.4
## A patch is a decal box: it reaches from under the mat to TOP_M over it
## (painted lines and logos lie up to 6 mm over the mat) and only darkens
## what faces up, so the feet themselves keep their colour.
const DEPTH_M: float = 0.06
const TOP_M: float = 0.008
const FACING_UP: float = 0.9

const PATCH_PX: int = 64

static var _patch: ImageTexture = null

var rig: FighterRig
var mat_height_m: float = 0.0
var _bone_ids: PackedInt32Array = []
var _decals: Array[Decal] = []


static func install(parent: Node, fighter: FighterRig) -> ContactShade:
	var shade: ContactShade = ContactShade.new()
	shade.name = "ContactShade"
	shade.rig = fighter
	parent.add_child(shade)
	return shade


func _ready() -> void:
	for bone: String in BONES:
		_bone_ids.append(rig.skeleton.find_bone(bone))
		var decal: Decal = Decal.new()
		decal.texture_albedo = patch_texture()
		decal.upper_fade = 0.0
		decal.lower_fade = 0.0
		decal.normal_fade = FACING_UP
		add_child(decal)
		_decals.append(decal)
	follow()


func _process(_delta: float) -> void:
	follow()


func follow() -> void:
	## Lays every patch under its bone as the rig is posed now.
	var world: Transform3D = rig.skeleton.global_transform
	var shown: bool = rig.is_visible_in_tree()
	for index: int in range(_decals.size()):
		var at: Vector3 = world * rig.skeleton.get_bone_global_pose(_bone_ids[index]).origin
		var radius: float = RADII_M[index]
		var weight: float = strength_at(at.y - mat_height_m - radius)
		var decal: Decal = _decals[index]
		decal.visible = shown and weight > 0.0
		if not decal.visible:
			continue
		decal.albedo_mix = weight
		var width: float = 2.0 * SPREAD * (radius + maxf(at.y - mat_height_m - radius, 0.0))
		decal.size = Vector3(width, DEPTH_M, width)
		decal.global_position = Vector3(at.x, mat_height_m + TOP_M - DEPTH_M * 0.5, at.z)


static func strength_at(gap_m: float) -> float:
	## Darkness of a patch whose part's skin is `gap_m` over the mat.
	## Example: strength_at(0.0) -> 1.0; strength_at(0.09) -> 0.5; strength_at(0.2) -> 0.0
	return STRENGTH * clampf(1.0 - gap_m / REACH_M, 0.0, 1.0)


static func patch_texture() -> ImageTexture:
	## Round black patch, opaque at the centre and clear at the rim.
	if _patch != null:
		return _patch
	var image: Image = Image.create(PATCH_PX, PATCH_PX, false, Image.FORMAT_RGBA8)
	for y: int in PATCH_PX:
		for x: int in PATCH_PX:
			var from_centre: float = Vector2(x + 0.5, y + 0.5).distance_to(Vector2.ONE * PATCH_PX * 0.5) / (PATCH_PX * 0.5)
			image.set_pixel(x, y, Color(0, 0, 0, patch_alpha(from_centre)))
	_patch = ImageTexture.create_from_image(image)
	return _patch


static func patch_alpha(from_centre: float) -> float:
	## Opacity of the patch at a fraction of its radius.
	## Example: patch_alpha(0.0) -> 1.0; patch_alpha(0.5) -> 0.8; patch_alpha(1.0) -> 0.0
	if from_centre < 0.5:
		return lerpf(1.0, 0.8, from_centre / 0.5)
	return lerpf(0.8, 0.0, clampf((from_centre - 0.5) / 0.5, 0.0, 1.0))
