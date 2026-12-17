class_name GymRoom
extends TrainingRoom
## The strength gym of the career (operator 16/12/2026: "uma academia para força que
## usará uma dinâmica parecida com a 2K", "gere os equipamentos e o gym no tripo"): the
## Tripo equipment of VenueProps on a rubber floor, a lifting platform, a turf lane, the
## mirror wall, people training, and the place of each exercise.
## Example: var room: GymRoom = GymRoom.new(); add_child(room); GymRoom.station("squat")

const HALF: Vector2 = Vector2(7.0, 5.0)
const DOOR: Vector2 = Vector2(0.0, 4.2)
const START: Vector2 = Vector2(0.0, 3.2)
const FLOOR_COLOR: Color = Color("#1c1f22")
const MAT_COLOR: Color = Color("#22303a")
const MAT_SIZE: Vector3 = Vector3(2.4, 0.04, 1.6)
const TURF_COLOR: Color = Color("#1f4a33")
const PLATFORM_M: float = 2.4
## Where he stands for each exercise (he faces the room, +Z).
const STATIONS: Dictionary = {
	"squat": Vector2(-4.6, -2.6),
	"snatch": Vector2(-1.5, -2.8),
	"high_pull": Vector2(1.5, -2.8),
	"swing": Vector2(4.2, -2.6),
	"push_up": Vector2(-2.6, 0.9),
	"plank": Vector2(2.9, 0.9),
}
## [asset, where from the room's middle, yaw]: the equipment that only stands there.
const FURNITURE: Array = [
	["gym-squat-rack", Vector3(-4.6, 0.0, -4.1), 0.0],
	["gym-barbell", Vector3(-1.5, 0.0, -4.35), 0.0],
	["gym-barbell", Vector3(1.5, 0.0, -4.35), 0.0],
	["dojo-stall-bars", Vector3(-6.82, 0.0, -3.4), PI / 2.0],
	["gym-plate-tree", Vector3(-6.3, 0.0, -1.6), PI / 2.0],
	["gym-pullup-rig", Vector3(-6.0, 0.0, 1.3), PI / 2.0],
	["team-bench", Vector3(-5.9, 0.0, 4.5), PI],
	["gym-lockers", Vector3(-3.3, 0.0, 4.65), PI],
	["trash-bin", Vector3(1.9, 0.0, 4.55), 0.0],
	["gym-plyo-boxes", Vector3(4.0, 0.0, 4.55), PI],
	["drinks-cooler", Vector3(5.7, 0.0, 4.6), PI],
	["dojo-water-fountain", Vector3(6.7, 0.0, 3.3), -PI / 2.0],
	["gym-dumbbell-rack", Vector3(6.65, 0.0, 1.0), -PI / 2.0],
	["gym-plate-tree", Vector3(6.3, 0.0, -1.0), -PI / 2.0],
	["gym-medball-rack", Vector3(6.75, 0.0, -2.7), -PI / 2.0],
	["gym-floor-fan", Vector3(6.2, 0.0, -4.4), -PI / 4.0],
	["dojo-interval-timer", Vector3(0.0, 2.95, -4.94), 0.0],
	["hanging-speaker", Vector3(-6.4, 3.2, -4.5), PI / 4.0],
	["hanging-speaker", Vector3(6.4, 3.2, -4.5), -PI / 4.0],
]
## Kettlebells in a row by the swing place: [x, scale].
const KETTLEBELLS: Array = [[3.3, 0.8], [3.65, 0.9], [4.0, 1.0], [4.4, 1.1], [4.85, 1.25]]
const PEOPLE: Array = [
	["athlete_4", 0.2, 1.0, 1, 0, "MX_PUSH_UP"],
	["athlete_5", -5.0, 2.9, 1, 0, "MX_ARM_STRETCH"],
	["athlete_6", 5.2, 3.3, -1, 0, "UA_TALK"],
	["athlete_3", 4.2, 3.4, 1, 0, "UA_TALK"],
]


func _ready() -> void:
	raise(HALF, FLOOR_COLOR, START)
	# The mirror of the lifting wall: a brighter, smoother panel (no reflection is drawn).
	_box(Vector3(9.0, 2.0, 0.04), Vector3(0, 1.5, -HALF.y + 0.03), Color("#8f9aa1"), 0.15)
	_box(Vector3(9.12, 2.12, 0.03), Vector3(0, 1.5, -HALF.y + 0.02), Color("#101214"), 0.6)
	_platform(STATIONS["snatch"])
	_platform(STATIONS["high_pull"])
	_box(Vector3(11.0, 0.012, 1.5), Vector3(0.6, 0.006, 2.6), TURF_COLOR, 1.0)
	for x: float in [-3.9, -1.9, 0.1, 2.1, 4.1, 6.1]:
		_box(Vector3(0.06, 0.014, 1.5), Vector3(x, 0.007, 2.6), Color("#d8dcd2"), 0.9)
	for id: String in ["push_up", "plank", "swing", "squat"]:
		_box(MAT_SIZE, Vector3(STATIONS[id].x, MAT_SIZE.y * 0.5, STATIONS[id].y), MAT_COLOR, 0.9)
	_box(MAT_SIZE, Vector3(0.2, MAT_SIZE.y * 0.5, 1.0), MAT_COLOR, 0.9)
	furnish(FURNITURE)
	for row: Array in KETTLEBELLS:
		VenueProps.put(self, "gym-kettlebell", Vector3(row[0], 0.0, -4.55), 0.3 * row[0], Vector3.ONE * row[1])
	way.blocked.append(Rect2(3.1, -4.8, 2.0, 0.5))
	VenueExitDoor.build(self, Vector3(DOOR.x, 0.0, HALF.y - 0.2), PI, WALL_COLOR)
	lamps([Vector2(-4, -2.5), Vector2(0, -2.5), Vector2(4, -2.5), Vector2(-4, 2), Vector2(0, 2), Vector2(4, 2)], 1.5, 1)
	people(PEOPLE)


static func station(exercise: String) -> Vector2:
	## Where the athlete does an exercise. Example: station("squat") -> (-4.6, -2.6)
	return STATIONS[exercise]


func _platform(at: Vector2) -> void:
	## A lifting platform: a plywood lane between two rubber ones, in a steel frame.
	_box(Vector3(PLATFORM_M + 0.08, 0.035, PLATFORM_M + 0.08), Vector3(at.x, 0.0175, at.y), Color("#2b2f33"), 0.5)
	_box(Vector3(PLATFORM_M * 0.42, 0.045, PLATFORM_M), Vector3(at.x, 0.0225, at.y), Color("#b9935a"), 0.55)
	for side: float in [-1.0, 1.0]:
		_box(Vector3(PLATFORM_M * 0.29, 0.045, PLATFORM_M), Vector3(at.x + side * PLATFORM_M * 0.355, 0.0225, at.y), Color("#131517"), 0.95)
