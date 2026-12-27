//! Writes one fighter of a clip as a GLB: the joints, a skin that makes them a skeleton, one animation.

use crate::rig::{Joint, JointMotion};
use serde_json::{json, Value};

const FLOAT: u32 = 5126;
const JSON_CHUNK: u32 = 0x4E4F_534A;
const BINARY_CHUNK: u32 = 0x004E_4942;

/// The numbers of the file, with the description glTF wants for each run of them.
#[derive(Default)]
struct Buffer {
    bytes: Vec<u8>,
    views: Vec<Value>,
    accessors: Vec<Value>,
}

impl Buffer {
    /// Adds `values` as elements of `width` floats and returns the index of the accessor.
    fn add(&mut self, values: &[f32], width: usize) -> usize {
        let kind = ["SCALAR", "VEC2", "VEC3", "VEC4"][width - 1];
        self.views.push(json!({"buffer": 0, "byteOffset": self.bytes.len(), "byteLength": values.len() * 4}));
        self.bytes.extend(values.iter().flat_map(|value| value.to_le_bytes()));
        let mut accessor = json!({"bufferView": self.views.len() - 1, "componentType": FLOAT, "count": values.len() / width, "type": kind});
        if width == 1 {
            accessor["min"] = json!([values.first()]);
            accessor["max"] = json!([values.last()]);
        }
        self.accessors.push(accessor);
        self.accessors.len() - 1
    }
}

fn nodes(joints: &[Joint]) -> Vec<Value> {
    let children = |parent: usize| -> Vec<usize> { (0..joints.len()).filter(|k| joints[*k].parent == Some(parent)).collect() };
    let node = |(k, joint): (usize, &Joint)| {
        let mut node = json!({"name": joint.name, "rotation": joint.rotation, "translation": joint.translation});
        let below = children(k);
        if !below.is_empty() {
            node["children"] = json!(below);
        }
        node
    };
    joints.iter().enumerate().map(node).collect()
}

fn animation(name: &str, motion: &[JointMotion], fps: f32, buffer: &mut Buffer) -> Value {
    let frames = motion.iter().map(|joint| joint.rotations.len().max(joint.translations.len())).max().unwrap_or(0);
    let times: Vec<f32> = (0..frames).map(|frame| frame as f32 / fps).collect();
    let time = buffer.add(&times, 1);
    let (mut samplers, mut channels) = (Vec::new(), Vec::new());
    for (node, joint) in motion.iter().enumerate() {
        for (path, values, width) in [("rotation", joint.rotations.concat(), 4), ("translation", joint.translations.concat(), 3)] {
            if !values.is_empty() {
                channels.push(json!({"sampler": samplers.len(), "target": {"node": node, "path": path}}));
                samplers.push(json!({"input": time, "output": buffer.add(&values, width)}));
            }
        }
    }
    json!({"name": name, "samplers": samplers, "channels": channels})
}

fn chunk(kind: u32, mut bytes: Vec<u8>, filler: u8) -> Vec<u8> {
    bytes.resize(bytes.len().next_multiple_of(4), filler);
    [&(bytes.len() as u32).to_le_bytes()[..], &kind.to_le_bytes()[..], &bytes].concat()
}

/// The whole file. Example: `write("ufc_trans_dom_guard_mount_left_p1", &rig.joints, &motion, 60.0)`.
pub fn write(name: &str, joints: &[Joint], motion: &[JointMotion], fps: f32) -> Vec<u8> {
    let mut buffer = Buffer::default();
    let animation = animation(name, motion, fps, &mut buffer);
    let roots: Vec<usize> = (0..joints.len()).filter(|k| joints[*k].parent.is_none()).collect();
    let document = json!({
        "asset": {"version": "2.0", "generator": "open-mat ant_bank"},
        "scene": 0, "scenes": [{"nodes": roots}],
        "nodes": nodes(joints),
        "skins": [{"joints": (0..joints.len()).collect::<Vec<usize>>()}],
        "animations": [animation],
        "accessors": buffer.accessors, "bufferViews": buffer.views,
        "buffers": [{"byteLength": buffer.bytes.len()}],
    });
    let body = [chunk(JSON_CHUNK, document.to_string().into_bytes(), b' '), chunk(BINARY_CHUNK, buffer.bytes, 0)].concat();
    [b"glTF", &2u32.to_le_bytes()[..], &(body.len() as u32 + 12).to_le_bytes()[..], &body].concat()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn joint(name: &str, parent: Option<usize>) -> Joint {
        Joint { name: name.into(), parent, rotation: [0.0, 0.0, 0.0, 1.0], translation: [0.0, 1.0, 0.0] }
    }

    #[test]
    fn writes_a_skeleton_with_only_the_moved_joints_animated() {
        let joints = [joint("Hips", None), joint("Spine", Some(0))];
        let turned = JointMotion { rotations: vec![[0.0, 0.0, 0.0, 1.0]; 3], translations: Vec::new() };
        let file = write("clip", &joints, &[JointMotion::default(), turned], 60.0);
        assert_eq!((&file[..4], file.len() as u32), (&b"glTF"[..], u32::from_le_bytes(file[8..12].try_into().unwrap())));
        let length = u32::from_le_bytes(file[12..16].try_into().unwrap()) as usize;
        let document: Value = serde_json::from_slice(&file[20..20 + length]).unwrap();
        assert_eq!(document["nodes"][0]["children"], json!([1]));
        assert_eq!(document["animations"][0]["channels"].as_array().unwrap().len(), 1);
        assert_eq!(document["accessors"][1]["count"], json!(3));
        assert_eq!(document["buffers"][0]["byteLength"], json!(3 * 4 + 3 * 16));
    }
}
