"""Independent synthetic fixtures for empty-stadium extraction and provenance."""

from __future__ import annotations

import contextlib
import io
import json
import struct
import tempfile
import unittest
from dataclasses import replace
from pathlib import Path
from unittest.mock import patch

from tools.export_stadium_assets import (
    StageSource,
    _bundle_manifest,
    _write_json,
    decode_stadium_part,
    export_from_inventory,
    export_stadium_bundle,
    global_texture_names,
    main,
    material_mapping,
    mirror_seating_half,
    model_bounds_m,
    read_stage_source,
    select_stadium_parts,
    source_inventory,
)
from tools.jboy_to_glb import JboyFormatError, JboyMesh, JboyModel


def venue_header() -> bytes:
    header = [0] * 16
    header[0] = int.from_bytes(b"JBOY", "big")
    header[9], header[11], header[12], header[13] = 2, 56, 88, 1
    return (
        struct.pack(">16I", *header)
        + b"floor".ljust(16, b"\0")
        + b"chair_02".ljust(16, b"\0")
    )


def triangle_model() -> JboyModel:
    mesh = JboyMesh(
        0,
        "yVBackgroundA",
        1,
        ((100, 0, 200), (200, -100, 200), (100, 0, 300)),
        ((1, 0, 0),) * 3,
        ((0, 0), (1, 0), (0, 1)),
        ((0, 0, 0, 0),) * 3,
        ((1, 0, 0, 0),) * 3,
        (0, 1, 2),
    )
    return JboyModel((), (mesh,), ("truncated",))


def pack_pac(members: list[tuple[str, bytes]]) -> bytes:
    offset = 16 + len(members) * 32
    entries: list[bytes] = []
    payload: list[bytes] = []
    for filename, blob in members:
        name, ext = filename.rsplit(".", 1)
        entries.append(
            name.encode().ljust(16, b"\0")
            + ext.encode().ljust(4, b"\0")
            + struct.pack(">3I", len(blob), offset, 0)
        )
        payload.append(blob)
        offset += len(blob)
    return struct.pack(">4I", len(members), 0x10000, 0, 16) + b"".join(
        entries + payload
    )


def venue_fixture() -> bytes:
    dds = bytearray(128)
    dds[:4] = b"DDS "
    struct.pack_into("<I", dds, 4, 124)
    struct.pack_into("<6I", dds, 8, 0x81007, 4, 4, 8, 0, 1)
    struct.pack_into("<I", dds, 76, 32)
    struct.pack_into("<I", dds, 80, 4)
    dds[84:88] = b"DXT1"
    texture = pack_pac([("chair_02.dds", bytes(dds) + b"\0" * 8)])
    return pack_pac(
        [
            ("0000.ymx", venue_header()),
            ("0000_m.ymx", venue_header()),
            ("0000_aud.ydp", b"audience pool"),
            ("0000.tex", texture),
        ]
    )


class FakeJboyDecoder:
    def __call__(self, _blob: bytes) -> JboyModel:
        return triangle_model()


class FakeStadiumExporter:
    def __init__(self) -> None:
        self.arguments: tuple[Path, str, Path] | None = None

    def __call__(self, inventory: Path, stage: str, output: Path) -> dict[str, object]:
        self.arguments = (inventory, stage, output)
        return {
            "source_stage": stage,
            "meshes": 3,
            "mapped_materials": 3,
            "glb_bytes": 400,
        }


class TestExportStadiumAssets(unittest.TestCase):
    def test_global_texture_count_comes_from_validated_full_table(self) -> None:
        self.assertEqual(global_texture_names(venue_header()), ("floor", "chair_02"))
        invalid = bytearray(venue_header())
        struct.pack_into(">I", invalid, 9 * 4, 10)
        with self.assertRaisesRegex(JboyFormatError, "count 10"):
            global_texture_names(bytes(invalid))
        with self.assertRaisesRegex(JboyFormatError, "expected >=64-byte JBOY"):
            global_texture_names(b"NOPE")

    def test_decoder_fixes_global_indices_and_rejects_invalid_material(self) -> None:
        decoded = decode_stadium_part(venue_header(), FakeJboyDecoder())
        self.assertEqual(decoded.textures, ("floor", "chair_02"))
        self.assertEqual(decoded.meshes[0].diffuse_tex_index, 1)
        bad_model = replace(
            decoded, meshes=(replace(decoded.meshes[0], diffuse_tex_index=3),)
        )
        with self.assertRaisesRegex(JboyFormatError, "diffuse index 3"):
            decode_stadium_part(venue_header(), lambda _blob: bad_model)

    def test_reflection_preserves_uv_and_reverses_normals_and_winding(self) -> None:
        model = triangle_model()
        mirrored = mirror_seating_half(model)
        self.assertEqual(mirrored.meshes[0].positions_cm[0], (-100, 0, 200))
        self.assertEqual(mirrored.meshes[0].normals[0], (-1, 0, 0))
        self.assertEqual(mirrored.meshes[0].triangles, (0, 2, 1))
        self.assertEqual(mirrored.meshes[0].uvs, model.meshes[0].uvs)
        self.assertEqual(mirrored.meshes[0].diffuse_tex_index, 1)

    def test_selection_omits_audience_and_completes_only_seating_half(self) -> None:
        parts = select_stadium_parts(venue_fixture(), "0000", FakeJboyDecoder())
        self.assertEqual(
            [name for name, _ in parts], ["0000", "0000_m", "0000_m_mirror"]
        )
        with self.assertRaisesRegex(ValueError, "expected 9999.ymx"):
            select_stadium_parts(venue_fixture(), "9999", FakeJboyDecoder())

    def test_geometry_bounds_match_glb_meter_and_axis_conversion(self) -> None:
        self.assertEqual(
            model_bounds_m(triangle_model()),
            {"min": [1.0, 0.0, -3.0], "max": [2.0, 1.0, -2.0]},
        )
        with self.assertRaisesRegex(ValueError, "vertices 0"):
            model_bounds_m(JboyModel((), (), ()))

    def test_material_mapping_is_case_insensitive_and_has_no_substitute(self) -> None:
        model = replace(triangle_model(), textures=("floor", "chair_02"))
        self.assertEqual(
            material_mapping(model, ["CHAIR_02.dds"]), {"Mesh_0": "CHAIR_02.dds"}
        )
        self.assertEqual(material_mapping(model, ["unrelated.dds"]), {})

    def test_export_retains_provenance_and_real_texture_mapping(self) -> None:
        source = StageSource("DAT/stage/0000.pac", "fixture.iso", 11, venue_fixture())
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)
            report = export_stadium_bundle(source, output, FakeJboyDecoder())
            self.assertEqual(report["meshes"], 3)
            self.assertEqual(report["mapped_materials"], 3)
            self.assertEqual(report["alpha_meshes"], ["Mesh_0", "Mesh_1", "Mesh_2"])
            self.assertEqual(report["omitted_entries"], ["0000_aud.ydp"])
            self.assertEqual(len(report["source_pac_sha256"]), 64)
            self.assertEqual(
                json.loads((output / "stadium_materials.json").read_text()),
                {
                    "Mesh_0": "chair_02.dds",
                    "Mesh_1": "chair_02.dds",
                    "Mesh_2": "chair_02.dds",
                },
            )
            self.assertEqual((output / "stadium.glb").read_bytes()[:4], b"glTF")
            self.assertEqual(json.loads((output / "manifest.json").read_text()), report)
            self.assertEqual(
                len(json.loads((output / "source_inventory.json").read_text())), 4
            )
            _write_json(output / "standalone.json", {"valid": True})
            self.assertEqual(
                json.loads((output / "standalone.json").read_text()), {"valid": True}
            )

    def test_inventory_reads_exact_member_and_detects_missing_or_truncated_iso(
        self,
    ) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            iso = root / "fixture.iso"
            iso.write_bytes(b"padding1234" + venue_fixture())
            inventory = root / "inventory.json"
            inventory.write_text(
                json.dumps(
                    {
                        "source": str(iso),
                        "entries": [
                            {
                                "path": "DAT/stage/0000.pac",
                                "directory": False,
                                "iso_offset": 11,
                                "size": len(venue_fixture()),
                            }
                        ],
                    }
                )
            )
            source = read_stage_source(inventory, "DAT/stage/0000.pac")
            self.assertEqual(source.blob, venue_fixture())
            with self.assertRaisesRegex(ValueError, "expected a file"):
                read_stage_source(inventory, "DAT/stage/missing.pac")
            iso.write_bytes(b"padding1234")
            with self.assertRaisesRegex(ValueError, "stage bytes 0"):
                read_stage_source(inventory, "DAT/stage/0000.pac")

    def test_export_from_inventory_and_cli_forward_paths(self) -> None:
        source = StageSource("DAT/stage/0000.pac", "fixture.iso", 0, venue_fixture())
        with tempfile.TemporaryDirectory() as directory:
            with patch(
                "tools.export_stadium_assets.read_stage_source", return_value=source
            ), patch(
                "tools.export_stadium_assets.export_stadium_bundle",
                return_value={"ok": True},
            ) as exporter:
                self.assertEqual(
                    export_from_inventory(
                        Path("inventory"), source.stage_path, Path(directory)
                    ),
                    {"ok": True},
                )
                exporter.assert_called_once_with(source, Path(directory))
        fake = FakeStadiumExporter()
        with patch("tools.export_stadium_assets.export_from_inventory", fake), patch(
            "sys.argv",
            [
                "export-stadium",
                "/tmp/output",
                "--inventory",
                "/tmp/inventory",
                "--stage",
                "DAT/stage/0100.pac",
            ],
        ), contextlib.redirect_stdout(io.StringIO()) as captured:
            main()
        self.assertEqual(
            fake.arguments,
            (Path("/tmp/inventory"), "DAT/stage/0100.pac", Path("/tmp/output")),
        )
        self.assertIn("3 meshes", captured.getvalue())

    def test_member_inventory_hashes_actual_payload(self) -> None:
        report = source_inventory(pack_pac([("x.dat", b"xyz")]))
        self.assertEqual(report[0]["filename"], "x.dat")
        self.assertEqual(report[0]["bytes"], 3)
        self.assertEqual(len(report[0]["sha256"]), 64)


if __name__ == "__main__":
    unittest.main()
