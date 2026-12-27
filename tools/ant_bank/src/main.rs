//! ant_bank: reads EA's ANT animation banks (.cba) and turns their clips into the project's.
//!
//! Usage (from the repo root), with `cargo run --release --manifest-path tools/ant_bank/Cargo.toml --`:
//!   check <bank.cba>                         every clip decodes cleanly?
//!   list <bank.cba> [filter]                 names, frames and channels
//!   glb <bank.cba> <filter> <folder>         each clip as a GLB: one fighter, in metres, at 60 fps
//!   pairs <bank.cba> <body.json> <pairs.tsv> <output> [filter]
//!       the pairs of the list on our skeleton, out of each other: <output>.json and <output>.f32
//!       (body.json comes from godot/tools/export_caf_body.gd)

use ant_bank::bank::{Bank, Object};
use ant_bank::body::Body;
use ant_bank::dct::{DctClip, PADDING_BITS};
use ant_bank::rig::Rig;
use ant_bank::{glb, pairs};
use rayon::prelude::*;
use std::path::Path;

const USAGE: &str = "usage: ant_bank check|list|glb|pairs <bank.cba> ... (see the top of src/main.rs)";
/// Rate of every ClipController of the bank.
const FPS: f32 = 60.0;

/// Mean distance of the clip's quaternions from length 1; `None` for a clip without any.
fn norm_error(clip: &DctClip) -> Option<f64> {
    let frames = clip.frames();
    let lengths = frames.iter().flat_map(|frame| &frame[..clip.quats]);
    let errors: Vec<f64> = lengths.map(|q| (q.iter().map(|v| v * v).sum::<f32>().sqrt() - 1.0).abs() as f64).collect();
    (!errors.is_empty()).then(|| errors.iter().sum::<f64>() / errors.len() as f64)
}

fn check(bank: &Bank, assets: &[Object]) -> Result<(), String> {
    let clips: Vec<DctClip> = assets.iter().map(DctClip::read).collect::<Result<_, _>>()?;
    let misread = clips.iter().filter(|clip| !PADDING_BITS.contains(&clip.spare_bits())).count();
    let mut errors: Vec<f64> = clips.par_iter().filter_map(norm_error).collect();
    errors.sort_by(f64::total_cmp);
    println!("{} types, {} objects, {} clips, {misread} with the wrong padding", bank.type_count(), bank.object_count(), clips.len());
    if let (Some(median), Some(worst)) = (errors.get(errors.len() / 2), errors.last()) {
        println!("quaternion length off by {median:.6} (median clip), {worst:.6} (worst clip)");
    }
    Ok(())
}

fn list(assets: &[Object]) {
    for asset in assets {
        println!("{}\t{}\t{}", pairs::name_of(asset), asset.uint("EndFrame") + 1, asset.uint("NumQuats"));
    }
}

fn export(assets: &[Object], rig: &Rig, folder: &Path) -> Result<(), String> {
    std::fs::create_dir_all(folder).map_err(|error| format!("{}: {error}", folder.display()))?;
    assets.par_iter().try_for_each(|asset| {
        let motion = rig.motion(asset, &DctClip::read(asset)?)?;
        let path = folder.join(format!("{}.glb", pairs::name_of(asset)));
        let file = glb::write(&pairs::name_of(asset), &rig.joints, &motion, FPS);
        std::fs::write(&path, file).map_err(|error| format!("{}: {error}", path.display()))
    })
}

fn text(path: &str) -> Result<String, String> {
    std::fs::read_to_string(path).map_err(|error| format!("{path}: {error}"))
}

fn run(args: &[&str]) -> Result<(), String> {
    let (command, path) = args.first().zip(args.get(1)).ok_or(USAGE)?;
    let bank = Bank::parse(std::fs::read(path).map_err(|error| format!("{path}: {error}"))?)?;
    let assets: Vec<Object> = bank.objects("DctAnimationAsset").collect();
    let named = |filter: &str| -> Vec<Object> { assets.iter().copied().filter(|asset| pairs::name_of(asset).contains(filter)).collect() };
    match (*command, &args[2..]) {
        ("check", []) => check(&bank, &assets),
        ("list", []) => Ok(list(&assets)),
        ("list", [filter]) => Ok(list(&named(filter))),
        ("glb", [filter, folder]) => export(&named(filter), &Rig::read(&bank)?, Path::new(folder)),
        ("pairs", [body, table, output, filter @ ..]) => {
            let wanted = pairs::wanted(&text(table)?, filter.first().copied().unwrap_or(""))?;
            let rig = Rig::read(&bank)?;
            pairs::convert(&pairs::takes(&assets, &rig, &wanted)?, &rig.joints, &Body::parse(&text(body)?)?, true, output)
        }
        _ => Err(USAGE.into()),
    }
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if let Err(error) = run(&args.iter().map(String::as_str).collect::<Vec<&str>>()) {
        eprintln!("{error}");
        std::process::exit(1);
    }
}
