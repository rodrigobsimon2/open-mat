//! Where a technique leaves from and where it ends: the waiting pair its first and last frames look like.
//!
//! The game's own table of positions was not found in the bundles, so this reads it off the poses. A
//! pair may be anywhere on the mat, so two poses are compared after the best slide and turn on it.

use ant_bank::body::{Body, Pose};
use anyhow::{anyhow, Result};
use glam::{DQuat, DVec3};
use serde_json::Value;

/// What says a position: hips, chest, head, elbows, hands, knees and feet.
const MARKS: [&str; 11] = [
    "Bip", "Bip Spine2", "Bip Head", "Bip L Forearm", "Bip R Forearm", "Bip L Hand", "Bip R Hand", "Bip L Calf", "Bip R Calf", "Bip L Foot", "Bip R Foot",
];
/// Every how many frames a wait is compared.
const WAIT_STEP: usize = 10;

/// The marks of both fighters in one frame, the first fighter's before the second's.
pub type Marks = Vec<DVec3>;

/// A clip of `<output>.json` and `.f32` (ant_bank::pairs), as marks.
pub struct Played {
    pub name: String,
    pub frames: Vec<Marks>,
}

/// The wait a frame looks like. `swapped`: the first fighter of the clip is the second of the wait.
#[derive(Debug, Clone, PartialEq)]
pub struct Likeness {
    pub wait: String,
    pub swapped: bool,
    pub gap: f64,
}

/// Root mean square distance between two poses of a pair, wherever each is on the mat.
pub fn gap(one: &[DVec3], two: &[DVec3]) -> f64 {
    let centre = |marks: &[DVec3]| marks.iter().sum::<DVec3>() * DVec3::new(1.0, 0.0, 1.0) / marks.len() as f64;
    let (here, there) = (centre(one), centre(two));
    let sides = || one.iter().zip(two).map(|(a, b)| (*a - here, *b - there));
    let (across, along) = sides().fold((0.0, 0.0), |sum, (a, b)| (sum.0 + a.z * b.x - a.x * b.z, sum.1 + a.x * b.x + a.z * b.z));
    let turn = DQuat::from_rotation_y(f64::atan2(across, along));
    (sides().map(|(a, b)| (turn * a - b).length_squared()).sum::<f64>() / one.len() as f64).sqrt()
}

fn other_way(marks: &[DVec3]) -> Marks {
    let half = marks.len() / 2;
    [&marks[half..], &marks[..half]].concat()
}

/// The closest frame of each wait, the likest wait first.
pub fn likest(marks: &[DVec3], waits: &[Played]) -> Vec<Likeness> {
    let turned = other_way(marks);
    let closest = |wait: &Played, marks: &[DVec3]| wait.frames.iter().step_by(WAIT_STEP).map(|frame| gap(marks, frame)).fold(f64::INFINITY, f64::min);
    let mut found: Vec<Likeness> = waits
        .iter()
        .flat_map(|wait| [(false, marks), (true, turned.as_slice())].map(|(swapped, marks)| Likeness { wait: wait.name.clone(), swapped, gap: closest(wait, marks) }))
        .collect();
    found.sort_by(|a, b| a.gap.total_cmp(&b.gap));
    found
}

/// The first likeness that is another position or the other side of the same one.
pub fn runner_up(found: &[Likeness]) -> Option<&Likeness> {
    let place = |one: &Likeness| (one.wait.chars().next(), one.swapped);
    found.iter().find(|other| place(other) != place(&found[0]))
}

/// A frame of the `.f32`: the place of "Bip" and the turn of each of `bones`.
pub fn pose(rest: &Pose, bones: &[usize], numbers: &[f32]) -> Pose {
    let mut pose = rest.clone();
    pose.root = DVec3::new(numbers[0].into(), numbers[1].into(), numbers[2].into());
    for (bone, turn) in bones.iter().zip(numbers[3..].chunks_exact(4)) {
        pose.turns[*bone] = DQuat::from_xyzw(turn[0].into(), turn[1].into(), turn[2].into(), turn[3].into()).normalize();
    }
    pose
}

/// Reads the pairs written by `unity_clips pairs`. Example: read(&body, "analysis/cache/bejj/pairs")
pub fn read(body: &Body, pairs: &str) -> Result<Vec<Played>> {
    let index: Value = serde_json::from_slice(&std::fs::read(format!("{pairs}.json"))?)?;
    let numbers: Vec<f32> = std::fs::read(format!("{pairs}.f32"))?.chunks_exact(4).map(|four| f32::from_le_bytes([four[0], four[1], four[2], four[3]])).collect();
    let rows = |name: &str| index[name].as_array().ok_or(anyhow!("{pairs}.json has no list \"{name}\""));
    let bones: Vec<usize> = rows("bones")?.iter().map(|bone| body.find(bone.as_str().unwrap_or_default())).collect();
    let marks = MARKS.map(|mark| body.find(mark));
    let (rest, stride) = (body.rest(), 3 + bones.len() * 4);
    let seen = |at: usize| -> Marks {
        let places = body.places(&pose(&rest, &bones, &numbers[at..at + stride]));
        marks.iter().map(|mark| places[*mark].at).collect()
    };
    let played = |clip: &Value| {
        let (first, frames) = (clip["first"].as_u64().unwrap_or(0) as usize, clip["frames"].as_u64().unwrap_or(0) as usize);
        let both = |frame: usize| [seen(first + frame * stride), seen(first + (frames + frame) * stride)].concat();
        Played { name: clip["name"].as_str().unwrap_or_default().to_string(), frames: (0..frames).map(both).collect() }
    };
    Ok(rows("clips")?.iter().map(played).collect())
}

#[cfg(test)]
mod tests {
    use super::*;

    fn wait(name: &str, marks: Marks) -> Played {
        Played { name: name.into(), frames: vec![marks] }
    }

    fn pair() -> Marks {
        vec![DVec3::new(0.0, 1.0, 0.0), DVec3::new(0.3, 0.2, 0.1), DVec3::new(1.0, 0.1, 0.0), DVec3::new(1.4, 0.1, 0.6)]
    }

    #[test]
    fn a_pose_is_the_same_anywhere_on_the_mat() {
        let turn = DQuat::from_rotation_y(2.1);
        let moved: Marks = pair().iter().map(|mark| turn * *mark + DVec3::new(3.0, 0.0, -2.0)).collect();
        assert!(gap(&pair(), &moved) < 1e-9);
        let lifted: Marks = pair().iter().map(|mark| *mark + DVec3::Y * 0.5).collect();
        assert!((gap(&pair(), &lifted) - 0.5).abs() < 1e-9);
    }

    #[test]
    fn a_fighter_may_be_the_other_one_of_the_wait() {
        let standing: Marks = pair().iter().map(|mark| *mark + DVec3::Y).collect();
        let waits = [wait("A_1", standing), wait("I_0", pair())];
        let found = likest(&other_way(&pair()), &waits);
        assert_eq!((found[0].wait.as_str(), found[0].swapped), ("I_0", true));
        assert!(found[0].gap < 1e-9);
        assert_eq!(runner_up(&found).map(|other| (other.wait.as_str(), other.swapped)), Some(("I_0", false)));
    }
}
