//! ufc_reader: capture the original game's ragdolls at a fixed rate, read only.
//!
//! Usage (on Windows, the game in a bout or free practice):
//!   ufc_reader.exe stream <out_dir> <seconds> [--hz 30] [--proc ufc3.exe]
//! Writes <out_dir>/layout.json and <out_dir>/frames.bin (see frames.rs).
//! Stops after <seconds> or when <out_dir>/stop exists.
//! Built from WSL: cargo build --release --target x86_64-pc-windows-gnu

#[cfg(not(windows))]
fn main() {
    eprintln!("ufc_reader reads a Windows process: build it with --target x86_64-pc-windows-gnu");
    std::process::exit(2);
}

#[cfg(windows)]
fn main() {
    if let Err(message) = cli::run(std::env::args().skip(1).collect()) {
        eprintln!("ufc_reader: {message}");
        std::process::exit(1);
    }
}

#[cfg(windows)]
mod cli {
    use std::fs::{self, File};
    use std::io::BufWriter;
    use std::path::{Path, PathBuf};
    use std::time::{Duration, Instant};

    use ufc_reader::frames::{frame_size, write_frame, StreamStats};
    use ufc_reader::layout::{find_ragdolls, layout_json, RagdollObject};
    use ufc_reader::process::GameProcess;
    use windows_sys::Win32::Media::{timeBeginPeriod, timeEndPeriod};

    /// Guest heap window where the ragdoll objects were found in every capture.
    const SCAN_START: u32 = 0xA800_0000;
    const SCAN_END: u32 = 0xB000_0000;
    const SCAN_CHUNK: u32 = 0x1_0000;

    struct StreamArgs {
        out: PathBuf,
        seconds: f64,
        hz: f64,
        process: String,
    }

    fn parse(args: &[String]) -> Result<StreamArgs, String> {
        let usage = "usage: ufc_reader stream <out_dir> <seconds> [--hz 30] [--proc ufc3.exe]";
        if args.len() < 3 || args[0] != "stream" {
            return Err(usage.into());
        }
        let number = |text: &str, what: &str| text.parse::<f64>().map_err(|_| format!("{what} must be a number, got {text:?}"));
        let mut parsed = StreamArgs { out: PathBuf::from(&args[1]), seconds: number(&args[2], "seconds")?, hz: 30.0, process: "ufc3.exe".into() };
        let mut rest = args[3..].iter();
        while let Some(flag) = rest.next() {
            let value = rest.next().ok_or_else(|| format!("{flag} needs a value; {usage}"))?;
            match flag.as_str() {
                "--hz" => parsed.hz = number(value, "--hz")?,
                "--proc" => parsed.process = value.clone(),
                _ => return Err(format!("unknown option {flag:?}; {usage}")),
            }
        }
        if !(1.0..=240.0).contains(&parsed.hz) {
            return Err(format!("--hz must be 1..240, got {}", parsed.hz));
        }
        Ok(parsed)
    }

    pub fn run(args: Vec<String>) -> Result<(), String> {
        let args = parse(&args)?;
        fs::create_dir_all(&args.out).map_err(|e| format!("cannot create {}: {e}", args.out.display()))?;
        let game = GameProcess::open(&args.process)?;
        let started = Instant::now();
        let objects = find_ragdolls(&game, SCAN_START, SCAN_END, SCAN_CHUNK);
        if objects.is_empty() {
            return Err("no ragdoll found: start a bout or free practice first".into());
        }
        println!("{} ragdolls in {:.1} s, {} bytes per frame", objects.len(), started.elapsed().as_secs_f64(), frame_size(&objects));
        fs::write(args.out.join("layout.json"), layout_json(&objects)).map_err(|e| format!("layout.json: {e}"))?;
        let stats = stream(&game, &objects, &args)?;
        println!(
            "{} frames, {:.1} Hz, longest gap {:.0} ms, unreadable ranges {}",
            stats.frames,
            stats.rate_hz(),
            stats.max_gap_us as f64 / 1000.0,
            stats.missing_ranges
        );
        Ok(())
    }

    fn stream(game: &GameProcess, objects: &[RagdollObject], args: &StreamArgs) -> Result<StreamStats, String> {
        let file = File::create(args.out.join("frames.bin")).map_err(|e| format!("frames.bin: {e}"))?;
        let mut out = BufWriter::with_capacity(1 << 20, file);
        let period = Duration::from_secs_f64(1.0 / args.hz);
        let stop = args.out.join("stop");
        let mut stats = StreamStats::default();
        // SAFETY: 1 ms timer resolution for the sleep below; restored on exit.
        unsafe { timeBeginPeriod(1) };
        let clock = Instant::now();
        let mut next = clock;
        let stop_every = args.hz.round().max(1.0) as u64; // look for the stop file once a second
        while clock.elapsed().as_secs_f64() < args.seconds {
            if stats.frames % stop_every == 0 && Path::new(&stop).exists() {
                break;
            }
            let stamp = clock.elapsed().as_micros() as i64;
            let missing = write_frame(&mut out, stamp, game, objects).map_err(|e| format!("frames.bin: {e}"))?;
            stats.add(stamp, missing);
            next += period;
            let now = Instant::now();
            if next > now {
                std::thread::sleep(next - now);
            } else {
                next = now;
            }
        }
        unsafe { timeEndPeriod(1) };
        drop(out);
        Ok(stats)
    }
}
