# Development

## Codegen Loop

1. Change `config/u3_rexglue_overrides.toml` or app source under `src/`.
2. Regenerate: `cmake --build build\u3-ninja-release --target u3_codegen`.
3. Rebuild: `cmake --build build\u3-ninja-release --target u3`.
4. Launch and inspect the newest log under the build directory:
   `build\u3-ninja-release\u3.exe --game_data_root=game`.

## Missing Function Loop

If the log reports `invalid or unregistered function`, add only that observed guest
address to `config/u3_rexglue_overrides.toml`, regenerate, rebuild, and retest.

## Performance Proof

Use Exhibition. Launch the game, skip intro/menu videos with Start and fighter intros
with A, then start a match. Treat live-match evidence after the round timer appears as the
baseline.

```
build\u3-ninja-release\u3.exe --game_data_root=game
```

Note: the automated headless-capture flow (scripted input plus performance telemetry
counters) is not part of the minimal public fork. Those tools live in the separate
`rex-glue-debug` fork.

## Resolution / Render Scale

All video options are opt-in `u3.exe` cvars; the app forwards arbitrary cvars, so no C++
rebuild is needed to change them.

- Internal render scale: `--draw_resolution_scale_x=N --draw_resolution_scale_y=N`
  (N = 1–3). This is the sharpness knob, at real GPU/stability cost.
- Windowed output size: `--no-fullscreen --window_width=W --window_height=H`. In
  borderless fullscreen the output follows your desktop resolution, so window size is
  advisory there.
- Input: `--mnk_mode` (keyboard+mouse), `--input_backend=xinput` (force XInput).
- FSR/CAS (opt-in): `--present_fsr_quality_mode=quality
  --present_cas_additional_sharpness=0.5`.

The FSR present pass defaults to the maximum chained EASU passes and is GPU-expensive:
measured here it, not the draw-resolution scale, was the dominant cost — a `2x` run held
60 FPS with sharpening off but fell under 30 FPS with it on. Sharpening is therefore off
by default; render scale alone is the sharpness knob.

Treat any internal-scale change as a performance change. Before recommending a scale, run
the Performance Proof above at that scale (Exhibition, live match after the round timer)
and confirm it holds 60 FPS. Native (`1`) is the default precisely so the baseline is
never silently regressed; `2`/`3` are opt-in and unverified until proven on the target
hardware. Also do one visual pass per scale to check for resolution-scaling artifacts.
