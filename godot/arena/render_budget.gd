class_name RenderBudget
extends Node
## Keeps the picture on a steady frame cadence on slow GPUs.
## Measured 29/11/2026 on the operator's laptop (Intel Iris Xe, 1920x1080,
## 120 Hz): a frame costs about 14 ms, so it is shown every second refresh
## (60 fps), and each frame that runs late waits a third refresh: 25 ms, felt
## as a stutter. When the machine heats up the cost rises to 22 ms.
## Prototype policy, not from the original: cap the frame rate at the refresh
## rate divided by a whole number (near 60 fps) and lower the 3D resolution
## while the frames do not fit in that interval; raise it again when they do.
## Example: RenderBudget.install(arena)

const TARGET_FPS: float = 60.0
## Frames are averaged over this many before the resolution is reviewed.
const WINDOW_FRAMES: int = 45
## Share of the frame interval the average frame may take.
const BUSY_SHARE: float = 0.85
const IDLE_SHARE: float = 0.6
const STEP_DOWN: float = 0.1
const STEP_UP: float = 0.05
const MIN_SCALE: float = 0.6
## Margin for the scripts. They mostly overlap the GPU's work on the previous
## frame: 11.9 ms of GPU plus 1.9 ms of draw calls gave 14.3 ms frames, and with
## a 4 ms margin the scale fell to 70% for no gain (measured 29/11/2026).
const SCRIPT_ALLOWANCE_MS: float = 1.0
## A window whose frames arrived this much later than the interval was late, whatever the
## GPU's own clock says (operator 18/12/2026, Mac M4: "tivemos queda de fps, precisamos
## fincar em 60 fps"; where the driver reports no GPU time the measured cost stayed low and
## the resolution never came down). Inference: no Mac here to read that clock.
const LATE_SHARE: float = 1.12
## Windows on time before the resolution may rise again after a late one (12 s).
const CALM_WINDOWS: int = 16
## A window also ends after this long: at 5 frames a second 45 frames took 9 s, and the
## resolution needed most of a minute to come down (operator's laptop, 24/12/2026).
const WINDOW_MS: float = 1500.0
## On OPTIONS → GRAPHICS → LOW, this many late windows in a row with the resolution
## already at its floor settle for half the frame rate, which is steadier than missing
## the full one on every frame. It stays there until the game is closed.
const FLOORED_WINDOWS: int = 4

var budget_ms: float = 1000.0 / TARGET_FPS
var last_cost_ms: float = 0.0
var _elapsed_ms: float = 0.0
var _frames: int = 0
var _wall_ms: float = 0.0
var _calm: int = CALM_WINDOWS
var _floored: int = 0


static func install(parent: Node) -> RenderBudget:
	var budget: RenderBudget = RenderBudget.new()
	budget.name = "RenderBudget"
	parent.add_child(budget)
	return budget


static func refresh_divisor(refresh_hz: float) -> int:
	## How many screen refreshes one frame stays up, to land near 60 fps.
	## Example: refresh_divisor(120.0) -> 2, refresh_divisor(60.0) -> 1
	return maxi(1, roundi(refresh_hz / TARGET_FPS))


static func frame_budget_ms(refresh_hz: float) -> float:
	## Frame interval for a screen; an unknown rate (0 or less) counts as 60 Hz.
	## Example: frame_budget_ms(144.0) -> 13.9 (72 fps)
	if refresh_hz <= 1.0:
		return 1000.0 / TARGET_FPS
	return 1000.0 * refresh_divisor(refresh_hz) / refresh_hz


static func next_scale(scale: float, average_ms: float, interval_ms: float, lowest: float = MIN_SCALE) -> float:
	## 3D resolution scale after a window of frames that took `average_ms` each.
	## Example: next_scale(1.0, 16.0, 16.7) -> 0.9, next_scale(0.9, 9.0, 16.7) -> 0.95
	if average_ms > interval_ms * BUSY_SHARE:
		return maxf(lowest, scale - STEP_DOWN)
	if average_ms < interval_ms * IDLE_SHARE:
		return minf(1.0, scale + STEP_UP)
	return scale


static func frame_cost_ms(viewport: Viewport) -> float:
	## Drawing work of the last frame plus the allowance for scripts. The frame
	## interval says nothing under a cap, and the engine's process-time monitors
	## include the wait for the screen (measured: 18 ms of "process" at 60 fps).
	var rid: RID = viewport.get_viewport_rid()
	return (
		RenderingServer.viewport_get_measured_render_time_cpu(rid)
		+ RenderingServer.viewport_get_measured_render_time_gpu(rid)
		+ RenderingServer.get_frame_setup_time_cpu()
		+ SCRIPT_ALLOWANCE_MS
	)


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	budget_ms = frame_budget_ms(DisplayServer.screen_get_refresh_rate())
	RenderingServer.viewport_set_measure_render_time(get_viewport().get_viewport_rid(), true)
	if DisplayServer.get_name() != "headless":
		Engine.max_fps = roundi(1000.0 / budget_ms)


func _process(delta: float) -> void:
	var viewport: Viewport = get_viewport()
	_elapsed_ms += frame_cost_ms(viewport)
	_wall_ms += delta * 1000.0
	_frames += 1
	if _frames < WINDOW_FRAMES and _wall_ms < WINDOW_MS:
		return
	last_cost_ms = _elapsed_ms / _frames
	viewport.scaling_3d_scale = review(viewport.scaling_3d_scale, _wall_ms / _frames)
	_wall_ms = 0.0
	_elapsed_ms = 0.0
	_frames = 0


static func late(frame_ms: float, interval_ms: float) -> bool:
	## The frames of a window came later than the screen asked for.
	## Example: late(22.0, 16.7) -> true, late(16.9, 16.7) -> false
	return frame_ms > interval_ms * LATE_SHARE


func review(scale: float, frame_ms: float) -> float:
	## The 3D resolution after a window whose frames arrived `frame_ms` apart: down when
	## they were late, else by the measured cost, and up only after CALM_WINDOWS on time.
	## Example: budget.review(1.0, 24.0) -> 0.9
	var lowest: float = GraphicsQuality.knob("floor")  # lower on OPTIONS → GRAPHICS → LOW
	if late(frame_ms, budget_ms):
		_calm = 0
		_floored = _floored + 1 if scale <= lowest else 0
		if _floored >= FLOORED_WINDOWS and GraphicsQuality.knob("half_rate") and budget_ms < 2000.0 / TARGET_FPS:
			budget_ms *= 2.0
			Engine.max_fps = roundi(1000.0 / budget_ms) if Engine.max_fps > 0 else 0
		return maxf(lowest, scale - STEP_DOWN)
	_floored = 0
	_calm += 1
	var next: float = next_scale(scale, last_cost_ms, budget_ms, lowest)
	# CPU and GPU work can overlap. On High, keep the current detail while
	# delivery tracks the target, even when their summed cost looks busy.
	if GraphicsQuality.level == GraphicsQuality.HIGH and next < scale and frame_ms <= budget_ms * 1.03:
		return scale
	return scale if next > scale and _calm < CALM_WINDOWS else next
