//! Takes the two bodies of a fitted clip out of each other (operator 26/12/2026: "inclusive sem
//! atravessamentos visiveis").
//!
//! The whole clip is one least-squares problem: every frame may turn the joints a little and move
//! the hips, and pays for it. Hands and feet stay where the clip has them, sunk capsules come out,
//! parts that touched keep touching, nothing goes under the mat, and what is changed in a frame is
//! tied to the next one, so no correction pops in. Solved by Gauss-Newton, from soft to hard.

use crate::body::{Body, Place, Pose};
use crate::fit::{Fitted, ENDS};
use crate::linear::{solve_chain, Square};
use crate::room::Room;
use glam::{DQuat, DVec3};

/// (bone, radians it gives easily): a turn of this size costs as much as one unit of any other residual.
const JOINTS: [(&str, f64); 19] = [
    ("Bip", 0.05), ("Bip Spine", 0.05), ("Bip Spine1", 0.05), ("Bip Spine2", 0.05), ("Bip Neck", 0.10),
    ("Bip L Clavicle", 0.06), ("Bip R Clavicle", 0.06), ("Bip L UpperArm", 0.20), ("Bip R UpperArm", 0.20),
    ("Bip L Forearm", 0.20), ("Bip R Forearm", 0.20), ("Bip L Hand", 0.15), ("Bip R Hand", 0.15),
    ("Bip L Thigh", 0.15), ("Bip R Thigh", 0.15), ("Bip L Calf", 0.15), ("Bip R Calf", 0.15),
    ("Bip L Foot", 0.12), ("Bip R Foot", 0.12),
];
const HIPS_M: f64 = 0.03;
/// Share of the sizes above that a correction may change from one frame to the next.
const PER_FRAME: f64 = 0.12;
/// The correction is smooth: it is solved at 30 a second and the frames between follow a curve.
const KEY_EVERY: usize = 2;
const END_M: f64 = 0.02;
const CONTACT_M: f64 = 0.002;
const TOUCH_M: f64 = 0.012;
const MAT_M: f64 = 0.004;
/// Skin gives this much in a pressed contact, and this much on the mat.
const PRESS_M: f64 = 0.004;
const MAT_GIVE_M: f64 = 0.01;
/// A limb of a fighter against himself: the capsules of folded joints always meet a little.
const OWN_PRESS_M: f64 = 0.012;
/// Parts nearer than this in the clip are touching, and stay so.
const NEAR_M: f64 = 0.012;
/// How far parts that touched are looked for, to bring them back.
const TOUCH_REACH_M: f64 = 0.10;
const REACH_STEPS: usize = 4;
const CONTACT_STEPS: usize = 24;
/// The contacts are at their hardest after 1/RAMP of the steps.
const RAMP: f64 = 1.3;
const SOFT_CONTACT_M: f64 = 0.015;
/// Ways to solve a clip, tried in turn while the skins still cross: they settle differently.
pub const ATTEMPTS: [Attempt; 4] = [
    Attempt { still: 0.02, stride: 0.8 }, Attempt { still: 0.05, stride: 0.5 },
    Attempt { still: 0.01, stride: 0.8 }, Attempt { still: 0.10, stride: 0.6 },
];
/// Limb of each simulated part (RagdollShapes.PART_BONES): arms 0 and 1, legs 2 and 3, trunk 4.
const LIMB: [usize; 27] = [4, 4, 2, 3, 2, 3, 2, 3, 2, 3, 4, 4, 4, 4, 4, 4, 4, 0, 1, 0, 1, 0, 1, 2, 3, 0, 1];
/// Upper arms and thighs: they meet the trunk of their own fighter at the joint.
const LIMB_ROOTS: [usize; 4] = [2, 3, 17, 18];

/// How hard contacts push and how fast a correction may change. It starts soft and nearly still in
/// time, so that the whole clip agrees on which way each limb goes, and only then gets exact.
struct Firmness {
    contact: f64,
    per_frame: f64,
}

#[derive(Clone, Copy)]
pub struct Attempt {
    /// Share of PER_FRAME's units a correction may change per frame at the start.
    still: f64,
    /// Share of each Gauss-Newton step that is taken.
    stride: f64,
}

impl Firmness {
    fn at(share: f64, attempt: Attempt) -> Firmness {
        let between = |from: f64, to: f64| from * (to / from).powf(share);
        Firmness { contact: between(SOFT_CONTACT_M, CONTACT_M), per_frame: between(attempt.still, PER_FRAME) }
    }
}

struct Joint {
    bone: usize,
    column: usize,
    ease: f64,
}

/// The unknowns of one frame: for each fighter the hips' move, then three numbers per joint.
struct Layout {
    joints: Vec<Joint>,
    /// Joints that carry each bone, itself included.
    above: Vec<Vec<usize>>,
    per_fighter: usize,
    ends: [usize; 4],
}

/// Two capsules, the first of fighter `one` and the second of fighter `two`.
#[derive(Clone, Copy)]
pub struct Contact {
    pub one: usize,
    pub two: usize,
    pub parts: (usize, usize),
    /// Which capsules of the body.
    pub capsules: (usize, usize),
    bones: (usize, usize),
    /// Negative when they are inside each other.
    pub gap: f64,
    /// From the second towards the first.
    normal: DVec3,
    points: (DVec3, DVec3),
}

/// What moves a value along a frame's unknowns, and how strongly it is held.
struct Pull {
    row: Vec<(usize, f64)>,
    miss: f64,
    size: f64,
}

impl Layout {
    fn new(body: &Body) -> Layout {
        let joint = |(index, (name, ease)): (usize, &(&str, f64))| Joint { bone: body.find(name), column: 3 + 3 * index, ease: *ease };
        let joints: Vec<Joint> = JOINTS.iter().enumerate().map(joint).collect();
        let mut above: Vec<Vec<usize>> = Vec::new();
        for (index, bone) in body.bones.iter().enumerate() {
            let mut carried = bone.parent.map_or(Vec::new(), |parent| above[parent].clone());
            carried.extend(joints.iter().position(|joint| joint.bone == index));
            above.push(carried);
        }
        Layout { per_fighter: 3 + 3 * joints.len(), joints, above, ends: ENDS.map(|name| body.find(name)) }
    }

    fn size(&self) -> usize {
        2 * self.per_fighter
    }

    /// The size a change of each unknown is measured against.
    fn eases(&self) -> Vec<f64> {
        let one = [HIPS_M; 3].into_iter().chain(self.joints.iter().flat_map(|joint| [joint.ease; 3]));
        let one: Vec<f64> = one.collect();
        [one.clone(), one].concat()
    }

    /// How a point carried by `bone` moves along `axis` with each unknown of its fighter.
    fn row(&self, body: &Body, places: &[Place], fighter: usize, bone: usize, point: DVec3, axis: DVec3, row: &mut Vec<(usize, f64)>) {
        let first = fighter * self.per_fighter;
        row.extend(axis.to_array().iter().enumerate().map(|(k, value)| (first + k, *value)));
        for joint in self.above[bone].iter().map(|index| &self.joints[*index]) {
            let around = (point - places[joint.bone].at).cross(axis);
            let parent = body.bones[joint.bone].parent.map_or(DQuat::IDENTITY, |parent| places[parent].turn);
            let local = parent.inverse() * around;
            row.extend(local.to_array().iter().enumerate().map(|(k, value)| (first + joint.column + k, *value)));
        }
    }
}

/// Closest points of two segments.
fn closest(a: (DVec3, DVec3), b: (DVec3, DVec3)) -> (DVec3, DVec3) {
    let (u, v, w) = (a.1 - a.0, b.1 - b.0, a.0 - b.0);
    let (uu, uv, vv, uw, vw) = (u.dot(u), u.dot(v), v.dot(v), u.dot(w), v.dot(w));
    let across = uu * vv - uv * uv;
    let mut s = if across > 1e-12 { ((uv * vw - vv * uw) / across).clamp(0.0, 1.0) } else { 0.0 };
    let t = if vv > 1e-12 { ((uv * s + vw) / vv).clamp(0.0, 1.0) } else { 0.0 };
    if uu > 1e-12 {
        s = ((uv * t - uw) / uu).clamp(0.0, 1.0);
    }
    (a.0 + u * s, b.0 + v * t)
}

/// Whether two parts of one fighter can cross in a visible way (neighbours always overlap).
fn own_pair(one: usize, two: usize) -> bool {
    let (first, second) = (LIMB[one], LIMB[two]);
    if first == second || (LIMB_ROOTS.contains(&one) && LIMB_ROOTS.contains(&two)) {
        return false;
    }
    !((first == 4 && LIMB_ROOTS.contains(&two)) || (second == 4 && LIMB_ROOTS.contains(&one)))
}

/// Every pair of capsules nearer than `reach` once they have their `room`, between the fighters and of each with himself.
pub fn contacts(body: &Body, places: &[Vec<Place>; 2], reach: f64, room: &Room) -> Vec<Contact> {
    let placed = |fighter: usize| -> Vec<(DVec3, DVec3)> {
        body.capsules.iter().map(|c| (places[fighter][c.bone].point(c.from), places[fighter][c.bone].point(c.to))).collect()
    };
    let lines = [placed(0), placed(1)];
    let mut found = Vec::new();
    for (one, two) in [(0, 1), (0, 0), (1, 1)] {
        for (i, a) in body.capsules.iter().enumerate() {
            let start = if one == two { i + 1 } else { 0 };
            for (j, b) in body.capsules.iter().enumerate().skip(start) {
                if one == two && !own_pair(a.part, b.part) {
                    continue;
                }
                let points = closest(lines[one][i], lines[two][j]);
                let apart = points.0 - points.1;
                let extra = if one == two { 0.0 } else { room.between(i, j) };
                let gap = apart.length() - a.radius - b.radius - extra;
                if gap < reach {
                    let normal = apart.normalize_or(DVec3::Y);
                    found.push(Contact { one, two, parts: (a.part, b.part), capsules: (i, j), bones: (a.bone, b.bone), gap, normal, points });
                }
            }
        }
    }
    found
}

pub struct Separator<'a> {
    body: &'a Body,
    layout: Layout,
    room: &'a Room,
}

impl<'a> Separator<'a> {
    pub fn new(body: &'a Body, room: &'a Room) -> Separator<'a> {
        Separator { body, layout: Layout::new(body), room }
    }

    /// Corrects both fighters in place. The correction is solved at every KEY_EVERY-th frame.
    pub fn run(&self, pair: &mut [Fitted; 2], attempt: Attempt) {
        let frames = pair[0].poses.len().min(pair[1].poses.len());
        let keys: Vec<usize> = (0..frames).step_by(KEY_EVERY).chain((frames > 1).then_some(frames - 1)).collect();
        let keys: Vec<usize> = keys.iter().copied().enumerate().filter(|(at, key)| *at == 0 || keys[at - 1] != *key).map(|(_, key)| key).collect();
        let mut coarse = [0, 1].map(|fighter: usize| Fitted {
            poses: keys.iter().map(|key| pair[fighter].poses[*key].clone()).collect(),
            ends: keys.iter().map(|key| pair[fighter].ends[*key]).collect(),
        });
        let change = self.changes(&mut coarse, attempt);
        let authored = [pair[0].poses.clone(), pair[1].poses.clone()];
        let every: Vec<Vec<f64>> = (0..frames).map(|frame| between(&change, &keys, frame)).collect();
        self.write(&authored, &every, pair);
    }

    fn changes(&self, pair: &mut [Fitted; 2], attempt: Attempt) -> Vec<Vec<f64>> {
        let frames = pair[0].poses.len();
        let authored: [Vec<Pose>; 2] = [pair[0].poses.clone(), pair[1].poses.clone()];
        let mut change = vec![vec![0.0; self.layout.size()]; frames];
        let mut touching: Vec<Vec<(usize, usize)>> = vec![Vec::new(); frames];
        for step in 0..REACH_STEPS + CONTACT_STEPS {
            if step == REACH_STEPS {
                touching = (0..frames).map(|frame| self.touching(pair, frame)).collect();
            }
            let held = |frame: usize| (step >= REACH_STEPS).then_some(touching[frame].as_slice());
            let done = step.saturating_sub(REACH_STEPS) as f64 / CONTACT_STEPS as f64;
            let firm = Firmness::at((done * RAMP).min(1.0), attempt);
            let moves = self.solve(&change, (0..frames).map(|frame| self.pulls(pair, frame, held(frame), firm.contact)).collect(), firm.per_frame);
            for (total, step) in change.iter_mut().zip(&moves) {
                total.iter_mut().zip(step).for_each(|(sum, value)| *sum += value * attempt.stride);
            }
            self.write(&authored, &change, pair);
        }
        change
    }

    fn places(&self, pair: &[Fitted; 2], frame: usize) -> [Vec<Place>; 2] {
        [self.body.places(&pair[0].poses[frame]), self.body.places(&pair[1].poses[frame])]
    }

    /// Parts of the two fighters that meet in the clip.
    fn touching(&self, pair: &[Fitted; 2], frame: usize) -> Vec<(usize, usize)> {
        let near = contacts(self.body, &self.places(pair, frame), NEAR_M, self.room);
        let mut parts: Vec<(usize, usize)> = near.iter().filter(|contact| contact.one != contact.two).map(|contact| contact.parts).collect();
        parts.sort_unstable();
        parts.dedup();
        parts
    }

    fn pulls(&self, pair: &[Fitted; 2], frame: usize, touching: Option<&[(usize, usize)]>, firm: f64) -> Vec<Pull> {
        let places = self.places(pair, frame);
        let mut pulls = Vec::new();
        for fighter in 0..2 {
            self.pull_ends(&places[fighter], &pair[fighter].ends[frame], fighter, &mut pulls);
            self.pull_from_mat(&places[fighter], fighter, &mut pulls);
        }
        if let Some(touching) = touching {
            self.pull_apart(&places, touching, firm, &mut pulls);
        }
        pulls
    }

    fn pull_ends(&self, places: &[Place], wanted: &[DVec3; 4], fighter: usize, pulls: &mut Vec<Pull>) {
        for (bone, target) in self.layout.ends.iter().zip(wanted) {
            for axis in DVec3::AXES {
                let mut row = Vec::new();
                self.layout.row(self.body, places, fighter, *bone, places[*bone].at, axis, &mut row);
                pulls.push(Pull { row, miss: (places[*bone].at - *target).dot(axis), size: END_M });
            }
        }
    }

    fn pull_from_mat(&self, places: &[Place], fighter: usize, pulls: &mut Vec<Pull>) {
        for capsule in &self.body.capsules {
            for local in [capsule.from, capsule.to] {
                let point = places[capsule.bone].point(local);
                let above = point.y - capsule.radius + MAT_GIVE_M;
                if above < 0.0 {
                    let mut row = Vec::new();
                    self.layout.row(self.body, places, fighter, capsule.bone, point, DVec3::Y, &mut row);
                    pulls.push(Pull { row, miss: above, size: MAT_M });
                }
            }
        }
    }

    fn pull_apart(&self, places: &[Vec<Place>; 2], touching: &[(usize, usize)], firm: f64, pulls: &mut Vec<Pull>) {
        let near = contacts(self.body, places, TOUCH_REACH_M, self.room);
        for contact in &near {
            let press = if contact.one == contact.two { OWN_PRESS_M } else { PRESS_M };
            if contact.gap < -press {
                pulls.push(self.pull(places, contact, contact.gap + press, firm));
            }
        }
        for parts in touching {
            let same = near.iter().filter(|contact| contact.one != contact.two && contact.parts == *parts);
            if let Some(nearest) = same.min_by(|a, b| a.gap.total_cmp(&b.gap)).filter(|contact| contact.gap > 0.0) {
                pulls.push(self.pull(places, nearest, nearest.gap, TOUCH_M));
            }
        }
    }

    fn pull(&self, places: &[Vec<Place>; 2], contact: &Contact, miss: f64, size: f64) -> Pull {
        let mut row = Vec::new();
        self.layout.row(self.body, &places[contact.one], contact.one, contact.bones.0, contact.points.0, contact.normal, &mut row);
        self.layout.row(self.body, &places[contact.two], contact.two, contact.bones.1, contact.points.1, -contact.normal, &mut row);
        Pull { row: merged(row), miss, size }
    }

    fn solve(&self, change: &[Vec<f64>], pulls: Vec<Vec<Pull>>, per_frame: f64) -> Vec<Vec<f64>> {
        let eases = self.layout.eases();
        let rest: Vec<f64> = eases.iter().map(|ease| 1.0 / (ease * ease)).collect();
        let tie: Vec<f64> = rest.iter().map(|weight| weight / (per_frame * KEY_EVERY as f64).powi(2)).collect();
        let (mut blocks, mut right) = (Vec::with_capacity(pulls.len()), Vec::with_capacity(pulls.len()));
        for (frame, pulls) in pulls.iter().enumerate() {
            let mut block = Square::zero(eases.len());
            let mut target: Vec<f64> = change[frame].iter().zip(&rest).map(|(value, weight)| -value * weight).collect();
            let near = [frame.checked_sub(1), Some(frame + 1).filter(|next| *next < change.len())];
            for column in 0..eases.len() {
                block.add_diagonal(column, rest[column]);
                for other in near.iter().flatten() {
                    block.add_diagonal(column, tie[column]);
                    target[column] -= tie[column] * (change[frame][column] - change[*other][column]);
                }
            }
            for pull in pulls {
                let weight = 1.0 / (pull.size * pull.size);
                block.add_outer(&pull.row, weight);
                pull.row.iter().for_each(|(column, value)| target[*column] -= weight * pull.miss * value);
            }
            blocks.push(block);
            right.push(target);
        }
        solve_chain(blocks, &right, &tie)
    }

    /// The authored poses with the changes on them.
    fn write(&self, authored: &[Vec<Pose>; 2], change: &[Vec<f64>], pair: &mut [Fitted; 2]) {
        for fighter in 0..2 {
            let first = fighter * self.layout.per_fighter;
            for (frame, change) in change.iter().enumerate() {
                let (base, pose) = (&authored[fighter][frame], &mut pair[fighter].poses[frame]);
                pose.root = base.root + DVec3::from_slice(&change[first..]);
                for joint in &self.layout.joints {
                    let turn = DQuat::from_scaled_axis(DVec3::from_slice(&change[first + joint.column..]));
                    pose.turns[joint.bone] = (turn * base.turns[joint.bone]).normalize();
                }
            }
        }
    }
}

/// The change at a frame between the solved ones (Catmull-Rom, so its speed has no corners).
fn between(change: &[Vec<f64>], keys: &[usize], frame: usize) -> Vec<f64> {
    let next = keys.partition_point(|key| *key < frame).min(keys.len() - 1);
    if keys[next] == frame || next == 0 {
        return change[next].clone();
    }
    let t = (frame - keys[next - 1]) as f64 / (keys[next] - keys[next - 1]) as f64;
    let near = [next.saturating_sub(2), next - 1, next, (next + 1).min(keys.len() - 1)].map(|key| &change[key]);
    let curve = |k: usize| {
        let [a, b, c, d] = near.map(|values| values[k]);
        b + 0.5 * t * (c - a + t * (2.0 * a - 5.0 * b + 4.0 * c - d + t * (3.0 * (b - c) + d - a)))
    };
    (0..change[next].len()).map(curve).collect()
}

/// Adds up the entries of the same column (a contact of a fighter with himself names some twice).
fn merged(mut row: Vec<(usize, f64)>) -> Vec<(usize, f64)> {
    row.sort_unstable_by_key(|(column, _)| *column);
    row.dedup_by(|next, kept| {
        let same = next.0 == kept.0;
        if same {
            kept.1 += next.1;
        }
        same
    });
    row
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn finds_the_closest_points_of_crossing_lines() {
        let (a, b) = closest((DVec3::NEG_X, DVec3::X), (DVec3::new(0.0, 0.2, -1.0), DVec3::new(0.0, 0.2, 1.0)));
        assert!(a.distance(DVec3::ZERO) < 1e-9 && b.distance(DVec3::new(0.0, 0.2, 0.0)) < 1e-9);
    }

    #[test]
    fn neighbours_of_one_body_do_not_count() {
        assert!(!own_pair(17, 12), "an upper arm meets the chest at the shoulder");
        assert!(!own_pair(4, 6), "a calf and its foot are one limb");
        assert!(own_pair(21, 22) && own_pair(6, 5) && own_pair(21, 14));
    }

    #[test]
    fn frames_between_keys_follow_a_curve() {
        let change: Vec<Vec<f64>> = (0..4).map(|k| vec![2.0 * k as f64]).collect();
        assert_eq!(between(&change, &[0, 2, 4, 6], 3), vec![3.0]);
        assert_eq!(between(&change, &[0, 2, 4, 6], 4), vec![4.0]);
    }

    #[test]
    fn adds_up_the_same_column() {
        assert_eq!(merged(vec![(2, 1.0), (0, 1.0), (2, 0.5)]), vec![(0, 1.0), (2, 1.5)]);
    }
}
