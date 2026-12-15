import os
from pathlib import Path
import subprocess
import tempfile
import unittest


SETUP = Path(__file__).resolve().parents[1] / "tools/setup_mac.sh"
FUNCTIONS = SETUP.read_text().removesuffix('main "$@"\n')


class MacSoundtrackTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.tracks = self.root / "godot/assets/music/tracks"
        self.tracks.mkdir(parents=True)
        self.bin = self.root / "bin"
        self.bin.mkdir()
        self.env = dict(os.environ, PATH=f"{self.bin}:/usr/bin:/bin")

    def command(self, name, script):
        path = self.bin / name
        path.write_text("#!/bin/sh\nset -eu\n" + script)
        path.chmod(0o755)

    def setup_music(self):
        return subprocess.run(
            ["sh", "-c", FUNCTIONS + '\nBIN_DIR="$1/bin"; setup_soundtrack "$1"', "sh", self.root],
            env=self.env, capture_output=True, text=True,
        )

    def test_local_tracks_skip_install_and_download(self):
        self.command("curl", "exit 9")
        self.command("spotdl", "exit 9")
        (self.tracks / "Artista - Título.OGG").write_bytes(b"audio")
        self.assertEqual(self.setup_music().returncode, 0)

    def test_partial_download_is_kept_and_not_downloaded_again(self):
        self.command("ffmpeg", "exit 0")
        self.command("curl", "exit 9")
        self.command("spotdl", 'test "$1" = download\ntest "$2" = https://open.spotify.com/playlist/5AjcuSRKzGv6MCJuztRXSw\necho audio > track.mp3\necho missing > .spotdl-errors')
        result = self.setup_music()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("1 track(s) not found", result.stderr)
        self.assertFalse((self.tracks / ".spotdl-pending").exists())
        self.command("spotdl", "exit 9")
        self.assertEqual(self.setup_music().returncode, 0)

    def test_interrupted_download_retries_with_existing_spotdl(self):
        self.command("ffmpeg", "exit 0")
        self.command("curl", "exit 9")
        (self.tracks / "track.mp3").write_bytes(b"audio")
        (self.tracks / ".spotdl-pending").write_bytes(b"")
        self.command("spotdl", 'test -f track.mp3\necho audio > second.mp3')
        self.assertEqual(self.setup_music().returncode, 0)
        self.assertTrue((self.tracks / "second.mp3").is_file())
        self.assertFalse((self.tracks / ".spotdl-pending").exists())

    def test_music_failure_does_not_skip_the_import(self):
        main = SETUP.read_text().split("main() {", 1)[1]
        self.assertIn('setup_soundtrack "$root" || ', main)
        self.assertLess(main.index("setup_soundtrack"), main.index("import_project"))

    def test_empty_folder_installs_verified_binary(self):
        self.command("curl", """while [ "$1" != -o ]; do shift; done
printf '#!/bin/sh\nif [ "$1" = download ]; then echo audio > track.mp3; fi\n' > "$2"
""")
        self.command("shasum", 'echo invalid')
        self.assertNotEqual(self.setup_music().returncode, 0)
        self.assertFalse((self.bin / "spotdl").exists())
        self.command("shasum", 'echo 957bb335e773ab67fc7a65574b0465ad828849944025a84cdfc9466a4336e3bb')
        result = self.setup_music()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue((self.tracks / "track.mp3").is_file())

    def test_face_scan_failure_still_opens_the_game(self):
        main = SETUP.read_text().split("main() {", 1)[1]
        self.assertLess(main.index("import_project"), main.index("start_face_scan"))
        self.assertIn("continuing without Face Scan", main)
        self.assertLess(main.index('start_face_scan "$root"'), main.index("open_project"))

    def test_stop_leaves_other_processes_alone(self):
        work = self.root / "processor/models"
        work.mkdir(parents=True)
        other = subprocess.Popen(["/bin/sleep", "30"])
        self.addCleanup(other.kill)
        (work / "demo.pid").write_text(str(other.pid))
        result = subprocess.run(
            ["/bin/sh", "-c", FUNCTIONS + '\nstop_face_scan "$1"', "sh", self.root],
            capture_output=True, text=True,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIsNone(other.poll())
        self.assertFalse((work / "demo.pid").exists())

    def test_missing_tools_without_homebrew_are_named(self):
        result = subprocess.run(
            ["/bin/sh", "-c", FUNCTIONS + "\ninstall_tools"], env=dict(self.env, PATH=str(self.bin)),
            capture_output=True, text=True,
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("go node uv", result.stderr)

    def test_missing_tools_are_installed_with_homebrew(self):
        self.command("go", "exit 0")
        self.command("brew", 'echo "$@" > "%s/brew.txt"' % self.root)
        result = subprocess.run(
            ["/bin/sh", "-c", FUNCTIONS + "\ninstall_tools"], env=dict(self.env, PATH=str(self.bin) + ":/bin"),
            capture_output=True, text=True,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual((self.root / "brew.txt").read_text().split(), ["install", "node", "uv"])

    def published(self, text, call):
        env_file = self.root / "openmat.env"
        env_file.write_text(text)
        return subprocess.run(
            ["/bin/sh", "-c", FUNCTIONS + "\n" + call, "sh", self.root],
            env=dict(self.env, OPENMAT_ENV_FILE=str(env_file)), capture_output=True, text=True,
        )

    def test_published_settings_are_read_without_running_the_file(self):
        result = self.published('OPENMAT_SERVER="https://a.example"\n$(touch /nonexistent)\n',
                                "published_setting OPENMAT_SERVER")
        self.assertEqual(result.stdout.strip(), "https://a.example")
        self.assertEqual(result.stderr, "")

    def test_published_service_needs_https(self):
        result = self.published("OPENMAT_SERVER=http://a\n", 'start_face_scan "$1"')
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("expected https", result.stderr)

    def test_published_service_runs_nothing_on_this_computer(self):
        (self.root / "godot").mkdir(exist_ok=True)
        before = {path.name for path in self.root.iterdir()}
        result = self.published("OPENMAT_SERVER=https://a.example\n", 'start_face_scan "$1"')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('server="https://a.example"', (self.root / "godot/account_server.cfg").read_text())
        self.assertEqual({path.name for path in self.root.iterdir()} - before, {"openmat.env"})

