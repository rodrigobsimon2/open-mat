//! Picks the Godot suites a change can reach, so `tools/test` stops running
//! all of them on every push (operator, 14/12/2026: "sempre que precisamos
//! subir alguma coisa toda suite roda, isso é inaceitável").
//!
//! A script, scene or shader depends on a changed file when it mentions that
//! file's name, its `class_name` or its autoload name; the dependents of the
//! dependents follow, up to `TEST_HOPS` (2). Anything that cannot be traced
//! answers `ALL`.
//!
//! Example: `git diff --name-only origin/main | test_select godot`
//! prints `tests/run_career_tests.gd` and the other suites reached, or `ALL`.

use std::collections::{HashMap, HashSet};
use std::io::Read;
use std::path::Path;
use std::{env, fs, io, process};

const SOURCE_EXTENSIONS: [&str; 4] = ["gd", "tscn", "tres", "gdshader"];
/// Files of `godot/` no suite reads: script ids and the folder guides (`AGENTS.md`).
const UNTESTED_EXTENSIONS: [&str; 2] = [".uid", ".md"];
/// Changes here change every suite or the way they run.
const WHOLE_RUN: [&str; 5] = [
    "godot/project.godot",
    "godot/ENGINE_VERSION",
    "tools/test",
    "tools/godot_test",
    "tools/test_select/",
];

/// One script, scene or shader of the project, by its path inside `godot/`.
struct Source {
    path: String,
    words: HashSet<String>,
    class: Option<String>,
}

#[derive(Debug, PartialEq)]
enum Selection {
    /// Every suite, with the changed path that could not be traced.
    All(String),
    Suites(Vec<String>),
}

fn main() {
    let project = env::args().nth(1).unwrap_or_else(|| {
        eprintln!("usage: test_select <godot project dir> < changed paths");
        process::exit(2);
    });
    let mut changed = String::new();
    io::stdin().read_to_string(&mut changed).expect("changed paths on stdin");
    let changed: Vec<&str> = changed.lines().filter(|line| !line.is_empty()).collect();
    let mut sources = Vec::new();
    collect(Path::new(&project), "", &mut sources);
    let settings = fs::read_to_string(Path::new(&project).join("project.godot")).unwrap_or_default();
    let exists = |path: &str| Path::new(&project).join(path).exists();
    match select(&changed, &sources, &autoloads(&settings), &exists, hops()) {
        Selection::All(reason) => {
            eprintln!("test_select: todas as suítes ({reason})");
            println!("ALL");
        }
        Selection::Suites(suites) => suites.iter().for_each(|suite| println!("{suite}")),
    }
}

/// Reads every source under `folder`, skipping hidden folders (`.godot`).
fn collect(root: &Path, folder: &str, sources: &mut Vec<Source>) {
    let Ok(entries) = fs::read_dir(root.join(folder)) else { return };
    for entry in entries.flatten() {
        let name = entry.file_name().to_string_lossy().into_owned();
        let path = if folder.is_empty() { name.clone() } else { format!("{folder}/{name}") };
        if entry.path().is_dir() {
            if !name.starts_with('.') {
                collect(root, &path, sources);
            }
        } else if SOURCE_EXTENSIONS.contains(&extension(&name)) {
            let text = fs::read_to_string(entry.path()).unwrap_or_default();
            sources.push(source(&path, &text));
        }
    }
}

fn source(path: &str, text: &str) -> Source {
    Source { path: path.to_string(), words: words(text), class: class_name(text) }
}

fn extension(name: &str) -> &str {
    name.rsplit_once('.').map_or("", |(_, extension)| extension)
}

fn file_name(path: &str) -> &str {
    path.rsplit('/').next().unwrap_or(path)
}

/// Identifiers and file names of a text: `HumanMaterials.kept("a/skin.png")`
/// gives `HumanMaterials.kept`, `HumanMaterials`, `kept`, `a`, `skin.png`,
/// `skin` and `png`.
fn words(text: &str) -> HashSet<String> {
    let mut found = HashSet::new();
    let dotted = |c: char| !(c.is_alphanumeric() || c == '_' || c == '.');
    for word in text.split(dotted).filter(|word| !word.is_empty()) {
        found.insert(word.to_string());
        found.extend(word.split('.').map(str::to_string));
    }
    found
}

fn class_name(text: &str) -> Option<String> {
    let line = text.lines().find_map(|line| line.strip_prefix("class_name "))?;
    line.split_whitespace().next().map(str::to_string)
}

/// Autoload names by script path: `FocusRing="*res://arena/focus_ring.gd"`
/// gives `arena/focus_ring.gd` → `FocusRing`.
fn autoloads(settings: &str) -> HashMap<String, String> {
    let mut found = HashMap::new();
    for line in settings.lines() {
        let Some((name, value)) = line.split_once("=\"*res://") else { continue };
        found.insert(value.trim_end_matches('"').to_string(), name.to_string());
    }
    found
}

/// The suites within `hops` mentions of `changed` (paths from the repository
/// root): at 2, a suite that names a class that names the changed one.
fn select(
    changed: &[&str],
    sources: &[Source],
    autoloads: &HashMap<String, String>,
    exists: &dyn Fn(&str) -> bool,
    hops: usize,
) -> Selection {
    let mut reached: HashSet<usize> = HashSet::new();
    let mut names: Vec<String> = Vec::new();
    for path in changed {
        if WHOLE_RUN.iter().any(|whole| path.starts_with(whole)) {
            return Selection::All(path.to_string());
        }
        let Some(inside) = path.strip_prefix("godot/") else { continue };
        let inside = inside.strip_suffix(".import").unwrap_or(inside);
        if UNTESTED_EXTENSIONS.iter().any(|extension| inside.ends_with(extension)) {
            continue;
        }
        if !exists(inside) {
            return Selection::All(format!("{path} foi removido"));
        }
        let Some(seed) = seed_names(inside, sources, autoloads, &mut reached) else {
            return Selection::All(format!("ninguém cita {path}"));
        };
        names.extend(seed);
    }
    for _ in 0..hops {
        let mut next: Vec<String> = Vec::new();
        for (index, source) in sources.iter().enumerate() {
            if names.iter().any(|name| source.words.contains(name)) && reached.insert(index) {
                next.extend(names_of(source, autoloads));
            }
        }
        names = next;
    }
    let mut suites: Vec<String> =
        reached.iter().map(|&index| sources[index].path.clone()).filter(|path| is_suite(path)).collect();
    suites.sort();
    Selection::Suites(suites)
}

/// The whole project is one web of mentions: followed to the end, almost any
/// file reaches all 42 suites. Two hops reach 5 to 14 for a typical file and
/// 27 to 39 for the core ones (`FighterRig`, `StaminaPool`). `TEST_HOPS`
/// changes it; `tools/test --all` runs everything.
fn hops() -> usize {
    env::var("TEST_HOPS").ok().and_then(|hops| hops.parse().ok()).unwrap_or(2)
}

/// Names by which the rest of the project mentions a changed file. An asset
/// nobody mentions by file name is looked up by its folder (`flags/<país>.svg`
/// is loaded by a built name); `None` when that fails too.
fn seed_names(
    inside: &str,
    sources: &[Source],
    autoloads: &HashMap<String, String>,
    reached: &mut HashSet<usize>,
) -> Option<Vec<String>> {
    if let Some(index) = sources.iter().position(|source| source.path == inside) {
        reached.insert(index);
        return Some(names_of(&sources[index], autoloads));
    }
    let cited = |name: &str| sources.iter().any(|source| source.words.contains(name));
    let name = file_name(inside);
    if cited(name) {
        return Some(vec![name.to_string()]);
    }
    let folder = inside.rsplit('/').nth(1)?;
    cited(folder).then(|| vec![folder.to_string()])
}

fn names_of(source: &Source, autoloads: &HashMap<String, String>) -> Vec<String> {
    let mut names = vec![file_name(&source.path).to_string()];
    names.extend(source.class.clone());
    names.extend(autoloads.get(&source.path).cloned());
    names
}

fn is_suite(path: &str) -> bool {
    let name = file_name(path);
    path.starts_with("tests/") && name.starts_with("run_") && name.ends_with("_tests.gd")
}

#[cfg(test)]
mod tests {
    use super::*;

    fn project() -> Vec<Source> {
        vec![
            source("career/stats.gd", "class_name CareerStats\n"),
            source("career/modal.gd", "class_name CareerModal\nvar s := CareerStats.of([])\n"),
            source("arena/flag.gd", "class_name Flag\nvar p := \"res://assets/flags/%s.svg\"\n"),
            source("arena/focus_ring.gd", "extends Node\n"),
            source("arena/arena.tscn", "[ext_resource path=\"res://arena/flag.gd\"]\n"),
            source("tests/run_career_tests.gd", "var m := CareerModal.new()\n"),
            source("tests/run_arena_tests.gd", "load(\"res://arena/arena.tscn\")\n"),
            source("tests/run_menu_tests.gd", "FocusRing.show()\n"),
        ]
    }

    fn pick(changed: &[&str]) -> Selection {
        let autoloads = autoloads("FocusRing=\"*res://arena/focus_ring.gd\"\n");
        select(changed, &project(), &autoloads, &|path| path != "career/gone.gd", 3)
    }

    fn suites(names: &[&str]) -> Selection {
        Selection::Suites(names.iter().map(|name| format!("tests/run_{name}_tests.gd")).collect())
    }

    #[test]
    fn follows_class_names_through_dependents() {
        assert_eq!(pick(&["godot/career/stats.gd"]), suites(&["career"]));
    }

    #[test]
    fn follows_scene_paths_assets_by_folder_and_autoloads() {
        assert_eq!(pick(&["godot/arena/flag.gd"]), suites(&["arena"]));
        assert_eq!(pick(&["godot/assets/flags/br.svg.import"]), suites(&["arena"]));
        assert_eq!(pick(&["godot/arena/focus_ring.gd"]), suites(&["menu"]));
    }

    #[test]
    fn a_changed_suite_runs_and_other_folders_run_nothing() {
        assert_eq!(pick(&["godot/tests/run_menu_tests.gd"]), suites(&["menu"]));
        assert_eq!(pick(&["AGENTS.md", "tools/blender/x.py", "godot/a.gd.uid"]), suites(&[]));
    }

    #[test]
    fn a_folder_guide_runs_nothing() {
        assert_eq!(pick(&["godot/career/AGENTS.md", "godot/career/CLAUDE.md"]), suites(&[]));
    }

    #[test]
    fn what_cannot_be_traced_runs_everything() {
        assert!(matches!(pick(&["godot/project.godot"]), Selection::All(_)));
        assert!(matches!(pick(&["tools/test"]), Selection::All(_)));
        assert!(matches!(pick(&["godot/career/gone.gd"]), Selection::All(_)));
        assert!(matches!(pick(&["godot/assets/sound/bell.wav"]), Selection::All(_)));
    }
}
