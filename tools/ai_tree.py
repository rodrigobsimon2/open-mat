"""Read the CPU decision trees in DAT/ai/ai.pac (UFC Undisputed 3).

ai.pac and ai_script.pac share the wtbp index layout (tools/waza_table.py).
ai_script.pac holds plain-text scripts (GrdAction.lua, C1_BJJ.lua, ...);
ai.pac holds, per script, "<name>.bin" (tree) and "<name>_If.bin" (conditions).

Tree layout (data-derived; 1305 GrdAction nodes = 1305 IsActionNo branches):
- u32 count, then count x 48 B {char[32] path "50000_1_1_3", u16 0,
  u16 weight, u16 level_mask, 8 x 0xff, u16 0}
- default.xex 0x82d9a6d0 (REA, Xenon probe ai_tree_probe) enables a node only
  when (1 << (5 - level)) & level_mask != 0; 0x82d938f0 rolls a roulette
  proportional to the summed weights.
Conditions (_If.bin): 8 header bytes, then 40 B records {u8 op, u8 kind,
u16 0, u32 source, u32 value, u32 0, u8 rhs_kind, ..., u16 node, u8 seq, ...}.
Operand meanings are not established; records are kept raw.

Example:
    python3 -m tools.ai_tree extracted/DAT/ai/ai.pac GrdAction analysis/ai/grd_action_tree.json
"""

import json
import struct
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

from tools.waza_table import WazaTableError, read_index

NODE = struct.Struct(">32sHHH8sH")
CONDITION_BYTES = 40
CONDITION_HEADER_BYTES = 8


@dataclass(frozen=True)
class TreeNode:
    index: int
    path: str
    weight: int
    level_mask: int

    @property
    def depth(self) -> int:
        return self.path.count("_")

    def enabled_at(self, level: int) -> bool:
        """0x82d9a6d0: bit 5 is level 0; e.g. mask 0x07 enables levels 3..5."""
        return bool((1 << (5 - level)) & self.level_mask)


@dataclass(frozen=True)
class Condition:
    node: int
    sequence: int
    op: int
    kind: int
    source: int
    value: int


def pac_files(blob: bytes) -> dict[str, bytes]:
    """Name -> bytes for every packed file."""
    return {name: blob[offset : offset + size] for name, offset, size in read_index(blob)}


def parse_tree(data: bytes) -> list[TreeNode]:
    count = struct.unpack_from(">I", data)[0]
    if 4 + count * NODE.size != len(data):
        raise WazaTableError(f"tree of {count} nodes needs {4 + count * NODE.size} bytes, got {len(data)}")
    nodes = []
    for i in range(count):
        path, _, weight, mask, _, _ = NODE.unpack_from(data, 4 + i * NODE.size)
        nodes.append(TreeNode(i, path.split(b"\0", 1)[0].decode("ascii"), weight, mask))
    return nodes


def parse_conditions(data: bytes) -> list[Condition]:
    records = (len(data) - CONDITION_HEADER_BYTES) // CONDITION_BYTES
    conditions = []
    for i in range(records):
        base = CONDITION_HEADER_BYTES + i * CONDITION_BYTES
        op, kind, _, source, value = struct.unpack_from(">BBHII", data, base)
        node, sequence = struct.unpack_from(">HB", data, base + 32)
        conditions.append(Condition(node, sequence, op, kind, source, value))
    return conditions


def summarize(nodes: list[TreeNode]) -> dict[str, object]:
    leaves = [n for n in nodes if n.weight > 0]
    per_level = {level: sum(n.enabled_at(level) for n in leaves) for level in range(6)}
    roots: dict[str, int] = {}
    for node in nodes:
        roots[node.path.split("_")[0]] = roots.get(node.path.split("_")[0], 0) + 1
    return {"nodes": len(nodes), "weighted_leaves": len(leaves), "leaves_per_level": per_level, "nodes_per_root": roots}


def main(argv: list[str]) -> int:
    if len(argv) != 4:
        print(__doc__.strip().splitlines()[-1])
        return 2
    files = pac_files(Path(argv[1]).read_bytes())
    nodes = parse_tree(files[argv[2]])
    conditions = parse_conditions(files[argv[2] + "_If"])
    report = {"summary": summarize(nodes), "nodes": [asdict(n) for n in nodes], "conditions": [asdict(c) for c in conditions]}
    Path(argv[3]).parent.mkdir(parents=True, exist_ok=True)
    Path(argv[3]).write_text(json.dumps(report, indent=1))
    print(f"{argv[2]}: {len(nodes)} nós, {len(conditions)} condições -> {argv[3]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
