"""Keep REA startup deadlines configurable without launching an analysis engine."""

import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path


class FakeReaCli:
    @staticmethod
    def install(root: Path) -> Path:
        """Expose a fake node that prints the deadline; e.g. install(temp_root)."""
        tools: Path = root / "tools"
        tools.mkdir()
        wrapper: Path = tools / "decompile"
        shutil.copyfile(Path(__file__).resolve().parents[1] / "tools/decompile", wrapper)
        fake_node: Path = tools / "node"
        fake_node.write_text(
            '#!/bin/sh\nprintf "%s\\n" "$REA_GHIDRA_STARTUP_TIMEOUT_MS"\n'
        )
        fake_node.chmod(0o700)
        return wrapper


class DecompileWrapperTests(unittest.TestCase):
    def test_default_and_operator_startup_deadlines_reach_rea(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            wrapper: Path = FakeReaCli.install(Path(directory))
            environment: dict[str, str] = {
                **os.environ,
                "PATH": f"{wrapper.parent}:/usr/bin:/bin",
                "REA_CLI_ENTRY": "fake-rea.mjs",
                "GHIDRA_INSTALL_DIR": "fake-ghidra",
                "JAVA_HOME": "fake-jdk",
            }
            for supplied, expected in (("", "300000"), ("900000", "900000")):
                with self.subTest(supplied=supplied):
                    environment["REA_GHIDRA_STARTUP_TIMEOUT_MS"] = supplied
                    result: subprocess.CompletedProcess[str] = subprocess.run(
                        ["/bin/sh", str(wrapper)],
                        env=environment, capture_output=True, text=True, check=True,
                    )
                    self.assertEqual(result.stdout.strip(), expected)
