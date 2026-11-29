"""Hair on the scalp mesh's UV borders of the composed CAF skin atlas.

Observed (render 29/11/2026, operator: "ainda tem linhas na cabeça"): the scalp
mesh (part `ha`, shader yVFighterSkin) reads a few atlas texels just outside the
hair mask: the rounded corners and right column of the crown patch, the notches
between the lobes on the top edge of the head strip and the strip's right end.
Those texels are plain skin, so they showed as pale strokes on the head.

Inference: in the original the hair cards (`ha_t`) and texture filtering hide
them. Here the nearest hair texel is repeated over them, per UV island, only
upwards and towards the island's left/right end, never towards the face.

Example:
    islands = scalp_islands(mesh.uvs, mesh.triangles, ATLAS)
    fill_scalp_gaps(atlas, hair_mask, islands, ATLAS, SCALP_GAP_MAX_PX)
"""

from __future__ import annotations

# Widest uncovered border (texels of the 2048 atlas) painted with hair.
SCALP_GAP_MAX_PX = 64
# Widest gap filled at a row end (the pale edge strips are about 24 wide).
SCALP_ROW_GAP_PX = 28
MAX_ISLANDS = 255
# A row end this close to its island's leftmost/rightmost column is a border.
BORDER_SLACK_PX = 24
# An island with at least this share of hair texels is hair on every side.
ALL_HAIR_SHARE = 0.85
# Texels painted beyond the mesh's UV borders, for filtering and mipmaps.
ISLAND_PAD_PX = 12

Uv = tuple[float, float]


def triangle_islands(triangles: tuple[int, ...] | list[int]) -> list[int]:
    """Island number (from 1) of each triangle; triangles sharing a vertex share it.

    Example: triangle_islands((0, 1, 2, 2, 3, 4, 5, 6, 7)) -> [1, 1, 2]
    """
    parent: dict[int, int] = {}

    def root(vertex: int) -> int:
        while parent.setdefault(vertex, vertex) != vertex:
            parent[vertex] = parent[parent[vertex]]
            vertex = parent[vertex]
        return vertex

    for at in range(0, len(triangles) - 2, 3):
        first = root(triangles[at])
        parent[root(triangles[at + 1])] = first
        parent[root(triangles[at + 2])] = first
    numbers: dict[int, int] = {}
    return [
        numbers.setdefault(root(triangles[at]), len(numbers) + 1)
        for at in range(0, len(triangles) - 2, 3)
    ]


def _fill_triangle(target: bytearray, size: int, corners: list[Uv], value: int) -> None:
    """Mark the texels whose centre lies inside the triangle (texel coordinates)."""
    (ax, ay), (bx, by), (cx, cy) = corners
    area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax)
    if abs(area) < 1e-9:
        return
    for y in range(
        max(0, int(min(ay, by, cy))), min(size - 1, int(max(ay, by, cy))) + 1
    ):
        for x in range(
            max(0, int(min(ax, bx, cx))), min(size - 1, int(max(ax, bx, cx))) + 1
        ):
            px, py = x + 0.5, y + 0.5
            first = ((bx - ax) * (py - ay) - (by - ay) * (px - ax)) / area
            second = ((cx - bx) * (py - by) - (cy - by) * (px - bx)) / area
            if first >= 0.0 and second >= 0.0 and first + second <= 1.0:
                target[y * size + x] = value


def scalp_islands(
    uvs: tuple[Uv, ...] | list[Uv], triangles: tuple[int, ...], size: int
) -> bytearray:
    """size x size map: 0 outside the mesh's UVs, else the UV island number.

    Example: one triangle (0,0) (1,0) (0,1) at size 4 marks the upper-left half with 1.
    """
    islands = bytearray(size * size)
    for index, number in enumerate(triangle_islands(triangles)):
        corners = [
            (uvs[vertex][0] * size, uvs[vertex][1] * size)
            for vertex in triangles[index * 3 : index * 3 + 3]
        ]
        _fill_triangle(islands, size, corners, min(number, MAX_ISLANDS))
    return islands


def _line_spans(
    hair: bytearray, islands: bytearray, line: range
) -> dict[int, list[int]]:
    """island -> [first texel, last texel, first hair, last hair] along one line (-1: no hair)."""
    spans: dict[int, list[int]] = {}
    for at in line:
        number = islands[at]
        if not number:
            continue
        span = spans.setdefault(number, [at, at, -1, -1])
        span[1] = at
        if hair[at]:
            span[2] = at if span[2] < 0 else span[2]
            span[3] = at
    return spans


def _paint(
    atlas: bytearray,
    hair: bytearray,
    islands: bytearray,
    source: int,
    step: int,
    count: int,
) -> None:
    """Continue the hair `count` texels past `source` along `step`, mirrored:
    the texel k steps out copies the hair k steps in (a repeated single texel
    drew stripes on the head)."""
    for k in range(1, count + 1):
        at, inner = source + k * step, source - k * step
        if islands[at] != islands[source] or hair[at]:
            continue
        mirrored = (
            0 <= inner < len(hair) and hair[inner] and islands[inner] == islands[source]
        )
        sample = inner if mirrored else source
        atlas[at * 3 : at * 3 + 3] = atlas[sample * 3 : sample * 3 + 3]
    for k in range(1, count + 1):
        if islands[source + k * step] == islands[source]:
            hair[source + k * step] = 1


def _grow_line(line: bytearray, pad: int) -> bytearray:
    """Extend every run of one island number `pad` entries into the zeros around it."""
    grown = bytearray(line)
    at, size = 0, len(line)
    while at < size:
        number = line[at]
        if not number:
            at += 1
            continue
        end = at
        while end + 1 < size and line[end + 1] == number:
            end += 1
        for index in list(range(max(0, at - pad), at)) + list(
            range(end + 1, min(size, end + pad + 1))
        ):
            if not line[index]:
                grown[index] = number
        at = end + 1
    return grown


def grow_islands(islands: bytearray, size: int, pad: int) -> bytearray:
    """Island map widened by `pad` texels on every side (rows, then columns).

    Texture filtering and mipmaps read a few texels outside the mesh's UVs;
    left as skin they showed as pale dashes on the island borders.
    Example: a single marked texel with pad 1 becomes a 3 x 3 block.
    """
    grown = bytearray(islands)
    for row in range(size):
        line = grown[row * size : (row + 1) * size]
        if any(line):
            grown[row * size : (row + 1) * size] = _grow_line(line, pad)
    for column in range(size):
        line = grown[column::size]
        if any(line):
            grown[column::size] = _grow_line(bytearray(line), pad)
    return grown


def island_columns(islands: bytearray, size: int) -> dict[int, tuple[int, int]]:
    """island -> (leftmost, rightmost) column over the whole map.

    Example: an island on columns 2-9 of one row and 4-6 of another -> {1: (2, 9)}
    """
    columns: dict[int, tuple[int, int]] = {}
    for at, number in enumerate(islands):
        if number:
            low, high = columns.get(number, (size, -1))
            columns[number] = (min(low, at % size), max(high, at % size))
    return columns


def hair_shares(hair: bytearray, islands: bytearray) -> dict[int, float]:
    """island -> share of its texels that carry hair.

    Example: an island of 10 texels with hair on 9 -> {1: 0.9}
    """
    area: dict[int, int] = {}
    covered: dict[int, int] = {}
    for at, number in enumerate(islands):
        if number:
            area[number] = area.get(number, 0) + 1
            covered[number] = covered.get(number, 0) + hair[at]
    return {number: covered[number] / area[number] for number in area}


def _fill_row(
    atlas: bytearray,
    hair: bytearray,
    islands: bytearray,
    row: range,
    borders: dict[int, tuple[int, int]],
    max_gap: int,
) -> None:
    """Repeat the outer hair texels up to the island's ends, where the row
    reaches the island's own left or right border (not an ear or the face).
    `borders` gives, per island, the columns that still count as its border."""
    for number, (start, end, first_hair, last_hair) in _line_spans(
        hair, islands, row
    ).items():
        if first_hair < 0:
            continue
        left, right = borders[number]
        if start - row.start <= left and first_hair - start <= max_gap:
            _paint(atlas, hair, islands, first_hair, -1, first_hair - start)
        if end - row.start >= right and end - last_hair <= max_gap:
            _paint(atlas, hair, islands, last_hair, 1, end - last_hair)


def _fill_column(
    atlas: bytearray,
    hair: bytearray,
    islands: bytearray,
    column: range,
    max_gap: int,
    all_hair: set[int],
) -> None:
    """Repeat each island's topmost hair texel upwards to the island's top; an
    island that is hair all over (the crown patch) is filled downwards too."""
    step = column.step
    for number, (start, end, first_hair, last_hair) in _line_spans(
        hair, islands, column
    ).items():
        if first_hair >= 0 and (first_hair - start) // step <= max_gap:
            _paint(
                atlas, hair, islands, first_hair, -step, (first_hair - start) // step
            )
        if (
            number in all_hair
            and last_hair >= 0
            and (end - last_hair) // step <= max_gap
        ):
            _paint(atlas, hair, islands, last_hair, step, (end - last_hair) // step)


def fill_scalp_gaps(
    atlas: bytearray,
    hair: bytearray,
    islands: bytearray,
    size: int,
    max_gap: int,
    slack: int = BORDER_SLACK_PX,
    row_gap: int | None = None,
) -> None:
    """Paint hair over scalp-mesh texels left of, right of and above the hair.

    `hair` marks the hair texels and is updated. Rows first, only where the row
    ends on the island's own left/right border; then columns, upwards only
    (below the hair is the hairline, the nape and the face). An island with
    hair on ALL_HAIR_SHARE of its texels has no such side: every row end and
    both column ends are filled. Gaps wider than `max_gap` stay (`row_gap` for
    the row ends: where the hairline runs along a strip's end, at the nape, a
    wide row fill drew square steps).
    Example: an island over columns 2-9 of a row with hair on 4-7 gets 2, 3, 8, 9.
    """
    all_hair = {
        n for n, share in hair_shares(hair, islands).items() if share >= ALL_HAIR_SHARE
    }
    borders = {
        number: (size, -1) if number in all_hair else (low + slack, high - slack)
        for number, (low, high) in island_columns(islands, size).items()
    }
    for row in range(size):
        _fill_row(
            atlas,
            hair,
            islands,
            range(row * size, (row + 1) * size),
            borders,
            max_gap if row_gap is None else row_gap,
        )
    for column in range(size):
        _fill_column(
            atlas, hair, islands, range(column, size * size, size), max_gap, all_hair
        )
