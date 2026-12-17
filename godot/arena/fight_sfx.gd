class_name FightSfx
extends Node
## Original fight SFX driven by the animation timelines, as in the game:
## the YATR dispatcher 0x82c28058 sends kind 0x33 to 0x82cf25b0, which posts
## the Wwise event of a 29-entry table indexed by the event's `a` field
## (AGENTS.md; assets from tools/export_fight_audio.py). Every layer of
## an event plays together; each layer picks one of its variations at random.
## Example: var sfx := FightSfx.new(); arena.add_child(sfx); sfx.track(rig).

const CATALOG_PATH: String = "res://assets/audio/fight_sfx.json"
const AUDIO_ROOT: String = "res://assets/audio/"
const SOUND_EVENT_KIND: int = 0x33
const FRAMES_PER_SECOND: float = 60.0
const VOICES_PER_RIG: int = 8
const ROUND_START_CUE: String = "round_start"
const ROUND_END_CUE: String = "round_end"
## Operator 10/12/2026: "suavize os SFX da luta, está muito alto e agudo". The
## files are exported at full scale, without the Wwise volumes of the original
## (the crowd sits at -42 / -30 dB next to them): the bus brings them down and
## takes off the top end, and the pitch drops a little and varies per hit.
const BUS_DB: float = -13.0
## The academy (operator 17/12/2026: "diminua para som ambiente"): no training sounds of
## the original are identified, so the fight's own play this much lower there.
const TRAINING_DB: float = -8.0
const CUTOFF_HZ: float = 2600.0
const ROUND_CUE_DB: float = -6.0
const PITCH_LOW: float = 0.88
const PITCH_HIGH: float = 0.96

## Voices started so far (tests and debug HUD).
var played_total: int = 0
var venue_layout: String = BoutRules.VENUE_BOWL
var _room_bus: StringName
var last_round_cue: String = ""
var _catalog: Dictionary = {}
var _streams: Dictionary = {}
var _requested: Dictionary = {}
var _listeners: Array[SfxListener] = []
var _round_voice: AudioStreamPlayer
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


class SfxListener:
	var rig: FighterRig
	var clip: String = ""
	var frame: float = -1.0
	var voices: Array[AudioStreamPlayer3D] = []
	var next_voice: int = 0


func _ready() -> void:
	_catalog = JSON.parse_string(FileAccess.get_file_as_string(CATALOG_PATH)) as Dictionary
	if _catalog == null:
		push_error("FightSfx: unreadable %s; run tools/export_fight_audio.py" % CATALOG_PATH)
		_catalog = {}
	_build_room_bus()
	_round_voice = AudioStreamPlayer.new()
	_round_voice.bus = _room_bus
	_round_voice.volume_db = ROUND_CUE_DB
	add_child(_round_voice)
	_request_all()


func _build_room_bus() -> void:
	## The fight's own bus: volume, then the softening filter, then the hall.
	_room_bus = StringName("ArenaRoom%d" % get_instance_id())
	AudioServer.add_bus()
	var index: int = AudioServer.bus_count - 1
	AudioServer.set_bus_name(index, _room_bus)
	AudioServer.set_bus_volume_db(index, BUS_DB + (TRAINING_DB if venue_layout == BoutRules.VENUE_ACADEMY else 0.0))
	var soft: AudioEffectLowPassFilter = AudioEffectLowPassFilter.new()
	soft.cutoff_hz = CUTOFF_HZ
	soft.resonance = 0.4
	soft.db = AudioEffectFilter.FILTER_12DB
	AudioServer.add_bus_effect(index, soft)
	AudioServer.add_bus_effect(index, _room_reverb())


func _room_reverb() -> AudioEffectReverb:
	var reflections: AudioEffectReverb = AudioEffectReverb.new()
	reflections.room_size = {
		BoutRules.VENUE_BOWL: 0.35, BoutRules.VENUE_IBJJF_MAT: 0.65,
		BoutRules.VENUE_UFC_OPENS: 0.52, BoutRules.VENUE_ADCC_MAT: 0.58,
		BoutRules.VENUE_ADCC_WORLDS: 0.88,
	}.get(venue_layout, 0.3)  # the academy: a small padded room
	reflections.wet = 0.08 + reflections.room_size * 0.12
	reflections.dry = 1.0
	reflections.damping = 0.8
	return reflections


func soften(voice: AudioStreamPlayer) -> void:
	## Send another fight sound (the submission cue) through the same bus.
	if voice != null:
		voice.bus = _room_bus


static func layer_gain_db(layers: int) -> float:
	## Equal-power share of an event's layers: nine at once are as loud as one.
	## Example: layer_gain_db(4) -> -6.02
	return -10.0 * log(float(maxi(1, layers))) / log(10.0)


func _exit_tree() -> void:
	var index: int = AudioServer.get_bus_index(_room_bus)
	if index > 0:
		AudioServer.remove_bus(index)


static func catalog_files(node: Variant) -> PackedStringArray:
	## Every sound file named anywhere in the catalog, without repeats.
	## Example: catalog_files({"a": [["sfx/1.wav", "sfx/2.wav"]], "b": "sfx/1.wav"}) -> 2 files
	var files: PackedStringArray = PackedStringArray()
	if node is String and String(node).get_extension().to_lower() == "wav":
		files.append(node)
	elif node is Dictionary or node is Array:
		for child: Variant in node.values() if node is Dictionary else node:
			for file: String in catalog_files(child):
				if file not in files:
					files.append(file)
	return files


func _request_all() -> void:
	## Load the 75 sounds in the background from the start. Loaded on first use,
	## each new sound froze a frame mid-transition for 30 to 57 ms (measured on
	## the operator's Windows build, 29/11/2026; the second pass was clean).
	for file: String in catalog_files(_catalog):
		if ResourceLoader.exists(AUDIO_ROOT + file):
			ResourceLoader.load_threaded_request(AUDIO_ROOT + file)
			_requested[file] = true


func play_round_cue(cue: String) -> int:
	## Play a round bell/horn cue ("round_start" or "round_end") from 0xdbc20dfe.
	var record: Dictionary = (
		(_catalog.get("round_sound", {}) as Dictionary).get(cue, {}) as Dictionary
	)
	var started: int = 0
	for layer: Array in record.get("layers", []):
		if layer.is_empty():
			continue
		var stream: AudioStream = _stream(String(layer[_rng.randi_range(0, layer.size() - 1)]))
		if stream != null:
			_round_voice.stream = stream
			_round_voice.play()
			last_round_cue = cue
			played_total += 1
			started += 1
	return started


func track(rig: FighterRig) -> void:
	## Listen to one rig's clip timeline; its sounds play at the pelvis.
	var listener: SfxListener = SfxListener.new()
	listener.rig = rig
	for _i: int in range(VOICES_PER_RIG):
		var voice: AudioStreamPlayer3D = AudioStreamPlayer3D.new()
		voice.bus = _room_bus
		add_child(voice)
		listener.voices.append(voice)
	_listeners.append(listener)


func _physics_process(_delta: float) -> void:
	for listener: SfxListener in _listeners:
		for index: int in _advance(listener):
			play_index(index, listener)


func play_index(index: int, listener: SfxListener) -> int:
	## Start every layer of table entry `index`; returns how many voices started.
	var record: Dictionary = (
		(_catalog.get("yatr_sound", {}) as Dictionary).get(str(index), {}) as Dictionary
	)
	var started: int = 0
	var layers: Array = record.get("layers", [])
	var gain_db: float = layer_gain_db(layers.size())
	for layer: Array in layers:
		if layer.is_empty():
			continue
		var stream: AudioStream = _stream(String(layer[_rng.randi_range(0, layer.size() - 1)]))
		if stream != null:
			_start_voice(listener, stream, gain_db)
			started += 1
	return started


func _advance(listener: SfxListener) -> PackedInt32Array:
	var rig: FighterRig = listener.rig
	var clip: String = rig.current_clip()
	var frame: float = rig.current_position() * FRAMES_PER_SECOND
	if clip != listener.clip:
		listener.clip = clip
		listener.frame = -1.0
	var start: float = listener.frame
	listener.frame = frame
	if rig.anim_player == null or rig.anim_player.get_playing_speed() < 0.0:
		return PackedInt32Array()  # reversed releases replay no sounds
	if frame < start:  # wrapped inside the native YATR loop window
		start = rig.animation_cycle.start_seconds * FRAMES_PER_SECOND - 0.001
	return due_indices(AnimationCycle.events_for(clip), start, frame)


static func due_indices(events: Array, from_frame: float, to_frame: float) -> PackedInt32Array:
	## Table indices of kind-0x33 events with from_frame < frame <= to_frame.
	## Example: due_indices([{kind=51, frame=10, a=7}], 9.0, 10.0) -> [7].
	var due: PackedInt32Array = PackedInt32Array()
	for event: Dictionary in events:
		var frame: float = float(event["frame"])
		if int(event["kind"]) == SOUND_EVENT_KIND and frame > from_frame and frame <= to_frame:
			due.append(int(event["a"]))
	return due


func _start_voice(listener: SfxListener, stream: AudioStream, gain_db: float) -> void:
	var voice: AudioStreamPlayer3D = listener.voices[listener.next_voice]
	listener.next_voice = (listener.next_voice + 1) % listener.voices.size()
	voice.stream = stream
	voice.volume_db = gain_db
	voice.pitch_scale = _rng.randf_range(PITCH_LOW, PITCH_HIGH)
	voice.global_position = listener.rig.get_pelvis_world_position()
	voice.play()
	played_total += 1


func _stream(file: String) -> AudioStream:
	if not _streams.has(file):
		_streams[file] = (
			(ResourceLoader.load_threaded_get(AUDIO_ROOT + file) as AudioStream)
			if _requested.has(file)
			else (load(AUDIO_ROOT + file) as AudioStream)
		)
		if _streams[file] == null:
			push_error(
				(
					"FightSfx: missing %s%s; expected a WAV from tools/export_fight_audio.py"
					% [AUDIO_ROOT, file]
				)
			)
	return _streams[file] as AudioStream
