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
