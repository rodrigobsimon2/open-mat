//! Room between two capsules beyond their surfaces. The drawn skin stands out of the capsules by an
//! amount that depends on the pose, so a pair apart by its capsules can still show one body inside
//! the other: the room is learned from the skin points that did.

use crate::body::{Body, Capsule, Place};
use crate::skin::Crossing;
use glam::DVec3;
use std::collections::HashMap;

/// Added to what was seen, so that the next try clears it.
const SPARE_M: f64 = 0.002;
const MOST_M: f64 = 0.05;

/// Keyed by the capsule of the first fighter and the capsule of the second.
#[derive(Debug, Clone, Default)]
pub struct Room(HashMap<(usize, usize), f64>);

impl Room {
    pub fn between(&self, one: usize, two: usize) -> f64 {
        self.0.get(&(one, two)).copied().unwrap_or(0.0)
    }

    /// Widens the room by the deepest point each pair of capsules let through.
    pub fn widen(&mut self, seen: &Room) {
        for (pair, depth) in &seen.0 {
            let room = self.0.entry(*pair).or_default();
            *room = (*room + depth + SPARE_M).min(MOST_M);
        }
    }

    /// Notes the points of `mine` (fighter 0 or 1) inside the other body in one frame.
    pub fn note(&mut self, body: &Body, places: &[Vec<Place>; 2], mine: usize, skin: &[DVec3], sunk: &Crossing) {
        for (point, depth) in &sunk.inside {
            let own = nearest(body, &places[mine], skin[*point]);
            let other = nearest(body, &places[1 - mine], skin[*point]);
            let pair = if mine == 0 { (own, other) } else { (other, own) };
            let deepest = self.0.entry(pair).or_default();
            *deepest = deepest.max(*depth);
        }
    }
}

/// The capsule whose surface is nearest to a point (or that holds it the deepest).
fn nearest(body: &Body, places: &[Place], point: DVec3) -> usize {
    let gap = |capsule: &Capsule| -> f64 {
        let (from, to) = (places[capsule.bone].point(capsule.from), places[capsule.bone].point(capsule.to));
        let along = to - from;
        let share = if along.length_squared() > 1e-12 { ((point - from).dot(along) / along.length_squared()).clamp(0.0, 1.0) } else { 0.0 };
        point.distance(from + along * share) - capsule.radius
    };
    let gaps: Vec<f64> = body.capsules.iter().map(gap).collect();
    (0..gaps.len()).min_by(|a, b| gaps[*a].total_cmp(&gaps[*b])).expect("the body has capsules")
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::body::{Bone, Skin};
    use glam::DQuat;

    fn two_capsules() -> Body {
        let bone = Bone { name: "Bip".into(), parent: None, rotation: DQuat::IDENTITY, translation: DVec3::ZERO };
        let capsule = |x: f64| Capsule { part: 0, bone: 0, from: DVec3::new(x, 0.0, 0.0), to: DVec3::new(x, 1.0, 0.0), radius: 0.1 };
        Body { bones: vec![bone], capsules: vec![capsule(0.0), capsule(1.0)], skin: Skin::default() }
    }

    #[test]
    fn gives_room_to_the_pair_that_let_a_point_through() {
        let place = |x: f64| vec![Place { turn: DQuat::IDENTITY, at: DVec3::new(x, 0.0, 0.0) }];
        let (body, places) = (two_capsules(), [place(0.0), place(1.15)]);
        let mut seen = Room::default();
        seen.note(&body, &places, 1, &[DVec3::new(1.08, 0.5, 0.0)], &Crossing { inside: vec![(0, 0.012)] });
        let mut room = Room::default();
        room.widen(&seen);
        room.widen(&seen);
        assert!((room.between(1, 0) - 0.028).abs() < 1e-9 && room.between(0, 0) == 0.0);
        (0..9).for_each(|_| room.widen(&seen));
        assert_eq!(room.between(1, 0), MOST_M);
    }
}
