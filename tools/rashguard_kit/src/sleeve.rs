//! Sleeves straight from the flat artwork, around the arm (operator
//! 02/12/2026: sleeve prints still wrong after `fit`). A front | back view
//! sees the lateral side of an A-pose arm edge-on, and that is where sleeve
//! prints sit: the artwork draws half of the crown in each view, cut by the
//! outline. Here every sleeve texel gets its place on the arm in 3D: `along`
//! (0 root, 1 elbow, 2 cuff) and the angle `phi` round the arm (0 the
//! lateral line facing up in the A pose, +90 the front, +-180 the medial
//! line). The artwork's front sleeve covers phi 0..180 and its back sleeve
//! 0..-180, the sleeve width being fabric width (a flat drawing), so the two
//! halves meet exactly on the lateral line.
//!
//! Decals: a logo stamped on that frame, centred on the lateral line, read
//! along the arm, for prints the artwork cannot give whole (the "KINGZ"
//! wordmark is drawn as two halves that are not one word).

use crate::fit::{self, ArtPoints, LANDMARKS};
use crate::kit::{Camera, View, HALF};
use crate::mesh::RashMesh;
use crate::raster::sample;
use image::{RgbImage, RgbaImage};

/// Cross-sections (outer, inner) LANDMARKS indices of the image-left and
/// image-right sleeves of a view: root, elbow, cuff.
const IMAGE_LEFT: [(usize, usize); 3] = [(3, 5), (14, 15), (16, 17)];
const IMAGE_RIGHT: [(usize, usize); 3] = [(4, 6), (18, 19), (20, 21)];
/// Template mesh points this close (sheet pixels) to a cross-section centre
/// give the arm axis its depth.
const AXIS_DEPTH_RADIUS: f32 = 14.0;

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Arm {
    /// The fighter's left arm (+X in glTF; image-right on the front view).
    Left,
    Right,
}

impl Arm {
    pub fn parse(name: &str) -> Option<Arm> {
        match name {
            "left_arm" => Some(Arm::Left),
            "right_arm" => Some(Arm::Right),
            _ => None,
        }
    }

    /// The artwork rows of this arm in a view (the back is seen from behind).
    fn rows(self, view: View) -> [(usize, usize); 3] {
        match (self, view) {
            (Arm::Left, View::Front) | (Arm::Right, View::Back) => IMAGE_RIGHT,
            _ => IMAGE_LEFT,
        }
    }
}

/// The arm's axis: centres of root, elbow and cuff in glTF space.
#[derive(Debug, Clone)]
pub struct ArmFrame {
    centres: [[f32; 3]; 3],
}

/// Where a point lies on an arm.
#[derive(Debug, Clone, Copy)]
pub struct OnArm {
    pub along: f32,
    pub phi: f32,
    pub radius: f32,
}

impl ArmFrame {
    pub fn new(mesh: &RashMesh, camera: &Camera, arm: Arm) -> ArmFrame {
        let rows = arm.rows(View::Front);
        let centres = rows.map(|(outer, inner)| {
            let (a, b) = (LANDMARKS[outer].1, LANDMARKS[inner].1);
            let centre = [(a[0] + b[0]) * 0.5, (a[1] + b[1]) * 0.5];
            let xy = camera.unproject(View::Front, [centre[0] / HALF as f32, centre[1] / HALF as f32]);
            let depths: Vec<f32> = mesh.positions.iter().filter(|p| {
                let s = camera.project(View::Front, **p).map(|c| c * HALF as f32);
                (s[0] - centre[0]).hypot(s[1] - centre[1]) < AXIS_DEPTH_RADIUS
            }).map(|p| p[2]).collect();
            let z = if depths.is_empty() { 0.0 } else { depths.iter().sum::<f32>() / depths.len() as f32 };
            [xy[0], xy[1], z]
        });
        ArmFrame { centres }
    }

    pub fn locate(&self, p: [f32; 3]) -> OnArm {
        // The segment (root-elbow or elbow-cuff) nearest to p; the ends extrapolate.
        let mut best: Option<(f32, usize, f32)> = None;
        for segment in 0..2 {
            let (a, b) = (self.centres[segment], self.centres[segment + 1]);
            let d = sub(b, a);
            let t = dot(sub(p, a), d) / dot(d, d);
            let foot = add(a, scale(d, t.clamp(0.0, 1.0)));
            let distance = length(sub(p, foot));
            let t = match segment {
                0 => t.min(1.0),
                _ => t.max(0.0),
            };
            if best.is_none_or(|(d, _, _)| distance < d) {
                best = Some((distance, segment, t));
            }
        }
        let (_, segment, t) = best.unwrap_or((0.0, 0, 0.0));
        let (a, b) = (self.centres[segment], self.centres[segment + 1]);
        let axis = normalize(sub(b, a));
        let radial = sub(p, add(a, scale(sub(b, a), t)));
        let up = normalize(reject([0.0, 1.0, 0.0], axis));
        let front = normalize(reject(reject([0.0, 0.0, 1.0], axis), up));
        let radial = reject(radial, axis);
        OnArm {
            along: segment as f32 + t,
            phi: dot(radial, front).atan2(dot(radial, up)).to_degrees(),
            radius: length(radial),
        }
    }
}

/// A logo on an arm: `image` (alpha = coverage) tinted `tint`, from `along`
/// .0 to .1 (the image's left edge at .1, so it reads from the elbow towards
/// the shoulder like the artwork's sleeve text, letter tops to the front),
/// centred on the lateral line; its width round the arm keeps the image's
/// aspect on the arm's measured radius.
pub struct Decal {
    pub arm: Arm,
    pub image: RgbaImage,
    pub along: (f32, f32),
    pub tint: Option<[f32; 3]>,
}

pub struct SleeveArt {
    art: RgbImage,
    points: ArtPoints,
    camera: Camera,
    frames: [ArmFrame; 2],
    decals: Vec<(Decal, f32)>,
}

impl SleeveArt {
    /// `art` already erased and bled (fit::prepare_art).
    pub fn new(mesh: &RashMesh, art: RgbImage, points: ArtPoints, decals: Vec<Decal>) -> SleeveArt {
        let camera = Camera::fit(mesh.bounds());
        let frames = [ArmFrame::new(mesh, &camera, Arm::Left), ArmFrame::new(mesh, &camera, Arm::Right)];
        let decals = decals.into_iter().map(|decal| {
            let frame = &frames[decal.arm as usize];
            let arc = decal_arc(mesh, &camera, frame, &decal);
            (decal, arc)
        }).collect();
        SleeveArt { art, points, camera, frames, decals }
    }

    /// The sleeve colour at a mesh point, None on the torso.
    pub fn color(&self, position: [f32; 3]) -> Option<[f32; 3]> {
        let arm = self.arm_of(position)?;
        let on = self.frames[arm as usize].locate(position);
        let view = if on.phi >= 0.0 { View::Front } else { View::Back };
        let across = (on.phi.abs() / 180.0).clamp(0.0, 1.0);
        let art_points = if view == View::Front { &self.points.front } else { &self.points.back };
        let rows = arm.rows(view).map(|(outer, inner)| {
            let (a, b) = (art_points[outer], art_points[inner]);
            [a[0] + (b[0] - a[0]) * across, a[1] + (b[1] - a[1]) * across]
        });
        let segment = (on.along.floor() as i32).clamp(0, 1) as usize;
        let t = on.along - segment as f32;
        let (a, b) = (rows[segment], rows[segment + 1]);
        let point = [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t];
        let (w, h) = self.art.dimensions();
        let mut color = sample(&self.art, point[0] / w as f32, point[1] / h as f32);
        for (decal, arc) in &self.decals {
            if decal.arm == arm {
                stamp(&mut color, decal, *arc, on);
            }
        }
        Some(color)
    }

    /// Which arm a point belongs to: its front-view pixel falls in (or
    /// nearest to) a sleeve triangle of the `fit` partition.
    fn arm_of(&self, position: [f32; 3]) -> Option<Arm> {
        let pixel = self.camera.project(View::Front, position).map(|c| c * HALF as f32);
        if !fit::is_sleeve(pixel) {
            return None;
        }
        Some(if position[0] > mid_x(&self.frames) { Arm::Left } else { Arm::Right })
    }
}

fn mid_x(frames: &[ArmFrame; 2]) -> f32 {
    (frames[0].centres[0][0] + frames[1].centres[0][0]) * 0.5
}

/// Degrees round the arm the decal spans: its image aspect over the arm's
/// mean radius between `along` .0 and .1.
fn decal_arc(mesh: &RashMesh, camera: &Camera, frame: &ArmFrame, decal: &Decal) -> f32 {
    let radii: Vec<f32> = mesh.positions.iter().filter_map(|p| {
        let pixel = camera.project(View::Front, *p).map(|c| c * HALF as f32);
        let on = frame.locate(*p);
        (fit::is_sleeve(pixel) && on.along >= decal.along.0 && on.along <= decal.along.1).then_some(on.radius)
    }).collect();
    let radius = if radii.is_empty() { 0.05 } else { radii.iter().sum::<f32>() / radii.len() as f32 };
    let (lo, hi) = (decal.along.0.min(1.0), decal.along.1.min(1.0));
    let upper = length(sub(frame.centres[1], frame.centres[0]));
    let length_on_arm = (hi - lo) * upper + (decal.along.1 - hi).max(0.0) * length(sub(frame.centres[2], frame.centres[1]));
    let (w, h) = decal.image.dimensions();
    (length_on_arm * h as f32 / w as f32 / radius).to_degrees().min(150.0)
}

fn stamp(color: &mut [f32; 3], decal: &Decal, arc: f32, on: OnArm) {
    let (a0, a1) = decal.along;
    if on.along < a0 || on.along > a1 || on.phi.abs() > arc * 0.5 {
        return;
    }
    let u = (a1 - on.along) / (a1 - a0);
    let v = (arc * 0.5 - on.phi) / arc;
    let [r, g, b, alpha] = decal_color(&decal.image, u, v);
    let ink = decal.tint.map_or([r, g, b], |tint| tint.map(|channel| channel * alpha));
    for c in 0..3 {
        color[c] = color[c] * (1.0 - alpha) + ink[c];
    }
}

/// Bilinear premultiplied ink and coverage at normalized (u, v), 0 outside.
pub fn decal_color(image: &RgbaImage, u: f32, v: f32) -> [f32; 4] {
    let (w, h) = image.dimensions();
    let (x, y) = (u * w as f32 - 0.5, v * h as f32 - 0.5);
    let (x0, y0) = (x.floor(), y.floor());
    let (fx, fy) = (x - x0, y - y0);
    let at = |dx: f32, dy: f32| {
        let (px, py) = (x0 + dx, y0 + dy);
        if px < 0.0 || py < 0.0 || px >= w as f32 || py >= h as f32 {
            return [0.0; 4];
        }
        let [r, g, b, a] = image.get_pixel(px as u32, py as u32).0.map(f32::from);
        let a = a / 255.0;
        [r * a, g * a, b * a, a]
    };
    let corners = [at(0.0, 0.0), at(1.0, 0.0), at(0.0, 1.0), at(1.0, 1.0)];
    std::array::from_fn(|c| {
        let top = corners[0][c] * (1.0 - fx) + corners[1][c] * fx;
        let bottom = corners[2][c] * (1.0 - fx) + corners[3][c] * fx;
        top * (1.0 - fy) + bottom * fy
    })
}

fn add(a: [f32; 3], b: [f32; 3]) -> [f32; 3] {
    [a[0] + b[0], a[1] + b[1], a[2] + b[2]]
}
fn sub(a: [f32; 3], b: [f32; 3]) -> [f32; 3] {
    [a[0] - b[0], a[1] - b[1], a[2] - b[2]]
}
fn scale(a: [f32; 3], s: f32) -> [f32; 3] {
    [a[0] * s, a[1] * s, a[2] * s]
}
fn dot(a: [f32; 3], b: [f32; 3]) -> f32 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}
fn length(a: [f32; 3]) -> f32 {
    dot(a, a).sqrt()
}
fn normalize(a: [f32; 3]) -> [f32; 3] {
    scale(a, 1.0 / length(a).max(1e-9))
}
/// `a` without its component along unit vector `n`.
fn reject(a: [f32; 3], n: [f32; 3]) -> [f32; 3] {
    sub(a, scale(n, dot(a, n)))
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::fit;
    use std::path::Path;

    fn rash_guard() -> RashMesh {
        let model = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../godot/assets/caf/characters/face_04.glb");
        crate::mesh::load(&model, 4).expect("face_04 rash guard")
    }

    #[test]
    fn angle_round_the_arm_starts_on_top_and_turns_to_the_front() {
        let mesh = rash_guard();
        let frame = ArmFrame::new(&mesh, &Camera::fit(mesh.bounds()), Arm::Left);
        let [root, elbow, _] = frame.centres;
        let middle = scale(add(root, elbow), 0.5);
        let axis = normalize(sub(elbow, root));
        let up = normalize(reject([0.0, 1.0, 0.0], axis));
        assert!(root[0] > 0.0 && elbow[0] > root[0], "left arm goes to +X: {root:?} {elbow:?}");
        let top = frame.locate(add(middle, scale(up, 0.04)));
        // The arm leans a little in depth: "front" is +Z square to the arm.
        let forward = normalize(reject(reject([0.0, 0.0, 1.0], axis), up));
        let front = frame.locate(add(middle, scale(forward, 0.04)));
        let back = frame.locate(add(middle, scale(forward, -0.04)));
        assert!(top.phi.abs() < 1.0 && (top.along - 0.5).abs() < 0.01, "{top:?}");
        assert!((front.phi - 90.0).abs() < 1.0 && (back.phi + 90.0).abs() < 1.0, "{front:?} {back:?}");
        assert!(forward[2] > 0.9, "the arm's front still faces +Z: {forward:?}");
    }

    #[test]
    fn sleeves_are_split_from_the_torso_at_the_root() {
        assert!(fit::is_sleeve([150.0, 500.0]) && fit::is_sleeve([880.0, 500.0]));
        assert!(!fit::is_sleeve([512.0, 500.0]) && !fit::is_sleeve([450.0, 330.0]));
    }

    #[test]
    fn the_kingz_file_erases_the_drawn_halves_and_stamps_the_logo() {
        let text = include_str!("../../../inputs/rashguard_kits/kingz_brasil_points.txt");
        let (erases, decals) = fit::parse_extras(text).unwrap();
        assert_eq!(erases.len(), 5); // four drawn halves and the neck crown
        assert_eq!(decals.iter().map(|d| (d.arm.as_str(), d.turn)).collect::<Vec<_>>(), [("left_arm", false), ("right_arm", true)]);
        assert!(fit::parse_extras("decal left_arm x.png 0 0 1 1 0 1 0 0").is_err());
    }

    #[test]
    fn full_color_decals_keep_ink_and_ignore_transparent_pixels() {
        let art = RgbaImage::from_fn(2, 1, |x, _| {
            if x == 0 { image::Rgba([200, 20, 40, 255]) } else { image::Rgba([0, 90, 255, 0]) }
        });
        assert_eq!(decal_color(&art, 0.5, 0.5), [100.0, 10.0, 20.0, 0.5]);
        let (_, specs) = fit::parse_extras("decal left_arm x.png 0 0 2 1 0 1").unwrap();
        assert_eq!(specs[0].tint, None);
    }

    #[test]
    fn erase_paints_the_print_with_the_fabric_colour() {
        let yellow = image::Rgb([240, 185, 10]);
        let mut art = RgbImage::from_pixel(64, 32, yellow);
        for y in 12..20 {
            for x in 20..30 {
                art.put_pixel(x, y, image::Rgb([28, 64, 104]));
            }
        }
        let erased = fit::erase(&art, &[fit::Erase { back: false, rect: [10, 6, 40, 26] }]);
        assert_eq!(*erased.get_pixel(25, 16), yellow);
        assert_eq!(*erased.get_pixel(50, 16), yellow);
    }
}
