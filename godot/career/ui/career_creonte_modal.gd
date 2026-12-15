class_name CareerCreonteModal
extends CareerModal
## CREONTE WARNING (spec "UX e fluxo" §3.3): red modal listing what the tag
## costs before the switch is confirmed (spec v1.5 §5).
## Example: hub.open_modal(CareerCreonteModal.create(hub, "atos_hq", directory))

const PUNISHMENTS: PackedStringArray = [
	"Traditional teams (Gracie Barra, Alliance, Atos, AOJ, New Wave, Six Blades, BTT, Unity) double their entry demands.",
	"Former teammates in your bracket fight one AI level harder.",
	"Regional sponsors cut their offers by 25%.",
	"Losses drain twice the hype.",
	"Clear it: 24 straight months under one flag and 2 Grand Slams fought for it.",
]

var gym_id: String = ""
var directory: CareerGymModal


static func create(owner_hub: CareerHub, target_gym: String, from_directory: CareerGymModal) -> CareerCreonteModal:
	var modal: CareerCreonteModal = CareerCreonteModal.new()
	modal.gym_id = target_gym
	modal.directory = from_directory
	modal.setup(owner_hub, "⚠ CREONTE WARNING", 860.0, CareerStyle.ALERT)
	return modal


func build() -> void:
	body.add_child(CareerFifa.wrap(LocalText.message("Leaving %s for %s now breaks the verbal bond and tags you CREONTE.") % [hub.session.state.gym()["name"], CareerCatalog.gym(gym_id)["name"]], 21, CareerStyle.TEXT, 820.0))
	for line: String in PUNISHMENTS:
		body.add_child(CareerFifa.wrap("•  " + LocalText.message(line), 18, CareerStyle.ALERT.lightened(0.25), 820.0))
	var row: HBoxContainer = CareerStyle.hbox(16)
	var stay: Button = CareerFifa.option("○  STAY LOYAL", CareerStyle.BLUE, 400.0)
	stay.pressed.connect(close)
	row.add_child(stay)
	var leave: Button = CareerFifa.option("✕  LEAVE ANYWAY", CareerStyle.ALERT, 400.0)
	leave.pressed.connect(_leave)
	row.add_child(leave)
	body.add_child(row)
	body.add_child(CareerFifa.pad_prompt(["✕ CONFIRM SWITCH", "○ STAY LOYAL"], 17))


func _leave() -> void:
	var target: CareerGymModal = directory
	close()
	if target != null and is_instance_valid(target):
		target.join(gym_id)
