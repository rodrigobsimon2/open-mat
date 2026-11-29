class_name CareerGymTab
extends CareerTab
## GYM & SKILLS (spec "composicao" §3.3): top 25% the current gym card (logo,
## city, fee, active bonus, loyalty bar, teaching toggle, □ SWITCH GYM);
## bottom 75% the Create-a-Fighter ratings (same skill points and upgrade
## costs as CafProfile; ✕ on a rating buys +1) and the archetype's signature
## techniques with their level 1-3 (CafArchetype.signature_levels).
## Example: hub.tabs[2].secondary()  # opens the gym directory

var rating_buttons: Array[Button] = []
var teach_button: Button
var _banner: HBoxContainer
var _ratings: VBoxContainer
## Height share of the gym banner; the 13 rating rows need the rest.
const BANNER_SHARE: float = 0.2

var _techniques: VBoxContainer
var _points_label: Label


func build() -> void:
	var banner_panel: PanelContainer = CareerStyle.panel(Vector2(size.x, size.y * BANNER_SHARE - 8.0))
	banner_panel.size = Vector2(size.x, size.y * BANNER_SHARE - 8.0)
	add_child(banner_panel)
	_banner = CareerStyle.hbox(26)
	banner_panel.add_child(_banner)
	var lower_y: float = size.y * BANNER_SHARE + 8.0
	var left: PanelContainer = CareerStyle.panel(Vector2(size.x * 0.58, size.y - lower_y))
	left.position = Vector2(0.0, lower_y)
	left.size = Vector2(size.x * 0.58, size.y - lower_y)
	add_child(left)
	_ratings = CareerStyle.vbox(2)
	left.add_child(_ratings)
	var right: PanelContainer = CareerStyle.panel(Vector2(size.x * 0.42 - 16.0, size.y - lower_y))
	right.position = Vector2(size.x * 0.58 + 16.0, lower_y)
	right.size = Vector2(size.x * 0.42 - 16.0, size.y - lower_y)
	add_child(right)
	_techniques = CareerStyle.vbox(10)
	right.add_child(_techniques)


func prompts() -> String:
	return "✕ UPGRADE RATING / TOGGLE    ○ BACK    △ ADVANCE WEEK    □ SWITCH GYM"


func refresh() -> void:
	for holder: Container in [_banner, _ratings, _techniques]:
		for child: Node in holder.get_children():
			holder.remove_child(child)
			child.queue_free()
	_build_banner()
	_build_ratings()
	_build_techniques()


func _build_banner() -> void:
	var state: CareerState = hub.session.state
	_banner.add_child(CareerStyle.gym_mark(state.active_gym_id, 124.0))
	var text: VBoxContainer = CareerStyle.vbox(4)
	text.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	text.add_child(CareerStyle.label(str(state.gym()["name"]).to_upper(), 34, CareerStyle.TEXT, true))
	text.add_child(CareerStyle.label(str(state.gym()["city"]).to_upper(), 18, CareerStyle.MUTED, true))
	var fee: String = "FEE WAIVED (TEACHING)" if state.teaching_at_gym else "MONTHLY FEE: %s/mo" % CareerStyle.money(int(state.gym()["cost"]))
	text.add_child(CareerStyle.label("%s  ·  %s" % [state.gym()["bonus_text"], fee], 18, CareerStyle.BLUE.lightened(0.3), true))
	var loyalty: HBoxContainer = CareerStyle.hbox(12)
	loyalty.add_child(CareerStyle.label("LOYALTY", 16, CareerStyle.MUTED, true))
	var meter: CareerMeter = CareerMeter.create(CareerStyle.BLUE, Vector2(420.0, 14.0), CareerLoyalty.LOYAL_MONTHS)
	meter.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	meter.set_value(mini(state.months_at_current_gym, CareerLoyalty.LOYAL_MONTHS))
	loyalty.add_child(meter)
	loyalty.add_child(CareerStyle.label("%d / 12 MO   ·   < 12 MO = CREONTE TAG" % state.months_at_current_gym, 16, CareerStyle.TEXT, true))
	text.add_child(loyalty)
	_banner.add_child(text)
	var buttons: VBoxContainer = CareerStyle.vbox(10)
	teach_button = CareerStyle.action_button("TEACH CLASSES: %s" % ("ON" if state.teaching_at_gym else "OFF"), CareerStyle.BLUE, 330.0)
	teach_button.pressed.connect(_toggle_teaching)
	buttons.add_child(teach_button)
	var switch_button: Button = CareerStyle.action_button("□  SWITCH GYM", CareerStyle.FOCUS, 330.0)
	switch_button.pressed.connect(secondary)
	buttons.add_child(switch_button)
	_banner.add_child(buttons)


func _toggle_teaching() -> void:
	CareerLoyalty.teach(hub.session.state, not hub.session.state.teaching_at_gym)
	hub.refresh_all()
	teach_button.grab_focus()


func secondary() -> void:
	hub.open_modal(CareerGymModal.create(hub))


func _build_ratings() -> void:
	var profile: CafProfile = hub.session.profile
	var head: HBoxContainer = CareerStyle.hbox(20)
	head.add_child(CareerStyle.header("GRAPPLING ATTRIBUTES", CareerStyle.FOCUS, 520.0))
	_points_label = CareerStyle.label("AVAILABLE: %d SP" % profile.skill_points, 22, CareerStyle.GREEN, true)
	head.add_child(_points_label)
	_ratings.add_child(head)
	rating_buttons.clear()
	var ratings: Dictionary = profile.ratings()
	for key: String in CreateAFighter.rating_keys():
		_ratings.add_child(_rating_row(key, int(ratings[key])))


func _rating_row(key: String, value: int) -> Button:
	var width: float = size.x * 0.58 - 40.0
	var button: Button = CareerStyle.card_button(Vector2(width, 40.0))
	(button.get_theme_stylebox("normal") as StyleBoxFlat).content_margin_top = 2.0
	var row: HBoxContainer = CareerStyle.hbox(14)
	row.position = Vector2(14.0, 4.0)
	row.size = Vector2(width - 28.0, 32.0)
	button.add_child(row)
	var name: Label = CareerStyle.label(rating_title(key), 18, CareerStyle.TEXT, true)
	name.custom_minimum_size.x = 330.0
	row.add_child(name)
	var meter: CareerMeter = CareerMeter.create(CareerStyle.BLUE, Vector2(width - 600.0, 12.0), CafArchetype.RATING_MAX)
	meter.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	meter.set_value(value)
	row.add_child(meter)
	row.add_child(CareerStyle.label(str(value), 22, CareerStyle.TEXT, true))
	var cost: Label = CareerStyle.label("+1 · %d SP" % CafProfile.upgrade_cost(value), 16, CareerStyle.GREEN if hub.session.profile.can_upgrade(key) else CareerStyle.DIM, true)
	row.add_child(cost)
	CareerStyle.ignore_mouse(button)
	button.pressed.connect(_upgrade.bind(key, rating_buttons.size()))
	rating_buttons.append(button)
	return button


static func rating_title(key: String) -> String:
	if CafArchetype.PHYSICAL_LABELS.has(key):
		return str(CafArchetype.PHYSICAL_LABELS[key])
	var area: String = key.get_slice("_", 0)
	return "%s %s" % [CafArchetype.SKILL_LABELS.get(area, area.to_upper()), "OFFENSE" if key.ends_with("offense") else "DEFENSE"]


func _upgrade(key: String, index: int) -> void:
	if not hub.session.profile.upgrade(key):
		hub.toast("NOT ENOUGH SKILL POINTS")
		return
	hub.session.save()
	hub.refresh_all()
	rating_buttons[index].grab_focus()


func _build_techniques() -> void:
	var profile: CafProfile = hub.session.profile
	_techniques.add_child(CareerStyle.header("SIGNATURE TECHNIQUES · LEVEL 1–3", CareerStyle.BLUE, size.x * 0.42 - 52.0))
	_techniques.add_child(CareerStyle.label("ARCHETYPE: %s" % profile.archetype().display_name().to_upper(), 18, CareerStyle.MUTED, true))
	for technique: Array in profile.archetype().signature_levels(7):
		var level: int = int(technique[1])
		var row: HBoxContainer = CareerStyle.hbox(12)
		var name: Label = CareerStyle.label(str(technique[0]).to_upper(), 20, CareerStyle.TEXT, true)
		name.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		row.add_child(name)
		for pip: int in range(3):
			row.add_child(CareerBadge.tag("", CareerStyle.FOCUS if pip < level else CareerStyle.BORDER, Vector2(30.0, 14.0)))
		_techniques.add_child(row)
	_techniques.add_child(CareerStyle.wrap("Levels 1–3 come from the original style template (sys/careermove) for this archetype. Drill blocks earn the skill points; the gym bonus multiplies them.", 16, CareerStyle.MUTED, size.x * 0.42 - 60.0))
