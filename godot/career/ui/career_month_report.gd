class_name CareerMonthReport
extends CareerModal
## MONTH-END REPORT (spec "UX e fluxo" §4): income (purses, sponsors,
## instructional royalties, ranking prize), expenses (living cost, gym fee),
## final balance with a debt alert, and the fatigue carried into next month
## (overtraining above 60), and the sponsor duties missed (CareerSponsorship).
## Example: hub.open_modal(CareerMonthReport.create(hub, report))

var report: CareerWeek.MonthReport


static func create(owner_hub: CareerHub, month_report: CareerWeek.MonthReport) -> CareerMonthReport:
	var modal: CareerMonthReport = CareerMonthReport.new()
	modal.report = month_report
	modal.setup(owner_hub, "MONTH-END REPORT", 760.0, CareerStyle.GREEN, "modal-phone.jpg")
	return modal


func build() -> void:
	body.add_child(CareerFifa.text("INCOME", 18, CareerStyle.GREEN, true))
	if report.income.is_empty():
		body.add_child(CareerFifa.text("—", 18, CareerStyle.MUTED))
	for key: String in report.income:
		body.add_child(_line(key, int(report.income[key]), CareerStyle.GREEN))
	body.add_child(CareerFifa.text("EXPENSES", 18, CareerStyle.ALERT, true))
	for key: String in report.expenses:
		body.add_child(_line(key, -int(report.expenses[key]), CareerStyle.ALERT))
	var debt: bool = report.balance < 0
	var balance: HBoxContainer = _line("BALANCE", report.balance, CareerStyle.ALERT if debt else CareerStyle.GREEN)
	(balance.get_child(1) as Label).add_theme_font_size_override("font_size", 38)
	body.add_child(balance)
	if debt:
		body.add_child(CareerFifa.text("⚠ IN DEBT: OPEN ENTRIES AND PHYSIO BLOCKED UNTIL PAID", 18, CareerStyle.ALERT, true))
	var carried: String = LocalText.message("FATIGUE CARRIED: %d") % report.fatigue_carried
	if report.fatigue_carried >= CareerWeek.HIGH_FATIGUE:
		carried += "  (OVERTRAINING)"
	body.add_child(CareerFifa.text(carried, 18, CareerStyle.AMBER if report.fatigue_carried >= CareerWeek.HIGH_FATIGUE else CareerStyle.MUTED, true))
	for note: String in report.notes:
		body.add_child(CareerFifa.wrap("⚠ " + note, 18, CareerStyle.ALERT, 700.0))
	var ok: Button = CareerFifa.option("✕  CONTINUE", CareerStyle.FOCUS, 300.0)
	ok.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	ok.pressed.connect(close)
	body.add_child(ok)
	body.add_child(CareerFifa.pad_prompt(["✕ CONTINUE", "○ CLOSE"], 17))


func _line(caption: String, amount: int, color: Color) -> HBoxContainer:
	var row: HBoxContainer = CareerStyle.hbox(10)
	var left: Label = CareerFifa.text(LocalText.message(caption), 19, CareerStyle.TEXT, true)
	left.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(left)
	row.add_child(CareerFifa.text(CareerStyle.money(amount), 26, color, true))
	return row
