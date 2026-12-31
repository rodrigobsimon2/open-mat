---
name: kit-adaptation
description: Adapt a 2D rash guard or fight shorts artwork (front | back, from an image generator fed with a product photo) onto the base human's garments of Open Mat — rash guard and fight shorts — and ship it as a kit for sale in the career STORE. Use when the operator sends a rash guard or shorts image (or a folder of them) to put on the fighter, asks for the generator prompt, or asks to fix how a kit looks in game, or adds, pairs or removes catalog items. For neck deformation specific to roster photos use roster-athlete.
---

# Kit adaptation (rash guard and shorts)

Any agent can follow this skill: it is also at `.agents/skills/kit-adaptation/`
(same folder). `python3 -m tools.export_skill kit-adaptation --out DIR` writes
the `kit-adaptation.skill` zip to import elsewhere. Paths below are relative to
the repository root.

Clothes and relief: `godot/humans/AGENTS.md` ("Roupas"). Tool:
`tools/rashguard_kit` (Rust).
This skill is the working order and the pitfalls already paid for.

| Garment | `--garment` | Mesh (inputs/kit_garments.glb) | Art + points | Game folder / catalog |
|---|---|---|---|---|
| Rash guard, long or short sleeve | `rashguard` (default) | 0 (short sleeves: `human_rash_short`, same UVs) | `inputs/rashguard_kits/` | `godot/assets/caf/rash_kits/rash_kits.json` |
| Fight shorts | `shorts` | 1 | `inputs/trunks_kits/` | `godot/assets/caf/trunks_kits/trunks_kits.json` |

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

- `keep front|back x0 y0 x1 y1 [grow]`: the print in the rectangle keeps its
  drawn proportions (the art is longer than the garment's torso, so a logo
  comes out wider than tall without it). Put one round every logo, word and
  badge on the torso, with a few pixels of fabric round it; not on sleeves.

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
- `sleeves short` (rash guard only): marks a short-sleeve kit. The sleeve is
  cut in the game's own mesh (`human_rash_short`), so the texture comes out
  whole. Keep the long kit's points in their own file and make
  `<id>_short_points.txt` with this line; a sleeve decal must end by `along`
  ~0.62 or the hem cuts it. Template:
  `inputs/rashguard_kits/kingz_brasil_short_points.txt`.

- `sides X0 Y0 X1 Y1 TOP BOTTOM DEGREES [IMAGE]` (both garments, `src/sides.rs`): the
  front and back drawings meet edge-on at the side of the body, so a print there comes out as
  streaks. This fills the side, within DEGREES of straight out and between the heights TOP and
  BOTTOM (metres of the mesh: rash guard 0.94 to 1.55, shorts 0.65 to 1.04), with the
  patch X0 Y0 X1 Y1 of the art mirrored in tiles, or of IMAGE. Lower DEGREES when it covers a
  print of the front or back. Templates: the `open_mat_*_points.txt` of both garments.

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
(`godot/career/career_store.gd`). Each kit
entry also needs `"brand"` (a `CareerCatalog.SPONSORS` id; a new brand needs
a sponsor entry and its logo in `godot/assets/career/sponsors/<id>.png`, dark
marks listed in `DARK_LOGOS`) and `"price"` in Mat Coins. The store picture is
`godot/assets/caf/shop/<rashguard|trunks>_<id>.png`, the front view of the art:
`python3 -I .claude/skills/kit-adaptation/scripts/thumb.py ART.png OUT.png`
(left half of the art, back painted white, bounding box padded to a square,
384 px). A brand with kits shows in
the STORE by itself; `"store": true` in its sponsor entry lists it before it
has kits ("coming soon").

Add the entry to the garment's JSON (`{"id", "name", "texture"}`, plus
`"sleeves": "short"` for a short-sleeve rash guard, which turns on the body's
arms; name = the product name the operator
gives, shown on the STORE card), then import:
`godot --headless --path godot --editor --import`. No code change is needed.
With a kit on, that garment's CAF colour rows show `KIT`. Names are in
English, "Product | Brand" (operator 02/12/2026), e.g. "Slide Rash Guard |
Kingz", even when the operator gives the product name in Portuguese.

### Pairing, event uniforms and removal

For a matching sponsor set, put the shorts ID in the rash entry's optional
`"trunks"` field, e.g. `"kingz_mik_onca"` pairs with `"kingz_mik_roots"`.
RivalSponsors checks that both garments belong to the same brand and are on sale.
Absent or retired pairs use the existing name match and rotation. Player purchases stay separate.
Keep IDs stable. Append entries for compatibility with older deals saved as indices.
Before removing a piece, search for its ID in both manifests, CafStandardUniform and
the tests. Exercise a saved deal and a player who owns the piece.

For an EventKits uniform set `event` and `corner` on the two garments for each corner.
Verify both athletes wear them only at the intended event and that the STORE excludes them.
Run `./tools/godot_test run_sponsor_kit_tests`. If a neck clips through several
textures on the same athlete, check the roster-athlete workflow before changing the art.

## 7. Check in game

Follow AGENTS.md for 3D appearance checks on Windows. Ask before running
`shot_kits.gd` from this skill's scripts with `-- <scratch> RASH_ID:TRUNKS_ID ...`.

One picture per pair, `<scratch>/RASH__TRUNKS.png`, with five angles (front,
45°, side, back, other side); several pairs in one run. Read them, then copy the shots the operator
should see to `/mnt/c/Users/rodrigosimon/Downloads` (they ask for prints there).
Before capturing, check Windows has free RAM (VkResult -2 = out of memory).
Re-import after every rebuilt texture (`godot --headless --path godot
--editor --import`): the game reads the imported copy, so a capture without
it shows the previous texture (02/12/2026: three "fixes" looked identical).

## 8. Tests and commit

`./tools/test` (Python, cargo, Godot). Add the new kit to
`godot/tests/run_caf_tests.gd` only if it changes behaviour; the catalog
tests take the first kit. Only when publication was requested, commit the kit's files (art, points, texture +
`.import`, JSON) — the working tree often has unrelated career work;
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
  Kore V2, MI-K and Slide points files.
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
- The first ten of each division wear their sponsor's kits (`RivalSponsors`), and a
  UFC BJJ card dresses both fighters (`EventKits`); the others use the Open Mat uniform.
- The store picture must show the whole garment: look at it before importing (30/12/2026: the
  eight of Open Mat came out as a corner of the art).
