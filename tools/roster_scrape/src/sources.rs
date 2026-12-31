//! Readers of the three sources: the IBJJF ranking table, the BJJ Heroes list and athlete
//! page, and the FloGrappling list saved as text (the site refuses plain requests).
use crate::text::{between, fold, plain};

#[derive(Clone, Debug, PartialEq)]
pub struct Ranked {
    pub name: String,
    pub gym: String,
}

/// Rows of one IBJJF ranking page, in ranking order.
pub fn ibjjf_rows(page: &str) -> Vec<Ranked> {
    let mut rows = Vec::new();
    let mut at = 0;
    while let Some((cell, next)) = between(page, at, "<td class='name-academy'>", "</td>") {
        at = next;
        let name = between(cell, 0, "<div class='name'>", "</div>").map(|found| plain(found.0));
        let gym = between(cell, 0, "<div class='academy'>", "</div>").map(|found| plain(found.0));
        if let Some(name) = name.filter(|name| !name.is_empty()) {
            rows.push(Ranked { name, gym: gym.unwrap_or_default() });
        }
    }
    rows
}

/// Lines `division<TAB>rank<TAB>name<TAB>team` of the saved FloGrappling list, by division
/// in ranking order. The division is one of ours ("middle") or a limit in pounds ("185").
pub fn flo_rows(saved: &str) -> Vec<(String, Ranked)> {
    let mut lines: Vec<(String, u32, Ranked)> = saved
        .lines()
        .filter_map(|line| {
            let cells: Vec<&str> = line.split('\t').map(str::trim).collect();
            let rank = cells.get(1)?.parse().ok()?;
            let name = cells.get(2).filter(|name| !name.is_empty())?;
            let gym = cells.get(3).unwrap_or(&"").to_string();
            Some((cells[0].to_lowercase(), rank, Ranked { name: name.to_string(), gym }))
        })
        .collect();
    lines.sort_by_key(|line| line.1);
    lines.into_iter().map(|line| (line.0, line.2)).collect()
}

#[derive(Debug, PartialEq)]
pub struct Listed {
    pub page: u32,
    pub first: String,
    pub last: String,
    pub team: String,
}

/// Every athlete of the BJJ Heroes A-Z list.
pub fn heroes_list(page: &str) -> Vec<Listed> {
    page.split("<tr class=\"row-")
        .skip(1)
        .filter_map(|row| {
            let number = between(row, 0, "/?p=", "\"")?.0.parse().ok()?;
            let cell = |column: &str| between(row, 0, column, "</td>").map(|found| plain(found.0)).unwrap_or_default();
            Some(Listed { page: number, first: fold(&cell("column-1\">")), last: fold(&cell("column-2\">")), team: cell("column-4\">") })
        })
        .collect()
}

/// The list entry of a ranked name: same first name, and every word of the listed surname
/// among the words of the full name; the longest surname wins.
pub fn listed_for<'a>(list: &'a [Listed], full_name: &str) -> Option<&'a Listed> {
    let folded = fold(full_name);
    let words: Vec<&str> = folded.split(' ').collect();
    list.iter()
        .filter(|entry| !entry.last.is_empty() && words.first() == entry.first.split(' ').next().as_ref())
        .filter(|entry| entry.first.split(' ').all(|word| words.contains(&word)))
        .filter(|entry| entry.last.split(' ').all(|word| words[1..].contains(&word)))
        .max_by_key(|entry| entry.last.len())
}

#[derive(Debug, Default, PartialEq)]
pub struct Record {
    pub wins: u32,
    pub losses: u32,
    pub submissions: u32,
    pub favourite: String,
    /// Winning submissions by name, with how many.
    pub finishes: Vec<(String, u32)>,
}

/// The record block of a BJJ Heroes athlete page; None when the page has no record.
pub fn heroes_record(page: &str) -> Option<Record> {
    let wins = count_before(page, " WINS</em>")?;
    let cut = page.find(" LOSSES</em>").unwrap_or(page.len());
    let won = &page[..cut];
    let submissions = between(won, 0, "BY SUBMISSION</span>", "</span>")
        .and_then(|block| block.0.rsplit('>').next()?.trim().parse().ok())
        .unwrap_or(0);
    let mut finishes = Vec::new();
    let mut at = 0;
    while let Some((name, next)) = between(won, at, "class=\"text\">", "<") {
        at = next;
        if let Some((total, _)) = between(won, at, "class=\"totalvalue\">", "<") {
            finishes.push((name.trim().to_lowercase(), total.trim().parse().unwrap_or(0)));
        }
    }
    let favourite = between(page, 0, "Favorite Position/Technique:</strong>", "<").map(|found| plain(found.0)).unwrap_or_default();
    Some(Record { wins, losses: count_before(page, " LOSSES</em>").unwrap_or(0), submissions, favourite, finishes })
}

/// What a Nogipedia athlete page adds to a ranked name (operator 19/12/2026: "use a
/// nogipedia como uma especie de bjj heroes", nothing from its rankings).
#[derive(Debug, Default, PartialEq)]
pub struct Profile {
    /// Year of birth, 0 when the page has none.
    pub born: u32,
    /// (wins, losses) of the no-gi record, when the page states one.
    pub record: Option<(u32, u32)>,
    /// The flag of his nationality (the game's flags/<code>.svg), when the page states one
    /// the table knows.
    pub country: Option<&'static str>,
}

/// Nationalities as Nogipedia writes them, with the game's flag. One the table lacks is
/// reported and the athlete keeps a drawn flag.
const FLAGS: [(&str, &str); 36] = [
    ("United States", "us"), ("Brazilian", "br"), ("Honduras", "hn"), ("Saudi Arabia", "sa"), ("Colombia", "co"), ("Peru", "pe"),
    ("USA", "us"), ("Brazil", "br"), ("Australia", "au"), ("Canada", "ca"), ("Costa Rica", "cr"), ("England", "gb"), ("Scotland", "gb"), ("Wales", "gb"),
    ("United Kingdom", "gb"), ("Norway", "no"), ("Poland", "pl"), ("Russia", "ru"), ("South Africa", "za"), ("Japan", "jp"), ("Portugal", "pt"),
    ("Ireland", "ie"), ("Mexico", "mx"), ("France", "fr"), ("Sweden", "se"), ("Germany", "de"), ("Italy", "it"), ("Spain", "es"), ("New Zealand", "nz"),
    ("Argentina", "ar"), ("Finland", "fi"), ("Netherlands", "nl"), ("Denmark", "dk"), ("Philippines", "ph"), ("South Korea", "kr"), ("Ecuador", "ec"),
];

/// Where a BJJ Heroes biography says he was born: the first country its "was born ..."
/// sentence names. A birthplace, not a nationality: the Nogipedia page comes first.
/// Example: heroes_country("He was born on May 14, 1994, in Montreal, Canada, where") -> Some("ca")
pub fn heroes_country(page: &str) -> Option<&'static str> {
    let start = page.find("was born")?;
    let sentence: String = page[start..].chars().take(260).collect();
    FLAGS.iter().filter_map(|entry| sentence.find(entry.0).map(|at| (at, entry.1))).min().map(|found| found.1)
}

/// Example: flag_of("South Africa") -> Some("za")
pub fn flag_of(nationality: &str) -> Option<&'static str> {
    FLAGS.iter().find(|entry| entry.0.eq_ignore_ascii_case(nationality.trim())).map(|entry| entry.1)
}

/// The slug of the athlete page of a name, among the ones of the site map: same first and
/// last word, and no middle names that say it is somebody else (João Pedro Nicolite Rocha
/// was given the page of João Gabriel Rocha).
/// Example: nogipedia_slug(map, "Ana Maria Souza") -> Some("ana-souza")
pub fn nogipedia_slug(site_map: &str, full_name: &str) -> Option<String> {
    let folded = fold(full_name);
    let words: Vec<&str> = folded.split(' ').collect();
    let (first, last) = (words.first()?, words.last()?);
    let middle = |words: &[&str]| words.get(1..words.len().saturating_sub(1)).unwrap_or(&[]).iter().map(|word| word.to_string()).collect::<Vec<String>>();
    let mine = middle(&words);
    site_map.split("/athletes/").skip(1).map(|rest| rest.split(|letter: char| !(letter.is_ascii_alphanumeric() || letter == '-')).next().unwrap_or("")).find(|slug| {
        let parts: Vec<&str> = slug.split('-').collect();
        let theirs = middle(&parts);
        let same = mine.is_empty() || theirs.is_empty() || theirs.iter().any(|word| mine.contains(word));
        parts.len() > 1 && parts.first() == Some(first) && parts.last() == Some(last) && same
    }).map(str::to_string)
}

/// Birthday and record of a Nogipedia athlete page.
pub fn nogipedia_profile(page: &str) -> Profile {
    let born = between(page, 0, "Birthday", "Weight").and_then(|block| plain(block.0).split('-').next()?.trim().parse().ok()).unwrap_or(0);
    let record = between(page, 0, "Record: ", ".").and_then(|found| {
        let mut parts = found.0.split('-').map(|part| part.trim().parse::<u32>());
        Some((parts.next()?.ok()?, parts.next()?.ok()?))
    });
    let nationality = between(page, 0, "\"nationality\": \"", "\"").map(|found| found.0).unwrap_or("");
    if !nationality.is_empty() && flag_of(nationality).is_none() {
        eprintln!("no flag for the nationality {nationality:?}");
    }
    Profile { born, record, country: flag_of(nationality) }
}

fn count_before(page: &str, mark: &str) -> Option<u32> {
    let end = page.find(mark)?;
    let digits: String = page[..end].chars().rev().take_while(char::is_ascii_digit).collect();
    digits.chars().rev().collect::<String>().parse().ok()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn reads_the_ibjjf_table() {
        let page = "<tr><td class='position'>2</td><td class='name-academy'> <div class='name'><a href=\"/a\">Ana Maria Souza</a></div> <div class='academy'>Team &amp; Co</div> </td></tr>";
        assert_eq!(ibjjf_rows(page), vec![Ranked { name: "Ana Maria Souza".into(), gym: "Team & Co".into() }]);
    }

    #[test]
    fn matches_a_full_name_to_the_list() {
        let page = "<tr class=\"row-2\"><td class=\"column-1\"><a href=\"/?p=7\">Ana</a> </td><td class=\"column-2\"><a href=\"/?p=7\">Souza</a></td><td class=\"column-3\"></td><td class=\"column-4\">Team</td></tr><tr class=\"row-3\"><td class=\"column-1\"><a href=\"/?p=9\">Ana</a></td><td class=\"column-2\"><a href=\"/?p=9\">Lima</a></td><td class=\"column-4\"></td></tr>";
        let list = heroes_list(page);
        assert_eq!(list.len(), 2);
        assert_eq!(listed_for(&list, "Ana Maria Souza").map(|entry| entry.page), Some(7));
        assert_eq!(listed_for(&list, "Bia Souza"), None);
        let two = [Listed { page: 3, first: "ana clara".into(), last: "souza".into(), team: String::new() }];
        assert_eq!(listed_for(&two, "Ana Clara Souza").map(|entry| entry.page), Some(3), "two first names on the list");
        assert_eq!(listed_for(&two, "Ana Maria Souza"), None);
    }

    #[test]
    fn reads_a_record() {
        let page = "<em>46 WINS</em><span class=\"by_points\">BY SUBMISSION</span><br/><div><span class=\"per_no\">36</span><span class=\"text\">RNC</span><span class=\"totalvalue\">22</span><span class=\"text\">Kneebar</span><span class=\"totalvalue\">3</span><em>8 LOSSES</em><span class=\"text\">Armbar</span><span class=\"totalvalue\">1</span><strong>Favorite Position/Technique:</strong> Guard<br>";
        let record = heroes_record(page).unwrap();
        assert_eq!((record.wins, record.losses, record.submissions), (46, 8, 36));
        assert_eq!(record.finishes, vec![("rnc".to_string(), 22), ("kneebar".to_string(), 3)]);
        assert_eq!(record.favourite, "Guard");
        assert_eq!(heroes_record("<p>no record</p>"), None);
    }

    #[test]
    fn reads_a_nogipedia_page() {
        let map = "<loc>https://x/athletes/bia-lima</loc><loc>https://x/athletes/ana-souza</loc>";
        assert_eq!(nogipedia_slug(map, "Ana Maria Souza"), Some("ana-souza".to_string()));
        assert_eq!(nogipedia_slug(map, "Caio Reis"), None);
        let two = "<loc>https://x/athletes/rui-carlos-reis</loc>";
        assert_eq!(nogipedia_slug(two, "Rui Pedro Alves Reis"), None, "another middle name is another person");
        assert_eq!(nogipedia_slug(two, "Rui Reis"), Some("rui-carlos-reis".to_string()));
        assert_eq!(nogipedia_slug(two, "Rui Carlos Alves Reis"), Some("rui-carlos-reis".to_string()));
        let page = "\"description\": \"Ana competes. Record: 59-13-2.\" <div><strong>Birthday</strong></div><div>1998-01-24</div><div><strong>Weight</strong></div>";
        assert_eq!(nogipedia_profile(page), Profile { born: 1998, record: Some((59, 13)), country: None });
        assert_eq!(nogipedia_profile("\"nationality\": \"South Africa\",").country, Some("za"));
        assert_eq!((flag_of("usa"), flag_of("Atlantis")), (Some("us"), None));
        assert_eq!(heroes_country("He was born on May 18, 1994, in Honduras, but relocated to La Habra, California, USA, in 1998"), Some("hn"));
        assert_eq!(heroes_country("was born in a city of the Brazilian state of São Paulo"), Some("br"));
        assert_eq!(heroes_country("his talent was born from his early days in the sport"), None);
        assert_eq!(nogipedia_profile("<p>nothing</p>"), Profile::default());
    }

    #[test]
    fn reads_the_saved_flo_list() {
        let rows = flo_rows("185\t2\tBia Lima\tTeam B\nmiddle\t1\tAna Souza\tTeam A\nbroken line\n");
        assert_eq!(rows[0], ("middle".to_string(), Ranked { name: "Ana Souza".into(), gym: "Team A".into() }));
        assert_eq!(rows.len(), 2);
    }
}
