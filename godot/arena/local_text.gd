class_name LocalText
extends RefCounted
## Translates formatted messages at their presentation boundary.

const KG_PER_LB: float = 0.45359237


static func message(key: String) -> String:
	return TranslationServer.translate(key)


static func label(key: String) -> String:
	## A label of the menus in CAPITALS (operator 07/12/2026: "vamos deixar a
	## CAIXA ALTA", over the redesign's sentence case): translated, middle
	## dots turned to commas, then upper case. Prose (a sentence, or more than
	## 60 letters) keeps its case; format specifiers stay %s / %d.
	## Example: LocalText.label("✕ Advance week") -> "✕ AVANÇAR SEMANA"
	var text: String = undot(message(key))
	if _is_prose(text):
		return text
	return _format_pattern().sub(text.to_upper(), "%${1}d", true).replace("%S", "%s")


static func _is_prose(text: String) -> bool:
	var plain: String = PadGlyphs._pattern().sub(text, "", true).strip_edges()
	return plain.length() > PROSE_LENGTH or _sentence_pattern().search(plain) != null


static var _formats: RegEx
static var _sentences: RegEx
const PROSE_LENGTH: int = 60


static func _format_pattern() -> RegEx:
	## "%02D" -> "%02d" after to_upper (only the conversion letter matters).
	if _formats == null:
		_formats = RegEx.create_from_string("%(\\d*)D")
	return _formats


static func _sentence_pattern() -> RegEx:
	if _sentences == null:
		_sentences = RegEx.create_from_string("[.!?](\\s|$)")
	return _sentences


static func undot(text: String) -> String:
	## "Bloco 1 · seg–ter · ✕ escolher" -> "Bloco 1, seg–ter, ✕ escolher".
	if not "·" in text:
		return text
	return _dot_pattern().sub(text, ", ", true)


static var _dots: RegEx


static func _dot_pattern() -> RegEx:
	if _dots == null:
		_dots = RegEx.create_from_string("\\s*·\\s*")
	return _dots


static func proper(key: String) -> String:
	## A proper name (event, gym, city) on the menus, in capitals like every
	## label (operator 07/12/2026). Example: proper("Rio Open") -> "RIO OPEN"
	return message(key).to_upper()


static func prompt(part: String) -> String:
	## One prompt of a footer, "□ ADVANCE WEEK" -> "□ AVANÇAR SEMANA": the
	## leading glyph tokens stay, the words after them are translated alone.
	## Example: LocalText.prompt("L1 R1 TABS") -> "L1 R1 ABAS"
	if message(part) != part:
		return label(part)
	var words: PackedStringArray = part.split(" ")
	var lead: int = 0
	while lead < words.size() and (words[lead].is_empty() or _is_token(words[lead])):
		lead += 1
	if lead == 0 or lead >= words.size():
		return label(part)
	return " ".join(words.slice(0, lead)) + " " + label(" ".join(words.slice(lead)))


static func _is_token(word: String) -> bool:
	var found: RegExMatch = PadGlyphs._pattern().search(word)
	return found != null and found.get_string() == word


static func weight(lbs: float) -> String:
	if not GamePreferences.metric:
		return "%d lbs" % roundi(lbs)
	var number: String = "%.1f" % (lbs * KG_PER_LB)
	if TranslationServer.get_locale() == GamePreferences.BRAZILIAN:
		number = number.replace(".", ",")
	return "%s kg" % number


static func height(cm: int, imperial: String) -> String:
	return "%d cm" % cm if GamePreferences.metric else imperial


static func months(count: int) -> String:
	return message("%d MONTH" if count == 1 else "%d MONTHS") % count


static func weeks(count: int) -> String:
	return message("%d WEEK" if count == 1 else "%d WEEKS") % count


static func division(source: String) -> String:
	## A division of CafProfile.WEIGHT_CLASSES, its bare name or an ADCC limit, in the
	## player's language and units. Example: "Light / 168.0 lbs / 76.0 kg" -> "LEVE / 76,0 kg"
	if source.ends_with(" KG"):
		return _kg_division(source)
	var name: String = message(source.get_slice(" / ", 0).to_upper())
	if " / " not in source:
		return name
	var limit: String = source.get_slice(" / ", 2 if GamePreferences.metric else 1)
	if TranslationServer.get_locale() == GamePreferences.BRAZILIAN:
		limit = limit.replace(".", ",")
	return "%s / %s" % [name, limit]


static func _kg_division(source: String) -> String:
	var sign: String = source.left(1)
	var value: String = source.substr(1).trim_suffix(" KG")
	if not GamePreferences.metric:
		return sign + "%.1f lbs" % (value.to_float() / KG_PER_LB)
	if TranslationServer.get_locale() == GamePreferences.BRAZILIAN:
		value = value.replace(".", ",")
	return "%s%s kg" % [sign, value]
