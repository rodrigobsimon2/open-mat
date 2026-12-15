"""Write the right checksum in the header of a Windows executable.

Godot's export changes the icon and the version inside OpenMat.exe and keeps the
checksum of the untouched template (measured on build 4: 0x683edf2 stored,
0x681a093 real). Antivirus heuristics count a wrong one against a file
(operator, 15/12/2026: "adicione checksums tudo para ficar o mais clean
possivel"). The sum is the one of CheckSumMappedFile: 16-bit words with the
carry folded back, the field itself read as zero, plus the file's length.

    python3 tools/pe_checksum.py OpenMat.exe
"""

from array import array
from pathlib import Path
import struct
import sys

PE_OFFSET_AT: int = 0x3C
CHECKSUM_AFTER_PE: int = 4 + 20 + 64  # signature, COFF header, field in the optional header


def checksum_offset(image: bytes) -> int:
    """Where the header keeps the checksum; refuses what is not an executable."""
    if len(image) < PE_OFFSET_AT + 4 or image[:2] != b"MZ":
        raise ValueError(f"expected a Windows executable starting with MZ; got {image[:2]!r}.")
    start: int = struct.unpack_from("<I", image, PE_OFFSET_AT)[0]
    if image[start:start + 4] != b"PE\0\0" or len(image) < start + CHECKSUM_AFTER_PE + 4:
        raise ValueError(f"expected a PE header at {start:#x}; got {image[start:start + 4]!r}.")
    return start + CHECKSUM_AFTER_PE


def pe_checksum(image: bytes) -> int:
    """The checksum the header should have, e.g. 0x683edf2 for Godot's 4.7.2 template."""
    offset: int = checksum_offset(image)
    padded: bytes = image[:offset] + b"\0\0\0\0" + image[offset + 4:] + b"\0" * (len(image) % 2)
    words: array = array("H", padded)
    if sys.byteorder == "big":
        words.byteswap()
    total: int = sum(words)
    while total >> 16:
        total = (total & 0xFFFF) + (total >> 16)
    return total + len(image)


def stamp(path: Path) -> int:
    """Correct the checksum of the executable at `path` and return it."""
    image: bytes = path.read_bytes()
    value: int = pe_checksum(image)
    with path.open("r+b") as file:
        file.seek(checksum_offset(image))
        file.write(struct.pack("<I", value))
    return value


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: python3 tools/pe_checksum.py <file.exe>")
    print(f"{sys.argv[1]}: checksum {stamp(Path(sys.argv[1])):#x}")
