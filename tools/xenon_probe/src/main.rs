//! Cuts a few functions of the original's memory image into an ELF that REA opens with the
//! Xenon language, plus the seeds and the script that decompiles them.
//!
//! Example: cargo run --release --manifest-path tools/xenon_probe/Cargo.toml -- \
//!     cutscene_pick_probe 0x822c5050 0x822c3b40
//! writes analysis/motion_assets/cutscene_pick_probe/{probe.elf,seeds.tsv,mapping.json,run.sh}.
//! Every address grows to its .pdata range; the MSVC save and restore helpers always go along.
use serde_json::{json, Value};
use sha2::{Digest, Sha256};
use std::{env, error::Error, fs, path::Path};

const IMAGE: &str = "extracted/default.memory.bin";
const PDATA: &str = "analysis/preparation_audit/pdata_candidates.json";
const HELPERS: (u32, u32) = (0x82EF_C800, 0x82EF_E800);
const ELF_HEADER: usize = 52;
const SEGMENT_HEADER: usize = 32;
const PAGE: usize = 4096;
const CODE_FLAGS: u32 = 0x6000_0020;

struct Section {
    name: String,
    rva: u32,
    size: u32,
    flags: u32,
}

struct Image {
    bytes: Vec<u8>,
    base: u32,
    sections: Vec<Section>,
}

fn little(bytes: &[u8], at: usize) -> u32 {
    u32::from_le_bytes(bytes[at..at + 4].try_into().expect("four bytes"))
}

fn read_image(bytes: Vec<u8>) -> Image {
    let pe = little(&bytes, 60) as usize;
    let count = u16::from_le_bytes([bytes[pe + 6], bytes[pe + 7]]) as usize;
    let table = pe + 24 + u16::from_le_bytes([bytes[pe + 20], bytes[pe + 21]]) as usize;
    let sections = (0..count).map(|index| read_section(&bytes, table + 40 * index)).collect();
    Image { base: little(&bytes, pe + 24 + 28), sections, bytes }
}

fn read_section(bytes: &[u8], at: usize) -> Section {
    let name = String::from_utf8_lossy(&bytes[at..at + 8]).trim_end_matches('\0').to_string();
    Section {
        name,
        size: little(bytes, at + 8),
        rva: little(bytes, at + 12),
        flags: little(bytes, at + 36),
    }
}

fn parse_hex(text: &str) -> Result<u32, Box<dyn Error>> {
    u32::from_str_radix(text.trim_start_matches("0x"), 16)
        .map_err(|_| format!("address {text:?}; expected 0x822c5050").into())
}

/// The function that holds `address`, by the unwind table, or a page when none does.
fn containing(pdata: &Value, address: u32) -> Result<(u32, u32), Box<dyn Error>> {
    for entry in pdata["entries"].as_array().ok_or("pdata without entries")? {
        let from = parse_hex(entry["entry"].as_str().unwrap_or_default())?;
        let to = parse_hex(entry["end_exclusive"].as_str().unwrap_or_default())?;
        if (from..to).contains(&address) {
            return Ok((from, to));
        }
    }
    Ok((address, address + PAGE as u32))
}

fn merge(mut ranges: Vec<(u32, u32)>) -> Vec<(u32, u32)> {
    ranges.sort_unstable();
    let mut merged: Vec<(u32, u32)> = Vec::new();
    for (from, to) in ranges {
        match merged.last_mut() {
            Some(last) if from <= last.1 => last.1 = last.1.max(to),
            _ => merged.push((from, to)),
        }
    }
    merged
}

fn permissions(flags: u32) -> u32 {
    4 | u32::from(flags & 0x2000_0000 != 0) | (2 * u32::from(flags & 0x8000_0000 != 0))
}

fn header(entry: u32, segments: usize) -> Vec<u8> {
    let mut out = b"\x7fELF\x01\x02\x01".to_vec();
    out.resize(16, 0);
    for half in [2u16, 20] {
        out.extend(half.to_be_bytes());
    }
    for word in [1u32, entry, ELF_HEADER as u32, 0, 0] {
        out.extend(word.to_be_bytes());
    }
    for half in [ELF_HEADER as u16, SEGMENT_HEADER as u16, segments as u16, 40, 0, 0] {
        out.extend(half.to_be_bytes());
    }
    out
}

fn carrier(image: &Image, entry: u32, parts: &[Section]) -> (Vec<u8>, Vec<Value>) {
    let mut elf = header(entry, parts.len());
    let mut body: Vec<u8> = Vec::new();
    let mut mapping = Vec::new();
    for part in parts {
        let offset = (PAGE + body.len()) as u32;
        let address = image.base + part.rva;
        body.extend(&image.bytes[part.rva as usize..(part.rva + part.size) as usize]);
        for word in [1, offset, address, address, part.size, part.size, permissions(part.flags), 1] {
            elf.extend(word.to_be_bytes());
        }
        mapping.push(json!({"name": part.name, "rva": part.rva, "size": part.size,
            "flags": part.flags, "elf_offset": offset, "address": address}));
    }
    elf.resize(PAGE, 0);
    elf.extend(body);
    (elf, mapping)
}

fn run_script(probe: &str) -> String {
    format!(
        "#!/bin/sh\nset -eu\ncd \"$(dirname \"$0\")/../../..\"\n\
        : \"${{REA_CLI_ENTRY:?Set the existing REA CLI entry}}\"\nprobe={probe}\n\
        node \"$REA_CLI_ENTRY\" decompile-all \"$PWD/$probe/probe.elf\" \\\n    \
        --output \"$PWD/$probe/functions\" --provider ghidra --format json \\\n    \
        > \"$probe/decompile_all.json\" 2> \"$probe/decompile_all.stderr.log\"\n"
    )
}

fn main() -> Result<(), Box<dyn Error>> {
    let args: Vec<String> = env::args().skip(1).collect();
    let (name, addresses) = args.split_first().ok_or("usage: xenon_probe <name> <0xaddress>…")?;
    let probe = format!("analysis/motion_assets/{name}");
    fs::create_dir(Path::new(&probe)).map_err(|why| format!("{probe}: {why}; a new name is needed"))?;
    let image = read_image(fs::read(IMAGE)?);
    let pdata: Value = serde_json::from_str(&fs::read_to_string(PDATA)?)?;
    let mut ranges = Vec::new();
    for address in addresses {
        ranges.push(containing(&pdata, parse_hex(address)?)?);
    }
    let mut seeds: Vec<u32> = ranges.iter().map(|range| range.0).collect();
    seeds.sort_unstable();
    seeds.dedup();
    ranges.push(HELPERS);
    let mut parts: Vec<Section> = Vec::new();
    for shared in image.sections.iter().filter(|part| part.name == ".rdata" || part.name == ".data") {
        parts.push(Section { name: shared.name.clone(), ..*shared });
    }
    for (from, to) in merge(ranges) {
        let name = format!("probe_{from:x}");
        parts.push(Section { name, rva: from - image.base, size: to - from, flags: CODE_FLAGS });
    }
    let (elf, mapping) = carrier(&image, seeds[0], &parts);
    let digest = format!("{:x}", Sha256::digest(&elf));
    let summary = json!({"authority": "analyst-selected static fixture; not original executable",
        "language_id": "PowerPC:BE:64:Xenon", "carrier_sha256": digest,
        "requested_functions": addresses, "segments": mapping,
        "seeds": seeds.iter().map(|seed| format!("{seed:#x}")).collect::<Vec<_>>()});
    let rows: String = seeds.iter().map(|seed| format!("{seed:#x}\tfunction\n")).collect();
    fs::write(format!("{probe}/probe.elf"), elf)?;
    fs::write(format!("{probe}/seeds.tsv"), rows)?;
    fs::write(format!("{probe}/run.sh"), run_script(&probe))?;
    fs::write(format!("{probe}/mapping.json"), serde_json::to_string_pretty(&summary)? + "\n")?;
    println!("{probe}: {} functions, {digest}", seeds.len());
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn neighbours_become_one_range() {
        assert_eq!(merge(vec![(40, 50), (10, 20), (20, 30)]), vec![(10, 30), (40, 50)]);
    }

    #[test]
    fn code_is_read_and_run_but_not_written() {
        assert_eq!(permissions(CODE_FLAGS), 5);
        assert_eq!(permissions(0xC000_0040), 6);
    }

    #[test]
    fn the_header_has_the_size_the_segments_start_at() {
        assert_eq!(header(0x8220_0000, 3).len(), ELF_HEADER);
    }
}
