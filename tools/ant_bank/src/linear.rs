//! Solves the block tridiagonal systems of `separate`: one dense block per frame, neighbours tied by a diagonal.

/// A square matrix, row after row.
#[derive(Clone)]
pub struct Square {
    pub size: usize,
    pub cells: Vec<f64>,
}

impl Square {
    pub fn zero(size: usize) -> Square {
        Square { size, cells: vec![0.0; size * size] }
    }

    /// Adds `weight * row * rowᵀ`; `row` is sparse: (column, value).
    pub fn add_outer(&mut self, row: &[(usize, f64)], weight: f64) {
        for (i, a) in row {
            for (j, b) in row {
                self.cells[i * self.size + j] += weight * a * b;
            }
        }
    }

    pub fn add_diagonal(&mut self, at: usize, value: f64) {
        self.cells[at * self.size + at] += value;
    }

    /// Inverse of a symmetric positive definite matrix (Gauss-Jordan needs no pivoting there).
    fn inverse(mut self) -> Square {
        let size = self.size;
        for pivot in 0..size {
            let scale = 1.0 / self.cells[pivot * size + pivot];
            let mut row: Vec<f64> = self.cells[pivot * size..(pivot + 1) * size].iter().map(|cell| cell * scale).collect();
            row[pivot] = scale;
            for (index, cells) in self.cells.chunks_exact_mut(size).enumerate() {
                let factor = cells[pivot];
                if index == pivot || factor == 0.0 {
                    continue;
                }
                cells[pivot] = 0.0;
                cells.iter_mut().zip(&row).for_each(|(cell, value)| *cell -= factor * value);
            }
            self.cells[pivot * size..(pivot + 1) * size].copy_from_slice(&row);
        }
        self
    }

    fn times(&self, vector: &[f64]) -> Vec<f64> {
        self.cells.chunks_exact(self.size).map(|row| row.iter().zip(vector).map(|(a, b)| a * b).sum()).collect()
    }
}

/// Solves `blocks[f] x[f] - tie·(x[f-1] + x[f+1]) = right[f]` for every frame.
pub fn solve_chain(blocks: Vec<Square>, right: &[Vec<f64>], tie: &[f64]) -> Vec<Vec<f64>> {
    let mut inverses: Vec<Square> = Vec::with_capacity(blocks.len());
    let mut carried: Vec<Vec<f64>> = Vec::with_capacity(blocks.len());
    for (frame, mut block) in blocks.into_iter().enumerate() {
        let mut target = right[frame].clone();
        if let (Some(before), Some(known)) = (inverses.last(), carried.last()) {
            let size = block.size;
            for i in 0..size {
                for j in 0..size {
                    block.cells[i * size + j] -= tie[i] * before.cells[i * size + j] * tie[j];
                }
            }
            before.times(known).iter().enumerate().for_each(|(i, value)| target[i] += tie[i] * value);
        }
        inverses.push(block.inverse());
        carried.push(target);
    }
    let mut solved = vec![Vec::new(); right.len()];
    for frame in (0..right.len()).rev() {
        let mut target = carried[frame].clone();
        if let Some(after) = solved.get(frame + 1) {
            let after: &Vec<f64> = after;
            target.iter_mut().enumerate().for_each(|(i, value)| *value += tie[i] * after[i]);
        }
        solved[frame] = inverses[frame].times(&target);
    }
    solved
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn solves_what_it_was_given() {
        let tie = [0.5, 0.25];
        let mut block = Square::zero(2);
        block.add_outer(&[(0, 1.0), (1, 0.5)], 2.0);
        block.add_diagonal(0, 1.0);
        block.add_diagonal(1, 2.0);
        let right = vec![vec![1.0, 2.0], vec![-1.0, 0.5], vec![3.0, 0.0]];
        let x = solve_chain(vec![block.clone(); 3], &right, &tie);
        for frame in 0..3 {
            let mut left = block.times(&x[frame]);
            for near in [frame.wrapping_sub(1), frame + 1].into_iter().filter(|near| *near < 3) {
                (0..2).for_each(|i| left[i] -= tie[i] * x[near][i]);
            }
            left.iter().zip(&right[frame]).for_each(|(got, wanted)| assert!((got - wanted).abs() < 1e-9));
        }
    }
}
