"""Bounded LZX texture-frame decoder (no Intel E8 transform or multi-frame history).

Implements the literal, aligned and uncompressed blocks needed by the recovered
MCT2 component packets. Format cross-checked against libmspack lzxd.c; this is a
standalone implementation, not a native-library binding. Records <=32768 bytes.
"""

from __future__ import annotations

import struct


class LzxBits:
    """Read MSB-first bits stored in little-endian 16-bit words."""

    def __init__(self, source: bytes) -> None:
        self.source = source
        self.position = 0

    def read(self, count: int) -> int:
        value = 0
        for _ in range(count):
            offset = (self.position // 16) * 2
            if offset + 2 > len(self.source):
                raise ValueError(
                    f"LZX bit {self.position}; expected another 16-bit word"
                )
            word = self.source[offset] | (self.source[offset + 1] << 8)
            value = (value << 1) | ((word >> (15 - self.position % 16)) & 1)
            self.position += 1
        return value

    def raw(self, length: int) -> bytes:
        self.position = ((self.position + 15) // 16) * 16
        offset = self.position // 8
        if offset + length > len(self.source):
            raise ValueError(
                f"raw LZX range {offset}+{length}; expected within {len(self.source)}"
            )
        self.position += length * 8
        return self.source[offset : offset + length]


class LzxHuffman:
    def __init__(self, lengths: list[int]) -> None:
        self.codes: dict[tuple[int, int], int] = {}
        self.maximum = max(lengths, default=0)
        code = 0
        for width in range(1, self.maximum + 1):
            code <<= 1
            for symbol, length in enumerate(lengths):
                if length == width:
                    if code >= 1 << width:
                        raise ValueError(
                            "oversubscribed LZX tree; expected canonical prefix code"
                        )
                    self.codes[width, code] = symbol
                    code += 1

    def symbol(self, bits: LzxBits) -> int:
        code = 0
        for width in range(1, self.maximum + 1):
            code = (code << 1) | bits.read(1)
            symbol = self.codes.get((width, code))
            if symbol is not None:
                return symbol
        raise ValueError("invalid LZX symbol; expected a populated Huffman code")


def read_lengths(bits: LzxBits, lengths: list[int], first: int, finish: int) -> None:
    """Apply LZX pretree deltas and zero/repeat runs to a code-length range."""
    pretree = LzxHuffman([bits.read(4) for _ in range(20)])
    index = first
    while index < finish:
        symbol = pretree.symbol(bits)
        count = 1
        if symbol in (17, 18):
            count = bits.read(4 if symbol == 17 else 5) + (4 if symbol == 17 else 20)
            length = 0
        elif symbol == 19:
            count = bits.read(1) + 4
            length = (lengths[index] - pretree.symbol(bits)) % 17
        else:
            length = (lengths[index] - symbol) % 17
        if index + count > finish:
            raise ValueError(
                f"LZX length run {index}+{count}; expected end <= {finish}"
            )
        lengths[index : index + count] = [length] * count
        index += count


class TextureLzxDecoder:
    """Decode independent texture packets, e.g. decode(stream, expected_size)."""

    def __init__(self, window_bits: int = 19) -> None:
        if not 15 <= window_bits <= 21:
            raise ValueError(f"LZX window {window_bits}; expected 15..21")
        self.slots = (30, 32, 34, 36, 38, 42, 50)[window_bits - 15]
        self.extra = [0 if i < 4 else min(17, i // 2 - 1) for i in range(self.slots)]
        self.bases = [0]
        for width in self.extra[:-1]:
            self.bases.append(self.bases[-1] + (1 << width))

    def decode(self, source: bytes, expected: int) -> bytes:
        if not 0 < expected <= 32768:
            raise ValueError(
                f"LZX output {expected}; expected 1..32768 bytes per texture packet"
            )
        bits = LzxBits(source)
        if bits.read(1):
            raise ValueError(
                "Intel-transform LZX stream; expected texture stream flag zero"
            )
        output = bytearray()
        main_lengths = [0] * (256 + self.slots * 8)
        secondary_lengths = [0] * 249
        recent = [1, 1, 1]
        while len(output) < expected:
            kind, length = bits.read(3), bits.read(24)
            if length <= 0 or len(output) + length > expected:
                raise ValueError(
                    f"LZX block size {length}; expected remaining {expected-len(output)}"
                )
            self._block(
                bits, output, kind, length, main_lengths, secondary_lengths, recent
            )
        return bytes(output)

    def _block(
        self,
        bits: LzxBits,
        output: bytearray,
        kind: int,
        length: int,
        main: list[int],
        secondary: list[int],
        recent: list[int],
    ) -> None:
        if kind == 3:
            recent[:] = struct.unpack("<3I", bits.raw(12))
            output.extend(bits.raw(length))
            if length & 1:
                bits.position += 8
            return
        if kind not in (1, 2):
            raise ValueError(
                f"LZX block type {kind}; expected verbatim(1), aligned(2), raw(3)"
            )
        aligned = LzxHuffman([bits.read(3) for _ in range(8)]) if kind == 2 else None
        read_lengths(bits, main, 0, 256)
        read_lengths(bits, main, 256, len(main))
        read_lengths(bits, secondary, 0, 249)
        self._symbols(
            bits,
            output,
            length,
            LzxHuffman(main),
            LzxHuffman(secondary),
            aligned,
            recent,
        )

    def _symbols(
        self,
        bits: LzxBits,
        output: bytearray,
        length: int,
        main: LzxHuffman,
        secondary: LzxHuffman,
        aligned: LzxHuffman | None,
        recent: list[int],
    ) -> None:
        finish = len(output) + length
        while len(output) < finish:
            symbol = main.symbol(bits)
            if symbol < 256:
                output.append(symbol)
                continue
            symbol -= 256
            count = (symbol & 7) + 2
            if (symbol & 7) == 7:
                count += secondary.symbol(bits)
            offset = self._offset(bits, symbol >> 3, aligned, recent)
            if offset <= 0 or offset > len(output) or len(output) + count > finish:
                raise ValueError(
                    f"LZX match offset {offset}, length {count}; expected available history and block bounds"
                )
            for _ in range(count):
                output.append(output[-offset])

    def _offset(
        self, bits: LzxBits, slot: int, aligned: LzxHuffman | None, recent: list[int]
    ) -> int:
        if slot < 3:
            offset = recent[slot]
            if slot:
                recent[slot] = recent[0]
                recent[0] = offset
            return offset
        extra = self.extra[slot]
        offset = self.bases[slot] - 2
        if aligned is not None and extra >= 3:
            offset += bits.read(extra - 3) * 8 + aligned.symbol(bits)
        else:
            offset += bits.read(extra)
        recent[:] = [offset, recent[0], recent[1]]
        return offset
