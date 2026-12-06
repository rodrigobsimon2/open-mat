# Original action list / position change — transcription

Date: 2026-12-06

## Source
The game's own menus (UFC Undisputed 3, Xbox 360; title/legal screens name THQ / Yuke's, 2012),
read from 138 screenshots (1100 px wide) recorded while the operator navigated Tutorial -> Practice
and the practice pause menu. Images: `scratchpad/rec/00002.png` .. `00585.png` (session scratchpad,
not in the repo). Transcribed by reading each image; nothing here comes from static analysis.

## What the recording contains
| Images | Screen |
|---|---|
| 00002-00014 | legal/splash, transition |
| 00016-00019 | MAIN MENU: EXHIBITION, GAME MODE, Xbox LIVE (locked), CUSTOM, SHOP, GAME PROGRESS, TUTORIAL (-> PRACTICE, TUTORIAL GUIDE), OPTIONS |
| 00020-00022, 00037-00062 | loading / transitions |
| 00023-00030 | SELECT RULESET (UFC / PRIDE), fade to match options |
| 00068, 00459 | PAUSE MENU, POSITION CHANGE, tab STANDING |
| 00069-00223, 00484 | PAUSE MENU, POSITION CHANGE, tab CLINCH |
| 00224-00471, 00485-00585 | PAUSE MENU, POSITION CHANGE, tab GROUND |

## Coverage
- `positions.json`: COMPLETE for all three tabs. 36 position names: STANDING 2, CLINCH 14, GROUND 20.
  End of list confirmed by scroll bar at bottom: CLINCH `00220.png` (Single Leg Clinch Cage last),
  GROUND `00464.png` / `00564.png` (Up/Down Nearer last). STANDING fits on one page (`00459.png`).
- `action_list.json`: EMPTY. **No ACTION LIST screen appears in any of the 138 images**, so no
  LEVEL / SKILL NAME / COMMAND row, no "n/86" header, no fighter name and no category was observed.
  All 86 positions' action lists are missing. A new capture of the ACTION LIST pause-menu entry is needed.

## Observations (positions)
- TYPE has two pips; first pip = OFFENSE (clinch) or TOP (ground), second = DEFENSE / BOTTOM.
- Rows with no pips (single fixed type, no arrows when selected):
  - STANDING: both rows, OFFENSE (`00459.png`).
  - CLINCH: Single Collar Tie and Over/Under Hook, OFFENSE only (`00221.png`); their Cage variants do have both.
  - GROUND: Crucifix is BOTTOM only (`00417.png`, `00466.png`); Back Mount Face Up Body Triangle is TOP only (`00488.png`, `00531.png`).
- Double Leg Clinch Cage and Single Leg Clinch Cage exist only as cage clinch positions (`00220.png`).
- Counting name x type combinations gives 2 + 26 + 38 = 66, not 86. Inference only: the action list's
  86 probably also counts states not selectable here. Unverified.
- DEFENSE option was seen directly (toggled) for Muay Thai Clinch, Double Underhook, Body Lock, Back Clinch;
  for the other two-pip clinch rows the second option is inferred from the pips.
  BOTTOM was seen directly for every two-pip ground row except Open Guard Cage, Half Guard Clinch, Half Guard Cage (inferred from pips).

## Ticker tips visible at the bottom of the pause menu (partial, scrolling text)
- "Initiate a Submission by pressing (RS click). Watch your opponent's reactions for openings. If you land a clean strike, you could possi..." (`00217.png`-`00227.png`)
- "Press (RS) on the ground to catch your opponent's punch and start a Submission!" (`00508.png`, `00509.png`)
- "Finish your submission by overlapping your opponent's bar until he submits!" (`00520.png`)
- "...defend against submissions by avoiding being overlapped by your opponent's ba..." (`00425.png`)
- "Use Minor and Major transitions on the right stick to improve your position in clinche..." (`00583.png`-`00585.png`)
- "Use the left stick in dominant ground positions to posture up and throw harder strikes" (`00530.png`-`00532.png`)
- "Use the left stick in down-posture ground positions to move the fight towar..." (`00376.png`)
- "...can release your opponent from dominant positions like Open Guard Up or th..." (`00331.png`)
- "Execute a Takedown by holding the left trigger and pushing the right stick towa..." (`00563.png`)
- "Ensure your Takedown success by rotating the right stick during the shoot!" (`00347.png`)
- "When your opponent shoots for a Takedown fight against it by rotating the right stick." (`00459.png`-`00463.png`)
- "Guard against a Takedown or Clinch attempt by holding away from your oppone..." (`00400.png`)
- "Clinch up with your opponent by pushing the right stick towards them." (`00436.png`)
- "When Striking, use the right stick to grab your opponent's punches and kicks." (`00233.png`)
- "Both players can throw knockout punches in the Single Collar Tie Clinch." (`00409.png`)

## Ambiguous glyphs
None transcribed: no command glyphs appear in this recording. The only glyphs are LB/RB tab markers,
A/B/START prompts, and small (RS)/(LS) stick icons inside ticker text.

## Limitations
- Loading screens 00021, 00039, 00045, 00046, 00052, 00058, 00059 were viewed once; their content
  (no menu data) was not re-checked in the second reading pass.
- Nothing about what follows a failed submission, sweeps/reversals/escapes, half-guard transitions or
  single-leg takedown commands is shown in these images.
