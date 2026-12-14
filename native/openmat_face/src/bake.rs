//! Samples every view at every face texel and blends with the base skin, tile by
//! tile (plan v4, section 6). processor/texture.py is the reference.

use crate::geometry::{depth_map, pixels_in, project, Pose, Vec3};
use rayon::prelude::*;

pub struct View<'a> {
    pub rgb: &'a [u8],
    pub mask: &'a [u8],
    pub width: usize,
    pub height: usize,
    pub camera: [f64; 4],
    pub pose: Pose,
    pub quality: f64,
}

pub struct Scene<'a> {
    pub positions: Vec<Vec3>,
    pub normals: Vec<Vec3>,
    pub triangles: Vec<[usize; 3]>,
    pub corner_uv: Vec<[[f64; 2]; 3]>,
    pub face_mask: &'a [f32],
    pub base_rgb: &'a [u8],
    pub size: usize,
}

struct Prepared<'a> {
    view: &'a View<'a>,
    depth: Vec<f64>,
}

fn linear(value: f64) -> f64 {
    if value <= 0.04045 { value / 12.92 } else { ((value + 0.055) / 1.055).powf(2.4) }
}

fn srgb(value: f64) -> u8 {
    let v = value.clamp(0.0, 1.0);
    let out = if v <= 0.0031308 { v * 12.92 } else { 1.055 * v.powf(1.0 / 2.4) - 0.055 };
    (out * 255.0).round_ties_even() as u8
}

/// Colour (linear) and weight of one view at a surface point, if it sees it.
fn sample(p: &Prepared, point: Vec3, normal: Vec3, table: &[f64; 256]) -> Option<(Vec3, f64)> {
    let view = p.view;
    let placed = view.pose.place(point);
    let ([x, y], z) = project(placed, &view.camera);
    let (w, h) = (view.width as f64, view.height as f64);
    if !(z > 0.0 && x >= 0.0 && x < w - 1.0 && y >= 0.0 && y < h - 1.0) {
        return None;
    }
    let length = placed.iter().map(|v| v * v).sum::<f64>().sqrt().max(1e-9);
    let turned = view.pose.rotate(normal);
    let cos: f64 = (0..3).map(|i| -placed[i] / length * turned[i]).sum();
    let nearest = y.round_ties_even() as usize * view.width + x.round_ties_even() as usize;
    if cos <= 0.2 || view.mask[nearest] == 0 || (p.depth[nearest] - z).abs() >= 0.002 {
        return None;
    }
    let (ix, iy) = (x as usize, y as usize);
    let (dx, dy) = (x - ix as f64, y - iy as f64);
    let texel = |tx: usize, ty: usize, c: usize| table[view.rgb[(ty * view.width + tx) * 3 + c] as usize];
    let colour = [0, 1, 2].map(|c| {
        let top = texel(ix, iy, c) * (1.0 - dx) + texel(ix + 1, iy, c) * dx;
        let bottom = texel(ix, iy + 1, c) * (1.0 - dx) + texel(ix + 1, iy + 1, c) * dx;
        top * (1.0 - dy) + bottom * dy
    });
    Some((colour, cos.clamp(0.0, 1.0).powi(4) * view.quality))
}

struct Tile {
    left: usize,
    top: usize,
    width: usize,
    height: usize,
    rgb: Vec<u8>,
    coverage: Vec<bool>,
}

fn bake_tile(scene: &Scene, views: &[Prepared], table: &[f64; 256], ids: &[usize], mut tile: Tile) -> Tile {
    // Which surface point each texel of the tile shows; later triangles win.
    let mut surface: Vec<Option<(Vec3, Vec3)>> = vec![None; tile.width * tile.height];
    let low = [tile.left, tile.top];
    let high = [tile.left + tile.width, tile.top + tile.height];
    let size = scene.size as f64;
    for &id in ids {
        let corners = scene.triangles[id];
        let flat = scene.corner_uv[id].map(|uv| [uv[0] * size - 0.5, uv[1] * size - 0.5]);
        pixels_in(flat, low, high, |x, y, share| {
            let mix = |of: &[Vec3]| [0, 1, 2].map(|i| (0..3).map(|k| share[k] * of[corners[k]][i]).sum::<f64>());
            let normal = mix(&scene.normals);
            let length = normal.iter().map(|v| v * v).sum::<f64>().sqrt().max(1e-12);
            surface[(y - low[1]) * tile.width + x - low[0]] = Some((mix(&scene.positions), normal.map(|v| v / length)));
        });
    }
    for (local, found) in surface.iter().enumerate() {
        let texel = (tile.top + local / tile.width) * scene.size + tile.left + local % tile.width;
        let weight = scene.face_mask[texel] as f64;
        let Some((point, normal)) = found.filter(|_| weight > 0.0) else { continue };
        let (mut total, mut sum) = ([0.0; 3], 0.0);
        for view in views {
            if let Some((colour, w)) = sample(view, point, normal, table) {
                (0..3).for_each(|c| total[c] += colour[c] * w);
                sum += w;
            }
        }
        let alpha = (sum / 0.25).clamp(0.0, 1.0);
        for c in 0..3 {
            let skin = table[scene.base_rgb[texel * 3 + c] as usize];
            let colour = (alpha * total[c] / sum.max(1e-9) + (1.0 - alpha) * skin).clamp(0.0, 1.0);
            tile.rgb[local * 3 + c] = srgb(colour * weight + skin * (1.0 - weight));
        }
        tile.coverage[local] = sum > 0.0;
    }
    tile
}

/// Returns the albedo (sRGB, size x size x 3) and which texels a photo painted.
pub fn bake(scene: &Scene, views: &[View], tile_size: usize) -> (Vec<u8>, Vec<bool>) {
    let table: [f64; 256] = std::array::from_fn(|i| linear(i as f64 / 255.0));
    let prepared: Vec<Prepared> = views
        .par_iter()
        .map(|view| {
            let screen: Vec<_> = scene.positions.iter().map(|&p| project(view.pose.place(p), &view.camera)).collect();
            Prepared { view, depth: depth_map(&screen, &scene.triangles, view.width, view.height) }
        })
        .collect();
    let across = scene.size.div_ceil(tile_size);
    let mut bins = vec![Vec::new(); across * across];
    for (id, uv) in scene.corner_uv.iter().enumerate() {
        let span = |axis: usize| {
            let values = uv.map(|c| (c[axis] * scene.size as f64 - 0.5).max(0.0));
            let low = values.iter().fold(f64::MAX, |a, &b| a.min(b)) as usize / tile_size;
            let high = values.iter().fold(0.0, |a: f64, &b| a.max(b)) as usize / tile_size;
            low.min(across - 1)..=high.min(across - 1)
        };
        for row in span(1) {
            span(0).for_each(|column| bins[row * across + column].push(id));
        }
    }
    let tiles: Vec<Tile> = bins
        .par_iter()
        .enumerate()
        .filter(|(_, ids)| !ids.is_empty())
        .map(|(index, ids)| {
            let (left, top) = (index % across * tile_size, index / across * tile_size);
            let (width, height) = (tile_size.min(scene.size - left), tile_size.min(scene.size - top));
            let rgb = (top..top + height)
                .flat_map(|y| scene.base_rgb[(y * scene.size + left) * 3..(y * scene.size + left + width) * 3].iter().copied())
                .collect();
            let tile = Tile { left, top, width, height, rgb, coverage: vec![false; width * height] };
            bake_tile(scene, &prepared, &table, ids, tile)
        })
        .collect();
    let mut albedo = scene.base_rgb.to_vec();
    let mut coverage = vec![false; scene.size * scene.size];
    for tile in tiles {
        for row in 0..tile.height {
            let at = (tile.top + row) * scene.size + tile.left;
            albedo[at * 3..(at + tile.width) * 3].copy_from_slice(&tile.rgb[row * tile.width * 3..(row + 1) * tile.width * 3]);
            coverage[at..at + tile.width].copy_from_slice(&tile.coverage[row * tile.width..(row + 1) * tile.width]);
        }
    }
    (albedo, coverage)
}
