//! Fight shorts (operator 02/12/2026: the CAF 3001 Middle trunks, mid-thigh,
//! no compression): the `pa_s` fabric, mesh 9 of the face_NN characters.
//! Same pipeline as the rash guard: a flat front | back artwork is fitted
//! onto the template by triangles over 11 named landmarks, then baked. The
//! template's legs are a little apart (the model's rest pose); the
//! artwork's hang straight.
//!
//!   # name    front_x front_y  back_x back_y   (artwork pixels)
//!   waist_l   100 142          590 142
//! Example: inputs/trunks_kits/kingz_points.txt.

use crate::fit::{fit_mesh, parse_named, ArtPoints};
use image::RgbImage;

pub const MESH: usize = 9;

/// Landmarks on one half of the shorts template (face_04 `pa_s`,
/// `Camera::fit`); "_l" / "_r" are image sides, the back seen from behind.
pub const LANDMARKS: [(&str, [f32; 2]); 11] = [
    ("waist_l", [236.0, 140.0]),
    ("waist_c", [512.0, 128.0]),
    ("waist_r", [788.0, 140.0]),
    ("side_l", [168.0, 417.0]),
    ("hip_c", [512.0, 417.0]),
    ("side_r", [855.0, 417.0]),
    ("crotch", [512.0, 640.0]),
    ("hem_l_out", [40.0, 778.0]),
    ("hem_l_in", [415.0, 893.0]),
    ("hem_r_in", [608.0, 893.0]),
    ("hem_r_out", [983.0, 778.0]),
];

/// Hips (four triangles round the hip centre), crotch, then each leg.
const TRIANGLES: [[usize; 3]; 10] = [
    [0, 1, 4], [0, 4, 3], [1, 2, 4], [2, 5, 4],
    [3, 4, 6], [4, 5, 6],
    [3, 6, 8], [3, 8, 7],
    [5, 9, 6], [5, 10, 9],
];

pub fn parse_points(text: &str) -> Result<ArtPoints, String> {
    let names: Vec<&str> = LANDMARKS.iter().map(|(name, _)| *name).collect();
    let (front, back) = parse_named(text, &names)?;
    Ok(ArtPoints { front, back })
}

pub fn fit(art: &RgbImage, points: &ArtPoints, template: &RgbImage) -> RgbImage {
    fit_mesh(art, points, &LANDMARKS.map(|(_, p)| p), &TRIANGLES, template)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn the_kingz_points_keep_every_triangle_upright() {
        let art = parse_points(include_str!("../../../inputs/trunks_kits/kingz_points.txt")).unwrap();
        let template = LANDMARKS.map(|(_, p)| p);
        let sign = |pts: &[[f32; 2]], t: [usize; 3]| {
            let (a, b, c) = (pts[t[0]], pts[t[1]], pts[t[2]]);
            ((b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])).signum()
        };
        for t in TRIANGLES {
            assert_eq!(sign(&template, t), sign(&art.front, t), "front {t:?}");
            assert_eq!(sign(&template, t), sign(&art.back, t), "back {t:?}");
        }
    }
}
