//! Short sleeves (operator 02/12/2026, docs/kits_rashguard.md): the CAF has
//! only the long-sleeve rash guard, so a short-sleeve kit keeps the sleeve
//! up to `short_t` (0 shoulder joint, 1 elbow joint) and is transparent past
//! it (alpha 0; Godot cuts it with alpha scissor and shows the body's arms,
//! part "ba"). The joints come from tools/export_caf_characters.py
//! (godot/assets/caf/rash_kits/sleeves.json), in glb space, the same as the
//! mesh read here, so the hem matches the body cut.
//!
//! Points file line: `sleeves short`.

use crate::kit::TEXTURE;
use crate::mesh::RashMesh;
use crate::raster::{blend, rasterize};
use image::{Rgba, RgbaImage, RgbImage};
use std::path::Path;

pub struct SleeveCut {
    /// Shoulder, elbow, wrist.
    arms: Vec<[[f32; 3]; 3]>,
    /// Elbow->wrist span (in elbow->wrist lengths) that counts as forearm.
    forearm: [f32; 2],
    short_t: f32,
    underside_t: f32,
    radius: f32,
}

impl SleeveCut {
    pub fn load(path: &Path) -> Result<Self, String> {
        let text = std::fs::read_to_string(path).map_err(|e| format!("cannot read {}: {e} (run tools/export_caf_characters.py)", path.display()))?;
        let json: serde_json::Value = serde_json::from_str(&text).map_err(|e| format!("{}: {e}", path.display()))?;
        let point = |v: &serde_json::Value| -> Option<[f32; 3]> {
            let a = v.as_array()?;
            Some([a.first()?.as_f64()? as f32, a.get(1)?.as_f64()? as f32, a.get(2)?.as_f64()? as f32])
        };
        let mut arms = Vec::new();
        for side in ["L", "R"] {
            let arm = &json["arms"][side];
            let (Some(shoulder), Some(elbow), Some(wrist)) = (point(&arm["shoulder"]), point(&arm["elbow"]), point(&arm["wrist"])) else {
                return Err(format!("{}: arms.{side}.shoulder / elbow / wrist missing (re-export the characters)", path.display()));
            };
            arms.push([shoulder, elbow, wrist]);
        }
        let short_t = json["short_t"].as_f64().ok_or_else(|| format!("{}: short_t missing", path.display()))? as f32;
        let radius = json["arm_radius_m"].as_f64().unwrap_or(0.09) as f32;
        let underside_t = json["underside_t"].as_f64().unwrap_or(0.0) as f32;
        let forearm = [json["forearm_s"][0].as_f64().unwrap_or(-0.1) as f32, json["forearm_s"][1].as_f64().unwrap_or(1.5) as f32];
        Ok(Self { arms, forearm, short_t, underside_t, radius })
    }

    /// Along the nearer arm: upper arm 0 shoulder to 1 elbow, plus
    /// `underside_t` x the downward part of the offset from the arm's axis
    /// (the hem rises under the arm); forearm 1 + the part of elbow->wrist
    /// within `radius` of it (the cuff is off the upper arm line once the elbow
    /// bends); 0 off the arms. Same rule as `_arm_point` in
    /// tools/export_caf_characters.py (glb space: +y is up).
    pub fn t(&self, p: [f32; 3]) -> f32 {
        let mut best: f32 = 0.0;
        for [shoulder, elbow, wrist] in &self.arms {
            let (along, _, distance) = segment(p, *elbow, *wrist);
            if along >= self.forearm[0] && along <= self.forearm[1] && distance < self.radius {
                best = best.max(1.0 + along);
            }
            let (t, closest, distance) = segment(p, *shoulder, *elbow);
            if t > 0.0 && distance < self.radius * t.max(1.0) {
                let down = if distance > 1e-6 { (-(p[1] - closest[1]) / distance).max(0.0) } else { 0.0 };
                best = best.max(t + self.underside_t * down);
            }
        }
        best
    }

    /// The texture with alpha 0 on the sleeve past `short_t`. Texels outside
    /// the UV islands continue the `t` field by the mean of their filled
    /// neighbours, so filtering across an island seam keeps the hem straight
    /// (copying one neighbour's alpha left a step at the seam).
    pub fn apply(&self, mesh: &RashMesh, texture: &RgbImage) -> RgbaImage {
        let field = self.field(mesh);
        RgbaImage::from_fn(TEXTURE, TEXTURE, |x, y| {
            let [r, g, b] = texture.get_pixel(x, y).0;
            let t = field[(y * TEXTURE + x) as usize];
            Rgba([r, g, b, if t <= self.short_t { 255 } else { 0 }])
        })
    }

    /// `t` per texel, interpolated over the UV triangles and dilated.
    pub fn field(&self, mesh: &RashMesh) -> Vec<f32> {
        let size = TEXTURE;
        let mut field = vec![0.0f32; (size * size) as usize];
        let mut filled = vec![false; field.len()];
        let t: Vec<f32> = mesh.positions.iter().map(|p| self.t(*p)).collect();
        for tri in &mesh.triangles {
            let uv = tri.map(|i| mesh.uvs[i].map(|c| c * size as f32));
            let ts = tri.map(|i| [t[i]]);
            rasterize(uv, size, size, |x, y, w| {
                let i = (y * size + x) as usize;
                field[i] = blend(ts, w)[0];
                filled[i] = true;
            });
        }
        // Ring by ring from the islands out to the whole texture: each texel
        // takes the mean of its neighbours filled in earlier rings. Only
        // filling MARGIN px left the far texels opaque, and the mipmaps
        // blended them into a line down the sleeve's seam past the hem.
        const NEIGHBOURS: [(i32, i32); 8] = [(-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1)];
        let neighbours = |i: usize| {
            let (x, y) = ((i as u32 % size) as i32, (i as u32 / size) as i32);
            NEIGHBOURS.iter().filter_map(move |(dx, dy)| {
                let (nx, ny) = (x + dx, y + dy);
                (nx >= 0 && ny >= 0 && nx < size as i32 && ny < size as i32).then(|| (ny as u32 * size + nx as u32) as usize)
            })
        };
        let mut ring: Vec<usize> = (0..field.len())
            .filter(|&i| !filled[i] && neighbours(i).any(|j| filled[j]))
            .collect();
        while !ring.is_empty() {
            let values: Vec<f32> = ring
                .iter()
                .map(|&i| {
                    let (sum, count) = neighbours(i).filter(|&j| filled[j]).fold((0.0f32, 0u32), |(s, c), j| (s + field[j], c + 1));
                    sum / count as f32
                })
                .collect();
            for (&i, v) in ring.iter().zip(values) {
                field[i] = v;
                filled[i] = true;
            }
            let mut next: Vec<usize> = ring.iter().flat_map(|&i| neighbours(i)).filter(|&j| !filled[j]).collect();
            next.sort_unstable();
            next.dedup();
            ring = next;
        }
        field
    }
}

/// (part along start->end, closest point on its line, distance to it).
fn segment(p: [f32; 3], start: [f32; 3], end: [f32; 3]) -> (f32, [f32; 3], f32) {
    let axis: [f32; 3] = std::array::from_fn(|i| end[i] - start[i]);
    let along = (0..3).map(|i| (p[i] - start[i]) * axis[i]).sum::<f32>() / axis.iter().map(|a| a * a).sum::<f32>();
    let closest: [f32; 3] = std::array::from_fn(|i| start[i] + axis[i] * along);
    (along, closest, (0..3).map(|i| (p[i] - closest[i]).powi(2)).sum::<f32>().sqrt())
}

#[cfg(test)]
mod tests {
    use super::*;

    fn cut() -> SleeveCut {
        // Elbows bent: the forearms go forward (+z), off the upper arm lines.
        SleeveCut {
            arms: vec![[[0.2, 1.4, 0.0], [0.4, 1.3, 0.0], [0.4, 1.3, 0.25]], [[-0.2, 1.4, 0.0], [-0.4, 1.3, 0.0], [-0.4, 1.3, 0.25]]],
            forearm: [-0.1, 1.5],
            short_t: 0.55,
            underside_t: 0.25,
            radius: 0.09,
        }
    }

    #[test]
    fn along_the_upper_arm_from_shoulder_to_elbow() {
        let c = cut();
        assert!((c.t([0.3, 1.35, 0.0]) - 0.5).abs() < 1e-4);
        assert!((c.t([-0.45, 1.3, 0.0]) - 1.2).abs() < 1e-3, "past the elbow on the upper arm line");
        assert_eq!(c.t([0.15, 1.0, 0.0]), 0.0, "the waist is off the arm");
        // 5 cm off the axis point at t 0.5, perpendicular and downward
        // (-0.1, -0.2)/|..|: t rises by underside_t x the downward part.
        let n = [-0.1 / 0.2236, -0.2 / 0.2236];
        let below = c.t([0.3 + n[0] * 0.05, 1.35 + n[1] * 0.05, 0.0]);
        assert!((below - (0.5 + 0.25 * 0.2 / 0.2236)).abs() < 1e-3, "{below}");
        let above = c.t([0.3 - n[0] * 0.05, 1.35 - n[1] * 0.05, 0.0]);
        assert!((above - 0.5).abs() < 1e-3, "the top of the arm keeps t: {above}");
    }

    #[test]
    fn the_cuff_of_a_bent_arm_is_past_the_hem() {
        let c = cut();
        // At the wrist, 25 cm in front of the elbow: off the upper arm line.
        assert!((c.t([0.42, 1.3, 0.25]) - 2.0).abs() < 1e-3, "{}", c.t([0.42, 1.3, 0.25]));
        assert!((c.t([-0.4, 1.32, 0.125]) - 1.5).abs() < 1e-3, "mid forearm");
    }

    #[test]
    fn far_texels_keep_the_side_of_the_cut_they_face() {
        // One triangle on the forearm (past the hem), one on the waist.
        let mesh = RashMesh {
            positions: vec![[0.4, 1.3, 0.0], [0.41, 1.3, 0.0], [0.4, 1.31, 0.0], [0.15, 1.0, 0.0], [0.16, 1.0, 0.0], [0.15, 1.01, 0.0]],
            normals: vec![[0.0, 0.0, 1.0]; 6],
            uvs: vec![[0.10, 0.10], [0.20, 0.10], [0.10, 0.20], [0.80, 0.80], [0.90, 0.80], [0.80, 0.90]],
            triangles: vec![[0, 1, 2], [3, 4, 5]],
        };
        let field = cut().field(&mesh);
        let at = |u: f32, v: f32| field[((v * TEXTURE as f32) as u32 * TEXTURE + (u * TEXTURE as f32) as u32) as usize];
        assert!(at(0.02, 0.02) > 0.55, "far from the forearm, still cut away: {}", at(0.02, 0.02));
        assert!(at(0.98, 0.98) < 0.55, "far from the waist, still fabric: {}", at(0.98, 0.98));
    }

    #[test]
    fn the_shipped_joints_load() {
        let path = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../godot/assets/caf/rash_kits/sleeves.json");
        let c = SleeveCut::load(&path).unwrap();
        assert!(c.short_t > 0.3 && c.short_t < 0.9);
        assert!(c.arms[0][0][0] > 0.0 && c.arms[1][0][0] < 0.0, "left arm on +x");
    }
}
