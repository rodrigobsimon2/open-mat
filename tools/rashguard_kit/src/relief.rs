//! Seams and folds of a sculpted garment as the game garment's normal map
//! and cavity map (operator 10/12/2026: the plain white uniform was one
//! smooth mass). Input: a kit sheet whose grey is height
//! (tools/blender/garment_relief.py); output: OUT_normal.png (OpenGL, the
//! Godot convention) and OUT_cavity.png (white flush, dark in the folds).

use crate::kit::{self, TEXTURE};
use crate::mesh::RashMesh;
use image::{GrayImage, Luma, Rgb, RgbImage};

/// Metres of one grey level (garment_relief.py FULL_M over 127 levels).
const LEVEL_M: f32 = 0.004 / 127.0;
/// Box blurs that hide the steps between grey levels, in texels.
const SMOOTH: (usize, usize) = (2, 3);
/// A fold is dark by how far it lies under its surroundings this wide.
const CAVITY_RADIUS: usize = 12;
/// Metres below the surroundings that take the cavity to half.
const CAVITY_HALF_M: f32 = 0.0022;
const CAVITY_FLOOR: f32 = 0.35;

pub fn write(mesh: &RashMesh, sheet: &RgbImage, out: &str) -> Result<String, String> {
    let heights = smooth(&heights(&kit::bake(mesh, sheet)), SMOOTH.0, SMOOTH.1);
    let save = |name: &str, result: image::ImageResult<()>| result.map_err(|e| format!("cannot write {out}_{name}.png: {e}"));
    save("normal", normals(&heights, texel_metres(mesh)).save(format!("{out}_normal.png")))?;
    save("cavity", cavity(&heights).save(format!("{out}_cavity.png")))?;
    Ok(format!("wrote {out}_normal.png and {out}_cavity.png"))
}

fn heights(texture: &RgbImage) -> Vec<f32> {
    texture.pixels().map(|p| (f32::from(p.0[0]) - 128.0) * LEVEL_M).collect()
}

/// Mean width of a texel on the garment, in metres.
fn texel_metres(mesh: &RashMesh) -> f32 {
    let (mut cloth, mut sheet) = (0.0, 0.0);
    for tri in &mesh.triangles {
        let [a, b, c] = tri.map(|i| mesh.positions[i]);
        let (u, v): ([f32; 3], [f32; 3]) = (std::array::from_fn(|k| b[k] - a[k]), std::array::from_fn(|k| c[k] - a[k]));
        let cross = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]];
        cloth += cross.iter().map(|x| x * x).sum::<f32>().sqrt();
        let [a, b, c] = tri.map(|i| mesh.uvs[i]);
        sheet += ((b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])).abs();
    }
    (cloth / sheet.max(1e-9)).sqrt() / TEXTURE as f32
}

fn normals(heights: &[f32], texel: f32) -> RgbImage {
    let side = TEXTURE as usize;
    let at = |x: usize, y: usize| heights[y.min(side - 1) * side + x.min(side - 1)];
    RgbImage::from_fn(TEXTURE, TEXTURE, |x, y| {
        let (x, y) = (x as usize, y as usize);
        let across = (at(x + 1, y) - at(x.saturating_sub(1), y)) / (2.0 * texel);
        let down = (at(x, y + 1) - at(x, y.saturating_sub(1))) / (2.0 * texel);
        let length = (across * across + down * down + 1.0).sqrt();
        Rgb([-across, down, 1.0].map(|c| ((c / length * 0.5 + 0.5) * 255.0).round() as u8))
    })
}

fn cavity(heights: &[f32]) -> GrayImage {
    let around = smooth(heights, CAVITY_RADIUS, 2);
    GrayImage::from_fn(TEXTURE, TEXTURE, |x, y| {
        let i = (y * TEXTURE + x) as usize;
        let depth = (around[i] - heights[i]).max(0.0);
        Luma([((1.0 - 0.5 * depth / CAVITY_HALF_M).max(CAVITY_FLOOR) * 255.0).round() as u8])
    })
}

/// `rounds` box blurs of the texture-sized `values`.
fn smooth(values: &[f32], radius: usize, rounds: usize) -> Vec<f32> {
    let side = TEXTURE as usize;
    let mut out = values.to_vec();
    for _ in 0..rounds {
        for stride in [1, side] {
            out = blur_lines(&out, radius, stride);
        }
    }
    out
}

/// One box blur along rows (`stride` 1) or columns (`stride` the side).
fn blur_lines(values: &[f32], radius: usize, stride: usize) -> Vec<f32> {
    let side = TEXTURE as usize;
    let mut out = vec![0.0; values.len()];
    for line in 0..side {
        let place = |k: usize| if stride == 1 { line * side + k } else { k * side + line };
        let mut total = 0.0f64;
        let mut running = vec![0.0f64];
        for k in 0..side {
            total += f64::from(values[place(k)]);
            running.push(total);
        }
        for k in 0..side {
            let (low, high) = (k.saturating_sub(radius), (k + radius + 1).min(side));
            out[place(k)] = ((running[high] - running[low]) / (high - low) as f64) as f32;
        }
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    fn ridge() -> Vec<f32> {
        let side = TEXTURE as usize;
        (0..side * side).map(|i| if (1000..1010).contains(&(i % side)) { 0.002 } else { 0.0 }).collect()
    }

    #[test]
    fn a_seam_leans_the_normals_off_its_two_edges() {
        let map = normals(&smooth(&ridge(), 2, 3), 0.001);
        assert_eq!(*map.get_pixel(200, 200), Rgb([128, 128, 255]));
        let (left, right) = (map.get_pixel(999, 500).0[0], map.get_pixel(1010, 500).0[0]);
        assert!(left < 100 && right > 156, "{left} {right}");
    }

    #[test]
    fn only_folds_are_dark() {
        let sunk: Vec<f32> = ridge().iter().map(|h| -h).collect();
        let map = cavity(&sunk);
        assert!(map.get_pixel(1005, 500).0[0] < 220);
        assert_eq!(map.get_pixel(200, 500).0[0], 255);
    }
}
