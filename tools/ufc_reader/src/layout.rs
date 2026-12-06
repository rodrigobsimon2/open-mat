//! Where the original game's ragdolls live in guest memory.
//!
//! A ragdoll object starts with the vtable word 0x82136e54 (one per fighter
//! and one for the referee). From it (REA + runtime captures, 06/12/2026):
//! - `+0x0c` -> instance, whose `+8` -> array of the 27 `hkpRigidBody`
//!   pointers; each body's transform (rotation + position) is at `+0xf0`;
//! - `+0xf4`, `+0xf8`, `+0xfc` -> pose buffers of 28 bones x 32 bytes
//!   (quaternion xyzw + position); `+0xfc` is the target the ragdoll chases.
//! Guest memory is big-endian.

/// Ragdoll object vtable in the original executable.
pub const RAGDOLL_VTABLE: u32 = 0x8213_6E54;
pub const BODY_COUNT: usize = 27;
pub const HEAD_SIZE: u32 = 0x100;
pub const POSE_OFFSETS: [u32; 3] = [0xF4, 0xF8, 0xFC];
pub const POSE_SIZE: u32 = 28 * 32;
pub const BODY_TRANSFORM: u32 = 0xF0;
pub const BODY_SIZE: u32 = 0x40;

/// Read access to the game's guest address space.
pub trait GuestMemory {
    /// `len` bytes at guest `address`, or None when the range is not mapped.
    fn read(&self, address: u32, len: usize) -> Option<Vec<u8>>;

    /// Big-endian word at `address`; None when unmapped.
    /// Example: mem.word(0xacd2a76c) -> Some(0xacd2a900)
    fn word(&self, address: u32) -> Option<u32> {
        let raw = self.read(address, 4)?;
        Some(u32::from_be_bytes([raw[0], raw[1], raw[2], raw[3]]))
    }
}

/// One guest range read every frame, named for the offline decoder.
#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Range {
    pub label: String,
    pub address: u32,
    pub size: u32,
}

/// A resolved ragdoll object and the ranges captured for it.
#[derive(Clone, Debug, PartialEq, Eq)]
pub struct RagdollObject {
    pub at: u32,
    pub ranges: Vec<Range>,
}

fn nonzero(word: Option<u32>) -> Option<u32> {
    word.filter(|value| *value != 0)
}

/// The 27 body pointers of the ragdoll at `at`, or None if any is missing.
fn body_pointers(mem: &dyn GuestMemory, at: u32) -> Option<Vec<u32>> {
    let instance = nonzero(mem.word(at.wrapping_add(0x0C)))?;
    let array = nonzero(mem.word(instance.wrapping_add(8)))?;
    (0..BODY_COUNT as u32)
        .map(|index| nonzero(mem.word(array.wrapping_add(4 * index))))
        .collect()
}

/// Ranges of the ragdoll object at `at`: head, three poses, 27 bodies.
/// None when a pointer does not resolve (a stale vtable copy, a freed object).
pub fn object_ranges(mem: &dyn GuestMemory, at: u32) -> Option<Vec<Range>> {
    let bodies = body_pointers(mem, at)?;
    let mut ranges = vec![Range { label: "head".into(), address: at, size: HEAD_SIZE }];
    for offset in POSE_OFFSETS {
        let pose = nonzero(mem.word(at.wrapping_add(offset)))?;
        ranges.push(Range { label: format!("pose_{offset:x}"), address: pose, size: POSE_SIZE });
    }
    for (index, body) in bodies.iter().enumerate() {
        let address = body.wrapping_add(BODY_TRANSFORM);
        ranges.push(Range { label: format!("body_{index:02}"), address, size: BODY_SIZE });
    }
    Some(ranges)
}

/// Guest addresses of 4-byte-aligned `needle` words in a chunk read at `chunk_start`.
/// Example: find_words(0x1000, &[0, 0, 0, 0, 0x82, 0x13, 0x6e, 0x54], RAGDOLL_VTABLE) -> [0x1004]
pub fn find_words(chunk_start: u32, bytes: &[u8], needle: u32) -> Vec<u32> {
    let pattern = needle.to_be_bytes();
    bytes
        .chunks_exact(4)
        .enumerate()
        .filter(|(_, word)| *word == pattern)
        .map(|(index, _)| chunk_start.wrapping_add(4 * index as u32))
        .collect()
}

/// Every resolvable ragdoll object between guest `start` and `end`, read in `chunk` steps.
pub fn find_ragdolls(mem: &dyn GuestMemory, start: u32, end: u32, chunk: u32) -> Vec<RagdollObject> {
    let mut objects = Vec::new();
    let mut at = start;
    while at < end {
        if let Some(bytes) = mem.read(at, chunk as usize) {
            for candidate in find_words(at, &bytes, RAGDOLL_VTABLE) {
                if let Some(ranges) = object_ranges(mem, candidate) {
                    objects.push(RagdollObject { at: candidate, ranges });
                }
            }
        }
        at = match at.checked_add(chunk) {
            Some(next) => next,
            None => break,
        };
    }
    objects
}

/// layout.json for the offline decoder: objects in capture order with their ranges.
pub fn layout_json(objects: &[RagdollObject]) -> String {
    let rows: Vec<String> = objects
        .iter()
        .map(|object| {
            let ranges: Vec<String> = object
                .ranges
                .iter()
                .map(|r| format!("[\"{}\", {}, {}]", r.label, r.address, r.size))
                .collect();
            format!("  {{\"at\": {}, \"ranges\": [{}]}}", object.at, ranges.join(", "))
        })
        .collect();
    format!("[\n{}\n]\n", rows.join(",\n"))
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::collections::HashMap;

    /// Word-addressed fake guest memory.
    struct FakeGuest {
        words: HashMap<u32, u32>,
    }

    impl GuestMemory for FakeGuest {
        fn read(&self, address: u32, len: usize) -> Option<Vec<u8>> {
            let mut out = Vec::with_capacity(len);
            for offset in (0..len as u32).step_by(4) {
                let word = self.words.get(&(address + offset)).copied().unwrap_or(0);
                out.extend_from_slice(&word.to_be_bytes());
            }
            out.truncate(len);
            Some(out)
        }
    }

    fn guest_with_ragdoll(at: u32) -> FakeGuest {
        let mut words = HashMap::new();
        words.insert(at, RAGDOLL_VTABLE);
        words.insert(at + 0x0C, 0x9000_0000);
        words.insert(0x9000_0008, 0x9100_0000);
        for index in 0..BODY_COUNT as u32 {
            words.insert(0x9100_0000 + 4 * index, 0x9200_0000 + 0x400 * index);
        }
        for (index, offset) in POSE_OFFSETS.iter().enumerate() {
            words.insert(at + offset, 0x9300_0000 + 0x1000 * index as u32);
        }
        FakeGuest { words }
    }

    #[test]
    fn resolves_head_poses_and_bodies() {
        let guest = guest_with_ragdoll(0xA800_0100);
        let ranges = object_ranges(&guest, 0xA800_0100).expect("resolves");
        assert_eq!(ranges.len(), 1 + 3 + BODY_COUNT);
        assert_eq!(ranges[0], Range { label: "head".into(), address: 0xA800_0100, size: HEAD_SIZE });
        assert_eq!(ranges[3].label, "pose_fc");
        assert_eq!(ranges[4].address, 0x9200_0000 + BODY_TRANSFORM);
        assert_eq!(ranges[30].label, "body_26");
    }

    #[test]
    fn missing_body_pointer_rejects_the_object() {
        let mut guest = guest_with_ragdoll(0xA800_0100);
        guest.words.remove(&(0x9100_0000 + 4 * 5));
        assert!(object_ranges(&guest, 0xA800_0100).is_none());
    }

    #[test]
    fn finds_only_aligned_vtables() {
        let bytes = [0x82, 0x13, 0x6E, 0x54, 0x00, 0x82, 0x13, 0x6E, 0x54, 0, 0, 0];
        assert_eq!(find_words(0x1000, &bytes, RAGDOLL_VTABLE), vec![0x1000]);
    }

    #[test]
    fn scan_finds_the_ragdoll_and_skips_stale_copies() {
        let mut guest = guest_with_ragdoll(0xA800_0100);
        guest.words.insert(0xA800_0800, RAGDOLL_VTABLE); // a copy with no object behind it
        let found = find_ragdolls(&guest, 0xA800_0000, 0xA801_0000, 0x1000);
        assert_eq!(found.len(), 1);
        assert_eq!(found[0].at, 0xA800_0100);
    }

    #[test]
    fn layout_json_lists_ranges() {
        let guest = guest_with_ragdoll(0xA800_0100);
        let found = find_ragdolls(&guest, 0xA800_0000, 0xA800_1000, 0x1000);
        let json = layout_json(&found);
        assert!(json.contains("\"at\": 2818572544"));
        assert!(json.contains("[\"pose_f4\", 2466250752, 896]"));
    }
}
