// rea decompile_all
// name: entry
// address: 0x822bc210
// body: available
// range: 0x822bc210-0x822bc34b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * entry(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  longlong lVar3;
  
  puVar1 = (undefined4 *)FUN_82efc90c();
  puVar1[0x10d] = 0;
  puVar1[0x10e] = 0;
  puVar1[0x10f] = 0;
  puVar1[0x110] = 0;
  puVar1[0x111] = 0;
  puVar1[0x135] = 1;
  *puVar1 = &PTR_FUN_8200f458;
  puVar1[0x130] = 0xffffffff;
  puVar1[0x131] = 0xffffffff;
  puVar1[0x132] = 0;
  lVar3 = 0x1f;
  puVar1[0x133] = 0;
  puVar1[0x134] = 0;
  puVar2 = puVar1 + 0xf;
  puVar1[0x136] = 0;
  puVar1[0x137] = 0;
  puVar1[0x138] = 0xffffffff;
  puVar1[0x139] = 0;
  puVar1[2] = 0x35;
  puVar1[5] = 1;
  puVar1[1] = 0x7fffffff;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 2;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0xffffffff;
  do {
    puVar2[1] = 9999;
    puVar2[2] = 0xffffffff;
    puVar2[3] = 0xffffffff;
    puVar2[4] = 0;
    puVar2[5] = 0xfff;
    puVar2 = puVar2 + 6;
    *puVar2 = 0;
    lVar3 = lVar3 + -1;
  } while (lVar3 != 0);
  puVar1[0xca] = 0xffffffff;
  puVar2 = puVar1 + 0x112;
  puVar1[0xcb] = 0xffffffff;
  lVar3 = 10;
  puVar1[0xcc] = 0xffffffff;
  puVar1[0xcd] = 0xffffffff;
  puVar1[0xce] = 0;
  puVar1[0xcf] = 0;
  puVar1[0xd0] = 0;
  do {
    func_0x828d33f0(puVar2);
    lVar3 = lVar3 + -1;
    puVar2 = puVar2 + 3;
  } while (lVar3 != 0);
  FUN_82efca20(puVar1 + 0xd1,0,0xf0);
  return puVar1;
}

