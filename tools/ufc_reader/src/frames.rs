//! frames.bin: one record per tick, written while the operator plays.
//!
//! Record = i64 little-endian microseconds since the stream started, then the
//! bytes of every range of every object, in layout.json order. An unreadable
//! range is written as zeros (the head's vtable word then reads 0, which the
//! decoder uses to drop the object for that frame).

use std::io::{self, Write};

use crate::layout::{GuestMemory, RagdollObject};

pub const STAMP_SIZE: usize = 8;

/// Bytes per record for these objects.
pub fn frame_size(objects: &[RagdollObject]) -> usize {
    STAMP_SIZE + objects.iter().flat_map(|o| &o.ranges).map(|r| r.size as usize).sum::<usize>()
}

/// Writes one record; returns how many ranges could not be read.
pub fn write_frame(out: &mut dyn Write, stamp_us: i64, mem: &dyn GuestMemory, objects: &[RagdollObject]) -> io::Result<usize> {
    out.write_all(&stamp_us.to_le_bytes())?;
    let mut missing = 0;
    for range in objects.iter().flat_map(|o| &o.ranges) {
        match mem.read(range.address, range.size as usize) {
            Some(bytes) => out.write_all(&bytes)?,
            None => {
                missing += 1;
                out.write_all(&vec![0u8; range.size as usize])?;
            }
        }
    }
    Ok(missing)
}

/// Timing of a finished stream, printed for the operator.
#[derive(Debug, Default, PartialEq)]
pub struct StreamStats {
    pub frames: u64,
    pub missing_ranges: u64,
    pub first_us: i64,
    pub last_us: i64,
    pub max_gap_us: i64,
}

impl StreamStats {
    pub fn add(&mut self, stamp_us: i64, missing: usize) {
        if self.frames == 0 {
            self.first_us = stamp_us;
        } else {
            self.max_gap_us = self.max_gap_us.max(stamp_us - self.last_us);
        }
        self.last_us = stamp_us;
        self.frames += 1;
        self.missing_ranges += missing as u64;
    }

    /// Mean frames per second over the stream.
    /// Example: 31 frames over 1 s -> 30.0
    pub fn rate_hz(&self) -> f64 {
        let span = (self.last_us - self.first_us) as f64 / 1e6;
        if self.frames < 2 || span <= 0.0 {
            return 0.0;
        }
        (self.frames - 1) as f64 / span
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::layout::Range;

    struct OneRangeGuest;

    impl GuestMemory for OneRangeGuest {
        fn read(&self, address: u32, len: usize) -> Option<Vec<u8>> {
            (address == 0x10).then(|| vec![0xAB; len])
        }
    }

    fn objects() -> Vec<RagdollObject> {
        let ranges = vec![
            Range { label: "head".into(), address: 0x10, size: 4 },
            Range { label: "pose_f4".into(), address: 0x20, size: 2 },
        ];
        vec![RagdollObject { at: 0x10, ranges }]
    }

    #[test]
    fn record_is_stamp_then_ranges_with_zero_fill() {
        let mut out = Vec::new();
        let missing = write_frame(&mut out, 33_000, &OneRangeGuest, &objects()).unwrap();
        assert_eq!(missing, 1);
        assert_eq!(out.len(), frame_size(&objects()));
        assert_eq!(&out[..8], &33_000i64.to_le_bytes());
        assert_eq!(&out[8..12], &[0xAB; 4]);
        assert_eq!(&out[12..], &[0, 0]);
    }

    #[test]
    fn stats_rate_and_gap() {
        let mut stats = StreamStats::default();
        for (index, stamp) in [0, 33_000, 66_000, 150_000].iter().enumerate() {
            stats.add(*stamp, index % 2);
        }
        assert_eq!(stats.frames, 4);
        assert_eq!(stats.max_gap_us, 84_000);
        assert_eq!(stats.missing_ranges, 2);
        assert!((stats.rate_hz() - 20.0).abs() < 1e-9);
    }
}
