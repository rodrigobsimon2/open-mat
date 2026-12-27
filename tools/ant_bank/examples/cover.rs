//! How far the skin is outside the capsules, by bone: `cover <body.json>`.
use ant_bank::body::Body;
use ant_bank::skin::posed;
use std::collections::BTreeMap;

fn main() {
    let body = Body::parse(&std::fs::read_to_string(std::env::args().nth(1).unwrap()).unwrap()).unwrap();
    let places = body.places(&body.rest());
    let mut outside: BTreeMap<&str, Vec<f64>> = BTreeMap::new();
    for (vertex, point) in posed(&body, &places).iter().enumerate() {
        let away = body.capsules.iter().map(|c| {
            let (a, b) = (places[c.bone].point(c.from), places[c.bone].point(c.to));
            let t = ((*point - a).dot(b - a) / (b - a).length_squared().max(1e-12)).clamp(0.0, 1.0);
            point.distance(a + (b - a) * t) - c.radius
        });
        outside.entry(&body.bones[body.carrier(vertex)].name).or_default().push(away.fold(f64::MAX, f64::min) * 100.0);
    }
    for (bone, mut values) in outside.into_iter().filter(|(name, values)| !name.contains(" R ") && values.len() > 12) {
        values.sort_by(f64::total_cmp);
        println!("{bone}\t{}\tmedian {:.1}\tp90 {:.1}\tworst {:.1} cm", values.len(), values[values.len() / 2], values[values.len() * 9 / 10], values[values.len() - 1]);
    }
}
