//! YANM clips: bone tracks with keys of position, rotation and free vectors.
//! The layout and the addresses it was read from are in tools/yanm_decoder.py; this is the same
//! decoding, for the channels the cutscenes carry.
use std::f64::consts::PI;

pub type Vec3 = [f64; 3];
/// x, y, z, w.
pub type Quat = [f64; 4];
pub type Keys<T> = Vec<(u32, T)>;

const COARSE: f64 = PI / 128.0;
const MIDDLE: f64 = PI / 4608.0;
const FINE: f64 = PI / 11520.0;
const SHORT: f64 = PI / 32768.0;
/// Channel flags in the order their descriptors follow the track header.
const CHANNELS: [(u16, usize); 11] = [
    (0x8000, 16), (0x4000, 0), (0x2000, 0), (0x1000, 0), (0x0800, 0), (0x0400, 0), (0x0200, 0),
    (0x0100, 16), (0x0010, 0), (0x0008, 0), (0x0004, 0),
];
const SEEKABLE: u16 = 0x20;

pub struct Track {
    pub bone: u32,
    pub positions: Keys<Vec3>,
    pub vectors: Keys<Vec3>,
    pub rotations: Keys<Quat>,
}

pub struct Clip {
    pub frames: u32,
    pub tracks: Vec<Track>,
}

struct Bytes<'a>(&'a [u8]);

impl Bytes<'_> {
    fn short(&self, at: usize) -> Option<u16> {
        Some(u16::from_be_bytes(self.0.get(at..at + 2)?.try_into().ok()?))
    }
    fn word(&self, at: usize) -> Option<u32> {
        Some(u32::from_be_bytes(self.0.get(at..at + 4)?.try_into().ok()?))
    }
    fn float(&self, at: usize) -> Option<f64> {
        Some(f64::from(f32::from_bits(self.word(at)?)))
    }
    fn signed(&self, at: usize) -> Option<f64> {
        Some(f64::from(self.short(at)? as i16))
    }
    fn tiny(&self, at: usize) -> Option<f64> {
        Some(f64::from(*self.0.get(at)? as i8))
    }
    /// Pointer and count of a channel; the hinge keeps its axis in the low half of the count.
    fn keys(&self, at: usize) -> Option<(usize, usize)> {
        Some((self.word(at)? as usize, self.word(at + 4)? as usize))
    }
}

pub fn multiply(a: Quat, b: Quat) -> Quat {
    [
        a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1],
        a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0],
        a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3],
        a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2],
    ]
}

fn about(axis: usize, angle: f64) -> Quat {
    let mut turn = [0.0, 0.0, 0.0, (angle * 0.5).cos()];
    turn[axis.min(2)] = (angle * 0.5).sin();
    turn
}

/// The original's order: Z, then Y, then X (0x827a46c8).
pub fn euler(angles: Vec3) -> Quat {
    multiply(multiply(about(2, angles[2]), about(1, angles[1])), about(0, angles[0]))
}

/// `a` to `b` by `share`, the short way. Example: halfway between a turn and itself is itself.
pub fn between(a: Quat, b: Quat, share: f64) -> Quat {
    let dot: f64 = a.iter().zip(b).map(|(x, y)| x * y).sum();
    let sign = if dot < 0.0 { -1.0 } else { 1.0 };
    let mixed: Vec<f64> = a.iter().zip(b).map(|(x, y)| x + (sign * y - x) * share).collect();
    let length = mixed.iter().map(|x| x * x).sum::<f64>().sqrt().max(1e-9);
    [mixed[0] / length, mixed[1] / length, mixed[2] / length, mixed[3] / length]
}

pub fn turn_at(keys: &Keys<Quat>, frame: f64) -> Option<Quat> {
    let (before, after, share) = around(keys, frame)?;
    Some(between(before, after, share))
}

pub fn point_at(keys: &Keys<Vec3>, frame: f64) -> Option<Vec3> {
    let (a, b, share) = around(keys, frame)?;
    Some([0, 1, 2].map(|axis| a[axis] + (b[axis] - a[axis]) * share))
}

fn around<T: Copy>(keys: &Keys<T>, frame: f64) -> Option<(T, T, f64)> {
    let next = keys.partition_point(|key| f64::from(key.0) <= frame);
    let before = keys.get(next.saturating_sub(1))?;
    let after = keys.get(next).unwrap_or(before);
    let span = f64::from(after.0) - f64::from(before.0);
    let share = if span > 0.0 { ((frame - f64::from(before.0)) / span).clamp(0.0, 1.0) } else { 0.0 };
    Some((before.1, after.1, share))
}

fn coarse_keys(raw: &Bytes, at: usize, scale: f64) -> Option<Keys<Quat>> {
    let (from, count) = raw.keys(at)?;
    let mut frame = 0;
    (0..count).map(|key| {
        let here = from + key * 4;
        frame += u32::from(*raw.0.get(here + 3)?);
        let angles = [raw.tiny(here)? * scale, raw.tiny(here + 1)? * scale, raw.tiny(here + 2)? * scale];
        Some((frame, euler(angles)))
    }).collect()
}

fn hinge_keys(raw: &Bytes, at: usize, scale: f64) -> Option<Keys<Quat>> {
    let from = raw.word(at)? as usize;
    let (count, axis) = (raw.short(at + 4)? as usize, raw.short(at + 6)? as usize);
    let mut frame = 0;
    (0..count).map(|key| {
        let here = from + key * 2;
        frame += u32::from(*raw.0.get(here + 1)?);
        Some((frame, about(axis, raw.tiny(here)? * scale)))
    }).collect()
}

/// Keys of three shorts: `wide` ones (0x0004) lead with the frame and carry 12 bytes of tangents.
fn short_keys(raw: &Bytes, at: usize, wide: bool) -> Option<Keys<Quat>> {
    let (from, count) = raw.keys(at)?;
    let (size, first, when) = if wide { (20, 2, 0) } else { (8, 0, 6) };
    let mut frame = 0;
    (0..count).map(|key| {
        let here = from + key * size;
        frame += u32::from(raw.short(here + when)?);
        let angles = [0, 2, 4].map(|part| raw.signed(here + first + part).unwrap_or(0.0) * SHORT);
        Some((frame, euler(angles)))
    }).collect()
}

fn position_keys(raw: &Bytes, at: usize) -> Option<Keys<Vec3>> {
    let (from, count) = raw.keys(at)?;
    let scale = raw.float(at + 8)?;
    let mut place = [raw.float(at + 12)?, raw.float(at + 16)?, raw.float(at + 20)?];
    let mut frame = 0;
    (0..count).map(|key| {
        let here = from + key * 4;
        for (axis, value) in place.iter_mut().enumerate() {
            *value += raw.tiny(here + axis)? * scale;
        }
        frame += u32::from(*raw.0.get(here + 3)?);
        Some((frame, place))
    }).collect()
}

/// The free vector (0x0100): each key is a step from the one before, like the positions. Read as places
/// they kept everyone within 8 cm of the origin: added up, who kneels goes down 56 cm (302400).
fn vector_keys(raw: &Bytes, at: usize) -> Option<Keys<Vec3>> {
    let (from, count) = raw.keys(at)?;
    let scale = raw.float(at + 8)?;
    let mut place = [raw.float(at + 12)?, raw.float(at + 16)?, raw.float(at + 20)?];
    let mut frame = 0;
    (0..count).map(|key| {
        let here = from + key * 8;
        for (axis, value) in place.iter_mut().enumerate() {
            *value += raw.signed(here + axis * 2)? * scale;
        }
        frame += u32::from(raw.short(here + 6)?);
        Some((frame, place))
    }).collect()
}

/// Coarse times residual, on the keys of both (0x827a43c0).
fn refine(coarse: Keys<Quat>, residual: Keys<Quat>) -> Keys<Quat> {
    if coarse.is_empty() || residual.is_empty() {
        return coarse;
    }
    let mut frames: Vec<u32> = coarse.iter().chain(&residual).map(|key| key.0).collect();
    frames.sort_unstable();
    frames.dedup();
    frames.into_iter().filter_map(|frame| {
        let when = f64::from(frame);
        Some((frame, multiply(turn_at(&coarse, when)?, turn_at(&residual, when)?)))
    }).collect()
}

fn rotations(raw: &Bytes, at: &dyn Fn(u16) -> Option<usize>) -> Option<Keys<Quat>> {
    let three = match (at(0x2000), at(0x4000)) {
        (Some(from), _) => short_keys(raw, from, false)?,
        (None, Some(from)) => coarse_keys(raw, from, COARSE)?,
        _ => Vec::new(),
    };
    if !three.is_empty() {
        let residual = match (at(0x1000), at(0x0010)) {
            (Some(from), _) => coarse_keys(raw, from, MIDDLE)?,
            (None, Some(from)) => coarse_keys(raw, from, FINE)?,
            _ => Vec::new(),
        };
        return Some(refine(three, residual));
    }
    if let Some(from) = at(0x0800) {
        let residual = match (at(0x0400), at(0x0008)) {
            (Some(from), _) => hinge_keys(raw, from, MIDDLE)?,
            (None, Some(from)) => hinge_keys(raw, from, FINE)?,
            _ => Vec::new(),
        };
        return Some(refine(hinge_keys(raw, from, COARSE)?, residual));
    }
    at(0x0004).map_or(Some(Vec::new()), |from| short_keys(raw, from, true))
}

fn track(raw: &Bytes, start: usize) -> Option<(Track, usize)> {
    let (flags, size) = (raw.short(start)?, raw.short(start + 2)? as usize);
    let width = if flags & SEEKABLE != 0 { 16 } else { 8 };
    let mut offsets: Vec<(u16, usize)> = Vec::new();
    let mut cursor = start + 8;
    for (flag, extra) in CHANNELS {
        if flags & flag != 0 {
            offsets.push((flag, cursor));
            cursor += width + extra + if flag == 0x8000 && width == 16 { 4 } else { 0 };
        }
    }
    let at = |flag: u16| offsets.iter().find(|entry| entry.0 == flag).map(|entry| entry.1);
    let read = Track {
        bone: raw.word(start + 4)?,
        positions: at(0x8000).map_or(Some(Vec::new()), |from| position_keys(raw, from))?,
        vectors: at(0x0100).map_or(Some(Vec::new()), |from| vector_keys(raw, from))?,
        rotations: rotations(raw, &at)?,
    };
    Some((read, size))
}

/// A clip from the bytes after its `YANM` tag and size.
pub fn decode(payload: &[u8]) -> Option<Clip> {
    let raw = Bytes(payload);
    let version = raw.short(0)?;
    let count = if version == 0x0400 { raw.short(2)? } else { version & 0xFF };
    let mut cursor = raw.word(4)? as usize;
    let mut tracks = Vec::new();
    for _ in 0..count {
        let (read, size) = track(&raw, cursor)?;
        tracks.push(read);
        cursor += size.max(8);
    }
    let last = |track: &Track| {
        let ends = [track.positions.last().map(|k| k.0), track.vectors.last().map(|k| k.0), track.rotations.last().map(|k| k.0)];
        ends.into_iter().flatten().max().unwrap_or(0)
    };
    Some(Clip { frames: tracks.iter().map(last).max().unwrap_or(0), tracks })
}

/// The name hash of a bone. Example: bone_hash("Bip Pelvis") == 0x347D3654.
pub fn bone_hash(name: &str) -> u32 {
    name.bytes().fold(0u32, |hash, byte| hash.rotate_left(7) ^ u32::from(byte))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn bones_are_named_like_the_original() {
        assert_eq!(bone_hash("Bip Pelvis"), 0x347D_3654);
    }

    #[test]
    fn a_free_vector_adds_up_its_steps() {
        let mut raw = vec![0, 0, 0, 24, 0, 0, 0, 2];
        for value in [0.5f32, 1.0, 0.0, 0.0] {
            raw.extend(value.to_be_bytes());
        }
        raw.extend([0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 2, 0, 3]);
        assert_eq!(vector_keys(&Bytes(&raw), 0), Some(vec![(0, [1.0, 0.0, 0.0]), (3, [3.0, 0.0, 1.0])]));
    }

    #[test]
    fn a_key_holds_before_and_after_and_is_shared_between() {
        let keys = vec![(10, [0.0, 0.0, 0.0]), (20, [2.0, 0.0, 0.0])];
        assert_eq!(point_at(&keys, 0.0), Some([0.0; 3]));
        assert_eq!(point_at(&keys, 15.0), Some([1.0, 0.0, 0.0]));
        assert_eq!(point_at(&keys, 99.0), Some([2.0, 0.0, 0.0]));
    }

    #[test]
    fn two_quarter_turns_make_a_half() {
        let half = multiply(about(1, PI / 2.0), about(1, PI / 2.0));
        assert!((half[1] - 1.0).abs() < 1e-9 && half[3].abs() < 1e-9);
    }
}
