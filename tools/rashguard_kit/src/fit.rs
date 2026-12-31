//! Fits a flat rash guard artwork (the usual product shot: front | back, arms
//! hanging down) onto the template sheet, whose arms are out in the model's
//! A pose. The garment is split in triangles over 22 named landmarks (torso,
//! each sleeve root, elbow and cuff); each triangle of the template maps
//! affinely onto the same triangle of the artwork, so the torso keeps its
//! print and the sleeves rotate up without tearing at shared edges. Pixels
//! outside every triangle (curved outlines) extend the nearest triangle.
//!
//! The artwork's landmarks come from a text file, one per line:
//!   # name    front_x front_y  back_x back_y   (artwork pixels)
//!   neck_l    189 137          699 137
//! Example: inputs/rashguard_kits/kingz_brasil_points.txt.

use crate::drape::Drape;
use crate::keep::{Keep, Keeps};
use crate::kit::{HALF, UNITS};
use crate::raster::{dilate, sample};
use image::{Rgb, RgbImage};

/// Landmark names and their place on one half of the template sheet
/// (kit_garments rash guard, `Camera::fit`). The back half is the same
/// silhouette; its collar sits higher (BACK_NECK). The hem is where the
/// shorts' waistband covers it, above the mesh's own tucked edge.
/// "_up" / "_lo" on a sleeve: the edge that faces up / down in the A pose,
/// i.e. the outer / inner edge of an arm hanging down.
pub const LANDMARKS: [(&str, [f32; 2]); 22] = [
    ("neck_l", [448.0, 306.0]),
    ("neck_c", [512.0, 336.0]),
    ("neck_r", [576.0, 306.0]),
    ("shoulder_l", [330.0, 322.0]),
    ("shoulder_r", [694.0, 322.0]),
    ("armpit_l", [352.0, 418.0]),
    ("armpit_r", [672.0, 418.0]),
    ("waist_l", [402.0, 580.0]),
    ("waist_r", [622.0, 580.0]),
    ("hem_l", [396.0, 690.0]),
    ("hem_c", [512.0, 692.0]),
    ("hem_r", [628.0, 690.0]),
    ("chest_c", [512.0, 418.0]),
    ("waist_c", [512.0, 580.0]),
    ("elbow_l_up", [170.0, 421.0]),
    ("elbow_l_lo", [202.0, 480.0]),
    ("cuff_l_up", [40.0, 517.0]),
    ("cuff_l_lo", [58.0, 544.0]),
    ("elbow_r_up", [854.0, 421.0]),
    ("elbow_r_lo", [822.0, 480.0]),
    ("cuff_r_up", [984.0, 517.0]),
    ("cuff_r_lo", [966.0, 544.0]),
];

/// neck_l, neck_c, neck_r on the back: the nape's collar is at the top edge.
const BACK_NECK: [[f32; 2]; 3] = [[443.0, 297.0], [512.0, 297.0], [581.0, 297.0]];

/// Torso triangles over LANDMARKS indices: a fan round the chest and waist centres.
const TORSO: [[usize; 3]; 14] = [
    [0, 1, 12], [1, 2, 12], [0, 3, 12], [3, 5, 12], [2, 4, 12], [4, 6, 12],
    [5, 7, 12], [7, 13, 12], [6, 8, 12], [8, 13, 12],
    [7, 9, 13], [9, 10, 13], [8, 11, 13], [11, 10, 13],
];
/// Cross-sections of each sleeve, (outer, inner) LANDMARKS indices: root,
/// elbow, cuff. The root's outer point is replaced by a copy of the shoulder
/// (index 22 left, 23 right), so the wrap below does not bend the torso print.
const SLEEVES: [[(usize, usize); 3]; 2] = [[(3, 5), (14, 15), (16, 17)], [(4, 6), (18, 19), (20, 21)]];
const SHOULDER_COPY: [usize; 2] = [22, 23];
/// Points between the outer and inner edge of each cross-section, as
/// fractions of the artwork's sleeve width (outer 0, inner 1).
const ACROSS: [f32; 3] = [0.25, 0.5, 0.75];
/// The outer edge of a hanging arm (lateral side, where sleeve prints run)
/// faces up in the A pose, edge-on to both views, where the front and back
/// prints meet. The artwork's outer sleeve edge is placed this fraction of
/// the sleeve width inside the template's upper edge.
const SLEEVE_WRAP: f32 = 0.12;

/// All mapping points from the 22 landmarks: the landmarks, the shoulder
/// copies, then the inner columns of every sleeve cross-section. The artwork
/// is a flat drawing (its sleeve width is fabric width), while a template
/// view sees a round arm, compressed towards the edges. On the template the
/// columns therefore follow a cylinder seen from the side,
/// (1 - cos(pi * s)) / 2, so a print keeps its proportions on the arm
/// instead of widening near the edges.
fn expand(landmarks: &[[f32; 2]], template: bool) -> Vec<[f32; 2]> {
    let lerp = |a: [f32; 2], b: [f32; 2], t: f32| [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t];
    let mut points = landmarks.to_vec();
    points.extend(SHOULDER_COPY.iter().enumerate().map(|(side, _)| landmarks[SLEEVES[side][0].0]));
    for (side, rows) in SLEEVES.iter().enumerate() {
        for (row, &(outer, inner)) in rows.iter().enumerate() {
            let outer = if row == 0 { SHOULDER_COPY[side] } else { outer };
            if template {
                points[outer] = lerp(points[outer], points[inner], SLEEVE_WRAP);
            }
            for s in ACROSS {
                let t = if template { (1.0 - (std::f32::consts::PI * s).cos()) * 0.5 } else { s };
                points.push(lerp(points[outer], points[inner], t));
            }
        }
    }
    points
}

/// Torso triangles, then a strip of quads (two triangles each) between
/// consecutive cross-sections of each sleeve, same winding as the torso.
fn triangles() -> Vec<[usize; 3]> {
    let mut out = TORSO.to_vec();
    for (side, rows) in SLEEVES.iter().enumerate() {
        let columns = |row: usize| -> Vec<usize> {
            let (outer, inner) = rows[row];
            let first = LANDMARKS.len() + SHOULDER_COPY.len() + (side * rows.len() + row) * ACROSS.len();
            let mut line = vec![if row == 0 { SHOULDER_COPY[side] } else { outer }];
            line.extend(first..first + ACROSS.len());
            line.push(inner);
            line
        };
        for row in 0..rows.len() - 1 {
            let (near, far) = (columns(row), columns(row + 1));
            for k in 0..near.len() - 1 {
                out.push([near[k], far[k], near[k + 1]]);
                out.push([far[k], far[k + 1], near[k + 1]]);
            }
        }
    }
    out
}

/// Artwork texels at least this bright on every channel are paper.
const PAPER_MIN: u8 = 236;
/// Fabric pixels this close to paper are dropped (the drawn outline and its
/// anti-aliasing), then the fabric colour is pushed this far over the paper.
const OUTLINE_ERODE: i32 = 4;
const ART_BLEED: u32 = 48;

#[derive(Debug)]
pub struct ArtPoints {
    pub front: Vec<[f32; 2]>,
    pub back: Vec<[f32; 2]>,
}

/// Reads the landmark file; every name of LANDMARKS must appear once.
pub fn parse_points(text: &str) -> Result<ArtPoints, String> {
    let names: Vec<&str> = LANDMARKS.iter().map(|(name, _)| *name).collect();
    let (front, back) = parse_named(text, &names)?;
    Ok(ArtPoints { front: expand(&front, false), back: expand(&back, false) })
}

/// Landmarks of a relief sheet (garment_relief.py): a round sculpture seen
/// from the front and the back, like the template itself, so its sleeve
/// columns follow the same cylinder.
pub fn parse_relief_points(text: &str) -> Result<ArtPoints, String> {
    let names: Vec<&str> = LANDMARKS.iter().map(|(name, _)| *name).collect();
    let (front, back) = parse_named(text, &names)?;
    Ok(ArtPoints { front: expand(&front, true), back: expand(&back, true) })
}

/// Front and back artwork points of every name in `names`, in that order,
/// from `name front_x front_y back_x back_y` lines. The other kit directives
/// are processed alongside the landmarks.
pub fn parse_named(text: &str, names: &[&str]) -> Result<(Vec<[f32; 2]>, Vec<[f32; 2]>), String> {
    let mut front = vec![None; names.len()];
    let mut back = vec![None; names.len()];
    for (number, line) in text.lines().enumerate() {
        let line = line.split('#').next().unwrap_or("").trim();
        if line.is_empty() {
            continue;
        }
        let fields: Vec<&str> = line.split_whitespace().collect();
        if matches!(fields[0], "erase" | "decal" | "sleeves" | "checkers" | "surface" | "keep" | "sides") {
            continue;
        }
        let values: Vec<f32> = fields.iter().skip(1).filter_map(|v| v.parse().ok()).collect();
        if fields.len() != 5 || values.len() != 4 {
            return Err(format!("line {}: expected `name front_x front_y back_x back_y`", number + 1));
        }
        let index = names.iter().position(|name| *name == fields[0]).ok_or_else(|| format!("line {}: unknown landmark {}", number + 1, fields[0]))?;
        front[index] = Some([values[0], values[1]]);
        back[index] = Some([values[2], values[3]]);
    }
    let missing: Vec<&str> = names.iter().zip(&front).filter(|(_, p)| p.is_none()).map(|(name, _)| *name).collect();
    if !missing.is_empty() {
        return Err(format!("missing landmarks: {}", missing.join(", ")));
    }
    Ok((front.into_iter().flatten().collect(), back.into_iter().flatten().collect()))
}

/// The artwork fitted onto a template-sized sheet; paper stays where the
/// template is paper.
pub fn fit(art: &RgbImage, points: &ArtPoints, template: &RgbImage, keeps: &[Keep]) -> RgbImage {
    let front = template_points();
    let mut back = front.clone();
    back[..BACK_NECK.len()].copy_from_slice(&BACK_NECK);
    let drapes = [Drape::new(&front, &points.front), Drape::new(&back, &points.back)];
    let triangles = triangles();
    let sheet = fit_mesh(art, points, [&front, &back], &triangles, template, &[]);
    let torso = Torso { template: [&front, &back], triangles: &triangles, drapes: &drapes, art: [&points.front, &points.back] };
    let keeps = Keeps::new(keeps, |half, p| torso.source(half, p));
    drape_torso(sheet, &fabric_bled(art), &torso, &keeps, template)
}

/// The torso's plain fit: its drape, flattened onto the landmarks at the seams.
struct Torso<'a> {
    template: [&'a [[f32; 2]]; 2],
    triangles: &'a [[usize; 3]],
    drapes: &'a [Drape; 2],
    art: [&'a [[f32; 2]]; 2],
}

impl Torso<'_> {
    /// Artwork point of a template point of one sheet half; None on a sleeve.
    fn source(&self, half: usize, p: [f32; 2]) -> Option<[f32; 2]> {
        let (triangle, w) = locate(self.template[half], self.triangles, p);
        if !TORSO.contains(&triangle) {
            return None;
        }
        // Side panels follow the straight seam between the landmarks.
        let seam = seam_share(p);
        let drape = self.drapes[half].source(p);
        Some(std::array::from_fn(|c| {
            let flat: f32 = (0..3).map(|k| self.art[half][triangle[k]][c] * w[k]).sum();
            drape[c] + (flat - drape[c]) * seam
        }))
    }
}

/// The torso's pixels redrawn from the artwork through its drape.
fn drape_torso(mut sheet: RgbImage, art: &RgbImage, torso: &Torso, keeps: &Keeps, template: &RgbImage) -> RgbImage {
    let (aw, ah) = art.dimensions();
    for (sx, y, pixel) in sheet.enumerate_pixels_mut() {
        let (half, p) = ((sx / HALF) as usize, units(sx % HALF, y));
        if *template.get_pixel(sx, y) == Rgb([255, 255, 255]) {
            continue;
        }
        let Some(plain) = torso.source(half, p) else { continue };
        let source = keeps.source(half, p, plain);
        let color = sample(art, source[0] / aw as f32, source[1] / ah as f32);
        *pixel = Rgb(color.map(|c| c.round().clamp(0.0, 255.0) as u8));
    }
    sheet
}

/// Any garment: each triangle of `template_points` (front, back) maps affinely onto the
/// same triangle of the artwork's front / back points.
pub fn fit_mesh(art: &RgbImage, points: &ArtPoints, template_points: [&[[f32; 2]]; 2], triangles: &[[usize; 3]], template: &RgbImage, keeps: &[Keep]) -> RgbImage {
    let art = fabric_bled(art);
    let paper = Rgb([255, 255, 255]);
    let flat = |half: usize, p: [f32; 2]| -> [f32; 2] {
        let (tri, w) = locate(template_points[half], triangles, p);
        let art_points = if half == 0 { &points.front } else { &points.back };
        std::array::from_fn(|c| (0..3).map(|k| art_points[tri[k]][c] * w[k]).sum())
    };
    let keeps = Keeps::new(keeps, |half, p| Some(flat(half, p)));
    let mut sheet = RgbImage::from_pixel(HALF * 2, HALF, paper);
    for half in 0..2usize {
        for y in 0..HALF {
            for x in 0..HALF {
                let sx = half as u32 * HALF + x;
                if *template.get_pixel(sx, y) == paper {
                    continue;
                }
                let p = units(x, y);
                let source = keeps.source(half, p, flat(half, p));
                let (aw, ah) = art.dimensions();
                let color = sample(&art, source[0] / aw as f32, source[1] / ah as f32);
                sheet.put_pixel(sx, y, Rgb(color.map(|c| c.round().clamp(0.0, 255.0) as u8)));
            }
        }
    }
    sheet
}

/// A pixel of one sheet half in template units (kit::UNITS).
fn units(x: u32, y: u32) -> [f32; 2] {
    [x, y].map(|value| (value as f32 + 0.5) * UNITS / HALF as f32)
}

/// 1 on a side seam of the template's torso, 0 over the belly and chest.
fn seam_share(p: [f32; 2]) -> f32 {
    let [armpit, waist, hem] = ["armpit_l", "waist_l", "hem_l"].map(|name| LANDMARKS.iter().find(|(n, _)| *n == name).map_or([0.0; 2], |(_, at)| *at));
    let edge = if p[1] < waist[1] { [armpit, waist] } else { [waist, hem] };
    let t = ((p[1] - edge[0][1]) / (edge[1][1] - edge[0][1])).clamp(0.0, 1.0);
    let half_width = UNITS * 0.5 - (edge[0][0] + (edge[1][0] - edge[0][0]) * t);
    let across = ((p[0] - UNITS * 0.5).abs() / half_width - 0.6) / 0.3;
    let below_armpit = (p[1] - armpit[1]) / 60.0;
    across.clamp(0.0, 1.0) * below_armpit.clamp(0.0, 1.0)
}

fn template_points() -> Vec<[f32; 2]> {
    expand(&LANDMARKS.map(|(_, p)| p), true)
}

/// True when a pixel of one template half lies in (or nearest to) a sleeve
/// triangle; the root line (shoulder to armpit) splits sleeve from torso.
pub fn is_sleeve(pixel: [f32; 2]) -> bool {
    static MESH: std::sync::OnceLock<(Vec<[f32; 2]>, Vec<[usize; 3]>)> = std::sync::OnceLock::new();
    let (points, triangles) = MESH.get_or_init(|| (template_points(), triangles()));
    !TORSO.contains(&locate(points, triangles, pixel).0)
}

/// A rectangle of the artwork (x0, y0, x1, y1, artwork pixels); `back` only
/// says which view it is in, for the reader of the landmark file.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Erase {
    pub back: bool,
    pub rect: [u32; 4],
}

/// A decal line: `decal left_arm|right_arm IMAGE.png x0 y0 x1 y1 along0 along1 R G B [turn]`
/// (the image crop, where it goes on the arm, its optional tint; `turn` rotates the
/// crop a quarter turn clockwise first, so an upright logo points up the arm).
#[derive(Debug, Clone, PartialEq)]
pub struct DecalSpec {
    pub arm: String,
    pub image: String,
    pub rect: [u32; 4],
    pub along: (f32, f32),
    pub tint: Option<[f32; 3]>,
    pub turn: bool,
}

/// `erase front|back x0 y0 x1 y1` and `decal ...` lines of a landmark file.
pub fn parse_extras(text: &str) -> Result<(Vec<Erase>, Vec<DecalSpec>), String> {
    let (mut erases, mut decals) = (Vec::new(), Vec::new());
    for (number, line) in text.lines().enumerate() {
        let fields: Vec<&str> = line.split('#').next().unwrap_or("").split_whitespace().collect();
        let numbers = |from: usize| -> Vec<f32> { fields.iter().skip(from).filter_map(|v| v.parse().ok()).collect() };
        match fields.first() {
            Some(&"erase") => {
                let n = numbers(2);
                if fields.len() != 6 || n.len() != 4 || !matches!(fields[1], "front" | "back") {
                    return Err(format!("line {}: expected `erase front|back x0 y0 x1 y1`", number + 1));
                }
                erases.push(Erase { back: fields[1] == "back", rect: [n[0] as u32, n[1] as u32, n[2] as u32, n[3] as u32] });
            }
            Some(&"decal") => {
                let turn = fields.last() == Some(&"turn");
                let n = numbers(3);
                if !matches!(n.len(), 6 | 9) || fields.len() != n.len() + 3 + usize::from(turn) {
                    return Err(format!("line {}: expected `decal ARM IMAGE x0 y0 x1 y1 along0 along1 [R G B] [turn]`", number + 1));
                }
                decals.push(DecalSpec {
                    arm: fields[1].to_string(),
                    image: fields[2].to_string(),
                    rect: [n[0] as u32, n[1] as u32, n[2] as u32, n[3] as u32],
                    along: (n[4], n[5]),
                    tint: (n.len() == 9).then(|| [n[6], n[7], n[8]]),
                    turn,
                });
            }
            _ => {}
        }
    }
    Ok((erases, decals))
}

/// The artwork with the print inside each erase rectangle painted over by the
/// rectangle's dominant fabric colour (soft, by distance from that colour).
/// Only fabric well inside the drawn outline is touched.
pub fn erase(art: &RgbImage, erases: &[Erase]) -> RgbImage {
    let keep = fabric_interior(art);
    let w = art.width();
    let mut out = art.clone();
    for erase in erases {
        let [x0, y0, x1, y1] = erase.rect;
        let inside: Vec<(u32, u32)> = (y0..y1.min(art.height()))
            .flat_map(|y| (x0..x1.min(w)).map(move |x| (x, y)))
            .filter(|&(x, y)| keep[(y * w + x) as usize])
            .collect();
        let base = dominant(inside.iter().map(|&(x, y)| art.get_pixel(x, y).0));
        for (x, y) in inside {
            let p = art.get_pixel(x, y).0;
            let distance = (0..3).map(|c| (p[c] as f32 - base[c]).powi(2)).sum::<f32>().sqrt();
            let a = ((distance - 30.0) / 50.0).clamp(0.0, 1.0);
            out.put_pixel(x, y, Rgb(std::array::from_fn(|c| (p[c] as f32 * (1.0 - a) + base[c] * a).round() as u8)));
        }
    }
    out
}

/// Mean of the most common colour (16 levels a channel).
fn dominant(pixels: impl Iterator<Item = [u8; 3]>) -> [f32; 3] {
    let mut bins: std::collections::HashMap<[u8; 3], (u32, [u32; 3])> = std::collections::HashMap::new();
    for p in pixels {
        let entry = bins.entry(p.map(|c| c / 16)).or_insert((0, [0; 3]));
        entry.0 += 1;
        (0..3).for_each(|c| entry.1[c] += u32::from(p[c]));
    }
    let (count, sum) = bins.values().max_by_key(|(count, _)| *count).copied().unwrap_or((1, [255; 3]));
    sum.map(|s| s as f32 / count as f32)
}

/// The triangle holding `p`, or the nearest one, with (possibly negative)
/// barycentric weights.
fn locate(points: &[[f32; 2]], triangles: &[[usize; 3]], p: [f32; 2]) -> ([usize; 3], [f32; 3]) {
    let mut best = (f32::MAX, triangles[0], [1.0, 0.0, 0.0]);
    for tri in triangles {
        let corners = tri.map(|i| points[i]);
        let w = barycentric(corners, p);
        if w.iter().all(|&v| v >= -1e-4) {
            return (*tri, w);
        }
        let distance = (0..3).map(|k| to_segment(p, corners[k], corners[(k + 1) % 3])).fold(f32::MAX, f32::min);
        if distance < best.0 {
            best = (distance, *tri, w);
        }
    }
    (best.1, best.2)
}

fn barycentric(t: [[f32; 2]; 3], p: [f32; 2]) -> [f32; 3] {
    let cross = |a: [f32; 2], b: [f32; 2], c: [f32; 2]| (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    let area = cross(t[0], t[1], t[2]);
    [cross(p, t[1], t[2]) / area, cross(p, t[2], t[0]) / area, cross(p, t[0], t[1]) / area]
}

fn to_segment(p: [f32; 2], a: [f32; 2], b: [f32; 2]) -> f32 {
    let (dx, dy) = (b[0] - a[0], b[1] - a[1]);
    let t = (((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / (dx * dx + dy * dy)).clamp(0.0, 1.0);
    ((p[0] - a[0] - t * dx).powi(2) + (p[1] - a[1] - t * dy).powi(2)).sqrt()
}

/// The artwork with paper, outline and edge anti-aliasing replaced by the
/// nearest fabric colour, so samples just past a drawn edge stay fabric.
pub fn fabric_bled(art: &RgbImage) -> RgbImage {
    let mut keep = fabric_interior(art);
    let mut out = art.clone();
    dilate(&mut out, &mut keep, ART_BLEED);
    out
}

/// Paper: near-white pixels connected to the image border. White print inside
/// the garment's outline (the shorts' white "KINGZ") stays fabric.
fn paper(art: &RgbImage) -> Vec<bool> {
    let (w, h) = art.dimensions();
    let white: Vec<bool> = art.pixels().map(|p| p.0.iter().all(|&c| c >= PAPER_MIN)).collect();
    let mut paper = vec![false; white.len()];
    let mut stack: Vec<(u32, u32)> = (0..w).flat_map(|x| [(x, 0), (x, h - 1)]).chain((0..h).flat_map(|y| [(0, y), (w - 1, y)])).collect();
    while let Some((x, y)) = stack.pop() {
        let i = (y * w + x) as usize;
        if paper[i] || !white[i] {
            continue;
        }
        paper[i] = true;
        if x > 0 { stack.push((x - 1, y)); }
        if y > 0 { stack.push((x, y - 1)); }
        if x + 1 < w { stack.push((x + 1, y)); }
        if y + 1 < h { stack.push((x, y + 1)); }
    }
    paper
}

/// Fabric texels at least OUTLINE_ERODE pixels away from paper.
fn fabric_interior(art: &RgbImage) -> Vec<bool> {
    let (w, h) = art.dimensions();
    let fabric: Vec<bool> = paper(art).into_iter().map(|paper| !paper).collect();
    let inside = |x: i32, y: i32| x >= 0 && y >= 0 && x < w as i32 && y < h as i32 && fabric[(y as u32 * w + x as u32) as usize];
    (0..h as i32)
        .flat_map(|y| (0..w as i32).map(move |x| (x, y)))
        .map(|(x, y)| (-OUTLINE_ERODE..=OUTLINE_ERODE).all(|dy| (-OUTLINE_ERODE..=OUTLINE_ERODE).all(|dx| inside(x + dx, y + dy))))
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn points_text(offset: f32) -> String {
        LANDMARKS.iter().zip(template_points()).map(|((name, _), p)| format!("{name} {} {} {} {}\n", p[0], p[1], p[0] + offset, p[1])).collect()
    }

    #[test]
    fn white_print_inside_the_outline_is_fabric() {
        // White paper, a dark ring (outline) and white print inside it.
        let art = RgbImage::from_fn(64, 64, |x, y| {
            let d = ((x as i32 - 32).pow(2) + (y as i32 - 32).pow(2)) as f32;
            Rgb(if d < 100.0 { [255, 255, 255] } else if d < 400.0 { [20, 60, 90] } else { [255, 255, 255] })
        });
        let paper = paper(&art);
        assert!(paper[0] && paper[(5 * 64 + 60) as usize]);
        assert!(!paper[(32 * 64 + 32) as usize], "print inside the outline");
        assert_eq!(*fabric_bled(&art).get_pixel(32, 32), Rgb([255, 255, 255]));
    }

    #[test]
    fn every_landmark_is_required() {
        let text = points_text(0.0);
        assert!(parse_points(&text).is_ok());
        let without_cuff: String = text.lines().filter(|l| !l.starts_with("cuff_r_lo")).map(|l| format!("{l}\n")).collect();
        assert!(parse_points(&without_cuff).unwrap_err().contains("cuff_r_lo"));
        assert!(parse_points("neck_x 1 2 3 4").unwrap_err().contains("unknown landmark"));
    }

    #[test]
    fn identical_landmarks_copy_the_artwork() {
        // Art whose landmarks are the template points keeps the torso as it is
        // (sleeves differ on purpose: wrap and cylinder spacing).
        let side = UNITS as u32;
        let art = RgbImage::from_fn(side, side, |x, y| Rgb([(x / 4) as u8, (y / 4) as u8, 90]));
        let points = parse_points(&points_text(0.0)).unwrap();
        let template = RgbImage::from_pixel(HALF * 2, HALF, Rgb([219, 219, 219]));
        let sheet = fit(&art, &points, &template, &[]);
        for (x, y) in [(512, 462), (450, 600), (600, 650), (420, 400)] {
            let a = sheet.get_pixel(x * HALF / side, y * HALF / side).0;
            let b = art.get_pixel(x, y).0;
            assert!(a.iter().zip(b).all(|(p, q)| p.abs_diff(q) <= 1), "{x},{y}: {a:?} vs {b:?}");
        }
    }

    #[test]
    fn the_sleeve_triangles_keep_the_landmark_winding() {
        // A folded triangle would mirror the print; every triangle keeps the
        // template's orientation on a straight-down sleeve layout too.
        let triangles = triangles();
        let template = template_points();
        let art = parse_points(include_str!("../../../inputs/rashguard_kits/kingz_brasil_points.txt")).unwrap();
        let sign = |pts: &[[f32; 2]], t: [usize; 3]| {
            let (a, b, c) = (pts[t[0]], pts[t[1]], pts[t[2]]);
            ((b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])).signum()
        };
        for t in triangles {
            assert_eq!(sign(&template, t), sign(&art.front, t), "front {t:?}");
            assert_eq!(sign(&template, t), sign(&art.back, t), "back {t:?}");
        }
    }
}
