"""Career roster build (tools/build_roster.py) over the operator's document."""

import json
import tempfile
import unittest
from pathlib import Path

from tools.build_roster import DEFAULT_SOURCE, DEFAULT_TARGET, build, gym_id, parse, primary_team, slug


class BuildRosterTest(unittest.TestCase):
    def setUp(self) -> None:
        self.athletes = parse(DEFAULT_SOURCE.read_text(encoding="utf-8"))

    def test_counts_per_division(self) -> None:
        counts: dict[str, int] = {}
        for athlete in self.athletes:
            counts[athlete["division"]] = counts.get(athlete["division"], 0) + 1
        self.assertEqual(len(self.athletes), 66)
        self.assertEqual(counts["bantamweight"], 6)
        self.assertTrue(all(counts[d] == 10 for d in counts if d != "bantamweight"))

    def test_unique_and_ranked(self) -> None:
        ids = [a["id"] for a in self.athletes]
        self.assertEqual(len(ids), len(set(ids)))
        light = [a for a in self.athletes if a["division"] == "lightweight"]
        self.assertEqual([a["nogipedia_rank"] for a in light], list(range(3, 13)))

    def test_fields(self) -> None:
        mikey = self.athletes[0]
        self.assertEqual(mikey["id"], "mikey_musumeci")
        self.assertEqual(mikey["nickname"], "Darth Rigatoni")
        self.assertEqual(mikey["styles"], ["Guard Player", "Leg Locker"])
        self.assertIn("Mikey Lock", mikey["signature"])
        oliver = next(a for a in self.athletes if a["id"] == "oliver_taza")
        self.assertEqual(oliver["nationalities"], ["ca", "lb"])

    def test_helpers(self) -> None:
        self.assertEqual(slug("Eoghan O'Flanagan"), "eoghan_o_flanagan")
        self.assertEqual(slug("Mica Galvão"), "mica_galvao")
        self.assertEqual(primary_team("Pedigo Submission Fighting (ex-Alliance / Marcelo Garcia)"), "Pedigo Submission Fighting")
        self.assertEqual(gym_id("Syndicate MMA / Checkmat"), "checkmat")
        self.assertEqual(gym_id("Kingsway Jiu-Jitsu (ex-New Wave / Carlsbad Jiu-Jitsu)"), "new_wave")
        self.assertEqual(gym_id("Pedigo Submission Fighting"), "")

    def test_design_fields_survive_a_rebuild(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            target = Path(tmp) / "athletes.json"
            data = build(DEFAULT_SOURCE, target)
            data["athletes"][0]["overall"] = 97
            data["athletes"][0]["appearance"] = {"face": 4}
            data["athletes"][0]["name"] = "Edited Name"
            target.write_text(json.dumps(data), encoding="utf-8")
            again = build(DEFAULT_SOURCE, target)
        self.assertEqual(again["athletes"][0]["overall"], 97)
        self.assertEqual(again["athletes"][0]["appearance"], {"face": 4})
        self.assertEqual(again["athletes"][0]["name"], "Mikey Musumeci")

    def test_committed_json_is_current(self) -> None:
        committed = json.loads(DEFAULT_TARGET.read_text(encoding="utf-8"))
        fresh = build(DEFAULT_SOURCE, DEFAULT_TARGET)
        self.assertEqual(committed, fresh, "run python3 tools/build_roster.py")


if __name__ == "__main__":
    unittest.main()
