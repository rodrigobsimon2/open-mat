//! The original's commentary: which lines each dialogue event can say, and the lines as sound.
//!
//! Example: cargo run --release --manifest-path tools/ufc_commentary/Cargo.toml -- \
//!     lines "extracted/sound/english(us)" lines.tsv
//! writes `event<TAB>situation<TAB>container<TAB>file` for every line, the situation as
//! `argument=value` with the names that are known (`submission_type=kimura`); then
//!     wavs "extracted/sound/english(us)" ids.txt folder 16000
//! decodes the files listed, one id a line; then
//!     reel list.tsv folder out.mp3
//! joins the lines of `chapter<TAB>id<TAB>text`, decoded at 48000, with their index in out.txt.
mod banks;
mod names;
mod reel;
mod sound;

use banks::Banks;
use rayon::prelude::*;
use std::{env, error::Error, fs, path::Path};

fn lines(folder: &Path, out: &str) -> Result<(), Box<dyn Error>> {
    let banks = Banks::read(folder)?;
    let mut rows = String::new();
    for dialogue in banks.dialogues() {
        let arguments: Vec<String> = banks.arguments(dialogue).iter().map(|id| names::of(*id)).collect();
        for way in banks.ways(dialogue) {
            let keys: Vec<String> = arguments.iter().zip(&way.keys).filter(|(_, key)| **key != 0).map(|(name, key)| format!("{name}={}", names::of(*key))).collect();
            for file in banks.files(way.node) {
                rows += &format!("{dialogue:08x}\t{}\t{:08x}\t{file}\n", keys.join(","), way.node);
            }
        }
    }
    fs::write(out, rows)?;
    Ok(())
}

fn wavs(folder: &Path, list: &str, out: &Path, rate: u32) -> Result<(), Box<dyn Error>> {
    fs::create_dir_all(out)?;
    let ids: Vec<String> = fs::read_to_string(list)?.lines().map(str::to_string).collect();
    let failed: Vec<String> = ids.par_iter().filter_map(|id| {
        let to = out.join(format!("{id}.wav"));
        if to.exists() { None } else { sound::decode(&folder.join(format!("{id}.wem")), &to, rate).err() }
    }).collect();
    println!("{} files, {} failed", ids.len(), failed.len());
    failed.iter().take(5).for_each(|why| eprintln!("{why}"));
    Ok(())
}

fn main() -> Result<(), Box<dyn Error>> {
    let args: Vec<String> = env::args().skip(1).collect();
    match args.iter().map(String::as_str).collect::<Vec<_>>()[..] {
        ["lines", folder, out] => lines(Path::new(folder), out),
        ["wavs", folder, list, out, rate] => wavs(Path::new(folder), list, Path::new(out), rate.parse()?),
        ["reel", list, wavs, out] => {
            println!("{}", reel::join(list, Path::new(wavs), Path::new(out))?);
            Ok(())
        }
        _ => Err("expected: lines <bank folder> <out.tsv> | wavs <folder> <ids.txt> <out folder> <rate> | reel <list.tsv> <wavs> <out.mp3>".into()),
    }
}
