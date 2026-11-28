// rea decompile_all
// name: FUN_827e8eb8
// address: 0x827e8eb8
// body: available
// range: 0x827e8eb8-0x827e8f8f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e8eb8(undefined8 param_1,ulonglong param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  longlong lVar5;
  uint *puVar6;
  
  puVar4 = (uint *)FUN_82efc90c();
  FUN_82efca20(puVar4,0,0x19d8);
  *puVar4 = 0;
  uVar2 = *puVar4;
  *puVar4 = uVar2 & 0xc0003fff | 0x80002000;
  if ((int)param_2 != -1) {
    *puVar4 = (uint)((param_2 & 0xffffffff) << 6) & 0x3c0 | uVar2 & 0xc0003c3f | 0x80002000;
  }
  uVar2 = puVar4[0x673];
  puVar6 = puVar4 + 1;
  *puVar4 = *puVar4 & 0xffffe3ff | 0x400;
  lVar5 = 10;
  uVar3 = (uint)*(ushort *)(DAT_83574a24 + 0x444) << 0x16;
  puVar4[0x673] = uVar3 | uVar2 & 0x3fffff;
  bVar1 = *(byte *)(DAT_83574a24 + 0x446);
  puVar4[0x673] = (uint)bVar1 << 0xe | uVar3 | uVar2 & 0x3fff;
  puVar4[0x673] =
       (uint)*(byte *)(DAT_83574a24 + 0x447) << 6 | (uint)bVar1 << 0xe | uVar3 | uVar2 & 0x3f;
  do {
    FUN_82efca20(puVar6,0,0x294);
    *(undefined1 *)(puVar6 + 1) = 100;
    lVar5 = lVar5 + -1;
    puVar6 = puVar6 + 0xa5;
  } while (lVar5 != 0);
  return;
}

