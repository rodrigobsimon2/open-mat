//! Lines one after the other in a single sound file, with chapters and an index of what is said when.
use std::{error::Error, fmt::Write, fs, path::Path, process::Command};

pub const RATE: u32 = 48_000;
/// Between two lines, and before a chapter (seconds).
const GAP: f64 = 0.5;
const CHAPTER_GAP: f64 = 2.0;
/// Quieter than this at either end of a line is silence, out of 32768.
const SILENCE: i16 = 200;
/// The loudest each line gets, out of 32768: the banks keep them at different levels.
const PEAK: f64 = 24_000.0;
const HEADER: usize = 44;

/// The samples of a wav, whatever chunks come before them.
fn samples_of(wav: &[u8]) -> Vec<i16> {
    let data = wav.windows(4).position(|name| name == b"data").map_or(wav.len(), |at| (at + 8).min(wav.len()));
    wav[data..].chunks_exact(2).map(|pair| i16::from_le_bytes([pair[0], pair[1]])).collect()
}

/// `chapter<TAB>id<TAB>text`, in the order they are heard.
struct Line<'a> {
    chapter: &'a str,
    id: &'a str,
    text: &'a str,
}

fn read(row: &str) -> Result<Line<'_>, String> {
    match row.splitn(3, '\t').collect::<Vec<_>>()[..] {
        [chapter, id, text] => Ok(Line { chapter, id, text }),
        _ => Err(format!("row {row:?}; expected chapter<TAB>id<TAB>text")),
    }
}

/// The line without the silence around it, as loud as the others.
fn levelled(samples: &[i16]) -> Vec<i16> {
    let loud = |sample: &i16| sample.saturating_abs() > SILENCE;
    let (Some(from), Some(to)) = (samples.iter().position(loud), samples.iter().rposition(loud)) else { return Vec::new() };
    let kept = &samples[from..=to];
    let peak = kept.iter().map(|sample| f64::from(*sample).abs()).fold(1.0, f64::max);
    kept.iter().map(|sample| (f64::from(*sample) * PEAK / peak) as i16).collect()
}

/// Example: clock(3725.4) is "1:02:05".
fn clock(seconds: f64) -> String {
    let whole = seconds as u64;
    format!("{}:{:02}:{:02}", whole / 3600, whole / 60 % 60, whole % 60)
}

fn wave(samples: &[i16]) -> Vec<u8> {
    let size = (samples.len() * 2) as u32;
    let mut out = Vec::with_capacity(HEADER + samples.len() * 2);
    out.extend(b"RIFF");
    out.extend((36 + size).to_le_bytes());
    out.extend(b"WAVEfmt \x10\0\0\0\x01\0\x01\0");
    out.extend(RATE.to_le_bytes());
    out.extend((RATE * 2).to_le_bytes());
    out.extend(b"\x02\0\x10\0data");
    out.extend(size.to_le_bytes());
    out.extend(samples.iter().flat_map(|sample| sample.to_le_bytes()));
    out
}

/// Joins the lines of `list`, decoded in `wavs`, into `out` (mp3), with `<out>.txt` beside it.
pub fn join(list: &str, wavs: &Path, out: &Path) -> Result<String, Box<dyn Error>> {
    let rows = fs::read_to_string(list)?;
    let (mut sound, mut index, mut chapters) = (Vec::<i16>::new(), String::new(), Vec::<(String, f64)>::new());
    let mut heard = 0;
    for line in rows.lines().map(read) {
        let line = line?;
        let samples = samples_of(&fs::read(wavs.join(format!("{}.wav", line.id)))?);
        let opens = chapters.last().is_none_or(|(name, _)| name != line.chapter);
        let gap = if opens { CHAPTER_GAP } else { GAP };
        sound.resize(sound.len() + (gap * f64::from(RATE)) as usize, 0);
        let at = sound.len() as f64 / f64::from(RATE);
        if opens {
            chapters.push((line.chapter.to_string(), at));
            writeln!(index, "\n== {} ==", line.chapter)?;
        }
        writeln!(index, "{}  {}", clock(at), line.text)?;
        sound.extend(levelled(&samples));
        heard += 1;
    }
    let length = sound.len() as f64 / f64::from(RATE);
    let mut marks = String::from(";FFMETADATA1\n");
    for (place, (name, at)) in chapters.iter().enumerate() {
        let end = chapters.get(place + 1).map_or(length, |next| next.1);
        write!(marks, "[CHAPTER]\nTIMEBASE=1/1000\nSTART={:.0}\nEND={:.0}\ntitle={name}\n", at * 1000.0, end * 1000.0)?;
    }
    let (whole, notes) = (out.with_extension("wav"), out.with_extension("ffmeta"));
    fs::write(&whole, wave(&sound))?;
    fs::write(&notes, marks)?;
    let done = Command::new("ffmpeg").args(["-nostdin", "-v", "error", "-y", "-i"]).arg(&whole).arg("-i").arg(&notes)
        .args(["-map_metadata", "1", "-codec:a", "libmp3lame", "-b:a", "128k"]).arg(out).status()?;
    fs::remove_file(&whole)?;
    fs::remove_file(&notes)?;
    if !done.success() {
        return Err(format!("ffmpeg: {done}").into());
    }
    fs::write(out.with_extension("txt"), index.trim_start())?;
    Ok(format!("{heard} lines, {} chapters, {}", chapters.len(), clock(length)))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_line_loses_the_silence_around_it_and_gets_as_loud_as_the_others() {
        assert_eq!(levelled(&[0, 100, 1000, 0, -500, 50]), vec![24_000, 0, -12_000]);
        assert!(levelled(&[0, 3]).is_empty());
    }

    #[test]
    fn a_wav_gives_back_its_samples() {
        assert_eq!(samples_of(&wave(&[1, -2, 300])), vec![1, -2, 300]);
    }

    #[test]
    fn the_index_tells_the_time() {
        assert_eq!(clock(3725.4), "1:02:05");
    }
}
