---
name: hold-captures
description: Take pictures of single grappling positions and submissions of Open Mat from four sides and both mirror sides, measure how much the two bodies cross, and fix the crossing. Use when the operator reports bodies passing through each other ("atravessamentos") in a position, submission, side control (100 kg), mount or back, or asks for captures of positions.
---

# Hold captures and crossing fixes

Plays no bout. Each state is entered in the practice arena, settled like the
measuring tools do (24 frames of blend, 45 settled), and drawn in a plain
studio: no venue, no crowd, no shadows, flat blue mat. Software Vulkan takes
~1 min to start and ~2 s a picture (the full venue took ~50 s a picture, so
never use `capture_bout.gd` for this).

## Pictures

```sh
./tools/capture_holds <out dir> STATE [STATE ...]
```

One sheet per state, `<out dir>/<STATE>.png`: top row the four views of the
normal side, bottom row the mirrored side (`arena.turtle_side.side = -1`, how
half the bout plays it). `SHOTS=1` also saves every picture. The
pictures show what a bout draws, the ragdoll alone; `SKIN_SEPARATION=1` turns the
separation pass on, to compare (off in bouts since 13/12/2026). Run it in the
background and read the sheets; one run does many states.

State names: `godot --headless --path godot -s tools/dump_position_graph.gd`,
or the keys of `GrapplingArena.STATE_TRANSITIONS`. The playable submissions are
`SUBMIT_LINEAR_*` (`assets/original_routes.json`); the older ones are
`SUBMIT_KIMURA_HALF`, `SUBMIT_OMOPLATA`, `SUBMIT_TOEHOLD`…

## Numbers

```sh
godot --headless --fixed-fps 60 --path godot -s tools/measure_skin_crossing.gd -- STATE ...
SIDE=-1 …      # the mirrored hold
SKIN_SEPARATION=1 …   # with the separation pass
BUILD=0.95,0.85 …     # both fighters heavy and muscular
```

Per state: vertices of one body inside the other, p95 depth and the pairs of
regions that cross most. A static hold hides what a bout shows (the guillotine
read 57 vertices still and a 28 cm sink in the minigame): confirm on the
captures and on a whole bout: `STUDIO=1 VK_ICD_FILENAMES=… xvfb-run -a godot
--fixed-fps 60 --path godot -s tools/capture_bout.gd -- <dir> ibjjf_open 1 70`
(a few minutes; without `STUDIO=1` the venue costs ~50 s a shot). Its `sink`
is the sum over all pairs of parts, not a depth.

Balance (sink against gaps, how far joints moved):
`godot --headless --fixed-fps 60 --path godot -s tools/measure_separation_balance.gd -- STATE ...`

## Fixing

1. Look at the sheet: which parts cross, which side, which view.
2. Capsules: `godot/arena/skin_separation.gd` swings an arm or leg out of the
   other body, then slides the pair apart when trunks or heads still sink
   (each step is kept only if it lowers the sink). Its tests are in
   `run_skin_separation_tests.gd`. It is off in bouts (it cost frame jumps);
   `SKIN_SEPARATION=1` turns it on and `SKIN_SPREAD=0` drops its slide.
3. Left over after both (`godot/arena/AGENTS.md`, "Corpos"): the gogoplata head in
   the shin, piggyback choke, heel hook, mount fingers in the chest. The limbs
   there have no lever or sit between two bodies; look at the sheet first.
4. Re-measure the state on both sides and re-run the arena, ragdoll and
   submission suites before saying it is fixed. The operator confirms in game.
