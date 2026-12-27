//! Decodes the curves of a compiled AnimationClip (m_MuscleClip.m_Clip): the streamed curves are
//! cubic pieces, the dense ones a table of samples, and the constant ones one number each.

use crate::bundle::{list, number};
use serde_json::Value;
use std::collections::HashMap;

const TRANSFORM: u64 = 4;
const NUMBERS_PER_KEY: usize = 5;

/// What a bone does: [position, turn] of each frame, in Unity's left-handed space.
#[derive(Default, Clone)]
pub struct BoneCurves {
    pub positions: Vec<[f32; 3]>,
    pub turns: Vec<[f32; 4]>,
}

pub struct Clip {
    pub name: String,
    pub fps: f32,
    pub frames: usize,
    /// By the hash of the bone's path.
    pub bones: HashMap<u32, BoneCurves>,
}

/// One cubic piece: value = ((a·t + b)·t + c)·t + d, with t from its start.
#[derive(Clone, Copy)]
struct Piece {
    start: f32,
    cubic: [f32; 4],
}

/// The clip sampled `fps` times a second, whatever its own rate.
pub fn read(value: &Value, fps: f32) -> Clip {
    let data = &value["m_MuscleClip"]["m_Clip"]["data"];
    let dense = &data["m_DenseClip"];
    let length = number(&value["m_MuscleClip"]["m_StopTime"]) - number(&value["m_MuscleClip"]["m_StartTime"]);
    let frames = (length * fps).round() as usize + 1;
    let pieces = streamed(&data["m_StreamedClip"]);
    let (samples, wide) = (list(&dense["m_SampleArray"]), number(&dense["m_CurveCount"]) as usize);
    let (rows, rate) = (number(&dense["m_FrameCount"]) as usize, number(&dense["m_SampleRate"]));
    let constant = list(&data["m_ConstantClip"]["data"]);
    let curve = |at: usize, frame: usize| -> f32 {
        if at < pieces.len() {
            return at_time(&pieces[at], frame as f32 / fps);
        }
        match at - pieces.len() {
            inside if inside < wide => between(samples, (rows, wide), inside, frame as f32 / fps * rate),
            after => constant.get(after - wide).map_or(0.0, number),
        }
    };
    Clip { name: value["m_Name"].as_str().unwrap_or_default().into(), fps, frames, bones: bones(value, frames, &curve) }
}

/// One column of the table of samples at a place between two rows.
fn between(samples: &[Value], (rows, wide): (usize, usize), column: usize, row: f32) -> f32 {
    let last = rows.saturating_sub(1);
    let (low, part) = ((row as usize).min(last), row.fract());
    let [a, b] = [low, (low + 1).min(last)].map(|at| number(&samples[at * wide + column]));
    a + (b - a) * part
}

fn bones(value: &Value, frames: usize, curve: &dyn Fn(usize, usize) -> f32) -> HashMap<u32, BoneCurves> {
    let mut bones: HashMap<u32, BoneCurves> = HashMap::new();
    let mut first = 0;
    for binding in list(&value["m_ClipBindingConstant"]["genericBindings"]) {
        let moved = binding["typeID"].as_u64() == Some(TRANSFORM);
        let kind = binding["attribute"].as_u64().unwrap_or(0);
        let bone = bones.entry(binding["path"].as_u64().unwrap_or(0) as u32).or_default();
        match (moved, kind) {
            (true, 1) => bone.positions = (0..frames).map(|frame| [0, 1, 2].map(|k| curve(first + k, frame))).collect(),
            (true, 2) => bone.turns = (0..frames).map(|frame| [0, 1, 2, 3].map(|k| curve(first + k, frame))).collect(),
            _ => {}
        }
        first += match (moved, kind) { (true, 2) => 4, (true, 1 | 3 | 4) => 3, _ => 1 };
    }
    bones
}

/// The pieces of every streamed curve. The data is a run of keys: time, count, then (curve, 4 numbers).
fn streamed(value: &Value) -> Vec<Vec<Piece>> {
    let words: Vec<u32> = list(&value["data"]).iter().map(|word| word.as_u64().unwrap_or(0) as u32).collect();
    let mut curves = vec![Vec::new(); number(&value["curveCount"]) as usize];
    let mut at = 0;
    while at + 1 < words.len() {
        let (start, count) = (f32::from_bits(words[at]), words[at + 1] as usize);
        for key in words[at + 2..].chunks_exact(NUMBERS_PER_KEY).take(count) {
            if let Some(curve) = curves.get_mut(key[0] as usize) {
                curve.push(Piece { start, cubic: [1, 2, 3, 4].map(|k| f32::from_bits(key[k])) });
            }
        }
        at += 2 + count * NUMBERS_PER_KEY;
    }
    curves
}

fn at_time(pieces: &[Piece], time: f32) -> f32 {
    let next = pieces.partition_point(|piece| piece.start <= time + 1e-5);
    let Some(piece) = pieces.get(next.saturating_sub(1)) else { return 0.0 };
    // The first pieces start at minus infinity and hold their value.
    let t = if piece.start < -1e30 { 0.0 } else { time - piece.start };
    let [a, b, c, d] = piece.cubic;
    ((a * t + b) * t + c) * t + d
}

#[cfg(test)]
mod tests {
    use super::*;
    use serde_json::json;

    #[test]
    fn follows_a_streamed_curve_from_its_last_key() {
        let words = |values: [f32; 4]| values.map(f32::to_bits);
        let (hold, ramp) = (words([0.0, 0.0, 0.0, 5.0]), words([0.0, 0.0, 2.0, 5.0]));
        let mut data = vec![f32::MIN.to_bits(), 1, 0];
        data.extend(hold);
        data.extend([1.0f32.to_bits(), 1, 0]);
        data.extend(ramp);
        let curves = streamed(&json!({"curveCount": 1, "data": data}));
        assert_eq!((at_time(&curves[0], 0.5), at_time(&curves[0], 2.0)), (5.0, 7.0));
    }

    #[test]
    fn gives_each_bone_its_numbers() {
        let clip = read(&json!({
            "m_Name": "turn",
            "m_ClipBindingConstant": {"genericBindings": [
                {"typeID": 4, "attribute": 1, "path": 7}, {"typeID": 4, "attribute": 2, "path": 7}]},
            "m_MuscleClip": {"m_StartTime": 0.0, "m_StopTime": 0.1, "m_Clip": {"data": {
                "m_StreamedClip": {"curveCount": 0, "data": []},
                "m_DenseClip": {"m_CurveCount": 3, "m_FrameCount": 4, "m_SampleRate": 30.0, "m_SampleArray": [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]},
                "m_ConstantClip": {"data": [0.0, 0.0, 0.0, 1.0]}}}}}), 60.0);
        assert_eq!(clip.frames, 7);
        assert_eq!(clip.bones[&7].positions[4], [6.0, 7.0, 8.0]);
        assert_eq!(clip.bones[&7].positions[3], [4.5, 5.5, 6.5]);
        assert_eq!(clip.bones[&7].turns[6], [0.0, 0.0, 0.0, 1.0]);
    }
}
