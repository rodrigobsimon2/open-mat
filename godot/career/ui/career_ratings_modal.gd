class_name CareerRatingsModal
extends CareerModal
## ALL RATINGS (TRAINING > DRILL FOCUS): the 13 ratings of the created fighter
## as the same segmented columns as the New Career build (CafRatingColumns,
## operator 30/11/2026: "essa tela tem que mudar também pra se adequar àquela
## de criar a build ... tire esses tooltips"). Yellow is the starting level,
## green what training already bought, grey the room to the cap, white the
## cap. ◀ ▶ choose a column, ✕ adds +1 at the progressive CAF price shown in
## the bar under the columns (cyan = pending), □ takes back one pending point
## of that column, △ confirms and saves the pending points, ○ closes and
## refunds whatever was not confirmed (operator 01/12/2026: "tem que ser
## possível confirmar a compra dos atributos e ... remover antes de confirmar").
## No technique list; the corner shows how many traits are equipped
## (TRAINING > TRAITS). A confirmed purchase can unlock a trait level that was
## waiting for the rating (CafProfile.refresh_trait_levels).
## Example: hub.open_modal(CareerRatingsModal.create(hub))

const COLUMNS_SIZE: Vector2 = Vector2(1196.0, 440.0)

var columns: CafRatingColumns
var points_label: Label
var trait_name: Label
var selected_name: Label
var selected_value: Label
var selected_price: Label
## What the selected rating improves and where it acts (RatingGuide).
var selected_help: Label
var pending_label: Label
var selected: int = 0


static func create(owner_hub: CareerHub) -> CareerRatingsModal:
	var modal: CareerRatingsModal = CareerRatingsModal.new()
	modal.setup(owner_hub, "GRAPPLING ATTRIBUTES · SPEND MAT COINS", 1240.0)
	return modal


static func keys() -> PackedStringArray:
	## Column order, left to right (the same as the build).
	var out: PackedStringArray = []
	for group: Array in CafRatingColumns.groups():
		out.append_array(group[1])
	return out


func build() -> void:
	var top: HBoxContainer = CareerStyle.hbox(18)
	body.add_child(top)
	points_label = CareerFifa.text("", 26, CareerStyle.GREEN, true)
	points_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	top.add_child(points_label)
	pending_label = CareerFifa.text("", 22, CafRatingColumns.PENDING, true)
	top.add_child(pending_label)
	trait_name = CareerFifa.text("", 20, CareerStyle.TEXT, true)
	top.add_child(trait_name)
	columns = CafRatingColumns.new()
	columns.custom_minimum_size = COLUMNS_SIZE
	body.add_child(columns)
	var bar: PanelContainer = PanelContainer.new()
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(UiTokens.PAPER, 0.9)
	style.border_width_left = UiFocus.BORDER
	style.border_color = UiFocus.COLOR
	style.content_margin_left = 20.0
	style.content_margin_right = 20.0
	style.content_margin_top = 8.0
	style.content_margin_bottom = 8.0
	bar.add_theme_stylebox_override("panel", style)
	body.add_child(bar)
	var line: HBoxContainer = CareerStyle.hbox(24)
	bar.add_child(line)
	selected_name = CareerFifa.text("", 26, UiTokens.INK, true)
	selected_name.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	line.add_child(selected_name)
	selected_value = CareerFifa.text("", 26, CafRatingColumns.LEVEL, true)
	line.add_child(selected_value)
	selected_price = CareerFifa.text("", 26, CareerStyle.GREEN, true)
	line.add_child(selected_price)
	var column_box: VBoxContainer = CareerStyle.vbox(6)
	bar.remove_child(line)
	bar.add_child(column_box)
	column_box.add_child(line)
	selected_help = CareerFifa.wrap("", 19, UiTokens.INK_2, 1180.0)
	column_box.add_child(selected_help)
	body.add_child(
		CareerFifa.pad_prompt(["◀▶ ATTRIBUTE", "✕ ADD +1", "□ REMOVE", "△ CONFIRM", "○ CANCEL"], 17)
	)
	# Only what this screen adds can be taken back with □.
	hub.session.profile.commit_purchases()
	_refresh()


func focus_default() -> void:
	## Columns are driven by ◀ ▶ / ✕ in _unhandled_input; nothing to focus.
	get_viewport().gui_release_focus()


func select(index: int) -> void:
	selected = posmod(index, keys().size())
	_refresh()


func selected_key() -> String:
	return keys()[selected]


func buy_selected() -> bool:
	## ✕: +1 pending on the chosen rating when the fighter can pay and is below
	## the cap. Nothing is saved until △ confirm_purchases().
	if not hub.session.profile.upgrade(selected_key()):
		return false
	_refresh()
	return true


func remove_selected() -> bool:
	## □: take back the last pending point of the chosen rating (SP refunded).
	if not hub.session.profile.refund(selected_key()):
		return false
	_refresh()
	return true


func secondary() -> void:
	UiAudio.cue(UiAudio.Cue.BACK if remove_selected() else UiAudio.Cue.LOCKED)


func confirm_purchases() -> bool:
	## △: keep the pending points, unlock trait levels waiting for them, save.
	var profile: CafProfile = hub.session.profile
	if profile.pending_cost() == 0:
		return false
	profile.commit_purchases()
	profile.refresh_trait_levels()
	hub.session.save()
	_refresh()
	return true


func close() -> void:
	## ○: leaving without △ refunds the pending points.
	if hub != null:
		hub.session.profile.discard_purchases()
	super.close()


func _unhandled_input(event: InputEvent) -> void:
	if hub == null or hub.modals.is_empty() or hub.modals[hub.modals.size() - 1] != self:
		return
	if event.is_action_pressed(&"ui_left", true):
		select(selected - 1)
		UiAudio.cue(UiAudio.Cue.FOCUS)
	elif event.is_action_pressed(&"ui_right", true):
		select(selected + 1)
		UiAudio.cue(UiAudio.Cue.FOCUS)
	elif event.is_action_pressed(&"ui_accept"):
		UiAudio.cue(UiAudio.Cue.CONFIRM if buy_selected() else UiAudio.Cue.LOCKED)
	elif event.is_action_pressed(CareerHub.SECONDARY):
		UiAudio.cue(UiAudio.Cue.CONFIRM if confirm_purchases() else UiAudio.Cue.LOCKED)
	else:
		return
	get_viewport().set_input_as_handled()


func trained(profile: CafProfile) -> Dictionary:
	## The ratings before training: what the columns draw green is what SP bought.
	var current: Dictionary = profile.ratings()
	var out: Dictionary = {}
	for key: String in current:
		out[key] = maxi(int(current[key]) - int(profile.upgrades.get(key, 0)), 1)
	return out


func _refresh() -> void:
	var profile: CafProfile = hub.session.profile
	points_label.text = LocalText.message("AVAILABLE: %s") % CareerStyle.money(profile.coins)
	var spent: int = profile.pending_cost()
	pending_label.text = LocalText.message("PENDING  %s  ·  △ CONFIRM") % CareerStyle.money(spent) if spent > 0 else ""
	trait_name.text = LocalText.message("TRAITS  %d / %d EQUIPPED") % [profile.equipped.size(), hub.session.state.trait_slots()]
	var caps: Dictionary = {}
	for key: String in keys():
		caps[key] = profile.rating_cap(key)
	columns.selected = selected_key()
	var pending: Dictionary = {}
	for key: String in keys():
		pending[key] = profile.pending_upgrades(key)
	columns.pending = pending
	columns.show_ratings(profile.ratings(), trained(profile), caps)
	var key: String = selected_key()
	var current: int = int(profile.ratings()[key])
	selected_name.text = LocalText.label(CafEditRows.rating_label(key))
	selected_help.text = RatingGuide.explain(key)
	var held: int = profile.pending_upgrades(key)
	selected_value.text = "%d / %d" % [current, profile.rating_cap(key)]
	if held > 0:
		selected_value.text += "  (+%d)" % held
	if current >= profile.rating_cap(key):
		selected_price.text = "MAX"
		selected_price.add_theme_color_override("font_color", CareerStyle.MUTED)
	else:
		var price: int = profile.next_upgrade_cost(key)
		selected_price.text = LocalText.message("+1  ·  %s") % CareerStyle.money(price)
		selected_price.add_theme_color_override(
			"font_color", CareerStyle.GREEN if profile.coins >= price else CafRatingColumns.LOSS
		)
