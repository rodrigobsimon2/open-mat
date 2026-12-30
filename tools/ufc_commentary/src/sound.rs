//! The console's sound files (Wwise Vorbis without its headers, and XMA2) through vgmstream.
use std::{env, fs, path::Path, process::{Command, Stdio}};

/// Where vgmstream-cli is: `VGMSTREAM`, or the one on the path.
fn vgmstream() -> String {
    env::var("VGMSTREAM").unwrap_or("vgmstream-cli".to_string())
}

fn run(name: &str, command: &mut Command) -> Result<(), String> {
    let done = command.stdin(Stdio::null()).stdout(Stdio::null()).status();
    match done.map_err(|why| format!("{name}: {why}"))? {
        code if code.success() => Ok(()),
        code => Err(format!("{name}: {code}")),
    }
}

/// Decodes one file to mono at `rate`. Example: decode(.../123.wem, .../123.wav, 16000).
pub fn decode(from: &Path, to: &Path, rate: u32) -> Result<(), String> {
    let middle = to.with_extension("full.wav");
    run(&vgmstream(), Command::new(vgmstream()).arg("-o").arg(&middle).arg(from))
        .map_err(|why| format!("{}: {why}", from.display()))?;
    let done = run("ffmpeg", Command::new("ffmpeg")
        .args(["-nostdin", "-v", "error", "-y", "-i"]).arg(&middle)
        .args(["-ac", "1", "-ar", &rate.to_string()]).arg(to));
    let _ = fs::remove_file(&middle);
    done
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_missing_file_says_its_name() {
        let why = decode(Path::new("no/such.wem"), Path::new("/tmp/no-such.wav"), 16000).unwrap_err();
        assert!(why.contains("no/such.wem"), "{why}");
    }
}
