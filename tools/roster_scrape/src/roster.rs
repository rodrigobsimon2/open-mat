//! From the ranked names to the game's roster: who enters, under which name, and the style,
//! record and rating of each one.
use crate::sources::{Profile, Ranked, Record};
use crate::style::{self, Fight, Style};
use crate::text::{fold, quoted, stable};
use std::collections::HashSet;

pub const PER_DIVISION: usize = 15;
/// (IBJJF filter, the game's division name, weight limit in kg; the last has none).
pub const DIVISIONS: [(&str, &str, f32); 9] = [
    ("rooster", "ROOSTER", 57.5),
    ("lightfeather", "LIGHT FEATHER", 64.0),
    ("feather", "FEATHER", 70.0),
    ("light", "LIGHT", 76.0),
    ("middle", "MIDDLE", 82.3),
    ("mediumheavy", "MEDIUM HEAVY", 88.3),
    ("heavy", "HEAVY", 94.3),
    ("superheavy", "SUPER HEAVY", 100.5),
    ("ultraheavy", "ULTRA HEAVY", 112.0),
];
const LATIN: [&str; 24] = [
    "Tavares", "Duarte", "Moraes", "Ferreira", "Rocha", "Vidal", "Ramos", "Bittar", "Arruda", "Mendes", "Almeida", "Queiroz",
    "Salgado", "Pacheco", "Nogueira", "Barreto", "Fontes", "Leal", "Sampaio", "Teles", "Coutinho", "Brandao", "Paiva", "Lacerda",
];
const OTHER: [&str; 24] = [
    "Cole", "Miller", "Brennan", "Marsh", "Harlan", "Rowley", "Brooks", "Novak", "Lindqvist", "Petrov", "Haddad", "Okafor",
    "Sato", "Ishii", "Kowalski", "Whitlock", "Farrow", "Dalton", "Mercer", "Hale", "Keane", "Stroud", "Voss", "Lund",
];
const FIRST: [&str; 16] = [
    "Marcos", "Ryan", "Kenji", "Dmitri", "Luca", "Theo", "Diego", "Jonas", "Malik", "Hugo", "Andre", "Caio", "Felipe", "Owen", "Elias", "Sami",
];
const GYMS: [&str; 12] = [
    "BTT", "Atos HQ", "Checkmat", "10th Planet", "AOJ", "B-Team", "Unity", "Fight Sports", "Six Blades", "Gracie Barra", "Alliance", "New Wave",
];
/// The career's first year (CareerState.START_YEAR).
const FIRST_SEASON: u32 = 2026;
const STYLES: [&str; 5] = ["guard_player", "pressure_passer", "leg_locker", "wrestler", "judoka"];
const COUNTRIES: [&str; 10] = ["br", "br", "br", "br", "br", "us", "us", "us", "gb", "jp"];

/// FloGrappling's nine no-gi classes in pounds (300 = no limit), lightest first: the same
/// count as the IBJJF's, so each one feeds the division of the same place.
const FLO_POUNDS: [&str; 9] = ["125", "135", "145", "155", "170", "185", "205", "220", "300"];

/// The division of a FloGrappling label: one of ours by name, or its class in pounds.
/// Example: division_of("185") -> Some(5)
pub fn division_of(label: &str) -> Option<usize> {
    let name = label.replace([' ', '-', '_'], "");
    DIVISIONS.iter().position(|division| division.0 == name).or_else(|| FLO_POUNDS.iter().position(|pounds| *pounds == name.trim_end_matches("lbs")))
}

/// Two rankings as one list: first of each, second of each and so on, each person once.
pub fn merged(ibjjf: &[Ranked], flo: &[Ranked]) -> Vec<Ranked> {
    let mut seen = HashSet::new();
    let mut out = Vec::new();
    for rank in 0..ibjjf.len().max(flo.len()) {
        for entry in [ibjjf.get(rank), flo.get(rank)].into_iter().flatten() {
            if seen.insert(person_key(&entry.name)) {
                out.push(entry.clone());
            }
        }
    }
    out.truncate(PER_DIVISION);
    out
}

/// First and last word of the name: "Ana Maria Souza" and "Ana Souza" are one person.
pub fn person_key(name: &str) -> String {
    let folded = fold(name);
    let words: Vec<&str> = folded.split(' ').filter(|word| !word.is_empty()).collect();
    format!("{} {}", words.first().unwrap_or(&""), words.last().unwrap_or(&""))
}

/// A ranked athlete's name in the game: his own, as the ranking writes it (operator
/// 25/12/2026, after the plan that reverses "sem lutadores reais": "agora você consegue
/// seguir com os nomes e nacionalidade"). Two of the same name: the second keeps his
/// middle names, else a number.
pub fn real_name(real: &str, taken: &mut HashSet<String>) -> String {
    let words: Vec<&str> = real.split_whitespace().collect();
    let short = if words.len() > 2 { format!("{} {}", words[0], words[words.len() - 1]) } else { words.join(" ") };
    for name in [short.clone(), words.join(" ")] {
        if taken.insert(name.clone()) {
            return name;
        }
    }
    let numbered = format!("{short} {}", taken.len());
    taken.insert(numbered.clone());
    numbered
}

/// An invented name, for the generated athlete who fills a division the rankings left
/// short: the first name stays and the surname is another one (it was every athlete's name
/// from 19/12/2026 to 25/12/2026: "mude os nomes, não precisa ser por completo").
pub fn game_name(real: &str, taken: &mut HashSet<String>) -> String {
    let words: Vec<&str> = real.split_whitespace().collect();
    let last = fold(words.last().unwrap_or(&""));
    let pool = if last.ends_with(['a', 'o', 's', 'z', 'e']) { &LATIN } else { &OTHER };
    let real_words: Vec<String> = words.iter().map(|word| fold(word)).collect();
    for step in 0..pool.len() as u64 {
        let surname = pool[((stable(real) + step) % pool.len() as u64) as usize];
        let name = format!("{} {}", words.first().unwrap_or(&"Atleta"), surname);
        if !real_words.contains(&fold(surname)) && taken.insert(name.clone()) {
            return name;
        }
    }
    let fallback = format!("{} {}", words.first().unwrap_or(&"Atleta"), OTHER[(stable(real) % 24) as usize]);
    taken.insert(fallback.clone());
    fallback
}

/// The game's archetype from how he wins: leg locks first, then the favourite position
/// written on his page, then the kind of submission, else a draw by name.
pub fn archetype(record: Option<&Record>, name: &str) -> &'static str {
    // No record to read: a draw with the mix the game already used for IBJJF brackets.
    let draw = stable(name) % 100;
    let fallback = STYLES[[25, 47, 65, 90, 100].iter().position(|edge| draw < *edge).unwrap_or(0)];
    let Some(record) = record else { return fallback };
    let total: u32 = record.finishes.iter().map(|finish| finish.1).sum();
    let share = |words: &[&str]| -> f32 {
        let hits: u32 = record.finishes.iter().filter(|finish| words.iter().any(|word| finish.0.contains(word))).map(|finish| finish.1).sum();
        hits as f32 / total.max(1) as f32
    };
    if total >= 6 && share(&["heel", "knee", "toe", "ankle", "foot", "calf", "leg", "estima", "aoki"]) >= 0.45 {
        return "leg_locker";
    }
    let favourite = record.favourite.to_lowercase();
    let says = |words: &[&str]| words.iter().any(|word| favourite.contains(word));
    if says(&["wrest", "takedown", "single leg", "double leg"]) {
        return "wrestler";
    }
    if says(&["judo", "throw"]) {
        return "judoka";
    }
    if says(&["pass", "pressure", "top"]) {
        return "pressure_passer";
    }
    if says(&["guard", "berimbolo", "triangle", "de la riva", "bottom"]) {
        return "guard_player";
    }
    if says(&["guillotine", "front head", "darce", "clinch"]) || (total >= 4 && share(&["guillotine", "darce", "anaconda", "ezekiel"]) >= 0.3) {
        return "wrestler";
    }
    if total >= 4 && share(&["triangle", "armbar", "omoplata"]) >= 0.4 {
        return "guard_player";
    }
    if total >= 4 && share(&["rnc", "rear naked", "back", "bow and arrow", "katagatame", "arm triangle"]) >= 0.4 {
        return "pressure_passer";
    }
    fallback
}

pub struct Athlete {
    pub id: String,
    pub name: String,
    pub gym: String,
    pub division: &'static str,
    pub weight_kg: f32,
    pub archetype: &'static str,
    pub overall: u32,
    pub wins: u32,
    pub losses: u32,
    pub submissions: u32,
    pub country: &'static str,
    /// Year of birth: the page's, else drawn for an age of 22 to 34 in the first season.
    pub born: u32,
    pub style: Style,
    pub ibjjf_base: u32,
    pub flo_base: u32,
}

/// The athlete at `rank` (0 = first) of a division. `source` is None for a generated one,
/// who fills a division the rankings left short. `flo_rank` is his place on FloGrappling's
/// own list (None = not on it: he starts behind those who are). `profile` is his Nogipedia
/// page, whose record comes before the BJJ Heroes one.
pub fn athlete(division: usize, rank: usize, flo_rank: Option<usize>, source: Option<(&Ranked, Option<&Record>)>, profile: &Profile, fights: &[Fight], taken: &mut HashSet<String>) -> Athlete {
    let (filter, title, limit) = DIVISIONS[division];
    let seed = format!("{filter}/{rank}");
    let roll = |salt: &str, span: u64| stable(&format!("{seed}/{salt}")) % span;
    let (name, gym, record) = match source {
        Some((ranked, record)) => (game_name(&ranked.name, taken), ranked.gym.clone(), record),
        None => (game_name(&format!("{} {}", FIRST[roll("first", 16) as usize], LATIN[roll("last", 24) as usize]), taken), GYMS[roll("gym", 12) as usize].to_string(), None),
    };
    // Calibration: first of a division 86, fifteenth 62; a ranked record when the page has
    // none grows with the place.
    let known: Option<(u32, u32)> = profile.record.or(record.map(|found| (found.wins, found.losses)));
    let wins = known.map(|found| found.0).unwrap_or(48 - 2 * rank as u32 + roll("wins", 12) as u32);
    let floor = if division == DIVISIONS.len() - 1 { 101.0 } else { limit * 0.965 };
    // The submissions of the fight history, when the record block has none.
    let from_fights = Record { finishes: fights.iter().filter(|fight| fight.won == Some(true) && style::family(&fight.method).is_some()).map(|fight| (fight.method.clone(), 1)).collect(), ..Default::default() };
    let told = match record {
        Some(found) if !found.finishes.is_empty() || !found.favourite.is_empty() => Some(found),
        _ if !from_fights.finishes.is_empty() => Some(&from_fights),
        other => other,
    };
    // The draws below keep the invented name as their seed, so that bringing the real
    // names (25/12/2026) moved nobody's style.
    let kind = archetype(told, &name);
    let name = source.map(|found| real_name(&found.0.name, taken)).unwrap_or(name);
    let mut style = style::read(fights, &seed, FIRST_SEASON).unwrap_or_else(|| style::drawn(kind, &seed));
    (style.tendencies, style.trust) = style::tendencies(fights, &seed, FIRST_SEASON, flo_rank.is_some());
    Athlete {
        id: format!("{filter}_{:02}", rank + 1),
        archetype: kind,
        name,
        gym,
        division: title,
        weight_kg: ((floor + (limit - floor) * roll("kg", 100) as f32 / 100.0) * 10.0).round() / 10.0,
        overall: (86 - (rank as i32 * 24 + 7) / 14 + style.tune) as u32,
        style,
        wins,
        losses: known.map(|found| found.1).unwrap_or(6 + rank as u32 + roll("losses", 8) as u32),
        submissions: record.map(|found| found.submissions.min(wins)).unwrap_or(wins * (30 + roll("subs", 30) as u32) / 100),
        born: if profile.born > 0 { profile.born } else { FIRST_SEASON - 22 - roll("age", 13) as u32 },
        country: profile.country.unwrap_or(COUNTRIES[roll("country", 10) as usize]),
        ibjjf_base: (210.0 * 0.8f32.powi(rank as i32)).round() as u32,
        flo_base: (1000.0 * 0.85f32.powi(flo_rank.unwrap_or(PER_DIVISION + rank / 2) as i32)).round() as u32 + roll("flo", 20) as u32,
    }
}

/// The roster file the game reads (godot/assets/career/roster.json).
pub fn json(athletes: &[Athlete]) -> String {
    let rows: Vec<String> = athletes
        .iter()
        .map(|one| {
            format!(
                "\t\t{{\"id\": {}, \"name\": {}, \"gym\": {}, \"division\": {}, \"weight_kg\": {:.1}, \"archetype\": {}, \"overall\": {}, \"wins\": {}, \"losses\": {}, \"submissions\": {}, \"country\": {}, \"born\": {}, \"ibjjf_base\": {}, \"flo_base\": {}, \"style\": {}}}",
                quoted(&one.id), quoted(&one.name), quoted(&one.gym), quoted(one.division), one.weight_kg, quoted(one.archetype),
                one.overall, one.wins, one.losses, one.submissions, quoted(one.country), one.born, one.ibjjf_base, one.flo_base, one.style.json()
            )
        })
        .collect();
    format!("{{\n\t\"note\": \"Written by tools/roster_scrape. Fictional athletes: names changed.\",\n\t\"athletes\": [\n{}\n\t]\n}}\n", rows.join(",\n"))
}

#[cfg(test)]
mod tests {
    use super::*;

    fn ranked(name: &str) -> Ranked {
        Ranked { name: name.into(), gym: "Team".into() }
    }

    #[test]
    fn merges_two_rankings_without_repeating_a_person() {
        let ibjjf = [ranked("Ana Maria Souza"), ranked("Bia Lima")];
        let flo = [ranked("Caio Reis"), ranked("Ana Souza"), ranked("Davi Luz")];
        let names: Vec<String> = merged(&ibjjf, &flo).into_iter().map(|entry| entry.name).collect();
        assert_eq!(names, ["Ana Maria Souza", "Caio Reis", "Bia Lima", "Davi Luz"]);
        let many: Vec<Ranked> = (0..40).map(|index| ranked(&format!("Nome{index} Sobrenome{index}"))).collect();
        assert_eq!(merged(&many, &[]).len(), PER_DIVISION);
    }

    #[test]
    fn changes_the_surname_and_keeps_names_apart() {
        let mut taken = HashSet::new();
        let first = game_name("Ana Maria Souza", &mut taken);
        assert!(first.starts_with("Ana ") && !first.contains("Souza") && !first.contains("Maria"));
        assert_ne!(game_name("Ana Maria Souza", &mut taken), first);
    }

    #[test]
    fn keeps_the_real_name() {
        let mut taken = HashSet::new();
        assert_eq!(real_name("Ana  Maria Souza", &mut taken), "Ana Souza");
        assert_eq!(real_name("Ana Clara Souza", &mut taken), "Ana Clara Souza");
        assert_eq!(real_name("Rui Lima", &mut taken), "Rui Lima");
    }

    #[test]
    fn reads_the_style_from_the_record() {
        let legs = Record { finishes: vec![("inside heel hook".into(), 5), ("rnc".into(), 5)], ..Default::default() };
        assert_eq!(archetype(Some(&legs), "x"), "leg_locker");
        let passer = Record { favourite: "Guard Passing".into(), ..Default::default() };
        assert_eq!(archetype(Some(&passer), "x"), "pressure_passer");
        let guard = Record { finishes: vec![("triangle".into(), 6), ("rnc".into(), 2)], ..Default::default() };
        assert_eq!(archetype(Some(&guard), "x"), "guard_player");
    }

    #[test]
    fn rates_by_place_and_weighs_inside_the_division() {
        let mut taken = HashSet::new();
        let top = athlete(4, 0, Some(0), None, &Profile { born: 1998, record: Some((59, 13)), country: Some("za") }, &[], &mut taken);
        assert_eq!(top.country, "za", "the page's nationality");
        let last = athlete(4, 14, None, None, &Profile::default(), &[], &mut taken);
        assert_eq!((top.overall, last.overall), (86, 62));
        assert_eq!((top.born, top.wins, top.losses), (1998, 59, 13), "the page's birthday and record");
        assert!((1992..=2004).contains(&last.born), "no page: an age of 22 to 34, got {}", last.born);
        assert!(top.flo_base > 10 * last.flo_base, "on FloGrappling's list he starts far ahead of one who is not");
        assert!(top.weight_kg <= 82.3 && top.weight_kg >= 79.0);
        assert!(athlete(8, 0, None, None, &Profile::default(), &[], &mut taken).weight_kg > 100.5);
        assert!(json(&[top]).contains("\"division\": \"MIDDLE\""));
    }

    #[test]
    fn places_flo_weights() {
        assert_eq!(division_of("185"), Some(5));
        assert_eq!(division_of("medium-heavy"), Some(5));
        assert_eq!(division_of("300"), Some(8));
        assert_eq!((division_of("155"), division_of("145lbs"), division_of("999")), (Some(3), Some(2), None));
    }
}
