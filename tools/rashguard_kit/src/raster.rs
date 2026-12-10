//! Triangle rasterization at pixel centres, bilinear sampling and margin
//! dilation for the kit images.

use image::{Rgb, RgbImage};

/// Calls `visit(x, y, barycentric)` for every pixel whose centre lies inside
/// the triangle (pixel coordinates, either winding).
/// Example: a triangle covering half a 4x4 image visits about 8 pixels.
pub fn rasterize(tri: [[f32; 2]; 3], width: u32, height: u32, mut visit: impl FnMut(u32, u32, [f32; 3])) {
    let area = edge(tri[0], tri[1], tri[2]);
    if area.abs() < 1e-12 {
        return;
    }
    let (x0, x1) = span(tri.map(|p| p[0]), width);
    let (y0, y1) = span(tri.map(|p| p[1]), height);
    for y in y0..y1 {
        for x in x0..x1 {
            let p = [x as f32 + 0.5, y as f32 + 0.5];
            let w = [edge(tri[1], tri[2], p) / area, edge(tri[2], tri[0], p) / area, edge(tri[0], tri[1], p) / area];
            if w.iter().all(|&v| v >= -1e-6) {
                visit(x, y, w);
            }
        }
    }
}

fn edge(a: [f32; 2], b: [f32; 2], p: [f32; 2]) -> f32 {
    (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0])
}

fn span(values: [f32; 3], limit: u32) -> (u32, u32) {
    let low = values.iter().cloned().fold(f32::MAX, f32::min).floor().max(0.0) as u32;
    let high = values.iter().cloned().fold(f32::MIN, f32::max).ceil().max(0.0) as u32;
    (low.min(limit), high.min(limit))
}

/// Interpolates three per-vertex values with barycentric weights.
pub fn blend<const N: usize>(values: [[f32; N]; 3], w: [f32; 3]) -> [f32; N] {
    std::array::from_fn(|i| values[0][i] * w[0] + values[1][i] * w[1] + values[2][i] * w[2])
}

/// Bilinear sample at normalized coordinates (0..1, top-left origin), edges clamped.
pub fn sample(image: &RgbImage, u: f32, v: f32) -> [f32; 3] {
    let (w, h) = image.dimensions();
    let x = (u * w as f32 - 0.5).clamp(0.0, (w - 1) as f32);
    let y = (v * h as f32 - 0.5).clamp(0.0, (h - 1) as f32);
    let (x0, y0) = (x.floor() as u32, y.floor() as u32);
    let (x1, y1) = ((x0 + 1).min(w - 1), (y0 + 1).min(h - 1));
    let (fx, fy) = (x - x0 as f32, y - y0 as f32);
    let px = |x: u32, y: u32| image.get_pixel(x, y).0.map(f32::from);
    std::array::from_fn(|c| {
        let top = px(x0, y0)[c] * (1.0 - fx) + px(x1, y0)[c] * fx;
        let bottom = px(x0, y1)[c] * (1.0 - fx) + px(x1, y1)[c] * fx;
        top * (1.0 - fy) + bottom * fy
    })
}

pub fn to_pixel(color: [f32; 3]) -> Rgb<u8> {
    Rgb(color.map(|c| c.round().clamp(0.0, 255.0) as u8))
}

/// Grows the painted texels (`filled`) outward `margin` times so mip-mapping
/// and filtering never bleed the unpainted background into the seams.
pub fn dilate(image: &mut RgbImage, filled: &mut [bool], margin: u32) {
    let (w, h) = image.dimensions();
    let mut edge: Vec<(u32, u32)> = (0..h).flat_map(|y| (0..w).map(move |x| (x, y))).filter(|&(x, y)| !filled[(y * w + x) as usize]).collect();
    for _ in 0..margin {
        let grown: Vec<(u32, u32, Rgb<u8>)> = edge.iter().filter_map(|&(x, y)| neighbour_color(image, filled, x, y).map(|color| (x, y, color))).collect();
        for &(x, y, color) in &grown {
            image.put_pixel(x, y, color);
            filled[(y * w + x) as usize] = true;
        }
        edge = empty_around(&grown, filled, w, h);
    }
}

/// Unpainted pixels next to the ones just painted, once each.
fn empty_around(grown: &[(u32, u32, Rgb<u8>)], filled: &[bool], w: u32, h: u32) -> Vec<(u32, u32)> {
    let mut out: Vec<(u32, u32)> = grown.iter().flat_map(|&(x, y, _)| {
        let (xs, ys) = (x.saturating_sub(1)..(x + 2).min(w), y.saturating_sub(1)..(y + 2).min(h));
        ys.flat_map(move |ny| xs.clone().map(move |nx| (nx, ny)))
    }).filter(|&(x, y)| !filled[(y * w + x) as usize]).collect();
    out.sort_unstable();
    out.dedup();
    out
}

/// Mean colour of the painted 8-neighbours: an even bleed, without the
/// streaks that copying one neighbour leaves where the edge changes colour.
fn neighbour_color(image: &RgbImage, filled: &[bool], x: u32, y: u32) -> Option<Rgb<u8>> {
    let (w, h) = image.dimensions();
    let (mut sum, mut count) = ([0u32; 3], 0u32);
    for dy in -1i32..=1 {
        for dx in -1i32..=1 {
            let (nx, ny) = (x as i32 + dx, y as i32 + dy);
            if (dx, dy) != (0, 0) && nx >= 0 && ny >= 0 && (nx as u32) < w && (ny as u32) < h && filled[(ny as u32 * w + nx as u32) as usize] {
                let p = image.get_pixel(nx as u32, ny as u32).0;
                (0..3).for_each(|c| sum[c] += u32::from(p[c]));
                count += 1;
            }
        }
    }
    (count > 0).then(|| Rgb(sum.map(|s| ((s + count / 2) / count) as u8)))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn covers_half_a_square() {
        let mut count = 0;
        rasterize([[0.0, 0.0], [4.0, 0.0], [0.0, 4.0]], 4, 4, |_, _, _| count += 1);
        assert!((6..=10).contains(&count), "visited {count}");
    }

    #[test]
    fn barycentric_weights_sum_to_one() {
        rasterize([[0.0, 0.0], [0.0, 8.0], [8.0, 0.0]], 8, 8, |_, _, w| {
            assert!((w.iter().sum::<f32>() - 1.0).abs() < 1e-4);
        });
    }

    #[test]
    fn samples_between_pixels() {
        let mut image = RgbImage::new(2, 1);
        image.put_pixel(1, 0, Rgb([200, 100, 0]));
        let mid = sample(&image, 0.5, 0.5);
        assert!((mid[0] - 100.0).abs() < 1.0 && (mid[1] - 50.0).abs() < 1.0);
    }

    #[test]
    fn dilation_fills_the_margin() {
        let mut image = RgbImage::new(5, 1);
        image.put_pixel(0, 0, Rgb([9, 9, 9]));
        let mut filled = vec![true, false, false, false, false];
        dilate(&mut image, &mut filled, 2);
        assert_eq!(filled, vec![true, true, true, false, false]);
        assert_eq!(image.get_pixel(2, 0).0, [9, 9, 9]);
    }
}
