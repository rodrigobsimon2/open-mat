class_name CareerRatingsModal
extends CareerModal
## ALL RATINGS (TRAINING > DRILL FOCUS, career UI v2): the 13 ratings of the
## created fighter (the same ones Create a Fighter shows), ✕ buys +1 with the
## skill points earned in bouts and drills, at the progressive CAF price; and the archetype's signature techniques.
## Example: hub.open_modal(CareerRatingsModal.create(hub))

const ROW_SIZE: Vector2 = Vector2(560.0, 46.0)

var rating_buttons: Array[Button] = []
var points_label: Label


static func create(owner_hub: CareerHub) -> CareerRatingsModal:
	var modal: CareerRatingsModal = CareerRatingsModal.new()
	modal.setup(owner_hub, "GRAPPLING ATTRIBUTES · SPEND SKILL POINTS", 1240.0)
	return modal


func build() -> void:
	points_label = CareerFifa.text("", 22, CareerStyle.GREEN, true)
	body.add_child(points_label)
	var columns: HBoxContainer = CareerStyle.hbox(24)
	body.add_child(columns)
	var grid: GridContainer = GridContainer.new()
	grid.columns = 2
	grid.add_theme_constant_override("h_separation", 12)
	grid.add_theme_constant_override("v_separation", 8)
	columns.add_child(grid)
	for key: String in CafEditRows.rating_keys():
		grid.add_child(_rating(key))
	body.add_child(_techniques())
	body.add_child(CareerFifa.pad_prompt(["✕ BUY +1 ATTRIBUTE", "○ CLOSE"], 17))
	_refresh()


func _rating(key: String) -> Button:
	var button: Button = CareerFifa.card(ROW_SIZE)
	var line: HBoxContainer = CareerStyle.hbox(10)
	line.position = Vector2(14.0, 6.0)
	line.size = ROW_SIZE - Vector2(28.0, 12.0)
	button.add_child(line)
	var name: Label = CareerFifa.text(CafEditRows.rating_label(key), 18, CareerStyle.TEXT, true)
	name.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	line.add_child(name)
	var value: Label = CareerFifa.text("", 18, CareerStyle.GREEN, true)
	value.name = "Value"
	line.add_child(value)
	CareerStyle.ignore_mouse(button)
	button.set_meta("rating", key)
	button.pressed.connect(_buy.bind(key, rating_buttons.size()))
	rating_buttons.append(button)
	return button


func _techniques() -> Control:
	var profile: CafProfile = hub.session.profile
	var box: VBoxContainer = CareerStyle.vbox(4)
	box.add_child(CareerFifa.text("SIGNATURE TECHNIQUES · %s" % profile.archetype().display_name().to_upper(), 18, CareerStyle.BLUE.lightened(0.3), true))
	var names: PackedStringArray = []
	for technique: Array in profile.archetype().signature_levels(6):
		names.append("%s (LV %d)" % [str(technique[0]).to_upper(), int(technique[1])])
	box.add_child(CareerFifa.wrap("  ·  ".join(names), 15, CareerStyle.MUTED, 1180.0))
	return box


func _refresh() -> void:
	var profile: CafProfile = hub.session.profile
	points_label.text = "AVAILABLE: %d SKILL POINTS" % profile.skill_points
	if profile.badge != GrapplingAttributes.Badge.NONE:
		points_label.text += "    ·    " + CafEditRows.badge_effect(profile.badge)
	var ratings: Dictionary = profile.ratings()
	for button: Button in rating_buttons:
		var key: String = str(button.get_meta("rating"))
		var current: int = int(ratings[key])
		var value: Label = button.find_child("Value", true, false) as Label
		var cap: int = profile.rating_cap(key)
		var price: String = "%d SP" % profile.next_upgrade_cost(key) if current < cap else "MAX"
		value.text = "%d / %d   ·   %s" % [current, cap, price]


func _buy(key: String, index: int) -> void:
	if not hub.session.profile.upgrade(key):
		return
	hub.session.save()
	_refresh()
	rating_buttons[index].grab_focus()
