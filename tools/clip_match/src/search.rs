//! Exhaustive nearest clip frame for many poses at once.
//!
//! Score: sum over bones of |q_clip . q_pose| (1 per bone when equal), kept as
//! the top candidates per pose; the winner is the candidate with the smallest
//! mean per-bone angle 2 acos|dot|, as in forensics/match_all.py.

use rayon::prelude::*;

/// Poses scored together; their quaternions stay in L1 while the library streams by.
const TILE: usize = 128;
/// Candidates kept by score before the exact angle decides.
const KEEP: usize = 16;

/// Best library row of one pose and its mean per-bone angle in degrees.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Match {
    pub row: u32,
    pub degrees: f32,
}

/// `library` and every query hold `width` floats per pose (bones x xyzw).
pub fn nearest(library: &[f32], width: usize, queries: &[Vec<f32>]) -> Vec<Match> {
    queries.par_chunks(TILE).flat_map_iter(|tile| tile_matches(library, width, tile)).collect()
}

fn tile_matches(library: &[f32], width: usize, tile: &[Vec<f32>]) -> Vec<Match> {
    let mut soa = vec![0f32; width * TILE];
    for (q, pose) in tile.iter().enumerate() {
        for (k, v) in pose.iter().enumerate() {
            soa[k * TILE + q] = *v;
        }
    }
    let mut kept = vec![[(f32::MIN, 0u32); KEEP]; TILE];
    let mut floor = [f32::MIN; TILE];
    let mut score = [0f32; TILE];
    for (row, clip) in library.chunks_exact(width).enumerate() {
        score.fill(0.0);
        for (bone, q) in clip.chunks_exact(4).enumerate() {
            let s = &soa[bone * 4 * TILE..bone * 4 * TILE + 4 * TILE];
            let (x, rest) = s.split_at(TILE);
            let (y, rest) = rest.split_at(TILE);
            let (z, w) = rest.split_at(TILE);
            for i in 0..TILE {
                score[i] += (q[0] * x[i] + q[1] * y[i] + q[2] * z[i] + q[3] * w[i]).abs();
            }
        }
        for i in 0..tile.len() {
            if score[i] > floor[i] {
                floor[i] = keep(&mut kept[i], score[i], row as u32);
            }
        }
    }
    (0..tile.len()).map(|i| exact_best(library, width, &tile[i], &kept[i])).collect()
}

/// Replace the weakest kept candidate; returns the new weakest score.
fn keep(kept: &mut [(f32, u32); KEEP], score: f32, row: u32) -> f32 {
    let weakest = (0..KEEP).min_by(|&a, &b| kept[a].0.total_cmp(&kept[b].0)).unwrap();
    kept[weakest] = (score, row);
    kept.iter().map(|c| c.0).fold(f32::MAX, f32::min)
}

/// Mean per-bone angle in degrees between two poses.
pub fn mean_angle(a: &[f32], b: &[f32]) -> f32 {
    let bones = a.len() / 4;
    let total: f32 = a
        .chunks_exact(4)
        .zip(b.chunks_exact(4))
        .map(|(p, q)| 2.0 * (p[0] * q[0] + p[1] * q[1] + p[2] * q[2] + p[3] * q[3]).abs().min(1.0).acos())
        .sum();
    (total / bones as f32).to_degrees()
}

fn exact_best(library: &[f32], width: usize, pose: &[f32], kept: &[(f32, u32); KEEP]) -> Match {
    kept.iter()
        .filter(|c| c.0 > f32::MIN)
        .map(|&(_, row)| Match { row, degrees: mean_angle(&library[row as usize * width..][..width], pose) })
        .min_by(|a, b| a.degrees.total_cmp(&b.degrees))
        .unwrap_or(Match { row: 0, degrees: f32::NAN })
}

#[cfg(test)]
mod tests {
    use super::*;

    fn pose(angle: f32) -> Vec<f32> {
        let (s, c) = (angle / 2.0).sin_cos();
        vec![0.0, 0.0, s, c, s, 0.0, 0.0, c]
    }

    #[test]
    fn finds_the_exact_row_among_many() {
        let library: Vec<f32> = (0..1000).flat_map(|k| pose(k as f32 * 0.003)).collect();
        let queries: Vec<Vec<f32>> = [17, 500, 999].iter().map(|&k| pose(k as f32 * 0.003)).collect();
        let found = nearest(&library, 8, &queries);
        assert_eq!(found.iter().map(|m| m.row).collect::<Vec<_>>(), [17, 500, 999]);
        assert!(found.iter().all(|m| m.degrees < 0.05), "{found:?}");
    }

    #[test]
    fn sign_of_quaternion_does_not_matter() {
        let a = pose(0.4);
        let b: Vec<f32> = a.iter().map(|v| -v).collect();
        assert!(mean_angle(&a, &b) < 0.05);
        assert!((mean_angle(&pose(0.0), &pose(0.2)) - 0.2f32.to_degrees()).abs() < 0.01);
    }

    #[test]
    fn more_queries_than_one_tile() {
        let library: Vec<f32> = (0..300).flat_map(|k| pose(k as f32 * 0.01)).collect();
        let queries: Vec<Vec<f32>> = (0..300).map(|k| pose(k as f32 * 0.01)).collect();
        let found = nearest(&library, 8, &queries);
        assert!(found.iter().enumerate().all(|(k, m)| m.row as usize == k), "row mismatch");
    }
}
