# RunSheet

RunSheet is a Godot 4 editor plugin that runs a **test series** from a plain text plan. Every line
of the plan is one timed run of a scene with its own settings (for example `count=1000`). RunSheet
loads the scene fresh for each run, applies the settings before the scene starts, waits for a
warm-up, measures for a set time, then moves on to the next line. At the end it writes one summary
table (TXT and CSV) with one row per run.

Use it to compare settings of your own game or prototype on the same machine: "how does the frame
time change from 100 to 5000 units?", without clicking through the inspector between runs.

Tested with **Godot 4.6 (stable) on Windows**, in the editor and from the command line (headless).
Other versions and systems have not been tested.

## Install

1. Unzip the download. Inside it is a folder `addons`. Copy that `addons` folder into your project
   folder, next to `project.godot`. The result must be `<your project>/addons/runsheet/plugin.cfg`.
   Note: Windows "Extract All" suggests an extra folder `runsheet-0.1.0`; take the `addons` folder
   out of it, do not copy the extra folder into your project.
2. In Godot open **Project > Project Settings > Plugins** and enable **RunSheet**.
3. A new button appears in the editor toolbar (top of the window): `Create sample plan` while there
   is no plan file, else `Run test <name> (~m:ss)`.

## First run (no coding)

1. Press `Create sample plan`. It writes the plan file `res://runsheet/test-plan.txt`. You see it
   in the **FileSystem** dock (bottom left; a "dock" is one of the editor's panels with a tab, the
   word itself is not shown on screen), and the **Output** panel (at the bottom) prints its path.
   It does not start anything yet. An existing plan file is never overwritten.
2. The button now reads `Run test demo (~0:24)`. Press it. A game window opens with moving blue
   dots: 100, then 400, then 800 dots, each run 2 s warm-up and 5 s measured. The top right
   corner shows the current run and the seconds left. With more dots the fps is lower; that is
   expected, it is what the series measures. At the end the game window closes by itself.
3. The summary is in `runsheet/reports/Series_demo_<date>_<time>.txt` (and `.csv`). This folder
   has a `.gdignore` file, so the FileSystem dock does not show it: right click the `runsheet`
   folder in the FileSystem dock, choose **Open in File Manager**, then open `reports`.

The demo is in the addon: `res://addons/runsheet/demo/demo.tscn` and `demo.gd`. It is a complete
example, including both optional methods (see below).

## Your own scene, click by click

1. **Scene > New Scene** (menu at the top). In the **Scene** dock (top left) click **2D Scene** as
   the root node (also when the editor shows the 3D view; it switches to 2D by itself).
2. Right click the new root node `Node2D` > **Attach Script**. In the dialog set the path to
   `res://dots.gd` (a script ends in `.gd`) and press **Create**.
3. The script editor opens. Replace all of its text with the script below (the dots move to the
   right and start again on the left), then save with **Ctrl+S**. If saving also asks for a scene
   file name, type `dots.tscn` and save. Copy only the lines between the ``` marks, not the marks
   themselves:

```gdscript
# --- copy from here ---
extends Node2D

@export var count: int = 100

var _dots: Array[Polygon2D] = []

func _ready() -> void:
	for i in count:
		var dot := Polygon2D.new()
		dot.polygon = PackedVector2Array([Vector2(0, 0), Vector2(6, 0), Vector2(0, 6)])
		dot.position = Vector2(randf() * 1000.0, randf() * 600.0)
		add_child(dot)
		_dots.append(dot)

func _process(delta: float) -> void:
	for dot: Polygon2D in _dots:
		dot.position.x = fmod(dot.position.x + 100.0 * delta, 1000.0)
# --- copy to here ---
```

4. Click the root node in the **Scene** dock, then open the **Groups** dock (top right, a tab next
   to **Inspector** and **Signals**). Press **+**, type `runsheet_target`, leave **Global**
   unchecked and press **OK**.
5. Save the scene with **Ctrl+S** as `res://dots.tscn` (a scene ends in `.tscn`; if step 3
   already saved it, Ctrl+S just saves it again).
6. Make it the main scene: right click `dots.tscn` in the **FileSystem** dock > **Set as Main
   Scene** (or **Project > Project Settings > General > Application > Run > Main Scene**).
7. Open or create the plan file `res://runsheet/test-plan.txt`:
   - If it exists: double click it in the FileSystem dock.
   - If not: right click the `runsheet` folder > **Create New > TextFile...** > `test-plan.txt`
     (if the folder is missing too, first right click `res://` > **Create New > Folder...** >
     `runsheet`). Or press `Create sample plan` and open the new file.

   Replace its text with the plan below and save. Copy only the lines between the ``` marks, not
   the marks themselves:

```
# --- copy from here ---
name: dots
warmup: 2
duration: 5
100 dots | count=100
400 dots | count=400
800 dots | count=800
# --- copy to here ---
```

8. Press `Run test dots (~0:24)`. The run lines have no `scene=`, so RunSheet uses the main scene.
   The summary goes to `runsheet/reports/` as in the first run.

## Plan syntax

- Empty lines and lines starting with `#` are ignored.
- Header lines (anywhere in the file):
  - `name: <text>` - name of the series, shown on the button and in the report file name (the
    first one counts).
  - `warmup: <seconds>` - warm-up before each run's measured time, default `5`, `0` allowed.
  - `duration: <seconds>` - measured time of each run, default `30`, must be above `0`.
- Every other line is a run: `<label> | key=value | key=value ...`
  - `scene=res://path/to/scene.tscn` - the scene of this run (default: the project's main scene).
  - `warmup=` / `duration=` - override the header for this run.
  - Any other key is a property of the target node (see below).
  - A run with a syntax error, a bad value or an unknown property is not started: its row says
    `SKIPPED: <reason>` and the series continues.
- Time estimate on the button: warm-up + duration + 1 s for every run line.

## The target node

- The target is the first node in the group `runsheet_target` in the run's scene (searched from
  the scene root, depth first).
- The group must already be there when the scene is instantiated: set it in the scene file
  (**Groups** dock, saved with the scene). A group added in `_ready()` is too late.
- The settings are applied after the scene is instantiated and **before** it enters the tree, so
  the target's `_ready()` already sees them.
- A key is the name of a property of the target (script variables and built-in properties). The
  text is converted to the type of that property:

  | Property type | Accepted text |
  |---|---|
  | `bool` | `true` / `false`, `1` / `0`, `yes` / `no`, `on` / `off` |
  | `int` | a whole number; for an exported enum also the entry name |
  | `float` | a number |
  | `String`, `StringName` | any text |

  Other types (vectors, colours, untyped variables, ...) are not supported; such a run is skipped.
- A run line without settings needs no target.

### Optional methods

The target may implement these, RunSheet calls them if they exist:

- `start_test_measurement() -> void` - called when the warm-up ends and the measured time starts
  (for example to reset your own counters).
- `get_test_metrics() -> Dictionary` - called when the measured time ends. Each key becomes an
  extra column of the summary (in order of first appearance), values may be `bool`, `int`,
  `float` or `String`. A key that has the name of a built-in column gets the prefix `custom_`.

## Report

The summary is written to `<report_dir>/Series_<name>_<date>_<time>.txt` and `.csv` (an existing
file is never overwritten: `_2`, `_3`, ...). Both files are written again after every run, so a
series stopped early keeps its finished rows. The report folder gets a `.gdignore` file so Godot
does not import it. The TXT file starts with the date, Godot version, OS, CPU, GPU, window size and
rendering method.

| Column | Meaning |
|---|---|
| `run` | number of the run line |
| `label` | text before the first `\|` |
| `settings` | the settings of the line |
| `status` | `OK` or `SKIPPED: <reason>` |
| `warmup_s` | real length of the warm-up |
| `measured_s` | real length of the measured time |
| `frames` | frames in the measured time |
| `fps_avg` | frames / measured seconds |
| `frame_ms_avg` | average frame time |
| `frame_ms_p95` | 95th percentile frame time |
| `frame_ms_max` | slowest frame |
| `process_peak_ms` | highest value of Godot's process time monitor; the first 2 s of the measured time are not counted |
| `physics_peak_ms` | the same for the physics process time monitor |
| `mem_static_mb` | highest static memory (debug builds only, else `-`) |
| `draw_calls` | highest draw calls in one frame (not in headless runs) |
| `nodes` | highest node count |
| your columns | from `get_test_metrics()` |

A value that could not be measured is `-`. Godot's process and physics monitors hold the slowest
frame of the last second and are updated once per second, so values read in the first 2 s of the
measured time may still contain warm-up or loading frames. A run with a measured time of 2 s or
less therefore has `-` in both peak columns.

## Project settings

Added by the plugin under **runsheet/**:

| Setting | Default | |
|---|---|---|
| `runsheet/plan_file` | `res://runsheet/test-plan.txt` | the plan |
| `runsheet/report_dir` | `res://runsheet/reports` | where the summaries go |
| `runsheet/label_font_size` | `28` | size of the in-game label (8-96) |

## How it measures, and its limits

- During the series RunSheet switches vsync off, removes the fps limit and turns off low processor
  mode. It restores them when the series is finished. Your project settings are not changed.
- The normal Play button (F5) is not changed; only the RunSheet button starts a series.
- Times are real time at normal speed (`Time.get_ticks_usec()`); RunSheet does not change the time
  scale or the physics tick rate.
- There is no determinism: RunSheet does not seed random numbers. Seed them yourself if runs must
  repeat exactly.
- The numbers depend on the machine, the window size and whatever else is running. Compare runs of
  one series on one machine, not across machines.
- A series can also be started without the editor:
  `godot --path <project> res://addons/runsheet/boot.tscn`. With `--headless` the frame numbers
  say nothing about speed (there is no real rendering); use it only to check that a plan runs.
- `draw_calls` include RunSheet's own label.
- `mem_static_mb` is only available in debug builds.
- Each run's scene becomes the current scene. If a run pauses the tree, RunSheet keeps counting.

## Source and feedback

Source: https://github.com/tamas7878/runsheet

Bugs, questions and feature requests go to the
[Issues page](https://github.com/tamas7878/runsheet/issues).
A hobby project: replies may take a while.
Further development depends on interest: if you miss something, please open a feature request.

## License

MIT, see `LICENSE`.

## AI use

RunSheet was written with AI assistance (Anthropic's Claude) and tested in Godot by the author.
