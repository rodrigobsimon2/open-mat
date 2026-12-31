class_name CafStandardUniform
extends RefCounted
## The four standard uniforms: Open Mat's own kits, a short-sleeve rash guard and its fight
## shorts (operator 30/12/2026: "vão substituir os kits genericos que temos hoje, deixe
## eles na loja como qualquer outro e vamos poder escolher entre eles"). Whoever has no
## brand's kit wears one of them: the created fighter his own, a rival his academy's, the
## athletes of the warm-up area one each. They are entries of the garment manifests like
## any kit, so the STORE sells them too.
## Example: CafStandardUniform.appearance({}, 2)  # the camo uniform

const DARK: Color = Color(0.10, 0.10, 0.10)
const LIGHT: Color = Color(0.94, 0.94, 0.94)
const BRAND: String = "open_mat"
## Kit ids, by the index a saved fighter keeps (uniform_style).
const STYLES: PackedStringArray = ["open_mat_raglan", "open_mat_shards", "open_mat_camo", "open_mat_zebra"]
const NAMES: PackedStringArray = ["RAGLAN", "SHARDS", "CAMO", "ZEBRA"]


static func appearance(base: Dictionary, style: int = 0) -> Dictionary:
	## Plain gear colours and the uniform `style` (an index of STYLES) for a bout.
	var out: Dictionary = {"rashguard": DARK, "trunks": DARK, "standard_uniform": true}
	out.merge(base, true)
	out["uniform_style"] = posmod(style, STYLES.size())
	return out


static func red_style(blue: int, gym_id: String) -> int:
	## The opponent's uniform: each gym has its own, never the blue fighter's.
	var own: int = posmod(hash(gym_id), STYLES.size() - 1)
	return posmod(blue + 1 + own, STYLES.size())


static func worn_style(profile: CafProfile) -> int:
	## The uniform the created fighter is seen in: the Open Mat rash guard he put on in
	## the STORE, else the one he came with. Example: worn_style(null) -> 0
	var style: int = STYLES.find(worn_rash(profile))
	return style if style >= 0 else profile.uniform_style if profile != null else 0


static func worn_rash(profile: CafProfile) -> String:
	## The kit id of the rash guard the created fighter has on, "" without a fighter.
	if profile == null:
		return ""
	return profile.rashguard_kit if CafRashKits.exists(profile.rashguard_kit) else STYLES[profile.uniform_style]


static func garment_texture(style: int, garment: String) -> Texture2D:
	## Example: garment_texture(0, "trunks")  # the raglan uniform's shorts
	var id: String = STYLES[posmod(style, STYLES.size())]
	return CafRashKits.texture(id) if garment == "rashguard" else CafTrunksKits.texture(id)
