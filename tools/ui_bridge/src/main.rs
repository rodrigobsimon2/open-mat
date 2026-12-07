mod html;
mod native;

use serde::Deserialize;
use std::{
    env,
    error::Error,
    fs,
    path::{Path, PathBuf},
};

type Result<T> = std::result::Result<T, Box<dyn Error>>;
type Rect = [f64; 4];

#[derive(Deserialize)]
struct Snapshot {
    schema: u32,
    id: String,
    locale: String,
    viewport: Rect,
    nodes: Vec<Element>,
}

#[derive(Deserialize)]
struct Element {
    kind: String,
    path: String,
    source: String,
    rect: Rect,
    clip: Rect,
    #[serde(default)]
    layer: i32,
    text: Option<String>,
    #[serde(default)]
    font: String,
    font_size: Option<u32>,
    line_height: Option<f64>,
    color: Option<String>,
    fill: Option<String>,
    border: Option<(u32, String)>,
    image: Option<String>,
    object_fit: Option<String>,
    text_align: Option<String>,
    vertical_align: Option<String>,
    text_size: Option<[f64; 2]>,
    #[serde(default)]
    custom_draw: bool,
    #[serde(default)]
    wrap: bool,
    #[serde(default)]
    trim: bool,
    focus: Option<Focus>,
}

#[derive(Deserialize)]
struct Focus {
    active: bool,
    disabled: bool,
    left: Option<String>,
    up: Option<String>,
    right: Option<String>,
    down: Option<String>,
}

fn main() {
    if let Err(error) = run(&env::args().skip(1).collect::<Vec<_>>()) {
        eprintln!("open_mat_ui_bridge: {error}");
        std::process::exit(1);
    }
}

fn run(args: &[String]) -> Result<()> {
    match args {
        [verb, input, output, assets] if verb == "to-html" => {
            let mut files = Vec::new();
            collect(Path::new(input), &mut files)?;
            if files.is_empty() {
                return Err(format!("no snapshot JSON in {input}").into());
            }
            files.sort();
            let out = Path::new(output);
            fs::create_dir_all(out)?;
            let assets = fs::canonicalize(assets)?;
            html::export(&files, out, &assets)
        }
        [verb, input, scene, script] if verb == "to-godot" => {
            native::export(Path::new(input), Path::new(scene), script)
        }
        _ => Err("usage: to-html SNAPSHOTS_DIR HTML_DIR GODOT_ROOT | to-godot SCREEN.html OUTPUT.tscn res://path/to/OUTPUT.gd".into()),
    }
}

fn collect(dir: &Path, files: &mut Vec<PathBuf>) -> Result<()> {
    for entry in fs::read_dir(dir)? {
        let entry = entry?;
        let path = entry.path();
        if entry.file_type()?.is_dir() {
            collect(&path, files)?;
        } else if path.extension().and_then(|ext| ext.to_str()) == Some("json") {
            files.push(path);
        }
    }
    Ok(())
}
