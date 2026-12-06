//! The decoded clip library written by `python3 -m tools.clip_library`.

use std::fs;
use std::path::Path;

use crate::pose::Quat;

#[derive(Debug)]
pub struct Clip {
    pub name: String,
    pub first_row: usize,
    pub frames: usize,
}

pub struct Library {
    pub bones: Vec<String>,
    pub clips: Vec<Clip>,
    /// rows x bones quaternions, row-major.
    pub quats: Vec<Quat>,
    /// Clip index of every row.
    pub clip_of_row: Vec<u32>,
}

impl Library {
    pub fn rows(&self) -> usize {
        self.quats.len() / self.bones.len()
    }

    pub fn row(&self, row: usize) -> &[Quat] {
        let n = self.bones.len();
        &self.quats[row * n..row * n + n]
    }
}

/// Parse clip_library.tsv: "# bones: a,b,..." then "name\tfirst_row\tframes" lines.
pub fn parse_index(text: &str) -> Result<(Vec<String>, Vec<Clip>), String> {
    let mut lines = text.lines();
    let header = lines.next().unwrap_or_default();
    let bones = header.strip_prefix("# bones: ").ok_or_else(|| format!("first line must be \"# bones: ...\", got {header:?}"))?;
    let mut clips = Vec::new();
    for line in lines.filter(|l| !l.is_empty()) {
        let cols: Vec<&str> = line.split('\t').collect();
        let number = |k: usize| cols.get(k).and_then(|v| v.parse().ok()).ok_or_else(|| format!("expected name\\trow\\tframes, got {line:?}"));
        clips.push(Clip { name: cols[0].to_string(), first_row: number(1)?, frames: number(2)? });
    }
    Ok((bones.split(',').map(str::to_string).collect(), clips))
}

/// Load `<prefix>.tsv` and `<prefix>.bin`.
pub fn load(prefix: &Path) -> Result<Library, String> {
    let tsv = prefix.with_extension("tsv");
    let bin = prefix.with_extension("bin");
    let (bones, clips) = parse_index(&fs::read_to_string(&tsv).map_err(|e| format!("{}: {e}", tsv.display()))?)?;
    let raw = fs::read(&bin).map_err(|e| format!("{}: {e}", bin.display()))?;
    let quats: Vec<Quat> = raw
        .chunks_exact(16)
        .map(|c| std::array::from_fn(|k| f32::from_le_bytes(c[4 * k..4 * k + 4].try_into().unwrap())))
        .collect();
    let rows: usize = clips.iter().map(|c| c.frames).sum();
    if rows * bones.len() != quats.len() {
        return Err(format!("{} holds {} quaternions, index expects {rows} rows x {} bones", bin.display(), quats.len(), bones.len()));
    }
    let mut clip_of_row = vec![0u32; rows];
    for (k, clip) in clips.iter().enumerate() {
        clip_of_row[clip.first_row..clip.first_row + clip.frames].fill(k as u32);
    }
    Ok(Library { bones, clips, quats, clip_of_row })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn index_parses_header_and_rows() {
        let (bones, clips) = parse_index("# bones: Bip Pelvis,Bip Head\nmove.mpc:1/A\t0\t3\nmove.mpc:1/B\t3\t2\n").unwrap();
        assert_eq!(bones, ["Bip Pelvis", "Bip Head"]);
        assert_eq!((clips[1].name.as_str(), clips[1].first_row, clips[1].frames), ("move.mpc:1/B", 3, 2));
    }

    #[test]
    fn index_without_header_is_rejected() {
        assert!(parse_index("move.mpc:1/A\t0\t3\n").unwrap_err().contains("# bones"));
    }
}
