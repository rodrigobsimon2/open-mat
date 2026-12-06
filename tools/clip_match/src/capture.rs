//! Read a `ufc_reader stream` capture: layout.json + frames.bin.
//!
//! frames.bin record: i64 little-endian microseconds, then every range of every
//! object in layout order (see tools/ufc_reader/src/frames.rs).

use std::fs;
use std::path::Path;

use crate::pose::{body_height, body_index, body_rotation, core_parent, local_quat, Quat};

/// One captured ragdoll: per frame, the local quaternions of the scored bones.
pub struct CapturedFighter {
    /// Index of the object in layout.json.
    pub object: usize,
    pub poses: Vec<Vec<Quat>>,
    pub pelvis_height: Vec<f32>,
}

impl CapturedFighter {
    /// True when the pelvis never moves more than 2 cm in height (the idle referee).
    pub fn is_static(&self) -> bool {
        let (lo, hi) = self.pelvis_height.iter().fold((f32::MAX, f32::MIN), |(lo, hi), &h| (lo.min(h), hi.max(h)));
        hi - lo < 0.02
    }
}

pub struct Capture {
    pub seconds: Vec<f64>,
    pub fighters: Vec<CapturedFighter>,
}

/// Byte offsets of each object's ranges inside one record, and the record size.
pub fn record_offsets(layout: &serde_json::Value) -> Result<(Vec<Vec<(String, usize)>>, usize), String> {
    let objects = layout.as_array().ok_or("layout.json must be a list of objects")?;
    let mut at = 8usize;
    let mut out = Vec::new();
    for object in objects {
        let ranges = object["ranges"].as_array().ok_or("each object needs \"ranges\": [[label, address, size], ...]")?;
        let mut offsets = Vec::new();
        for range in ranges {
            let label = range[0].as_str().ok_or_else(|| format!("range label must be text, got {}", range[0]))?;
            let size = range[2].as_u64().ok_or_else(|| format!("range size must be a number, got {}", range[2]))?;
            offsets.push((label.to_string(), at));
            at += size as usize;
        }
        out.push(offsets);
    }
    Ok((out, at))
}

fn body_offset(offsets: &[(String, usize)], body: usize) -> Result<usize, String> {
    let label = format!("body_{body:02}");
    offsets.iter().find(|(l, _)| *l == label).map(|(_, at)| *at).ok_or_else(|| format!("layout has no {label}"))
}

/// Decode every captured ragdoll (fighters and the referee, in layout order).
pub fn load(dir: &Path, bones: &[String]) -> Result<Capture, String> {
    let layout: serde_json::Value = serde_json::from_slice(&fs::read(dir.join("layout.json")).map_err(|e| format!("layout.json: {e}"))?)
        .map_err(|e| format!("layout.json: {e}"))?;
    let (objects, size) = record_offsets(&layout)?;
    let raw = fs::read(dir.join("frames.bin")).map_err(|e| format!("frames.bin: {e}"))?;
    let records: Vec<&[u8]> = raw.chunks_exact(size).collect();
    let seconds = records.iter().map(|r| i64::from_le_bytes(r[..8].try_into().unwrap()) as f64 / 1e6).collect();
    let pairs: Vec<(usize, usize)> = bones
        .iter()
        .map(|b| Ok((body_index(core_parent(b).ok_or_else(|| format!("{b} has no parent"))?)?, body_index(b)?)))
        .collect::<Result<_, String>>()?;
    let mut fighters = Vec::new();
    for (object, offsets) in objects.iter().enumerate() {
        let at: Vec<usize> = (0..27).map(|k| body_offset(offsets, k)).collect::<Result<_, _>>()?;
        let pelvis = at[body_index("Bip Pelvis")?];
        let pelvis_height: Vec<f32> = records.iter().map(|r| body_height(&r[pelvis..pelvis + 64])).collect();
        let poses = records
            .iter()
            .map(|r| {
                let rot = |k: usize| body_rotation(&r[at[k]..at[k] + 64]);
                pairs.iter().map(|&(p, c)| local_quat(&rot(p), &rot(c))).collect()
            })
            .collect();
        fighters.push(CapturedFighter { object, poses, pelvis_height });
    }
    Ok(Capture { seconds, fighters })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn offsets_follow_layout_order() {
        let layout = serde_json::json!([
            {"at": 1, "ranges": [["head", 1, 256], ["body_00", 2, 64]]},
            {"at": 3, "ranges": [["head", 3, 256]]}
        ]);
        let (objects, size) = record_offsets(&layout).unwrap();
        assert_eq!(objects[0], vec![("head".to_string(), 8), ("body_00".to_string(), 264)]);
        assert_eq!(objects[1], vec![("head".to_string(), 328)]);
        assert_eq!(size, 584);
    }

    #[test]
    fn bad_layout_names_the_problem() {
        let err = record_offsets(&serde_json::json!({"x": 1})).err().unwrap();
        assert!(err.contains("list"), "{err}");
    }
}
