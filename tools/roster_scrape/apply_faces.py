"""Apply a local review to the generated roster. Each review line is
id filename shade hair_color haircut beard [eyes]. Use CAF indices, except shade 6-11
selects the darker base textures with the same 0-5 tints; eyes is a key of
CafProfile.EYE_NAMES. faces.py writes the file, and a line may be corrected by hand. Review the whole
photo for other people, hats and occlusion, and check the full ranking name.
"""
import json
import statistics
from pathlib import Path

if __package__:
    from .photos import CACHE
else:
    from photos import CACHE

ROSTER = Path("godot/assets/career/roster.json")


def reviewed(report, lines):
    selected = {}
    for line in lines:
        key, filename, *fields = line.split()
        shade, color, style, beard = map(int, fields[:4])
        eyes = fields[4] if len(fields) > 4 else "brown"
        beard_colour = int(fields[5]) if len(fields) > 5 else 0
        if eyes not in ("brown", "brownlight", "green", "blue", "grey"):
            raise ValueError(f"invalid eye colour: {line}")
        if key in selected:
            raise ValueError(f"duplicate review: {line}")
        if not (0 <= shade < 12 and 0 <= color <= 6 and 1 <= style <= 88
                and style not in range(43, 47) and 0 <= beard <= 16
                and 0 <= beard_colour <= 6):
            raise ValueError(f"invalid CAF choice: {line}")
        row, = [r for r in report[key] if Path(r["photo"]).name == filename]
        if row["reason"]:
            raise ValueError(f'{key}: {row["reason"]}')
        option = row["options"][shade // 6].copy()
        rms = option.pop("rms")
        if rms > 10:
            raise ValueError(f"{key}: {rms} px")
        option.pop("skin_error", None)
        option.update(skin_shade=shade % 6, hair_color=color, hair_style=style, beard=beard, eyes=eyes)
        if beard_colour:
            option["beard_color"] = beard_colour
        if (ROSTER.parent / "faces" / f"{key}.bin").exists():
            option["residual"] = key  # faces.py: what no slider reproduces of his head
        selected[key] = option, rms
    return selected


FIXES = Path(__file__).with_name("face_overrides.tsv")
CHOICES = {"face": 12, "skin_shade": 6, "hair_color": 7, "hair_style": 89, "beard": 17, "beard_color": 7}


def fixes(names, lines):
    """What the operator corrected by eye: {id: {key: value}}. A line is the id, the
    name it was written for and key=value pairs; a face slider takes -1..1, and
    country is the flag code of the roster line, outside the look."""
    out = {}
    for line in lines:
        if not line.strip() or line.startswith("#"):
            continue
        key, name, *pairs = line.split("\t")
        if names.get(key) != name:
            raise ValueError(f"{key} is {names.get(key)}, not {name}")
        out[key] = dict(pair.split("=") for pair in " ".join(pairs).split())
    return out


def corrected(look, changes):
    look = {**look, "shape": dict(look.get("shape", {}))}
    for key, value in changes.items():
        if key == "country":
            continue
        if key == "eyes":
            look[key] = value
        elif key in CHOICES:
            if not 0 <= int(value) < CHOICES[key]:
                raise ValueError(f"{key}={value}")
            look[key] = int(value)
        else:
            look["shape"][key] = max(-1.0, min(1.0, float(value)))
    return look


def main():
    report = json.loads((CACHE / "fits.json").read_text())
    names = json.loads((CACHE / "presets.json").read_text())["names"]
    selected = reviewed(report, (CACHE / "review.tsv").read_text().splitlines())
    source = ROSTER.read_text()
    athletes = json.loads(source)["athletes"]
    if {row["id"]: row["name"] for row in athletes} != names:
        raise ValueError("regenerate presets for this roster")
    excluded = CACHE / "excluded.tsv"
    notes = dict(line.split("\t", 1) for line in excluded.read_text().splitlines()) if excluded.exists() else {}
    reasons = {"pose": "Pose inválida", "angle": "Ângulo", "fit": "Erro de ajuste", "expression": "Expressão",
               "cropped": "Rosto cortado", "resolution": "Resolução baixa",
               "no single face": "Sem rosto único detectado", "": "Sem revisão"}
    by_hand = fixes(names, FIXES.read_text().splitlines()) if FIXES.exists() else {}
    summary = ["ID\tNome\tResultado\tErro RMS (px)"]
    output = []
    for line in source.splitlines():
        if line.lstrip().startswith('{"id":'):
            row = json.loads(line.rstrip(","))
            key = row["id"]
            status = "Sem foto"
            if report.get(key):
                status = notes.get(key, reasons[report[key][0]["reason"]])
            rms = ""
            look = row.get("look")
            if key in selected:
                look, rms = selected[key]
                status = "Ajustado"
            elif look is not None:
                status = "Ajuste anterior"
            if key in by_hand:
                look = corrected(look or {}, by_hand[key]) if look or set(by_hand[key]) - {"country"} else None
                status += ", corrigido à mão"
                if look is not None and (ROSTER.parent / "faces" / f"{key}.webp").exists():
                    look["residual"] = key  # a face from a neutral photo, with no fit of its own
            country = by_hand.get(key, {}).get("country")
            if country:  # a flag the scraper drew, where the operator knows the athlete
                line = line.replace(f'"country": "{row["country"]}"', f'"country": "{country}"')
            if look is not None and (key in selected or key in by_hand):
                prefix = line.rstrip(",")[:-1].split(', "look": ')[0]
                line = prefix + ', "look": ' + json.dumps(look, sort_keys=True, separators=(",", ":")) + "}" + ("," if line.endswith(",") else "")
            summary.append(f'{key}\t{names[key]}\t{status}\t{rms}')
        output.append(line)
    if len(summary) != len(athletes) + 1:
        raise ValueError("expected one generated row per line")
    (CACHE / "results.tsv").write_text("\n".join(summary) + "\n")
    ROSTER.write_text("\n".join(output) + "\n")
    if selected:
        print(len(selected), "fitted, median RMS", statistics.median(v[1] for v in selected.values()))


if __name__ == "__main__":
    main()
