//! The project's average fighter, exported by `godot/tools/export_caf_body.gd`.

use glam::{DAffine3, DMat3, DQuat, DVec3};
use serde_json::Value;

/// The hands among the simulated parts (RagdollShapes.PART_BONES), left and right.
const HAND_PARTS: [usize; 2] = [21, 22];
const FINGER_M: f64 = 0.009;

#[derive(Debug, Clone)]
pub struct Bone {
    pub name: String,
    pub parent: Option<usize>,
    pub rotation: DQuat,
    pub translation: DVec3,
}

/// One of the simulated capsules, in the frame of its bone.
#[derive(Debug, Clone, Copy)]
pub struct Capsule {
    pub part: usize,
    pub bone: usize,
    pub from: DVec3,
    pub to: DVec3,
    pub radius: f64,
}

/// The skin at rest: `binds` takes a rest point to the frame of a bone.
#[derive(Debug, Clone, Default)]
pub struct Skin {
    pub points: Vec<DVec3>,
    pub influences: Vec<Vec<(usize, f64)>>,
    pub triangles: Vec<[usize; 3]>,
    pub binds: Vec<(usize, DAffine3)>,
}

#[derive(Debug, Clone)]
pub struct Body {
    pub bones: Vec<Bone>,
    pub capsules: Vec<Capsule>,
    pub skin: Skin,
}

/// Where a bone is in the world.
#[derive(Debug, Clone, Copy)]
pub struct Place {
    pub turn: DQuat,
    pub at: DVec3,
}

impl Place {
    pub fn point(&self, local: DVec3) -> DVec3 {
        self.at + self.turn * local
    }
}

/// One fighter in one frame: the turn of every bone in its parent, and where "Bip" is.
#[derive(Debug, Clone)]
pub struct Pose {
    pub turns: Vec<DQuat>,
    pub root: DVec3,
}

impl Body {
    pub fn parse(text: &str) -> Result<Body, String> {
        let file: Value = serde_json::from_str(text).map_err(|error| format!("expected the JSON of export_caf_body.gd: {error}"))?;
        let bones = list(&file["bones"]).iter().map(bone).collect();
        let capsules = list(&file["capsules"]).iter().map(capsule).collect();
        let mut body = Body { bones, capsules, skin: skin(&file["skin"]) };
        body.add_fingers();
        if !body.skin.points.is_empty() {
            body.add_limb_slices();
        }
        Ok(body)
    }

    /// The simulated hand is a palm: the fingers get capsules here, one per joint.
    fn add_fingers(&mut self) {
        for (bone, joint) in self.bones.iter().enumerate().filter(|(_, joint)| joint.name.contains(" Finger")) {
            let tip = self.bones.iter().find(|other| other.parent == Some(bone)).map_or(joint.translation, |next| next.translation);
            let part = if joint.name.contains(" L ") { HAND_PARTS[0] } else { HAND_PARTS[1] };
            self.capsules.push(Capsule { part, bone, from: DVec3::ZERO, to: tip, radius: FINGER_M });
        }
    }

    pub fn find(&self, name: &str) -> usize {
        self.bones.iter().position(|bone| bone.name == name).unwrap_or_else(|| panic!("no bone {name} in the body"))
    }

    pub fn rest(&self) -> Pose {
        Pose { turns: self.bones.iter().map(|bone| bone.rotation).collect(), root: self.bones[self.find("Bip")].translation }
    }

    /// Every bone in the world. Parents come before their children in the list.
    pub fn places(&self, pose: &Pose) -> Vec<Place> {
        let root = self.find("Bip");
        let mut places: Vec<Place> = Vec::with_capacity(self.bones.len());
        for (index, bone) in self.bones.iter().enumerate() {
            let above = bone.parent.map_or(Place { turn: DQuat::IDENTITY, at: DVec3::ZERO }, |parent| places[parent]);
            let local = if index == root { pose.root } else { bone.translation };
            places.push(Place { turn: above.turn * pose.turns[index], at: above.point(local) });
        }
        places
    }
}

fn list(value: &Value) -> &[Value] {
    value.as_array().map_or(&[], |items| items)
}

fn number(value: &Value) -> f64 {
    value.as_f64().unwrap_or(0.0)
}

fn vector(value: &Value) -> DVec3 {
    DVec3::new(number(&value[0]), number(&value[1]), number(&value[2]))
}

fn bone(row: &Value) -> Bone {
    let turn = &row["rotation"];
    Bone {
        name: row["name"].as_str().unwrap_or_default().to_string(),
        parent: usize::try_from(number(&row["parent"]) as i64).ok(),
        rotation: DQuat::from_xyzw(number(&turn[0]), number(&turn[1]), number(&turn[2]), number(&turn[3])).normalize(),
        translation: vector(&row["translation"]),
    }
}

fn capsule(row: &Value) -> Capsule {
    Capsule { part: number(&row[0]) as usize, bone: number(&row[1]) as usize, from: vector(&row[2]), to: vector(&row[3]), radius: number(&row[4]) }
}

fn skin(value: &Value) -> Skin {
    let influence = |pair: &Value| (number(&pair[0]) as usize, number(&pair[1]));
    let corners: Vec<usize> = list(&value["triangles"]).iter().map(|corner| number(corner) as usize).collect();
    let bind = |row: &Value| {
        let axis = |at: usize| DVec3::new(number(&row[1][at]), number(&row[1][at + 1]), number(&row[1][at + 2]));
        (number(&row[0]) as usize, DAffine3::from_mat3_translation(DMat3::from_cols(axis(0), axis(3), axis(6)), axis(9)))
    };
    Skin {
        points: list(&value["points"]).iter().map(vector).collect(),
        influences: list(&value["influences"]).iter().map(|row| list(row).iter().map(influence).collect()).collect(),
        triangles: corners.chunks_exact(3).map(|corner| [corner[0], corner[1], corner[2]]).collect(),
        binds: list(&value["binds"]).iter().map(bind).collect(),
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn places_children_after_their_parents() {
        let text = r#"{"bones": [
            {"name": "Bip", "parent": -1, "rotation": [0, 0, 0.7071068, 0.7071068], "translation": [0, 1, 0]},
            {"name": "Bip Pelvis", "parent": 0, "rotation": [0, 0, 0, 1], "translation": [1, 0, 0]}],
            "capsules": [[1, 1, [0, 0, 0], [0, 0, 0], 0.1]], "skin": {}}"#;
        let body = Body::parse(text).unwrap();
        let places = body.places(&body.rest());
        assert!(places[1].at.distance(DVec3::new(0.0, 2.0, 0.0)) < 1e-6);
        assert_eq!((body.bones[0].parent, body.bones[1].parent), (None, Some(0)));
    }
}
