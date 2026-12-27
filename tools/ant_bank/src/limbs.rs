//! Capsules cut from the drawn skin. The simulated ones leave up to 2 cm of the calves and forearms
//! outside, enough to see one leg inside the other with their capsules apart.

use crate::body::{Body, Capsule, Place};
use glam::DVec3;

/// (first bone, last bone, simulated part, bones that carry the skin in between)
const LIMBS: [(&str, &str, usize, &[&str]); 4] = [
    ("Thigh", "Calf", 2, &["Thigh", "ThighTwis"]),
    ("Calf", "Foot", 4, &["Calf", "CalfTwist"]),
    ("UpperArm", "Forearm", 17, &["UpperArm", "UpArmTwis"]),
    ("Forearm", "Hand", 19, &["Forearm", "ForeTwist"]),
];
/// The head among the simulated parts.
const HEAD_PART: usize = 14;
const SLICES: usize = 7;
/// Skin of a slice left out of its circle, so that a bump does not make the whole slice thick.
const LEFT_OUT: f64 = 0.15;

impl Body {
    /// Adds the slices of the arms, the legs and the head to the simulated capsules.
    pub fn add_limb_slices(&mut self) {
        let places = self.places(&self.rest());
        let skin = crate::skin::posed(self, &places);
        let cut = |first: usize, last: usize, part: usize, carriers: &[usize]| {
            let points: Vec<DVec3> = (0..skin.len()).filter(|vertex| carriers.contains(&self.carrier(*vertex))).map(|vertex| skin[vertex]).collect();
            let slices = slices(&points, (places[first].at, places[last].at), &places[first]);
            slices.into_iter().map(|(from, to, radius)| Capsule { part, bone: first, from, to, radius }).collect::<Vec<Capsule>>()
        };
        let mut added = cut(self.find("Bip Head"), self.find("Bip HeadNub"), HEAD_PART, &[self.find("Bip Head")]);
        for (side, letter) in ["L", "R"].iter().enumerate() {
            let bone = |name: &str| self.find(&format!("Bip {letter} {name}"));
            for (first, last, part, carriers) in LIMBS {
                let carriers: Vec<usize> = carriers.iter().map(|name| bone(name)).collect();
                added.extend(cut(bone(first), bone(last), part + side, &carriers));
            }
        }
        self.capsules.extend(added);
    }

    /// The bone that moves a skin point the most.
    pub fn carrier(&self, vertex: usize) -> usize {
        let influences = &self.skin.influences[vertex];
        influences.iter().max_by(|a, b| a.1.total_cmp(&b.1)).map_or(0, |(bind, _)| self.skin.binds[*bind].0)
    }
}

/// Short capsules along a line, each around the skin near it, in the frame of `place`.
fn slices(points: &[DVec3], line: (DVec3, DVec3), place: &Place) -> Vec<(DVec3, DVec3, f64)> {
    let along = (line.1 - line.0).normalize();
    let step = line.0.distance(line.1) / SLICES as f64;
    let mut circles: Vec<(DVec3, f64)> = Vec::new();
    for slice in 0..=SLICES {
        let middle = slice as f64 * step;
        let near: Vec<DVec3> = points.iter().copied().filter(|point| ((*point - line.0).dot(along) - middle).abs() < step * 0.6).collect();
        if near.len() >= 6 {
            let (centre, radius) = circle(&near, line.0 + along * middle, along);
            circles.push((place.turn.inverse() * (centre - place.at), radius));
        }
    }
    circles.windows(2).map(|pair| (pair[0].0, pair[1].0, (pair[0].1 + pair[1].1) / 2.0)).collect()
}

/// The circle around the points seen along `along`: centre of their box and the radius most are in.
fn circle(points: &[DVec3], on: DVec3, along: DVec3) -> (DVec3, f64) {
    let (u, v) = along.any_orthonormal_pair();
    let flat: Vec<(f64, f64)> = points.iter().map(|point| ((*point - on).dot(u), (*point - on).dot(v))).collect();
    let middle = |pick: fn(&(f64, f64)) -> f64| {
        let values: Vec<f64> = flat.iter().map(pick).collect();
        (values.iter().copied().fold(f64::MAX, f64::min) + values.iter().copied().fold(f64::MIN, f64::max)) / 2.0
    };
    let (x, y) = (middle(|p| p.0), middle(|p| p.1));
    let mut reach: Vec<f64> = flat.iter().map(|p| (p.0 - x).hypot(p.1 - y)).collect();
    reach.sort_by(f64::total_cmp);
    (on + u * x + v * y, reach[((reach.len() - 1) as f64 * (1.0 - LEFT_OUT)) as usize])
}

#[cfg(test)]
mod tests {
    use super::*;
    use glam::DQuat;

    #[test]
    fn slices_follow_a_tube_away_from_its_bone() {
        let ring = |x: f64| (0..12).map(move |k| DVec3::new(x, 0.02 + 0.05 * (k as f64 * 0.5236).cos(), 0.05 * (k as f64 * 0.5236).sin()));
        let points: Vec<DVec3> = (0..=20).flat_map(|k| ring(k as f64 * 0.02)).collect();
        let place = Place { turn: DQuat::IDENTITY, at: DVec3::ZERO };
        let found = slices(&points, (DVec3::ZERO, DVec3::X * 0.4), &place);
        assert_eq!(found.len(), SLICES);
        assert!(found.iter().all(|(from, _, radius)| (from.y - 0.02).abs() < 1e-3 && (radius - 0.05).abs() < 2e-3));
    }
}
