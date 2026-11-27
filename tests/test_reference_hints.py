"""Keep external hints separate from gameplay hooks and verify actual pointer words."""

import struct
import unittest

from tools.reference_hints import (
    PointerAnnotation,
    RuntimeSpan,
    check_pointer_annotation,
    describe_hint_boundaries,
    read_function_hints,
    read_pointer_annotations,
    read_runtime_spans,
)
from tools.xex_image import ImageLayout, ImageSection


class FakeReferenceImage:
    @staticmethod
    def build() -> tuple[bytearray, ImageLayout]:
        """Make two code extents and a stored pointer; e.g. FakeReferenceImage.build()."""
        image: bytearray = bytearray(128)
        struct.pack_into(">I", image, 4, 0x1040)
        struct.pack_into(">4I", image, 32, 0x1040, 0x40000401, 0x1050, 0x40000401)
        layout = ImageLayout(
            0x1000,
            0x1040,
            (
                ImageSection(".rdata", 0, 16, 0x40000040),
                ImageSection(".pdata", 32, 16, 0x40000040),
                ImageSection(".text", 64, 64, 0x60000020),
            ),
        )
        return image, layout


class ReferenceHintsTests(unittest.TestCase):
    def test_both_table_styles_exclude_modification_hooks(self) -> None:
        inline: str = (
            '\ufeff[functions]\n0x1040 = { name = "a" }\n[[midasm_hook]]\naddress = 0x1080\n'
        )
        dotted: str = '[functions."0x1040"]\nname = "a"\n'
        self.assertEqual(read_function_hints(inline), (0x1040,))
        self.assertEqual(read_function_hints(dotted), (0x1040,))

    def test_bad_addresses_and_normalized_duplicates_are_rejected(self) -> None:
        for key in ('"wrong"', '"0x1041"', '"0x100000000"'):
            with self.subTest(key=key), self.assertRaises(ValueError):
                read_function_hints(f"[functions]\n{key} = {{}}")
        with self.assertRaisesRegex(ValueError, "distinct numeric"):
            read_function_hints("[functions]\n0x1040 = {}\n0x00001040 = {}")
        with self.assertRaisesRegex(ValueError, "expected a TOML table"):
            read_function_hints('functions = ["0x1040"]')

    def test_data_notes_are_verified_against_bytes(self) -> None:
        source: str = (
            "[functions]\n0x1040 = {} # data ref @1004, owner 1030\n0x1050 = {} # code ref @1070, owner 1030\n"
        )
        notes = read_pointer_annotations(source)
        self.assertEqual(notes, (PointerAnnotation(0x1040, 0x1004, 0x1030, 2),))
        image, layout = FakeReferenceImage.build()
        self.assertTrue(
            check_pointer_annotation(bytes(image), layout, notes[0]).matches
        )
        image[7] ^= 4
        self.assertFalse(
            check_pointer_annotation(bytes(image), layout, notes[0]).matches
        )

    def test_unmapped_and_unaligned_pointer_locations_are_rejected(self) -> None:
        image, layout = FakeReferenceImage.build()
        for pointer in (0x1010, 0x1005, 0x2000):
            with self.subTest(pointer=pointer), self.assertRaisesRegex(
                ValueError, "expected aligned word"
            ):
                check_pointer_annotation(
                    bytes(image), layout, PointerAnnotation(0x1040, pointer, 0, 1)
                )

    def test_pdata_distinguishes_entries_interiors_and_exclusive_ends(self) -> None:
        image, layout = FakeReferenceImage.build()
        spans = read_runtime_spans(bytes(image), layout)
        self.assertEqual(
            spans, (RuntimeSpan(0x1040, 0x1050), RuntimeSpan(0x1050, 0x1060))
        )
        reports = describe_hint_boundaries((0x1040, 0x1044, 0x1060), spans)
        self.assertTrue(reports[0].pdata_exact)
        self.assertEqual(reports[1].pdata_interior_owners, (0x1040,))
        self.assertEqual(reports[2].pdata_interior_owners, ())

    def test_invalid_pdata_extents_and_zero_lengths_are_rejected(self) -> None:
        image, layout = FakeReferenceImage.build()
        for info in (0x40000001, 0x40010001):
            struct.pack_into(">I", image, 36, info)
            with self.subTest(info=info), self.assertRaisesRegex(
                ValueError, "pdata range"
            ):
                read_runtime_spans(bytes(image), layout)
