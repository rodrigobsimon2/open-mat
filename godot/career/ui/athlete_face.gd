class_name AthleteFace
extends ColorRect
## The face of a roster athlete beside his messages (operator 26/12/2026: "ao invés das
## iniciais coloque uma miniatura do rosto do atleta que está falando com a gente"). His
## bout body (RivalBody) is rendered once in a small viewport and kept as a picture, so a
## list of conversations does not hold one live fighter per row.
## Example: AthleteFace.create(CareerRoster.all(state)[0], Vector2(72, 72))

const SHOT_PX: int = 192
## Frames the engine needs to pose and draw the fighter before the picture is taken.
const SETTLE_FRAMES: int = 3

static var _shots: Dictionary = {}  # roster id -> Texture2D

var picture: TextureRect


static func athlete_named(name: String, state: CareerState = null) -> Dictionary:
	## The roster row of who signs a message ({} = not an athlete: a seminar host).
	for row: Dictionary in CareerRoster.all(state):
		if str(row["name"]) == name:
			return row
	return {}


static func create(athlete: Dictionary, size: Vector2) -> AthleteFace:
	var face: AthleteFace = AthleteFace.new()
	face.color = CareerStyle.DIM
	face.custom_minimum_size = size
	face.size = size
	face.clip_contents = true
	face.mouse_filter = Control.MOUSE_FILTER_IGNORE
	face.picture = TextureRect.new()
	face.picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	face.picture.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	face.picture.set_anchors_preset(Control.PRESET_FULL_RECT)
	face.picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	face.add_child(face.picture)
	var id: String = str(athlete.get("id", athlete["name"]))
	if _shots.has(id):
		face.picture.texture = _shots[id]
	else:
		face._shoot.call_deferred(id, athlete)
	return face


func _shoot(id: String, athlete: Dictionary) -> void:
	var body: Dictionary = RivalBody.of(str(athlete["name"]), float(athlete.get("weight_kg", 80.0)), CareerRoster.look_for(str(athlete.get("id", ""))))
	var preview: CafPreview = CafPreview.still(self, body, Vector2(SHOT_PX, SHOT_PX))
	picture.texture = (preview.get_child(0) as SubViewport).get_texture()  # live until the still is kept
	for frame: int in range(SETTLE_FRAMES):
		await get_tree().process_frame
		if not is_instance_valid(preview):
			return
		preview.advance(1.0 / 60.0)
	await RenderingServer.frame_post_draw
	if not is_instance_valid(preview):
		return
	var image: Image = (preview.get_child(0) as SubViewport).get_texture().get_image()
	if image != null and not image.is_empty():  # headless draws nothing: the live view stays
		_shots[id] = ImageTexture.create_from_image(image)
		picture.texture = _shots[id]
		preview.queue_free()
