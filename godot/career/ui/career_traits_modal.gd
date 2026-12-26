class_name CareerTraitsModal
extends CareerModal
## TRAINING > TRAITS (operator 01/12/2026, AGENTS.md): the 27 traits in
## their five groups. Not owned: ✕ buys level I with Mat Coins (rating 65+
## and the price; natural traits of the archetype 1/3 off). Owned: ✕ equips or
## unequips while a slot is free (2 slots, +1 per career milestone, 5 max).
## Levels II and III only come from official bouts: the bar shows the trait's
## action count toward the next level, and the rating the level waits for.
## D-pad moves across the grid, ○ closes. The shield rim is the group, the
## frame under the icon the level (bronze, silver, gold).
## Example: hub.open_modal(CareerTraitsModal.create(hub))

const WIDTH: float = 1760.0
const CARD: Vector2 = Vector2(232.0, 112.0)
const ICON_PX: float = 58.0
const LEVEL_COLORS: Array[Color] = [
	Color("#3a4150"), Color("#c9824a"), Color("#d5dae2"), Color("#f2c230")
]
const LEVEL_NAMES: PackedStringArray = ["NOT OWNED", "LEVEL I", "LEVEL II", "LEVEL III"]

var points_label: Label
var slots_label: Label
var slot_row: HBoxContainer
var grid: VBoxContainer
var cards: Dictionary = {}
var detail_name: Label
var detail_effect: Label
var detail_progress: Label
var detail_action: Label
## [group index, position in the group].
var cursor: Vector2i = Vector2i.ZERO


const LOCK_PX: float = 24.0
const LOCKED_TINT: Color = Color(1.0, 1.0, 1.0, 0.38)

static func create(owner_hub: CareerHub) -> CareerTraitsModal:
	var modal: CareerTraitsModal = CareerTraitsModal.new()
	modal.setup(owner_hub, LocalText.message("TRAITS · BUY WITH MAT COINS, LEVEL UP IN OFFICIAL BOUTS"), WIDTH)
	return modal


func build() -> void:
	var top: HBoxContainer = CareerStyle.hbox(24)
	body.add_child(top)
	points_label = CareerFifa.text("", 26, CareerStyle.GREEN, true)
	points_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	top.add_child(points_label)
	slots_label = CareerFifa.text("", 22, UiTokens.INK, true)
	top.add_child(slots_label)
	slot_row = CareerStyle.hbox(10)
	body.add_child(slot_row)
	grid = CareerStyle.vbox(6)
	body.add_child(grid)
	for group: String in FighterTraits.GROUPS:
		var line: HBoxContainer = CareerStyle.hbox(8)
		grid.add_child(line)
		var caption: Label = CareerFifa.title(str(FighterTraits.GROUP_TITLES[group]), 20, CareerFifa.MUTED_LIGHT, 800)
		caption.custom_minimum_size = Vector2(170.0, CARD.y)
		caption.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
		caption.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		line.add_child(caption)
		for id: String in FighterTraits.in_group(group):
			var card: Control = _card(id)
			line.add_child(card)
			cards[id] = card
	var bar: PanelContainer = PanelContainer.new()
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(UiTokens.PAPER, 0.9)
	style.border_width_left = UiFocus.BORDER
	style.border_color = UiFocus.COLOR
	style.set_content_margin_all(12.0)
	bar.add_theme_stylebox_override("panel", style)
	body.add_child(bar)
	var detail: VBoxContainer = CareerStyle.vbox(2)
	bar.add_child(detail)
	var head: HBoxContainer = CareerStyle.hbox(24)
	detail.add_child(head)
	detail_name = CareerFifa.text("", 28, UiTokens.INK, true)
	detail_name.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	head.add_child(detail_name)
	detail_action = CareerFifa.text("", 24, CareerStyle.GREEN, true)
	head.add_child(detail_action)
	detail_effect = CareerFifa.text("", 20, CafRatingColumns.LEVEL, false)
	detail_effect.clip_text = true
	detail.add_child(detail_effect)
	detail_progress = CareerFifa.text("", 18, CareerFifa.MUTED_LIGHT, false)
	detail.add_child(detail_progress)
	body.add_child(CareerFifa.pad_prompt(["✛ TRAIT", "✕ BUY / EQUIP", "○ CLOSE"], 17))
	_refresh()


func _card(id: String) -> Control:
	var card: PanelContainer = PanelContainer.new()
	card.custom_minimum_size = CARD
	card.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var row: HBoxContainer = CareerStyle.hbox(8)
	card.add_child(row)
	var icon_box: VBoxContainer = CareerStyle.vbox(2)
	row.add_child(icon_box)
	var picture: TextureRect = TextureRect.new()
	picture.name = "Icon"
	picture.texture = CareerIcons.texture(FighterTraits.icon(id), ICON_PX)
	picture.custom_minimum_size = Vector2(ICON_PX, ICON_PX)
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	icon_box.add_child(picture)
	var lock: LockBadge = LockBadge.create(LOCK_PX)
	lock.position = Vector2(ICON_PX - LOCK_PX + 4.0, -4.0)
	lock.visible = false
	picture.add_child(lock)
	var level_strip: ColorRect = ColorRect.new()
	level_strip.name = "Level"
	level_strip.custom_minimum_size = Vector2(ICON_PX, 6.0)
	icon_box.add_child(level_strip)
	var info: VBoxContainer = CareerStyle.vbox(0)
	info.name = "Info"
	info.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(info)
	var name_label: Label = CareerFifa.title(FighterTraits.display_name(id), 18, UiTokens.INK, 800)
	name_label.name = "Name"
	name_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	name_label.custom_minimum_size.x = CARD.x - ICON_PX - 36.0
	info.add_child(name_label)
	var status: Label = CareerFifa.text("", 14, CareerFifa.MUTED_LIGHT, true)
	status.name = "Status"
	info.add_child(status)
	var progress: Control = Control.new()
	progress.name = "Progress"
	progress.custom_minimum_size = Vector2(CARD.x - ICON_PX - 36.0, 6.0)
	info.add_child(progress)
	return card


func focus_default() -> void:
	## The grid is driven by the D-pad in _unhandled_input; nothing to focus.
	get_viewport().gui_release_focus()


func selected_id() -> String:
	var group: PackedStringArray = FighterTraits.in_group(FighterTraits.GROUPS[cursor.x])
	return group[clampi(cursor.y, 0, group.size() - 1)]


func move(step: Vector2i) -> void:
	UiAudio.cue(UiAudio.Cue.SWITCH)
	var groups: int = FighterTraits.GROUPS.size()
	cursor.x = posmod(cursor.x + step.y, groups)
	var size_now: int = FighterTraits.in_group(FighterTraits.GROUPS[cursor.x]).size()
	cursor.y = clampi(posmod(cursor.y + step.x, maxi(size_now, 1)) if step.x != 0 else cursor.y, 0, size_now - 1)
	_refresh()


func select(id: String) -> void:
	for group_index: int in range(FighterTraits.GROUPS.size()):
		var group: PackedStringArray = FighterTraits.in_group(FighterTraits.GROUPS[group_index])
		if id in group:
			cursor = Vector2i(group_index, group.find(id))
	_refresh()


func act() -> bool:
	## ✕: buy level I, or equip / unequip an owned trait.
	var profile: CafProfile = hub.session.profile
	var id: String = selected_id()
	var done: bool = false
	if not profile.owns_trait(id):
		done = profile.buy_trait(id)
		if done and profile.equipped.size() < hub.session.state.trait_slots():
			profile.equip_trait(id, hub.session.state.trait_slots())
	elif id in profile.equipped:
		done = profile.unequip_trait(id)
	else:
		done = profile.equip_trait(id, hub.session.state.trait_slots())
	UiAudio.cue(UiAudio.Cue.CONFIRM if done else UiAudio.Cue.LOCKED)
	if done:
		hub.session.save()
	_refresh()
	return done


func _unhandled_input(event: InputEvent) -> void:
	if hub == null or hub.modals.is_empty() or hub.modals[hub.modals.size() - 1] != self:
		return
	if event.is_action_pressed(&"ui_left", true):
		move(Vector2i(-1, 0))
	elif event.is_action_pressed(&"ui_right", true):
		move(Vector2i(1, 0))
	elif event.is_action_pressed(&"ui_up", true):
		move(Vector2i(0, -1))
	elif event.is_action_pressed(&"ui_down", true):
		move(Vector2i(0, 1))
	elif event.is_action_pressed(&"ui_accept"):
		act()
	else:
		return
	get_viewport().set_input_as_handled()


static func can_use(profile: CafProfile, state: CareerState, id: String) -> bool:
	## True when ✕ does something on this trait now: buy it (rating and SP
	## met), equip it (a slot free) or unequip it. Otherwise the card is
	## dimmed with a padlock (operator 07/12/2026).
	## Example: can_use(profile, state, "guard_puller") -> false for a wrestler
	if not profile.owns_trait(id):
		return profile.trait_block_reason(id).is_empty()
	return id in profile.equipped or profile.equipped.size() < state.trait_slots()


static func action_text(profile: CafProfile, state: CareerState, id: String) -> String:
	## What ✕ does on this trait now, or why it cannot.
	if not profile.owns_trait(id):
		var reason: String = profile.trait_block_reason(id)
		return LocalText.message("✕ BUY  %s") % CareerStyle.money(profile.trait_price(id)) if reason.is_empty() else reason
	if id in profile.equipped:
		return "✕ UNEQUIP"
	if profile.equipped.size() >= state.trait_slots():
		return LocalText.message("ALL %d SLOTS IN USE") % state.trait_slots()
	return "✕ EQUIP"


static func progress_text(profile: CafProfile, id: String) -> String:
	## "RAISED BY SWEEPS · 5 / 8 FOR LEVEL II · NEEDS BOTTOM OFF 72"
	var entry: Dictionary = FighterTraits.definition(id)
	var level: int = profile.trait_level(id)
	var key: String = str(entry["rating"])
	## Every piece in capitals, values included (operator 07/12/2026).
	var rating: String = LocalText.label(str(FighterTraits.RATING_TITLES.get(key, key)))
	var parts: PackedStringArray = [LocalText.label("RAISED BY %s IN OFFICIAL BOUTS") % LocalText.label(str(entry["act"]))]
	if level >= FighterTraits.MAX_LEVEL:
		parts.append(LocalText.label("GOLD"))
	elif level > 0:
		var goal: int = FighterTraits.next_goal(id, level)
		parts.append(LocalText.label("%d / %d FOR %s") % [profile.trait_progress(id), goal, LocalText.label(LEVEL_NAMES[level + 1])])
		var needed: int = FighterTraits.REQUIREMENT[level + 1]
		if not key.is_empty() and profile.trait_rating(id) < needed:
			parts.append(LocalText.label("NEEDS %s %d") % [rating, needed])
	elif not key.is_empty():
		parts.append(LocalText.label("REQUIRES %s %d / %d / %d") % [
			rating, FighterTraits.REQUIREMENT[1], FighterTraits.REQUIREMENT[2], FighterTraits.REQUIREMENT[3],
		])
	return ", ".join(parts)


func _refresh() -> void:
	var profile: CafProfile = hub.session.profile
	var state: CareerState = hub.session.state
	points_label.text = LocalText.label("AVAILABLE: %s") % CareerStyle.money(profile.coins)
	slots_label.text = LocalText.label("EQUIPPED %d / %d%s") % [profile.equipped.size(), state.trait_slots(), _next_slot_text(state)]
	_show_slots(profile, state)
	var chosen: String = selected_id()
	for id: String in cards:
		var card: PanelContainer = cards[id]
		var level: int = profile.trait_level(id)
		var equipped: bool = id in profile.equipped
		var style: StyleBoxFlat = CareerFifa.flat(Color(UiTokens.PAPER, 0.92))
		style.set_content_margin_all(8.0)
		if equipped:
			style.border_width_left = 4
			style.border_color = CareerStyle.GREEN
		if id == chosen:
			style.set_border_width_all(UiFocus.BORDER)
			style.border_color = UiFocus.COLOR
		card.add_theme_stylebox_override("panel", style)
		var usable: bool = can_use(profile, state, id)
		var tint: Color = Color.WHITE if usable else LOCKED_TINT  # the padlock itself stays bright
		(card.find_child("Icon", true, false) as CanvasItem).self_modulate = tint
		(card.find_child("Level", true, false) as CanvasItem).modulate = tint
		(card.find_child("Info", true, false) as CanvasItem).modulate = tint
		(card.find_child("Lock", true, false) as Control).visible = not usable
		(card.find_child("Level", true, false) as ColorRect).color = LEVEL_COLORS[level]
		var status: Label = card.find_child("Status", true, false) as Label
		if level == 0:
			status.text = CareerStyle.money(profile.trait_price(id)) + ("  ·  NATURAL" if FighterTraits.natural_to(id, profile.archetype_id) else "")
		else:
			status.text = LocalText.label(LEVEL_NAMES[level]) + (", " + LocalText.label("EQUIPPED") if equipped else "")
		var holder: Control = card.find_child("Progress", true, false) as Control
		for child: Node in holder.get_children():
			child.queue_free()
		if level > 0 and level < FighterTraits.MAX_LEVEL:
			var ratio: float = float(profile.trait_progress(id)) / maxf(1.0, FighterTraits.next_goal(id, level))
			holder.add_child(CareerFifa.bar(holder.custom_minimum_size, clampf(ratio, 0.0, 1.0), LEVEL_COLORS[level + 1], Color(UiTokens.INK, 0.15)))
	var level_now: int = profile.trait_level(chosen)
	detail_name.text = "%s, %s" % [LocalText.label(FighterTraits.display_name(chosen)), LocalText.label(LEVEL_NAMES[level_now])]
	var effect: String = LocalText.label("NOW: ") + FighterTraits.effect_text(chosen, level_now) if level_now > 0 else LocalText.label("LEVEL I: ") + FighterTraits.effect_text(chosen, 1)
	# Keep the second line reserved when the selected trait has reached Gold.
	var gold: String = LocalText.label("GOLD: ") + FighterTraits.effect_text(chosen, FighterTraits.MAX_LEVEL) if level_now < FighterTraits.MAX_LEVEL else " "
	detail_effect.text = ("%s\n%s" % [effect, gold])
	detail_progress.text = LocalText.label(progress_text(profile, chosen))
	detail_action.text = LocalText.label(action_text(profile, state, chosen))


func _next_slot_text(state: CareerState) -> String:
	if state.trait_slots() >= FighterTraits.MAX_SLOTS:
		return ""
	for id: String in CareerState.SLOT_MILESTONES:
		if not id in state.milestones:
			return ", " + LocalText.label("NEXT SLOT: %s") % _milestone_title(id).to_upper()
	return ""


static func _milestone_title(milestone: String) -> String:
	return LocalText.message(str(CareerState.MILESTONE_TITLES.get(milestone, "")))


func _show_slots(profile: CafProfile, state: CareerState) -> void:
	for child: Node in slot_row.get_children():
		slot_row.remove_child(child)
		child.queue_free()
	for index: int in range(FighterTraits.MAX_SLOTS):
		var box: PanelContainer = PanelContainer.new()
		box.custom_minimum_size = Vector2(320.0, 52.0)
		var style: StyleBoxFlat = CareerFifa.flat(Color(UiTokens.PAPER, 0.9))
		style.set_content_margin_all(6.0)
		box.add_theme_stylebox_override("panel", style)
		slot_row.add_child(box)
		var line: HBoxContainer = CareerStyle.hbox(8)
		box.add_child(line)
		if index < profile.equipped.size():
			var id: String = profile.equipped[index]
			var picture: TextureRect = TextureRect.new()
			picture.texture = CareerIcons.texture(FighterTraits.icon(id), 40.0)
			picture.custom_minimum_size = Vector2(40.0, 40.0)
			picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
			picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
			line.add_child(picture)
			line.add_child(CareerFifa.title("%s  %s" % [FighterTraits.display_name(id), LEVEL_NAMES[profile.trait_level(id)].trim_prefix("LEVEL ")], 18, UiTokens.INK, 800))
		elif index < state.trait_slots():
			line.add_child(CareerFifa.title("FREE SLOT", 18, CareerFifa.MUTED_LIGHT, 700))
		else:
			var remaining: Array = Array(CareerState.SLOT_MILESTONES).filter(
				func(id: String) -> bool: return not id in state.milestones
			)
			var locked_index: int = index - state.trait_slots()
			var milestone: String = str(remaining[mini(locked_index, remaining.size() - 1)]) if not remaining.is_empty() else ""
			line.add_child(CareerFifa.title(LocalText.message("LOCKED · ") + _milestone_title(milestone), 16, CareerFifa.MUTED_LIGHT, 700))
