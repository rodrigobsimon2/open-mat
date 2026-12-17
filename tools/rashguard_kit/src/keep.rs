//! Prints that keep their drawn proportions (operator 16/12/2026: "as logos
//! estão esticadas"). The flat artwork is longer than the part of the garment
//! the model shows (the hem goes under the shorts), so the fit squeezes it
//! down and a round logo comes out about 1.6 times wider than tall. A line
//!
//!   keep front|back x0 y0 x1 y1 [grow]      (artwork pixels)
//!
//! in a kit's points file marks a print: inside that rectangle the fit is one
//! uniform scale about the print's centre (the mean of the fit's two scales
//! there, times `grow`), and it eases back to the plain fit over the fabric
//! around it. Leave plain fabric round the print: that is what stretches.

use crate::kit::UNITS;

/// Share of the print's own half size over which the fit eases back.
const EASE: f32 = 0.6;
const COARSE_STEP: f32 = 4.0;
const FINE_STEP: f32 = 0.5;
/// Template units either side of the centre the local scale is measured over.
const SCALE_REACH: f32 = 6.0;

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Keep {
    pub back: bool,
    pub rect: [f32; 4],
    pub grow: f32,
}

/// `keep` lines of a landmark file.
pub fn parse(text: &str) -> Result<Vec<Keep>, String> {
    let mut keeps = Vec::new();
    for (number, line) in text.lines().enumerate() {
        let fields: Vec<&str> = line.split('#').next().unwrap_or("").split_whitespace().collect();
        if fields.first() != Some(&"keep") {
            continue;
        }
        let n: Vec<f32> = fields.iter().skip(2).filter_map(|v| v.parse().ok()).collect();
        let sized = n.len() >= 4 && n[2] > n[0] && n[3] > n[1];
        if !matches!(fields.len(), 6 | 7) || n.len() != fields.len() - 2 || !sized || !matches!(fields[1], "front" | "back") {
            return Err(format!("line {}: expected `keep front|back x0 y0 x1 y1 [grow]`, got `{}`", number + 1, line.trim()));
        }
        keeps.push(Keep { back: fields[1] == "back", rect: [n[0], n[1], n[2], n[3]], grow: n.get(4).copied().unwrap_or(1.0) });
    }
    Ok(keeps)
}

struct Placed {
    half: usize,
    /// Centre of the print on the artwork, and where the plain fit puts it.
    centre: [f32; 2],
    at: [f32; 2],
    /// Artwork pixels per template unit inside the print.
    scale: f32,
    /// Half size of the print on the template.
    reach: [f32; 2],
}

/// The kept prints placed on the template by the plain fit `base`
/// (sheet half, template point) -> artwork point, None outside the garment.
pub struct Keeps(Vec<Placed>);

impl Keeps {
    pub fn new(keeps: &[Keep], base: impl Fn(usize, [f32; 2]) -> Option<[f32; 2]>) -> Keeps {
        Keeps(keeps.iter().filter_map(|keep| place(keep, &base)).collect())
    }

    /// The artwork point of template point `p`, given the plain fit's `base`.
    pub fn source(&self, half: usize, p: [f32; 2], base: [f32; 2]) -> [f32; 2] {
        let mut out = base;
        for print in self.0.iter().filter(|print| print.half == half) {
            let away = (0..2).map(|c| (p[c] - print.at[c]).abs() / print.reach[c]).fold(0.0, f32::max);
            let t = (1.0 - (away - 1.0) / EASE).clamp(0.0, 1.0);
            let share = t * t * (3.0 - 2.0 * t);
            for c in 0..2 {
                let kept = print.centre[c] + (p[c] - print.at[c]) * print.scale;
                out[c] += (kept - out[c]) * share;
            }
        }
        out
    }
}

fn place(keep: &Keep, base: &impl Fn(usize, [f32; 2]) -> Option<[f32; 2]>) -> Option<Placed> {
    let half = usize::from(keep.back);
    let [x0, y0, x1, y1] = keep.rect;
    let centre = [(x0 + x1) * 0.5, (y0 + y1) * 0.5];
    let miss = |p: [f32; 2]| base(half, p).map(|s| (s[0] - centre[0]).powi(2) + (s[1] - centre[1]).powi(2));
    let coarse = nearest([UNITS * 0.5; 2], UNITS * 0.5, COARSE_STEP, &miss)?;
    let at = nearest(coarse, COARSE_STEP, FINE_STEP, &miss)?;
    let span = |c: usize| -> Option<f32> {
        let mut step = [0.0; 2];
        step[c] = SCALE_REACH;
        let (a, b) = (base(half, [at[0] - step[0], at[1] - step[1]])?, base(half, [at[0] + step[0], at[1] + step[1]])?);
        Some(((b[0] - a[0]).powi(2) + (b[1] - a[1]).powi(2)).sqrt() / (2.0 * SCALE_REACH))
    };
    let scale = (span(0)? * span(1)?).sqrt() / keep.grow;
    Some(Placed { half, centre, at, scale, reach: [(x1 - x0) * 0.5 / scale, (y1 - y0) * 0.5 / scale] })
}

/// The grid point round `middle` with the smallest `miss`.
fn nearest(middle: [f32; 2], reach: f32, step: f32, miss: &impl Fn([f32; 2]) -> Option<f32>) -> Option<[f32; 2]> {
    let count = (reach / step).ceil() as i32;
    let mut best: Option<(f32, [f32; 2])> = None;
    for j in -count..=count {
        for i in -count..=count {
            let p = [middle[0] + i as f32 * step, middle[1] + j as f32 * step];
            if let Some(m) = miss(p) {
                if best.map_or(true, |(least, _)| m < least) {
                    best = Some((m, p));
                }
            }
        }
    }
    best.map(|(_, p)| p)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_kept_print_is_uniform_and_the_far_fabric_is_untouched() {
        // Plain fit: twice as wide as tall (x 1 px per unit, y 2 px per unit).
        let base = |_: usize, p: [f32; 2]| Some([p[0], p[1] * 2.0]);
        let keeps = Keeps::new(&parse("keep front 480 780 520 820").unwrap(), base);
        let source = |p: [f32; 2]| keeps.source(0, p, base(0, p).unwrap());
        let (centre, right, down) = (source([500.0, 400.0]), source([505.0, 400.0]), source([500.0, 405.0]));
        assert!((centre[0] - 500.0).abs() < 1.0 && (centre[1] - 800.0).abs() < 1.0, "{centre:?}");
        let (across, along) = (right[0] - centre[0], down[1] - centre[1]);
        assert!((across - along).abs() < 0.05 && (across - 5.0 * 2f32.sqrt()).abs() < 0.1, "{across} {along}");
        assert_eq!(source([100.0, 100.0]), [100.0, 200.0]);
        assert_eq!(keeps.source(1, [500.0, 400.0], [500.0, 800.0]), [500.0, 800.0], "the back is another view");
    }

    #[test]
    fn a_bad_keep_line_says_what_it_expected() {
        assert!(parse("keep side 1 2 3 4").unwrap_err().contains("keep front|back"));
        assert!(parse("keep front 10 10 5 20").unwrap_err().contains("line 1"));
        assert_eq!(parse("keep back 1 2 3 4 1.2").unwrap()[0].grow, 1.2);
    }
}
