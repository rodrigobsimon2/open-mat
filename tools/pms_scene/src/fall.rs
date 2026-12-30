//! How many frames the original counts in a second, by the one clock a body cannot cheat: a jump.
//! In the air the hips follow h = -g t²/2, so the curve of their height in frames gives the rate.
use crate::scene::{Node, Scene};

const GRAVITY: f64 = 9.81;
/// Frames on each side of the top that surely are in the air, and how far over the hips of someone
/// standing (0 in the scenes) it is.
const AROUND: usize = 3;
const LEAP_M: f64 = 0.05;

/// The curvature (m/frame²) of a parabola through the heights around `top`, by least squares.
fn curvature(heights: &[f64], top: usize) -> f64 {
    let n = (2 * AROUND + 1) as f64;
    let offsets = || (0..=2 * AROUND).map(|index| (index as f64 - AROUND as f64, heights[top - AROUND + index]));
    let (s2, s4) = offsets().fold((0.0, 0.0), |sum, (x, _)| (sum.0 + x * x, sum.1 + x.powi(4)));
    let (sy, sxy) = offsets().fold((0.0, 0.0), |sum, (x, y)| (sum.0 + y, sum.1 + x * x * y));
    2.0 * (n * sxy - s2 * sy) / (n * s4 - s2 * s2)
}

/// Every leap: the frame of its top, how high and the frames a second it tells.
/// Example: leaps(&scene, cast) -> [(42, 0.31, 29.6)]
pub fn leaps(scene: &Scene, node: &Node) -> Vec<(usize, f64, f64)> {
    let heights: Vec<f64> = (0..=scene.frames()).filter_map(|frame| scene.hips(node, f64::from(frame))).map(|at| at[1]).collect();
    tops(&heights)
}

fn tops(heights: &[f64]) -> Vec<(usize, f64, f64)> {
    (2 * AROUND..heights.len().saturating_sub(2 * AROUND))
        .filter(|top| heights[*top] > LEAP_M)
        .filter(|top| heights[top - 2 * AROUND..=top + 2 * AROUND].iter().all(|height| *height <= heights[*top]))
        .map(|top| (top, heights[top], (GRAVITY / -curvature(heights, top)).sqrt()))
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_leap_sampled_thirty_times_a_second_tells_thirty() {
        let height = |frame: i32| (0.4 - GRAVITY / 2.0 * (f64::from(frame - 40) / 30.0).powi(2)).max(0.0);
        let heights: Vec<f64> = (0..80).map(|frame| height(frame)).collect();
        let found = tops(&heights);
        assert_eq!(found.len(), 1);
        assert!((found[0].2 - 30.0).abs() < 0.1, "{found:?}");
    }
}
