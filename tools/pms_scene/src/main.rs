//! Reads the original's cutscenes from the disc image.
//!
//! Example: cargo run --release --manifest-path tools/pms_scene/Cargo.toml -- nodes 360000
mod belt;
mod disc;
mod export;
mod fall;
mod scene;
mod yanm;

use disc::Disc;
use rayon::prelude::*;
use std::{env, error::Error, fs};

fn nodes(disc: &Disc, id: u32) -> Result<String, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let mut out = format!("scene {id} frames {}\n", scene.frames());
    for node in &scene.nodes {
        let body = node.body.as_ref().map(|clip| (clip.frames, clip.tracks.len()));
        let place = node.place.as_ref().map(|clip| (clip.frames, clip.tracks.len()));
        out += &format!("  {} parent {} body {body:?} place {place:?}", node.name, node.parent);
        for clip in [&node.body, &node.place].into_iter().flatten().filter(|clip| clip.tracks.len() < 6) {
            for track in &clip.tracks {
                out += &format!(" [{:08x} p{} v{} r{} {:?}]", track.bone, track.positions.len(), track.vectors.len(), track.rotations.len(), track.vectors.first());
            }
        }
        out += "\n";
    }
    if let Some(camera) = scene.camera() {
        out += &format!("  cuts {:?} lens {:?}\n", camera.cuts(), camera.lens.first());
    }
    Ok(out)
}

/// One line per person: how far from the centre and how high the hips go, start, end and extremes.
fn measure(disc: &Disc, id: u32) -> Result<String, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let frames = scene.frames();
    let mut out = String::new();
    for node in scene.nodes.iter().filter(|node| node.name.starts_with("cast") && node.body.is_some()) {
        let path: Vec<[f64; 3]> = (0..=frames).filter_map(|frame| scene.hips(node, f64::from(frame))).collect();
        let (Some(first), Some(last)) = (path.first(), path.last()) else { continue };
        let away = path.iter().map(|at| at[0].hypot(at[2])).fold(0.0, f64::max);
        let high = path.iter().map(|at| at[1]).fold(f64::MIN, f64::max);
        let low = path.iter().map(|at| at[1]).fold(f64::MAX, f64::min);
        let walked: f64 = path.windows(2).map(|pair| (pair[1][0] - pair[0][0]).hypot(pair[1][2] - pair[0][2])).sum();
        out += &format!("{id}\t{}\t{frames}\t{first:.2?}\t{last:.2?}\tlonge {away:.2}\talto {high:.2}\tbaixo {low:.2}\tanda {walked:.2}", node.name);
        if let Some(camera) = scene.camera() {
            let at = |frame: u32| yanm::point_at(camera.at, f64::from(frame)).unwrap_or_default().map(|v| v * 0.01);
            let (from, to) = (at(0), at(frames));
            out += &format!("\tcam {:.1},{:.1},{:.1} -> {:.1},{:.1},{:.1} cortes {:?}", from[0], -from[1], -from[2], to[0], -to[1], -to[2], camera.cuts());
        }
        out += "\n";
    }
    Ok(out)
}

/// The bones that leave the bind, with how far on each axis (cm, Y down): least and most.
fn moves(disc: &Disc, id: u32) -> Result<String, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let mut out = String::new();
    for node in scene.nodes.iter().filter(|node| node.name.starts_with("cast")) {
        for (part, clip) in [("body", &node.body), ("place", &node.place)] {
            for track in clip.iter().flat_map(|clip| &clip.tracks) {
                for (kind, keys) in [("position", &track.positions), ("vector", &track.vectors)] {
                    let reach = |axis: usize| keys.iter().map(|key| key.1[axis]).fold((f64::MAX, f64::MIN), |far, at| (far.0.min(at), far.1.max(at)));
                    let reaches = [0, 1, 2].map(reach);
                    if reaches.iter().any(|far| far.1.max(-far.0) > 1.0) {
                        out += &format!("{id} {} {part} {:08x} {kind} keys {} {reaches:.1?}\n", node.name, track.bone, keys.len());
                    }
                }
            }
        }
    }
    Ok(out)
}

/// The keys of what places each node, body or not.
fn places(disc: &Disc, id: u32) -> Result<String, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let mut out = String::new();
    for node in scene.nodes.iter().filter(|node| !node.name.starts_with("Camera")) {
        for track in node.place.iter().flat_map(|clip| &clip.tracks) {
            let keys: Vec<String> = track.vectors.iter().map(|(frame, at)| format!("{frame}:{:.0},{:.0},{:.0}", at[0], at[1], at[2])).collect();
            let turns: Vec<u32> = track.rotations.iter().map(|key| key.0).collect();
            out += &format!("{id} {}\t{}\tturns {turns:?}\n", node.name, keys.join(" "));
        }
    }
    Ok(out)
}

/// Where the hips of each person are every 15 frames, and where the clip as a whole is.
fn path(disc: &Disc, id: u32) -> Result<String, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let mut out = String::new();
    for node in scene.nodes.iter().filter(|node| node.name.starts_with("cast") && node.body.is_some()) {
        for frame in (0..=scene.frames()).step_by(15) {
            let own = scene.world(node, f64::from(frame)).at;
            out += &format!("{id}\t{}\t{frame}\t{:.2?}\tplace {own:.0?}\n", node.name, scene.hips(node, f64::from(frame)).unwrap_or_default());
        }
    }
    Ok(out)
}

/// The leaps of each person and the frames a second that gravity asks for in them.
fn leaps(disc: &Disc, id: u32) -> Result<String, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let mut out = String::new();
    for node in scene.nodes.iter().filter(|node| node.name.starts_with("cast") && node.body.is_some()) {
        for (top, high, rate) in fall::leaps(&scene, node) {
            out += &format!("{id}\t{}\t{top}\t{high:.2}\t{rate:.1}\n", node.name);
        }
    }
    Ok(out)
}

fn print_each(disc: &Disc, ids: &[u32], read: fn(&Disc, u32) -> Result<String, String>) {
    let lines: Vec<Result<String, String>> = ids.par_iter().map(|id| read(disc, *id)).collect();
    for line in lines {
        match line {
            Ok(text) => print!("{text}"),
            Err(why) => eprintln!("{why}"),
        }
    }
}

fn main() -> Result<(), Box<dyn Error>> {
    let args: Vec<String> = env::args().skip(1).collect();
    let (command, rest) = args.split_first().ok_or("usage: pms_scene nodes|measure|moves|places|path|leaps <scene>… export <out.json> <scene>… or belt <out.json> <scene>")?;
    let (out, rest) = if ["export", "belt"].contains(&command.as_str()) { rest.split_at(1) } else { rest.split_at(0) };
    let ids: Vec<u32> = rest.iter().map(|id| id.parse()).collect::<Result<_, _>>()?;
    let disc = Disc::open()?;
    match command.as_str() {
        "nodes" => print_each(&disc, &ids, nodes),
        "measure" => print_each(&disc, &ids, measure),
        "moves" => print_each(&disc, &ids, moves),
        "path" => print_each(&disc, &ids, path),
        "places" => print_each(&disc, &ids, places),
        "leaps" => print_each(&disc, &ids, leaps),
        "export" => fs::write(&out[0], export::scenes(&disc, &ids)?.to_string())?,
        "belt" => fs::write(&out[0], belt::shapes(&disc, ids[0])?.to_string() + "\n")?,
        other => return Err(format!("command {other:?}; expected nodes, measure, moves, places, path, leaps, export or belt").into()),
    }
    Ok(())
}
