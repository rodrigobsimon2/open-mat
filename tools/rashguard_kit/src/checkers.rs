//! Mesh-space print for the Braus Chess artwork. Orthographic projection
//! broadens checks where the fabric turns away from the front/back cameras.
//! Keep the artwork's panels, waistband and marks from the flat-art bake,
//! and draw the checks across those panels in surface coordinates.

use crate::kit::{MARGIN, TEXTURE};
use crate::mesh::RashMesh;
use crate::raster::{blend, dilate, rasterize, to_pixel};
use image::RgbImage;
use std::f32::consts::TAU;

const CREAM: [f32; 3] = [240.0, 231.0, 210.0];
const BROWN: [f32; 3] = [108.0, 85.0, 65.0];
const SHIRT_CHECK_M: f32 = 0.040;
const SHORTS_CHECK_M: f32 = 0.054;

/// Uses the fitted art as the mask for the checker fabric. The shirts' blue
/// panels and marks, and the shorts' waistband and woven badge, stay fitted.
pub fn wrap(mesh: &RashMesh, source: &RgbImage, shorts: bool) -> RgbImage {
    let mut output = source.clone();
    let mut filled = vec![false; (TEXTURE * TEXTURE) as usize];
    for triangle in &mesh.triangles {
        let uv = triangle.map(|i| mesh.uvs[i].map(|value| value * TEXTURE as f32));
        let positions = triangle.map(|i| mesh.positions[i]);
        rasterize(uv, TEXTURE, TEXTURE, |x, y, weights| {
            let original = source.get_pixel(x, y).0.map(f32::from);
            let color = recolor(blend(positions, weights), original, shorts);
            output.put_pixel(x, y, to_pixel(color));
            filled[(y * TEXTURE + x) as usize] = true;
        });
    }
    dilate(&mut output, &mut filled, MARGIN);
    output
}

fn recolor(p: [f32; 3], original: [f32; 3], shorts: bool) -> [f32; 3] {
    let (uv, amount) = if shorts {
        shorts_print(p)
    } else {
        shirt_print(p, original)
    };
    let pattern = pattern_color(uv);
    std::array::from_fn(|c| original[c] + (pattern[c] - original[c]) * amount)
}

fn shirt_print([x, y, z]: [f32; 3], [r, _, b]: [f32; 3]) -> ([f32; 2], f32) {
    // The sleeve tool already wraps the printed sleeves around the arms.
    // Use the warm fabric below the armpit to isolate the torso side panels.
    let warm_fabric = ((r - b + 3.0) / 14.0).clamp(0.0, 1.0);
    let side = ((x.abs() - 0.094) / 0.021).clamp(0.0, 1.0);
    let below_sleeve = ((1.43 - y) / 0.018).clamp(0.0, 1.0);
    let inside_sleeve = ((0.222 - x.abs()) / 0.022).clamp(0.0, 1.0);
    let torso = [
        (x / 0.17).atan2((z - 0.04) / 0.132) * 0.14 / SHIRT_CHECK_M,
        y / SHIRT_CHECK_M,
    ];
    (torso, warm_fabric * side * below_sleeve * inside_sleeve)
}

fn shorts_print([x, y, z]: [f32; 3]) -> ([f32; 2], f32) {
    // The two front halves meet at x=0. Mirroring the ring coordinates gives
    // the same check phase on both halves, including across the back seam.
    let leg_center = 0.112 + (0.85 - y).clamp(0.0, 0.20) * 0.24;
    let angle = ((x.abs() - leg_center) / 0.125).atan2((z - 0.012) / 0.145);
    let around = angle / TAU * 16.0 + 0.58;
    // Preserve the waistband and the sewn infinity badge on the front right
    // of the artwork. The soft edges follow the fit without adding a border.
    let waistband = ((1.014 - y) / 0.008).clamp(0.0, 1.0);
    let badge =
        if x > 0.0 && z > 0.085 && (0.146..0.215).contains(&x) && (0.698..0.756).contains(&y) {
            0.0
        } else {
            1.0
        };
    ([around, y / SHORTS_CHECK_M], waistband * badge)
}

fn pattern_color([u, v]: [f32; 2]) -> [f32; 3] {
    // Round off and slightly roughen the edges, as in the print on the art.
    let wave = |x: f32, y: f32| ((x * TAU * 3.0).sin() + (y * TAU * 4.0).sin()) * 0.013;
    let (u, v) = (u + wave(u, v), v + wave(v, u));
    let band = |x: f32| ((x * std::f32::consts::PI).sin() * 24.0).clamp(-1.0, 1.0);
    let ink = 0.5 + 0.5 * band(u) * band(v);
    std::array::from_fn(|c| CREAM[c] + (BROWN[c] - CREAM[c]) * ink)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn checks_alternate_and_repeat_around_the_garment() {
        assert_eq!(pattern_color([0.5, 0.5]), BROWN);
        assert_eq!(pattern_color([1.5, 0.5]), CREAM);
        assert_eq!(pattern_color([16.5, 0.5]), BROWN);
        assert_eq!(pattern_color([0.5, 1.5]), CREAM);
    }

    #[test]
    fn shorts_keep_the_waistband_and_badge() {
        assert_eq!(shorts_print([0.0, 1.07, 0.14]).1, 0.0);
        assert_eq!(shorts_print([0.18, 0.72, 0.14]).1, 0.0);
        assert_eq!(shorts_print([0.18, 0.72, -0.14]).1, 1.0);
        assert_eq!(shorts_print([0.19, 0.86, 0.05]).1, 1.0);
    }

    #[test]
    fn shirt_recolors_only_the_warm_torso_panels() {
        assert_eq!(shirt_print([0.17, 1.25, 0.07], CREAM).1, 1.0);
        assert_eq!(shirt_print([0.17, 1.25, 0.07], [26.0, 71.0, 106.0]).1, 0.0);
        assert_eq!(shirt_print([0.31, 1.38, 0.07], CREAM).1, 0.0);
        assert_eq!(shirt_print([0.10, 1.49, 0.07], CREAM).1, 0.0);
    }
}
