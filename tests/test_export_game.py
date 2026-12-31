import configparser
import hashlib
import json
import os
import re
import struct
from pathlib import Path
import subprocess
import tempfile
import unittest
import zipfile


ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/export_game.sh"
FUNCTIONS = SCRIPT.read_text().removesuffix('main "$@"\n')
SETTINGS = "[application]\nconfig/name=\"Open Mat\"\n\n[rendering]\nrenderer/rendering_method=\"forward_plus\"\n"


class ExportGameTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.bin = self.root / "bin"
        self.bin.mkdir()
        self.cache = self.root / "cache"
        self.cache.mkdir()
        self.templates = self.root / "templates"
        self.env = dict(os.environ, PATH=f"{self.bin}:/usr/bin:/bin", HOME=str(self.root))

    def run_sh(self, call, before=""):
        return subprocess.run(
            ["/bin/sh", "-c", FUNCTIONS + f'\nCACHE="{self.cache}"; TEMPLATE_DIR="{self.templates}"\n' + before + call,
             "sh", str(self.root)],
            env=self.env, capture_output=True, text=True,
        )

    def command(self, name, script):
        path = self.bin / name
        path.write_text("#!/bin/sh\n" + script)
        path.chmod(0o755)

    def test_etc2_astc_switch_is_added_once_under_rendering(self):
        settings = self.root / "project.godot"
        settings.write_text(SETTINGS)
        for _ in range(2):
            result = self.run_sh('enable_etc2_astc "$1"')
            self.assertEqual(result.returncode, 0, result.stderr)
        text = settings.read_text()
        self.assertEqual(text.count("textures/vram_compression/import_etc2_astc=true"), 1)
        self.assertIn("[rendering]\ntextures/vram_compression/import_etc2_astc=true\n", text)

    def test_project_without_rendering_section_is_refused(self):
        (self.root / "project.godot").write_text("[application]\n")
        result = self.run_sh('enable_etc2_astc "$1"')
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("no [rendering] section", result.stderr)

    def test_server_file_matches_setup_mac(self):
        result = self.run_sh('write_server "$1" https://a.example')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual((self.root / "account_server.cfg").read_text(), '[account]\nserver="https://a.example"\n')
        self.assertEqual(self.run_sh('write_server "$1" ""').returncode, 0)
        self.assertFalse((self.root / "account_server.cfg").exists())

    def test_update_key_is_written_only_with_a_server(self):
        self.run_sh('write_server "$1" https://a.example abc')
        self.assertIn('[updates]\nkey="abc"\n', (self.root / "account_server.cfg").read_text())
        self.assertEqual(self.run_sh('write_server "$1" "" abc').returncode, 0)
        self.assertFalse((self.root / "account_server.cfg").exists())

    def test_update_json_describes_both_packs(self):
        (self.root / "windows").mkdir()
        (self.root / "windows/OpenMat.pck").write_bytes(b"windows pack")
        with zipfile.ZipFile(self.root / "OpenMat-macos.zip", "w") as archive:
            archive.writestr("Open Mat.app/Contents/Resources/Open Mat.pck", b"mac pack")
            archive.writestr("Open Mat.app/Contents/Info.plist", b"")
        result = self.run_sh('write_update "$1" 0.2.0 7')
        self.assertEqual(result.returncode, 0, result.stderr)
        update = json.loads((self.root / "update.json").read_text())
        self.assertEqual((update["version"], update["build"], update["engine"]), ("0.2.0", 7, "4.7.2"))
        self.assertEqual((self.root / "OpenMat-macos.pck").read_bytes(), b"mac pack")
        self.assertEqual(update["platforms"]["windows"], {
            "file": "OpenMat-windows.pck", "size": 12, "sha256": hashlib.sha256(b"windows pack").hexdigest()})

    def test_plain_http_server_is_refused(self):
        result = self.run_sh('write_server "$1" http://a.example')
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("https://", result.stderr)

    def fake_templates(self):
        tpz = self.cache / "Godot_v4.7.2-stable_export_templates.tpz"
        with zipfile.ZipFile(tpz, "w") as archive:
            for name in ["macos.zip", "windows_release_x86_64.exe", "version.txt", "linux_release.x86_64"]:
                archive.writestr("templates/" + name, name)
        return hashlib.sha512(tpz.read_bytes()).hexdigest()

    def test_only_the_used_templates_are_extracted(self):
        digest = self.fake_templates()
        self.command("curl", "exit 9")
        result = self.run_sh("install_templates", f'TEMPLATES_SHA512="{digest}"\n')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(sorted(p.name for p in self.templates.iterdir()),
                         ["macos.zip", "version.txt", "windows_release_x86_64.exe"])

    def test_templates_with_another_digest_are_deleted(self):
        self.fake_templates()
        self.command("curl", "exit 9")
        result = self.run_sh("install_templates", 'TEMPLATES_SHA512="0"\n')
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("SHA-512 mismatch", result.stderr)
        self.assertFalse((self.cache / "Godot_v4.7.2-stable_export_templates.tpz").exists())

    def test_pinned_godot_is_used_without_download(self):
        self.command("curl", "exit 9")
        self.command("old_godot", "echo 4.6.1.stable.official")
        self.command("godot", "echo 4.7.2.stable.official.ed1daf0bf")
        result = self.run_sh("find_godot", f'GODOT="{self.bin}/old_godot"\n')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), str(self.bin / "godot"))

    def smoke(self, output):
        self.command("fake_godot", f"cat <<'EOF'\n{output}\nEOF\n")
        pck = self.root / "build/windows/OpenMat.pck"
        pck.parent.mkdir(parents=True)
        pck.write_bytes(b"pack")
        return self.run_sh(f'smoke_test "{self.bin}/fake_godot" "{pck}"')

    def test_smoke_test_accepts_a_clean_run(self):
        result = self.smoke("Godot Engine v4.7.2.stable.official")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertFalse((self.root / "build/smoke").exists())

    def test_smoke_test_fails_on_a_missing_library(self):
        result = self.smoke("ERROR: Can't open dynamic library, file not found: 'addons/debug_drawer/./bin/linux/libDebug-Drawer.so'.")
        self.assertNotEqual(result.returncode, 0)

    def test_the_diagnosis_library_is_left_out(self):
        addon = self.root / "addons/debug_drawer"
        (addon / "bin").mkdir(parents=True)
        (self.root / "addons/raw_files").mkdir()
        (self.root / ".godot").mkdir()
        (self.root / ".godot/extension_list.cfg").write_text("res://addons/debug_drawer/debug_drawer.gdextension\n")
        result = self.run_sh('drop_diagnostics "$1"')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertFalse(addon.exists())
        self.assertFalse((self.root / ".godot/extension_list.cfg").exists())
        self.assertTrue((self.root / "addons/raw_files").exists())

    def test_windows_build_is_the_game_and_its_pack(self):
        folder = self.root / "windows"
        folder.mkdir()
        for name in ["OpenMat.exe", "OpenMat.pck"]:
            (folder / name).write_bytes(b"x")
        self.assertEqual(self.run_sh('check_windows_files "$1/windows"').returncode, 0)
        (folder / "Debug-Drawer.dll").write_bytes(b"x")
        result = self.run_sh('check_windows_files "$1/windows"')
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Debug-Drawer.dll", result.stderr)

    def test_checksums_cover_every_published_file(self):
        published = ["OpenMat-macos.zip", "OpenMat-windows.zip", "OpenMat-macos.pck", "OpenMat-windows.pck", "update.json"]
        (self.root / "windows").mkdir()
        for name in published + ["windows/OpenMat.exe"]:
            (self.root / name).write_bytes(name.encode())
        result = self.run_sh('write_checksums "$1"')
        self.assertEqual(result.returncode, 0, result.stderr)
        lines = dict(reversed(line.split("  ")) for line in (self.root / "SHA256SUMS.txt").read_text().splitlines())
        self.assertEqual(sorted(lines), sorted(published + ["OpenMat.exe"]))
        self.assertEqual(lines["OpenMat-windows.zip"], hashlib.sha256(b"OpenMat-windows.zip").hexdigest())
        self.assertEqual(lines["OpenMat.exe"], hashlib.sha256(b"windows/OpenMat.exe").hexdigest())
        workflow = (ROOT / ".github/workflows/release.yml").read_text()
        for name in published + ["SHA256SUMS.txt"]:
            self.assertGreaterEqual(workflow.count(name), 2, name)

    def test_smoke_test_fails_on_a_script_error(self):
        result = self.smoke("SCRIPT ERROR: Parse Error: Identifier \"CareerIcons\" not declared.")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("CareerIcons", result.stderr)
        self.assertIn("reported errors", result.stderr)

    def raw_files(self, missing):
        """check_raw_files with a Godot that lists two files and finds all but `missing`."""
        (self.root / "build").mkdir()
        self.command("fake_godot", 'case "$*" in *--list*) printf "Godot Engine\\nraw res://a.svg\\nraw res://b.mp3\\n"; exit 0;; esac\n'
                     + (f'echo "{missing} is not in the pack"; exit 1' if missing else 'test -s "$7"'))
        return self.run_sh(f'check_raw_files "{self.bin}/fake_godot" "$1" "$1/build/OpenMat.pck"')

    def test_icons_and_songs_are_looked_for_in_the_pack(self):
        result = self.raw_files("")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("2 raw files are in the pack", result.stdout)
        self.assertEqual((self.root / "raw_files.txt").read_text(), "res://a.svg\nres://b.mp3\n")

    def test_a_pack_without_the_songs_is_refused(self):
        result = self.raw_files("res://b.mp3")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("res://b.mp3 is not in the pack", result.stderr)

    def test_small_tmp_is_refused_before_exporting(self):
        result = self.run_sh('check_temp_space "$1/bin/godot"', "TEMP_NEEDED_KB=999999999999\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("/tmp has", result.stderr)

    def test_self_contained_editor_skips_the_tmp_check(self):
        (self.bin / "._sc_").write_bytes(b"")
        result = self.run_sh('check_temp_space "$1/bin/godot"', "TEMP_NEEDED_KB=999999999999\n")
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_version_comes_from_project_godot(self):
        (self.root / "project.godot").write_text('[application]\nconfig/name="Open Mat"\nconfig/version="0.4.12"\n')
        result = self.run_sh('project_version "$1"')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), "0.4.12")

    def test_version_that_is_not_three_numbers_is_refused(self):
        for version in ["", "1.0", "1.0.0-beta", "v1.0.0"]:
            (self.root / "project.godot").write_text(f'[application]\nconfig/version="{version}"\n')
            result = self.run_sh('project_version "$1"')
            self.assertNotEqual(result.returncode, 0, version)
            self.assertIn("three numbers", result.stderr)

    def test_build_number_reaches_project_godot_once(self):
        (self.root / "export_presets.cfg").write_text((ROOT / "godot/export_presets.cfg").read_text())
        settings = self.root / "project.godot"
        settings.write_text('[application]\nconfig/version="0.4.12"\n')
        for build in ["41", "42"]:
            result = self.run_sh(f'stamp_version "$1" 0.4.12 {build}')
            self.assertEqual(result.returncode, 0, result.stderr)
        parsed = configparser.ConfigParser(interpolation=None)
        parsed.read_string(settings.read_text())
        self.assertEqual(parsed["open_mat"]["build"], "42")
        self.assertEqual(settings.read_text().count("[open_mat]"), 1)

    def test_version_and_build_reach_both_presets(self):
        presets = self.root / "export_presets.cfg"
        presets.write_text((ROOT / "godot/export_presets.cfg").read_text())
        (self.root / "project.godot").write_text('[application]\nconfig/version="0.4.12"\n')
        result = self.run_sh('stamp_version "$1" 0.4.12 42')
        self.assertEqual(result.returncode, 0, result.stderr)
        text = presets.read_text()
        for line in ['application/short_version="0.4.12"', 'application/version="42"',
                     'application/file_version="0.4.12.42"', 'application/product_version="0.4.12.42"']:
            self.assertIn(line, text)
        self.assertNotEqual(self.run_sh('stamp_version "$1" 0.4.12 abc').returncode, 0)

    def test_site_shows_the_project_version(self):
        settings = (ROOT / "godot/project.godot").read_text()
        version = settings.split('config/version="', 1)[1].split('"', 1)[0]
        for path, heading in (("site/index.html", "Versão"), ("site/en/index.html", "Version")):
            page = (ROOT / path).read_text()
            self.assertIn(f"{heading} {version}", page)
            self.assertEqual(set(re.findall(r"\b\d+\.\d+\.\d+\b", page)), {version})

    def test_site_offers_the_mac_disk_image(self):
        # Operator, 17/12/2026: the zip downloaded from the site came out as
        # "Open Mat.download"; the release workflow builds and publishes the .dmg.
        workflow = (ROOT / ".github/workflows/release.yml").read_text()
        self.assertIn("hdiutil create", workflow)
        self.assertRegex(workflow, r'gh release create "\$tag" OpenMat-macos\.dmg ')
        self.assertIn("needs: [build, dmg, defender]", workflow)
        for path in ("site/index.html", "site/en/index.html"):
            page = (ROOT / path).read_text()
            self.assertIn("releases/download/latest/OpenMat-macos.dmg", page)
            self.assertNotIn("OpenMat-macos.zip", page)

    def test_site_plays_one_light_trailer_in_both_languages(self):
        # Operator, 31/12/2026: the trailer goes on the site. It loads on the click
        # only, and each page says that its scenes were remade with AI.
        film = ROOT / "site/trailer.mp4"
        self.assertLess(film.stat().st_size, 30_000_000)
        self.assertTrue((ROOT / "site/trailer.jpg").is_file())
        for path, folder, note in (("site/index.html", "", "inteligência artificial"),
                                   ("site/en/index.html", "../", "artificial intelligence")):
            page = (ROOT / path).read_text()
            section = page.split('id="trailer"', 1)[1].split("</section>", 1)[0]
            self.assertIn(f'src="{folder}trailer.mp4" poster="{folder}trailer.jpg"', section)
            self.assertIn('preload="none"', section)
            self.assertIn(note, section)
            self.assertIn("[data-trailer]", page)

    def test_presets_are_the_ones_the_script_exports(self):
        presets = configparser.ConfigParser(comment_prefixes=(";",), interpolation=None)
        presets.read(ROOT / "godot/export_presets.cfg")
        names = {presets[s]["name"].strip('"'): presets[s] for s in presets.sections() if s.count(".") == 1}
        self.assertEqual(sorted(names), ["Windows Desktop", "macOS"])
        for name, preset in names.items():
            self.assertIn(f'"{name}"', SCRIPT.read_text())
            self.assertIn("account_server.cfg", preset["include_filter"])
        self.assertEqual(presets["preset.0.options"]["binary_format/architecture"], '"universal"')
        self.assertEqual(presets["preset.1.options"]["binary_format/embed_pck"], "false")

    def test_both_builds_carry_the_logo_icon(self):
        presets = (ROOT / "godot/export_presets.cfg").read_text()
        settings = (ROOT / "godot/project.godot").read_text()
        icons = ROOT / "godot/assets/app"
        for line in ['application/icon="res://assets/app/icon.ico"', 'application/icon="res://assets/app/icon.icns"']:
            self.assertIn(line, presets)
        for line in ['config/icon="res://assets/app/icon.png"', 'config/windows_native_icon="res://assets/app/icon.ico"',
                     'config/macos_native_icon="res://assets/app/icon.icns"']:
            self.assertIn(line, settings)
        ico = (icons / "icon.ico").read_bytes()
        kind, count = struct.unpack_from("<HH", ico, 2)
        sizes = [ico[6 + 16 * index] or 256 for index in range(count)]
        self.assertEqual((kind, sizes), (1, [16, 24, 32, 48, 64, 128, 256]))
        self.assertEqual((icons / "icon.icns").read_bytes()[:4], b"icns")
        self.assertEqual(struct.unpack_from(">II", (icons / "icon.png").read_bytes(), 16), (1024, 1024))


if __name__ == "__main__":
    unittest.main()
