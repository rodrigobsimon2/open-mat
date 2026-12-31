//! From the ranked names to the game's roster: who enters, under which name, and the style,
//! record and rating of each one.
use crate::given::place_of;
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

/// Athletes the operator asked for by name (25/12/2026: "adicione esses atletas ao
/// roster"), who are on neither ranking: division, name, gym, flag, year of birth and the
/// place they are rated as (0 = a division's first), and the name BJJ Heroes or Nogipedia lists
/// them under when it is another. They come after the ranked fifteen,
/// with ids from 20 on, and move nobody. Gym, flag and year are used when no page says. A new
/// one goes after the others of the division, or their ids move (30/12/2026: eight came with
/// their photos; divisions from BJJ Heroes, Mason Fowler's from his 205 lb belt).
pub const EXTRAS: [(&str, &str, &str, &str, u32, usize, &str); 16] = [
    ("rooster", "Jalen Fonacier", "Alliance", "us", 2005, 0, "Michael Jalen Fonacier"),
    ("lightfeather", "Mikey Musumeci", "Pedigo Submission Fighting", "us", 1996, 0, "Michael Musumeci"),
    ("feather", "Diogo Reis", "AGR Jiu-Jitsu", "br", 2002, 0, ""),
    ("feather", "Gabriel Sousa", "ZR Team", "br", 1997, 1, ""),
    ("feather", "Fabricio Andrey", "Alliance", "br", 2000, 2, ""),
    ("light", "Andy Murasaki", "AOJ", "br", 2000, 1, ""),
    ("middle", "Kade Ruotolo", "Atos", "us", 2003, 0, ""),
    ("middle", "Mica Galvão", "Thyago Martins BJJ Academy", "br", 2003, 0, "Micael Galvao"),
    ("middle", "Tainan Dalpra", "AOJ", "br", 2000, 0, ""),
    ("mediumheavy", "Tye Ruotolo", "Atos", "us", 2003, 0, ""),
    ("mediumheavy", "William Tackett", "Syndicate MMA", "us", 2001, 1, ""),
    ("mediumheavy", "Jay Rodriguez", "B-Team", "us", 2002, 3, "Jacob Rodriguez"),
    ("heavy", "Mason Fowler", "Caio Terra Association", "us", 1993, 0, ""),
    ("heavy", "Nicholas Meregali", "Kingsway Jiu-Jitsu", "br", 1994, 0, ""),
    ("superheavy", "João Pedro Nicolite", "Caio Terra Association Brasil", "br", 2002, 2, "João Nicolite Rocha"),
    ("ultraheavy", "Roberto Abreu", "Fight Sports", "br", 1980, 4, "Roberto Cyborg Abreu"),
];
/// Extras the operator took off the roster. Their rows stay in EXTRAS: they hold the numbers of
/// the ids after them, and keep them off the ranked places. A save that knew one treats them as
/// retired. Empty since 30/12/2026, when Diogo Reis and Mica Galvão came back with new photos.
pub const LEFT: [&str; 0] = [];

/// Whether an athlete of the lists is out of the game. Example: has_left("Kade Ruotolo") -> false
pub fn has_left(name: &str) -> bool {
    LEFT.contains(&name)
}

/// A ranked place that belongs to another athlete in the game: division, the ranking's name,
/// who has the place, his gym and his BJJ Heroes page. The IBJJF ranks João Pedro Nicolite
/// Rocha, but the game had shown João Gabriel Rocha there, with his page and his photo
/// (operator 26/12/2026: "é o João Gabriel mesmo, deixe só ele", and João Pedro on the
/// roster only with a photo of his own: he is the last of the EXTRAS).
pub const INSTEAD: [(&str, &str, &str, &str, u32); 1] = [("superheavy", "João Pedro Nicolite Rocha", "João Gabriel Rocha", "Soul Fighters", 2403)];

/// The ranking's rows with the INSTEAD places given to their athletes.
pub fn placed_instead(division: &str, mut rows: Vec<Ranked>) -> Vec<Ranked> {
    for row in &mut rows {
        if let Some(other) = INSTEAD.iter().find(|other| other.0 == division && fold(other.1) == fold(&row.name)) {
            *row = Ranked { name: other.2.into(), gym: other.3.into() };
        }
    }
    rows
}
/// The BJJ Heroes page of who is listed there under another first name: name in the game, page.
const PAGES: [(&str, u32); 3] = [("Gui Fernandes", 13575), ("Geo Martinez", 4996), ("Max Hanson", 13804)];

/// That page, when the name alone does not find it. Example: page_of("Gui Fernandes") -> Some(13575)
pub fn page_of(name: &str) -> Option<u32> {
    PAGES.iter().find(|row| row.0 == name).map(|row| row.1)
}

/// The first rank an extra takes: his id is the rank plus one.
pub const EXTRA_RANK: usize = 19;

/// Body weights in kg found on their pages; everyone else's is drawn inside the division. BJJ
/// Heroes: William Tackett and Jay Rodriguez (his ADCC weight); Mason Fowler defends at 205 lb.
const WEIGHTS: [(&str, f32); 3] = [("William Tackett", 84.0), ("Jay Rodriguez", 87.9), ("Mason Fowler", 93.0)];

/// An extra rated as the athlete at `place` of his division.
pub fn rated(mut athlete: Athlete, place: usize) -> Athlete {
    athlete.weight_kg = WEIGHTS.iter().find(|row| row.0 == athlete.name).map(|row| row.1).unwrap_or(athlete.weight_kg);
    athlete.overall = (86 - (place as i32 * 24 + 7) / 14 + athlete.style.tune) as u32;
    athlete.ibjjf_base = (210.0 * 0.8f32.powi(place as i32)).round() as u32;
    athlete.flo_base = (1000.0 * 0.85f32.powi(place as i32)).round() as u32;
    athlete
}

/// UFC BJJ's men's champions on 30/12/2026 and the least a champion is rated (calibration): two
/// of them come from low places of the IBJJF and Flo rankings, which they do not fight for.
const UFC_CHAMPIONS: [&str; 5] = ["Jalen Fonacier", "Renato Canuto", "Andrew Tackett", "William Tackett", "Mason Fowler"];
const CHAMPION_OVERALL: u32 = 84;

/// A UFC BJJ champion rated as one. Everyone else as they were.
pub fn titled(mut athlete: Athlete) -> Athlete {
    if UFC_CHAMPIONS.contains(&athlete.name.as_str()) {
        athlete.overall = athlete.overall.max(CHAMPION_OVERALL);
    }
    athlete
}

/// Two rankings as one list: first of each, second of each and so on, each person once.
pub fn merged(division: &str, ibjjf: &[Ranked], flo: &[Ranked]) -> Vec<Ranked> {
    let mut seen = HashSet::new();
    let mut out = Vec::new();
    let mut vacancies = Vec::new();
    for rank in 0..ibjjf.len().max(flo.len()) {
        for entry in [ibjjf.get(rank), flo.get(rank)].into_iter().flatten() {
            if is_alias(&entry.name) {
                // His place in the list as it was with both entries.
                vacancies.push(out.len() + vacancies.len());
            } else if seen.insert(person_key(&entry.name)) {
                out.push(entry.clone());
            }
        }
    }
    // Fill the alias's former slot with the next athlete instead of
    // shifting the later athletes and losing their save IDs and faces.
    // Which of the next in line takes each vacancy is in REPLACEMENTS: by default the first
    // vacancy takes the sixteenth, the second the seventeenth and so on.
    let slots: Vec<usize> = vacancies.into_iter().filter(|&slot| slot < PER_DIVISION).collect();
    if out.len() >= PER_DIVISION {
        let pool = out.split_off(PER_DIVISION - slots.len());
        for (turn, &slot) in slots.iter().enumerate() {
            let pick = REPLACEMENTS.iter().find(|row| row.0 == division && row.1 == slot).map(|row| row.3).unwrap_or(turn);
            out.insert(slot.min(out.len()), pool[pick.min(pool.len() - 1)].clone());
        }
    }
    out.truncate(PER_DIVISION);
    out
}

/// One athlete under two names in the two rankings, confirmed by the operator
/// (25/12/2026): (the second entry's key, the one that stays). His rule, same day: "quem
/// usa a mesma foto é a mesma pessoa" (the seven pairs from Christopher Tran on; Wallisson is on two
/// divisions' lists and stays in the lighter one). Everton and Marcos were confirmed on 30/12/2026: the IBJJF
/// lists Everton Celio de Souza Teixeira and Marcos Antonio Gomes Guedes. On 31/12/2026, two more:
/// Marco Vinicius Mendes Brito, and Guilherme Rodrigues Fernandes, whom Flo calls Gui and lists in both divisions.
const SAME_PERSON: [(&str, &str); 15] = [
    ("vinicius trator", "vinicius gazola"),
    ("emilio hernandez", "emilio rodriguez"),
    ("elder cruz", "elder hernandez"),
    ("gerardo martin", "luis huamani"),
    ("christopher tran", "chris tran"),
    ("pierreolivier leclerc", "po leclerc"),
    ("wallisson oliveira", "wallisson souza"),
    ("nico maglicic", "nicholas maglicic"),
    ("lukas pessoa", "lukas freitas"),
    ("bernardo albuquerque", "bernardo mastrangelo"),
    ("kleber alves", "kleber barbosa"),
    ("everton teixiera", "everton teixeira"),
    ("marcos gomes", "marcos guedes"),
    ("marco mendes", "marco brito"),
    ("guilherme fernandes", "gui fernandes"),
];
/// The athlete who took a merged entry's place: (division, rank, number of his id, which of
/// the next in line he is, 0 = the sixteenth). A new id, so that he never inherits the old
/// entry's results, face or save data. Feather skips its sixteenth, Cole Abate, who is the
/// first of the next division.
const REPLACEMENTS: [(&str, usize, usize, usize); 14] = [
    ("superheavy", 12, 16, 0), ("rooster", 2, 16, 0), ("lightfeather", 7, 16, 1), ("lightfeather", 11, 17, 0),
    ("ultraheavy", 7, 16, 0), ("feather", 14, 17, 1), ("superheavy", 5, 17, 1), ("rooster", 12, 17, 1), ("rooster", 13, 18, 2), ("light", 13, 16, 0), ("heavy", 4, 16, 0),
    ("rooster", 14, 19, 3), ("lightfeather", 6, 18, 2), ("light", 3, 17, 4),
];

/// The invented name Marcos Gomes had before he was merged. Free, it would go to Marcos
/// Carrozzino and change his style in the careers under way.
pub const HELD_NAME: &str = "Marcos Brandao";

/// The second entry of an athlete who is on the lists under two names.
pub fn is_alias(name: &str) -> bool {
    SAME_PERSON.iter().any(|pair| pair.0 == plain_key(name))
}

fn plain_key(name: &str) -> String {
    let folded = fold(name);
    let words: Vec<&str> = folded.split(' ').filter(|word| !word.is_empty()).collect();
    format!("{} {}", words.first().unwrap_or(&""), words.last().unwrap_or(&""))
}

/// First and last word of the name: "Ana Maria Souza" and "Ana Souza" are one person.
pub fn person_key(name: &str) -> String {
    let key = plain_key(name);
    SAME_PERSON.iter().find(|pair| pair.0 == key).map(|pair| pair.1.to_string()).unwrap_or(key)
}

/// Surnames of more than one word, which the first-and-last rule would cut.
const WHOLE_NAMES: [&str; 1] = ["Daniel de Groot"];

/// A ranked athlete's name in the game: his own, as the ranking writes it (operator
/// 25/12/2026, after the plan that reverses "sem lutadores reais": "agora você consegue
/// seguir com os nomes e nacionalidade"). Two of the same name: the second keeps his
/// middle names, else a number.
pub fn real_name(real: &str, taken: &mut HashSet<String>) -> String {
    let words: Vec<&str> = real.split_whitespace().collect();
    let short = if words.len() > 2 && !WHOLE_NAMES.contains(&real) { format!("{} {}", words[0], words[words.len() - 1]) } else { words.join(" ") };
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

/// The number in the id of who is at a rank: his own when he took somebody's place.
/// Example: id_number("light", 0, "Cole Abate") -> 1
fn id_number(division: &str, rank: usize, name: &str) -> usize {
    if let Some(place) = place_of(division, name) {
        return place.number;
    }
    REPLACEMENTS.iter().find(|row| row.0 == division && row.1 == rank).map(|row| row.2).unwrap_or(rank + 1)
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
        id: format!("{filter}_{:02}", id_number(filter, rank, source.map(|found| found.0.name.as_str()).unwrap_or(""))),
        archetype: kind,
        name,
        gym,
        division: title,
        weight_kg: ((floor + (limit - floor) * roll("kg", 100) as f32 / 100.0) * 10.0).round() / 10.0,
        overall: (86 - (rank as i32 * 24 + 7) / 14 + style.tune) as u32,
        style,
        wins,
        losses: known.map(|found| found.1).unwrap_or(6 + rank as u32 + roll("losses", 8) as u32),
        // The wins may be Nogipedia's and the submissions the BJJ Heroes ones, of a longer record.
        submissions: record.map(|found| (found.submissions * wins / found.wins.max(1)).min(wins)).unwrap_or(wins * (30 + roll("subs", 30) as u32) / 100),
        born: if profile.born > 0 { profile.born } else { FIRST_SEASON - 22 - roll("age", 13) as u32 },
        country: profile.country.unwrap_or(COUNTRIES[roll("country", 10) as usize]),
        ibjjf_base: (210.0 * 0.8f32.powi(rank as i32)).round() as u32,
        flo_base: (1000.0 * 0.85f32.powi(flo_rank.unwrap_or(PER_DIVISION + rank / 2) as i32)).round() as u32 + roll("flo", 20) as u32,
    }
}

/// The roster file the game reads (godot/assets/career/roster.json).
pub fn json(athletes: &[Athlete], saved: &serde_json::Value) -> String {
    let rows: Vec<String> = athletes
        .iter()
        .map(|one| {
            let suffix = saved["athletes"].as_array().into_iter().flatten()
                .find(|row| row["id"] == one.id && row["name"] == one.name)
                .and_then(|row| row["look"].as_object())
                .map(|look| format!(", \"look\": {}", serde_json::Value::Object(look.clone())))
                .unwrap_or_default();
            format!(
                "\t\t{{\"id\": {}, \"name\": {}, \"gym\": {}, \"division\": {}, \"weight_kg\": {:.1}, \"archetype\": {}, \"overall\": {}, \"wins\": {}, \"losses\": {}, \"submissions\": {}, \"country\": {}, \"born\": {}, \"ibjjf_base\": {}, \"flo_base\": {}, \"style\": {}{suffix}}}",
                quoted(&one.id), quoted(&one.name), quoted(&one.gym), quoted(one.division), one.weight_kg, quoted(one.archetype),
                one.overall, one.wins, one.losses, one.submissions, quoted(one.country), one.born, one.ibjjf_base, one.flo_base, one.style.json()
            )
        })
        .collect();
    format!("{{\n\t\"note\": \"Written by tools/roster_scrape. Career rivals with optional CAF face settings.\",\n\t\"athletes\": [\n{}\n\t]\n}}\n", rows.join(",\n"))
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
        let names: Vec<String> = merged("test", &ibjjf, &flo).into_iter().map(|entry| entry.name).collect();
        assert_eq!(names, ["Ana Maria Souza", "Caio Reis", "Bia Lima", "Davi Luz"]);
        let many: Vec<Ranked> = (0..40).map(|index| ranked(&format!("Nome{index} Sobrenome{index}"))).collect();
        assert_eq!(merged("test", &many, &[]).len(), PER_DIVISION);
    }

    #[test]
    fn the_two_rochas_are_two_athletes() {
        let rows = placed_instead("superheavy", vec![ranked("Rui Lima"), ranked("João Pedro Nicolite Rocha")]);
        assert_eq!((rows[0].name.as_str(), rows[1].name.as_str(), rows[1].gym.as_str()), ("Rui Lima", "João Gabriel Rocha", "Soul Fighters"));
        assert_eq!(placed_instead("heavy", vec![ranked("João Pedro Nicolite Rocha")])[0].name, "João Pedro Nicolite Rocha");
        let pedro = EXTRAS.iter().find(|row| row.0 == "superheavy").unwrap();
        assert_ne!(person_key(pedro.1), person_key(&rows[1].name), "neither takes the other's place");
        let mut taken = HashSet::new();
        assert_eq!((real_name(&rows[1].name, &mut taken), real_name(pedro.1, &mut taken)), ("João Rocha".to_string(), "João Nicolite".to_string()));
    }

    #[test]
    fn a_champion_is_rated_as_one() {
        let mut taken = HashSet::new();
        let mut low = athlete(3, 10, None, None, &Profile::default(), &[], &mut taken);
        low.name = "Renato Canuto".into();
        assert!(low.overall < CHAMPION_OVERALL);
        assert_eq!(titled(low).overall, CHAMPION_OVERALL);
        let other = athlete(3, 11, None, None, &Profile::default(), &[], &mut taken);
        let before = other.overall;
        assert_eq!(titled(other).overall, before);
    }

    #[test]
    fn pages_give_weight_and_record_of_the_same_length() {
        let mut taken = HashSet::new();
        let mut one = athlete(5, 19, None, None, &Profile::default(), &[], &mut taken);
        one.name = "William Tackett".into();
        assert_eq!(rated(one, 1).weight_kg, 84.0);
        let row = ranked("Rui Lima");
        let record = Record { wins: 100, losses: 10, submissions: 60, ..Default::default() };
        let told = athlete(5, 0, None, Some((&row, Some(&record))), &Profile { born: 0, record: Some((50, 5)), country: None }, &[], &mut taken);
        assert_eq!((told.wins, told.submissions), (50, 30), "Nogipedia's wins, the same share by submission");
    }

    #[test]
    fn who_left_is_an_extra_that_still_holds_his_number() {
        assert!(LEFT.iter().all(|name| EXTRAS.iter().any(|row| row.1 == *name)));
        assert!(!has_left("Mica Galvão") && !has_left("Kade Ruotolo"));
    }

    #[test]
    fn maglicic_has_one_entry() {
        assert_eq!(merged("test", &[ranked("Nicholas Maglicic")], &[ranked("Nico Maglicic")]).len(), 1);
        assert_ne!(person_key("Nico Test"), person_key("Nicholas Test"));
        // Two merged entries of one division: everybody else keeps his place.
        let name = |index: usize| ranked(&format!("Nome{index} Sobrenome{index}"));
        let mut list: Vec<Ranked> = (0..20).map(name).collect();
        list[4] = ranked("Bernardo Mastrangelo");
        list[7] = ranked("Bernardo Albuquerque");
        list[8] = ranked("Kleber Barbosa");
        list[11] = ranked("Kleber Alves");
        let names: Vec<String> = merged("test", &list, &[]).into_iter().map(|entry| entry.name).collect();
        assert_eq!(names.len(), PER_DIVISION);
        assert_eq!((names[7].as_str(), names[11].as_str()), ("Nome15 Sobrenome15", "Nome16 Sobrenome16"));
        assert!(is_alias("Vinicius Trator") && !is_alias("Vinicius Gazola") && is_alias("Pierre-Olivier Leclerc"));
        assert!((0..15).filter(|index| ![4, 7, 8, 11].contains(index)).all(|index| names[index] == format!("Nome{index} Sobrenome{index}")));
    }

    #[test]
    fn changes_the_surname_and_keeps_names_apart() {
        let mut taken = HashSet::new();
        let first = game_name("Ana Maria Souza", &mut taken);
        assert!(first.starts_with("Ana ") && !first.contains("Souza") && !first.contains("Maria"));
        assert_ne!(game_name("Ana Maria Souza", &mut taken), first);
    }

    #[test]
    fn the_two_rankings_names_of_one_person_are_one() {
        for (merged, stays) in [
            ("Marcos Gomes", "Marcos Antonio Gomes Guedes"),
            ("Everton Teixiera", "Everton Celio de Souza Teixeira"),
            ("Marco Mendes", "Marco Vinicius Mendes Brito"),
            ("Guilherme Rodrigues Fernandes", "Gui Fernandes"),
        ] {
            assert_eq!(person_key(merged), person_key(stays));
            assert!(is_alias(merged) && !is_alias(stays));
        }
        assert_eq!((page_of("Gui Fernandes"), page_of("Rui Lima")), (Some(13575), None));
    }

    #[test]
    fn keeps_the_real_name() {
        let mut taken = HashSet::new();
        assert_eq!(real_name("Ana  Maria Souza", &mut taken), "Ana Souza");
        assert_eq!(real_name("Ana Clara Souza", &mut taken), "Ana Clara Souza");
        assert_eq!(real_name("Rui Lima", &mut taken), "Rui Lima");
        assert_eq!(real_name("Daniel de Groot", &mut taken), "Daniel de Groot");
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
        let mut saved = serde_json::json!({"athletes": [{"id": top.id, "name": top.name, "look": {"face": 5}}]});
        let rows = std::slice::from_ref(&top);
        assert!(json(rows, &saved).contains("\"face\":5"));
        saved["athletes"][0]["name"] = "Different person".into();
        assert!(!json(rows, &saved).contains("\"look\""));
        assert!(json(&[top], &serde_json::Value::Null).contains("\"division\": \"MIDDLE\""));
    }

    #[test]
    fn places_flo_weights() {
        assert_eq!(division_of("185"), Some(5));
        assert_eq!(division_of("medium-heavy"), Some(5));
        assert_eq!(division_of("300"), Some(8));
        assert_eq!((division_of("155"), division_of("145lbs"), division_of("999")), (Some(3), Some(2), None));
    }
}
