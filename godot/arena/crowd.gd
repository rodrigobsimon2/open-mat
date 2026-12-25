class_name Crowd
extends Node3D
## The original crowd in the operator's bowl seats (UFC BJJ: a small seated
## crowd close to the mat). Assets from tools/export_crowd_assets.py; evidence
## and decoded logic in AGENTS.md:
## - people: DAT/audience/aud_000.pac (12 models x 4 colour variants);
## - each fan draws a motion row from its sys/aud_config group (0x82d600c0) and
##   plays the clip of the current state (14 seated states, 0x82d5f280 ->
##   aud_config columns, random variant as 0x82d60280);
## - sound: CROWD_BED loop (event 0x9de3b203) and sys/voltage reaction events.
## Prototype choices: seat occupancy, the seat height offset, volumes, and the
## arena event -> reaction mapping (CrowdVoltage).
## More spectators sit close to the mat than in the back rows. The bowl
## keeps the quiet broadcast mix requested on 27/11/2026.
## Example: Crowd.create(arena) -> node added under `arena`.

const CONFIG_PATH: String = "res://assets/crowd/crowd.json"
const ASSET_ROOT: String = "res://assets/crowd/"
## Share of seats taken in the front row and in the back row (linear between).
const FRONT_OCCUPANCY: float = 0.83
const BACK_OCCUPANCY: float = 0.48
const SEAT_TOP_ABOVE_CENTER_M: float = 0.045  # seat box 9 cm thick (build_bowl_arena.gd)
const PELVIS_ABOVE_SEAT_M: float = 0.42  # seated clips drop the pelvis 39 cm from the 92 cm bind
const REACTING_SHARE: float = 0.6
## Seats that are always taken (IBJJF officials and coaches); a seat's "face"
## meta (Vector2) turns the fan toward its mat instead of the hall centre.
const FIXED_SEAT_PREFIX: String = "AssentoFixo"
## Barely-there room tone; the crowd reacts only to big moments (operator
## 27/11/2026: "remove so much crowd noise").
const BED_DB: float = -42.0
const REACTION_DB: float = -30.0
const AUDIBLE_REACTIONS: Array[int] = [CrowdVoltage.BIG, CrowdVoltage.FINISH]
## sys/voltage records: type 5 -> 0x3d065f94, 6 -> 0x5973c9ce, 7 -> 0x33088ed8,
## finishes (type 4) -> 0xe55b7cf6.
const REACTION_EVENTS: Dictionary = {
	CrowdVoltage.SMALL: "0x3d065f94",
	CrowdVoltage.MEDIUM: "0x5973c9ce",
	CrowdVoltage.BIG: "0x33088ed8",
	CrowdVoltage.FINISH: "0xe55b7cf6",
}
const REACTION_VOICES: int = 2


class Fan:
	var root: Node3D
	var player: AnimationPlayer
	var row: int
	var state: int = 1
	var one_shot: bool = false


var arena: GrapplingArena
var voltage: CrowdVoltage = CrowdVoltage.new()
var fans: Array[Fan] = []
var reactions_played: int = 0
var _config: Dictionary = {}
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
var _materials: Dictionary = {}
## Gain above the intimate bowl mix, in dB for ambience and event reactions.
const VENUE_GAIN_DB: Dictionary = {
	BoutRules.VENUE_BOWL: Vector2.ZERO,
	BoutRules.VENUE_IBJJF_MAT: Vector2(3, 2),
	BoutRules.VENUE_UFC_OPENS: Vector2(4, 3),
	BoutRules.VENUE_ADCC_MAT: Vector2(6, 4),
	BoutRules.VENUE_ADCC_WORLDS: Vector2(9, 6),
}
var _venue_gain: Vector2 = Vector2.ZERO
var _stadium: bool = false
var _bed: AudioStreamPlayer
var _bed_streams: Array[AudioStream] = []
var _voices: Array[AudioStreamPlayer] = []
var _last_state: String = ""
var _was_finished: bool = false
var _idle: int = 1
var _streams: Dictionary = {}


static func create(owner_arena: GrapplingArena) -> Crowd:
	var crowd: Crowd = Crowd.new()
	crowd.name = "Crowd"
	crowd.arena = owner_arena
	owner_arena.add_child(crowd)
	return crowd


static func seats(root: Node) -> Array[Node3D]:
	var found: Array[Node3D] = []
	for node: Node in root.find_children("Assento*", "MeshInstance3D", true, false):
		found.append(node as Node3D)
	return found


func _ready() -> void:
	var layout: String = BoutRules.named(arena.ruleset).venue
	_venue_gain = VENUE_GAIN_DB[layout]
	_stadium = layout == BoutRules.VENUE_ADCC_WORLDS
	_rng.seed = 2011
	_config = JSON.parse_string(FileAccess.get_file_as_string(CONFIG_PATH)) as Dictionary
	if _config == null:
		push_error("Crowd: unreadable %s; run tools/export_crowd_assets.py" % CONFIG_PATH)
		return
	var libraries: Dictionary = {
		"male": load(ASSET_ROOT + "crowd_male.res"), "female": load(ASSET_ROOT + "crowd_female.res")
	}
	var all_seats: Array[Node3D] = seats(arena)
	var reach: Vector2 = seat_reach(all_seats)
	for seat: Node3D in all_seats:
		if CornerCoaches.is_coach_seat(seat):
			continue  # coaches, not fans (CornerCoaches)
		if _rng.randf() < occupancy_for(seat, reach) * float(GraphicsQuality.knob("crowd")):
			_seat_fan(seat, libraries)
	_setup_audio()
	_preload_streams()
	if arena.state_machine != null:
		_last_state = arena.state_machine.current_state


static func seat_reach(all_seats: Array[Node3D]) -> Vector2:
	## Nearest and farthest seat distance from the centre (x = front, y = back).
	var reach: Vector2 = Vector2(INF, 0.0)
	for seat: Node3D in all_seats:
		var distance: float = BowlGeometry.apothem_distance(
			Vector2(seat.global_position.x, seat.global_position.z)
		)
		reach = Vector2(minf(reach.x, distance), maxf(reach.y, distance))
	return reach


static func occupancy_for(seat: Node3D, reach: Vector2) -> float:
	if seat.name.begins_with(FIXED_SEAT_PREFIX):
		return 1.0  # officials and coaches (IBJJF hall) are always there
	var distance: float = BowlGeometry.apothem_distance(
		Vector2(seat.global_position.x, seat.global_position.z)
	)
	var t: float = inverse_lerp(reach.x, reach.y, distance) if reach.y > reach.x else 0.0
	return lerpf(FRONT_OCCUPANCY, BACK_OCCUPANCY, clampf(t, 0.0, 1.0))


func _seat_fan(seat: Node3D, libraries: Dictionary) -> void:
	var person: String = "aud_%03d" % _rng.randi_range(0, 11)
	var info: Dictionary = (_config["people"] as Dictionary)[person] as Dictionary
	var fan: Fan = Fan.new()
	fan.root = (load(ASSET_ROOT + "models/%s.glb" % person) as PackedScene).instantiate() as Node3D
	add_child(fan.root)
	var seat_top: Vector3 = seat.global_position + Vector3(0.0, SEAT_TOP_ABOVE_CENTER_M, 0.0)
	fan.root.global_position = seat_top - Vector3(0.0, PELVIS_ABOVE_SEAT_M, 0.0)
	var target: Vector2 = seat.get_meta("face", Vector2.ZERO)
	var to_center: Vector2 = target - Vector2(seat_top.x, seat_top.z)
	fan.root.rotation.y = atan2(to_center.x, to_center.y)  # model forward is +Z
	var textures: Array = info["textures"] as Array
	var material: StandardMaterial3D = _material(
		str(textures[_rng.randi_range(0, textures.size() - 1)])
	)
	for mesh: Node in fan.root.find_children("*", "MeshInstance3D", true, false):
		(mesh as MeshInstance3D).material_override = material
	var groups: Array = (_config["groups"] as Dictionary)[person] as Array
	fan.row = int(groups[_rng.randi_range(0, groups.size() - 1)])
	fan.player = AnimationPlayer.new()
	fan.root.add_child(fan.player)
	fan.player.root_node = NodePath("..")
	fan.player.add_animation_library("", libraries[info["skeleton"]] as AnimationLibrary)
	fan.player.animation_finished.connect(_on_fan_finished.bind(fan))
	fans.append(fan)
	_play(fan, _idle, false)
	fan.player.seek(_rng.randf() * fan.player.current_animation_length, true)


func _material(texture: String) -> StandardMaterial3D:
	if not _materials.has(texture):
		var material: StandardMaterial3D = StandardMaterial3D.new()
		material.albedo_texture = load(ASSET_ROOT + "textures/" + texture) as Texture2D
		material.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
		material.roughness = 0.9
		_materials[texture] = material
	return _materials[texture]


func clip_for(row: int, state: int) -> String:
	## A random non-empty variant of one of the state's columns (0x82d60280).
	var columns: Array = (_config["state_columns"] as Array)[state] as Array
	var cells: Array = (_config["rows"] as Dictionary)[str(row)] as Array
	var start: int = _rng.randi_range(0, columns.size() - 1)
	for offset: int in range(columns.size()):
		var names: Array = (cells[int(columns[(start + offset) % columns.size()])] as Array).filter(
			func(name: String) -> bool: return name != ""
		)
		if not names.is_empty():
			return str(names[_rng.randi_range(0, names.size() - 1)])
	return "" if state == 1 else clip_for(row, 1)


func _play(fan: Fan, state: int, one_shot: bool) -> void:
	var clip: String = clip_for(fan.row, state)
	if clip == "" or not fan.player.has_animation(clip):
		return
	fan.state = state
	fan.one_shot = one_shot
	fan.player.play(clip, 0.25)


func _on_fan_finished(_clip: StringName, fan: Fan) -> void:
	_play(fan, _next_state(), false)


func _next_state() -> int:
	if voltage.celebrating():
		return CrowdVoltage.FINISH_STATES[_rng.randi_range(
			0, CrowdVoltage.FINISH_STATES.size() - 1
		)]
	return _idle


func _physics_process(delta: float) -> void:
	voltage.advance(delta)
	if arena != null and arena.state_machine != null:
		_watch_arena()
	_idle = voltage.idle_state()


func _watch_arena() -> void:
	var state: String = arena.state_machine.current_state
	var finished: bool = arena.bout_finished
	if finished and not _was_finished:
		react(CrowdVoltage.FINISH)
	elif not finished and _was_finished:
		voltage.react(CrowdVoltage.RESET)
	elif state != _last_state and not finished:
		react(CrowdVoltage.kind_for_transition(_last_state, state))
	_last_state = state
	_was_finished = finished


func react(kind: int) -> void:
	voltage.react(kind)
	if kind in AUDIBLE_REACTIONS or (_stadium and kind == CrowdVoltage.MEDIUM):
		_play_event(str(REACTION_EVENTS.get(kind, "")))
	if kind == CrowdVoltage.FINISH:
		for fan: Fan in fans:
			_play(fan, _next_state(), false)
		return
	var state: int = CrowdVoltage.reaction_state(kind)
	if state < 0:
		return
	for fan: Fan in fans:
		var share: float = REACTING_SHARE if kind == CrowdVoltage.BIG else REACTING_SHARE * 0.65
		if _rng.randf() < share:
			_play(fan, state, true)


func _setup_audio() -> void:
	var sounds: Dictionary = _config["sounds"] as Dictionary
	for path: String in (sounds[_config["bed_event"]] as Array)[0] as Array:
		_bed_streams.append(load(ASSET_ROOT + path) as AudioStream)
	_bed = AudioStreamPlayer.new()
	_bed.name = "CrowdBed"
	_bed.volume_db = BED_DB + _venue_gain.x
	add_child(_bed)
	_bed.finished.connect(_next_bed)
	for index: int in range(REACTION_VOICES):
		var voice: AudioStreamPlayer = AudioStreamPlayer.new()
		voice.volume_db = REACTION_DB + _venue_gain.y
		add_child(voice)
		_voices.append(voice)
	_next_bed()


func _next_bed() -> void:
	## The bed switch lists two looping beds; Godot alternates them.
	if _bed_streams.is_empty():
		return
	_bed.stream = _bed_streams[_rng.randi_range(0, _bed_streams.size() - 1)]
	_bed.play()


func _stream(path: String) -> AudioStream:
	## Reaction sounds are loaded once (loading from disk mid-fight hitched).
	if not _streams.has(path):
		_streams[path] = load(ASSET_ROOT + path) as AudioStream
	return _streams[path]


func _preload_streams() -> void:
	for layers: Variant in (_config["sounds"] as Dictionary).values():
		for layer: Variant in layers as Array:
			for path: Variant in layer as Array:
				_stream(str(path))


func _play_event(event: String) -> void:
	var layers: Array = (_config["sounds"] as Dictionary).get(event, []) as Array
	var bed: Array = ((_config["sounds"] as Dictionary)[_config["bed_event"]] as Array)[0] as Array
	for layer: Array in layers:
		if layer == bed:
			continue  # the bed is already playing
		var voice: AudioStreamPlayer = _free_voice()
		voice.stream = _stream(str(layer[_rng.randi_range(0, layer.size() - 1)]))
		voice.play()
		reactions_played += 1


func _free_voice() -> AudioStreamPlayer:
	for voice: AudioStreamPlayer in _voices:
		if not voice.playing:
			return voice
	return _voices[reactions_played % _voices.size()]
