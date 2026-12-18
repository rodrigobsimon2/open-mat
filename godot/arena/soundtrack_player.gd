class_name SoundtrackPlayer
extends Node
## 2K Beats-style licensed soundtrack for the menus (operator playlist, 28/11/2026).
## Metadata comes from assets/music/trilha_sonora_open_mat-v2.csv (category, track,
## artist, year, style, context); audio files are supplied by the operator in
## assets/music/tracks/ (.mp3 / .ogg / .wav; .gdignore so Godot does not import them,
## addons/raw_files packs them into the builds) and are matched to CSV rows by normalized title + artist.
## Plays on the presentation, main menu and loading screen, shows a broadcast
## "NOW PLAYING" card on every track change and skips with R3. Fades out when the
## bout starts. The node lives under the tree root so it survives the scene swap.
## Example: SoundtrackPlayer.ensure(get_tree()).play_context(SoundtrackPlayer.CONTEXT_MENU)

const NODE_NAME: String = "SoundtrackPlayer"
const CSV_PATH: String = "res://assets/music/trilha_sonora_open_mat-v2.csv"
const TRACKS_DIR: String = "res://assets/music/tracks/"
const AUDIO_EXTENSIONS: PackedStringArray = ["mp3", "ogg", "wav"]
const SKIP_ACTION: StringName = &"soundtrack_skip"
const CONTEXT_MENU: String = "menu"
const CONTEXT_LOADING: String = "loading"
## CSV category prefixes preferred per context; the rest of the playlist follows.
const CONTEXT_CATEGORIES: Dictionary = {
	CONTEXT_MENU: ["Resenha", "Clássicos"],
	CONTEXT_LOADING: ["Pressão"],
}
const VOLUME_DB: float = -8.0
const SILENT_DB: float = -60.0
const FADE_SECONDS: float = 1.2
## The training rooms (operator 18/12/2026: "diminua o som da música na academia deixe
## mais escondida, tipo como se estivesse sendo abafada"): far lower and with the highs
## cut, as from the next room. The numbers are my calibration.
const MUFFLED_DB: float = -26.0
const MUFFLED_HZ: float = 900.0
const MUFFLED_BUS: StringName = &"MusicMuffled"
const CARD_HOLD_SECONDS: float = 5.5
const CARD_SLIDE_SECONDS: float = 0.45
const CARD_WIDTH: float = 560.0
const CARD_HEIGHT: float = 92.0
const CARD_MARGIN: float = 48.0
const COMPACT_HEIGHT: float = 40.0
## Bottom-right, level with the main menu footer; slides up into place.
const CARD_TOP: float = 1080.0 - 40.0 - CARD_HEIGHT
const CARD_SLIDE_PX: float = 36.0

var catalog: Array[Dictionary] = []  ## CSV rows: category/title/artist/year/style/context/path
var queue: Array[Dictionary] = []
var current: Dictionary = {}
var context: String = ""
var player: AudioStreamPlayer
var card_layer: CanvasLayer
var card: Control
var card_title: Label
var card_detail: RichTextLabel
var _card_time: float = -1.0
## Where the card rests (top-left) and whether it is the one-line version the
## career screens dock in their header (dock_card / undock_card).
var card_origin: Vector2 = Vector2(1920.0 - CARD_MARGIN - CARD_WIDTH, CARD_TOP)
var card_compact: bool = false
var muffled: bool = false
var _fade_target_db: float = VOLUME_DB
var _stop_after_fade: bool = false
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()
static var _instance: SoundtrackPlayer


static func ensure(tree: SceneTree) -> SoundtrackPlayer:
	var existing: SoundtrackPlayer = find(tree)
	if existing != null:
		return existing
	var node: SoundtrackPlayer = SoundtrackPlayer.new()
	node.name = NODE_NAME
	tree.root.add_child.call_deferred(node)
	node._setup()
	_instance = node
	return node


static func find(tree: SceneTree) -> SoundtrackPlayer:
	## The instance may still be waiting for its deferred add_child.
	if is_instance_valid(_instance) and not _instance.is_queued_for_deletion():
		return _instance
	if tree == null or tree.root == null:
		return null
	return tree.root.get_node_or_null(NODE_NAME) as SoundtrackPlayer


static func ensure_skip_button() -> void:
	if not InputMap.has_action(SKIP_ACTION):
		InputMap.add_action(SKIP_ACTION)
	for event: InputEvent in InputMap.action_get_events(SKIP_ACTION):
		if event is InputEventJoypadButton and event.button_index == JOY_BUTTON_RIGHT_STICK:
			return
	var pad: InputEventJoypadButton = InputEventJoypadButton.new()
	pad.button_index = JOY_BUTTON_RIGHT_STICK
	pad.device = -1
	InputMap.action_add_event(SKIP_ACTION, pad)


func _setup() -> void:
	if player != null:
		return
	process_mode = Node.PROCESS_MODE_ALWAYS
	_rng.randomize()
	ensure_skip_button()
	player = AudioStreamPlayer.new()
	player.name = "Music"
	player.volume_db = VOLUME_DB
	player.finished.connect(next_track)
	add_child(player)
	_build_card()
	catalog = load_catalog(CSV_PATH)
	attach_files(catalog, list_audio_files(TRACKS_DIR))


func _ready() -> void:
	_setup()
	if not context.is_empty() and not player.playing:
		next_track()  # play_context ran before the deferred add_child landed


static func load_catalog(csv_path: String) -> Array[Dictionary]:
	var rows: Array[Dictionary] = []
	var file: FileAccess = FileAccess.open(csv_path, FileAccess.READ)
	if file == null:
		return rows
	var header: PackedStringArray = file.get_csv_line()
	if header.size() > 0:
		header[0] = header[0].trim_prefix("﻿")
	while not file.eof_reached():
		var fields: PackedStringArray = file.get_csv_line()
		if fields.size() < 3 or fields[1].strip_edges().is_empty():
			continue
		rows.append(
			{
				"category": fields[0],
				"title": fields[1],
				"artist": fields[2],
				"year": fields[3] if fields.size() > 3 else "",
				"style": fields[4] if fields.size() > 4 else "",
				"context": fields[5] if fields.size() > 5 else "",
				"path": "",
			}
		)
	return rows


static func list_audio_files(dir_path: String) -> PackedStringArray:
	var found: PackedStringArray = []
	var dir: DirAccess = DirAccess.open(dir_path)
	if dir == null:
		return found
	for file_name: String in dir.get_files():
		if file_name.get_extension().to_lower() in AUDIO_EXTENSIONS:
			found.append(dir_path.path_join(file_name))
	found.sort()
	return found


static func normalize(text: String) -> String:
	## Lowercase ASCII letters/digits only, so "Quanto Vale o Show?" matches
	## spotDL's "Racionais MC's - Quanto Vale o Show.mp3".
	var folded: String = text.to_lower()
	var accents: Dictionary = {
		"á": "a", "à": "a", "â": "a", "ã": "a", "é": "e", "ê": "e", "í": "i",
		"ó": "o", "ô": "o", "õ": "o", "ú": "u", "ü": "u", "ç": "c",
	}
	for accented: String in accents:
		folded = folded.replace(accented, accents[accented])
	var result: String = ""
	for character: String in folded:
		if (character >= "a" and character <= "z") or (character >= "0" and character <= "9"):
			result += character
	return result


static func attach_files(rows: Array[Dictionary], files: PackedStringArray) -> void:
	## Each file joins the CSV row whose title (and preferably artist) it names;
	## files with no row become extra tracks titled from "Artist - Title".
	## The title part after "Artist - " is compared first, so a short title such
	## as "Ye" does not grab "Kanye West - Touch The Sky", and parenthetical
	## subtitles on either side ("(Umbabarauma)", "(feat. ...)") are optional.
	var unused: Array[String] = []
	for path: String in files:
		unused.append(path)
	for row: Dictionary in rows:
		var best: String = ""
		var best_score: int = 0
		for path: String in unused:
			var score: int = match_score(row, path.get_file().get_basename())
			if score > best_score:
				best = path
				best_score = score
		if not best.is_empty():
			row["path"] = best
			unused.erase(best)
	for path: String in unused:
		var stem: String = path.get_file().get_basename()
		var parts: PackedStringArray = stem.split(" - ", true, 1)
		rows.append(
			{
				"category": "",
				"title": parts[1] if parts.size() > 1 else stem,
				"artist": parts[0] if parts.size() > 1 else "",
				"year": "",
				"style": "",
				"context": "",
				"path": path,
			}
		)


static func match_score(row: Dictionary, file_stem: String) -> int:
	## 0 = no match; title match scores 2 (exact) or 1 (prefix), +1 for the artist.
	var parts: PackedStringArray = file_stem.split(" - ", true, 1)
	var file_title: String = parts[1] if parts.size() > 1 else file_stem
	var file_artist: String = normalize(parts[0]) if parts.size() > 1 else normalize(file_stem)
	var title_keys: PackedStringArray = [
		normalize(row["title"]), normalize(String(row["title"]).split("(")[0])
	]
	var file_keys: PackedStringArray = [normalize(file_title), normalize(file_title.split("(")[0])]
	var score: int = 0
	for title_key: String in title_keys:
		if title_key.is_empty():
			continue
		for file_key: String in file_keys:
			if file_key == title_key:
				score = maxi(score, 2)
			elif file_key.begins_with(title_key) or title_key.begins_with(file_key):
				score = maxi(score, 1 if not file_key.is_empty() else 0)
	if score == 0:
		return 0
	var artist_key: String = normalize(String(row["artist"]).split("(")[0])
	if not artist_key.is_empty() and file_artist.contains(artist_key):
		score += 1
	return score


func playable() -> Array[Dictionary]:
	var result: Array[Dictionary] = []
	for row: Dictionary in catalog:
		if not String(row["path"]).is_empty():
			result.append(row)
	return result


func build_queue(for_context: String) -> Array[Dictionary]:
	## Shuffled playlist with the context's preferred categories first.
	var preferred: Array[Dictionary] = []
	var others: Array[Dictionary] = []
	var prefixes: Array = CONTEXT_CATEGORIES.get(for_context, [])
	for row: Dictionary in playable():
		var is_preferred: bool = false
		for prefix: String in prefixes:
			if String(row["category"]).begins_with(prefix):
				is_preferred = true
		(preferred if is_preferred else others).append(row)
	_shuffle(preferred)
	_shuffle(others)
	return preferred + others


func _shuffle(rows: Array[Dictionary]) -> void:
	for index: int in range(rows.size() - 1, 0, -1):
		var swap: int = _rng.randi_range(0, index)
		var held: Dictionary = rows[index]
		rows[index] = rows[swap]
		rows[swap] = held


func play_context(next_context: String) -> void:
	## Keeps the current song when it already plays; menus and loading share one mix.
	_stop_after_fade = false
	_fade_target_db = MUFFLED_DB if muffled else VOLUME_DB
	if context == next_context and player.playing:
		return
	context = next_context
	queue = build_queue(next_context)
	if player.playing or not is_inside_tree():
		return
	next_track()


func set_muffled(on: bool) -> void:
	## A training room: the music goes on low behind a wall, with no card, and R3 is the
	## fight's (operator 18/12/2026: "R3 no sparring está passando a música").
	## Example: SoundtrackPlayer.ensure(get_tree()).set_muffled(true)
	muffled = on
	player.bus = _muffled_bus() if on else &"Master"
	if not _stop_after_fade:
		_fade_target_db = MUFFLED_DB if on else VOLUME_DB
	if on:
		_card_time = -1.0


static func _muffled_bus() -> StringName:
	if AudioServer.get_bus_index(MUFFLED_BUS) >= 0:
		return MUFFLED_BUS
	AudioServer.add_bus()
	var index: int = AudioServer.bus_count - 1
	AudioServer.set_bus_name(index, MUFFLED_BUS)
	var wall: AudioEffectLowPassFilter = AudioEffectLowPassFilter.new()
	wall.cutoff_hz = MUFFLED_HZ
	AudioServer.add_bus_effect(index, wall)
	return MUFFLED_BUS


func next_track() -> void:
	if context.is_empty():
		return
	if queue.is_empty():
		queue = build_queue(context)
	if queue.is_empty():
		current = {}
		return
	var row: Dictionary = queue.pop_front()
	var stream: AudioStream = load_stream(row["path"])
	if stream == null:
		push_warning("Soundtrack: could not load %s" % row["path"])
		next_track.call_deferred()
		return
	current = row
	player.stream = stream
	player.play()
	show_now_playing(row)


static func load_stream(path: String) -> AudioStream:
	## `path` as it is: in an exported build the songs are inside the pack
	## (addons/raw_files) and have no path on the disk.
	match path.get_extension().to_lower():
		"mp3":
			return AudioStreamMP3.load_from_file(path)
		"ogg":
			return AudioStreamOggVorbis.load_from_file(path)
		"wav":
			return AudioStreamWAV.load_from_file(path)
	return null


func fade_out() -> void:
	## Bout start: the arena's crowd and SFX take over.
	_fade_target_db = SILENT_DB
	_stop_after_fade = true
	context = ""


func _process(delta: float) -> void:
	if player != null and player.playing:
		var step: float = (VOLUME_DB - SILENT_DB) * delta / FADE_SECONDS
		player.volume_db = move_toward(player.volume_db, _fade_target_db, step)
		if _stop_after_fade and player.volume_db <= SILENT_DB + 0.01:
			player.stop()
	_animate_card(delta)


func _unhandled_input(event: InputEvent) -> void:
	if context.is_empty() or muffled or not event.is_action_pressed(SKIP_ACTION):
		return
	next_track()
	get_viewport().set_input_as_handled()


func show_now_playing(row: Dictionary) -> void:
	card_title.text = title_text(row, card_compact)
	PadGlyphs.set_text(card_detail, detail_text(row))
	_card_time = -1.0 if muffled else 0.0


static func detail_text(row: Dictionary) -> String:
	## "Brazilian rap, 2000      R3 Próxima faixa" (no dot-joined meta).
	var details: PackedStringArray = []
	for key: String in ["style", "year"]:
		if not String(row[key]).is_empty():
			details.append(String(row[key]))
	var skip: String = UiKit.prompt_text([["R3", "Next track"]])
	return skip if details.is_empty() else "%s      %s" % [", ".join(details), skip]


static func title_text(row: Dictionary, compact: bool) -> String:
	## "♪  Title — Artist" in the track's own case (Hallmark redesign 07/12/2026).
	return "♪  %s — %s" % [String(row["title"]), String(row["artist"])]


func dock_card(origin: Vector2, width: float) -> void:
	## One-line card (title only) at `origin`: the career hub has panels and a
	## prompt bar where the full card slides in (it covered the footer prompts).
	card_compact = true
	card_origin = origin
	_layout_card(width)


func set_covered(covered: bool) -> void:
	## A career modal is open: the docked card would sit over its title, so the
	## whole card layer steps aside until the last modal closes.
	if card_layer != null:
		card_layer.visible = not covered


func undock_card() -> void:
	## Back to the full card in the bottom-right corner.
	card_compact = false
	card_origin = Vector2(1920.0 - CARD_MARGIN - CARD_WIDTH, CARD_TOP)
	_layout_card(CARD_WIDTH)


func _layout_card(width: float) -> void:
	if card == null:
		return
	var body: Panel = card.get_node("Body") as Panel
	card_detail.visible = not card_compact
	body.size = Vector2(width, COMPACT_HEIGHT if card_compact else CARD_HEIGHT)
	card_title.size = Vector2(width - 40.0, body.size.y if card_compact else 36.0)
	card_title.position.y = 0.0 if card_compact else 12.0
	card_title.add_theme_font_size_override("font_size", UiTokens.CAPTION if card_compact else UiTokens.BODY)
	card.position = card_origin
	if not current.is_empty():
		card_title.text = title_text(current, card_compact)


func _animate_card(delta: float) -> void:
	if card == null:
		return
	if _card_time < 0.0:
		card.visible = false
		return
	_card_time += delta
	var total: float = CARD_HOLD_SECONDS + CARD_SLIDE_SECONDS * 2.0
	var t_in: float = clampf(_card_time / CARD_SLIDE_SECONDS, 0.0, 1.0)
	var t_out: float = clampf((total - _card_time) / CARD_SLIDE_SECONDS, 0.0, 1.0)
	var shown: float = smoothstep(0.0, 1.0, minf(t_in, t_out))
	card.visible = true
	card.modulate.a = 1.0 if UiTokens.reduce_motion() else shown
	card.position = card_origin
	if _card_time >= total:
		_card_time = -1.0


func _build_card() -> void:
	card_layer = CanvasLayer.new()
	card_layer.name = "NowPlayingLayer"
	card_layer.layer = 20
	add_child(card_layer)
	card = Control.new()
	card.name = "NowPlayingCard"
	card.mouse_filter = Control.MOUSE_FILTER_IGNORE
	card.size = Vector2(CARD_WIDTH, CARD_HEIGHT)
	card.position = Vector2(1920.0 - CARD_MARGIN - CARD_WIDTH, CARD_TOP)
	card.visible = false
	card_layer.add_child(card)
	var body: Panel = Panel.new()
	body.name = "Body"
	body.size = Vector2(CARD_WIDTH, CARD_HEIGHT)
	body.mouse_filter = Control.MOUSE_FILTER_IGNORE
	body.add_theme_stylebox_override("panel", UiTokens.box(UiTokens.PAPER_2, UiTokens.RULE, UiTokens.RULE_WIDTH))
	card.add_child(body)
	card_title = UiTokens.text("", UiTokens.BODY, UiTokens.INK, 600)
	card_title.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	card_title.clip_text = true
	card_title.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	card_title.position = Vector2(20.0, 12.0)
	card_title.size = Vector2(CARD_WIDTH - 40.0, 36.0)
	body.add_child(card_title)
	card_detail = PadGlyphs.rich("", UiTokens.CAPTION, UiTokens.INK_2, UiTokens.body_font(500))
	card_detail.fit_content = false
	card_detail.position = Vector2(20.0, 52.0)
	card_detail.size = Vector2(CARD_WIDTH - 40.0, 30.0)
	body.add_child(card_detail)
