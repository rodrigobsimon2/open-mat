//! Puts a clip of the bank's skeleton on the project's (the retarget of build_mixamo_motion.gd).
//!
//! Each bone takes the turn of its source bone from rest. Limbs first swing from the source's rest
//! direction to ours, so arms and legs point where the clip points them; the trunk and head, upright
//! in both rests, only copy the turn. The two fighters share the scale and the space of the clip.

use crate::body::{Body, Place, Pose};
use crate::rig::{Joint, JointMotion};
use glam::{DMat3, DQuat, DVec3};

const AXIAL: [(&str, &str); 6] = [
    ("Hips", "Bip Pelvis"), ("Spine", "Bip Spine"), ("Spine1", "Bip Spine1"),
    ("Spine3", "Bip Spine2"), ("Neck", "Bip Neck"), ("Head", "Bip Head"),
];
const LIMBS: [(&str, &str); 8] = [
    ("Shoulder", "Clavicle"), ("Arm", "UpperArm"), ("ForeArm", "Forearm"), ("Hand", "Hand"),
    ("UpLeg", "Thigh"), ("Leg", "Calf"), ("Foot", "Foot"), ("ToeBase", "Toe0"),
];
const FINGERS: [&str; 5] = ["Thumb", "Index", "Middle", "Ring", "Pinky"];
const SIDES: [(&str, &str); 2] = [("Left", "L"), ("Right", "R")];
/// Hands and feet: the clip says where they are, not only how the limb points.
pub const ENDS: [&str; 4] = ["Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot"];

/// (source joint, our bone) for every bone the clips move.
pub fn bone_pairs() -> Vec<(String, String)> {
    let mut pairs: Vec<(String, String)> = AXIAL.iter().map(|(from, to)| (from.to_string(), to.to_string())).collect();
    for (side, letter) in SIDES {
        pairs.extend(LIMBS.iter().map(|(from, to)| (format!("{side}{from}"), format!("Bip {letter} {to}"))));
        for (digit, finger) in FINGERS.iter().enumerate() {
            for (joint, tail) in ["", "1", "2"].iter().enumerate() {
                pairs.push((format!("{side}Hand{finger}{}", joint + 1), format!("Bip {letter} Finger{digit}{tail}")));
            }
        }
    }
    pairs
}

/// What the retarget needs to know of one pair of bones.
struct Link {
    source: usize,
    bone: usize,
    /// Our rest turn, seen from the rest of the source bone.
    offset: DQuat,
}

pub struct Fitter<'a> {
    body: &'a Body,
    joints: &'a [Joint],
    links: Vec<Link>,
    pub scale: f64,
}

/// A fitted clip: our poses, and where the clip has the hands and feet.
#[derive(Clone)]
pub struct Fitted {
    pub poses: Vec<Pose>,
    pub ends: Vec<[DVec3; 4]>,
}

impl<'a> Fitter<'a> {
    pub fn new(body: &'a Body, joints: &'a [Joint]) -> Result<Fitter<'a>, String> {
        let (source, own) = (source_places(joints, &[], 0), body.places(&body.rest()));
        let named: Vec<(usize, usize)> = bone_pairs()
            .iter()
            .filter_map(|(from, to)| Some((joints.iter().position(|joint| joint.name == *from)?, body.bones.iter().position(|bone| bone.name == *to)?)))
            .collect();
        let hips = named.first().ok_or("expected a Hips joint in the rig")?;
        let scale = own[hips.1].at.y / source[hips.0].at.y;
        let axial = |joint: &str| AXIAL.iter().any(|(from, _)| *from == joint);
        let link = |(at, bone): &(usize, usize)| {
            let swing = if axial(&joints[*at].name) { DQuat::IDENTITY } else { swing(&named, *at, *bone, joints, body, &source, &own) };
            Link { source: *at, bone: *bone, offset: source[*at].turn.inverse() * swing.inverse() * own[*bone].turn }
        };
        Ok(Fitter { body, joints, links: named.iter().map(link).collect(), scale })
    }

    pub fn fit(&self, motion: &[JointMotion], frames: usize) -> Fitted {
        let ends = ENDS.map(|name| self.links.iter().find(|link| self.body.bones[link.bone].name == name).map_or(0, |link| link.source));
        let mut fitted = Fitted { poses: Vec::with_capacity(frames), ends: Vec::with_capacity(frames) };
        for frame in 0..frames {
            let source = source_places(self.joints, motion, frame);
            fitted.ends.push(ends.map(|joint| source[joint].at * self.scale));
            fitted.poses.push(self.pose(&source));
        }
        fitted
    }

    fn pose(&self, source: &[Place]) -> Pose {
        let mut pose = self.body.rest();
        let (root, pelvis) = (self.body.find("Bip"), self.body.find("Bip Pelvis"));
        let mut world: Vec<DQuat> = Vec::with_capacity(self.body.bones.len());
        for (index, bone) in self.body.bones.iter().enumerate() {
            let above = bone.parent.map_or(DQuat::IDENTITY, |parent| world[parent]);
            // The pelvis hangs from "Bip" at rest, as in the paired clips of the original game.
            let wanted = if index == root { pelvis } else { index };
            if let Some(link) = self.links.iter().find(|link| link.bone == wanted && index != pelvis) {
                let turn = source[link.source].turn * link.offset;
                let turn = if index == root { turn * self.body.bones[pelvis].rotation.inverse() } else { turn };
                pose.turns[index] = (above.inverse() * turn).normalize();
            }
            world.push(above * pose.turns[index]);
        }
        pose.root = source[self.links[0].source].at * self.scale;
        pose
    }
}

/// The source skeleton in one frame; joints without motion keep their rest.
fn source_places(joints: &[Joint], motion: &[JointMotion], frame: usize) -> Vec<Place> {
    let mut places: Vec<Place> = Vec::with_capacity(joints.len());
    for (index, joint) in joints.iter().enumerate() {
        let moved = motion.get(index);
        let turn = moved.and_then(|joint| joint.rotations.get(frame)).unwrap_or(&joint.rotation).map(f64::from);
        let at = moved.and_then(|joint| joint.translations.get(frame)).unwrap_or(&joint.translation).map(f64::from);
        let above = joint.parent.map_or(Place { turn: DQuat::IDENTITY, at: DVec3::ZERO }, |parent| places[parent]);
        places.push(Place { turn: (above.turn * DQuat::from_array(turn)).normalize(), at: above.point(DVec3::from_array(at)) });
    }
    places
}

/// The turn from the source's rest direction of a limb bone to ours; hands also match their width.
fn swing(named: &[(usize, usize)], joint: usize, bone: usize, joints: &[Joint], body: &Body, source: &[Place], own: &[Place]) -> DQuat {
    let find = |name: &str| joints.iter().position(|joint| joint.name == name);
    let name = joints[joint].name.as_str();
    let tips: Vec<(usize, usize)> = named.iter().copied().filter(|(from, _)| nearest_named(*from, joints, named) == Some(joint)).collect();
    let middle = tips.iter().copied().find(|(from, _)| joints[*from].name.ends_with("Middle1"));
    let Some((from_tip, to_tip)) = middle.or(tips.first().copied()) else {
        let (from_root, to_root) = (joints[joint].parent.unwrap_or(joint), named_above(bone, body, named).unwrap_or(bone));
        return DQuat::from_rotation_arc(direction(source, from_root, joint), direction(own, to_root, bone));
    };
    let (from, to) = (direction(source, joint, from_tip), direction(own, bone, to_tip));
    if !name.ends_with("Hand") {
        return DQuat::from_rotation_arc(from, to);
    }
    let across = |places: &[Place], first: usize, last: usize| (places[first].at - places[last].at).normalize();
    let paired = |joint: usize| named.iter().find(|(from, _)| *from == joint).map_or(bone, |(_, to)| *to);
    match (find(&format!("{name}Index1")), find(&format!("{name}Pinky1"))) {
        (Some(index), Some(pinky)) => frame(to, across(own, paired(index), paired(pinky))) * frame(from, across(source, index, pinky)).inverse(),
        _ => DQuat::from_rotation_arc(from, to),
    }
}

fn direction(places: &[Place], from: usize, to: usize) -> DVec3 {
    (places[to].at - places[from].at).normalize_or(DVec3::Y)
}

fn frame(along: DVec3, side: DVec3) -> DQuat {
    let across = along.cross(side).normalize();
    DQuat::from_mat3(&DMat3::from_cols(along, across.cross(along), across))
}

/// The closest ancestor of a source joint that has a bone of ours.
fn nearest_named(joint: usize, joints: &[Joint], named: &[(usize, usize)]) -> Option<usize> {
    let mut above = joints[joint].parent;
    while let Some(parent) = above {
        if named.iter().any(|(from, _)| *from == parent) {
            return Some(parent);
        }
        above = joints[parent].parent;
    }
    None
}

fn named_above(bone: usize, body: &Body, named: &[(usize, usize)]) -> Option<usize> {
    let mut above = body.bones[bone].parent;
    while let Some(parent) = above {
        if named.iter().any(|(_, to)| *to == parent) {
            return Some(parent);
        }
        above = body.bones[parent].parent;
    }
    None
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn names_every_bone_once() {
        let pairs = bone_pairs();
        assert_eq!(pairs.len(), 6 + 2 * (8 + 15));
        assert!(pairs.contains(&("LeftHandMiddle1".into(), "Bip L Finger2".into())));
        assert!(pairs.contains(&("Spine3".into(), "Bip Spine2".into())));
    }

    #[test]
    fn a_frame_keeps_its_first_axis() {
        let turn = frame(DVec3::X, DVec3::Z) * frame(DVec3::Y, DVec3::Z).inverse();
        assert!((turn * DVec3::Y).distance(DVec3::X) < 1e-9);
    }
}
