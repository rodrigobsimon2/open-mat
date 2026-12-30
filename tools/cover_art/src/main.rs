//! Splits the cover of the title screen in two (operator, 15/12/2026: the logo
//! leaves "quando o fade do menu aparecer"): the wall without the logo, and the
//! piece of the original picture that holds it. Laid over the wall at LOGO, the
//! piece gives the picture back untouched, so nothing has to be cut out.
//!
//! With a second folder, it also cuts the athlete of the cover out for the TRAINING tab.
//!
//! cover_art inputs/cover/open-mat-cover.jpg godot/assets/presentation godot/assets/career/backgrounds

use image::codecs::jpeg::JpegEncoder;
use image::{imageops, Rgb, RgbImage};
use std::{env, fs::File, io::BufWriter, path::Path, process::ExitCode};

const WALL_NAME: &str = "open-mat-26-presentation-screen.jpg";
const LOGO_NAME: &str = "open-mat-cover-logo.png";
const ATHLETE_NAME: &str = "cover-athlete.jpg";
const JPEG_QUALITY: u8 = 95;
/// The picture the rectangles below were measured on.
const SIZE: (u32, u32) = (2720, 1530);
/// The logo and a margin of wall. 17 px of the picture are 12 of the 1920 x 1080
/// screen, so it lands on whole pixels (TitlePresentation.COVER_LOGO_RECT).
const LOGO: Rect = Rect { x: 85, y: 170, width: 1037, height: 459 };
/// The athlete from the chest up, with the lettering around him.
const ATHLETE: Rect = Rect { x: 1440, y: 280, width: 1000, height: 1000 };
/// Plain wall right below, which covers the logo.
const PLAIN_Y: u32 = LOGO.y + LOGO.height;
/// Width of the blend from the picture to the cover-up, all of it in the margin.
const FEATHER: f32 = 40.0;
/// Columns of wall on each side of the logo, inside the margin, that give the tone.
const SIDE: u32 = 30;
const SMOOTH_ROWS: usize = 12;
/// What is finer than this in the plain wall is its grain.
const GRAIN_BLUR: f32 = 6.0;

#[derive(Clone, Copy)]
struct Rect {
    x: u32,
    y: u32,
    width: u32,
    height: u32,
}

/// Share of the cover-up at a pixel of the rectangle: 0 on the border, 1 inside.
fn cover_share(x: u32, y: u32, area: Rect) -> f32 {
    let border = x.min(area.width - 1 - x).min(y).min(area.height - 1 - y);
    let share = (border as f32 / FEATHER).min(1.0);
    share * share * (3.0 - 2.0 * share)
}

/// Mean colour of `width` columns from `start` on every row, smoothed over SMOOTH_ROWS.
fn side_tone(picture: &RgbImage, start: u32, width: u32) -> Vec<[f32; 3]> {
    let rows: Vec<[f32; 3]> = (0..picture.height())
        .map(|y| {
            let mut sum = [0.0f32; 3];
            for x in start..start + width {
                (0..3).for_each(|channel| sum[channel] += f32::from(picture.get_pixel(x, y)[channel]));
            }
            sum.map(|total| total / width as f32)
        })
        .collect();
    (0..rows.len())
        .map(|y| {
            let near = &rows[y.saturating_sub(SMOOTH_ROWS)..(y + SMOOTH_ROWS + 1).min(rows.len())];
            [0, 1, 2].map(|channel| near.iter().map(|row| row[channel]).sum::<f32>() / near.len() as f32)
        })
        .collect()
}

/// The wall under the logo: on every row, the tone runs from the wall left of the logo
/// to the wall right of it (the wall darkens upward, and one mean for the whole piece
/// left a lighter rectangle on the cover of 17/12/2026), with the grain of `plain` on
/// top, mirrored so the same scratches do not show twice in a column. Blended at the
/// edges.
fn cover_up(logo: &RgbImage, plain: &RgbImage, area: Rect) -> RgbImage {
    let plain = imageops::flip_horizontal(plain);
    let soft = imageops::blur(&plain, GRAIN_BLUR);
    let (left, right) = (side_tone(logo, 0, SIDE), side_tone(logo, area.width - SIDE, SIDE));
    RgbImage::from_fn(area.width, area.height, |x, y| {
        let (share, old) = (cover_share(x, y, area), logo.get_pixel(x, y));
        let across = x as f32 / (area.width - 1) as f32;
        Rgb([0, 1, 2].map(|channel| {
            let tone = left[y as usize][channel] * (1.0 - across) + right[y as usize][channel] * across;
            let grain = f32::from(plain.get_pixel(x, y)[channel]) - f32::from(soft.get_pixel(x, y)[channel]);
            (f32::from(old[channel]) * (1.0 - share) + (tone + grain) * share).round().clamp(0.0, 255.0) as u8
        }))
    })
}

/// The wall without the logo, and the logo's piece of the picture.
fn split(picture: &RgbImage) -> Result<(RgbImage, RgbImage), String> {
    if picture.dimensions() != SIZE {
        return Err(format!("the cover is {:?}, expected {:?}: measure LOGO again", picture.dimensions(), SIZE));
    }
    let piece = |y: u32| imageops::crop_imm(picture, LOGO.x, y, LOGO.width, LOGO.height).to_image();
    let logo = piece(LOGO.y);
    let mut wall = picture.clone();
    imageops::replace(&mut wall, &cover_up(&logo, &piece(PLAIN_Y), LOGO), LOGO.x.into(), LOGO.y.into());
    Ok((wall, logo))
}

fn save_jpeg(picture: &RgbImage, path: &Path) -> Result<(), String> {
    let file = File::create(path).map_err(|error| format!("{}: {error}", path.display()))?;
    picture
        .write_with_encoder(JpegEncoder::new_with_quality(BufWriter::new(file), JPEG_QUALITY))
        .map_err(|error| format!("{}: {error}", path.display()))
}

fn run(source: &Path, folder: &Path, photos: Option<&Path>) -> Result<(), String> {
    let picture = image::open(source).map_err(|error| format!("{}: {error}", source.display()))?.to_rgb8();
    let (wall, logo) = split(&picture)?;
    save_jpeg(&wall, &folder.join(WALL_NAME))?;
    if let Some(photos) = photos {
        let athlete = imageops::crop_imm(&picture, ATHLETE.x, ATHLETE.y, ATHLETE.width, ATHLETE.height).to_image();
        save_jpeg(&athlete, &photos.join(ATHLETE_NAME))?;
    }
    logo.save(folder.join(LOGO_NAME)).map_err(|error| format!("{LOGO_NAME}: {error}"))
}

fn main() -> ExitCode {
    let args: Vec<String> = env::args().skip(1).collect();
    let (Some(source), Some(folder)) = (args.first(), args.get(1)) else {
        eprintln!("usage: cover_art <cover.jpg> <output folder> [folder of the career photos]");
        return ExitCode::FAILURE;
    };
    match run(Path::new(source), Path::new(folder), args.get(2).map(Path::new)) {
        Ok(()) => ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("{error}");
            ExitCode::FAILURE
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const WALL: Rgb<u8> = Rgb([24, 36, 42]);

    /// A plain wall with a red logo inside the margin.
    fn cover() -> RgbImage {
        RgbImage::from_fn(SIZE.0, SIZE.1, |x, y| {
            let inside = (LOGO.x + 60..LOGO.x + LOGO.width - 60).contains(&x)
                && (LOGO.y + 60..LOGO.y + LOGO.height - 60).contains(&y);
            if inside { Rgb([228, 24, 45]) } else { WALL }
        })
    }

    #[test]
    fn the_wall_keeps_no_trace_of_the_logo() {
        let (wall, _) = split(&cover()).unwrap();
        assert!(wall.pixels().all(|pixel| *pixel == WALL));
    }

    #[test]
    fn the_piece_gives_the_picture_back() {
        let picture = cover();
        let (mut wall, logo) = split(&picture).unwrap();
        imageops::replace(&mut wall, &logo, LOGO.x.into(), LOGO.y.into());
        assert!(wall == picture);
    }

    #[test]
    fn the_rectangle_lands_on_whole_screen_pixels() {
        for side in [LOGO.x, LOGO.y, LOGO.width, LOGO.height] {
            assert_eq!(side * 1920 % SIZE.0, 0);
        }
        assert!(PLAIN_Y + LOGO.height <= SIZE.1);
        assert!(ATHLETE.x + ATHLETE.width <= SIZE.0 && ATHLETE.y + ATHLETE.height <= SIZE.1);
    }

    #[test]
    fn another_size_is_refused() {
        assert!(split(&RgbImage::new(1920, 1080)).unwrap_err().contains("(1920, 1080)"));
    }
}
