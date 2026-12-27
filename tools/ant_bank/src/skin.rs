//! How much of one drawn body is inside the other: what a player would see.

use crate::body::{Body, Place};
use glam::{DAffine3, DVec3};

const CELL_M: f64 = 0.02;

/// Skin points of one body inside the other, with how deep each is.
#[derive(Debug, Clone, Default)]
pub struct Crossing {
    /// (vertex, depth in metres)
    pub inside: Vec<(usize, f64)>,
}

impl Crossing {
    pub fn deeper_than(&self, depth: f64) -> usize {
        self.inside.iter().filter(|(_, sunk)| *sunk > depth).count()
    }

    pub fn deepest(&self) -> f64 {
        self.inside.iter().map(|(_, sunk)| *sunk).fold(0.0, f64::max)
    }
}

/// Every skin point as the pose carries it.
pub fn posed(body: &Body, places: &[Place]) -> Vec<DVec3> {
    let carry: Vec<DAffine3> = body.skin.binds.iter().map(|(bone, bind)| DAffine3::from_rotation_translation(places[*bone].turn, places[*bone].at) * *bind).collect();
    let point = |(rest, influences): (&DVec3, &Vec<(usize, f64)>)| influences.iter().map(|(bind, weight)| carry[*bind].transform_point3(*rest) * *weight).sum();
    body.skin.points.iter().zip(&body.skin.influences).map(point).collect()
}

/// The triangles of a body, sorted by the column of space they stand over along one axis. Only the
/// columns over the box that both bodies share are kept.
struct Columns {
    axis: usize,
    low: (i32, i32),
    wide: usize,
    cells: Vec<Vec<usize>>,
}

fn flat(point: DVec3, axis: usize) -> (f64, f64) {
    (point[(axis + 1) % 3], point[(axis + 2) % 3])
}

fn cell(value: f64) -> i32 {
    (value / CELL_M).floor() as i32
}

impl Columns {
    fn new(points: &[DVec3], triangles: &[[usize; 3]], axis: usize, shared: (DVec3, DVec3)) -> Columns {
        let (from, to) = (flat(shared.0, axis), flat(shared.1, axis));
        let (low, high) = ((cell(from.0), cell(from.1)), (cell(to.0), cell(to.1)));
        let wide = (high.0 - low.0 + 1).max(0) as usize;
        let mut cells = vec![Vec::new(); wide * (high.1 - low.1 + 1).max(0) as usize];
        for (index, corners) in triangles.iter().enumerate() {
            let corner = corners.map(|corner| flat(points[corner], axis));
            let span = |pick: fn(&(f64, f64)) -> f64, low: i32, high: i32| {
                let values = corner.each_ref().map(pick);
                cell(values[0].min(values[1]).min(values[2])).max(low)..=cell(values[0].max(values[1]).max(values[2])).min(high)
            };
            for u in span(|p| p.0, low.0, high.0) {
                span(|p| p.1, low.1, high.1).for_each(|v| cells[(v - low.1) as usize * wide + (u - low.0) as usize].push(index));
            }
        }
        Columns { axis, low, wide, cells }
    }

    /// Distances from the point to the surface along the axis, with their sign.
    fn hits(&self, point: DVec3, points: &[DVec3], triangles: &[[usize; 3]]) -> Vec<f64> {
        let (u, v) = flat(point, self.axis);
        let near = &self.cells[(cell(v) - self.low.1) as usize * self.wide + (cell(u) - self.low.0) as usize];
        near.iter().filter_map(|index| over(triangles[*index].map(|corner| points[corner]), (u, v), self.axis)).map(|at| at - point[self.axis]).collect()
    }
}

/// Where the line over (u, v) meets a triangle.
fn over(corners: [DVec3; 3], (u, v): (f64, f64), axis: usize) -> Option<f64> {
    let [a, b, c] = corners.map(|corner| flat(corner, axis));
    let area = (b.0 - a.0) * (c.1 - a.1) - (b.1 - a.1) * (c.0 - a.0);
    let second = ((u - a.0) * (c.1 - a.1) - (v - a.1) * (c.0 - a.0)) / area;
    let third = ((b.0 - a.0) * (v - a.1) - (b.1 - a.1) * (u - a.0)) / area;
    let inside = area.abs() > 1e-14 && second >= 0.0 && third >= 0.0 && second + third <= 1.0;
    inside.then(|| corners[0][axis] * (1.0 - second - third) + corners[1][axis] * second + corners[2][axis] * third)
}

/// The points of `mine` inside the closed skin `other`.
pub fn crossing(mine: &[DVec3], other: &[DVec3], triangles: &[[usize; 3]]) -> Crossing {
    let around = |points: &[DVec3]| points.iter().fold((DVec3::MAX, DVec3::MIN), |(low, high), point| (low.min(*point), high.max(*point)));
    let (one, two) = (around(mine), around(other));
    let (low, high) = (one.0.max(two.0), one.1.min(two.1));
    if low.cmpgt(high).any() {
        return Crossing::default();
    }
    let columns = [0, 1, 2].map(|axis| Columns::new(other, triangles, axis, (low, high)));
    let depth = |point: DVec3| -> Option<f64> {
        let hits = columns.each_ref().map(|column| column.hits(point, other, triangles));
        let odd = |list: &Vec<f64>| list.iter().filter(|at| **at > 0.0).count() % 2 == 1;
        let nearest = hits.iter().flatten().map(|at| at.abs()).fold(f64::MAX, f64::min);
        (hits.iter().filter(|list| odd(list)).count() >= 2).then_some(nearest)
    };
    let within = |point: &DVec3| point.cmpge(low).all() && point.cmple(high).all();
    Crossing { inside: mine.iter().enumerate().filter(|(_, point)| within(point)).filter_map(|(index, point)| Some((index, depth(*point)?))).collect() }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn cube() -> (Vec<DVec3>, Vec<[usize; 3]>) {
        let points = (0..8).map(|k| DVec3::new((k & 1) as f64, (k >> 1 & 1) as f64, (k >> 2 & 1) as f64) * 0.1).collect();
        let quads = [[0, 1, 3, 2], [4, 5, 7, 6], [0, 1, 5, 4], [2, 3, 7, 6], [0, 2, 6, 4], [1, 3, 7, 5]];
        (points, quads.iter().flat_map(|q| [[q[0], q[1], q[2]], [q[0], q[2], q[3]]]).collect())
    }

    #[test]
    fn tells_inside_from_outside_and_how_deep() {
        let (points, triangles) = cube();
        let found = crossing(&[DVec3::new(0.03, 0.051, 0.062), DVec3::new(0.13, 0.051, 0.062)], &points, &triangles);
        assert_eq!(found.inside.len(), 1);
        assert!((found.deepest() - 0.03).abs() < 1e-9);
        assert_eq!((found.deeper_than(0.02), found.deeper_than(0.04)), (1, 0));
    }
}
