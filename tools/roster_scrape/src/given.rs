//! Ranked places given to somebody with a photo.
use crate::roster::person_key;
use crate::sources::Ranked;

/// A place that changed hands: who leaves it and who comes in.
pub struct Given {
    pub division: &'static str,
    pub leaves: &'static str,
    pub enters: &'static str,
    pub gym: &'static str,
    /// Used when no page of his says it.
    pub country: &'static str,
    /// Year of birth, 0 = unknown.
    pub born: u32,
    /// The number of his id, from 30 on: under 20 are the ranked places, from 20 the extras.
    pub number: usize,
    /// The name Nogipedia lists him under when it is another.
    pub listed_as: &'static str,
}

const fn given(division: &'static str, number: usize, leaves: &'static str, enters: &'static str, gym: &'static str, country: &'static str, born: u32) -> Given {
    Given { division, leaves, enters, gym, country, born, number, listed_as: "" }
}

/// Operator 31/12/2026: "alguns atletas no roster que não possuem foto, vamos remover eles do
/// roster, pois eu também não acho nenhuma foto deles, vamos passar pra quem tem". Who comes in
/// has a page with a photo, on BJJ Heroes or Nogipedia, and fights at the weight. From the middle
/// up they are the next in line of the ranking who have one; the lightest three also took from
/// outside it. A place keeps its rating (calibration). Never reuse a number: the save keeps ids.
pub const GIVEN: [Given; 20] = [
    given("rooster", 30, "Samuel Marquez", "Thalison Soares", "AOJ", "br", 1999),
    given("rooster", 31, "Weslei Costa", "Josué Braga", "White House Jiu-Jitsu School", "br", 2003),
    given("lightfeather", 30, "Junny Ocasio", "Geo Martinez", "10th Planet", "us", 1987),
    given("lightfeather", 31, "Kennedy Silva", "Estevan Martinez", "ZR Team", "us", 1993),
    given("lightfeather", 32, "Matheus Machado", "Malachi Edmond", "Team Lloyd Irvin", "us", 1994),
    given("lightfeather", 33, "Takashi Oguro", "Hiago George", "Cicero Costha", "br", 1993),
    given("lightfeather", 34, "Anthony Oliveira", "Willis Nunes", "AOJ", "br", 1996),
    given("light", 30, "Natan Sap", "Max Hanson", "Pedigo Submission Fighting", "ca", 1998),
    given("light", 31, "Batuhan Asig", "Ademir Barreto", "GFTeam", "br", 2000),
    given("middle", 30, "Matheus Araujo", "Vagner Rocha", "VRMA", "br", 1982),
    given("mediumheavy", 30, "Clay Mayfield", "Natan Chueng", "Unity", "br", 1995),
    given("heavy", 30, "Iago Duarte", "Jon Blank", "10th Planet", "us", 1993),
    given("heavy", 31, "Joab Camara", "Nathan Haddad", "Core Combat Sports", "us", 0),
    given("heavy", 32, "Linus Schrenk", "Lucas Kanard", "Sydney Wrestling Club", "au", 0),
    given("heavy", 33, "Lukas Cardoso", "Franco Diaz", "Unity", "pe", 1999),
    given("heavy", 34, "João Melo", "Sean Yadimarco", "Bodega", "us", 0),
    given("superheavy", 30, "Andre Faria", "Javier Zaruski", "VictoryUltra", "uy", 1991),
    given("ultraheavy", 30, "Heikki Jussila", "Brandon Reed", "Pedigo Submission Fighting", "us", 0),
    given("ultraheavy", 31, "Pietro Leal", "Inacio Santos", "Atos", "br", 1998),
    Given { listed_as: "Dan Mansoiu", ..given("ultraheavy", 32, "Jefferson Batista", "Daniel Manasoiu", "Kingsway Jiu-Jitsu", "us", 2001) },
];

/// The place an athlete of the division came into, None for who was always there.
/// Example: place_of("rooster", "Thalison Soares") -> Some(row) with row.number == 30
pub fn place_of(division: &str, name: &str) -> Option<&'static Given> {
    GIVEN.iter().find(|row| row.division == division && row.enters == name)
}

/// The division's ranked rows with the given places in their new hands.
pub fn with_given(division: &str, mut rows: Vec<Ranked>) -> Vec<Ranked> {
    for row in &mut rows {
        let place = GIVEN.iter().find(|given| given.division == division && person_key(given.leaves) == person_key(&row.name));
        if let Some(place) = place {
            *row = Ranked { name: place.enters.into(), gym: place.gym.into() };
        }
    }
    rows
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::collections::HashSet;

    #[test]
    fn a_given_place_changes_hands_and_nobody_moves() {
        let ranked = |name: &str| Ranked { name: name.into(), gym: "Team".into() };
        let rows = with_given("rooster", vec![ranked("Rui Lima"), ranked("Weslei Kellisson Silva Costa"), ranked("Ana Reis")]);
        let names: Vec<&str> = rows.iter().map(|row| row.name.as_str()).collect();
        assert_eq!(names, ["Rui Lima", "Josué Braga", "Ana Reis"]);
        assert_eq!(with_given("heavy", vec![ranked("Weslei Costa")])[0].name, "Weslei Costa", "only in his division");
        assert_eq!(place_of("rooster", "Josué Braga").map(|row| row.number), Some(31));
        assert!(place_of("rooster", "Weslei Costa").is_none());
    }

    #[test]
    fn every_given_place_has_an_id_and_an_athlete_of_its_own() {
        let ids: HashSet<(&str, usize)> = GIVEN.iter().map(|row| (row.division, row.number)).collect();
        let people: HashSet<String> = GIVEN.iter().flat_map(|row| [person_key(row.leaves), person_key(row.enters)]).collect();
        assert_eq!((ids.len(), people.len()), (GIVEN.len(), GIVEN.len() * 2));
        assert!(GIVEN.iter().all(|row| row.number >= 30));
    }
}
