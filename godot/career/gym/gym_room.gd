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
const PLATFORM_TOP_M: float = 0.045
## He lifts facing the mirror wall (-Z), so nobody coming from the room walks through
## the weight lying ahead of him.
const FACING_YAW: float = PI
## What he lifts at each place, lying where the exercise's own clip picks it up
## (operator 17/12/2026: "não deixe as barras lá do outro lado para aparecer magicamente
## na frente do player já deixe elas posicionadas"): [what, where from his place, x to
## his left and y ahead of him]. Measured on the palms (tools/measure_gym_grip.gd).
const RESTS: Dictionary = {
	"squat": ["barbell", Vector2(0.0, 0.18)],
	"snatch": ["barbell", Vector2(0.0, 0.18)],
	"high_pull": ["kettlebell", Vector2(0.0, 0.46)],
	"swing": ["kettlebell", Vector2(0.05, 0.19)],
}
const WEIGHT_ASSETS: Dictionary = {"barbell": "gym-barbell", "kettlebell": "gym-kettlebell"}
## Where he stands for each exercise.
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
	["dojo-stall-bars", Vector3(-6.82, 0.0, -3.4), PI / 2.0],
	["gym-plate-tree", Vector3(-6.3, 0.0, -1.6), PI / 2.0],
	["gym-pullup-rig", Vector3(-6.0, 0.0, 1.3), PI / 2.0],
	["team-bench", Vector3(-5.9, 0.0, 4.5), PI],
	["gym-lockers", Vector3(-3.3, 0.0, 4.65), PI],
	["trash-bin", Vector3(2.82, 0.0, 4.6), 0.0],  # clear of the door's 5 m wall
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
## Row of PEOPLE -> what he goes through, [clip, seconds] (0 = once): nobody does one thing
## for ever (operator 18/12/2026). Calibration.
const ROUTINES: Dictionary = {
	0: [
		["MX_PUSH_UP", 14.0], ["MX_PUSH_UP_END", 0.0], ["MX_IDLE", 5.0], ["MX_ARM_STRETCH", 0.0],
		["MX_NECK_STRETCH", 0.0], ["MX_PLANK_START", 0.0], ["MX_PLANK", 15.0], ["MX_PLANK_END", 0.0],
		["MX_IDLE", 6.0], ["MX_PUSH_UP_START", 0.0],
	],
	1: [
		["MX_ARM_STRETCH", 0.0], ["MX_NECK_STRETCH", 0.0], ["MX_IDLE", 5.0], ["MX_SITUP_START", 0.0],
		["MX_SITUP", 16.0], ["MX_SITUP_END", 0.0], ["MX_IDLE", 4.0],
	],
}


## exercise -> the holder of its weight, and where it lies.
var weights: Dictionary = {}
var rests: Dictionary = {}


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
	for id: String in ["push_up", "plank"]:
		_box(MAT_SIZE, Vector3(STATIONS[id].x, MAT_SIZE.y * 0.5, STATIONS[id].y), MAT_COLOR, 0.9)
		_raise_floor(STATIONS[id], Vector2(MAT_SIZE.x, MAT_SIZE.z), MAT_SIZE.y)
	_box(MAT_SIZE, Vector3(0.2, MAT_SIZE.y * 0.5, 1.0), MAT_COLOR, 0.9)
	furnish(FURNITURE)
	for row: Array in KETTLEBELLS:
		VenueProps.put(self, "gym-kettlebell", Vector3(row[0], 0.0, -4.55), 0.3 * row[0], Vector3.ONE * row[1])
	way.blocked.append(Rect2(3.1, -4.8, 2.0, 0.5))
	VenueExitDoor.build(self, Vector3(DOOR.x, 0.0, HALF.y - 0.2), PI, WALL_COLOR)
	_lay_weights()
	lamps([Vector2(-4, -2.5), Vector2(0, -2.5), Vector2(4, -2.5), Vector2(-4, 2), Vector2(0, 2), Vector2(4, 2)], 1.5, 1)
	people(PEOPLE)
	for who: int in ROUTINES:
		StaffRoutine.give(self, staff.rigs[who], ROUTINES[who])


func _lay_weights() -> void:
	## Each weight in a holder GymSession moves: the bar's origin is its middle, the
	## bell's the top of its handle (GymGrip.pose_of).
	for id: String in RESTS:
		var what: String = RESTS[id][0]
		var bell: bool = what == "kettlebell"
		var size: Vector3 = VenueProps.size(WEIGHT_ASSETS[what])
		var holder: Node3D = Node3D.new()
		holder.name = what
		add_child(holder, true)
		VenueProps.put(holder, WEIGHT_ASSETS[what], Vector3(0.0, -size.y * (1.0 if bell else 0.5), 0.0))
		var facing: Basis = Basis(Vector3.UP, FACING_YAW)
		var ahead: Vector2 = RESTS[id][1]
		var at: Vector3 = Vector3(STATIONS[id].x, 0.0, STATIONS[id].y) + facing * Vector3(ahead.x, 0.0, ahead.y)
		# Its base on the floor it lies on, the platform included (operator 18/12/2026:
		# "kettlebells afundando no chão": the base was 2 cm under the floor and 6.5 cm
		# inside the platform).
		at.y = way.floor_y(Vector2(at.x, at.z)) + (size.y if bell else size.y * 0.5)
		holder.transform = Transform3D(facing, at)
		weights[id] = holder
		rests[id] = holder.transform
		if not bell:
			way.blocked.append(Rect2(Vector2(at.x - size.x * 0.5, at.z - 0.08), Vector2(size.x, 0.16)))


static func station(exercise: String) -> Vector2:
	## Where the athlete does an exercise. Example: station("squat") -> (-4.6, -2.6)
	return STATIONS[exercise]


func _raise_floor(middle: Vector2, size: Vector2, height: float) -> void:
	## He and what lies there stand on top of it, not inside it.
	way.add_level(middle - size * 0.5, middle + size * 0.5, height)


func _platform(at: Vector2) -> void:
	## A lifting platform: a plywood lane between two rubber ones, in a steel frame.
	_raise_floor(at, Vector2(PLATFORM_M, PLATFORM_M), PLATFORM_TOP_M)
	_box(Vector3(PLATFORM_M + 0.08, 0.035, PLATFORM_M + 0.08), Vector3(at.x, 0.0175, at.y), Color("#2b2f33"), 0.5)
	_box(Vector3(PLATFORM_M * 0.42, PLATFORM_TOP_M, PLATFORM_M), Vector3(at.x, PLATFORM_TOP_M * 0.5, at.y), Color("#b9935a"), 0.55)
	for side: float in [-1.0, 1.0]:
		_box(Vector3(PLATFORM_M * 0.29, PLATFORM_TOP_M, PLATFORM_M), Vector3(at.x + side * PLATFORM_M * 0.355, PLATFORM_TOP_M * 0.5, at.y), Color("#131517"), 0.95)
