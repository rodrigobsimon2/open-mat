//! Wwise banks (v62, big-endian): the dialogue events and the sounds their trees lead to.
//! The layout of sounds and containers was checked against wwiser in tools/wwise_hirc.py.
use std::{collections::{HashMap, HashSet}, error::Error, fs, path::Path};

const SOUND: u8 = 2;
const ACTION: u8 = 3;
const EVENT: u8 = 4;
const DIALOGUE: u8 = 15;
const NODE: usize = 12;
/// A path of containers deeper than this is a loop.
const DEEPEST: usize = 12;

pub struct Object {
    pub kind: u8,
    pub body: Vec<u8>,
}

#[derive(Default)]
pub struct Banks {
    pub objects: HashMap<u32, Object>,
    pub children: HashMap<u32, Vec<u32>>,
}

/// One way through a dialogue event: the value of each argument and where it leads.
#[derive(Debug, PartialEq)]
pub struct Way {
    pub keys: Vec<u32>,
    pub node: u32,
}

pub fn word(bytes: &[u8], at: usize) -> Option<u32> {
    Some(u32::from_be_bytes(bytes.get(at..at + 4)?.try_into().ok()?))
}

fn half(bytes: &[u8], at: usize) -> Option<usize> {
    Some(u16::from_be_bytes(bytes.get(at..at + 2)?.try_into().ok()?) as usize)
}

fn objects_of(bank: &[u8]) -> Option<&[u8]> {
    let mut at = 0;
    while let (Some(tag), Some(size)) = (bank.get(at..at + 4), word(bank, at + 4)) {
        if tag == b"HIRC" {
            return bank.get(at + 8..at + 8 + size as usize);
        }
        at += 8 + size as usize;
    }
    None
}

/// Plugins with 2 in the low nibble make their sound: there is no file behind them.
fn generated(plugin: u32) -> bool {
    plugin & 0xF == 2
}

fn parent(object: &Object) -> Option<u32> {
    let mut at = 0;
    if matches!(object.kind, ACTION | EVENT | DIALOGUE) {
        return None;
    }
    if object.kind == SOUND {
        at = if word(&object.body, 4)? == 1 { 17 } else { 25 };
        if generated(word(&object.body, 0)?) {
            at += 4 + word(&object.body, at)? as usize;
        }
    }
    let effects = *object.body.get(at + 1)? as usize;
    word(&object.body, at + 2 + if effects > 0 { 1 + 7 * effects } else { 0 } + 4)
}

impl Banks {
    pub fn read(folder: &Path) -> Result<Banks, Box<dyn Error>> {
        let mut banks = Banks::default();
        for entry in fs::read_dir(folder)? {
            let path = entry?.path();
            if path.extension().is_some_and(|kind| kind == "bnk") {
                banks.add(&fs::read(&path)?).ok_or(format!("{}: truncated bank", path.display()))?;
            }
        }
        banks.link();
        Ok(banks)
    }

    fn add(&mut self, bank: &[u8]) -> Option<()> {
        let Some(list) = objects_of(bank) else { return Some(()) };
        let mut at = 4;
        for _ in 0..word(list, 0)? {
            let size = word(list, at + 1)? as usize;
            let body = list.get(at + 9..at + 5 + size)?.to_vec();
            self.objects.insert(word(list, at + 5)?, Object { kind: list[at], body });
            at += 5 + size;
        }
        Some(())
    }

    fn link(&mut self) {
        for (id, object) in &self.objects {
            if let Some(above) = parent(object).filter(|above| self.objects.contains_key(above)) {
                self.children.entry(above).or_default().push(*id);
            }
        }
        self.children.values_mut().for_each(|ids| ids.sort_unstable());
    }

    pub fn dialogues(&self) -> Vec<u32> {
        let mut ids: Vec<u32> = self.objects.iter().filter(|(_, object)| object.kind == DIALOGUE).map(|(id, _)| *id).collect();
        ids.sort_unstable();
        ids
    }

    /// The files under a container. Example: a random container of three takes gives three ids.
    pub fn files(&self, node: u32) -> Vec<u32> {
        let mut found = Vec::new();
        self.walk(node, &mut HashSet::new(), 0, &mut found);
        found
    }

    fn walk(&self, node: u32, seen: &mut HashSet<u32>, depth: usize, found: &mut Vec<u32>) {
        let Some(object) = self.objects.get(&node).filter(|_| depth < DEEPEST && seen.insert(node)) else { return };
        if object.kind == SOUND {
            if let (Some(plugin), Some(file)) = (word(&object.body, 0), word(&object.body, 8)) {
                if !generated(plugin) {
                    found.push(file);
                }
            }
        }
        for child in self.children.get(&node).into_iter().flatten() {
            self.walk(*child, seen, depth + 1, found);
        }
    }

    /// The arguments of a dialogue event, by the hash of their names.
    pub fn arguments(&self, dialogue: u32) -> Vec<u32> {
        let body = &self.objects[&dialogue].body;
        (0..word(body, 0).unwrap_or(0) as usize).filter_map(|index| word(body, 4 + 4 * index)).collect()
    }

    /// Every way through a dialogue event. The tree is the tail of the object.
    pub fn ways(&self, dialogue: u32) -> Vec<Way> {
        let body = &self.objects[&dialogue].body;
        let depth = word(body, 0).unwrap_or(0) as usize;
        let size = word(body, 4 + 4 * depth).unwrap_or(0) as usize;
        let tree = &body[body.len().saturating_sub(size)..];
        let mut ways = Vec::new();
        descend(tree, 0, depth, &mut Vec::new(), &mut ways);
        ways
    }
}

fn descend(tree: &[u8], index: usize, left: usize, keys: &mut Vec<u32>, ways: &mut Vec<Way>) -> Option<()> {
    let at = index * NODE;
    if left == 0 {
        ways.push(Way { keys: keys.clone(), node: word(tree, at + 4)? });
        return Some(());
    }
    let (first, count) = (half(tree, at + 4)?, half(tree, at + 6)?);
    for child in first..first + count {
        keys.push(word(tree, child * NODE)?);
        descend(tree, child, left - 1, keys, ways);
        keys.pop();
    }
    Some(())
}

#[cfg(test)]
mod tests {
    use super::*;

    fn node(key: u32, link: u32) -> Vec<u8> {
        [key.to_be_bytes().to_vec(), link.to_be_bytes().to_vec(), vec![0, 50, 0, 100]].concat()
    }

    #[test]
    fn a_tree_of_one_argument_gives_a_way_for_each_value() {
        let tree = [node(0, 0x0001_0002), node(7, 70), node(8, 80)].concat();
        let mut ways = Vec::new();
        descend(&tree, 0, 1, &mut Vec::new(), &mut ways);
        assert_eq!(ways, vec![Way { keys: vec![7], node: 70 }, Way { keys: vec![8], node: 80 }]);
    }
}
