//! The skeleton of a character prefab, turned to the right-handed space and names of tools/ant_bank.

use crate::bundle::{number, objects};
use crate::clip::Clip;
use anyhow::{anyhow, Result};
use ant_bank::rig::{Joint, JointMotion};
use serde_json::Value;
use std::collections::HashMap;
use std::path::Path;

/// Only these transforms are bones; the rest of the prefab are the animator's handles.
const PREFIX: &str = "ANIM_";
const SUFFIX: &str = "_jnt";

/// The bones hang from this node, and the paths of the clips start with it.
const TOP: &str = "BONES";

pub struct Skeleton {
    pub joints: Vec<Joint>,
    /// Hash of the path of each joint, as the clips name it.
    hashes: Vec<u32>,
}

struct Node {
    name: String,
    parent: i64,
    position: [f32; 3],
    turn: [f32; 4],
}

/// "BeJJ_CH_Base_Low_RigFight:ANIM_L_ForeArm_jnt" -> "LeftForeArm", as the ANT rig calls it.
pub fn bone_name(node: &str) -> Option<String> {
    let bone = node.rsplit(':').next()?.strip_prefix(PREFIX)?.strip_suffix(SUFFIX)?;
    let (side, bone) = match bone.split_once('_') {
        Some(("L", rest)) => ("Left", rest),
        Some(("R", rest)) => ("Right", rest),
        _ => ("", bone),
    };
    let finger = ["Thumb", "Index", "Pinky"].iter().any(|finger| bone.starts_with(finger));
    // Their chest is the third joint of the spine, the ANT rig's the fourth.
    let bone = if bone == "Spine2" { "Spine3" } else { bone };
    Some(format!("{side}{}{bone}", if finger { "Hand" } else { "" }))
}

impl Skeleton {
    pub fn read(path: &Path) -> Result<Skeleton> {
        let found = objects(path, &["GameObject", "Transform"])?;
        let names: HashMap<i64, &str> = found.iter().filter(|(class, ..)| class == "GameObject").map(|(_, id, value)| (*id, value["m_Name"].as_str().unwrap_or_default())).collect();
        let nodes: HashMap<i64, Node> = found.iter().filter(|(class, ..)| class == "Transform").map(|(_, id, value)| (*id, node(value, &names))).collect();
        let mut skeleton = Skeleton { joints: Vec::new(), hashes: Vec::new() };
        let top = nodes.iter().find(|(_, node)| bare(&node.name) == TOP).ok_or_else(|| anyhow!("expected a transform named {TOP} in {}", path.display()))?;
        skeleton.add(*top.0, None, String::new(), &nodes);
        skeleton.add_fingers();
        Ok(skeleton)
    }

    /// Adds a bone and what hangs from it.
    fn add(&mut self, id: i64, parent: Option<usize>, above: String, nodes: &HashMap<i64, Node>) {
        let node = &nodes[&id];
        let path = format!("{above}{}", bare(&node.name));
        let own = self.joints.len();
        self.joints.push(Joint { name: bone_name(&node.name).unwrap_or(node.name.clone()), parent, rotation: turn(node.turn), translation: place(node.position) });
        self.hashes.push(crc32(&path));
        let mut children: Vec<i64> = nodes.iter().filter(|(_, child)| child.parent == id).map(|(id, _)| *id).collect();
        children.sort_unstable();
        children.into_iter().for_each(|child| self.add(child, Some(own), format!("{path}/"), nodes));
    }

    /// Their hand is a mitten: the index carries the middle finger and the little one the ring.
    fn add_fingers(&mut self) {
        for (from, to) in [("Index", "Middle"), ("Pinky", "Ring")] {
            let first = self.joints.len();
            let fingers: Vec<usize> = (0..first).filter(|at| self.joints[*at].name.contains(&format!("Hand{from}"))).collect();
            for at in &fingers {
                let mut joint = self.joints[*at].clone();
                joint.name = joint.name.replace(from, to);
                joint.parent = joint.parent.map(|parent| fingers.iter().position(|finger| *finger == parent).map_or(parent, |k| first + k));
                self.joints.push(joint);
                self.hashes.push(self.hashes[*at]);
            }
        }
    }

    /// The clip on every joint; a joint the clip does not name keeps its rest.
    pub fn motion(&self, clip: &Clip) -> Vec<JointMotion> {
        let still = |joint: &Joint| JointMotion { rotations: vec![joint.rotation; clip.frames], translations: vec![joint.translation; clip.frames] };
        let moved = |(joint, hash): (&Joint, &u32)| {
            let mut motion = still(joint);
            if let Some(curves) = clip.bones.get(hash) {
                motion.rotations.iter_mut().zip(&curves.turns).for_each(|(kept, value)| *kept = turn(*value));
                motion.translations.iter_mut().zip(&curves.positions).for_each(|(kept, value)| *kept = place(*value));
            }
            motion
        };
        self.joints.iter().zip(&self.hashes).map(moved).collect()
    }

    /// How many of the clip's bones this skeleton has.
    pub fn known(&self, clip: &Clip) -> usize {
        clip.bones.keys().filter(|hash| self.hashes.contains(hash)).count()
    }
}

/// Each fighter is animated in his own space, looking at the middle of the mat, 2 m ahead: the second
/// one stands across it. Measured over 245 pairs (all but the standing idles): with this distance the nearest hand
/// ends 9 cm from the other body (median), 28 cm with both in one space.
const ACROSS_M: f32 = 4.0;

/// The motion of the second fighter in the space of the first.
pub fn facing(mut motion: Vec<JointMotion>) -> Vec<JointMotion> {
    let top = &mut motion[0];
    top.translations.iter_mut().for_each(|place| *place = [-place[0], place[1], ACROSS_M - place[2]]);
    top.rotations.iter_mut().for_each(|turn| *turn = [turn[2], turn[3], -turn[0], -turn[1]]);
    motion
}

/// Unity is left-handed: mirrored in X.
fn place(value: [f32; 3]) -> [f32; 3] {
    [-value[0], value[1], value[2]]
}

fn turn(value: [f32; 4]) -> [f32; 4] {
    let length = value.iter().map(|part| part * part).sum::<f32>().sqrt().max(1e-9);
    [value[0] / length, -value[1] / length, -value[2] / length, value[3] / length]
}

fn node(value: &Value, names: &HashMap<i64, &str>) -> Node {
    let parts = |field: &str| ["x", "y", "z"].map(|axis| number(&value[field][axis]));
    let [x, y, z] = parts("m_LocalRotation");
    Node {
        name: names.get(&value["m_GameObject"]["m_PathID"].as_i64().unwrap_or(0)).unwrap_or(&"").to_string(),
        parent: value["m_Father"]["m_PathID"].as_i64().unwrap_or(0),
        position: parts("m_LocalPosition"),
        turn: [x, y, z, number(&value["m_LocalRotation"]["w"])],
    }
}

/// The game drops the namespace of the rig before it plays a clip.
fn bare(node: &str) -> &str {
    node.rsplit(':').next().unwrap_or(node)
}

/// Unity names a bone in a clip by the CRC-32 of its path.
fn crc32(text: &str) -> u32 {
    let bit = |crc: u32, _| if crc & 1 == 1 { (crc >> 1) ^ 0xEDB8_8320 } else { crc >> 1 };
    !text.bytes().fold(!0, |crc, byte| (0..8).fold(crc ^ u32::from(byte), bit))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn calls_the_bones_as_the_ant_rig_does() {
        let name = |node: &str| bone_name(&format!("BeJJ_CH_Base_Low_RigFight:{node}"));
        assert_eq!(name("ANIM_L_ForeArm_jnt").as_deref(), Some("LeftForeArm"));
        assert_eq!(name("ANIM_R_Pinky2_jnt").as_deref(), Some("RightHandPinky2"));
        assert_eq!(name("ANIM_Spine2_jnt").as_deref(), Some("Spine3"));
        assert_eq!(name("ANIM_L_Hand_ctrl"), None);
    }

    #[test]
    fn hashes_paths_as_unity_does() {
        assert_eq!(crc32("123456789"), 0xCBF4_3926);
        assert_eq!(bare("Rig:ANIM_Root_jnt"), "ANIM_Root_jnt");
    }

    #[test]
    fn puts_the_second_fighter_across_the_mat() {
        let still = JointMotion { rotations: vec![[0.0, 0.0, 0.0, 1.0]], translations: vec![[0.5, 0.0, 1.0]] };
        let turned = &facing(vec![still.clone(), still])[..];
        assert_eq!((turned[0].translations[0], turned[0].rotations[0]), ([-0.5, 0.0, 3.0], [0.0, 1.0, 0.0, 0.0]));
        assert_eq!(turned[1].translations[0], [0.5, 0.0, 1.0]);
    }

    #[test]
    fn mirrors_in_x() {
        assert_eq!(place([1.0, 2.0, 3.0]), [-1.0, 2.0, 3.0]);
        assert_eq!(turn([0.6, 0.0, 0.0, 0.8])[0], 0.6);
        assert!(turn([0.0, 0.6, 0.0, 0.8])[1] < 0.0);
    }
}
