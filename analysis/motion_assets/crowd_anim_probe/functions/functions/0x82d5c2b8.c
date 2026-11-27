// rea decompile_all
// name: FUN_82d5c2b8
// address: 0x82d5c2b8
// body: available
// range: 0x82d5c2b8-0x82d5c42b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d5c2b8(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  longlong lVar3;
  
  puVar1 = (undefined4 *)FUN_82efc90c();
  func_0x82e8d640();
  *puVar1 = &PTR_FUN_8214ff20;
  puVar1[0xdf] = 0;
  puVar1[0xe0] = 0;
  func_0x8224b0d0(puVar1 + 0xd8);
  func_0x8274bfc8(puVar1 + 0xe1);
  puVar1[0x110] = 0;
  puVar1[0x112] = 0;
  puVar1[0x114] = 0;
  puVar1[0x10f] = 0xffff;
  puVar1[0x111] = 0xffff;
  puVar1[0x113] = 0xffff;
  puVar1[0x115] = 0xffff;
  puVar1[0x116] = 0;
  puVar1[0x117] = 0xffff;
  puVar1[0x118] = 0;
  puVar1[0x119] = 0xffff;
  puVar1[0x11a] = 0;
  puVar1[0x11b] = 0;
  puVar1[0x11c] = 0;
  puVar1[0x11d] = 0;
  puVar1[0x11e] = 0;
  puVar1[0x11f] = 0;
  puVar1[0x120] = 0;
  puVar1[0x121] = 0;
  puVar1[0x122] = 0;
  puVar1[0x123] = 0;
  puVar1[0x124] = 0;
  puVar1[0x125] = 0;
  puVar1[0x126] = 0;
  puVar1[0x127] = 0;
  puVar1[0x128] = 0;
  puVar1[0x130] = 1;
  puVar1[0x131] = 8;
  puVar1[0x132] = 0;
  puVar1[0x133] = 0;
  puVar1[0x134] = 0;
  puVar1[0x135] = 0xffffffff;
  puVar1[0x136] = 0xffffffff;
  puVar1[0x137] = 0;
  puVar1[0x138] = 0;
  puVar1[0x13f] = 0xffff;
  puVar1[0x140] = 0;
  puVar1[0x141] = 0xffff;
  puVar1[0x142] = 0;
  puVar1[0x143] = 0;
  puVar1[0x144] = 0;
  puVar1[0x145] = 0;
  puVar1[0x146] = 0;
  puVar1[0x147] = 0;
  puVar1[0x148] = 0;
  puVar1[0x149] = 0;
  puVar1[0x14a] = 0;
  puVar1[0x14b] = 0;
  puVar1[0x14c] = 0;
  puVar1[0x14d] = 0;
  func_0x8224b0d0(puVar1 + 0xd8);
  puVar2 = puVar1 + 0xd4;
  puVar1[300] = 0x3f800000;
  lVar3 = 2;
  puVar1[0x12d] = 0x3f800000;
  puVar1[0x12e] = 0x3f800000;
  puVar1[0x12f] = 0x3f800000;
  do {
    puVar2[0x65] = 0;
    puVar2 = puVar2 + 1;
    *puVar2 = 0;
    lVar3 = lVar3 + -1;
  } while (lVar3 != 0);
  puVar1[0x13b] = 0;
  puVar1[0x13c] = 0;
  puVar1[0x13d] = 0;
  puVar1[0x13e] = 0;
  return puVar1;
}

