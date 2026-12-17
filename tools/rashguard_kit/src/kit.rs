//! Kit sheet <-> rash guard texture (operator 01/12/2026). The sheet is 2:1:
//! FRONT on the left half, BACK seen from behind on the right half, each half
//! the same orthographic frame (`Camera::fit`) over the rash guard. Artists
//! never paint UVs: `bake` projects both views onto the mesh.

use crate::mesh::{Bounds, RashMesh};
use crate::sleeve::SleeveArt;
use crate::raster::{blend, dilate, rasterize, sample, to_pixel};
use image::{Rgb, RgbImage};

/// Pixels of one half of the sheet, and of the texture (1024 until 10/12/2026).
pub const HALF: u32 = 2048;
pub const TEXTURE: u32 = 2048;
/// Landmarks of the template are measured on a half this wide.
pub const UNITS: f32 = 1024.0;
pub const MARGIN: u32 = 32;
const FRAME_MARGIN: f32 = 1.08;
const PAPER: Rgb<u8> = Rgb([255, 255, 255]);
const SILHOUETTE: Rgb<u8> = Rgb([219, 219, 219]);
const OUTLINE: Rgb<u8> = Rgb([84, 84, 92]);
const OUTLINE_PX: i32 = 6;
/// Sheet texels this far inside the silhouette count as fabric (skips the
/// template outline and anti-aliased edges of the artist's drawing).
const FABRIC_INSET: i32 = OUTLINE_PX + 3;
/// How far fabric colour is pushed past the silhouette before projecting, so
/// faces seen edge-on (underarms, sleeve sides) never sample paper or outline.
const BLEED_PX: u32 = 192;
const PREVIEW_BACKGROUND: Rgb<u8> = Rgb([46, 46, 51]);
/// Normal Z -> front weight: 1 facing the front camera, 0 the back, soft sides.
const FACING_SLOPE: f32 = 3.0;

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum View {
    Front,
    Back,
}

/// Orthographic frame shared by the template, the projection and the preview.
#[derive(Debug, Clone, Copy)]
pub struct Camera {
    center: [f32; 2],
    scale: f32,
}

impl Camera {
    /// Square frame around the mesh, centred, 8% margin.
    pub fn fit(bounds: Bounds) -> Camera {
        let width = bounds.max[0] - bounds.min[0];
        let height = bounds.max[1] - bounds.min[1];
        let center = [(bounds.min[0] + bounds.max[0]) * 0.5, (bounds.min[1] + bounds.max[1]) * 0.5];
        Camera { center, scale: width.max(height) * FRAME_MARGIN }
    }

    /// Normalized position (0..1, top-left origin) inside one half of the sheet.
    /// The back is seen from behind, so the fighter's left is on the image left.
    pub fn project(&self, view: View, p: [f32; 3]) -> [f32; 2] {
        let across = (p[0] - self.center[0]) / self.scale;
        let u = match view {
            View::Front => across + 0.5,
            View::Back => 0.5 - across,
        };
        [u, 0.5 - (p[1] - self.center[1]) / self.scale]
    }

    /// glTF (x, y) of a normalized position in one half (inverse of `project`).
    pub fn unproject(&self, view: View, uv: [f32; 2]) -> [f32; 2] {
        let across = match view {
            View::Front => uv[0] - 0.5,
            View::Back => 0.5 - uv[0],
        };
        [self.center[0] + across * self.scale, self.center[1] + (0.5 - uv[1]) * self.scale]
    }
}

fn sheet_uv(view: View, half_uv: [f32; 2]) -> [f32; 2] {
    let offset = if view == View::Front { 0.0 } else { 0.5 };
    [offset + half_uv[0] * 0.5, half_uv[1]]
}

fn front_weight(normal: [f32; 3]) -> f32 {
    let length = (normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]).sqrt().max(1e-6);
    (0.5 + FACING_SLOPE * normal[2] / length).clamp(0.0, 1.0)
}

/// The blank sheet artists draw on: grey silhouettes with a dark outline.
pub fn template(mesh: &RashMesh) -> RgbImage {
    let camera = Camera::fit(mesh.bounds());
    let mut sheet = RgbImage::from_pixel(HALF * 2, HALF, PAPER);
    for (index, view) in [View::Front, View::Back].into_iter().enumerate() {
        let mask = silhouette(mesh, &camera, view);
        paint_half(&mut sheet, &mask, index as u32 * HALF);
    }
    sheet
}

fn silhouette(mesh: &RashMesh, camera: &Camera, view: View) -> Vec<bool> {
    let mut mask = vec![false; (HALF * HALF) as usize];
    for tri in &mesh.triangles {
        let screen = tri.map(|i| camera.project(view, mesh.positions[i]).map(|c| c * HALF as f32));
        rasterize(screen, HALF, HALF, |x, y, _| mask[(y * HALF + x) as usize] = true);
    }
    mask
}

fn paint_half(sheet: &mut RgbImage, mask: &[bool], left: u32) {
    for y in 0..HALF {
        for x in 0..HALF {
            if mask[(y * HALF + x) as usize] {
                let color = if near(mask, x as i32, y as i32, OUTLINE_PX) { OUTLINE } else { SILHOUETTE };
                sheet.put_pixel(left + x, y, color);
            }
        }
    }
}

/// True when a pixel outside the silhouette lies within `radius` (a square).
fn near(mask: &[bool], x: i32, y: i32, radius: i32) -> bool {
    let inside = |x: i32, y: i32| x >= 0 && y >= 0 && x < HALF as i32 && y < HALF as i32 && mask[(y * HALF as i32 + x) as usize];
    (-radius..=radius).any(|dy| (-radius..=radius).any(|dx| !inside(x + dx, y + dy)))
}

/// Projects a kit sheet onto the rash guard and returns its UV texture.
pub fn bake(mesh: &RashMesh, sheet: &RgbImage) -> RgbImage {
    bake_with(mesh, sheet, None)
}

/// `bake`, with the sleeves taken from the flat artwork round the arm
/// (`SleeveArt`) instead of the sheet.
pub fn bake_with(mesh: &RashMesh, sheet: &RgbImage, sleeves: Option<&SleeveArt>) -> RgbImage {
    let camera = Camera::fit(mesh.bounds());
    let sheet = &fabric_only(mesh, &camera, sheet);
    let mut texture = RgbImage::from_pixel(TEXTURE, TEXTURE, PAPER);
    let mut filled = vec![false; (TEXTURE * TEXTURE) as usize];
    for tri in &mesh.triangles {
        let uv = tri.map(|i| mesh.uvs[i].map(|c| c * TEXTURE as f32));
        let positions = tri.map(|i| mesh.positions[i]);
        let normals = tri.map(|i| mesh.normals[i]);
        rasterize(uv, TEXTURE, TEXTURE, |x, y, w| {
            let position = blend(positions, w);
            let color = sleeves.and_then(|s| s.color(position)).unwrap_or_else(|| kit_color(sheet, &camera, position, blend(normals, w)));
            texture.put_pixel(x, y, to_pixel(color));
            filled[(y * TEXTURE + x) as usize] = true;
        });
    }
    dilate(&mut texture, &mut filled, MARGIN);
    texture
}

/// Repaint UV texels using their bind-pose position, then refresh island padding.
pub fn repaint(
    mesh: &RashMesh,
    source: &RgbImage,
    color: impl Fn([f32; 3], [f32; 3]) -> [f32; 3],
) -> RgbImage {
    let mut output = source.clone();
    let mut filled = vec![false; (TEXTURE * TEXTURE) as usize];
    for triangle in &mesh.triangles {
        let uv = triangle.map(|i| mesh.uvs[i].map(|value| value * TEXTURE as f32));
        let positions = triangle.map(|i| mesh.positions[i]);
        rasterize(uv, TEXTURE, TEXTURE, |x, y, weights| {
            let original = source.get_pixel(x, y).0.map(f32::from);
            output.put_pixel(x, y, to_pixel(color(blend(positions, weights), original)));
            filled[(y * TEXTURE + x) as usize] = true;
        });
    }
    dilate(&mut output, &mut filled, MARGIN);
    output
}

/// The sheet at template size with only the fabric kept and bled outward.
fn fabric_only(mesh: &RashMesh, camera: &Camera, sheet: &RgbImage) -> RgbImage {
    let mut out = image::imageops::resize(sheet, HALF * 2, HALF, image::imageops::FilterType::Triangle);
    let mut filled = vec![false; (HALF * 2 * HALF) as usize];
    for (index, view) in [View::Front, View::Back].into_iter().enumerate() {
        let mask = silhouette(mesh, camera, view);
        for y in 0..HALF {
            for x in 0..HALF {
                let fabric = mask[(y * HALF + x) as usize] && !near(&mask, x as i32, y as i32, FABRIC_INSET);
                filled[(y * HALF * 2 + index as u32 * HALF + x) as usize] = fabric;
            }
        }
    }
    dilate(&mut out, &mut filled, BLEED_PX);
    out
}

fn kit_color(sheet: &RgbImage, camera: &Camera, position: [f32; 3], normal: [f32; 3]) -> [f32; 3] {
    let front = sheet_uv(View::Front, camera.project(View::Front, position));
    let back = sheet_uv(View::Back, camera.project(View::Back, position));
    let (a, b) = (sample(sheet, front[0], front[1]), sample(sheet, back[0], back[1]));
    let weight = front_weight(normal);
    std::array::from_fn(|c| a[c] * weight + b[c] * (1.0 - weight))
}

/// Front | back renders of the rash guard wearing `texture` (to check a bake).
pub fn preview(mesh: &RashMesh, texture: &RgbImage) -> RgbImage {
    let camera = Camera::fit(mesh.bounds());
    let mut out = RgbImage::from_pixel(HALF * 2, HALF, PREVIEW_BACKGROUND);
    for (index, view) in [View::Front, View::Back].into_iter().enumerate() {
        render_view(mesh, texture, &camera, view, &mut out, index as u32 * HALF);
    }
    out
}

fn render_view(mesh: &RashMesh, texture: &RgbImage, camera: &Camera, view: View, out: &mut RgbImage, left: u32) {
    let toward = if view == View::Front { 1.0 } else { -1.0 };
    let mut depth = vec![f32::MIN; (HALF * HALF) as usize];
    for tri in &mesh.triangles {
        let screen = tri.map(|i| camera.project(view, mesh.positions[i]).map(|c| c * HALF as f32));
        let near = tri.map(|i| [mesh.positions[i][2] * toward]);
        let (uvs, normals) = (tri.map(|i| mesh.uvs[i]), tri.map(|i| mesh.normals[i]));
        rasterize(screen, HALF, HALF, |x, y, w| {
            let z = blend(near, w)[0];
            if z > depth[(y * HALF + x) as usize] {
                depth[(y * HALF + x) as usize] = z;
                out.put_pixel(left + x, y, shaded(texture, blend(uvs, w), blend(normals, w), toward));
            }
        });
    }
}

fn shaded(texture: &RgbImage, uv: [f32; 2], normal: [f32; 3], toward: f32) -> Rgb<u8> {
    let length = (normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]).sqrt().max(1e-6);
    let light = 0.55 + 0.45 * (normal[2] * toward / length).abs();
    to_pixel(sample(texture, uv[0], uv[1]).map(|c| c * light))
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::mesh;
    use std::path::Path;

    fn rash_guard() -> RashMesh {
        let model = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../inputs/kit_garments.glb");
        mesh::load(&model, 0).expect("kit_garments rash guard")
    }

    fn two_colour_sheet() -> RgbImage {
        RgbImage::from_fn(HALF * 2, HALF, |x, _| if x < HALF { Rgb([220, 20, 20]) } else { Rgb([20, 40, 220]) })
    }

    #[test]
    fn camera_centres_the_mesh_and_mirrors_the_back() {
        let camera = Camera { center: [0.0, 1.3], scale: 1.0 };
        assert_eq!(camera.project(View::Front, [0.0, 1.3, 0.0]), [0.5, 0.5]);
        assert_eq!(camera.project(View::Front, [0.25, 1.3, 0.0])[0], 0.75);
        assert_eq!(camera.project(View::Back, [0.25, 1.3, 0.0])[0], 0.25);
        assert_eq!(sheet_uv(View::Back, [0.5, 0.5]), [0.75, 0.5]);
    }

    #[test]
    fn the_front_island_faces_plus_z() {
        // UV layout: front over back (top-left origin; tools/blender/human_garments.py).
        let mesh = rash_guard();
        let front: Vec<f32> = mesh.triangles.iter().filter_map(|t| {
            let uv = blend(t.map(|i| mesh.uvs[i]), [1.0 / 3.0; 3]);
            (uv[0] > 0.4 && uv[0] < 0.6 && uv[1] < 0.4).then(|| blend(t.map(|i| mesh.normals[i]), [1.0 / 3.0; 3])[2])
        }).collect();
        assert!(!front.is_empty() && front.iter().sum::<f32>() / front.len() as f32 > 0.5);
    }

    #[test]
    fn bake_puts_the_front_over_the_back() {
        let texture = bake(&rash_guard(), &two_colour_sheet());
        let chest = texture.get_pixel(TEXTURE / 2, TEXTURE / 4).0;
        let back = texture.get_pixel(TEXTURE / 2, TEXTURE * 3 / 4).0;
        assert!(chest[0] > 200 && chest[2] < 40, "chest {chest:?}");
        assert!(back[2] > 200 && back[0] < 40, "back {back:?}");
    }

    #[test]
    fn edge_on_faces_never_take_paper_or_outline() {
        // The template itself (grey fabric, dark outline, white paper) bakes to grey only.
        let mesh = rash_guard();
        let texture = bake(&mesh, &template(&mesh));
        let mut island = vec![false; (TEXTURE * TEXTURE) as usize];
        for tri in &mesh.triangles {
            let uv = tri.map(|i| mesh.uvs[i].map(|c| c * TEXTURE as f32));
            rasterize(uv, TEXTURE, TEXTURE, |x, y, _| island[(y * TEXTURE + x) as usize] = true);
        }
        let grey = SILHOUETTE.0;
        let off = texture.enumerate_pixels().filter(|(x, y, p)| {
            island[(y * TEXTURE + x) as usize] && p.0.iter().zip(grey).any(|(a, b)| a.abs_diff(b) > 6)
        }).count();
        assert_eq!(off, 0, "{off} mesh texels off the fabric grey");
    }

    #[test]
    fn template_has_two_silhouettes_on_white() {
        let sheet = template(&rash_guard());
        assert_eq!(sheet.dimensions(), (HALF * 2, HALF));
        assert_eq!(*sheet.get_pixel(0, 0), PAPER);
        assert_eq!(*sheet.get_pixel(HALF / 2, HALF / 2), SILHOUETTE);
        assert_eq!(*sheet.get_pixel(HALF + HALF / 2, HALF / 2), SILHOUETTE);
    }

    #[test]
    fn preview_shows_each_side_in_its_colour() {
        let mesh = rash_guard();
        let image = preview(&mesh, &bake(&mesh, &two_colour_sheet()));
        let front = image.get_pixel(HALF / 2, HALF / 2).0;
        let back = image.get_pixel(HALF + HALF / 2, HALF / 2).0;
        assert!(front[0] > front[2] * 3, "front {front:?}");
        assert!(back[2] > back[0] * 3, "back {back:?}");
    }
}

/// Open edges of the garment on one view, in template units: the points to
/// re-measure a template's landmarks from after the mesh changes (the
/// silhouette hides the front collar behind the nape). Edges are matched by
/// position, because the front and back UV islands split the vertices.
pub fn rim(mesh: &RashMesh, view: View) -> Vec<[f32; 2]> {
    let camera = Camera::fit(mesh.bounds());
    let key = |i: usize| mesh.positions[i].map(|c| (c * 1e4).round() as i64);
    let mut uses: std::collections::HashMap<[[i64; 3]; 2], (u32, usize)> = std::collections::HashMap::new();
    for tri in &mesh.triangles {
        for k in 0..3 {
            let (a, b) = (tri[k], tri[(k + 1) % 3]);
            let mut edge = [key(a), key(b)];
            edge.sort();
            uses.entry(edge).or_insert((0, a)).0 += 1;
        }
    }
    let faces = |normal: [f32; 3]| if view == View::Front { normal[2] >= 0.0 } else { normal[2] < 0.0 };
    let mut points: Vec<[f32; 2]> = uses
        .values()
        .filter(|(count, vertex)| *count == 1 && faces(mesh.normals[*vertex]))
        .map(|(_, vertex)| camera.project(view, mesh.positions[*vertex]).map(|c| (c * UNITS).round()))
        .collect();
    points.sort_by(|a, b| a.partial_cmp(b).unwrap());
    points.dedup();
    points
}
