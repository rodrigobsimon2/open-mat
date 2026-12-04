class_name LocalText
extends RefCounted
## Translates formatted messages at their presentation boundary.

const KG_PER_LB: float = 0.45359237


static func message(key: String) -> String:
	return TranslationServer.translate(key)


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


static func division(source: String) -> String:
	if source.ends_with(" KG"):
		return _kg_division(source)
	var name: String = message(source.get_slice(" / ", 0).to_upper())
	if " / " not in source:
		return name
	var limit: String = source.get_slice(" / ", 1)
	if limit.to_lower().ends_with(" lbs") and GamePreferences.metric:
		var converted: String = weight(limit.to_float())
		limit = converted.replace(" kg", "+ kg") if "+" in limit else converted
	return "%s / %s" % [name, limit]


static func _kg_division(source: String) -> String:
	var sign: String = source.left(1)
	var value: String = source.substr(1).trim_suffix(" KG")
	if not GamePreferences.metric:
		return sign + "%.1f lbs" % (value.to_float() / KG_PER_LB)
	if TranslationServer.get_locale() == GamePreferences.BRAZILIAN:
		value = value.replace(".", ",")
	return "%s%s kg" % [sign, value]
