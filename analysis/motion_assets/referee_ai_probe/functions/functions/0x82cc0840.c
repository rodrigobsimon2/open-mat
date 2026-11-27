// rea decompile_all
// name: FUN_82cc0840
// address: 0x82cc0840
// body: available
// range: 0x82cc0840-0x82cc090f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc0840(int param_1)

{
  uint uVar1;
  
  FUN_82cbe938();
  uVar1 = *(uint *)(param_1 + 0x74d4);
  if (uVar1 < 4) {
    if (uVar1 == 1) {
      FUN_82cba590(param_1);
    }
    else if (uVar1 != 2) {
      if (uVar1 == 0) {
        FUN_82cbcc28(param_1);
      }
      else {
        FUN_82cbce38(param_1);
      }
    }
  }
  if (*(int *)(param_1 + 0x74d4) != -1) {
    (**(code **)(&DAT_83335d60 + (*(int *)(param_1 + 0x74d8) + *(int *)(param_1 + 0x74d4) * 0xc) * 4
                ))(param_1);
  }
  FUN_82cbc958(param_1);
  FUN_82cb7790(param_1);
  FUN_82cbb898(param_1);
  func_0x82c4fbd8(*(undefined4 *)(param_1 + 0x77d0));
  func_0x82ca74d8(param_1);
  return;
}

