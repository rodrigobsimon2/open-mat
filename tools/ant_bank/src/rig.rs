//! The skeleton of the bank and the pose of each joint in a clip.
//!
//! A clip stores channels; `ChannelToDofAsset` says which degree of freedom (dof) each one drives,
//! and `RigAsset` + `LayoutAsset` give the dofs their names: `Hips.q` is a rotation, `Hips.t` a place.

use crate::bank::{Bank, Guid, Object};
use crate::dct::DctClip;
use std::collections::HashMap;

/// The bank measures in feet: the hips rest at 3.08.
pub const METRES_PER_UNIT: f32 = 0.3048;

#[derive(Debug, Clone)]
pub struct Joint {
    pub name: String,
    pub parent: Option<usize>,
    pub rotation: [f32; 4],
    pub translation: [f32; 3],
}

/// What one clip does to one joint: a value per frame, empty where the joint keeps its rest.
#[derive(Debug, Clone, Default)]
pub struct JointMotion {
    pub rotations: Vec<[f32; 4]>,
    pub translations: Vec<[f32; 3]>,
}

pub struct Rig {
    pub joints: Vec<Joint>,
    dof_names: HashMap<u16, String>,
    channel_dofs: HashMap<Guid, Vec<u16>>,
}

impl Rig {
    /// Reads the only rig of the bank, with its rest pose in metres.
    pub fn read(bank: &Bank) -> Result<Rig, String> {
        let asset = bank.objects("RigAsset").next().ok_or("expected a RigAsset in the bank, got none")?;
        let skeleton = bank.objects("SkeletonAsset").next().ok_or("expected a SkeletonAsset in the bank, got none")?;
        let dof_names = dof_names(bank, &asset);
        let mut joints: Vec<Joint> = skeleton.items("Joints").iter().map(resting_joint).collect();
        let rotations = defaults(&asset, "DefaultVector4Values", &dof_names);
        let translations = defaults(&asset, "DefaultVector3Values", &dof_names);
        for joint in &mut joints {
            if let Some(value) = rotations.get(&format!("{}.q", joint.name)) {
                joint.rotation = unit([value[0], value[1], value[2], value[3]]);
            }
            if let Some(value) = translations.get(&format!("{}.t", joint.name)) {
                joint.translation = metres([value[0], value[1], value[2], 0.0]);
            }
        }
        let maps = bank.objects("ChannelToDofAsset").map(|map| (map.guid("__guid"), map.u16s("DofIds")));
        Ok(Rig { joints, dof_names, channel_dofs: maps.collect() })
    }

    /// The motion of every joint, in the order of `joints`.
    pub fn motion(&self, asset: &Object, clip: &DctClip) -> Result<Vec<JointMotion>, String> {
        let dofs = self.channel_dofs.get(&asset.guid("ChannelToDofAsset")).ok_or("the clip names no channel map")?;
        let index: HashMap<&str, usize> = self.joints.iter().enumerate().map(|(k, joint)| (joint.name.as_str(), k)).collect();
        let frames = clip.frames();
        let mut motion = vec![JointMotion::default(); self.joints.len()];
        for (channel, dof) in dofs.iter().take(clip.quats + clip.vectors).enumerate() {
            let Some((name, kind)) = self.dof_names.get(dof).and_then(|name| name.rsplit_once('.')) else { continue };
            let Some(joint) = index.get(name) else { continue };
            let values = frames.iter().map(|frame| frame[channel]);
            match kind {
                "q" => motion[*joint].rotations = values.map(unit).collect(),
                "t" => motion[*joint].translations = values.map(metres).collect(),
                _ => {}
            }
        }
        Ok(motion)
    }
}

fn resting_joint(item: &Object) -> Joint {
    let parent = item.uint("ParentIndex") as u16 as i16;
    Joint {
        name: item.text("JointName"),
        parent: usize::try_from(parent).ok(),
        rotation: [0.0, 0.0, 0.0, 1.0],
        translation: [0.0; 3],
    }
}

fn metres(value: [f32; 4]) -> [f32; 3] {
    [value[0], value[1], value[2]].map(|axis| axis * METRES_PER_UNIT)
}

fn unit(value: [f32; 4]) -> [f32; 4] {
    let length = value.iter().map(|axis| axis * axis).sum::<f32>().sqrt();
    if length < 1e-6 { [0.0, 0.0, 0.0, 1.0] } else { value.map(|axis| axis / length) }
}

/// Dof id -> name. The rig lists one id per slot of each layout, layout after layout.
fn dof_names(bank: &Bank, asset: &Object) -> HashMap<u16, String> {
    let layouts: HashMap<Guid, Object> = bank.objects("LayoutAsset").map(|layout| (layout.guid("__guid"), layout)).collect();
    let (ids, starts) = (asset.u16s("DofIds"), asset.u16s("DofSetIdIndices"));
    let mut names = HashMap::new();
    for (guid, start) in asset.guids("RigDofSets").iter().zip(starts) {
        let Some(layout) = layouts.get(guid) else { continue };
        let slots = layout.items("Slots");
        names.extend(ids.iter().skip(start as usize).zip(&slots).map(|(id, slot)| (*id, slot.text("Name"))));
    }
    names
}

fn defaults(asset: &Object, list: &str, names: &HashMap<u16, String>) -> HashMap<String, Vec<f32>> {
    let named = |item: &Object| Some((names.get(&(item.uint("DofId") as u16))?.clone(), item.inner("Value")?.floats()));
    asset.items(list).iter().filter_map(named).collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn turns_feet_into_metres() {
        assert!((metres([0.0, 3.0, 0.0, 9.0])[1] - 0.9144).abs() < 1e-6);
    }

    #[test]
    fn keeps_rotations_at_length_one() {
        assert_eq!(unit([0.0, 0.0, 0.0, 0.5]), [0.0, 0.0, 0.0, 1.0]);
        assert_eq!(unit([0.0; 4]), [0.0, 0.0, 0.0, 1.0]);
    }
}
