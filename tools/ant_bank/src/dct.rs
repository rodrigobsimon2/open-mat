//! `DctAnimationAsset`: eight-frame blocks of a DCT-II, quantised and packed bit by bit.
//!
//! Rules read from the compressor the game still ships (`libufcandroidzf.so`, x86): quantisation
//! `fn_d97340`, bit widths `fn_d94ef0`, bit order `fn_d96a70`/`fn_d8f600`, matrix at `0x287d9b0`.

use crate::bank::Object;
use std::f32::consts::PI;

const BLOCK: usize = 8;
/// A width of 15 means "as wide as the widest value of the clip".
const CATCH_ALL: u16 = 15;
/// The game pads the packed data by 16 to 32 bytes.
pub const PADDING_BITS: std::ops::RangeInclusive<i64> = 128..=256;

pub type Value = [f32; 4];
type Widths = [[u8; 4]; BLOCK];

pub struct DctClip {
    pub quats: usize,
    pub vectors: usize,
    pub keys: Vec<u16>,
    pub end_frame: usize,
    step: f32,
    step_growth: f32,
    /// First coefficient of every channel; the one of each later block adds to it.
    base: Vec<Value>,
    widths: Vec<Widths>,
    packed: Vec<u8>,
}

/// Reads bit fields from the highest bit of the first byte onwards.
struct Bits<'a> {
    packed: &'a [u8],
    at: usize,
}

impl Bits<'_> {
    fn signed(&mut self, width: u8) -> f32 {
        let mut value = 0i32;
        for _ in 0..width {
            let byte = self.packed.get(self.at / 8).copied().unwrap_or(0);
            value = value << 1 | (byte >> (7 - self.at % 8) & 1) as i32;
            self.at += 1;
        }
        let negative = width > 0 && value >> (width - 1) & 1 == 1;
        (if negative { value - (1 << width) } else { value }) as f32
    }
}

/// `rows` says in its high nibbles how many coefficients each channel stores; `packed` has their widths.
fn unpack_widths(rows: &[u8], packed: &[u16], catch_all: u8) -> Result<Vec<Widths>, String> {
    let expected: usize = rows.iter().map(|row| (row >> 4) as usize).sum();
    if expected != packed.len() {
        return Err(format!("expected {expected} width rows, got {}", packed.len()));
    }
    let mut next = packed.iter();
    let mut widths = vec![[[0u8; 4]; BLOCK]; rows.len()];
    for (channel, row) in widths.iter_mut().zip(rows) {
        for (slot, word) in channel.iter_mut().take((row >> 4) as usize).zip(&mut next) {
            *slot = [12, 8, 4, 0].map(|shift| match word >> shift & 15 {
                CATCH_ALL => catch_all,
                width => width as u8,
            });
        }
    }
    Ok(widths)
}

impl DctClip {
    /// Collects the fields of a `DctAnimationAsset`.
    pub fn read(asset: &Object) -> Result<DctClip, String> {
        let rows = asset.bytes("DofTableDescBytes");
        let axes = ["DeltaBaseX", "DeltaBaseY", "DeltaBaseZ", "DeltaBaseW"].map(|name| asset.u16s(name));
        let catch_all = asset.uint("CatchAllBitCount") as u8;
        Ok(DctClip {
            quats: asset.uint("NumQuats") as usize,
            vectors: asset.uint("NumVec3") as usize,
            keys: asset.u16s("KeyTimes"),
            end_frame: asset.uint("EndFrame") as usize,
            step: 1.0 / asset.uint("QuantizeMultBlock").max(1) as f32,
            step_growth: asset.uint("QuantizeMultSubblock") as f32 * 0.1,
            base: (0..rows.len()).map(|k| [0, 1, 2, 3].map(|axis| axes[axis][k] as i16 as f32)).collect(),
            widths: unpack_widths(rows, &asset.u16s("BitsPerSubblock"), catch_all)?,
            packed: asset.bytes("Data").to_vec(),
        })
    }

    fn blocks(&self) -> usize {
        self.keys.len().div_ceil(BLOCK)
    }

    /// Bits left after the last value; inside `PADDING_BITS` when the widths were read correctly.
    pub fn spare_bits(&self) -> i64 {
        let bits = |rows: &[[u8; 4]]| rows.iter().flatten().map(|width| *width as i64).sum::<i64>();
        let block: i64 = self.widths.iter().map(|channel| bits(channel)).sum();
        let skipped: i64 = self.widths.iter().map(|channel| bits(&channel[..1])).sum();
        self.packed.len() as i64 * 8 - (block * self.blocks() as i64 - skipped)
    }

    /// `values[key][channel]`: quaternions, then vectors, then floats four by four.
    fn key_values(&self) -> Vec<Vec<Value>> {
        let inverse = inverse_matrix(self.step, self.step_growth);
        let mut bits = Bits { packed: &self.packed, at: 0 };
        let mut values = vec![vec![[0.0; 4]; self.widths.len()]; self.blocks() * BLOCK];
        for (block, keys) in values.chunks_mut(BLOCK).enumerate() {
            for channel in 0..self.widths.len() {
                let coefficients = self.coefficients(&mut bits, block, channel);
                for (key, weights) in keys.iter_mut().zip(&inverse) {
                    key[channel] = blend(weights, &coefficients);
                }
            }
        }
        values.truncate(self.keys.len());
        values
    }

    fn coefficients(&self, bits: &mut Bits, block: usize, channel: usize) -> [Value; BLOCK] {
        let mut rows = [[0.0; 4]; BLOCK];
        for (k, row) in rows.iter_mut().enumerate().filter(|(k, _)| block + k > 0) {
            *row = self.widths[channel][k].map(|width| bits.signed(width));
        }
        for (value, base) in rows[0].iter_mut().zip(&self.base[channel]) {
            *value += base;
        }
        rows
    }

    /// The channels of every frame, filling the frames that have no key of their own.
    pub fn frames(&self) -> Vec<Vec<Value>> {
        let values = self.key_values();
        let after = |frame: usize| self.keys.partition_point(|key| (*key as usize) < frame).min(self.keys.len() - 1);
        (0..=self.end_frame).map(|frame| self.between(&values, after(frame), frame)).collect()
    }

    fn between(&self, values: &[Vec<Value>], next: usize, frame: usize) -> Vec<Value> {
        let end = self.keys[next] as usize;
        if next == 0 || end <= frame {
            return values[next].clone();
        }
        let start = self.keys[next - 1] as usize;
        let share = (frame - start) as f32 / (end - start) as f32;
        let (from, to) = (&values[next - 1], &values[next]);
        (0..from.len()).map(|k| mix(from[k], to[k], share, k < self.quats)).collect()
    }
}

fn mix(from: Value, to: Value, share: f32, quaternion: bool) -> Value {
    let dot: f32 = from.iter().zip(&to).map(|(a, b)| a * b).sum();
    let sign = if quaternion && dot < 0.0 { -1.0 } else { 1.0 };
    [0, 1, 2, 3].map(|k| from[k] * (1.0 - share) + to[k] * share * sign)
}

fn blend(weights: &[f32; BLOCK], rows: &[Value; BLOCK]) -> Value {
    [0, 1, 2, 3].map(|axis| (0..BLOCK).map(|k| weights[k] * rows[k][axis]).sum())
}

/// `inverse[frame][coefficient]`. The game's forward row 0 is 0.5 instead of 1/√8, so its inverse is 1/4.
fn inverse_matrix(step: f32, growth: f32) -> [[f32; BLOCK]; BLOCK] {
    let mut matrix = [[0.0; BLOCK]; BLOCK];
    for (frame, row) in matrix.iter_mut().enumerate() {
        for (k, weight) in row.iter_mut().enumerate() {
            let wave = if k == 0 { 0.25 } else { 0.5 * wave(frame, k) };
            *weight = wave * step * (1.0 + growth * k as f32);
        }
    }
    matrix
}

fn wave(frame: usize, k: usize) -> f32 {
    ((2 * frame + 1) as f32 * k as f32 * PI / 16.0).cos()
}

#[cfg(test)]
mod tests {
    use super::*;

    const STEP: f32 = 1.0 / 4096.0;

    /// The game's forward transform of one block, quantised.
    fn forward(values: &[f32]) -> Vec<i32> {
        let row = |k: usize| (0..BLOCK).map(|n| values[n] * 0.5 * wave(n, k)).sum::<f32>();
        (0..BLOCK).map(|k| (row(k) / STEP).round() as i32).collect()
    }

    fn pack(values: &[i32]) -> Vec<u8> {
        values.iter().flat_map(|value| (*value as i16).to_be_bytes()).collect()
    }

    #[test]
    fn gives_back_what_the_game_would_have_packed() {
        let curve: Vec<f32> = (0..16).map(|n| (n as f32 * 0.3).sin()).collect();
        let mut stored: Vec<i32> = curve.chunks(BLOCK).flat_map(forward).collect();
        let base = stored.remove(0);
        stored[BLOCK - 1] -= base;
        let clip = DctClip {
            quats: 0,
            vectors: 1,
            keys: (0..16).collect(),
            end_frame: 15,
            step: STEP,
            step_growth: 0.0,
            base: vec![[base as f32, 0.0, 0.0, 0.0]],
            widths: vec![[[16, 0, 0, 0]; BLOCK]],
            packed: pack(&stored),
        };
        assert_eq!(clip.spare_bits(), 0);
        for (frame, value) in clip.frames().iter().zip(&curve) {
            assert!((frame[0][0] - value).abs() < 1e-3, "{} instead of {value}", frame[0][0]);
        }
    }

    #[test]
    fn spreads_the_width_nibbles_and_the_catch_all() {
        let widths = unpack_widths(&[0x00, 0x10], &[0xF3A0], 16).unwrap();
        assert_eq!(widths[0], [[0; 4]; BLOCK]);
        assert_eq!(widths[1][0], [16, 3, 10, 0]);
        assert!(unpack_widths(&[0x20], &[1], 16).is_err());
    }

    #[test]
    fn fills_the_frames_between_keys() {
        assert_eq!(mix([0.0; 4], [2.0; 4], 0.5, false), [1.0; 4]);
        assert_eq!(mix([0.0, 0.0, 0.0, 1.0], [0.0, 0.0, 0.0, -1.0], 0.5, true), [0.0, 0.0, 0.0, 1.0]);
    }
}
