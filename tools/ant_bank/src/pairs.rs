//! The paired clips: found by name, fitted, separated, measured and written for Godot.

use crate::bank::Object;
use crate::body::{Body, Pose};
use crate::dct::DctClip;
use crate::fit::{bone_pairs, Fitted, Fitter};
use crate::rig::{Joint, JointMotion, Rig};
use crate::room::Room;
use crate::separate::{Separator, ATTEMPTS};
use crate::skin::{crossing, posed};
use glam::DVec3;
use rayon::prelude::*;
use serde_json::{json, Value};

/// Endings of the first fighter's clip and of the second's.
const ENDINGS: [(&str, &str); 2] = [("_p01", "_p02"), ("_p1", "_p2")];
/// Frames of a loop repeated on each side, so that its two ends are corrected alike.
const WRAP: usize = 24;
/// Skin deeper than this inside the other body is taken as visible.
const VISIBLE_M: f64 = 0.01;
/// Hips that move this much in one frame (18 m/s) were moved, not animated.
const CUT_M: f64 = 0.3;
/// So few sunk skin points in the worst frame are not seen.
const UNSEEN: usize = 6;
const SAMPLE_EVERY: usize = 4;
/// Times a clip is solved while the skins still cross, each with the room the last one lacked.
const TRIES: usize = 8;
/// A jump the clip did not have is taken as seen from this size on.
const JOLT_M: f64 = 0.03;

/// One line of the table: the clip in the bank, what the project calls it, whether it loops.
pub struct Wanted {
    pub source: String,
    pub name: String,
    pub looped: bool,
}

pub fn name_of(asset: &Object) -> String {
    asset.text("__name").trim_end_matches(" Anim").to_string()
}

/// Reads `source<TAB>name<TAB>loop|once`; lines that start with # are comments.
pub fn wanted(table: &str, filter: &str) -> Result<Vec<Wanted>, String> {
    let row = |line: &str| -> Result<Wanted, String> {
        let cells: Vec<&str> = line.split('\t').collect();
        let [source, name, kind] = cells[..] else { return Err(format!("expected source, name and loop|once, got {line:?}")) };
        Ok(Wanted { source: source.to_lowercase(), name: name.into(), looped: kind == "loop" })
    };
    let lines = table.lines().filter(|line| !line.is_empty() && !line.starts_with('#') && line.contains(filter));
    lines.map(row).collect()
}

/// What a clip was and became, in one line of the report.
struct Report {
    before: (usize, f64),
    after: (usize, f64),
    ends_cm: f64,
    /// Largest jump of a hand, foot, head or hip from one frame to the next two, before and after.
    jumps: (f64, f64),
}

struct Converted {
    name: String,
    looped: bool,
    fighters: [Vec<Pose>; 2],
    report: Report,
}

/// Two fighters doing one thing, at 60 frames a second, whichever game they come from.
pub struct Take {
    pub name: String,
    pub looped: bool,
    pub fighters: [Vec<JointMotion>; 2],
    pub frames: usize,
}

/// The pairs of the table, read from the bank.
pub fn takes(assets: &[Object], rig: &Rig, wanted: &[Wanted]) -> Result<Vec<Take>, String> {
    let find = |name: String| assets.iter().find(|asset| name_of(asset).to_lowercase() == name);
    let read = |asset: &Object| -> Result<_, String> {
        let decoded = DctClip::read(asset)?;
        Ok((rig.motion(asset, &decoded)?, decoded.end_frame + 1))
    };
    let take = |clip: &Wanted| -> Result<Take, String> {
        let both = ENDINGS.iter().find_map(|(a, b)| find(format!("{}{a}", clip.source)).zip(find(format!("{}{b}", clip.source))));
        let (first, second) = both.ok_or(format!("expected {} for two fighters in the bank", clip.source))?;
        let (one, two) = (read(first)?, read(second)?);
        Ok(Take { name: clip.name.clone(), looped: clip.looped, fighters: [one.0, two.0], frames: one.1.min(two.1) })
    };
    wanted.par_iter().map(take).collect()
}

/// Writes every take on our skeleton; `clear` also takes the fighters out of each other.
pub fn convert(takes: &[Take], joints: &[Joint], body: &Body, clear: bool, output: &str) -> Result<(), String> {
    let fitter = Fitter::new(body, joints)?;
    println!("clip\tframes\tvisible before\tdeepest cm\tvisible after\tdeepest cm\thands and feet off cm\tjump before cm\tjump after cm");
    let clips: Vec<Converted> = takes.par_iter().map(|take| one(body, &fitter, take, clear)).inspect(tell).collect();
    write(body, &clips, output)
}

fn tell(clip: &Converted) {
    let report = &clip.report;
    println!(
        "{}\t{}\t{}\t{:.1}\t{}\t{:.1}\t{:.1}\t{:.1}\t{:.1}",
        clip.name, clip.fighters[0].len(), report.before.0, report.before.1 * 100.0, report.after.0, report.after.1 * 100.0, report.ends_cm,
        report.jumps.0 * 100.0, report.jumps.1 * 100.0
    );
}

fn one(body: &Body, fitter: &Fitter, take: &Take, clear: bool) -> Converted {
    let mut pair = [0, 1].map(|fighter: usize| fitter.fit(&take.fighters[fighter], take.frames));
    let frames = pair.iter().map(before_cut).min().unwrap_or(take.frames);
    pair.iter_mut().for_each(|fighter| fighter.poses.truncate(frames));
    pair.iter_mut().for_each(|fighter| fighter.ends.truncate(frames));
    let (before, shaken) = (visible(body, &pair), jump(body, &pair));
    let (pair, after) = if clear { apart(body, &pair, take.looped) } else { (pair, before) };
    let report = Report { before, after, ends_cm: ends_off(body, &pair) * 100.0, jumps: (shaken, jump(body, &pair)) };
    let [a, b] = pair;
    Converted { name: take.name.clone(), looped: take.looped, fighters: [a.poses, b.poses], report }
}

/// The pair out of each other, by the first try that shows nothing or else the best of them.
fn apart(body: &Body, pair: &[Fitted; 2], looped: bool) -> ([Fitted; 2], (usize, f64)) {
    let (frames, shaken) = (pair[0].poses.len(), jump(body, pair));
    let mut best: Option<([Fitted; 2], (usize, f64), f64)> = None;
    let mut room = Room::default();
    for attempt in ATTEMPTS.iter().cycle().take(TRIES) {
        let mut tried = [0, 1].map(|fighter: usize| if looped { wrapped(&pair[fighter], frames) } else { pair[fighter].clone() });
        Separator::new(body, &room).run(&mut tried, *attempt);
        if looped {
            tried = tried.map(|fighter| unwrapped(fighter, frames));
        }
        let seen = visible(body, &tried);
        let flaw = flaw(seen, jump(body, &tried) - shaken);
        room.widen(&lacking(body, &tried));
        if best.as_ref().is_none_or(|(_, _, kept)| flaw < *kept) {
            best = Some((tried, seen, flaw));
        }
        if flaw == 0.0 {
            break;
        }
    }
    best.map(|(pair, seen, _)| (pair, seen)).expect("TRIES is not zero")
}

/// How wrong a corrected clip looks: skin points in the other body by their depth in cm, and a point
/// for each mm of a jolt the correction put in.
fn flaw(seen: (usize, f64), jolt: f64) -> f64 {
    let sunk = if seen.0 > UNSEEN { seen.0 as f64 * seen.1 * 100.0 } else { 0.0 };
    sunk + if jolt > JOLT_M { (jolt - JOLT_M) * 1000.0 } else { 0.0 }
}

/// Frames until a fighter is somewhere else at once: the last frames of the get-ups put him back
/// where the original's next clip starts.
fn before_cut(fighter: &Fitted) -> usize {
    let jumps = |near: &[Pose]| near[1].root.distance(near[0].root) > CUT_M;
    fighter.poses.windows(2).position(jumps).map_or(fighter.poses.len(), |frame| frame + 1)
}

/// A loop with some of its end before it and some of its start after it.
fn wrapped(fighter: &Fitted, frames: usize) -> Fitted {
    let order: Vec<usize> = (0..frames + 2 * WRAP).map(|k| (k + frames * WRAP - WRAP) % frames).collect();
    Fitted { poses: order.iter().map(|k| fighter.poses[*k].clone()).collect(), ends: order.iter().map(|k| fighter.ends[*k]).collect() }
}

fn unwrapped(fighter: Fitted, frames: usize) -> Fitted {
    Fitted { poses: fighter.poses[WRAP..WRAP + frames].to_vec(), ends: fighter.ends[WRAP..WRAP + frames].to_vec() }
}

/// Most skin points visibly inside the other body in one frame, and the deepest of the clip.
pub fn visible(body: &Body, pair: &[Fitted; 2]) -> (usize, f64) {
    let mut worst = (0, 0.0f64);
    for frame in (0..pair[0].poses.len()).step_by(SAMPLE_EVERY) {
        let skins = [0, 1].map(|fighter: usize| posed(body, &body.places(&pair[fighter].poses[frame])));
        let sunk = [(0, 1), (1, 0)].map(|(mine, other)| crossing(&skins[mine], &skins[other], &body.skin.triangles));
        worst.0 = worst.0.max(sunk.iter().map(|side| side.deeper_than(VISIBLE_M)).sum());
        worst.1 = sunk.iter().map(|side| side.deepest()).fold(worst.1, f64::max);
    }
    worst
}

/// The room each pair of capsules lacked in the frames where skin shows inside the other body.
fn lacking(body: &Body, pair: &[Fitted; 2]) -> Room {
    let mut room = Room::default();
    for frame in (0..pair[0].poses.len()).step_by(SAMPLE_EVERY) {
        let places = [0, 1].map(|fighter: usize| body.places(&pair[fighter].poses[frame]));
        let skins = places.each_ref().map(|places| posed(body, places));
        for mine in 0..2 {
            let sunk = crossing(&skins[mine], &skins[1 - mine], &body.skin.triangles);
            if sunk.deepest() > VISIBLE_M {
                room.note(body, &places, mine, &skins[mine], &sunk);
            }
        }
    }
    room
}

/// Largest second difference of the ends of the body: a correction that pops in shows here.
fn jump(body: &Body, pair: &[Fitted; 2]) -> f64 {
    let bones = ["Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip Head", "Bip"].map(|name| body.find(name));
    let mut worst = 0.0f64;
    for fighter in pair {
        let places: Vec<[DVec3; 6]> = fighter.poses.iter().map(|pose| body.places(pose)).map(|places| bones.map(|bone| places[bone].at)).collect();
        for near in places.windows(3) {
            worst = (0..6).map(|k| (near[2][k] - 2.0 * near[1][k] + near[0][k]).length()).fold(worst, f64::max);
        }
    }
    worst
}

/// Mean distance of the hands and feet from where the clip has them.
fn ends_off(body: &Body, pair: &[Fitted; 2]) -> f64 {
    let bones = crate::fit::ENDS.map(|name| body.find(name));
    let mut off: Vec<f64> = Vec::new();
    for fighter in pair {
        for (pose, ends) in fighter.poses.iter().zip(&fighter.ends) {
            let places = body.places(pose);
            off.extend(bones.iter().zip(ends).map(|(bone, wanted): (&usize, &DVec3)| places[*bone].at.distance(*wanted)));
        }
    }
    off.iter().sum::<f64>() / off.len().max(1) as f64
}

/// `<output>.f32` has, for each fighter and frame, the place of "Bip" and the turn of each bone listed in `<output>.json`.
fn write(body: &Body, clips: &[Converted], output: &str) -> Result<(), String> {
    let mut bones: Vec<String> = bone_pairs().into_iter().map(|(_, bone)| bone).filter(|bone| bone != "Bip Pelvis").collect();
    bones.insert(0, "Bip".into());
    let indices: Vec<usize> = bones.iter().map(|bone| body.find(bone)).collect();
    let mut numbers: Vec<f32> = Vec::new();
    let mut rows: Vec<Value> = Vec::new();
    for clip in clips {
        rows.push(json!({"name": clip.name, "loop": clip.looped, "frames": clip.fighters[0].len(), "first": numbers.len()}));
        for pose in clip.fighters.iter().flatten() {
            numbers.extend(pose.root.to_array().map(|value| value as f32));
            indices.iter().for_each(|bone| numbers.extend(pose.turns[*bone].to_array().map(|value| value as f32)));
        }
    }
    let bytes: Vec<u8> = numbers.iter().flat_map(|value| value.to_le_bytes()).collect();
    let save = |path: String, bytes: &[u8]| std::fs::write(&path, bytes).map_err(|error| format!("{path}: {error}"));
    save(format!("{output}.json"), json!({"fps": 60, "bones": bones, "clips": rows}).to_string().as_bytes())?;
    save(format!("{output}.f32"), &bytes)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn reads_the_table_of_pairs() {
        let table = "# comment\nufc_idle_Guard\tUG_IDLE\tloop\nufc_trans\tUG_PASS\tonce\n";
        let rows = wanted(table, "").unwrap();
        assert_eq!((rows.len(), rows[0].source.as_str(), rows[0].looped, rows[1].looped), (2, "ufc_idle_guard", true, false));
        assert_eq!(wanted(table, "PASS").unwrap().len(), 1);
        assert!(wanted("only one cell", "").is_err());
    }

    #[test]
    fn a_flaw_is_what_would_be_seen() {
        assert_eq!(flaw((UNSEEN, 0.02), JOLT_M), 0.0);
        assert!((flaw((50, 0.02), 0.0) - 100.0).abs() < 1e-9 && (flaw((0, 0.0), JOLT_M + 0.01) - 10.0).abs() < 1e-9);
    }

    #[test]
    fn a_clip_ends_where_the_fighter_is_put_elsewhere() {
        let at = |x: f64| Pose { turns: Vec::new(), root: DVec3::new(x, 0.0, 0.0) };
        let moved = Fitted { poses: vec![at(0.0), at(0.1), at(2.7), at(2.8)], ends: vec![[DVec3::ZERO; 4]; 4] };
        assert_eq!(before_cut(&moved), 2);
    }

    #[test]
    fn a_wrapped_loop_starts_with_its_end() {
        let numbered = Fitted { poses: (0..30).map(|k| Pose { turns: Vec::new(), root: DVec3::splat(k as f64) }).collect(), ends: vec![[DVec3::ZERO; 4]; 30] };
        let wrapped = wrapped(&numbered, 30);
        assert_eq!((wrapped.poses[0].root.x, wrapped.poses[WRAP].root.x, wrapped.poses[WRAP + 30].root.x), (6.0, 0.0, 0.0));
        assert_eq!(unwrapped(wrapped, 30).poses[29].root.x, 29.0);
    }
}
