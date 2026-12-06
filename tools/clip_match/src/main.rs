//! clip_match: which original clip (and frame) each captured ragdoll pose comes from.
//!
//! Usage (from the repo root, after `python3 -m tools.clip_library`):
//!   cargo run --release --manifest-path tools/clip_match/Cargo.toml -- \
//!     <capture_dir> analysis/cache/clip_library <out.tsv> [--step 1]
//! Every moving ragdoll of the capture is compared, as played and mirrored,
//! with every frame of every clip; out.tsv gets one line per fighter and frame.

use std::fs::File;
use std::io::{BufWriter, Write};
use std::path::PathBuf;
use std::time::Instant;

use clip_match::capture::{self, CapturedFighter};
use clip_match::library::{self, Library};
use clip_match::pose::{mirror_name, mirror_pose, Quat};
use clip_match::search::{nearest, Match};

/// Root-chain bones left out of the score, as in the forensics (world facing differs per bout).
const UNSCORED: [&str; 2] = ["Bip Pelvis", "Bip Spine"];

struct Args {
    capture: PathBuf,
    library: PathBuf,
    out: PathBuf,
    step: usize,
}

fn parse(args: &[String]) -> Result<Args, String> {
    let usage = "usage: clip_match <capture_dir> <library_prefix> <out.tsv> [--step 1]";
    if args.len() != 3 && args.len() != 5 {
        return Err(usage.into());
    }
    let step = match args.get(3).map(String::as_str) {
        None => 1,
        Some("--step") => args[4].parse().map_err(|_| format!("--step must be a positive integer, got {:?}", args[4]))?,
        Some(other) => return Err(format!("unknown option {other:?}; {usage}")),
    };
    Ok(Args { capture: args[0].clone().into(), library: args[1].clone().into(), out: args[2].clone().into(), step: step.max(1) })
}

/// Flat bones x xyzw of the scored bones only.
fn scored(pose: &[Quat], keep: &[usize]) -> Vec<f32> {
    keep.iter().flat_map(|&b| pose[b]).collect()
}

fn library_rows(lib: &Library, keep: &[usize]) -> Vec<f32> {
    (0..lib.rows()).flat_map(|r| scored(lib.row(r), keep)).collect()
}

fn run(args: Args) -> Result<(), String> {
    let clock = Instant::now();
    let lib = library::load(&args.library)?;
    let keep: Vec<usize> = (0..lib.bones.len()).filter(|&b| !UNSCORED.contains(&lib.bones[b].as_str())).collect();
    let partner: Vec<usize> = lib
        .bones
        .iter()
        .map(|b| lib.bones.iter().position(|o| *o == mirror_name(b)).ok_or_else(|| format!("no mirror bone for {b}")))
        .collect::<Result<_, _>>()?;
    let rows = library_rows(&lib, &keep);
    let cap = capture::load(&args.capture, &lib.bones)?;
    let fighters: Vec<&CapturedFighter> = cap.fighters.iter().filter(|f| !f.is_static()).collect();
    let frames: Vec<usize> = (0..cap.seconds.len()).step_by(args.step).collect();
    println!("{} clips, {} rows; {} moving ragdolls x {} frames ({:.1} s)", lib.clips.len(), lib.rows(), fighters.len(), frames.len(), clock.elapsed().as_secs_f64());
    let mut queries = Vec::new();
    for fighter in &fighters {
        for &f in &frames {
            queries.push(scored(&fighter.poses[f], &keep));
            queries.push(scored(&mirror_pose(&fighter.poses[f], &partner), &keep));
        }
    }
    let searched = Instant::now();
    let found = nearest(&rows, keep.len() * 4, &queries);
    println!("{} poses searched in {:.1} s", queries.len(), searched.elapsed().as_secs_f64());
    write(&args, &lib, &cap.seconds, &fighters, &frames, &found)
}

fn write(args: &Args, lib: &Library, seconds: &[f64], fighters: &[&CapturedFighter], frames: &[usize], found: &[Match]) -> Result<(), String> {
    let file = File::create(&args.out).map_err(|e| format!("{}: {e}", args.out.display()))?;
    let mut out = BufWriter::new(file);
    let io = |e: std::io::Error| format!("{}: {e}", args.out.display());
    writeln!(out, "frame\tseconds\tobject\tclip\tclip_frame\tdegrees\tmirrored\tpelvis_m").map_err(io)?;
    let pairs = found.chunks_exact(2);
    for ((fighter, &f), pair) in fighters.iter().flat_map(|x| frames.iter().map(move |f| (x, f))).zip(pairs) {
        let mirrored = pair[1].degrees < pair[0].degrees;
        let best = pair[mirrored as usize];
        let clip = &lib.clips[lib.clip_of_row[best.row as usize] as usize];
        writeln!(
            out,
            "{f}\t{:.3}\t{}\t{}\t{}\t{:.2}\t{}\t{:.3}",
            seconds[f] - seconds[0],
            fighter.object,
            clip.name,
            best.row as usize - clip.first_row,
            best.degrees,
            mirrored as u8,
            fighter.pelvis_height[f]
        )
        .map_err(io)?;
    }
    Ok(())
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if let Err(message) = parse(&args).and_then(run) {
        eprintln!("clip_match: {message}");
        std::process::exit(1);
    }
}
