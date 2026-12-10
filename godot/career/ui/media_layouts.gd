class_name MediaLayouts
extends RefCounted
## The article reader's art per outlet (operator, 10/12/2026: "use o hallmark
## para criar as capas das revistas e matérias em sites e blogs"). Magazines
## get a cover and portals an article page, drawn as frames in
## tools/media_layouts (HTML rendered by render.sh). The frame leaves a
## transparent window for the photograph and blank bands that the game
## writes: the athlete's name on a cover, headline and name on a page.
## Outlets without a frame keep the plain reader.
## Example: MediaLayouts.build(tile, "graciemag", Rect2(Vector2.ZERO, tile.size), text, "Ana Lima")

const DIR: String = CareerCatalog.MEDIA_DIR + "layouts/"
const COVERS: PackedStringArray = ["graciemag", "jj_magazine", "jitsmagazine"]
const PAGES: PackedStringArray = ["flo_news", "bjj_heroes", "vf_comunica"]
## Frames whose blank bands are light, so the game writes in dark ink.
const LIGHT_BANDS: PackedStringArray = ["jitsmagazine", "flo_news", "bjj_heroes"]
const COVER_ASPECT: float = 900.0 / 1200.0
const PAGE_ASPECT: float = 1800.0 / 800.0
## Slots as fractions of the frame (same numbers as layouts.css).
const COVER_PHOTO: Rect2 = Rect2(0.0, 260.0 / 1200.0, 1.0, 620.0 / 1200.0)
const COVER_NAME: Rect2 = Rect2(40.0 / 900.0, 890.0 / 1200.0, 820.0 / 900.0, 130.0 / 1200.0)
const PAGE_PHOTO: Rect2 = Rect2(60.0 / 1800.0, 150.0 / 800.0, 780.0 / 1800.0, 590.0 / 800.0)
const PAGE_HEADLINE: Rect2 = Rect2(0.5, 180.0 / 800.0, 840.0 / 1800.0, 330.0 / 800.0)
const PAGE_NAME: Rect2 = Rect2(0.5, 520.0 / 800.0, 840.0 / 1800.0, 50.0 / 800.0)
const INSET: float = 16.0
## Generic pictures of CareerFifa.PHOTO_DIR shown through each frame's window.
const PHOTOS: Dictionary[String, String] = {
	"graciemag": "ibjjf-medals.jpg",
	"jj_magazine": "tournament-hall.jpg",
	"jitsmagazine": "bjj-mat-bg_blurred.jpg",
	"flo_news": "ibjjf-nogi-match.jpg",
	"bjj_heroes": "nogi-training.jpg",
	"vf_comunica": "tournament-hall.jpg",
}


static func is_cover(outlet: String) -> bool:
	## is_cover("graciemag") -> true; is_cover("flo_news") -> false
	return outlet in COVERS


static func art_path(outlet: String) -> String:
	## art_path("flo_news") -> "res://assets/career/media/layouts/flo_news.png";
	## "" for an outlet without a frame (podcasts, sponsors).
	return DIR + outlet + ".png" if outlet in COVERS or outlet in PAGES else ""


static func ink(outlet: String) -> Color:
	## The colour that reads on the outlet's blank bands.
	return UiTokens.PAPER if outlet in LIGHT_BANDS else UiTokens.INK


static func fitted(area: Rect2, aspect: float) -> Rect2:
	## The largest rect of `aspect` (width / height) centred in `area`.
	## fitted(Rect2(0, 0, 400, 100), 2.0) -> Rect2(100, 0, 200, 100)
	var fit: Vector2 = Vector2(minf(area.size.x, area.size.y * aspect), 0.0)
	fit.y = fit.x / aspect
	return Rect2(area.position + (area.size - fit) * 0.5, fit)


static func slot(frame: Rect2, part: Rect2) -> Rect2:
	## A fractional slot of the frame in the frame's parent's pixels.
	## slot(Rect2(10, 0, 100, 200), Rect2(0.5, 0.5, 0.5, 0.25)) -> Rect2(60, 100, 50, 50)
	return Rect2(frame.position + part.position * frame.size, part.size * frame.size)


static func build(tile: Control, outlet: String, area: Rect2, headline: String, athlete: String) -> bool:
	## Draw the outlet's frame in `area` of `tile` with the post written on
	## it; false (nothing drawn) when the outlet has no frame.
	var art: Texture2D = CareerStyle.cached_texture(art_path(outlet))
	if art == null:
		return false
	if is_cover(outlet):
		_cover(tile, outlet, art, area, headline, athlete)
	else:
		_page(tile, outlet, art, area, headline, athlete)
	return true


static func _cover(tile: Control, outlet: String, art: Texture2D, area: Rect2, headline: String, athlete: String) -> void:
	## The cover at the left with the name on its band; the headline beside it.
	var inside: Rect2 = area.grow(-INSET)
	var frame: Rect2 = fitted(Rect2(inside.position, Vector2(inside.size.y * COVER_ASPECT, inside.size.y)), COVER_ASPECT)
	_frame(tile, outlet, art, frame, COVER_PHOTO)
	_band(tile, athlete, slot(frame, COVER_NAME), ink(outlet), HORIZONTAL_ALIGNMENT_CENTER)
	var text_x: float = frame.end.x + INSET * 1.5
	var width: float = inside.end.x - text_x
	var column: VBoxContainer = CareerFifa.column(14)
	CareerFifa.place(tile, column, Vector2(text_x, inside.position.y + INSET), Vector2(width, 0.0))
	column.add_child(CareerFifa.title(str(CareerCatalog.OUTLETS[outlet]["name"]), 24, UiTokens.INK_2))
	column.add_child(CareerFifa.wrap(headline, 30, UiTokens.INK, width))


static func _page(tile: Control, outlet: String, art: Texture2D, area: Rect2, headline: String, athlete: String) -> void:
	## The article page with the headline and the athlete's name on its bands.
	var frame: Rect2 = fitted(area, PAGE_ASPECT)
	_frame(tile, outlet, art, frame, PAGE_PHOTO)
	var head: Rect2 = slot(frame, PAGE_HEADLINE)
	var label: Label = CareerFifa.wrap(headline, 30, ink(outlet), head.size.x)
	label.add_theme_font_size_override("font_size", int(head.size.y * 0.19))
	label.max_lines_visible = 4
	label.clip_text = true
	CareerFifa.place(tile, label, head.position, head.size)
	_band(tile, athlete, slot(frame, PAGE_NAME), ink(outlet), HORIZONTAL_ALIGNMENT_LEFT)


static func _frame(tile: Control, outlet: String, art: Texture2D, frame: Rect2, window: Rect2) -> void:
	## The photograph, then the frame over it.
	CareerFifa.photo(tile, PHOTOS[outlet], slot(frame, window), Vector2(0.5, 0.2))
	var picture: TextureRect = TextureRect.new()
	picture.name = "MediaFrame"
	picture.texture = art
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_SCALE
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	CareerFifa.place(tile, picture, frame.position, frame.size)


static func _band(tile: Control, athlete: String, band: Rect2, color: Color, align: HorizontalAlignment) -> void:
	## The athlete's name, one line, sized by the band and cut with an ellipsis.
	var label: Label = CareerFifa.title(athlete, int(band.size.y * 0.72), color, 800, true)
	label.name = "MediaByline"
	label.horizontal_alignment = align
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	label.clip_text = true
	label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	CareerFifa.place(tile, label, band.position, band.size)
