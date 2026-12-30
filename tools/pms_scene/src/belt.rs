//! The shapes of the title belt, for godot/arena/belt_handover.gd: laid across the hands of who brings
//! it (`OBJ(1020)` of a title scene) and closed round a waist (`DAT/caf/belt.pac`). Each bone is
//! [x, y, z, qx, qy, qz, qw] in its parent, metres and Godot's axes.
use crate::{
    disc::Disc,
    scene::{self, Scene},
    yanm::{bone_hash, euler, Quat, Vec3},
};
use serde_json::{json, Map, Value};

const PACK: &str = "DAT/caf/belt.pac";
/// The shape over a bare body, the one the game uses.
const WORN: &str = "body00";
const HELD: &str = "OBJ(1020)";
const BONES: [&str; 8] =
    ["l_belt_00", "l_belt_01", "l_belt_02", "l_belt_03", "r_belt_00", "r_belt_01", "r_belt_02", "r_belt_03"];
/// The pack: a count, then 0x20 bytes for each shape, its name first and its place at 0x18.
const TABLE_AT: usize = 0x10;
const ENTRY_SIZE: usize = 0x20;
const PLACE_AT: usize = 0x18;
/// A shape: a count at 0x24, then for each bone a name of 32 bytes, a position (cm) and euler angles.
const COUNT_AT: usize = 0x24;
const BONES_AT: usize = 0x2C;
const BONE_SIZE: usize = 0x44;
const NAME_SIZE: usize = 32;

fn word(blob: &[u8], at: usize) -> Option<u32> {
    Some(u32::from_be_bytes(blob.get(at..at + 4)?.try_into().ok()?))
}

fn name(blob: &[u8], at: usize) -> Option<String> {
    Some(blob.get(at..at + NAME_SIZE)?.iter().take_while(|byte| **byte != 0).map(|byte| *byte as char).collect())
}

fn row(at: Vec3, turn: Quat) -> Value {
    let round = |value: f64| (value * 1e5).round() / 1e5;
    json!([at[0] * 0.01, at[1] * -0.01, at[2] * -0.01, turn[0], -turn[1], -turn[2], turn[3]].map(round))
}

fn worn(pack: &[u8], wanted: &str) -> Option<Value> {
    let entry = (0..word(pack, 0)? as usize).map(|index| TABLE_AT + index * ENTRY_SIZE).find(|at| name(pack, *at).as_deref() == Some(wanted))?;
    let shape = pack.get(word(pack, entry + PLACE_AT)? as usize..)?;
    let mut bones = Map::new();
    for index in 0..word(shape, COUNT_AT)? as usize {
        let at = BONES_AT + index * BONE_SIZE;
        let mut values = [0.0; 6];
        for (place, value) in values.iter_mut().enumerate() {
            *value = f64::from(f32::from_bits(word(shape, at + NAME_SIZE + place * 4)?));
        }
        let turn = euler([values[3], values[4], values[5]]);
        bones.insert(name(shape, at)?, row([values[0], values[1], values[2]], turn));
    }
    Some(Value::Object(bones))
}

fn held(scene: &Scene) -> Option<Value> {
    let belt = scene.nodes.iter().find(|node| node.name == HELD)?.body.as_ref()?;
    let turned = |bone: &&str| {
        let track = belt.tracks.iter().find(|track| track.bone == bone_hash(bone))?;
        Some((bone.to_string(), row([0.0; 3], track.rotations.first()?.1)))
    };
    Some(Value::Object(BONES.iter().filter_map(|bone| turned(&bone)).collect()))
}

pub fn shapes(disc: &Disc, id: u32) -> Result<Value, String> {
    let scene = scene::read(&disc.scene(id)?).ok_or(format!("scene {id}: not a node table"))?;
    let held = held(&scene).ok_or(format!("scene {id}: no {HELD}; expected a title scene, 3650 to 3674"))?;
    let worn = worn(&disc.read(PACK)?, WORN).ok_or(format!("{PACK}: no shape {WORN}"))?;
    Ok(json!({"source": format!("{PACK} {WORN}, DAT/pms/pb scene {id}"), "held": held, "worn": worn}))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_worn_shape_is_one_row_for_each_bone() {
        let mut pack = vec![0u8; TABLE_AT + ENTRY_SIZE + BONES_AT + BONE_SIZE];
        let shape = TABLE_AT + ENTRY_SIZE;
        pack[3] = 1;
        pack[TABLE_AT..TABLE_AT + 6].copy_from_slice(b"body00");
        pack[TABLE_AT + PLACE_AT + 3] = shape as u8;
        pack[shape + COUNT_AT + 3] = 1;
        pack[shape + BONES_AT..shape + BONES_AT + 9].copy_from_slice(b"l_belt_01");
        for (index, value) in [13.444f32, 2.0, -3.0].iter().enumerate() {
            let at = shape + BONES_AT + NAME_SIZE + index * 4;
            pack[at..at + 4].copy_from_slice(&value.to_be_bytes());
        }
        assert_eq!(worn(&pack, "body00").unwrap()["l_belt_01"].as_array().unwrap()[..3], json!([0.13444, -0.02, 0.03]).as_array().unwrap()[..]);
        assert!(worn(&pack, "shirt03").is_none());
    }
}
