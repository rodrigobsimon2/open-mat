class_name RangeLetters
extends Control
## Range cue for the standing entries: three lettered chips over the player's stamina
## bar, above the scoreboard, reading A C T: attack (kani basami), clinch grip and
## takedown (double leg). A chip is grey out of reach, amber inside the reach and green
## at the distance the entry was authored for (StandingRange). Nothing is drawn on the
## mat or beside the fighters. Fifth version: the operator rejected the RANGE panel and
## the bars under the opponent (03/12/2026), had a half-moon under the feet (04/12/2026)
## and on 17/12/2026 dropped it and the side bars: "podem ficar só as letras acima do
## placar", "a meia lua não faz sentido, nem a barra elas poluem visualmente o cenario
## da luta", with ACT as the order.
## Example: letters.refresh(true, bar.get_global_rect(), 1.3, arena.routes_for("NEUTRAL"))

const SLOTS: PackedStringArray = ["sub_alt", "minor", "takedown"]
const LETTERS: PackedStringArray = ["A", "C", "T"]
const CHIP: float = 26.0
const CHIP_GAP: float = 6.0
## Pixels between the chips and the top of the stamina bar.
const OVER_BAR: float = 8.0
const LETTER_SIZE: int = 18
const GOOD: Color = Color(0.36, 0.92, 0.50)
const EDGE: Color = Color(1.0, 0.78, 0.30)

var first_chip: int = 0
var qualities: Array[StandingRange.Quality] = [StandingRange.Quality.TOO_FAR, StandingRange.Quality.TOO_FAR, StandingRange.Quality.TOO_FAR]


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	size = Vector2(CHIP * 3.0 + CHIP_GAP * 2.0, CHIP)
	visible = false


static func color_for(measure: StandingRange.Quality) -> Color:
	## Example: color_for(StandingRange.Quality.GOOD) -> GOOD; out of reach -> UiTokens.MUTED
	match measure:
		StandingRange.Quality.GOOD:
			return GOOD
		StandingRange.Quality.EDGE:
			return EDGE
	return UiTokens.MUTED


func refresh(standing: bool, bar: Rect2, distance_m: float, routes: Dictionary) -> void:
	## `bar` is the player's stamina bar on screen; hidden unless both stand apart.
	visible = standing
	if not standing:
		return
	position = bar.position - Vector2(0.0, CHIP + OVER_BAR)
	first_chip = 0 if routes.has("sub_alt") else 1
	for index: int in range(SLOTS.size()):
		var slot: String = SLOTS[index]
		qualities[index] = StandingRange.quality(slot, routes[slot] as Dictionary, distance_m) if routes.has(slot) else StandingRange.Quality.TOO_FAR
	queue_redraw()


func _draw() -> void:
	var font: Font = UiTokens.body_font(700)
	for index: int in range(first_chip, LETTERS.size()):
		var color: Color = color_for(qualities[index])
		var lit: bool = color != UiTokens.MUTED
		var box: Rect2 = Rect2((index - first_chip) * (CHIP + CHIP_GAP), 0.0, CHIP, CHIP)
		draw_rect(box, Color(UiTokens.ACCENT_INK, 0.85))
		draw_rect(box, Color(color, 1.0 if lit else 0.45), false, 2.0)
		draw_string(font, Vector2(box.position.x, CHIP - 7.0), LETTERS[index], HORIZONTAL_ALIGNMENT_CENTER, CHIP, LETTER_SIZE, color)
