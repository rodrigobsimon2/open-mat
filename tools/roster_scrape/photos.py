"""Download only the profile images indexed by roster_scrape, one queue per host."""
import re
import subprocess
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

CACHE = Path("analysis/cache/roster")


def photo_url(site, html):
    if site == "nogipedia":
        match = re.search(r'src="(/images/players/profile_pic/[\w.-]+)"', html)
        return "https://nogipedia.com" + match[1] if match else None
    match = re.search(r'property="og:image"\s+content="(https://www\.bjjheroes\.com/wp-content/uploads/[^"\s]+)"', html)
    return match[1] if match else None


def neutral_photos(cache=CACHE):
    """The neutral portrait of each athlete who has one, by roster id. The operator sends
    them (31/12/2026: "essas fotos neutras tem que ir no lugar dessas fotos que temos hoje");
    the photos read from the pages only stand for whoever has none.
    Example: neutral_photos()["middle_07"] -> <cache>/photos/neutras/middle_07.png"""
    folder = cache / "photos/neutras"
    return {path.stem: path for path in sorted(folder.glob("*")) if path.suffix in (".png", ".jpg")}


def replace_shapes(folder, fitted):
    """Swap the fitted heads <id>.bin of the folder for these, {roster id: bytes}. A head with
    its own skin beside it (<id>.webp) was moulded from a neutral portrait and stays.
    Example: replace_shapes(faces, {"heavy_12": b"..."}) -> ["heavy_12"]"""
    folder.mkdir(exist_ok=True)
    moulded = {path.stem for path in folder.glob("*.webp")}
    for old in folder.glob("*.bin"):
        if old.stem not in moulded:
            old.unlink()
    written = sorted(set(fitted) - moulded)
    for athlete in written:
        (folder / f"{athlete}.bin").write_bytes(fitted[athlete])
    return written


def fetch(site):
    folder = CACHE / "photos" / site
    folder.mkdir(parents=True, exist_ok=True)
    for line in (CACHE / "profiles.tsv").read_text().splitlines():
        athlete, page = line.split("\t")
        if not page.startswith(site + "/"):
            continue
        url = photo_url(site, (CACHE / page).read_text(errors="replace"))
        if not url:
            continue
        target = folder / Path(url).name
        if target.exists():
            continue
        print(athlete, url, flush=True)
        result = subprocess.run(["curl", "-fsS", "--max-time", "25", "--max-filesize",
                                 "12000000", "-A", "Mozilla/5.0 roster-reader", url], stdout=subprocess.PIPE)
        if result.returncode == 0 and result.stdout.startswith((b"\xff\xd8", b"\x89PNG", b"RIFF")):
            target.write_bytes(result.stdout)
        time.sleep(10 if site == "nogipedia" else 1)


if __name__ == "__main__":
    with ThreadPoolExecutor(2) as pool:
        list(pool.map(fetch, ["heroes", "nogipedia"]))
