class_name CareerRecordModal
extends CareerModal
## Official career bouts, newest first. Older saves retain their aggregate record.

const PAGE_SIZE: int = 6
var page: int = 0
var rows: VBoxContainer
var older: Button
var newer: Button


static func create(owner_hub: CareerHub) -> CareerRecordModal:
	var modal: CareerRecordModal = CareerRecordModal.new()
	modal.setup(owner_hub, "CAREER RESULTS", 1240.0)
	return modal


func build() -> void:
	body.add_child(
		CareerFifa.title("W–L–D   " + hub.session.profile.record_text(), 32, Color.WHITE)
	)
	rows = CareerFifa.column(12)
	body.add_child(rows)
	var nav: HBoxContainer = CareerFifa.row(12)
	body.add_child(nav)
	newer = CareerFifa.option("NEWER BOUTS")
	older = CareerFifa.option("OLDER BOUTS")
	nav.add_child(newer)
	nav.add_child(older)
	newer.pressed.connect(show_page.bind(-1))
	older.pressed.connect(show_page.bind(1))
	body.add_child(CareerFifa.pad_prompt(["○ BACK"], 17))
	show_page(0)


func show_page(step: int) -> void:
	var results: Array[Dictionary] = hub.session.state.bout_results
	page = clampi(page + step, 0, maxi(0, (results.size() - 1) / PAGE_SIZE))
	for child: Node in rows.get_children():
		rows.remove_child(child)
		child.queue_free()
	if results.is_empty():
		rows.add_child(
			CareerFifa.body("Your next official bout will appear here.", 22, CareerFifa.MUTED_LIGHT)
		)
	for index: int in range(page * PAGE_SIZE, mini((page + 1) * PAGE_SIZE, results.size())):
		_add_bout(results[index])
	newer.disabled = page == 0
	older.disabled = (page + 1) * PAGE_SIZE >= results.size()
	if is_inside_tree():
		focus_default()


func _add_bout(bout: Dictionary) -> void:
	var outcome: String = "WIN" if bout["won"] else "LOSS"
	var heading: String = (
		"%s   ·   %s   ·   %s" % [outcome, bout["opponent"], str(bout["method"]).to_upper()]
	)
	rows.add_child(CareerFifa.title(heading, 26, Color.WHITE))
	var place: String = LocalText.message("   ·   PLACE #%d") % bout["placement"] if int(bout["placement"]) > 0 else ""
	var details: String = (
		"%s   ·   %s%s   ·   %d SP   ·   %s"
		% [bout["date"], bout["event"], place, bout["sp"], CareerStyle.money(bout["cash"])]
	)
	rows.add_child(CareerFifa.body(details, 19, CareerFifa.MUTED_LIGHT))


func focus_default() -> void:
	if not older.disabled:
		older.grab_focus()
	elif not newer.disabled:
		newer.grab_focus()
