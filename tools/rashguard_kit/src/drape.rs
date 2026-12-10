//! Smooth torso of a rash guard (operator 10/12/2026: uniforms). The torso
//! used to be a fan of five flat triangles, so a chest logo broke at their
//! edges, and the artwork's deep armholes squashed it to a third of its
//! height on the model's raised arms. Here one thin plate spline carries the
//! whole torso: it passes through the garment's outline and collar
//! landmarks, and a grid of points down the middle keeps prints close to
//! their drawn proportions, the spare length of the drawing going to the
//! belly.

/// Outline landmarks the spline passes through (indices of fit::LANDMARKS).
const OUTLINE: [usize; 12] = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11];
const NECK_C: usize = 1;
const ARMPITS: (usize, usize) = (5, 6);
const WAIST: (usize, usize) = (7, 8);
const HEM_C: usize = 10;
/// The side seams, held straight at their middles too.
const SIDES: [(usize, usize); 4] = [(5, 7), (6, 8), (7, 9), (8, 11)];
/// Grid of print points: rows down the centre line, columns from it as a
/// share of the template's waist width.
const ROWS: [f32; 5] = [0.1, 0.28, 0.48, 0.68, 0.86];
const COLUMNS: [f32; 3] = [-0.36, 0.0, 0.36];
/// How far the collar's vertical scale leans to the horizontal one (1 keeps
/// a chest logo's proportions, 0 spreads the squash evenly to the hem).
const KEEP_PROPORTIONS: f32 = 0.7;

/// Template point -> artwork point.
pub struct Drape {
    centres: Vec<[f32; 2]>,
    weights: Vec<[f64; 2]>,
}

impl Drape {
    pub fn new(template: &[[f32; 2]], art: &[[f32; 2]]) -> Drape {
        let mut from: Vec<[f32; 2]> = OUTLINE.iter().map(|&i| template[i]).collect();
        let mut to: Vec<[f32; 2]> = OUTLINE.iter().map(|&i| art[i]).collect();
        let middle = |points: &[[f32; 2]], (a, b): (usize, usize)| [(points[a][0] + points[b][0]) * 0.5, (points[a][1] + points[b][1]) * 0.5];
        for side in SIDES {
            from.push(middle(template, side));
            to.push(middle(art, side));
        }
        for (a, b) in print_grid(template, art) {
            from.push(a);
            to.push(b);
        }
        let weights = solve_spline(&from, &to);
        Drape { centres: from, weights }
    }

    pub fn source(&self, p: [f32; 2]) -> [f32; 2] {
        let count = self.centres.len();
        std::array::from_fn(|axis| {
            let bends: f64 = self.centres.iter().zip(&self.weights).map(|(c, w)| w[axis] * bend(*c, p)).sum();
            let flat = self.weights[count][axis] + self.weights[count + 1][axis] * f64::from(p[0]) + self.weights[count + 2][axis] * f64::from(p[1]);
            (bends + flat) as f32
        })
    }
}

/// Pairs of points down the torso's middle, template and artwork.
fn print_grid(template: &[[f32; 2]], art: &[[f32; 2]]) -> Vec<([f32; 2], [f32; 2])> {
    let width = |points: &[[f32; 2]], (l, r): (usize, usize)| points[r][0] - points[l][0];
    let across = (width(art, ARMPITS) / width(template, ARMPITS) + width(art, WAIST) / width(template, WAIST)) * 0.5;
    let drop = template[HEM_C][1] - template[NECK_C][1];
    let even = (art[HEM_C][1] - art[NECK_C][1]) / drop;
    let start = even + (across - even) * KEEP_PROPORTIONS;
    let waist = width(template, WAIST);
    let mut grid = Vec::new();
    for row in ROWS {
        // Scale `start` at the collar, growing evenly so the hem still meets.
        let y = art[NECK_C][1] + drop * row * (start + (even - start) * row);
        let centre = |points: &[[f32; 2]]| points[NECK_C][0] + (points[HEM_C][0] - points[NECK_C][0]) * row;
        for column in COLUMNS {
            let dx = waist * column;
            grid.push(([centre(template) + dx, template[NECK_C][1] + drop * row], [centre(art) + dx * across, y]));
        }
    }
    grid
}

/// Thin plate kernel r^2 log r.
fn bend(a: [f32; 2], b: [f32; 2]) -> f64 {
    let squared = f64::from(a[0] - b[0]).powi(2) + f64::from(a[1] - b[1]).powi(2);
    if squared < 1e-9 { 0.0 } else { 0.5 * squared * squared.ln() }
}

/// Bend weights of every centre, then the affine part (1, x, y).
fn solve_spline(from: &[[f32; 2]], to: &[[f32; 2]]) -> Vec<[f64; 2]> {
    let count = from.len();
    let mut rows = vec![vec![0.0; count + 5]; count + 3];
    for i in 0..count {
        for j in 0..count {
            rows[i][j] = bend(from[i], from[j]);
        }
        let flat = [1.0, f64::from(from[i][0]), f64::from(from[i][1])];
        for (k, value) in flat.into_iter().enumerate() {
            rows[i][count + k] = value;
            rows[count + k][i] = value;
        }
        rows[i][count + 3] = f64::from(to[i][0]);
        rows[i][count + 4] = f64::from(to[i][1]);
    }
    eliminate(&mut rows);
    rows.iter().map(|row| [row[count + 3], row[count + 4]]).collect()
}

/// Gauss-Jordan with row pivoting; the last two columns end as the solution.
fn eliminate(rows: &mut [Vec<f64>]) {
    let count = rows.len();
    for column in 0..count {
        let pivot = (column..count).max_by(|&a, &b| rows[a][column].abs().total_cmp(&rows[b][column].abs())).unwrap_or(column);
        rows.swap(column, pivot);
        let scale = rows[column][column];
        rows[column].iter_mut().for_each(|value| *value /= scale);
        let lead = rows[column].clone();
        for (_, row) in rows.iter_mut().enumerate().filter(|(index, _)| *index != column) {
            let factor = row[column];
            row.iter_mut().zip(&lead).for_each(|(value, top)| *value -= factor * top);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::fit;

    #[test]
    fn the_spline_meets_the_outline_and_never_folds() {
        let template: Vec<[f32; 2]> = fit::LANDMARKS.iter().map(|(_, p)| *p).collect();
        let art = fit::parse_points(include_str!("../../../inputs/rashguard_kits/ufc_bjj_blue_points.txt")).unwrap();
        let drape = Drape::new(&template, &art.front);
        for index in OUTLINE {
            let found = drape.source(template[index]);
            assert!((found[0] - art.front[index][0]).hypot(found[1] - art.front[index][1]) < 0.5, "{index}: {found:?}");
        }
        for y in (350..680).step_by(10) {
            let (a, b) = (drape.source([512.0, y as f32]), drape.source([512.0, y as f32 + 10.0]));
            assert!(b[1] > a[1], "the print runs down the chest at {y}");
            assert!(drape.source([560.0, y as f32])[0] > a[0], "and left to right");
        }
    }

    #[test]
    fn a_chest_logo_keeps_its_proportions() {
        let template: Vec<[f32; 2]> = fit::LANDMARKS.iter().map(|(_, p)| *p).collect();
        let art = fit::parse_points(include_str!("../../../inputs/rashguard_kits/ufc_bjj_blue_points.txt")).unwrap();
        let drape = Drape::new(&template, &art.front);
        let at = drape.source([512.0, 420.0]);
        let across = drape.source([542.0, 420.0])[0] - at[0];
        let down = drape.source([512.0, 450.0])[1] - at[1];
        assert!((0.7..1.5).contains(&(down / across)), "{down} / {across}");
    }
}
