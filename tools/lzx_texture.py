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


class FastBits:
    """Bit buffer over one XMemCompress frame (MSB-first, little-endian 16-bit words)."""

    def __init__(self, source: bytes) -> None:
        self.source = source
        self.offset = 0
        self.buffer = 0
        self.count = 0

    def _fill(self, need: int) -> None:
        while self.count < need:
            if self.offset + 2 <= len(self.source):
                word = self.source[self.offset] | (self.source[self.offset + 1] << 8)
            else:
                word = 0  # libmspack pads exhausted frames with zero bits
            self.offset += 2
            self.buffer = (self.buffer << 16) | word
            self.count += 16

    def peek(self, count: int) -> int:
        self._fill(count)
        return (self.buffer >> (self.count - count)) & ((1 << count) - 1)

    def skip(self, count: int) -> None:
        self.count -= count
        self.buffer &= (1 << self.count) - 1

    def read(self, count: int) -> int:
        if count == 0:
            return 0
        value = self.peek(count)
        self.skip(count)
        return value

    def align(self) -> None:
        self.skip(self.count % 16)

    def raw(self, length: int) -> bytes:
        """Byte-aligned copy (uncompressed blocks); drops the buffered bits first."""
        self.align()
        self.offset -= self.count // 8
        self.buffer = self.count = 0
        data = self.source[self.offset : self.offset + length]
        self.offset += length
        return data

    def exhausted(self) -> bool:
        return self.offset - self.count // 8 >= len(self.source)


class FastHuffman:
    """Table-driven canonical Huffman decoder (codes up to 16 bits)."""

    def __init__(self, lengths: list[int]) -> None:
        self.maximum = max(lengths, default=0)
        self.table: list[int] = [-1] * (1 << self.maximum) if self.maximum else []
        code = 0
        for width in range(1, self.maximum + 1):
            for symbol, length in enumerate(lengths):
                if length == width:
                    span = 1 << (self.maximum - width)
                    start = code << (self.maximum - width)
                    if start + span > len(self.table):
                        raise ValueError("oversubscribed LZX tree; expected canonical prefix code")
                    self.table[start : start + span] = [(symbol << 5) | width] * span
                    code += 1
            code <<= 1

    def symbol(self, bits: FastBits) -> int:
        if not self.maximum:
            raise ValueError("empty LZX tree")
        entry = self.table[bits.peek(self.maximum)]
        if entry < 0:
            raise ValueError("invalid LZX symbol; expected a populated Huffman code")
        bits.skip(entry & 31)
        return entry >> 5


def _fast_lengths(bits: FastBits, lengths: list[int], first: int, finish: int) -> None:
    pretree = FastHuffman([bits.read(4) for _ in range(20)])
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
            raise ValueError(f"LZX length run {index}+{count}; expected end <= {finish}")
        lengths[index : index + count] = [length] * count
        index += count


class LzxFrameStream:
    """Stateful LZX decoder over XMemCompress frames (libmspack lzxd semantics).

    Trees, repeated offsets, the window history and a block's remaining length
    carry across 32 KiB frames; each frame restarts the bit reader on its own
    buffer. Example: s = LzxFrameStream(); out = s.frame(data, 32768) + ...
    """

    def __init__(self, window_bits: int = 19) -> None:
        geometry = TextureLzxDecoder(window_bits)
        self.slots, self.extra, self.bases = geometry.slots, geometry.extra, geometry.bases
        self.output = bytearray()
        self.header_read = False
        self.main_lengths = [0] * (256 + self.slots * 8)
        self.secondary_lengths = [0] * 249
        self.recent = [1, 1, 1]
        self.kind = 0
        self.remaining = 0
        self.main: FastHuffman | None = None
        self.secondary: FastHuffman | None = None
        self.aligned: FastHuffman | None = None

    def frame(self, source: bytes, size: int) -> None:
        bits = FastBits(source)
        if not self.header_read:
            if bits.read(1):
                raise ValueError("Intel-transform LZX stream; expected texture stream flag zero")
            self.header_read = True
        finish = len(self.output) + size
        while len(self.output) < finish:
            if self.remaining == 0:
                self._block_header(bits)
            run = min(self.remaining, finish - len(self.output))
            before = len(self.output)
            if self.kind == 3:
                self.output.extend(bits.raw(run))
            else:
                self._symbols(bits, before + run)
            self.remaining -= len(self.output) - before
            if self.remaining < 0:
                raise ValueError("LZX match overran its block")
        if self.kind == 3 and self.remaining == 0 and size & 1:
            pass

    def _block_header(self, bits: FastBits) -> None:
        self.kind, self.remaining = bits.read(3), bits.read(24)
        if self.remaining <= 0:
            raise ValueError(f"LZX block size {self.remaining}; expected positive")
        if self.kind == 3:
            self.recent[:] = struct.unpack("<3I", bits.raw(12))
            return
        if self.kind not in (1, 2):
            raise ValueError(f"LZX block type {self.kind}; expected 1, 2 or 3")
        self.aligned = FastHuffman([bits.read(3) for _ in range(8)]) if self.kind == 2 else None
        _fast_lengths(bits, self.main_lengths, 0, 256)
        _fast_lengths(bits, self.main_lengths, 256, len(self.main_lengths))
        _fast_lengths(bits, self.secondary_lengths, 0, 249)
        self.main = FastHuffman(self.main_lengths)
        self.secondary = FastHuffman(self.secondary_lengths)

    def _symbols(self, bits: FastBits, finish: int) -> None:
        output, main, secondary, recent = self.output, self.main, self.secondary, self.recent
        while len(output) < finish:
            symbol = main.symbol(bits)
            if symbol < 256:
                output.append(symbol)
                continue
            symbol -= 256
            count = (symbol & 7) + 2
            if (symbol & 7) == 7:
                count += secondary.symbol(bits)
            slot = symbol >> 3
            if slot < 3:
                offset = recent[slot]
                if slot:
                    recent[slot] = recent[0]
                    recent[0] = offset
            else:
                extra = self.extra[slot]
                offset = self.bases[slot] - 2
                if self.aligned is not None and extra >= 3:
                    offset += bits.read(extra - 3) * 8 + self.aligned.symbol(bits)
                else:
                    offset += bits.read(extra)
                recent[:] = [offset, recent[0], recent[1]]
            if offset <= 0 or offset > len(output):
                raise ValueError(f"LZX match offset {offset}; expected available history")
            start = len(output) - offset
            if offset >= count:
                output.extend(output[start : start + count])
            else:
                for i in range(count):
                    output.append(output[start + i])


def decode_xmem_packet(packet: bytes) -> bytes:
    """Decode one MCT2 packet: XMemCompress frames until a zero-size terminator.

    Frame = FF u16 unpacked u16 packed | u16 packed (unpacked 32768).
    """
    stream = LzxFrameStream()
    cursor = 0
    while cursor + 2 <= len(packet):
        if packet[cursor] == 0xFF:
            if cursor + 5 > len(packet):
                break
            unpacked, packed = struct.unpack_from(">HH", packet, cursor + 1)
            cursor += 5
        else:
            unpacked, packed = 32768, struct.unpack_from(">H", packet, cursor)[0]
            cursor += 2
        if packed == 0 or unpacked == 0:
            break
        if cursor + packed > len(packet):
            raise ValueError(f"XMem frame {packed} bytes at {cursor}; exceeds packet {len(packet)}")
        stream.frame(packet[cursor : cursor + packed], unpacked)
        cursor += packed
    return bytes(stream.output)
