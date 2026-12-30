//! A cutscene payload (`DUMY`): a table of nodes, each with a clip of its own.
use crate::yanm::{self, bone_hash, multiply, point_at, turn_at, Clip, Keys, Quat, Track, Vec3};

const COUNT_AT: usize = 0x24;
const TABLE_AT: usize = 0x3C;
const NODE_SIZE: usize = 0x30;
const POINTERS_FROM: usize = 0x28;
const CAMERA_AT: [u32; 2] = [0x6FE9_AF06, 0x6FE9_AF86];
const CAMERA_TO: [u32; 2] = [0x68A5_5211, 0x68A5_5291];
const CAMERA_LENS: [u32; 2] = [0x6984_5291, 0x6984_5211];
/// The camera is somewhere else, not moving, from this far in one frame (cm).
const CUT_CM: f64 = 60.0;

pub struct Node {
    pub name: String,
    pub parent: usize,
    pub body: Option<Clip>,
    pub place: Option<Clip>,
}

pub struct Scene {
    pub nodes: Vec<Node>,
}

pub struct Camera<'a> {
    pub at: &'a Keys<Vec3>,
    pub to: &'a Keys<Vec3>,
    pub lens: &'a Keys<Vec3>,
    /// The turn keyed with the target; what it stands for was not read.
    pub roll: &'a Keys<Quat>,
}

fn word(blob: &[u8], at: usize) -> Option<u32> {
    Some(u32::from_be_bytes(blob.get(at..at + 4)?.try_into().ok()?))
}

fn clip_at(blob: &[u8], pointer: u32) -> Option<Clip> {
    let at = pointer as usize + POINTERS_FROM;
    if pointer == 0 || blob.get(at..at + 4)? != b"YANM" {
        return None;
    }
    yanm::decode(blob.get(at + 8..at + 8 + word(blob, at + 4)? as usize)?)
}

fn node(blob: &[u8], at: usize) -> Option<Node> {
    let name = blob.get(at..at + 16)?.iter().take_while(|byte| **byte != 0).map(|byte| *byte as char).collect();
    Some(Node {
        name,
        parent: (word(blob, at + 0x18)? >> 16) as usize,
        body: clip_at(blob, word(blob, at + 0x20)?),
        place: clip_at(blob, word(blob, at + 0x28)?),
    })
}

pub fn read(blob: &[u8]) -> Option<Scene> {
    let count = u16::from_be_bytes(blob.get(COUNT_AT..COUNT_AT + 2)?.try_into().ok()?) as usize;
    let nodes = (0..count).map(|index| node(blob, TABLE_AT + index * NODE_SIZE)).collect::<Option<Vec<_>>>()?;
    Some(Scene { nodes })
}

fn vectors<'a>(clip: &'a Option<Clip>, bones: &[u32]) -> Option<&'a Keys<Vec3>> {
    clip.as_ref()?.tracks.iter().find(|track| bones.contains(&track.bone)).map(|track| &track.vectors)
}

impl Scene {
    pub fn camera(&self) -> Option<Camera<'_>> {
        let node = self.nodes.iter().find(|node| node.name.starts_with("Camera"))?;
        Some(Camera {
            at: vectors(&node.place, &CAMERA_AT).or(vectors(&node.body, &CAMERA_AT))?,
            to: vectors(&node.body, &CAMERA_TO)?,
            roll: &node.body.as_ref()?.tracks.iter().find(|track| CAMERA_TO.contains(&track.bone))?.rotations,
            lens: vectors(&node.body, &CAMERA_LENS)?,
        })
    }

    pub fn frames(&self) -> u32 {
        let of = |clip: &Option<Clip>| clip.as_ref().map_or(0, |clip| clip.frames);
        self.nodes.iter().map(|node| of(&node.body).max(of(&node.place))).max().unwrap_or(0)
    }
}

impl Camera<'_> {
    /// Frames where the picture jumps. Example: a camera that goes 2 m away in a frame cuts there.
    pub fn cuts(&self) -> Vec<u32> {
        let jump = |pair: &[(u32, Vec3)]| {
            let far = (0..3).map(|axis| (pair[1].1[axis] - pair[0].1[axis]).powi(2)).sum::<f64>().sqrt();
            pair[1].0.saturating_sub(pair[0].0) <= 1 && far > CUT_CM
        };
        self.at.windows(2).filter(|pair| jump(pair)).map(|pair| pair[1].0).collect()
    }
}

/// A position and a turn, in the original's axes (cm, Y down).
#[derive(Clone, Copy)]
pub struct Place {
    pub at: Vec3,
    pub turn: Quat,
}

impl Place {
    pub const ORIGIN: Place = Place { at: [0.0; 3], turn: [0.0, 0.0, 0.0, 1.0] };

    /// What is at `inner` of this place. Example: ORIGIN.then(x) is x.
    pub fn then(self, inner: Place) -> Place {
        let point = [inner.at[0], inner.at[1], inner.at[2], 0.0];
        let back = [-self.turn[0], -self.turn[1], -self.turn[2], self.turn[3]];
        let turned = multiply(multiply(self.turn, point), back);
        let at = [0, 1, 2].map(|axis| self.at[axis] + turned[axis]);
        Place { at, turn: multiply(self.turn, inner.turn) }
    }
}

fn place_of(track: &Track, frame: f64) -> Place {
    let at = point_at(&track.positions, frame).or(point_at(&track.vectors, frame));
    let turn = turn_at(&track.rotations, frame);
    Place { at: at.unwrap_or([0.0; 3]), turn: turn.unwrap_or(Place::ORIGIN.turn) }
}

impl Scene {
    /// Where a node stands in the arena: the scene's place, then its own.
    pub fn world(&self, node: &Node, frame: f64) -> Place {
        let own = node.place.as_ref().and_then(|clip| clip.tracks.first());
        let own = own.map_or(Place::ORIGIN, |track| place_of(track, frame));
        match self.nodes.get(node.parent) {
            Some(parent) if !std::ptr::eq(parent, node) => self.world(parent, frame).then(own),
            _ => own,
        }
    }

    /// The hips of someone in the arena, metres, Y up.
    pub fn hips(&self, node: &Node, frame: f64) -> Option<Vec3> {
        let root = bone_hash("Bip");
        let track = node.body.as_ref()?.tracks.iter().find(|track| track.bone == root)?;
        let at = self.world(node, frame).then(place_of(track, frame)).at;
        Some([at[0] * 0.01, -at[1] * 0.01, -at[2] * 0.01])
    }
}


#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_jump_in_one_frame_is_a_cut_and_a_walk_is_not() {
        let at = vec![(0, [0.0; 3]), (1, [1.0, 0.0, 0.0]), (2, [200.0, 0.0, 0.0]), (90, [400.0, 0.0, 0.0])];
        let still = vec![(0, [0.0; 3])];
        assert_eq!(Camera { at: &at, to: &still, lens: &still, roll: &Vec::new() }.cuts(), vec![2]);
    }
}
