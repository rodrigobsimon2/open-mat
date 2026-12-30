// rea decompile_all
// name: FUN_822c1720
// address: 0x822c1720
// body: available
// range: 0x822c1720-0x822c18f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_822c1720(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  longlong lVar7;
  
  puVar1 = (undefined4 *)FUN_82efc908();
  *puVar1 = &DAT_821625b4;
  puVar1[0x3e] = 0x3f19999a;
  puVar1[0x3f] = 0x3e99999a;
  puVar1[1] = 0;
  puVar1[0x29] = 500;
  puVar1[0x2a] = 0;
  puVar1[0x2b] = 0;
  puVar1[0x32] = 0;
  puVar1[0x33] = 0;
  puVar1[0x34] = 0;
  puVar1[0x35] = 0;
  puVar1[0x36] = 0;
  puVar1[0x37] = 0;
  puVar1[0x38] = 0xffffffff;
  puVar1[0x39] = 0;
  puVar1[0x3a] = 0;
  puVar1[0x3b] = 0;
  puVar1[0x3c] = 0xffffffff;
  puVar1[0x3d] = 0;
  puVar1[0x40] = 100;
  puVar1[0x41] = 0x3c;
  puVar1[0x42] = 0x15;
  puVar1[0x55] = 0;
  puVar1[0x56] = 0;
  puVar1[0x57] = 2;
  puVar1[0x58] = 0;
  puVar1[0x59] = 0;
  puVar1[0x5a] = 0;
  puVar1[0x5b] = 0xffffffff;
  puVar1[0x5c] = 0;
  puVar1[0x5d] = 0x14;
  puVar1[0x5e] = 0;
  puVar1[0x5f] = 0xffffffff;
  puVar1[0x60] = 0;
  puVar1[0x61] = 0;
  puVar1[0x68] = 0;
  puVar1[0x69] = 0;
  puVar1[0x6a] = 0;
  puVar1[0x6b] = 0;
  puVar1[0x6c] = 0;
  puVar1[0x6d] = 1;
  puVar1[0x6e] = 0xffffffff;
  puVar1[0x6f] = 0xffffffff;
  puVar1[0x70] = 0xffffffff;
  puVar1[0x71] = 0xffffffff;
  FUN_82efca20(puVar1 + 2,0,0x78);
  puVar1[0x20] = 0;
  puVar1[0x21] = 0;
  puVar1[0x22] = 0;
  puVar1[0x23] = 0;
  puVar1[0x24] = 0;
  puVar1[0x25] = 0;
  puVar1[0x26] = 0;
  puVar1[0x2c] = 0;
  puVar1[0x2d] = 0;
  puVar1[0x43] = 0;
  puVar1[0x44] = 0;
  puVar1[0x45] = 0xffffffff;
  puVar1[0x46] = 0xffffffff;
  puVar1[0x47] = 0;
  iVar3 = 0x2e;
  puVar1[0x48] = 0;
  puVar1[0x49] = 0;
  puVar5 = puVar1 + 0x4b;
  puVar1[0x4a] = 0;
  puVar6 = puVar1 + 0x27;
  do {
    *puVar6 = 1;
    *puVar5 = 0;
    iVar4 = 0;
    puVar5[1] = 0;
    puVar5[2] = 0;
    puVar5[3] = 0;
    puVar5[4] = 0;
    lVar7 = 2;
    do {
      iVar2 = iVar3 + iVar4;
      iVar4 = iVar4 + 1;
      puVar1[iVar2] = 0xffffffff;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    iVar3 = iVar3 + 2;
    puVar6 = puVar6 + 1;
    puVar5 = puVar5 + 5;
  } while (iVar3 < 0x32);
  puVar6 = puVar1 + 0x61;
  lVar7 = 6;
  do {
    puVar6 = puVar6 + 1;
    *puVar6 = 0xf41dc;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  return puVar1;
}

