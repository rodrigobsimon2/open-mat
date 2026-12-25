//! cargo run --manifest-path tools/roster_scrape/Cargo.toml -- --missing [--offline] [--inbox DIR]
//! Only look up athletes without CAF settings. Nothing here changes the game's roster.
use crate::text::{between, fold, plain};
use serde_json::Value;
use std::collections::{HashMap, HashSet};
use std::fs;
use std::io::{self, Write};
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::time::{Duration, Instant};

const CACHE: &str = "analysis/cache/roster";
const SILHOUETTE: &str = "97e022f19307a70c8ab4f649cf6c793dfa717f5b181facf024cec33f13084b8c";
// Direct links from reviewed search results. Never follow redirects.
const HOSTS: &[&str] = &[
    "ibjjf.com",
    "adcombat.com",
    "alpha.uscreencdn.com",
    "api.ibjjfdb.com",
    "bjjcampfinder.com",
    "bjjfanatics.com",
    "cdn.prod.website-files.com",
    "cdn.shopify.com",
    "d2779tscntxxsw.cloudfront.net",
    "eu.tatamifightwear.com",
    "goldbjj.com",
    "images.squarespace-cdn.com",
    "img.submeta.io",
    "kingz.com",
    "memmo-live-attachments-live.imgix.net",
    "s2-extra.glbimg.com",
    "s2-ge.glbimg.com",
    "staticg.sportskeeda.com",
    "vfcomunica.com",
    "vhx.imgix.net",
    "www.bjjheroes.com",
    "www.elitesports.com",
    "www.forcamethod.com",
    "www.graciemag.com",
    "www.kingz.com",
    "www.pgf.world",
    "www.sjc.sp.gov.br",
    "www.ufc.com",
    "www.venum.com",
];

fn digest(data: &[u8]) -> io::Result<String> {
    let mut command = if cfg!(target_os = "macos") {
        let mut c = Command::new("shasum");
        c.args(["-a", "256"]);
        c
    } else {
        Command::new("sha256sum")
    };
    let mut child = command
        .stdin(Stdio::piped())
        .stdout(Stdio::piped())
        .spawn()?;
    child.stdin.take().unwrap().write_all(data)?;
    let out = child.wait_with_output()?;
    if !out.status.success() {
        return Err(io::Error::other("checksum failed"));
    }
    Ok(String::from_utf8_lossy(&out.stdout)[..64].to_owned())
}

fn host(url: &str) -> Option<&str> {
    let (domain, _) = url.strip_prefix("https://")?.split_once('/')?;
    HOSTS.contains(&domain).then_some(domain)
}

#[derive(Default)]
struct Client {
    offline: bool,
    blocked: HashSet<String>,
    ready: HashMap<String, Instant>,
}

impl Client {
    fn get(&mut self, url: &str, path: &Path) -> io::Result<Vec<u8>> {
        let Some(domain) = host(url) else {
            return Ok(vec![]);
        };
        if path.is_file() {
            return fs::read(path);
        }
        if self.offline || self.blocked.contains(domain) {
            return Ok(vec![]);
        }
        if let Some(next) = self.ready.get(domain) {
            std::thread::sleep(next.saturating_duration_since(Instant::now()));
        }
        let mut out = Command::new("curl")
            .args([
                "-q",
                "-gsS",
                "--max-time",
                "20",
                "--max-filesize",
                "4000000",
                "-A",
                "OpenMat-roster-reader",
                "-w",
                "%{http_code}",
                url,
            ])
            .output()?;
        self.ready
            .insert(domain.to_string(), Instant::now() + Duration::from_secs(1));
        let status = out.stdout.split_off(out.stdout.len().saturating_sub(3));
        if matches!(status.as_slice(), b"401" | b"403" | b"429") {
            self.blocked.insert(domain.to_owned());
        }
        if !out.status.success() || status != b"200" {
            return Ok(vec![]);
        }
        if domain != "ibjjf.com" && extension(&out.stdout).is_none() {
            return Ok(vec![]);
        }
        fs::create_dir_all(path.parent().unwrap())?;
        fs::write(path, &out.stdout)?;
        Ok(out.stdout)
    }
}

fn extension(data: &[u8]) -> Option<&'static str> {
    if data.starts_with(b"\xff\xd8") {
        Some("jpg")
    } else if data.starts_with(b"\x89PNG\r\n\x1a\n") {
        Some("png")
    } else if data.starts_with(b"RIFF") && data.get(8..12) == Some(b"WEBP") {
        Some("webp")
    } else {
        None
    }
}

fn clean(text: &str) -> String {
    fold(text).replace(' ', "")
}
fn short(name: &str) -> String {
    let mut parts = name.split_whitespace();
    let first = parts.next().unwrap_or_default();
    clean(&format!(
        "{}{}",
        first,
        parts.next_back().unwrap_or_default()
    ))
}

#[derive(Debug, PartialEq, Eq, Hash)]
struct Profile {
    slug: String,
    name: String,
    gym: String,
}

fn profiles(page: &str) -> impl Iterator<Item = Profile> + '_ {
    page.split("<td class='name-academy'>")
        .skip(1)
        .filter_map(|chunk| {
            let cell = chunk.split_once("</td>")?.0;
            let (slug, end) = between(cell, 0, "href=\"/athletes/", "\"")?;
            if slug.is_empty()
                || !slug
                    .bytes()
                    .all(|b| b.is_ascii_alphanumeric() || b == b'-' || b == b'_')
            {
                return None;
            }
            let name = plain(between(cell, end, ">", "</a>")?.0).replace("&#39;", "'");
            let gym = plain(between(cell, end, "<div class='academy'>", "</div>")?.0);
            Some(Profile {
                slug: slug.to_owned(),
                name,
                gym,
            })
        })
}

fn matched<'a>(rows: &'a HashSet<Profile>, name: &str, gym: &str) -> Option<&'a Profile> {
    let gym = clean(gym);
    let mut found = rows.iter().filter(|p| {
        let team = clean(&p.gym);
        !gym.is_empty()
            && short(&p.name) == short(name)
            && (name.split_whitespace().count() == 2 || clean(name) == clean(&p.name))
            && (team == gym || (gym.len() >= 5 && team.starts_with(&gym)))
    });
    let one = found.next()?;
    found.next().is_none().then_some(one)
}

fn photo_id(page: &str) -> Option<&str> {
    let ids: HashSet<_> = page
        .split("https://api.ibjjfdb.com/Athletes/")
        .skip(1)
        .filter_map(|chunk| chunk.split_once("/RankingPhoto").map(|(id, _)| id))
        .filter(|id| !id.is_empty() && id.bytes().all(|b| b.is_ascii_digit()))
        .collect();
    if ids.len() == 1 {
        ids.into_iter().next()
    } else {
        None
    }
}

fn encode(s: &str) -> String {
    let mut out = String::new();
    for b in s.bytes() {
        match b {
            b' ' => out.push('+'),
            b'-' | b'_' | b'.' | b'~' => out.push(b as char),
            _ if b.is_ascii_alphanumeric() => out.push(b as char),
            _ => out.push_str(&format!("%{b:02X}")),
        }
    }
    out
}

fn csv_cell(s: &str) -> String {
    if s.contains([';', '"', '\r', '\n']) {
        format!("\"{}\"", s.replace('"', "\"\""))
    } else {
        s.to_owned()
    }
}

fn read_optional(path: &Path) -> io::Result<String> {
    match fs::read_to_string(path) {
        Err(e) if e.kind() == io::ErrorKind::NotFound => Ok(String::new()),
        other => other,
    }
}

pub fn run(args: &[String]) -> io::Result<()> {
    let root = Path::new(CACHE);
    let mut client = Client::default();
    let mut inbox = None;
    let mut args = args.iter();
    while let Some(arg) = args.next() {
        match arg.as_str() {
            "--offline" => client.offline = true,
            "--inbox" => {
                inbox = Some(PathBuf::from(
                    args.next()
                        .ok_or_else(|| io::Error::other("missing inbox path"))?,
                ))
            }
            _ => return Err(io::Error::other("expected --offline or --inbox DIR")),
        }
    }
    let roster: Value = serde_json::from_slice(&fs::read("godot/assets/career/roster.json")?)?;
    let folder = root.join("photos/extra");
    fs::create_dir_all(&folder)?;
    let mut rows = HashSet::new();
    for entry in fs::read_dir(root)? {
        let path = entry?.path();
        if path
            .file_name()
            .unwrap()
            .to_string_lossy()
            .starts_with("ibjjf_")
            && path.extension().is_some_and(|s| s == "html")
        {
            rows.extend(profiles(&fs::read_to_string(path)?));
        }
    }
    let mut seen: HashSet<String> = read_optional(&root.join("rejected.sha256"))?
        .lines()
        .map(String::from)
        .collect();
    seen.insert(SILHOUETTE.into());
    for site in ["heroes", "nogipedia"] {
        let dir = root.join("photos").join(site);
        if dir.is_dir() {
            for file in fs::read_dir(dir)? {
                let path = file?.path();
                if path.is_file() {
                    seen.insert(digest(&fs::read(path)?)?);
                }
            }
        }
    }
    // Optional local table of public search results: id, display name, source page, direct image URL.
    let hits = read_optional(&root.join("search.tsv"))?;
    let fits = read_optional(&root.join("fits.json"))?;
    let fits: Value = if fits.is_empty() {
        Value::Null
    } else {
        serde_json::from_str(&fits)?
    };
    let mut extra = String::new();
    let mut csv = String::from(
        "\u{feff}ID;Nome;Nome no ranking;Academia;Categoria;Salvar como;Busca;Fonte\r\n",
    );
    let mut ready = 0;
    let mut missing = 0;
    for athlete in roster["athletes"].as_array().expect("roster athletes") {
        if athlete["look"].is_object() {
            continue;
        }
        let id = athlete["id"].as_str().unwrap();
        let name = athlete["name"].as_str().unwrap();
        let gym = athlete["gym"].as_str().unwrap();
        let division = athlete["division"].as_str().unwrap();
        let mut files = Vec::new();
        if let Some(dir) = &inbox {
            for ext in ["jpg", "jpeg", "png", "webp"] {
                let path = dir.join(format!("{id}.{ext}"));
                if path.is_file() && path.metadata()?.len() <= 12000000 {
                    files.push((fs::read(path)?, "Cowork".to_owned()));
                }
            }
        }
        let mut full = name;
        if let Some(profile) = matched(&rows, name, gym) {
            full = &profile.name;
            let url = format!("https://ibjjf.com/athletes/{}", profile.slug);
            let page = client.get(&url, &root.join(format!("ibjjf/{}.html", profile.slug)))?;
            if let Some(number) = photo_id(&String::from_utf8_lossy(&page)) {
                let image = format!("https://api.ibjjfdb.com/Athletes/{number}/RankingPhoto");
                files.push((
                    client.get(&image, &root.join(format!("photos/ibjjf/{number}.jpg")))?,
                    url,
                ));
            }
        }
        for line in hits.lines() {
            let fields: Vec<_> = line.split('\t').collect();
            let [key, who, page, url] = fields.as_slice() else {
                continue;
            };
            if *key != id || *who != name || !page.starts_with("https://") || host(url).is_none() {
                continue;
            }
            let key = digest(url.as_bytes())?;
            let path = root.join(format!("photos/search/{}.img", &key[..24]));
            files.push((client.get(url, &path)?, page.to_string()));
        }
        let mut accepted = false;
        let mut pending = String::new();
        for (data, page) in files {
            let Some(ext) = extension(&data) else {
                continue;
            };
            let hash = digest(&data)?;
            if !seen.insert(hash.clone()) {
                continue;
            }
            let file = format!("{id}_{}.{ext}", &hash[..12]);
            let path = folder.join(&file);
            if !path.exists() {
                fs::write(path, data)?;
            }
            let relative = format!("photos/extra/{file}");
            if let Some(row) = fits[id]
                .as_array()
                .into_iter()
                .flatten()
                .find(|r| r["photo"] == relative)
            {
                if row["reason"] != "" {
                    continue;
                }
                accepted = true;
                extra.push_str(&format!("{id}\t{name}\t{file}\t{page}\n"));
                break;
            }
            pending.push_str(&format!("{id}\t{name}\t{file}\t{page}\n"));
        }
        if accepted {
            ready += 1;
            continue;
        }
        extra.push_str(&pending);
        missing += 1;
        let query = encode(&format!("\"{full}\" BJJ jiu jitsu {gym}"));
        let link = format!("https://www.google.com/search?tbm=isch&q={query}");
        csv.push_str(
            &[
                id,
                name,
                full,
                gym,
                division,
                &format!("{id}.jpg"),
                &link,
                "",
            ]
            .map(csv_cell)
            .join(";"),
        );
        csv.push_str("\r\n");
    }
    fs::write(root.join("extra.tsv"), extra)?;
    fs::write(root.join("open-mat-faltantes.csv"), csv)?;
    println!("{ready} for review, {missing} missing");
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn match_requires_one_name_and_academy() {
        let page="<td class='name-academy'><div class='name'><a href=\"/athletes/joao\">João Lucas Lima</a></div><div class='academy'>Academia Azul JJ</div></td>";
        let mut rows: HashSet<_> = profiles(page).collect();
        assert_eq!(
            matched(&rows, "Joao Lima", "Academia Azul").unwrap().slug,
            "joao"
        );
        assert!(matched(&rows, "Joao Lima", "Outra Academia").is_none());
        rows.extend(profiles(&page.replace("/joao", "/joao2")));
        assert!(matched(&rows, "Joao Lima", "Academia Azul").is_none());
    }

    #[test]
    fn only_explicit_public_photo_ids() {
        let url = "https://api.ibjjfdb.com/Athletes/321/RankingPhoto";
        assert_eq!(photo_id(url), Some("321"));
        assert_eq!(photo_id(&url.replace("321", "../")), None);
        assert_eq!(
            photo_id(&format!("{url} {}", url.replace("321", "11"))),
            None
        );
        assert!(host("https://ibjjf.com@other.example/image.jpg").is_none());
        assert!(host("http://ibjjf.com/image.jpg").is_none());
        assert!(extension(b"<html>").is_none());
        assert_eq!(encode("João Lima"), "Jo%C3%A3o+Lima");
    }
}

// Source captions can contain quoted semicolons. Only the first six columns
// are used, but parse quotes so a separator in a URL cannot change confidence.
fn fields(line: &str) -> Vec<String> {
    let mut out = vec![String::new()];
    let mut quoted = false;
    let mut chars = line.chars().peekable();
    while let Some(c) = chars.next() {
        match c {
            '"' if quoted && chars.peek() == Some(&'"') => {
                chars.next();
                out.last_mut().unwrap().push('"');
            }
            '"' => quoted = !quoted,
            ';' if !quoted => out.push(String::new()),
            _ => out.last_mut().unwrap().push(c),
        }
    }
    out
}

pub fn import(folder: &Path) -> io::Result<()> {
    let root = Path::new(CACHE);
    let roster: Value = serde_json::from_slice(&fs::read("godot/assets/career/roster.json")?)?;
    let targets = fs::read_to_string(folder.join("open-mat-faltantes.csv"))?;
    let sources = fs::read_to_string(folder.join("fotos-fontes.csv"))?;
    let mut ids = HashMap::new();
    for line in targets.lines().skip(1) {
        let cols = fields(line);
        if let [id, name, full, ..] = cols.as_slice() {
            if roster["athletes"]
                .as_array()
                .unwrap()
                .iter()
                .any(|a| a["id"] == *id && a["name"] == *name)
            {
                ids.insert(id.clone(), clean(full));
            }
        }
    }
    let dest = root.join("photos/inbox");
    fs::create_dir_all(&dest)?;
    let mut manifest = String::new();
    let mut used = HashSet::new();
    for line in sources.lines().skip(1) {
        let cols = fields(line);
        let [id, full, file, source, _, confidence, ..] = cols.as_slice() else {
            return Err(io::Error::other("invalid source row"));
        };
        if file.is_empty() {
            continue;
        }
        if ids.get(id) != Some(&clean(full)) || !valid_photo(id, file) || !used.insert(file.clone())
        {
            return Err(io::Error::other(format!("check {id} {full} {file}")));
        }
        let path = folder.join("open-mat-fotos/fotos").join(file);
        if path.metadata()?.len() > 12000000 {
            return Err(io::Error::other("oversize image"));
        }
        let bytes = fs::read(path)?;
        if extension(&bytes).is_none() {
            return Err(io::Error::other(file.clone()));
        }
        fs::write(dest.join(file), bytes)?;
        manifest.push_str(&format!("{id}\t{file}\t{confidence}\t{source}\n"));
    }
    fs::write(root.join("inbox.tsv"), manifest)?;
    println!("{} photos, {} target IDs", used.len(), ids.len());
    Ok(())
}

fn valid_photo(id: &str, file: &str) -> bool {
    let Some(rest) = file.strip_prefix(id).and_then(|f| f.strip_suffix(".jpg")) else {
        return false;
    };
    rest.is_empty()
        || rest
            .strip_prefix('_')
            .is_some_and(|n| !n.is_empty() && n.bytes().all(|b| b.is_ascii_digit()))
}

#[test]
fn numbered_photos() {
    assert!(valid_photo("a_01", "a_01_2.jpg"));
    assert!(!valid_photo("a_01", "a_011.jpg"));
    assert!(!valid_photo("a_01", "a_01_../x.jpg"));
    assert_eq!(fields("id;\"a;b\";x"), ["id", "a;b", "x"]);
}
