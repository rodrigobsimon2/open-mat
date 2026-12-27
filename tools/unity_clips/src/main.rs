//! unity_clips: takes the fighters' clips out of Unity asset bundles.
//!
//! Usage: cargo run --release --manifest-path tools/unity_clips/Cargo.toml --
//!   list <prefab.bundle> <clip.bundle...>            name, frames at 60 fps, rate, bones known by the prefab
//!   glb  <prefab.bundle> <folder> <clip.bundle...>   each clip as a GLB of the prefab's skeleton
//!   pairs <prefab.bundle> <body.json> <output> <clip.bundle...>
//!       the clips named <technique>_Win and <technique>_Lose, or <idle>_A_<name> and <idle>_B_<name>,
//!       on our skeleton (ant_bank's `pairs`, not taken out of each other): <output>.json and .f32
//!   apart <prefab.bundle> <body.json> <output> <names.txt> <clip.bundle...>
//!       the pairs named in the file, one a line, taken out of each other (minutes for a hundred)
//!   calm <body.json> <pairs> <apart> <output>
//!       the clips of `apart` without the jumps that taking them out of each other put in (a minute)
//!   links <body.json> <pairs>
//!       where each technique of `pairs` starts and ends, by the waits its poses look like, as a table
//!   dump <bundle> <folder> <class...>                 the objects of these classes as JSON, one a file

mod bundle;
mod calm;
mod clip;
mod links;
mod skeleton;

use ant_bank::body::Body;
use ant_bank::pairs::Take;
use anyhow::{bail, Error, Result};
use rayon::prelude::*;
use skeleton::Skeleton;
use std::collections::{HashMap, HashSet};
use std::path::Path;

/// The clips of the game are 30 frames a second; ant_bank's are 60.
const FPS: f32 = 60.0;
/// How the clips call the two fighters.
const ROLES: [(&str, &str); 4] = [("_Win", "_Lose"), ("_A_", "_B_"), ("_T_", "_D_"), ("_L_", "_R_")];

fn clips(path: &str) -> Result<Vec<clip::Clip>> {
    Ok(bundle::objects(Path::new(path), &["AnimationClip"])?.iter().map(|(_, _, value)| clip::read(value, FPS)).collect())
}

/// What the other fighter's clip is called, for the first of the two.
fn partner(name: &str) -> Option<String> {
    ROLES.iter().find(|(first, _)| name.contains(first)).map(|(first, second)| name.replace(first, second))
}

/// Every pair, or only the `chosen` ones: those are also taken out of each other.
fn pairs(prefab: &str, body: &str, output: &str, chosen: Option<&HashSet<String>>, bundles: &[String]) -> Result<()> {
    let skeleton = Skeleton::read(Path::new(prefab))?;
    let read: Vec<Vec<clip::Clip>> = bundles.par_iter().map(|path| clips(path)).collect::<Result<_>>()?;
    let all: HashMap<&str, &clip::Clip> = read.iter().flatten().map(|clip| (clip.name.as_str(), clip)).collect();
    let mut takes: Vec<Take> = Vec::new();
    for (name, first) in &all {
        let Some(second) = partner(name).and_then(|other| all.get(other.as_str())) else { continue };
        if chosen.is_some_and(|names| !names.contains(&name.replace("_Win", ""))) {
            continue;
        }
        let fighters = [skeleton.motion(first), skeleton::facing(skeleton.motion(second))];
        takes.push(Take { name: name.replace("_Win", ""), looped: name.contains("Idle"), fighters, frames: first.frames.min(second.frames) });
    }
    takes.sort_by(|a, b| a.name.cmp(&b.name));
    let body = Body::parse(&std::fs::read_to_string(body)?).map_err(Error::msg)?;
    ant_bank::pairs::convert(&takes, &skeleton.joints, &body, chosen.is_some(), output).map_err(Error::msg)
}

/// One name a line. Example: "60\n\n63\n" -> {"60", "63"}
fn names(text: &str) -> HashSet<String> {
    text.lines().map(str::trim).filter(|name| !name.is_empty()).map(String::from).collect()
}

/// A cell of `links`: the wait, which of its fighters does the technique, the distance in cm.
fn cell(found: &links::Likeness) -> String {
    format!("{}\t{}\t{:.1}", found.wait, if found.swapped { "second" } else { "first" }, found.gap * 100.0)
}

fn links(body: &str, pairs: &str) -> Result<()> {
    let body = Body::parse(&std::fs::read_to_string(body)?).map_err(Error::msg)?;
    let (waits, techniques): (Vec<_>, Vec<_>) = links::read(&body, pairs)?.into_iter().partition(|clip| clip.name.contains("Idle"));
    println!("clip\tstart\tas\tcm\tend\tas\tcm\tnext end\tas\tcm");
    let row = |clip: &links::Played| -> Option<String> {
        let [start, end] = [clip.frames.first()?, clip.frames.last()?].map(|marks| links::likest(marks, &waits));
        Some(format!("{}\t{}\t{}\t{}", clip.name, cell(start.first()?), cell(end.first()?), cell(links::runner_up(&end)?)))
    };
    techniques.par_iter().filter_map(row).collect::<Vec<_>>().iter().for_each(|row| println!("{row}"));
    Ok(())
}

fn list(prefab: &str, bundles: &[String]) -> Result<()> {
    let skeleton = Skeleton::read(Path::new(prefab))?;
    let read: Vec<Vec<clip::Clip>> = bundles.par_iter().map(|path| clips(path)).collect::<Result<_>>()?;
    for clip in read.iter().flatten() {
        println!("{}\t{}\t{}\t{}/{}", clip.name, clip.frames, clip.fps, skeleton.known(clip), clip.bones.len());
    }
    Ok(())
}

fn export(prefab: &str, folder: &str, bundles: &[String]) -> Result<()> {
    let skeleton = Skeleton::read(Path::new(prefab))?;
    std::fs::create_dir_all(folder)?;
    bundles.par_iter().try_for_each(|path| {
        for clip in clips(path)? {
            let file = ant_bank::glb::write(&clip.name, &skeleton.joints, &skeleton.motion(&clip), clip.fps);
            std::fs::write(Path::new(folder).join(format!("{}.glb", clip.name)), file)?;
        }
        Ok(())
    })
}

fn dump(path: &str, folder: &str, classes: &[String]) -> Result<()> {
    std::fs::create_dir_all(folder)?;
    let classes: Vec<&str> = classes.iter().map(String::as_str).collect();
    for (class, id, value) in bundle::objects(Path::new(path), &classes)? {
        let name = value["m_Name"].as_str().unwrap_or("").replace('/', "_");
        std::fs::write(Path::new(folder).join(format!("{class}_{name}_{id}.json")), serde_json::to_string_pretty(&value)?)?;
    }
    Ok(())
}

fn main() -> Result<()> {
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(String::as_str) {
        Some("list") if args.len() > 2 => list(&args[1], &args[2..]),
        Some("glb") if args.len() > 3 => export(&args[1], &args[2], &args[3..]),
        Some("pairs") if args.len() > 4 => pairs(&args[1], &args[2], &args[3], None, &args[4..]),
        Some("apart") if args.len() > 5 => pairs(&args[1], &args[2], &args[3], Some(&names(&std::fs::read_to_string(&args[4])?)), &args[5..]),
        Some("calm") if args.len() == 5 => calm::write(&Body::parse(&std::fs::read_to_string(&args[1])?).map_err(Error::msg)?, &args[2], &args[3], &args[4]),
        Some("links") if args.len() == 3 => links(&args[1], &args[2]),
        Some("dump") if args.len() > 3 => dump(&args[1], &args[2], &args[3..]),
        _ => bail!("usage: unity_clips list <prefab> <clips...> | glb <prefab> <folder> <clips...> | pairs <prefab> <body.json> <output> <clips...> | apart <prefab> <body.json> <output> <names.txt> <clips...> | calm <body.json> <pairs> <apart> <output> | links <body.json> <pairs> | dump <bundle> <folder> <classes...>"),
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn reads_one_name_a_line() {
        assert_eq!(names("60\n\n 63 \n"), HashSet::from(["60".to_string(), "63".to_string()]));
    }

    #[test]
    fn finds_the_other_fighter() {
        assert_eq!((partner("60_Win").as_deref(), partner("60_Lose")), (Some("60_Lose"), None));
    }
}
