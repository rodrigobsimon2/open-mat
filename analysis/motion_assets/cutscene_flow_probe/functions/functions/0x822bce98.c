// rea decompile_all
// name: FUN_822bce98
// address: 0x822bce98
// body: available
// range: 0x822bce98-0x822bcfa3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_822bce98(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  iVar1 = func_0x82ed9998();
  if (iVar1 < 0x16) {
    iVar3 = 0x1a;
    piVar2 = &DAT_8200f318;
  }
  else {
    if ((4 < DAT_83576fbc) || (DAT_83576fbc == 1)) {
      return 0;
    }
    if (DAT_83576fbc == 2) {
      iVar3 = 4;
      piVar2 = &DAT_8200f438;
    }
    else {
      if (DAT_83576fbc == 3) {
        return 0;
      }
      if (DAT_83576fbc == 0) {
        piVar2 = &DAT_8200f3e8;
      }
      else {
        piVar2 = &DAT_8200f410;
      }
      iVar3 = 5;
    }
  }
  iVar5 = 0;
  piVar4 = piVar2;
  if (iVar3 != 0) {
    while (*piVar4 != iVar1) {
      iVar5 = iVar5 + 1;
      piVar4 = piVar4 + 2;
      if (iVar3 <= iVar5) {
        return 0;
      }
    }
    iVar6 = piVar2[iVar5 * 2 + 1];
  }
  return iVar6;
}

