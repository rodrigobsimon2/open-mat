//! The sides of a garment, painted from a patch of the artwork (operator's Open Mat
//! kits, 30/12/2026). The front and the back views see the sides edge-on, so `kit`
//! stretches the last drawn pixels round them: a camo becomes streaks and the drawn
//! outline a black panel. A `sides` line of the points file lays the patch flat there
//! instead, at the artwork's own scale and mirrored to repeat without seams:
//!
//!   sides X0 Y0 X1 Y1 TOP BOTTOM DEGREES [IMAGE]
//!
//! X0..Y1 artwork pixels; TOP and BOTTOM heights of the bind pose in metres; DEGREES how
//! far the patch goes to each side of the seam; IMAGE another artwork of the same scale to
//! take the patch from. Kits without the line do not change.
//! Example: sides 300 80 380 160 0.93 0.60 38

use crate::fit;
use crate::kit::{self, Camera, View, UNITS};
use crate::mesh::RashMesh;
use crate::raster::sample;
use image::RgbImage;
use std::f32::consts::FRAC_PI_2;

/// Width of the patch's soft edge.
const EDGE_DEGREES: f32 = 3.0;

#[derive(Debug, Clone, PartialEq)]
pub struct Sides {
    patch: [f32; 4],
    top: f32,
    bottom: f32,
    reach: f32,
    pub image: Option<String>,
}

/// The `sides` line of a points file, if it has one.
pub fn parse(text: &str) -> Result<Option<Sides>, String> {
    for (number, line) in text.lines().enumerate() {
        let fields: Vec<&str> = line.split('#').next().unwrap_or("").split_whitespace().collect();
        if fields.first() != Some(&"sides") {
            continue;
        }
        let n: Vec<f32> = fields.iter().skip(1).take(7).filter_map(|v| v.parse().ok()).collect();
        if !matches!(fields.len(), 8 | 9) || n.len() != 7 || n[2] <= n[0] || n[3] <= n[1] || n[4] <= n[5] {
            return Err(format!("line {}: expected `sides X0 Y0 X1 Y1 TOP BOTTOM DEGREES [IMAGE]`, with X1 > X0, Y1 > Y0 and TOP > BOTTOM", number + 1));
        }
        return Ok(Some(Sides { patch: [n[0], n[1], n[2], n[3]], top: n[4], bottom: n[5], reach: n[6], image: fields.get(8).map(|path| path.to_string()) }));
    }
    Ok(None)
}

/// `texture` with the patch on both sides. `art_height` is the drawn height of the
/// garment, which gives the patch its scale.
pub fn paint(mesh: &RashMesh, texture: &RgbImage, art: &RgbImage, sides: &Sides, art_height: f32, shorts: bool) -> RgbImage {
    let bounds = mesh.bounds();
    let camera = Camera::fit(bounds);
    let scale = art_height / (bounds.max[1] - bounds.min[1]);
    let (width, height) = art.dimensions();
    kit::repaint(mesh, texture, |p, original| {
        let on_sleeve = !shorts && fit::is_sleeve(camera.project(View::Front, p).map(|c| c * UNITS));
        if on_sleeve || p[1] > sides.top || p[1] < sides.bottom {
            return original;
        }
        let (angle, arc) = if shorts { round_leg(p) } else { round_torso(p) };
        let amount = ((sides.reach - angle.to_degrees().abs()) / EDGE_DEGREES).clamp(0.0, 1.0);
        let [x0, y0, x1, y1] = sides.patch;
        let ink = sample(
            art,
            (x0 + mirrored(arc * scale + (x1 - x0) * 0.5, x1 - x0)) / width as f32,
            (y0 + mirrored((sides.top - p[1]) * scale, y1 - y0)) / height as f32,
        );
        std::array::from_fn(|c| original[c] + (ink[c] - original[c]) * amount)
    })
}

/// (angle from the outer seam, arc length from it in metres) round a leg of the shorts;
/// the inside of the leg is half a turn away.
fn round_leg([x, y, z]: [f32; 3]) -> (f32, f32) {
    let center = 0.112 + (0.85 - y).clamp(0.0, 0.20) * 0.24;
    let angle = ((x.abs() - center) / 0.125).atan2((z - 0.012) / 0.145) - FRAC_PI_2;
    (wrapped(angle), wrapped(angle) * 0.135)
}

fn round_torso([x, _, z]: [f32; 3]) -> (f32, f32) {
    let angle = (x.abs() / 0.17).atan2((z - 0.04) / 0.132) - FRAC_PI_2;
    (angle, angle * 0.15)
}

fn wrapped(angle: f32) -> f32 {
    if angle < -std::f32::consts::PI { angle + std::f32::consts::TAU } else { angle }
}

/// A position inside 0..size that goes back and forth. mirrored(12.0, 10.0) -> 8.0
fn mirrored(value: f32, size: f32) -> f32 {
    let turn = value.rem_euclid(size * 2.0);
    if turn > size { size * 2.0 - turn } else { turn }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn the_line_is_optional_and_checked() {
        assert_eq!(parse("neck_l 1 2 3 4").unwrap(), None);
        let sides = parse("sides 300 80 380 160 0.93 0.60 38  # white").unwrap().unwrap();
        assert_eq!((sides.patch, sides.reach), ([300.0, 80.0, 380.0, 160.0], 38.0));
        assert!(parse("sides 380 80 300 160 0.93 0.60 38").is_err());
        assert!(parse("sides 300 80 380 160").is_err());
    }

    #[test]
    fn the_patch_repeats_mirrored() {
        assert_eq!([mirrored(3.0, 10.0), mirrored(12.0, 10.0), mirrored(23.0, 10.0), mirrored(-3.0, 10.0)], [3.0, 8.0, 3.0, 3.0]);
    }

    #[test]
    fn the_seam_is_the_outside_of_each_leg() {
        for side in [-1.0, 1.0] {
            assert!(round_leg([side * 0.30, 0.80, 0.012]).0.abs() < 1e-3);
            assert!(round_leg([side * 0.01, 0.80, 0.012]).0.abs() > 3.0);
        }
    }
}
