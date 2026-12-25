//! Reads the public no-gi rankings and writes Open Mat's career roster.
//!
//!     cargo run --release --manifest-path tools/roster_scrape/Cargo.toml -- \
//!         analysis/cache/roster godot/assets/career/roster.json
//!
//! Pages already in the cache folder are not asked for again. FloGrappling refuses plain
//! requests (HTTP 406): its list comes from `<cache>/flo.tsv`, saved by hand, when present.
mod missing;
mod roster;
mod sources;
mod style;
mod text;

use std::collections::HashSet;
use std::path::{Path, PathBuf};
use std::process::Command;
use std::{env, fs, thread, time::Duration};

const IBJJF: &str = "https://ibjjf.com/2026-athletes-ranking?filters%5Bs%5D=ranking-geral-no-gi&filters%5Branking_category%5D=adult&filters%5Bgender%5D=male&filters%5Bbelt%5D=black&filters%5Bweight%5D=";
const HEROES: &str = "https://www.bjjheroes.com/";
/// Athlete pages only, found by the site map; its robots.txt asks for 10 s between requests.
const NOGIPEDIA: &str = "https://nogipedia.com/";

fn main() {
    let arguments: Vec<String> = env::args().collect();
    if arguments.len() == 3 && arguments[1] == "--import-photos" {
        missing::import(Path::new(&arguments[2])).expect("roster photos");
        return;
    }
    if arguments.get(1).map(String::as_str) == Some("--missing") {
        missing::run(&arguments[2..]).expect("missing roster photos");
        return;
    }
    if arguments.len() != 3 {
        eprintln!("usage: roster_scrape <cache folder> <roster.json>");
        std::process::exit(2);
    }
    let cache = PathBuf::from(&arguments[1]);
    fs::create_dir_all(cache.join("heroes")).expect("cache folder");
    fs::create_dir_all(cache.join("nogipedia")).expect("cache folder");
    let site_map = page(&cache.join("nogipedia/sitemap.xml"), &format!("{NOGIPEDIA}sitemap.xml"), 10);
    let list = sources::heroes_list(&page(&cache.join("heroes.html"), &format!("{HEROES}a-z-bjj-fighters-list"), 1));
    let flo = sources::flo_rows(&fs::read_to_string(cache.join("flo.tsv")).unwrap_or_default());
    if flo.is_empty() {
        eprintln!("no {}: the roster comes from the IBJJF ranking alone", cache.join("flo.tsv").display());
    }
    let mut taken = HashSet::new();
    let mut athletes = Vec::new();
    let mut photos = String::new();
    let mut pages = 0;
    let mut read = 0;
    let mut flags = 0;
    let mut placed: HashSet<String> = HashSet::new();
    for (index, division) in roster::DIVISIONS.iter().enumerate() {
        // Ten rows a page: two pages cover the fifteen, with room for the repeated names.
        let mut ibjjf = sources::ibjjf_rows(&page(&cache.join(format!("ibjjf_{}.html", division.0)), &format!("{IBJJF}{}", division.0), 1));
        ibjjf.extend(sources::ibjjf_rows(&page(&cache.join(format!("ibjjf_{}_2.html", division.0)), &format!("{IBJJF}{}&page=2", division.0), 1)));
        let theirs: Vec<sources::Ranked> = flo.iter().filter(|row| roster::division_of(&row.0) == Some(index)).map(|row| row.1.clone()).collect();
        // One person, one division: who is on a lighter division's list already stays there
        // (the two rankings do not always agree on the weight).
        ibjjf.retain(|row| !placed.contains(&roster::person_key(&row.name)));
        let theirs: Vec<sources::Ranked> = theirs.into_iter().filter(|row| !placed.contains(&roster::person_key(&row.name))).collect();
        let ranked = roster::merged(&ibjjf, &theirs);
        placed.extend(ranked.iter().map(|row| roster::person_key(&row.name)));
        eprintln!("{}: {} from the IBJJF, {} from FloGrappling, {} kept", division.1, ibjjf.len(), theirs.len(), ranked.len());
        for rank in 0..roster::PER_DIVISION {
            let record = ranked.get(rank).and_then(|entry| sources::listed_for(&list, &entry.name)).and_then(|entry| {
                sources::heroes_record(&page(&cache.join(format!("heroes/{}.html", entry.page)), &format!("{HEROES}?p={}", entry.page), 1))
            });
            let mut fights = ranked.get(rank).and_then(|entry| sources::listed_for(&list, &entry.name)).map(|entry| style::heroes_fights(&page(&cache.join(format!("heroes/{}.html", entry.page)), "", 0))).unwrap_or_default();
            // Both pages list the same bouts: the longer history is read, never the two added.
            if let Some(slug) = ranked.get(rank).and_then(|entry| sources::nogipedia_slug(&site_map, &entry.name)) {
                let theirs = style::nogipedia_fights(&page(&cache.join(format!("nogipedia/{slug}.html")), "", 0));
                if theirs.len() > fights.len() {
                    fights = theirs;
                }
            }
            read += (fights.len() >= 8) as u32;
            let mut profile = ranked
                .get(rank)
                .and_then(|entry| sources::nogipedia_slug(&site_map, &entry.name))
                .map(|slug| sources::nogipedia_profile(&page(&cache.join(format!("nogipedia/{slug}.html")), &format!("{NOGIPEDIA}athletes/{slug}"), 10)))
                .unwrap_or_default();
            pages += (profile != sources::Profile::default()) as u32;
            // No nationality on Nogipedia: where the BJJ Heroes biography says he was born.
            if let Some(entry) = ranked.get(rank).and_then(|entry| sources::listed_for(&list, &entry.name)) {
                profile.country = profile.country.or_else(|| sources::heroes_country(&page(&cache.join(format!("heroes/{}.html", entry.page)), "", 0)));
            }
            flags += profile.country.is_some() as u32;
            let flo_rank = ranked.get(rank).and_then(|entry| theirs.iter().position(|row| roster::person_key(&row.name) == roster::person_key(&entry.name)));
            athletes.push(roster::athlete(index, rank, flo_rank, ranked.get(rank).map(|entry| (entry, record.as_ref())), &profile, &fights, &mut taken));
            if let Some(entry) = ranked.get(rank) {
                let id = &athletes.last().unwrap().id;
                if let Some(slug) = sources::nogipedia_slug(&site_map, &entry.name) {
                    photos.push_str(&format!("{id}\tnogipedia/{slug}.html\n"));
                }
                if let Some(hero) = sources::listed_for(&list, &entry.name) {
                    photos.push_str(&format!("{id}\theroes/{}.html\n", hero.page));
                }
            }
        }
    }
    fs::write(cache.join("profiles.tsv"), photos).expect("profile index");
    // Generated IDs are division slots. A new occupant must never inherit a face.
    let previous = match fs::read_to_string(&arguments[2]) {
        Ok(text) => text,
        Err(error) if error.kind() == std::io::ErrorKind::NotFound => String::new(),
        Err(error) => panic!("cannot read roster: {error}"),
    };
    let source = if previous.trim().is_empty() {
        include_str!("../../../godot/assets/career/roster.json")
    } else {
        &previous
    };
    let saved: serde_json::Value = serde_json::from_str(source).expect("valid previous roster");
    fs::write(&arguments[2], roster::json(&athletes, &saved)).expect("roster file");
    eprintln!("{} athletes ({} with a Nogipedia page, {} with a country read, {} with a style read from their fights) -> {}", athletes.len(), pages, flags, read, arguments[2]);
}

/// The page in the cache, fetched once (`wait` seconds after a request, a generic client name).
fn page(file: &Path, url: &str, wait: u64) -> String {
    if !file.exists() && !url.is_empty() {
        // ponytail: the system's curl does the HTTP; a Rust client is a TLS stack to build for one GET.
        let status = Command::new("curl").args(["-sL", "-m", "40", "-A", "Mozilla/5.0 roster-reader", "-o"]).arg(file).arg(url).status();
        if !status.map(|code| code.success()).unwrap_or(false) {
            eprintln!("could not read {url}");
        }
        thread::sleep(Duration::from_secs(wait));
    }
    String::from_utf8_lossy(&fs::read(file).unwrap_or_default()).into_owned()
}
