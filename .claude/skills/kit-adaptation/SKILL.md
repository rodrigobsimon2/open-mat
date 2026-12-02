---
name: kit-adaptation
description: Adapt a 2D rash guard or fight shorts artwork (front | back, from an image generator fed with a product photo) onto the Create A Fighter garments of Open Mat — the long-sleeve rashguard_01 (rg) and the 3001 Middle trunks (pa_s) — and ship it as a RASH GUARD KIT / TRUNKS KIT. Use when the operator sends a rash guard or shorts image to put on the fighter, asks for the generator prompt, or asks to fix how a kit looks in game.
---

# Kit adaptation (rash guard and shorts)

Full reference: `docs/kits_rashguard.md`. Tool: `tools/rashguard_kit` (Rust).
This skill is the working order and the pitfalls already paid for.

| Garment | `--garment` | Mesh (face_04.glb) | Art + points | Game folder / catalog |
|---|---|---|---|---|
| Rash guard, long sleeve | `rashguard` (default) | 4 `rg` | `inputs/rashguard_kits/` | `godot/assets/caf/rash_kits/rash_kits.json` |
| Fight shorts 3001 Middle | `shorts` | 9 `pa_s` | `inputs/trunks_kits/` | `godot/assets/caf/trunks_kits/trunks_kits.json` |

```sh
K="cargo run --release --manifest-path tools/rashguard_kit/Cargo.toml --"
```

## 1. Prompt for the generator (operator attaches the product photo)

Give the operator the prompt for the garment. They always attach a photo, so
the design comes from it; the prompt fixes the format.

Shorts:

```
Use the attached photo as the design reference. Recreate exactly these
shorts (same colors, panels, logos, text and their positions) as a flat
technical fashion illustration (vector flat sketch), shown twice side by
side on a pure white background: FRONT view on the left half, BACK view on
the right half, same scale, same height, both centered, not overlapping.
Square image, 1024x1024.

Shape: always draw them as mid-thigh length fight shorts (hem halfway down
the thigh), loose but not baggy, straight legs, flat wide waistband, a small
slit at the outer side of each leg hem, even if the photo shows a different
cut. Laid flat, perfectly symmetrical, seen straight on, no perspective, no
model, no body, no mannequin, no hanger.

If the photo does not show the back, draw a back that matches the front's
colors and panels, with only the brand logo or wordmark on it.

Style: clean flat colors, thin dark outline, no shading, no wrinkles, no
folds, no shadows, no gradients, no fabric texture, not photorealistic.
Every logo and text fully inside the front or back face of the shorts,
upright and readable, never cut by the outline and never wrapping around the
side edges or the crotch; side panels may be plain color stripes only.
Nothing else in the image: no labels, no measurements, no watermark.
```

Rash guard: same prompt with "rash guard" for "shorts" and this Shape
paragraph:

```
Shape: always draw it as a long-sleeve compression rash guard, crew neck,
hem at the hips, arms hanging straight down beside the body with a small
gap between sleeve and torso. Laid flat, perfectly symmetrical, seen straight
on, no perspective, no model, no body, no mannequin, no hanger.
```

and add: "Sleeve prints sit on the front of the sleeve, never on the outer
side line." (Prints drawn on the side line arrive cut in half in each view;
see step 5.)

## 2. Save the art

`inputs/<garment>_kits/<id>_art.png` (rash guard: `inputs/rashguard_kits/`,
shorts: `inputs/trunks_kits/`). Ids are lowercase snake case, e.g.
`kingz_brasil`, `kingz`.

## 3. Measure the landmarks

`.claude/skills/kit-adaptation/scripts/grid.sh ART.png grid.png 25 Y0 H` draws a 25 px grid (crop to the
garment band to read it larger; add the crop's Y0 back). Read the image, then
write `inputs/<garment>_kits/<id>_points.txt`:

```
# name   front_x front_y   back_x back_y   (artwork pixels; "_l"/"_r" = image sides,
#                                          the back seen from behind)
```

- Shorts, 11 names (`src/shorts.rs`): `waist_l waist_c waist_r` (top of the
  waistband), `side_l hip_c side_r` (hip line, ~40% down), `crotch` (top of
  the gap between legs), `hem_l_out hem_l_in hem_r_in hem_r_out` (hem
  corners, outer ones at the slit bottom). Template of an existing kit:
  `inputs/trunks_kits/kingz_points.txt`.
- Rash guard, 22 names (`src/fit.rs` `LANDMARKS`): neck l/c/r, shoulders,
  armpits, waist l/c/r, hem l/c/r, chest_c, and per sleeve
  `elbow_*_up/_lo`, `cuff_*_up/_lo` (`_up` = outer side of the hanging arm).
  Template: `inputs/rashguard_kits/kingz_brasil_points.txt`.
- The tool refuses a file with a missing or unknown name. For shorts the Rust
  test `the_kingz_points_keep_every_triangle_upright` shows what to check:
  every triangle must keep its orientation (no crossed points).

## 4. Build and preview

```sh
$K --garment shorts kit  inputs/trunks_kits/<id>_art.png inputs/trunks_kits/<id>_points.txt godot/assets/caf/trunks_kits/<id>.png
$K --garment shorts preview godot/assets/caf/trunks_kits/<id>.png <scratch>/preview.png
$K --garment shorts fit  ... <scratch>/sheet.png      # the fitted front | back sheet, to debug
$K kit inputs/rashguard_kits/<id>_art.png inputs/rashguard_kits/<id>_points.txt godot/assets/caf/rash_kits/<id>.png
```

Read the preview (front | back on the 3D mesh). Check: every logo whole and
upright, no paper or outline at the edges, side panels joined.

## 5. Fix prints with directives (same points file)

- `erase front|back x0 y0 x1 y1`: the print in the rectangle becomes the
  rectangle's dominant fabric colour. Make the rectangle mostly plain fabric:
  a small one round a white logo picks the logo's white.
- `decal left_arm|right_arm IMAGE x0 y0 x1 y1 along0 along1 R G B [turn]`
  (rash guard only): stamps a logo crop round the arm, centred on the side
  line; `along` 0 sleeve root, 1 elbow, 2 cuff; `turn` rotates 90°. Use it
  when the art draws a sleeve print on the side line (half in each view):
  erase both halves, stamp the brand logo (e.g.
  `godot/assets/career/sponsors/kingz.png`). Shorts: not supported; redo the
  art instead.

## 6. Put it in the game

Add the entry to the garment's JSON (`{"id", "name", "texture"}`; name in
capitals, shown on the KIT row), then import:
`godot --headless --path godot --editor --import`. No code change is needed.
The KIT row cycles PLAIN COLOR then the kits; with a kit on, that garment's
colour rows show `KIT`.

## 7. Check in game (offscreen, never open a window on Windows)

```sh
xvfb-run -a -s "-screen 0 1920x1080x24" godot --path godot --rendering-driver opengl3 \
  --resolution 1920x1080 -s ../.claude/skills/kit-adaptation/scripts/shot_kits.gd -- RASH_ID TRUNKS_ID <scratch>
ffmpeg -v error -y -i <scratch>/kit_000.png -i <scratch>/kit_045.png -i <scratch>/kit_090.png \
  -i <scratch>/kit_180.png -i <scratch>/kit_270.png -filter_complex \
  "[0]crop=560:860:680:100[a];[1]crop=560:860:680:100[b];[2]crop=560:860:680:100[c];[3]crop=560:860:680:100[d];[4]crop=560:860:680:100[e];[a][b][c][d][e]hstack=5" angles.png
```

`-` for a plain garment. Read `angles.png`, then copy the shots the operator
should see to `/mnt/c/Users/rodrigosimon/Downloads` (they ask for prints there).
Before capturing, check Windows has free RAM (VkResult -2 = out of memory).

## 8. Tests and commit

`./tools/test` (Python, cargo, Godot). Add the new kit to
`godot/tests/run_caf_tests.gd` only if it changes behaviour; the catalog
tests take the first kit. Commit only the kit's files (art, points, texture +
`.import`, JSON, docs) — the working tree often has unrelated career work;
stage by path and check `rtk proxy git diff --cached --stat`.

## Pitfalls already solved (do not reintroduce)

- Paper is only near-white connected to the image border; white print inside
  the outline is fabric. (Before, the shorts' white "KINGZ" vanished.)
- The rash guard sleeves come from the art in 3D round the arm (`kit`), not
  from the sheet; `fit` alone gives the old sleeves.
- Edge bleed averages painted neighbours (copying one left green/yellow
  stripes under the sleeves).
- A kit regenerated after a tool change must be compared with the committed
  texture (ffmpeg `blend=all_mode=difference`); keep approved kits unchanged
  unless the operator asks.
- The game texture is the kit as albedo with the original grey diffuse
  multiplied as detail (seams); a kit looks slightly darker than the art.
- Only the created fighter wears kits; opponents use plain colours.
