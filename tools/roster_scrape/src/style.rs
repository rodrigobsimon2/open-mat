//! How an athlete fights, from his bouts one by one (operator 19/12/2026: "vamos montar um
//! estilo com base nisso, tem que ser detalhista nesse ponto"): how often he finishes, with
//! which family of submission, where he gets caught, and his best two techniques. Only
//! numbers and technique names leave this file, no person's name.
use crate::text::{plain, quoted, stable};

#[derive(Debug, Clone, PartialEq)]
pub struct Fight {
    /// None = a draw.
    pub won: Option<bool>,
    /// Lower case: "rear naked", "pts: 4x2", "referee decision".
    pub method: String,
    pub event: String,
    pub year: u32,
}

/// The fight history of a BJJ Heroes page: ID, opponent, W/L, method, competition, weight,
/// stage, year.
pub fn heroes_fights(page: &str) -> Vec<Fight> {
    page.split("<tr>")
        .filter_map(|row| {
            let cells: Vec<String> = row.split("<td").skip(1).map(|cell| plain(&format!("<td{cell}"))).collect();
            let won = match cells.get(2)?.as_str() {
                "W" => Some(true),
                "L" => Some(false),
                "D" => None,
                _ => return None,
            };
            Some(Fight { won, method: cells.get(3)?.to_lowercase(), event: cells.get(4)?.to_lowercase(), year: cells.get(7)?.parse().unwrap_or(0) })
        })
        .collect()
}

/// The matches table of a Nogipedia athlete page: opponent, result, date, event, method.
pub fn nogipedia_fights(page: &str) -> Vec<Fight> {
    let table = page.split("id=\"matchesTable\"").nth(1).unwrap_or("");
    table
        .split("<tr data-id")
        .skip(1)
        .filter_map(|row| {
            let cells: Vec<String> = row.split("<td").skip(1).map(|cell| plain(&format!("<td{cell}"))).collect();
            let won = match cells.get(1)?.as_str() {
                "Win" => Some(true),
                "Loss" => Some(false),
                _ => None,
            };
            let year = row.split("data-year=\"").nth(1)?.split('"').next()?.parse().unwrap_or(0);
            Some(Fight { won, method: cells.get(4)?.to_lowercase(), event: cells.get(3)?.to_lowercase(), year })
        })
        .collect()
}

const LEG: [&str; 13] = ["heel", "knee", "toe", "ankle", "foot", "calf", "estima", "aoki", "leg lock", "leglock", "z-lock", "z lock", "achilles"];
const CHOKE: [&str; 22] = [
    "choke", "rnc", "rear naked", "guillotine", "triangle", "darce", "d'arce", "anaconda", "ezekiel", "katagatame", "kata gatame", "strangle",
    "bow and arrow", "north south", "von flue", "buggy", "gogoplata", "mata", "crank", "head and arm", "arm in", "arm-in",
];
const ARM: [&str; 12] = ["armbar", "arm bar", "kimura", "americana", "omoplata", "wrist", "armlock", "arm lock", "shoulder", "bicep", "plata", "mir lock"];
const BACK: [&str; 6] = ["rnc", "rear naked", "bow and arrow", "mata", "short choke", "back"];
const MAJOR: [&str; 7] = ["adcc", "world", "pan", "grand slam", "wno", "who's number one", "ufc"];

/// The family of a submission (0 arm, 1 choke, 2 leg); None for points, decisions and the
/// like. Example: family("arm-in guillotine") -> Some(1)
pub fn family(method: &str) -> Option<usize> {
    let has = |words: &[&str]| words.iter().any(|word| method.contains(word));
    if has(&LEG) {
        Some(2)
    } else if has(&CHOKE) {
        Some(1)
    } else if has(&ARM) {
        Some(0)
    } else {
        None
    }
}

#[derive(Debug, Clone, PartialEq)]
pub struct Style {
    /// False when no page had his fights: the numbers are drawn around his archetype.
    pub profiled: bool,
    /// Wins by submission, out of 100 wins.
    pub finish: u32,
    /// His submissions by family (arm, choke, leg), out of 100.
    pub attack: [u32; 3],
    /// Losses by submission, out of 100 losses, and their families.
    pub subbed: u32,
    pub weak: [u32; 3],
    /// Submissions from the back, out of 100.
    pub back: u32,
    /// His two most used submissions.
    pub signature: Vec<String>,
    /// "respectful", "provocative" or "reserved": how he deals with the other athletes.
    pub temper: &'static str,
    /// Points of overall for recent form and big-event wins, -3 to 3.
    pub tune: i32,
    /// What his fights say he tends to do (`tendencies`), and how far to believe it, 0-100.
    pub tendencies: Vec<(&'static str, u32)>,
    pub trust: u32,
}

/// The tendencies the game reads (godot/grappling/tendencies.gd), in its order.
pub const TENDENCIES: [&str; 19] = [
    "grip", "takedown", "guard_pull", "pass", "advance", "back_take", "sweep", "guard_recovery", "escape", "sub_arm", "sub_choke", "sub_leg",
    "sub_chain", "entry", "reset", "pace", "hold", "risk", "lead",
];
/// What a pro field shows (AGENTS.md): 45 wins in 100 by submission, a third of them from
/// each family, 12 from the back, 30 losses in 100 by submission, 40 points wins in 100 by
/// two points or less, 20 wins in 100 without a point scored.
const USUAL_FINISH: f32 = 0.45;
const USUAL_BACK: f32 = 0.12;
const USUAL_SUBBED: f32 = 0.30;
const USUAL_CLOSE: f32 = 0.40;
const USUAL_SCORELESS: f32 = 0.20;
/// Fights that count as much as the usual numbers: with 8 fights he is half believed.
const TRUST_FIGHTS: f32 = 8.0;

/// (his points, the other's) of "pts: 4x2"; None for anything else.
fn score(method: &str) -> Option<(u32, u32)> {
    let (mine, theirs) = method.strip_prefix("pts:")?.trim().split_once('x')?;
    Some((mine.trim().parse().ok()?, theirs.trim().parse().ok()?))
}

/// What his fights say he tends to do, 0-100 each with 50 = like anyone, and how far to
/// believe it (0-100: fights / (fights + 8)). A fight of the last two years counts twice,
/// and one at a big event half as much again. `on_flo` (he is on FloGrappling's list, the
/// ADCC side of the sport) leans him to the takedown; off it, to the guard pull. The
/// histories tell submissions, scores and decisions, never takedowns, sweeps or passes:
/// those three move together, with how often he wins on points. With no fight at all, a
/// small draw, so two athletes of one build do not fight alike. Every number is calibration.
/// Example: eight heel hook wins -> ("sub_leg", 100), trust 50
pub fn tendencies(fights: &[Fight], seed: &str, season: u32, on_flo: bool) -> (Vec<(&'static str, u32)>, u32) {
    let decided: Vec<&Fight> = fights.iter().filter(|fight| fight.won.is_some()).collect();
    if decided.is_empty() {
        let drawn = TENDENCIES.iter().map(|name| (*name, 40 + (stable(&format!("{seed}/tends/{name}")) % 21) as u32)).collect();
        return (drawn, 100);
    }
    let weight = |fight: &Fight| (if fight.year + 2 >= season { 2.0 } else { 1.0 }) * (if MAJOR.iter().any(|word| fight.event.contains(word)) { 1.5 } else { 1.0 });
    let share = |list: &[&Fight], test: &dyn Fn(&Fight) -> bool, usual: f32| {
        let total: f32 = list.iter().map(|fight| weight(fight)).sum();
        if total == 0.0 { usual } else { list.iter().filter(|fight| test(fight)).map(|fight| weight(fight)).sum::<f32>() / total }
    };
    let wins: Vec<&Fight> = decided.iter().copied().filter(|fight| fight.won == Some(true)).collect();
    let losses: Vec<&Fight> = decided.iter().copied().filter(|fight| fight.won == Some(false)).collect();
    let on_points: Vec<&Fight> = wins.iter().copied().filter(|fight| score(&fight.method).is_some()).collect();
    let finish = share(&wins, &|fight| family(&fight.method).is_some(), USUAL_FINISH);
    let by_family = |kind: usize| share(&wins, &|fight| family(&fight.method) == Some(kind), USUAL_FINISH / 3.0);
    let back = share(&wins, &|fight| family(&fight.method).is_some() && BACK.iter().any(|word| fight.method.contains(word)), USUAL_BACK);
    let subbed = share(&losses, &|fight| family(&fight.method).is_some(), USUAL_SUBBED);
    let close = share(&on_points, &|fight| score(&fight.method).is_some_and(|(mine, theirs)| mine <= theirs + 2), USUAL_CLOSE);
    let scoreless = share(&wins, &|fight| family(&fight.method).is_none() && score(&fight.method).is_none_or(|(mine, _)| mine == 0), USUAL_SCORELESS);
    let hunts = finish - USUAL_FINISH;
    let circuit = if on_flo { 6.0 } else { -6.0 };
    let value = |name: &str| -> f32 {
        50.0 + match name {
            "sub_arm" => 60.0 * (by_family(0) - USUAL_FINISH / 3.0),
            "sub_choke" => 60.0 * (by_family(1) - USUAL_FINISH / 3.0),
            "sub_leg" | "entry" => 60.0 * (by_family(2) - USUAL_FINISH / 3.0),
            "sub_chain" => 50.0 * hunts,
            "back_take" => 60.0 * (back - USUAL_BACK),
            "pass" | "advance" | "sweep" => -40.0 * hunts,
            "takedown" | "reset" => circuit,
            "guard_pull" => -circuit,
            "pace" => 50.0 * hunts - 40.0 * (scoreless - USUAL_SCORELESS),
            "hold" => 40.0 * (scoreless - USUAL_SCORELESS),
            "risk" => 30.0 * hunts + 30.0 * (subbed - USUAL_SUBBED),
            "lead" => 60.0 * (close - USUAL_CLOSE),
            _ => 0.0,
        }
    };
    let trust = decided.len() as f32 / (decided.len() as f32 + TRUST_FIGHTS);
    (TENDENCIES.iter().map(|name| (*name, value(name).round().clamp(0.0, 100.0) as u32)).collect(), (trust * 100.0).round() as u32)
}

fn shares(counts: [u32; 3]) -> [u32; 3] {
    let total: u32 = counts.iter().sum();
    if total == 0 {
        return [34, 33, 33];
    }
    [counts[0] * 100 / total, counts[1] * 100 / total, 100 - counts[0] * 100 / total - counts[1] * 100 / total]
}

fn temper(seed: &str, finish: u32) -> &'static str {
    // Finishers talk more: the draw leans to "provocative" with the finishing rate.
    match stable(&format!("{seed}/temper")) % 100 + (finish / 4) as u64 {
        0..=44 => "respectful",
        45..=84 => "reserved",
        _ => "provocative",
    }
}

/// The style read from at least 8 fights; None with fewer.
/// Example: read(&fights, "light/3", 2026).unwrap().finish -> 62
pub fn read(fights: &[Fight], seed: &str, season: u32) -> Option<Style> {
    if fights.len() < 8 {
        return None;
    }
    let wins: Vec<&Fight> = fights.iter().filter(|fight| fight.won == Some(true)).collect();
    let losses: Vec<&Fight> = fights.iter().filter(|fight| fight.won == Some(false)).collect();
    let mut attack = [0u32; 3];
    let mut weak = [0u32; 3];
    let mut named: Vec<(String, u32)> = Vec::new();
    let mut back = 0;
    for fight in &wins {
        let Some(kind) = family(&fight.method) else { continue };
        attack[kind] += 1;
        back += BACK.iter().any(|word| fight.method.contains(word)) as u32;
        match named.iter_mut().find(|entry| entry.0 == fight.method) {
            Some(entry) => entry.1 += 1,
            None => named.push((fight.method.clone(), 1)),
        }
    }
    for fight in &losses {
        if let Some(kind) = family(&fight.method) {
            weak[kind] += 1;
        }
    }
    named.sort_by(|a, b| b.1.cmp(&a.1).then(a.0.cmp(&b.0)));
    let finished: u32 = attack.iter().sum();
    let finish = finished * 100 / wins.len().max(1) as u32;
    let rate = |list: &[&Fight], won: usize| won as f32 / list.len().max(1) as f32;
    let all: Vec<&Fight> = fights.iter().filter(|fight| fight.won.is_some()).collect();
    let recent: Vec<&Fight> = all.iter().copied().filter(|fight| fight.year + 2 >= season).collect();
    let recent_wins = recent.iter().filter(|fight| fight.won == Some(true)).count();
    let form = if recent.len() >= 5 { ((rate(&recent, recent_wins) - rate(&all, wins.len())) * 10.0).round() as i32 } else { 0 };
    let major = wins.iter().filter(|fight| MAJOR.iter().any(|word| fight.event.contains(word))).count();
    Some(Style {
        profiled: true,
        finish,
        attack: shares(attack),
        subbed: weak.iter().sum::<u32>() * 100 / losses.len().max(1) as u32,
        weak: shares(weak),
        back: back * 100 / finished.max(1),
        signature: named.iter().take(2).map(|entry| entry.0.clone()).collect(),
        temper: temper(seed, finish),
        tune: (form + (major >= 5) as i32 + (major >= 15) as i32).clamp(-3, 3),
        tendencies: Vec::new(),
        trust: 0,
    })
}

/// (finish, arm, choke, leg, back, signature) an archetype usually shows.
fn usual(archetype: &str) -> (u32, [u32; 3], u32, [&'static str; 2]) {
    match archetype {
        "leg_locker" => (58, [12, 23, 65], 15, ["inside heel hook", "straight ankle lock"]),
        "guard_player" => (48, [40, 45, 15], 20, ["triangle", "armbar"]),
        "pressure_passer" => (40, [30, 62, 8], 45, ["rear naked", "arm triangle"]),
        "wrestler" => (28, [22, 68, 10], 50, ["rear naked", "guillotine"]),
        "judoka" => (38, [52, 40, 8], 30, ["armbar", "rear naked"]),
        _ => (36, [22, 68, 10], 25, ["guillotine", "darce"]),
    }
}

/// A plausible style for someone no page tells about: his archetype's usual numbers, each
/// moved a little by a draw, so two athletes of one archetype do not fight alike.
pub fn drawn(archetype: &str, seed: &str) -> Style {
    let (finish, attack, back, signature) = usual(archetype);
    let roll = |salt: &str, span: u64| (stable(&format!("{seed}/{salt}")) % span) as i32 - span as i32 / 2;
    let moved = |base: u32, salt: &str, span: u64| (base as i32 + roll(salt, span)).clamp(2, 95) as u32;
    let finish = moved(finish, "finish", 24);
    Style {
        profiled: false,
        finish,
        attack: shares([moved(attack[0], "arm", 20), moved(attack[1], "choke", 20), moved(attack[2], "leg", 20)]),
        subbed: moved(30, "subbed", 30),
        weak: shares([moved(33, "weak arm", 40), moved(33, "weak choke", 40), moved(33, "weak leg", 40)]),
        back: moved(back, "back", 20),
        signature: signature.iter().map(|name| name.to_string()).collect(),
        temper: temper(seed, finish),
        tune: 0,
        tendencies: Vec::new(),
        trust: 0,
    }
}

impl Style {
    /// The "style" object of the roster file.
    pub fn json(&self) -> String {
        let list = |numbers: [u32; 3]| format!("[{}, {}, {}]", numbers[0], numbers[1], numbers[2]);
        let names: Vec<String> = self.signature.iter().map(|name| quoted(name)).collect();
        let tends: Vec<String> = self.tendencies.iter().map(|(name, value)| format!("\"{name}\": {value}")).collect();
        format!(
            "{{\"profiled\": {}, \"finish\": {}, \"attack\": {}, \"subbed\": {}, \"weak\": {}, \"back\": {}, \"signature\": [{}], \"temper\": {}, \"trust\": {}, \"tendencies\": {{{}}}}}",
            self.profiled, self.finish, list(self.attack), self.subbed, list(self.weak), self.back, names.join(", "), quoted(self.temper), self.trust, tends.join(", ")
        )
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn fight(won: bool, method: &str, event: &str, year: u32) -> Fight {
        Fight { won: Some(won), method: method.into(), event: event.into(), year }
    }

    #[test]
    fn reads_both_histories() {
        let heroes = "<tbody><tr><td>1</td><td class='sort'><span>Bia Lima</span><a href ='/?p=1'>Bia Lima</a></td><td style = 'color:#d91300;'>L</td><td><a href=\"/?p=2\">Toe hold</a></td><td>NoGi Worlds</td><td>ABS</td><td>R1</td><td>2019</td></tr><tr><td>2</td><td><span>C. Reis</span></td><td>W</td><td>Pts: 4x2</td><td>Pan</td><td>77KG</td><td>F</td><td>2020</td></tr>";
        assert_eq!(heroes_fights(heroes), vec![fight(false, "toe hold", "nogi worlds", 2019), fight(true, "pts: 4x2", "pan", 2020)]);
        let nogipedia = "<table id=\"matchesTable\"><tbody> <tr data-id=\"9\" data-event=\"adcc 2026\" data-year=\"2026\"> <td> <a href=\"/athletes/x\">Bia Lima</a> </td> <td> <span>Loss</span> </td> <td data-val=\"09/13/2026\">9/13/2026</td> <td title=\"ADCC 2026\"> <a href=\"/events/adcc\">ADCC</a> 2026 </td> <td><a href=\"/techniques/rear-naked\">Rear naked</a></td> <td>-99KG</td> </tr>";
        assert_eq!(nogipedia_fights(nogipedia), vec![fight(false, "rear naked", "adcc 2026", 2026)]);
    }

    #[test]
    fn sorts_submissions_into_families() {
        assert_eq!((family("inside heel hook"), family("arm-in guillotine"), family("armbar"), family("arm triangle")), (Some(2), Some(1), Some(0), Some(1)));
        assert_eq!((family("pts: 4x2"), family("referee decision"), family("ebi/ot")), (None, None, None));
    }

    #[test]
    fn reads_a_style_from_the_fights() {
        let mut fights = vec![fight(true, "inside heel hook", "adcc", 2025); 6];
        fights.extend(vec![fight(true, "rear naked", "open", 2020); 2]);
        fights.extend(vec![fight(true, "pts: 2x0", "open", 2020); 2]);
        fights.extend(vec![fight(false, "armbar", "open", 2019), fight(false, "points", "open", 2019)]);
        let style = read(&fights, "seed", 2026).unwrap();
        assert_eq!((style.finish, style.attack, style.subbed, style.weak), (80, [0, 25, 75], 50, [100, 0, 0]));
        assert_eq!((style.back, style.signature.clone()), (25, vec!["inside heel hook".to_string(), "rear naked".to_string()]));
        assert!(style.tune >= 2, "six recent wins at a major event raise him: {}", style.tune);
        assert_eq!(read(&fights[..5], "seed", 2026), None);
        assert!(style.json().contains("\"attack\": [0, 25, 75]"));
    }

    #[test]
    fn reads_tendencies_from_the_fights() {
        let mut fights = vec![fight(true, "inside heel hook", "open", 2020); 8];
        let (hunter, trust) = tendencies(&fights, "seed", 2026, true);
        let of = |list: &[(&str, u32)], name: &str| list.iter().find(|entry| entry.0 == name).unwrap().1;
        assert_eq!((of(&hunter, "sub_leg"), of(&hunter, "entry"), of(&hunter, "sub_arm"), of(&hunter, "takedown"), of(&hunter, "guard_pull"), trust), (100, 100, 41, 56, 44, 50));
        assert!(of(&hunter, "pace") > 70 && of(&hunter, "pass") < 35, "a finisher acts sooner and plays less for points");
        fights = vec![fight(true, "pts: 2x0", "open", 2020); 6];
        fights.extend(vec![fight(true, "referee decision", "open", 2020); 2]);
        let (grinder, _) = tendencies(&fights, "seed", 2026, false);
        assert!(of(&grinder, "lead") > 80 && of(&grinder, "pace") < 30 && of(&grinder, "pass") > 60 && of(&grinder, "guard_pull") == 56);
        let recent = [fight(true, "armbar", "adcc", 2026), fight(true, "pts: 9x0", "open", 2015), fight(true, "pts: 9x0", "open", 2015)];
        assert!(of(&tendencies(&recent, "seed", 2026, true).0, "sub_arm") > 65, "a recent win at a big event weighs three old ones");
        let (one, sure) = tendencies(&[], "light/3", 2026, true);
        assert!(sure == 100 && one != tendencies(&[], "light/4", 2026, true).0 && one.iter().all(|entry| (40..=60).contains(&entry.1)));
        assert_eq!(score("pts: 4x2"), Some((4, 2)));
    }

    #[test]
    fn draws_a_style_around_the_archetype() {
        let one = drawn("leg_locker", "light/3");
        let other = drawn("leg_locker", "light/4");
        assert!(!one.profiled && one.attack[2] > one.attack[0] && one.attack.iter().sum::<u32>() == 100);
        assert_ne!((one.finish, one.attack), (other.finish, other.attack));
    }
}
