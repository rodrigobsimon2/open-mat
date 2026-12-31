//! Reads the public no-gi rankings and writes Open Mat's career roster.
//!
//!     cargo run --release --manifest-path tools/roster_scrape/Cargo.toml -- \
//!         analysis/cache/roster godot/assets/career/roster.json
//!
//! Pages already in the cache folder are not asked for again. FloGrappling refuses plain
//! requests (HTTP 406): its list comes from `<cache>/flo.tsv`, saved by hand, when present.
mod given;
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
    let mut taken = HashSet::from([roster::HELD_NAME.to_string()]);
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
        let mut ibjjf = roster::placed_instead(division.0, ibjjf);
        let theirs: Vec<sources::Ranked> = flo.iter().filter(|row| roster::division_of(&row.0) == Some(index)).map(|row| row.1.clone()).collect();
        // One person, one division: who is on a lighter division's list already stays there
        // (the two rankings do not always agree on the weight).
        // Who the operator asked for by name comes in once, as an extra.
        let asked_for = |row: &sources::Ranked| roster::EXTRAS.iter().any(|extra| roster::person_key(extra.1) == roster::person_key(&row.name));
        ibjjf.retain(|row| !asked_for(row));
        let theirs: Vec<sources::Ranked> = theirs.into_iter().filter(|row| !asked_for(row)).collect();
        ibjjf.retain(|row| roster::is_alias(&row.name) || !placed.contains(&roster::person_key(&row.name)));
        let theirs: Vec<sources::Ranked> = theirs.into_iter().filter(|row| roster::is_alias(&row.name) || !placed.contains(&roster::person_key(&row.name))).collect();
        let ranked = roster::merged(division.0, &ibjjf, &theirs);
        placed.extend(ranked.iter().map(|row| roster::person_key(&row.name)));
        let ranked = given::with_given(division.0, ranked);
        placed.extend(ranked.iter().map(|row| roster::person_key(&row.name)));
        eprintln!("{}: {} from the IBJJF, {} from FloGrappling, {} kept", division.1, ibjjf.len(), theirs.len(), ranked.len());
        let extras: Vec<&(&str, &str, &str, &str, u32, usize, &str)> = roster::EXTRAS.iter().filter(|row| row.0 == division.0 && !placed.contains(&roster::person_key(row.1))).collect();
        let asked: Vec<sources::Ranked> = extras.iter().map(|row| sources::Ranked { name: row.1.to_string(), gym: row.2.to_string() }).collect();
        placed.extend(asked.iter().map(|row| roster::person_key(&row.name)));
        for rank in (0..roster::PER_DIVISION).chain(roster::EXTRA_RANK..roster::EXTRA_RANK + asked.len()) {
            let extra = rank.checked_sub(roster::EXTRA_RANK).map(|at| extras[at]);
            if extra.is_some_and(|row| roster::has_left(row.1)) {
                continue;
            }
            let entry: Option<&sources::Ranked> = match extra {
                Some(_) => asked.get(rank - roster::EXTRA_RANK),
                None => ranked.get(rank),
            };
            let given = entry.and_then(|entry| given::place_of(division.0, &entry.name));
            let hero_name = |entry: &sources::Ranked| extra.map(|row| row.6).or(given.map(|row| row.listed_as)).filter(|name| !name.is_empty()).unwrap_or(&entry.name).to_string();
            let slug_of = |entry: &sources::Ranked| sources::nogipedia_slug(&site_map, &entry.name).or_else(|| sources::nogipedia_slug(&site_map, &hero_name(entry)));
            // His page number on BJJ Heroes.
            let hero = entry.and_then(|entry| {
                let instead = roster::INSTEAD.iter().find(|row| row.0 == division.0 && row.2 == entry.name).map(|row| row.4);
                instead.or_else(|| roster::page_of(&entry.name)).or_else(|| sources::listed_for(&list, &hero_name(entry)).map(|found| found.page))
            });
            let record = hero.and_then(|hero| sources::heroes_record(&page(&cache.join(format!("heroes/{hero}.html")), &format!("{HEROES}?p={hero}"), 1)));
            let mut fights = hero.map(|hero| style::heroes_fights(&page(&cache.join(format!("heroes/{hero}.html")), "", 0))).unwrap_or_default();
            // Both pages list the same bouts: the longer history is read, never the two added.
            if let Some(slug) = entry.and_then(|entry| slug_of(entry)) {
                let theirs = style::nogipedia_fights(&page(&cache.join(format!("nogipedia/{slug}.html")), "", 0));
                if theirs.len() > fights.len() {
                    fights = theirs;
                }
            }
            read += (fights.len() >= 8) as u32;
            let mut profile = entry
                .and_then(|entry| slug_of(entry))
                .map(|slug| sources::nogipedia_profile(&page(&cache.join(format!("nogipedia/{slug}.html")), &format!("{NOGIPEDIA}athletes/{slug}"), 10)))
                .unwrap_or_default();
            pages += (profile != sources::Profile::default()) as u32;
            // No nationality on Nogipedia: where the BJJ Heroes biography says he was born.
            if let Some(hero) = hero {
                profile.country = profile.country.or_else(|| sources::heroes_country(&page(&cache.join(format!("heroes/{hero}.html")), "", 0)));
            }
            if let Some(row) = extra {
                profile.country = profile.country.or(Some(row.3));
                // Nogipedia gave one of them 2022: a year that makes a child is not a birthday.
                profile.born = if (1970..=2010).contains(&profile.born) { profile.born } else { row.4 };
            }
            if let Some(row) = given {
                profile.country = profile.country.or(Some(row.country));
                profile.born = if profile.born > 0 { profile.born } else { row.born };
            }
            flags += profile.country.is_some() as u32;
            let flo_rank = entry.and_then(|entry| theirs.iter().position(|row| roster::person_key(&row.name) == roster::person_key(&entry.name)));
            let one = roster::athlete(index, rank, flo_rank, entry.map(|entry| (entry, record.as_ref())), &profile, &fights, &mut taken);
            athletes.push(roster::titled(match extra {
                Some(row) => roster::rated(one, row.5),
                None => one,
            }));
            if let Some(entry) = entry {
                let id = &athletes.last().unwrap().id;
                if let Some(slug) = slug_of(entry) {
                    photos.push_str(&format!("{id}\tnogipedia/{slug}.html\n"));
                }
                if let Some(hero) = hero {
                    photos.push_str(&format!("{id}\theroes/{hero}.html\n"));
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
