//! Open Mat rash guard kits (operator 01/12/2026).
//!
//!   rashguard_kit template OUT.png            blank 4096x2048 sheet (front | back)
//!   rashguard_kit fit ART.png POINTS.txt OUT.png
//!                                             flat artwork (front | back, arms
//!                                             down) -> kit sheet (src/fit.rs)
//!   rashguard_kit bake SHEET.png OUT.png      kit sheet -> 2048x2048 UV texture
//!   rashguard_kit kit ART.png POINTS.txt OUT.png
//!                                             flat artwork -> UV texture: torso
//!                                             through the sheet, sleeves round
//!                                             the arm, decals (src/sleeve.rs)
//!   rashguard_kit relief SHEET.png POINTS.txt OUT
//!                                             relief drawing (garment_relief.py)
//!                                             -> OUT_normal.png, OUT_cavity.png
//!   rashguard_kit preview TEXTURE.png OUT.png front | back render of a texture
//!   rashguard_kit rim                         open edges (collar, cuffs, hem) in
//!                                             template units, to re-measure LANDMARKS
//!
//! Option `--model PATH.glb` (default: inputs/kit_garments.glb, the base
//! human's garments, tools/blender/build_human_base.py),
//! `--garment rashguard|shorts` (default rashguard; src/shorts.rs) and
//! `--mesh N` (default: the garment in that file, 0 rash guard, 1 shorts).
//! Run: cargo run --release --manifest-path tools/rashguard_kit/Cargo.toml -- bake ...

mod checkers;
mod drape;
mod fit;
mod keep;
mod kit;
mod mesh;
mod raster;
mod relief;
mod shorts;
mod sides;
mod sleeve;
mod streetx;

use std::path::{Path, PathBuf};
use std::process::ExitCode;

const USAGE: &str = "usage: rashguard_kit [--model PATH.glb] [--garment rashguard|shorts] [--mesh N] template OUT.png | fit ART.png POINTS.txt OUT.png | kit ART.png POINTS.txt OUT.png | bake SHEET.png OUT.png | preview TEXTURE.png OUT.png";
const DEFAULT_MESH: usize = 0;

#[derive(Clone, Copy, PartialEq)]
enum Garment {
    Rashguard,
    Shorts,
}

struct Options {
    model: PathBuf,
    garment: Garment,
    mesh: Option<usize>,
    command: Vec<String>,
}

fn main() -> ExitCode {
    match parse(std::env::args().skip(1).collect()).and_then(|options| run(&options)) {
        Ok(message) => {
            println!("{message}");
            ExitCode::SUCCESS
        }
        Err(error) => {
            eprintln!("{error}");
            ExitCode::FAILURE
        }
    }
}

fn parse(args: Vec<String>) -> Result<Options, String> {
    let default_model = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../inputs/kit_garments.glb");
    let mut options = Options { model: default_model, garment: Garment::Rashguard, mesh: None, command: Vec::new() };
    let mut rest = args.into_iter();
    while let Some(arg) = rest.next() {
        match arg.as_str() {
            "--model" => options.model = rest.next().ok_or("--model needs a .glb path")?.into(),
            "--mesh" => options.mesh = Some(rest.next().and_then(|n| n.parse().ok()).ok_or("--mesh needs a mesh index")?),
            "--garment" => {
                options.garment = match rest.next().as_deref() {
                    Some("rashguard") => Garment::Rashguard,
                    Some("shorts") => Garment::Shorts,
                    other => return Err(format!("--garment {other:?}: expected rashguard or shorts")),
                }
            }
            _ => options.command.push(arg),
        }
    }
    Ok(options)
}

fn run(options: &Options) -> Result<String, String> {
    let default_mesh = if options.garment == Garment::Shorts { shorts::MESH } else { DEFAULT_MESH };
    let mesh = mesh::load(&options.model, options.mesh.unwrap_or(default_mesh))?;
    let args: Vec<&str> = options.command.iter().map(String::as_str).collect();
    if options.garment == Garment::Shorts {
        return run_shorts(&mesh, &args).map_err(|e| if e.is_empty() { format!("invalid arguments {:?}; {USAGE}", options.command) } else { e });
    }
    let (image, out) = match args.as_slice() {
        ["template", out] => (kit::template(&mesh), *out),
        ["fit", art, points, out] => {
            let keeps = keeps_of(points)?;
            let (art, points, _) = open_kit(art, points)?;
            (fit::fit(&art, &points, &kit::template(&mesh), &keeps), *out)
        }
        ["kit", art, points_path, out] => {
            let (art, points, decals) = open_kit(art, points_path)?;
            let sheet = fit::fit(&art, &points, &kit::template(&mesh), &keeps_of(points_path)?);
            let height = points.front[10][1] - points.front[1][1];
            let sleeves = sleeve::SleeveArt::new(&mesh, fit::fabric_bled(&art), points, decals);
            let texture = kit::bake_with(&mesh, &sheet, Some(&sleeves));
            check_sleeves(points_path)?;
            let texture = paint_sides(&mesh, texture, &fit::fabric_bled(&art), points_path, height, false)?;
            (surface_print(&mesh, texture, points_path, false)?, *out)
        }
        ["bake", sheet, out] => (kit::bake(&mesh, &open_sheet(sheet)?), *out),
        ["relief", sheet, points, out] => {
            let points = fit::parse_relief_points(&read_text(points)?).map_err(|e| format!("{points}: {e}"))?;
            return relief::write(&mesh, &fit::fit(&open_rgb(sheet)?, &points, &kit::template(&mesh), &[]), out);
        }
        ["preview", texture, out] => (kit::preview(&mesh, &open_rgb(texture)?), *out),
        ["rim"] => return Ok(rim_text(&mesh)),
        _ => return Err(format!("invalid arguments {:?}; {USAGE}", options.command)),
    };
    image.save(out).map_err(|e| format!("cannot write {out}: {e}"))?;
    Ok(format!("wrote {out} ({}x{})", image.width(), image.height()))
}

/// Apply the optional mesh-space print defined in a kit's landmark file.
fn surface_print(mesh: &mesh::RashMesh, texture: image::RgbImage, points: &str, shorts: bool) -> Result<image::RgbImage, String> {
    let text = read_text(points)?;
    for line in text.lines() {
        let fields: Vec<&str> = line.split('#').next().unwrap_or("").split_whitespace().collect();
        match fields.as_slice() {
            ["checkers", "chess"] => return Ok(checkers::wrap(mesh, &texture, shorts)),
            ["surface", "flag", tile] => return Ok(streetx::flags(mesh, &texture, &open_rgb(tile)?, shorts)),
            ["surface", "torso", front, back] if !shorts => {
                let read = |path: &str| image::open(path).map(|art| art.to_rgba8()).map_err(|e| format!("cannot read {path}: {e}"));
                return Ok(streetx::torso(mesh, &texture, &read(front)?, &read(back)?));
            }
            ["surface", ..] => return Err(format!("{points}: expected surface flag TILE or surface torso FRONT BACK (rash guard)")),
            _ => {}
        }
    }
    Ok(texture)
}

/// The `sides` line of a points file (src/sides.rs).
fn paint_sides(mesh: &mesh::RashMesh, texture: image::RgbImage, art: &image::RgbImage, points: &str, height: f32, shorts: bool) -> Result<image::RgbImage, String> {
    let sides = sides::parse(&read_text(points)?).map_err(|e| format!("{points}: {e}"))?;
    let Some(sides) = sides else { return Ok(texture) };
    let other = sides.image.as_deref().map(open_rgb).transpose()?;
    Ok(sides::paint(mesh, &texture, other.as_ref().unwrap_or(art), &sides, height, shorts))
}

/// `sleeves short` or `sleeves long` in a points file. The short sleeve is cut
/// in the game's own mesh (human_rash_short), which wears the same UVs.
fn check_sleeves(points: &str) -> Result<(), String> {
    let text = read_text(points)?;
    for line in text.lines() {
        let fields: Vec<&str> = line.split('#').next().unwrap_or("").split_whitespace().collect();
        match fields.as_slice() {
            ["sleeves", "short" | "long"] => return Ok(()),
            ["sleeves", ..] => return Err(format!("{points}: expected `sleeves short` or `sleeves long`")),
            _ => {}
        }
    }
    Ok(())
}

/// Shorts: no sleeves, so `kit` is the fitted sheet baked; erase lines apply.
fn run_shorts(mesh: &mesh::RashMesh, args: &[&str]) -> Result<String, String> {
    let open = |art: &str, points: &str| -> Result<(image::RgbImage, fit::ArtPoints), String> {
        let text = read_text(points)?;
        let landmarks = shorts::parse_points(&text).map_err(|e| format!("{points}: {e}"))?;
        let (erases, _) = fit::parse_extras(&text).map_err(|e| format!("{points}: {e}"))?;
        Ok((fit::erase(&open_rgb(art)?, &erases), landmarks))
    };
    let (image, out) = match args {
        ["template", out] => (kit::template(mesh), *out),
        ["fit", art, points, out] => {
            let keeps = keeps_of(points)?;
            let (art, points) = open(art, points)?;
            (shorts::fit(&art, &points, &kit::template(mesh), &keeps), *out)
        }
        ["kit", art, points_path, out] => {
            let (art, points) = open(art, points_path)?;
            let texture = kit::bake(mesh, &shorts::fit(&art, &points, &kit::template(mesh), &keeps_of(points_path)?));
            let height = points.front[8][1] - points.front[1][1];
            let texture = paint_sides(mesh, texture, &fit::fabric_bled(&art), points_path, height, true)?;
            (surface_print(mesh, texture, points_path, true)?, *out)
        }
        ["bake", sheet, out] => (kit::bake(mesh, &open_sheet(sheet)?), *out),
        ["relief", sheet, points, out] => {
            let points = shorts::parse_points(&read_text(points)?).map_err(|e| format!("{points}: {e}"))?;
            return relief::write(mesh, &shorts::fit(&open_rgb(sheet)?, &points, &kit::template(mesh), &[]), out);
        }
        ["preview", texture, out] => (kit::preview(mesh, &open_rgb(texture)?), *out),
        _ => return Err(String::new()),
    };
    image.save(out).map_err(|e| format!("cannot write {out}: {e}"))?;
    Ok(format!("wrote {out} ({}x{})", image.width(), image.height()))
}

/// Artwork with its erase rectangles applied, its landmarks and decals.
fn open_kit(art: &str, points: &str) -> Result<(image::RgbImage, fit::ArtPoints, Vec<sleeve::Decal>), String> {
    let text = read_text(points)?;
    let landmarks = fit::parse_points(&text).map_err(|e| format!("{points}: {e}"))?;
    let (erases, specs) = fit::parse_extras(&text).map_err(|e| format!("{points}: {e}"))?;
    let mut decals = Vec::new();
    for spec in specs {
        let arm = sleeve::Arm::parse(&spec.arm).ok_or_else(|| format!("{points}: decal arm {} is not left_arm or right_arm", spec.arm))?;
        let logo = image::open(&spec.image).map_err(|e| format!("cannot read {}: {e}", spec.image))?.to_rgba8();
        let [x0, y0, x1, y1] = spec.rect;
        if x1 <= x0 || y1 <= y0 || x1 > logo.width() || y1 > logo.height() {
            return Err(format!("{points}: decal rect {:?} outside {} ({}x{})", spec.rect, spec.image, logo.width(), logo.height()));
        }
        let mut image = image::imageops::crop_imm(&logo, x0, y0, x1 - x0, y1 - y0).to_image();
        if spec.turn {
            image = image::imageops::rotate90(&image);
        }
        decals.push(sleeve::Decal { arm, image, along: spec.along, tint: spec.tint });
    }
    Ok((fit::erase(&open_rgb(art)?, &erases), landmarks, decals))
}

/// Open edges of the mesh, front then back, as `x y` in template units.
fn rim_text(mesh: &mesh::RashMesh) -> String {
    let lines = |view: kit::View| kit::rim(mesh, view).iter().map(|p| format!("{} {}", p[0], p[1])).collect::<Vec<_>>().join("\n");
    format!("# front\n{}\n# back\n{}", lines(kit::View::Front), lines(kit::View::Back))
}

/// The `keep` lines of a points file (src/keep.rs).
fn keeps_of(points: &str) -> Result<Vec<keep::Keep>, String> {
    keep::parse(&read_text(points)?).map_err(|e| format!("{points}: {e}"))
}

fn open_sheet(path: &str) -> Result<image::RgbImage, String> {
    let sheet = open_rgb(path)?;
    let (w, h) = sheet.dimensions();
    if (w as f32 / h as f32 - 2.0).abs() > 0.02 {
        return Err(format!("{path} is {w}x{h}; a kit sheet is 2:1 (4096x2048: front | back)"));
    }
    Ok(sheet)
}

fn read_text(path: &str) -> Result<String, String> {
    std::fs::read_to_string(path).map_err(|e| format!("cannot read {path}: {e}"))
}

fn open_rgb(path: &str) -> Result<image::RgbImage, String> {
    let image = image::open(path).map_err(|e| format!("cannot read {path}: {e} (expected a PNG)"))?;
    let rgb = image.to_rgb8();
    let (w, h) = rgb.dimensions();
    if w == 0 || h == 0 {
        return Err(format!("{path} is empty ({w}x{h})"));
    }
    Ok(rgb)
}
