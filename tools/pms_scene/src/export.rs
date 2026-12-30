//! Scenes as JSON for godot/tools/build_cutscenes.gd: metres and Godot's axes (x, -y, -z), 30
//! frames a second. A bone's position is what moves it from the bind, as in the fighter's clips.
use crate::{
    disc::Disc,
    scene::{self, Node, Scene},
    yanm::{Keys, Quat, Track, Vec3},
};
use rayon::prelude::*;
use serde_json::{json, Value};

/// A bone whose position keys stay this close to its bind keeps the bind (cm).
const STILL_CM: f64 = 0.05;

fn round(value: f64) -> f64 {
    (value * 1e5).round() / 1e5
}

fn points(keys: &Keys<Vec3>) -> Vec<Value> {
    let metres = |at: Vec3| [at[0] * 0.01, at[1] * -0.01, at[2] * -0.01].map(round);
    keys.iter().map(|(frame, at)| { let m = metres(*at); json!([frame, m[0], m[1], m[2]]) }).collect()
}

fn turns(keys: &Keys<Quat>) -> Vec<Value> {
    keys.iter().map(|(frame, q)| json!([frame, round(q[0]), round(-q[1]), round(-q[2]), round(q[3])])).collect()
}

fn moved(track: &Track) -> &Keys<Vec3> {
    if track.positions.is_empty() { &track.vectors } else { &track.positions }
}

fn bone(track: &Track) -> Value {
    let moves = moved(track).iter().any(|(_, at)| at.iter().any(|axis| axis.abs() > STILL_CM));
    let positions = if moves { points(moved(track)) } else { Vec::new() };
    json!({"bone": track.bone, "positions": positions, "rotations": turns(&track.rotations)})
}

fn cast(scene: &Scene, node: &Node, frames: u32) -> Value {
    let path: Vec<(u32, scene::Place)> = (0..=frames).map(|frame| (frame, scene.world(node, f64::from(frame)))).collect();
    let at: Keys<Vec3> = path.iter().map(|(frame, place)| (*frame, place.at)).collect();
    let turn: Keys<Quat> = path.iter().map(|(frame, place)| (*frame, place.turn)).collect();
    let still = path.iter().all(|(_, place)| place.at == path[0].1.at && place.turn == path[0].1.turn);
    let kept = if still { 1 } else { path.len() };
    let bones: Vec<Value> = node.body.iter().flat_map(|clip| clip.tracks.iter().map(bone)).collect();
    let number: u32 = node.name.trim_matches(|c: char| !c.is_ascii_digit()).parse().unwrap_or(0);
    json!({"cast": number, "at": points(&at[..kept].to_vec()), "turn": turns(&turn[..kept].to_vec()), "bones": bones})
}

fn whole(disc: &Disc, id: u32) -> Result<Value, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let frames = scene.frames();
    let people = scene.nodes.iter().filter(|node| node.name.starts_with("cast") && node.body.is_some());
    let casts: Vec<Value> = people.map(|node| cast(&scene, node, frames)).collect();
    let camera = scene.camera().ok_or(format!("scene {id}: no camera"))?;
    let lens: Vec<Value> = camera.lens.iter().map(|(frame, at)| json!([frame, at.map(round)])).collect();
    Ok(json!({"scene": id, "frames": frames, "casts": casts,
        "camera": {"position": points(camera.at), "target": points(camera.to), "lens": lens, "roll": turns(camera.roll)}}))
}

pub fn scenes(disc: &Disc, ids: &[u32]) -> Result<Value, String> {
    let all: Vec<Value> = ids.par_iter().map(|id| whole(disc, *id)).collect::<Result<_, _>>()?;
    Ok(json!({"source": "DAT/pms/pb", "fps": 30, "scenes": all}))
}
