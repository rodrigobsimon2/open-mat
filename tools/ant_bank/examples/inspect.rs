//! Where a converted clip jumps, and which bones still sink: `inspect <body.json> <clips without extension> <name>`.
use ant_bank::body::{Body, Pose};
use ant_bank::separate::contacts;
use ant_bank::skin::{crossing, posed};
use glam::{DQuat, DVec3};
use std::collections::BTreeMap;

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let body = Body::parse(&std::fs::read_to_string(&args[0]).unwrap()).unwrap();
    let list: serde_json::Value = serde_json::from_str(&std::fs::read_to_string(format!("{}.json", args[1])).unwrap()).unwrap();
    let numbers: Vec<f64> = std::fs::read(format!("{}.f32", args[1])).unwrap().chunks_exact(4).map(|b| f32::from_le_bytes([b[0], b[1], b[2], b[3]]) as f64).collect();
    let bones: Vec<usize> = list["bones"].as_array().unwrap().iter().map(|name| body.find(name.as_str().unwrap())).collect();
    for clip in list["clips"].as_array().unwrap().iter().filter(|clip| clip["name"] == args[2].as_str()) {
        let (frames, first) = (clip["frames"].as_u64().unwrap() as usize, clip["first"].as_u64().unwrap() as usize);
        let stride = 3 + 4 * bones.len();
        let pose = |fighter: usize, frame: usize| -> Pose {
            let at = first + (fighter * frames + frame) * stride;
            let mut pose = body.rest();
            pose.root = DVec3::from_slice(&numbers[at..]);
            bones.iter().enumerate().for_each(|(k, bone)| pose.turns[*bone] = DQuat::from_slice(&numbers[at + 3 + 4 * k..]));
            pose
        };
        for fighter in 0..2 {
            for frame in 1..frames {
                let step = pose(fighter, frame).root.distance(pose(fighter, frame - 1).root);
                if step > 0.06 { println!("fighter {fighter} hips step {:.2} m at frame {frame} of {frames}", step); }
            }
        }
        for frame in (0..frames).step_by(4) {
            let skins = [0, 1].map(|fighter| posed(&body, &body.places(&pose(fighter, frame))));
            let places = [0, 1].map(|fighter| body.places(&pose(fighter, frame)));
            for contact in contacts(&body, &places, -0.008, &Default::default()) {
                let name = |capsule: usize| &body.bones[body.capsules[capsule].bone].name;
                println!("frame {frame} capsules {} {} / {} {} gap {:.1}", contact.one, name(contact.capsules.0), contact.two, name(contact.capsules.1), contact.gap * 100.0);
            }
            for (mine, other) in [(0, 1), (1, 0)] {
                let sunk = crossing(&skins[mine], &skins[other], &body.skin.triangles);
                let mut parts: BTreeMap<&str, (usize, f64)> = BTreeMap::new();
                for (vertex, depth) in sunk.inside.iter().filter(|(_, depth)| *depth > 0.01) {
                    let (bind, _) = body.skin.influences[*vertex].iter().copied().max_by(|a, b| a.1.total_cmp(&b.1)).unwrap();
                    let entry = parts.entry(&body.bones[body.skin.binds[bind].0].name).or_default();
                    *entry = (entry.0 + 1, entry.1.max(*depth));
                }
                if args.get(3).is_some_and(|wanted| *wanted == frame.to_string()) {
                    for (vertex, depth) in sunk.inside.iter().filter(|(_, depth)| *depth > 0.01) {
                        let point = skins[mine][*vertex];
                        let (near, away) = skins[other].iter().enumerate().map(|(k, p)| (k, p.distance(point))).min_by(|a, b| a.1.total_cmp(&b.1)).unwrap();
                        let bone_of = |vertex: usize| &body.bones[body.skin.binds[body.skin.influences[vertex].iter().copied().max_by(|a, b| a.1.total_cmp(&b.1)).unwrap().0].0].name;
                        println!("  {vertex} {} {:.3?} rest {:.3?} depth {:.3} nearest skin {:.3} m {near} {} rest {:.3?}", bone_of(*vertex), point.to_array(), body.skin.points[*vertex].to_array(), depth, away, bone_of(near), body.skin.points[near].to_array());
                    }
                }
                if !parts.is_empty() {
                    let text: Vec<String> = parts.iter().map(|(name, (count, depth))| format!("{name} {count} ({:.1})", depth * 100.0)).collect();
                    println!("frame {frame} of {mine} in {other}: {}", text.join(", "));
                }
            }
        }
    }
}
