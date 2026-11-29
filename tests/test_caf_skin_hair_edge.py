"""Hair painted over the scalp mesh's uncovered UV borders (tools/caf_scalp.py)."""

import unittest

from tools.caf_skin import (
    BEARD_FLOOR,
    BEARD_STRENGTH,
    BROW_ZONE,
    DETAIL_STRENGTH,
    clean_face,
    detail_factor,
    hair_strength,
    local_levels,
    mask_cover,
)
from tools.caf_scalp import (
    fill_scalp_gaps,
    grow_islands,
    hair_shares,
    scalp_islands,
    triangle_islands,
)

SIZE = 12


def _row(atlas: bytearray, row: int) -> list[int]:
    return [atlas[(row * SIZE + x) * 3] for x in range(SIZE)]


class TriangleIslandTest(unittest.TestCase):
    def test_triangles_sharing_a_vertex_share_an_island(self) -> None:
        self.assertEqual(triangle_islands((0, 1, 2, 2, 3, 4, 5, 6, 7)), [1, 1, 2])

    def test_uv_triangle_is_rasterised_with_its_island_number(self) -> None:
        islands = scalp_islands(((0.0, 0.0), (1.0, 0.0), (0.0, 1.0)), (0, 1, 2), 4)
        self.assertEqual(list(islands[0:4]), [1, 1, 1, 1])
        self.assertEqual(list(islands[12:16]), [1, 0, 0, 0])


class GrowIslandsTest(unittest.TestCase):
    def test_a_texel_grows_into_a_block_and_keeps_its_number(self) -> None:
        islands = bytearray(SIZE * SIZE)
        islands[5 * SIZE + 5] = 3
        grown = grow_islands(islands, SIZE, 1)
        block = [grown[row * SIZE + x] for row in range(4, 7) for x in range(4, 7)]
        self.assertEqual(block, [3] * 9)
        self.assertEqual(sum(1 for value in grown if value), 9)

    def test_another_island_is_not_overwritten(self) -> None:
        islands = bytearray(SIZE * SIZE)
        islands[5 * SIZE + 5] = 1
        islands[5 * SIZE + 6] = 2
        grown = grow_islands(islands, SIZE, 2)
        self.assertEqual((grown[5 * SIZE + 5], grown[5 * SIZE + 6]), (1, 2))


class ScalpGapTest(unittest.TestCase):
    def _scene(self, island_columns: range, hair_columns: range, rows: range):
        atlas = bytearray(SIZE * SIZE * 3)
        hair = bytearray(SIZE * SIZE)
        islands = bytearray(SIZE * SIZE)
        for row in rows:
            for x in island_columns:
                islands[row * SIZE + x] = 1
        for x in hair_columns:
            at = 5 * SIZE + x
            hair[at] = 1
            atlas[at * 3 : at * 3 + 3] = bytes((x * 10,)) * 3
        return atlas, hair, islands

    def test_row_ends_of_the_island_get_the_nearest_hair(self) -> None:
        atlas, hair, islands = self._scene(range(2, 10), range(4, 8), range(5, 6))
        fill_scalp_gaps(atlas, hair, islands, SIZE, 4, 1)
        self.assertEqual(_row(atlas, 5), [0, 0, 60, 50, 40, 50, 60, 70, 60, 50, 0, 0])

    def test_texels_above_the_hair_are_filled_and_below_are_not(self) -> None:
        atlas, hair, islands = self._scene(range(4, 8), range(4, 8), range(3, 8))
        fill_scalp_gaps(atlas, hair, islands, SIZE, 4, 1)
        self.assertEqual(_row(atlas, 3)[4:8], [40, 50, 60, 70])
        self.assertEqual(_row(atlas, 6)[4:8], [0, 0, 0, 0])

    def test_a_gap_wider_than_the_limit_stays(self) -> None:
        atlas, hair, islands = self._scene(range(0, 12), range(6, 8), range(5, 6))
        fill_scalp_gaps(atlas, hair, islands, SIZE, 3, 1)
        self.assertEqual(_row(atlas, 5)[0:6], [0, 0, 0, 0, 0, 0])

    def test_texels_outside_the_scalp_mesh_are_never_painted(self) -> None:
        atlas, hair, islands = self._scene(range(4, 8), range(4, 8), range(5, 6))
        fill_scalp_gaps(atlas, hair, islands, SIZE, 4, 1)
        self.assertEqual(_row(atlas, 5)[0:4] + _row(atlas, 5)[8:], [0] * 8)
        self.assertEqual(set(_row(atlas, 4)), {0})

    def test_row_ends_have_their_own_narrower_limit(self) -> None:
        atlas, hair, islands = self._scene(range(2, 10), range(5, 7), range(5, 6))
        fill_scalp_gaps(atlas, hair, islands, SIZE, 6, 1, row_gap=2)
        self.assertEqual(
            _row(atlas, 5)[2:5], [0, 0, 0]
        )  # 3 texels: wider than the row limit

    def test_an_island_that_is_all_hair_is_filled_on_every_side(self) -> None:
        atlas = bytearray(SIZE * SIZE * 3)
        hair = bytearray(SIZE * SIZE)
        islands = bytearray(SIZE * SIZE)
        for row in range(2, 9):
            for x in range(2, 9):
                at = row * SIZE + x
                islands[at] = 1
                if (row, x) != (8, 4):  # one bare texel on the bottom edge
                    hair[at] = 1
                    atlas[at * 3 : at * 3 + 3] = bytes((90,)) * 3
        self.assertGreater(hair_shares(hair, islands)[1], 0.9)
        fill_scalp_gaps(atlas, hair, islands, SIZE, 4, 1)
        self.assertEqual(atlas[(8 * SIZE + 4) * 3], 90)

    def test_a_row_ending_at_an_ear_inside_the_island_is_left_alone(self) -> None:
        atlas, hair, islands = self._scene(range(0, 6), range(0, 3), range(5, 6))
        for x in range(0, 12):
            islands[6 * SIZE + x] = 1  # the island reaches column 11 on another row
        fill_scalp_gaps(atlas, hair, islands, SIZE, 4, 1)
        self.assertEqual(_row(atlas, 5)[3:6], [0, 0, 0])


class CleanFaceTest(unittest.TestCase):
    def test_dark_detail_is_lifted_inside_and_fades_at_the_border(self) -> None:
        detail = [0.5] * (SIZE * SIZE)
        clean_face(detail, SIZE, (2, 2, 10, 10), 3)
        self.assertEqual(detail[0], 0.5)  # outside the zone
        self.assertEqual(detail[2 * SIZE + 5], 0.5)  # on the border: untouched
        self.assertAlmostEqual(
            detail[5 * SIZE + 5], BEARD_FLOOR + (0.5 - BEARD_FLOOR) * 0.25
        )
        self.assertTrue(0.5 < detail[3 * SIZE + 5] < detail[5 * SIZE + 5])

    def test_light_detail_is_kept(self) -> None:
        detail = [1.1] * (SIZE * SIZE)
        clean_face(detail, SIZE, (0, 0, SIZE, SIZE), 2)
        self.assertEqual(set(detail), {1.1})


class MaskCoverTest(unittest.TestCase):
    def test_cover_is_interpolated_between_mask_texels(self) -> None:
        mask = bytes((0, 0, 0, 0, 255, 0, 0, 0))  # two texels: 0 and 255
        self.assertEqual(mask_cover(mask, 2, 1, 0.0, 0.0), 0.0)
        self.assertEqual(mask_cover(mask, 2, 1, 1.0, 0.0), 1.0)
        self.assertAlmostEqual(mask_cover(mask, 2, 1, 0.5, 0.0), 0.5)
        self.assertEqual(
            mask_cover(mask, 2, 1, -3.0, 9.0), 0.0
        )  # clamped to the border


class HairStrengthTest(unittest.TestCase):
    def test_scalp_hair_covers_fully_and_brows_stay_soft(self) -> None:
        self.assertEqual(hair_strength(100, 100), 1.0)
        self.assertEqual(
            hair_strength(BROW_ZONE[0] + 5, BROW_ZONE[1] + 5),
            BEARD_STRENGTH,
        )


class DetailLevelTest(unittest.TestCase):
    def test_local_level_is_the_mean_visible_alpha_nearby(self) -> None:
        alphas = [90, 90, 2, 30, 30]
        pixels = b"".join(bytes((0, 0, 0, a)) for a in alphas)
        levels = local_levels(5, 1, pixels, 1, 55.0)
        self.assertEqual(levels, [90.0, 90.0, 60.0, 30.0, 30.0])
        self.assertEqual(local_levels(2, 1, bytes(8), 1, 55.0), [55.0, 55.0])

    def test_detail_is_centred_on_the_level_and_softened(self) -> None:
        self.assertEqual(detail_factor(100, 100.0), 1.0)
        self.assertAlmostEqual(detail_factor(150, 100.0), 1.0 + 0.5 * DETAIL_STRENGTH)
        self.assertAlmostEqual(detail_factor(0, 100.0), 1.0 - 0.75 * DETAIL_STRENGTH)


if __name__ == "__main__":
    unittest.main()
