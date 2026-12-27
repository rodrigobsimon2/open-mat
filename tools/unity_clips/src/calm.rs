//! Takes the jumps out of what `apart` changed.
//!
//! `apart` ties what it changes in a frame to the next, and still a hand now and then goes to the other
//! side of a leg and back in two or three frames. Here the clip as BeJJ has it (`pairs`) is taken from
//! the one out of each other, and only that difference is evened out over time, only around the moments
//! where it jumps: a throw stays as quick as it was.
//!
//! How much is a balance measured on one clip in seven (27/12/2026), jumps left and mean of the deepest
//! skin inside the other body: from 5 cm on, 4 frames around, 810 -> 17 and 4.0 cm; from 8 cm on, 2
//! frames around, 284 -> 2 and 1.5 cm. The second is used: a smaller jump is over before it is seen.

use crate::links::pose;
use ant_bank::body::{Body, Pose};
use ant_bank::fit::Fitted;
use anyhow::{anyhow, bail, Result};
use glam::{DQuat, DVec3};
use rayon::prelude::*;
use serde_json::Value;

const ENDS: [&str; 6] = ["Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip Head", "Bip"];
/// A place of the difference this far from the middle of the ones STEP frames before and after is a jump.
const JUMP_M: f64 = 0.08;
const STEP: usize = 2;
/// Frames around a jump that are evened out, less and less.
const REACH: usize = 2;
/// Each round evens out over this many frames to each side.
const SPREAD: usize = 1;
const ROUNDS: usize = 4;
/// A clip that shows more skin points than this inside the other body once evened out stays as it was.
const MOST_SUNK: usize = 300;

/// A file written by ant_bank::pairs.
struct Bank {
    index: Value,
    numbers: Vec<f32>,
    bones: Vec<usize>,
}

struct Clip {
    name: String,
    looped: bool,
    first: usize,
    frames: usize,
}

/// One fighter: for each frame, how far the hips were moved and how each bone was turned.
type Change = Vec<Vec<DVec3>>;

impl Bank {
    fn read(body: &Body, path: &str) -> Result<Bank> {
        let index: Value = serde_json::from_slice(&std::fs::read(format!("{path}.json"))?)?;
        let numbers = std::fs::read(format!("{path}.f32"))?.chunks_exact(4).map(|four| f32::from_le_bytes([four[0], four[1], four[2], four[3]])).collect();
        let names = index["bones"].as_array().ok_or(anyhow!("{path}.json has no list \"bones\""))?;
        let bones = names.iter().map(|bone| body.find(bone.as_str().unwrap_or_default())).collect();
        Ok(Bank { index, numbers, bones })
    }

    fn stride(&self) -> usize {
        3 + self.bones.len() * 4
    }

    fn clips(&self) -> Vec<Clip> {
        let number = |clip: &Value, name: &str| clip[name].as_u64().unwrap_or(0) as usize;
        let clip = |row: &Value| Clip {
            name: row["name"].as_str().unwrap_or_default().to_string(),
            looped: row["loop"].as_bool().unwrap_or(false),
            first: number(row, "first"),
            frames: number(row, "frames"),
        };
        self.index["clips"].as_array().map_or(Vec::new(), |rows| rows.iter().map(clip).collect())
    }

    fn poses(&self, rest: &Pose, clip: &Clip, fighter: usize) -> Vec<Pose> {
        let from = clip.first + fighter * clip.frames * self.stride();
        self.numbers[from..from + clip.frames * self.stride()].chunks_exact(self.stride()).map(|frame| pose(rest, &self.bones, frame)).collect()
    }
}

fn difference(bones: &[usize], own: &[Pose], apart: &[Pose]) -> Change {
    let turn = |own: &Pose, apart: &Pose, bone: usize| {
        let turn = apart.turns[bone] * own.turns[bone].inverse();
        (if turn.w < 0.0 { -turn } else { turn }).to_scaled_axis()
    };
    let frame = |(own, apart): (&Pose, &Pose)| std::iter::once(apart.root - own.root).chain(bones.iter().map(|bone| turn(own, apart, *bone))).collect();
    own.iter().zip(apart).map(frame).collect()
}

fn changed(bones: &[usize], own: &[Pose], change: &Change) -> Vec<Pose> {
    let frame = |(own, change): (&Pose, &Vec<DVec3>)| {
        let mut pose = own.clone();
        pose.root += change[0];
        for (bone, turn) in bones.iter().zip(&change[1..]) {
            pose.turns[*bone] = (DQuat::from_scaled_axis(*turn) * own.turns[*bone]).normalize();
        }
        pose
    };
    own.iter().zip(change).map(frame).collect()
}

/// The frame `by` from `at`: around the end in a loop, the last one there is otherwise.
fn beside(at: usize, by: isize, frames: usize, looped: bool) -> usize {
    let to = at as isize + by;
    if looped { to.rem_euclid(frames as isize) as usize } else { to.clamp(0, frames as isize - 1) as usize }
}

/// The frames where the difference between the two clips jumps.
fn jumps(body: &Body, own: &[Pose], apart: &[Pose], looped: bool) -> Vec<usize> {
    let ends = ENDS.map(|name| body.find(name));
    let moved = |(own, apart): (&Pose, &Pose)| {
        let (own, apart) = (body.places(own), body.places(apart));
        ends.map(|end| apart[end].at - own[end].at)
    };
    let moved: Vec<[DVec3; 6]> = own.iter().zip(apart).map(moved).collect();
    let off = |at: usize| {
        let [before, after] = [-(STEP as isize), STEP as isize].map(|by| &moved[beside(at, by, moved.len(), looped)]);
        (0..ENDS.len()).map(|end| moved[at][end].distance((before[end] + after[end]) / 2.0)).fold(0.0, f64::max)
    };
    let inside = if looped { 0..moved.len() } else { STEP..moved.len().saturating_sub(STEP) };
    inside.filter(|at| off(*at) > JUMP_M).collect()
}

/// The change evened out around the `jumps`, wholly at each and less and less up to REACH frames away.
fn evened(change: &Change, jumps: &[usize], looped: bool) -> Change {
    let frames = change.len();
    let mut share = vec![0.0f64; frames];
    for (jump, by) in jumps.iter().flat_map(|jump| (-(REACH as isize)..=REACH as isize).map(move |by| (*jump, by))) {
        let at = beside(jump, by, frames, looped);
        share[at] = share[at].max(1.0 - by.unsigned_abs() as f64 / (REACH + 1) as f64);
    }
    let mean = |at: usize, part: usize| {
        let near = -(SPREAD as isize)..=SPREAD as isize;
        near.map(|by| change[beside(at, by, frames, looped)][part]).sum::<DVec3>() / (2 * SPREAD + 1) as f64
    };
    (0..frames).map(|at| (0..change[at].len()).map(|part| change[at][part].lerp(mean(at, part), share[at])).collect()).collect()
}

/// The fighter without the jumps, and how many frames had one before and after.
fn calmed(body: &Body, bones: &[usize], own: &[Pose], apart: Vec<Pose>, looped: bool) -> (Vec<Pose>, usize, usize) {
    let mut change = difference(bones, own, &apart);
    let mut found = jumps(body, own, &apart, looped);
    let (before, mut poses) = (found.len(), apart);
    for _ in 0..ROUNDS {
        if found.is_empty() {
            break;
        }
        change = evened(&change, &found, looped);
        poses = changed(bones, own, &change);
        found = jumps(body, own, &poses, looped);
    }
    (poses, before, found.len())
}

/// Writes `<output>.json` and `.f32` as `apart` has them, without the jumps it put into `pairs`.
/// Example: write(&body, "pairs", "gi_apart", "gi_calm")
pub fn write(body: &Body, pairs: &str, apart: &str, output: &str) -> Result<()> {
    let (own, mut bank) = (Bank::read(body, pairs)?, Bank::read(body, apart)?);
    if own.bones != bank.bones {
        bail!("{pairs}.json and {apart}.json list other bones");
    }
    let (rest, known) = (body.rest(), own.clips());
    let calm = |clip: &Clip| -> Result<[Vec<Pose>; 2]> {
        let source = known.iter().find(|other| other.name == clip.name && other.frames == clip.frames);
        let source = source.ok_or(anyhow!("{pairs} has no clip {} of {} frames", clip.name, clip.frames))?;
        let sides = [0, 1].map(|fighter| calmed(body, &bank.bones, &own.poses(&rest, source, fighter), bank.poses(&rest, clip, fighter), clip.looped));
        let (before, after) = (sides[0].1 + sides[1].1, sides[0].2 + sides[1].2);
        let poses = sides.map(|side| side.0);
        let sunk = ant_bank::pairs::visible(body, &poses.clone().map(|poses| Fitted { poses, ends: Vec::new() }));
        let kept = sunk.0 <= MOST_SUNK;
        println!("{}\t{before}\t{after}\t{}\t{:.1}\t{}", clip.name, sunk.0, sunk.1 * 100.0, if kept { "" } else { "left as it was" });
        Ok(if kept { poses } else { [0, 1].map(|fighter| bank.poses(&rest, clip, fighter)) })
    };
    println!("clip\tjumps before\tafter\tvisible\tdeepest cm\t");
    let clips = bank.clips();
    let poses: Vec<[Vec<Pose>; 2]> = clips.par_iter().map(calm).collect::<Result<_>>()?;
    let stride = bank.stride();
    for (clip, sides) in clips.iter().zip(&poses) {
        for (row, pose) in sides.iter().flatten().enumerate() {
            let turns = bank.bones.iter().flat_map(|bone| pose.turns[*bone].to_array());
            let numbers: Vec<f32> = pose.root.to_array().into_iter().chain(turns).map(|value| value as f32).collect();
            let at = clip.first + row * stride;
            bank.numbers[at..at + stride].copy_from_slice(&numbers);
        }
    }
    std::fs::write(format!("{output}.json"), bank.index.to_string())?;
    std::fs::write(format!("{output}.f32"), bank.numbers.iter().flat_map(|value| value.to_le_bytes()).collect::<Vec<u8>>())?;
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_loop_goes_around_and_a_clip_stops() {
        assert_eq!((beside(1, -2, 10, true), beside(1, -2, 10, false), beside(9, 2, 10, true)), (9, 0, 1));
    }

    #[test]
    fn only_what_is_near_a_jump_is_evened_out() {
        let mut change: Change = vec![vec![DVec3::ZERO]; 60];
        change[30][0] = DVec3::X;
        change[55][0] = DVec3::X;
        let even = evened(&change, &[30], false);
        assert!(even[30][0].x < 0.4 && even[29][0].x > 0.1 && even[27][0] == DVec3::ZERO);
        assert_eq!((even[55][0], even[5][0]), (DVec3::X, DVec3::ZERO));
    }
}
