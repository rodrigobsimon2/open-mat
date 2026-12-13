class_name CafStandardUniform
extends RefCounted
## The four standard uniforms: a short-sleeve rash guard and fight shorts cut from
## one fabric, with no logo of Open Mat or of a gym (operator, 13/12/2026). Each
## fabric is a 2048 px texture over the whole kit atlas (assets/caf/uniform/<id>.png,
## drawn by tools/uniform_textures/render.sh), so every island of both garments
## has cloth and the seams need no matching.
## Example: CafStandardUniform.appearance({}, 2)  # the leopard uniform

const DARK: Color = Color(0.10, 0.10, 0.10)
const LIGHT: Color = Color(0.94, 0.94, 0.94)
## id -> name shown in the CAF, in the order the row cycles.
const STYLES: PackedStringArray = ["classic", "checker", "leopard", "zebra"]
const NAMES: PackedStringArray = ["BLACK AND WHITE", "CHECKERED", "LEOPARD", "ZEBRA"]
const PATH: String = "res://assets/caf/uniform/%s.png"

static var _fabrics: Dictionary[String, Texture2D] = {}


static func appearance(base: Dictionary, style: int = 0) -> Dictionary:
	## Plain gear colours and the fabric of `style` (an index of STYLES) for a bout.
	var out: Dictionary = {"rashguard": DARK, "trunks": DARK, "standard_uniform": true}
	out.merge(base, true)
	out["uniform_style"] = posmod(style, STYLES.size())
	return out


static func red_style(blue: int, gym_id: String) -> int:
	## The opponent's uniform: each gym has its own, never the blue fighter's.
	var own: int = posmod(hash(gym_id), STYLES.size() - 1)
	return posmod(blue + 1 + own, STYLES.size())


static func garment_texture(style: int) -> Texture2D:
	## The fabric of one standard uniform, loaded once.
	var id: String = STYLES[posmod(style, STYLES.size())]
	if not _fabrics.has(id):
		_fabrics[id] = load(PATH % id) as Texture2D
	return _fabrics[id]
