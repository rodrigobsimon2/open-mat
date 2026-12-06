"""Report of a clip_match table: timeline per fighter and what the game lacks.

python3 analysis/motion_assets/xenia_runtime/clip_timeline.py \
    analysis/cache/stream1_clips.tsv > analysis/motion_assets/xenia_runtime/stream1/clips_timeline.txt
A motion counts as "no jogo" when a playable route or idle plays it, or a game
script or asset list names it (walks, ceremony, turtle side...); the catalog
and command tables list every motion and do not count.
Runs: same motion, mean per-bone error under 9°, at least 6 frames (0.2 s).
"""
import collections
import csv
import json
import statistics
import subprocess
import sys

MAX_DEG = 9.0
MIN_FRAMES = 6
BANDS = {0: "em pé", 1: "clinch", 2: "chão", 3: "finalização"}


def motion(name):
    mpc, path = name.split(":", 1)
    parts = path.split("/")
    return mpc, "".join(parts[:-1]), parts[-1][2:]


def runs(rows):
    out, k = [], 0
    while k < len(rows):
        if float(rows[k]["degrees"]) >= MAX_DEG:
            k += 1
            continue
        mpc, m, track = motion(rows[k]["clip"])
        j = k
        while j + 1 < len(rows) and motion(rows[j + 1]["clip"])[1] == m and float(rows[j + 1]["degrees"]) < MAX_DEG:
            j += 1
        if j - k + 1 >= MIN_FRAMES:
            out.append({"motion": m, "mpc": mpc, "track": track, "start": k, "end": j,
                        "mirror": rows[k]["mirrored"] == "1",
                        "deg": statistics.median(float(r["degrees"]) for r in rows[k:j + 1])})
        k = j + 1
    return out


def what(m, catalog, acno):
    c = catalog.get(m)
    if c:
        return f"{c['start_state']} -> {c['end_state'] or 'fica na posição'} ({c['category']})"
    a = acno.get(m)
    if a is None:
        return "sem registro nas tabelas"
    if a >= 100000:
        return f"ação {a} ({BANDS.get(a // 100000, '?')})"
    return f"ação {a} ({'em pé' if a < 6000 else 'DOWN' if a < 7000 else 'outra'})"


def used_in_game(motions):
    """Motions a playable route plays, or that a game file other than the
    catalog and command tables (which list everything) names."""
    routes = json.load(open("godot/assets/original_routes.json"))
    found = {r["clip"][:5] for r in routes["routes"] if r.get("playable")}
    found |= {v["idle"][:5] for v in routes["states"].values() if v.get("idle")}
    skip = ["--exclude=grappling_catalog.json", "--exclude=original_commands.json", "--exclude=original_routes.json"]
    for m in motions:
        if m in found:
            continue
        hit = subprocess.run(["grep", "-rlq", m, "godot/arena", "godot/grappling", "godot/assets", "--include=*.gd", "--include=*.json", *skip], check=False)
        if hit.returncode == 0:
            found.add(m)
    return found & set(motions)


def main(path):
    rows = list(csv.DictReader(open(path), delimiter="\t"))
    catalog = {}
    for t in json.load(open("godot/assets/grappling_catalog.json"))["techniques"]:
        catalog.setdefault((t.get("variant") or t.get("motion") or "")[:5], t)
    acno = {}
    for r in json.load(open("analysis/motion_assets/action_numbers.json"))["acno"]:
        acno.setdefault(r["name"][:5], r["number"])
    by = {o: [r for r in rows if r["object"] == o] for o in sorted({r["object"] for r in rows})}
    seconds = [float(r["seconds"]) for r in next(iter(by.values()))]
    all_runs = {o: runs(rs) for o, rs in by.items()}
    time = collections.Counter()
    for rs in all_runs.values():
        for r in rs:
            time[r["motion"]] += r["end"] - r["start"] + 1
    used = used_in_game(time)
    print(f"# {path}: clipe original de cada trecho (tools/clip_match; erro < {MAX_DEG}° por osso, trechos >= 0,2 s)")
    for o, rs in by.items():
        e = [float(r["degrees"]) for r in rs]
        print(f"# objeto {o}: {100 * sum(x < MAX_DEG for x in e) / len(e):.0f}% reconhecido, mediana {statistics.median(e):.1f}°, "
              f"espelhado {100 * sum(r['mirrored'] == '1' for r in rs) / len(rs):.0f}%")
    print(f"\nmovimentos: {len(time)}; no jogo: {len(used)}; faltam: {len(time) - len(used)}")
    print("\nfaltam no jogo (tempo tocado, erro mediano, pacote, o que é):")
    for m in sorted((m for m in time if m not in used), key=lambda m: -time[m]):
        mpcs = sorted({r["mpc"] for rs in all_runs.values() for r in rs if r["motion"] == m})
        deg = statistics.median(r["deg"] for rs in all_runs.values() for r in rs if r["motion"] == m)
        print(f"  {m} {time[m] / 30:5.1f}s {deg:4.1f}° [{', '.join(mpcs)}] {what(m, catalog, acno)}")
    for o, rs in all_runs.items():
        print(f"\nlinha do tempo, objeto {o}:")
        for r in rs:
            print(f"{seconds[r['start']]:7.1f}-{seconds[r['end']]:7.1f}s {r['motion']} {r['track']}{' esp' if r['mirror'] else '    '} "
                  f"{r['deg']:4.1f}° {'jogo ' if r['motion'] in used else 'FALTA'} {what(r['motion'], catalog, acno)}")


if __name__ == "__main__":
    main(sys.argv[1])
