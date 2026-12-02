<!-- Gerado por `python3 -m tools.export_skill kit-adaptation` a partir de `.claude/skills/kit-adaptation/SKILL.md`; edite a skill, não este arquivo. -->

> Skill `kit-adaptation` (também em `.agents/skills/kit-adaptation/`, para qualquer agente). Quando usar: Adapt a 2D rash guard or fight shorts artwork (front | back, from an image generator fed with a product photo) onto the Create A Fighter garments of Open Mat — the long-sleeve rashguard_01 (rg) and the 3001 Middle trunks (pa_s) — and ship it as a kit for sale in the career STORE. Use when the operator sends a rash guard or shorts image (or a folder of them) to put on the fighter, asks for the generator prompt, or asks to fix how a kit looks in game.

# Kit adaptation (rash guard and shorts)

Any agent can follow this skill: it is also at `.agents/skills/kit-adaptation/`
(same folder) and as a doc in `docs/skill_kit_adaptation.md`. After editing
this file run `python3 -m tools.export_skill kit-adaptation` (a test fails
while the doc is stale); `--out DIR` also writes the `kit-adaptation.skill`
zip to import elsewhere. Paths below are relative to the repository root.

Full reference: `docs/kits_rashguard.md`. Tool: `tools/rashguard_kit` (Rust).
This skill is the working order and the pitfalls already paid for.

| Garment | `--garment` | Mesh (face_04.glb) | Art + points | Game folder / catalog |
|---|---|---|---|---|
| Rash guard, long or short sleeve | `rashguard` (default) | 4 `rg` (+ 16 `ba`, the body's arms, for short) | `inputs/rashguard_kits/` | `godot/assets/caf/rash_kits/rash_kits.json` |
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

Short-sleeve rash guard (the product photo has short sleeves): the full
prompt, ready to paste, is `references/prompt_rash_short.txt`. It draws the
sleeve ending halfway to the elbow with a plain hem (no contrast band: the
cut in 3D does not follow the drawn hem to the pixel, so a band at the
opening comes out half cut) and keeps sleeve prints in the sleeve's upper
half. A long-sleeve product can also become a short-sleeve kit from its long
art (step 5, `sleeves short`), as `kingz_brasil_short` did.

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
- Short-sleeve art (drawn short): the tool still wants elbows and cuffs.
  Put them where a long sleeve would reach, on the line of the sleeve:
  `elbow = armpit + 2.5 x (drawn hem - armpit)` and
  `cuff = elbow + 2 x (elbow - armpit)` (same x drift as the sleeve edges).
  The 3D hem then falls at ~0.33-0.38 of armpit->elbow, i.e. 80-95 % down
  the drawn sleeve, inside the fabric; the paper past the drawn hem is cut
  away. Measured 02/12/2026 by painting a hem band on the Kingz art: a band
  at the drawn hem came out mostly cut. Add `sleeves short` to the file.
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
- `sleeves short` (rash guard only): short-sleeve version of the same art.
  The texture comes out RGBA with alpha 0 on the sleeve past the hem (mid
  upper arm, rising under the arm; `src/cut.rs` with the joints in
  `godot/assets/caf/rash_kits/sleeves.json`). Keep the long kit's points in
  their own file and make `<id>_short_points.txt` with this line; a sleeve
  decal must end by `along` ~0.62 or the hem cuts it (Kingz wordmark:
  0.00–0.62, as big as the short sleeve allows; 0.66 touches the hem). Template:
  `inputs/rashguard_kits/kingz_brasil_short_points.txt`.

When `erase` is not enough (it leaves letter edges as a ghost, or the print
runs over the outline), paint the art itself with the scripts in `scripts/`
and say in the points file what changed (the generator's original stays with
the operator). Each takes ART OUT FABRIC_RGB then its boxes:

- `paint_sleeve.py ART OUT R,G,B L|R x0,y0,x1,y1 ...`: a sleeve band refilled
  with the fabric, grey grid lines kept, the outline redrawn on a smooth fit
  of the edge (`R` = paper to the right of the sleeve). For a print over the
  outline (A&P Apex "AXPWW").
- `erase_light_print.py ART OUT R,G,B x0,y0,x1,y1 ...`: light print on dark
  cloth -> fabric, grown 2 px, no ghost (A&P Ranked "a&pww"). Sample the
  fabric with care: 2-3 levels off shows as a ghost.
- `fill_slits.py ART OUT R,G,B x0,y0,x1,y1 ...`: white enclosed inside a hem
  slit (paper on the leg in 3D) -> the colour beside it.

A decal source is any RGBA image whose alpha is the print (white or any
colour; the tint gives the colour): crop a clean copy of the wordmark from the
art (e.g. a back patch) and key its letters into alpha with ffmpeg `geq`.

## 6. Put it in the game (career STORE)

Kits are not picked in the CAF: they are sold in the career STORE
(`godot/career/career_store.gd`, docs/modo_carreira.md "STORE"). Each kit
entry also needs `"brand"` (a `CareerCatalog.SPONSORS` id; a new brand needs
a sponsor entry and its logo in `godot/assets/career/sponsors/<id>.png`, dark
marks listed in `DARK_LOGOS`) and `"price"` in $. The store picture is
`godot/assets/caf/shop/<rashguard|trunks>_<id>.png`, the front view of the art:
`python3 -I .claude/skills/kit-adaptation/scripts/thumb.py ART.png OUT.png`
(left half of the art, back painted white, bounding box padded to a square,
384 px). A brand with kits shows in
the STORE by itself; `"store": true` in its sponsor entry lists it before it
has kits ("coming soon").

Add the entry to the garment's JSON (`{"id", "name", "texture"}`, plus
`"sleeves": "short"` for a short-sleeve rash guard, which turns on the body's
arms (part `ba`) and the alpha scissor; name = the product name the operator
gives, shown on the STORE card), then import:
`godot --headless --path godot --editor --import`. No code change is needed.
With a kit on, that garment's CAF colour rows show `KIT`. Names are in
English, "Product | Brand" (operator 02/12/2026), e.g. "Slide Rash Guard |
Kingz", even when the operator gives the product name in Portuguese.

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
Re-import after every rebuilt texture (`godot --headless --path godot
--editor --import`): the game reads the imported copy, so a capture without
it shows the previous texture (02/12/2026: three "fixes" looked identical).

## 8. Tests and commit

`./tools/test` (Python, cargo, Godot). Add the new kit to
`godot/tests/run_caf_tests.gd` only if it changes behaviour; the catalog
tests take the first kit. Commit only the kit's files (art, points, texture +
`.import`, JSON, docs) — the working tree often has unrelated career work;
stage by path and check `rtk proxy git diff --cached --stat`.

## Pitfalls already solved (do not reintroduce)

- Shorts: a print touching the leg outline (side edge of the front or back
  face) comes out smeared into streaks across the side by the edge bleed.
  Move it at least ~15 px inside the outline (A&P NoGi "a&pww", moved 20 px).
- Decal on the right arm: a wordmark came out mirrored ("q" for "p");
  flipping the source top-bottom (`vflip`) fixed it (A&P Ranked,
  `inputs/rashguard_kits/ap_apww_flip.png`). Read the letters in the 90° shot.

- Front neck points: `neck_c` at the BOTTOM edge of the collar band at the
  centre, `neck_l/_r` on the band's outer edge halfway between its top and
  `neck_c`. All three at the top of the collar gave a polo-collar flap.
- A sleeve print that touches or crosses the outline: `erase` leaves its
  near-black letter edges as a ghost on dark fabric. Paint it out of the art
  (fabric colour, outline redrawn) and say so in the points file; see the
  Kore V2, MI-K and Slide points files (docs, "Lote Kingz").
- `decal right_arm ... turn` comes out upside down: for a letter use a copy
  turned 180° (`inputs/rashguard_kits/kingz_k_180.png`).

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
- Short sleeve: the `t` field must cover the whole texture, not only a margin
  round the UV islands; far texels left opaque showed, through the mipmaps,
  as a line down the sleeve seam past the hem. The light edge under the hem
  is the scene's rim light (the hand has it too), not the cut.
- Short sleeve: the cut follows the forearm too (elbow->wrist): the rest pose
  bends the elbow, and with only the shoulder->elbow line the cuff stayed
  yellow at the wrist.
- Short sleeve: `ba` is body regions 13, 14 (arms), 1 (shoulder caps and the
  forearm-to-wrist band) and 0 (wrists). Without 1 and 0 the wrist had a hole
  (the background showed as a dark band) where the long cuff used to be.
- Short sleeve: the body's arms (`ba`) come from the exporter. After a change
  to the joints, the cut or the tuck, re-export every character
  (`python3 -m tools.export_caf_characters fighter_blue fighter_red face_00 … face_11`,
  ~3 min), then rebuild the texture (`sleeves.json` comes from the exporter).
