//! Camera and rasteriser, the same maths as processor/face_core.py and raster.py.

pub type Vec3 = [f64; 3];

/// A view's pose: Rodrigues rotation (as a matrix) and translation in metres.
pub struct Pose {
    rows: [Vec3; 3],
    translation: Vec3,
}

impl Pose {
    pub fn new(pose: &[f64]) -> Self {
        let (x, y, z) = (pose[0], pose[1], pose[2]);
        let angle = (x * x + y * y + z * z).sqrt();
        let (x, y, z) = if angle < 1e-12 { (0.0, 0.0, 0.0) } else { (x / angle, y / angle, z / angle) };
        let (s, c) = angle.sin_cos();
        let t = 1.0 - c;
        Pose {
            rows: [
                [t * x * x + c, t * x * y - s * z, t * x * z + s * y],
                [t * x * y + s * z, t * y * y + c, t * y * z - s * x],
                [t * x * z - s * y, t * y * z + s * x, t * z * z + c],
            ],
            translation: [pose[3], pose[4], pose[5]],
        }
    }

    pub fn rotate(&self, p: Vec3) -> Vec3 {
        self.rows.map(|r| r[0] * p[0] + r[1] * p[1] + r[2] * p[2])
    }

    pub fn place(&self, p: Vec3) -> Vec3 {
        let turned = self.rotate(p);
        [0, 1, 2].map(|i| turned[i] + self.translation[i])
    }
}

/// Pixel and depth of a point in camera space. camera = fx, fy, cx, cy.
pub fn project(point: Vec3, camera: &[f64; 4]) -> ([f64; 2], f64) {
    let z = point[2].max(1e-6);
    ([point[0] / z * camera[0] + camera[2], point[1] / z * camera[1] + camera[3]], point[2])
}

/// Calls `hit(x, y, [u, v, w])` for every pixel centre of the triangle that falls
/// inside `[low, high)`.
pub fn pixels_in(t: [[f64; 2]; 3], low: [usize; 2], high: [usize; 2], mut hit: impl FnMut(usize, usize, Vec3)) {
    let [a, b, c] = t;
    let area = (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
    if area.abs() < 1e-12 || !area.is_finite() {
        return;
    }
    let mut first = [0usize; 2];
    let mut end = [0usize; 2];
    for axis in 0..2 {
        let min = a[axis].min(b[axis]).min(c[axis]).ceil();
        let max = a[axis].max(b[axis]).max(c[axis]).floor();
        first[axis] = min.max(low[axis] as f64) as usize;
        end[axis] = (max + 1.0).min(high[axis] as f64).max(0.0) as usize;
    }
    for y in first[1]..end[1] {
        for x in first[0]..end[0] {
            let (px, py) = (x as f64, y as f64);
            let v = ((px - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (py - a[1])) / area;
            let w = ((b[0] - a[0]) * (py - a[1]) - (px - a[0]) * (b[1] - a[1])) / area;
            let u = 1.0 - v - w;
            if u >= -1e-6 && v >= -1e-6 && w >= -1e-6 {
                hit(x, y, [u, v, w]);
            }
        }
    }
}

/// Depth of the nearest surface at each pixel, infinity where nothing is.
pub fn depth_map(screen: &[([f64; 2], f64)], triangles: &[[usize; 3]], width: usize, height: usize) -> Vec<f64> {
    let mut out = vec![f64::INFINITY; width * height];
    for triangle in triangles {
        let corners = triangle.map(|i| screen[i]);
        pixels_in(corners.map(|c| c.0), [0, 0], [width, height], |x, y, share| {
            let inverse: f64 = (0..3).map(|k| share[k] / corners[k].1).sum();
            let pixel = &mut out[y * width + x];
            *pixel = pixel.min(1.0 / inverse);
        });
    }
    out
}
