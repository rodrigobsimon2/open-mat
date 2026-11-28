// rea decompile_all
// name: FUN_827e8f90
// address: 0x827e8f90
// body: available
// range: 0x827e8f90-0x827e90af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e8f90(undefined8 param_1,ulonglong param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  longlong lVar6;
  uint *puVar7;
  
  puVar5 = (uint *)FUN_82efc90c();
  FUN_82efca20(puVar5,0,0xcf4);
  *puVar5 = 0;
  uVar2 = *puVar5;
  *puVar5 = uVar2 & 0xc0003fff | 0x80002000;
  if ((int)param_2 != -1) {
    *puVar5 = (uint)((param_2 & 0xffffffff) << 6) & 0x3c0 | uVar2 & 0xc0003c3f | 0x80002000;
  }
  uVar2 = puVar5[0x33b];
  uVar3 = puVar5[0x33c];
  puVar7 = puVar5 + 1;
  lVar6 = 5;
  *puVar5 = *puVar5 & 0xc00003ff | 0x4e1e800;
  uVar4 = (uint)*(ushort *)(DAT_83574a24 + 0x474) << 0x16;
  puVar5[0x33b] = uVar4 | uVar2 & 0x3fffff;
  bVar1 = *(byte *)(DAT_83574a24 + 0x476);
  puVar5[0x33b] = (uint)bVar1 << 0xe | uVar4 | uVar2 & 0x3fff;
  puVar5[0x33b] =
       (uint)*(byte *)(DAT_83574a24 + 0x477) << 6 | (uint)bVar1 << 0xe | uVar4 | uVar2 & 0x3f;
  uVar2 = (uint)*(ushort *)(DAT_83574a24 + 0x484) << 0x16;
  puVar5[0x33c] = uVar2 | uVar3 & 0x3fffff;
  bVar1 = *(byte *)(DAT_83574a24 + 0x486);
  puVar5[0x33c] = (uint)bVar1 << 0xe | uVar2 | uVar3 & 0x3fff;
  puVar5[0x33c] =
       (uint)*(byte *)(DAT_83574a24 + 0x487) << 6 | (uint)bVar1 << 0xe | uVar2 | uVar3 & 0x3f;
  do {
    FUN_82efca20(puVar7,0,0x294);
    *(undefined1 *)(puVar7 + 1) = 100;
    lVar6 = lVar6 + -1;
    puVar7 = puVar7 + 0xa5;
  } while (lVar6 != 0);
  return;
}

