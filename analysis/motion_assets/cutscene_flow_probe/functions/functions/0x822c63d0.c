// rea decompile_all
// name: FUN_822c63d0
// address: 0x822c63d0
// body: available
// range: 0x822c63d0-0x822c6543 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c63d0(int *param_1)

{
  uint uVar1;
  
  uVar1 = param_1[2];
  param_1[2] = uVar1 | 0x80000000;
  if (DAT_83574a00 != 0) {
    if ((*(int *)(DAT_83574a00 + 8) == 1) || (*(int *)(DAT_83574a00 + 8) != 2)) {
      uVar1 = uVar1 | 0x80000000;
    }
    else {
      uVar1 = uVar1 & 0x7fffffff;
    }
    param_1[2] = uVar1;
  }
  uVar1 = param_1[2];
  param_1[2] = uVar1 & 0xbfffffff;
  if (DAT_8333e6e4 != 0) {
    func_0x82eeb5c0(uVar1 >> 0x1f);
    param_1[2] = param_1[2] | 0x40000000;
  }
  uVar1 = param_1[2];
  param_1[2] = uVar1 & 0xdfffffff;
  if (DAT_833564a8 == 0) {
    if ((uVar1 & 0x80000000) == 0) {
      func_0x82229058();
    }
    else {
      func_0x822291b8();
    }
    param_1[2] = param_1[2] | 0x20000000;
  }
  uVar1 = param_1[2];
  param_1[2] = uVar1 & 0xefffffff;
  if ((uVar1 & 0x20000000) == 0) {
    if (((DAT_8344ac54 != 0) && (DAT_83356480 != 0)) && (*(int *)(DAT_833564a8 + 0x100) != 0))
    goto LAB_822c64f4;
    func_0x82bab868();
  }
  func_0x82bab400();
  param_1[2] = param_1[2] | 0x10000000;
LAB_822c64f4:
  param_1[2] = param_1[2] & 0xf7ffffff;
  if (DAT_835749f0 == 0) {
    func_0x82ed2168();
    param_1[2] = param_1[2] | 0x8000000;
  }
  *param_1 = *param_1 + 1;
  return;
}

