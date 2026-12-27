//! The self-describing container of EA's ANT assets: GD.STRM > GD.REFL (types) + GD.DATA (objects).
//!
//! Layout observed in `ufc_f2p.cba` (little endian) and `ufc_f2p_fighters_common.cba` (big endian)
//! of EA Sports UFC mobile 1.9.3786573.

use std::collections::HashMap;

const REFL_BASE: usize = 0x20;
/// Identity of an asset inside a bank.
pub type Guid = [u8; 16];

const DATA_TAG: &[u8] = b"GD.DATA";

#[derive(Debug, Clone)]
struct Field {
    name: String,
    offset: usize,
    element_size: usize,
    layout: u64,
}

#[derive(Debug, Clone)]
struct Layout {
    name: String,
    size: usize,
    align: usize,
    fields: Vec<Field>,
}

pub struct Bank {
    data: Vec<u8>,
    big: bool,
    by_hash: HashMap<u32, u64>,
    layouts: HashMap<u64, Layout>,
    blocks: Vec<usize>,
}

impl Bank {
    /// Parses the types and finds the objects; fields are decoded on demand.
    pub fn parse(data: Vec<u8>) -> Result<Bank, String> {
        if data.len() < 0x28 || &data[..7] != b"GD.STRM" {
            return Err(format!("expected a GD.STRM bank, got {:?}", data.get(..8)));
        }
        let big = data[7] == b'b';
        let mut bank = Bank { data, big, by_hash: HashMap::new(), layouts: HashMap::new(), blocks: Vec::new() };
        for index in 0..bank.u64(REFL_BASE) as usize {
            let offset = bank.u64(REFL_BASE + 8 + 8 * index);
            bank.read_layout(offset);
        }
        bank.find_blocks();
        Ok(bank)
    }

    fn bytes<const N: usize>(&self, at: usize) -> [u8; N] {
        let mut raw: [u8; N] = self.data[at..at + N].try_into().expect("slice of N bytes");
        if self.big {
            raw.reverse();
        }
        raw
    }

    fn u16(&self, at: usize) -> u16 {
        u16::from_le_bytes(self.bytes(at))
    }

    fn u32(&self, at: usize) -> u32 {
        u32::from_le_bytes(self.bytes(at))
    }

    fn u64(&self, at: usize) -> u64 {
        u64::from_le_bytes(self.bytes(at))
    }

    fn raw_guid(&self, at: usize) -> Guid {
        self.data[at..at + 16].try_into().expect("slice of 16 bytes")
    }

    fn text(&self, at: usize) -> String {
        let length = self.data[at..].iter().position(|byte| *byte == 0).unwrap_or(0);
        String::from_utf8_lossy(&self.data[at..at + length]).into_owned()
    }

    fn read_layout(&mut self, offset: u64) {
        let at = REFL_BASE + offset as usize;
        let (low, high) = (self.u32(at) as i32, self.u32(at + 4) as i32);
        let names = at + self.u32(at + 16) as usize;
        let count = (high - low + 1).max(0) as usize;
        let layout = Layout {
            name: self.text(names + 1),
            size: self.u32(at + 8) as usize,
            align: self.u32(at + 12).max(1) as usize,
            fields: (0..count).map(|k| self.read_field(at + 32 + 32 * k, names)).collect(),
        };
        self.by_hash.insert(self.u32(at + 28), offset);
        self.layouts.insert(offset, layout);
    }

    fn read_field(&self, at: usize, names: usize) -> Field {
        Field {
            name: self.text(names + self.u32(at + 12) as usize),
            element_size: self.u32(at + 4) as usize,
            offset: self.u32(at + 8) as usize,
            layout: self.u64(at + 24),
        }
    }

    fn find_blocks(&mut self) {
        let mut at = 16 + self.u32(24) as usize;
        while at + 48 <= self.data.len() {
            if !self.data[at..].starts_with(DATA_TAG) {
                let next = self.data[at..].windows(DATA_TAG.len()).position(|bytes| bytes == DATA_TAG);
                let Some(skip) = next else { return };
                at += skip;
            }
            self.blocks.push(at + 16);
            at += (self.u32(at + 8) as usize).max(16);
        }
    }

    /// The object whose header starts at `start`: the hash of its type, then where its fields begin.
    fn object(&self, start: usize) -> Option<Object<'_>> {
        let hash = self.u64(start + 16) as u32;
        let layout = &self.layouts[self.by_hash.get(&hash)?];
        Some(Object { bank: self, start, at: start + self.u16(start + 28) as usize, layout })
    }

    /// Every object of one type, in file order: `bank.objects("DctAnimationAsset")`.
    pub fn objects<'a>(&'a self, kind: &'a str) -> impl Iterator<Item = Object<'a>> + 'a {
        self.blocks.iter().filter_map(|start| self.object(*start)).filter(move |object| object.layout.name == kind)
    }

    pub fn object_count(&self) -> usize {
        self.blocks.len()
    }

    pub fn type_count(&self) -> usize {
        self.layouts.len()
    }
}

/// One object, or one element of an array of structs. Array offsets count from `start`.
#[derive(Clone, Copy)]
pub struct Object<'a> {
    bank: &'a Bank,
    start: usize,
    at: usize,
    layout: &'a Layout,
}

impl<'a> Object<'a> {
    /// The field, here or in the base object, with the position of its value.
    fn field(&self, name: &str) -> Option<(Object<'a>, usize, &'a Field)> {
        if let Some(field) = self.layout.fields.iter().find(|field| field.name == name) {
            return Some((*self, self.at + field.offset, field));
        }
        let link = self.layout.fields.iter().find(|field| field.name == "__base")?;
        match self.bank.u64(self.at + link.offset) as usize {
            0 => None,
            offset => self.bank.object(self.start + offset)?.field(name),
        }
    }

    /// Unsigned value of one, two or four bytes; 0 when the type has no such field.
    pub fn uint(&self, name: &str) -> u32 {
        match self.field(name) {
            Some((_, at, field)) if field.element_size == 1 => self.bank.data[at] as u32,
            Some((_, at, field)) if field.element_size == 2 => self.bank.u16(at) as u32,
            Some((_, at, _)) => self.bank.u32(at),
            None => 0,
        }
    }

    /// Position and length of an array: count, capacity and offset.
    fn span(&self, name: &str) -> Option<(usize, usize, &'a Field)> {
        let (owner, at, field) = self.field(name)?;
        Some((owner.start + self.bank.u64(at + 8) as usize, self.bank.u32(at) as usize, field))
    }

    pub fn bytes(&self, name: &str) -> &'a [u8] {
        self.span(name).map_or(&[], |(at, length, _)| &self.bank.data[at..at + length])
    }

    pub fn text(&self, name: &str) -> String {
        String::from_utf8_lossy(self.bytes(name)).trim_end_matches('\0').to_string()
    }

    pub fn u16s(&self, name: &str) -> Vec<u16> {
        let Some((at, length, _)) = self.span(name) else { return Vec::new() };
        (0..length).map(|k| self.bank.u16(at + 2 * k)).collect()
    }

    pub fn float(&self, name: &str) -> f32 {
        self.field(name).map_or(0.0, |(_, at, _)| f32::from_bits(self.bank.u32(at)))
    }

    /// The 16 bytes that name an asset; other assets point to it with the same bytes.
    pub fn guid(&self, name: &str) -> Guid {
        self.field(name).map_or([0; 16], |(_, at, _)| self.bank.raw_guid(at))
    }

    pub fn guids(&self, name: &str) -> Vec<Guid> {
        let Some((at, length, _)) = self.span(name) else { return Vec::new() };
        (0..length).map(|k| self.bank.raw_guid(at + 16 * k)).collect()
    }

    /// A struct stored inside this one, such as the Vector3 of a default value.
    pub fn inner(&self, name: &str) -> Option<Object<'a>> {
        let (owner, at, field) = self.field(name)?;
        let layout = self.bank.layouts.get(&field.layout)?;
        Some(Object { bank: self.bank, start: owner.start, at, layout })
    }

    /// The floats of a struct in the order they are stored: `value.floats()` of a Vector3 is x, y, z.
    pub fn floats(&self) -> Vec<f32> {
        let mut places: Vec<usize> = self.layout.fields.iter().map(|field| self.at + field.offset).collect();
        places.sort_unstable();
        places.into_iter().map(|at| f32::from_bits(self.bank.u32(at))).collect()
    }

    /// The elements of an array of structs, such as the joints of a skeleton.
    pub fn items(&self, name: &str) -> Vec<Object<'a>> {
        let Some((at, length, field)) = self.span(name) else { return Vec::new() };
        let Some(layout) = self.bank.layouts.get(&field.layout) else { return Vec::new() };
        let step = layout.size.div_ceil(layout.align) * layout.align;
        (0..length).map(|k| Object { bank: self.bank, start: self.start, at: at + step * k, layout }).collect()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn put(target: &mut [u8], at: usize, words: &[u32]) {
        for (k, word) in words.iter().enumerate() {
            target[at + 4 * k..at + 4 * k + 4].copy_from_slice(&word.to_le_bytes());
        }
    }

    /// A bank with the type `Clip { Keys: u16 }` and one object of it.
    fn tiny_bank() -> Vec<u8> {
        let mut file = vec![0u8; 0x130];
        file[..8].copy_from_slice(b"GD.STRMl");
        file[0x10..0x18].copy_from_slice(b"GD.REFLl");
        put(&mut file, 0x18, &[0xD0, 0, 1, 0, 0x20, 0]);
        put(&mut file, 0x40, &[0, 0, 2, 2, 64, 0, 0, 0xABCD]);
        put(&mut file, 0x60, &[5, 2, 0, 6, 1, 0, 0, 0]);
        file[0x80..0x8b].copy_from_slice(b"\0Clip\0Keys\0");
        file[0xE0..0xE8].copy_from_slice(b"GD.DATAl");
        put(&mut file, 0xE8, &[0x40, 0x30]);
        put(&mut file, 0x100, &[0xABCD, 0, 0, 0x20]);
        put(&mut file, 0x110, &[77]);
        file
    }

    #[test]
    fn reads_an_object_through_its_own_type() {
        let bank = Bank::parse(tiny_bank()).unwrap();
        let clips: Vec<Object> = bank.objects("Clip").collect();
        assert_eq!((bank.type_count(), bank.object_count(), clips.len()), (1, 1, 1));
        assert_eq!(clips[0].uint("Keys"), 77);
        assert_eq!(clips[0].uint("Missing"), 0);
    }

    #[test]
    fn refuses_another_format() {
        assert!(Bank::parse(vec![0; 64]).is_err());
    }
}
