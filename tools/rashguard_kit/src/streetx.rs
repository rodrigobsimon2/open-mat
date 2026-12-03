//! Surface mapping for the printed StreetX panels. The layout is baked into
//! the kit UVs once, and the game's material applies the seams and lighting.

use crate::kit;
use crate::mesh::RashMesh;
use crate::raster::sample;
use crate::sleeve::decal_color;
use image::{RgbImage, RgbaImage};
use std::f32::consts::{FRAC_PI_2, TAU};

/// Tile the same flag across the left side panel and the printed shorts leg.
pub fn flags(mesh: &RashMesh, source: &RgbImage, flag: &RgbImage, shorts: bool) -> RgbImage {
    kit::repaint(mesh, source, |p, original| {
        let uv = if shorts { leg_flag(p) } else { side_flag(p) };
        let amount = flag_mask(original);
        if amount == 0.0 {
            return original;
        }
        let ink = sample(flag, uv[0].rem_euclid(1.0), uv[1].rem_euclid(1.0));
        let cloth = [23.0, 95.0, 175.0];
        std::array::from_fn(|c| cloth[c] + (ink[c] - cloth[c]) * amount)
    })
}

fn flag_mask([r, g, b]: [f32; 3]) -> f32 {
    if g < r + 30.0 {
        return 0.0;
    }
    ((g - b + 26.0) / 175.0).clamp(0.0, 1.0)
}

fn leg_flag([x, y, z]: [f32; 3]) -> [f32; 2] {
    let center = 0.112 + (0.85 - y).clamp(0.0, 0.20) * 0.24;
    let around = ((-x - center) / 0.125).atan2((z - 0.012) / 0.145);
    [0.60 - around / TAU * 3.0, (1.025 - y) / 0.151]
}

fn side_flag([x, y, z]: [f32; 3]) -> [f32; 2] {
    let around = ((-x) / 0.17).atan2((z - 0.04) / 0.132);
    [
        0.51 - (around - FRAC_PI_2) * 0.14 / 0.185,
        (1.42 - y) / 0.098,
    ]
}

/// Put graphics authored in metres onto the front/back torso, keeping a
/// single scale for both axes. The horizontal axis follows the chest curve.
pub fn torso(mesh: &RashMesh, source: &RgbImage, front: &RgbaImage, back: &RgbaImage) -> RgbImage {
    kit::repaint(mesh, source, |p, original| {
        let (on_front, [u, v]) = torso_projection(p);
        let [r, g, b, alpha] = decal_color(if on_front { front } else { back }, u, v);
        let ink = [r, g, b];
        std::array::from_fn(|c| original[c] * (1.0 - alpha) + ink[c])
    })
}

fn torso_projection([x, y, z]: [f32; 3]) -> (bool, [f32; 2]) {
    let front = z >= 0.025;
    let horizontal = if front { x } else { -x };
    let arc = (horizontal / 0.17).atan2((z - 0.025).abs() / 0.14) * 0.15;
    (front, [0.5 + arc / 0.42, (1.58 - y) / 0.52])
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn flags_follow_the_side_and_keep_their_reading_direction() {
        assert_eq!(flag_mask([23.0, 232.0, 41.0]), 1.0);
        assert_eq!(flag_mask([28.0, 101.0, 179.0]), 0.0);
        assert_eq!(flag_mask([237.0, 235.0, 221.0]), 0.0);
        assert!(leg_flag([-0.08, 0.85, 0.14])[0] > leg_flag([-0.17, 0.85, 0.14])[0]);
        assert!(side_flag([-0.17, 1.25, 0.11])[0] > side_flag([-0.17, 1.25, -0.04])[0]);
    }

    #[test]
    fn front_and_back_of_torso_are_upright_in_the_artwork() {
        let (front, uv) = torso_projection([0.1, 1.31, 0.14]);
        assert!(front && uv[0] > 0.5 && uv[1] > 0.5);
        let (front, uv) = torso_projection([0.1, 1.31, -0.09]);
        assert!(!front && uv[0] < 0.5 && uv[1] > 0.5);
    }
}
