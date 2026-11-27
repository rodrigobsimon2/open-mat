// rea decompile_all
// name: FUN_82cbce38
// address: 0x82cbce38
// body: available
// range: 0x82cbce38-0x82cbcef7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbce38(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  iVar1 = *(int *)(param_1 + 0x74d8);
  if ((iVar1 != 0) && (uVar2 = *(uint *)(param_1 + 0x74e0), uVar2 < 8)) {
    if (uVar2 == 1) {
      func_0x82cbcbd8(param_1,0);
      return 0;
    }
    if ((((uVar2 == 2) || (uVar2 == 3)) || (uVar2 == 4)) ||
       (((uVar2 == 5 || (uVar2 == 6)) || (uVar2 != 0)))) {
      if (iVar1 == 4) {
        return 0;
      }
      uVar3 = 4;
    }
    else {
      if (iVar1 == 3) {
        return 0;
      }
      uVar3 = 3;
    }
    *(undefined4 *)(param_1 + 0x74d8) = uVar3;
    *(undefined4 *)(param_1 + 0x68dc) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x7570) = 0;
    *(undefined4 *)(param_1 + 0x7684) = 1;
    *(undefined4 *)(param_1 + 0x756c) = 0;
    *(undefined4 *)(param_1 + 0x7568) = 0;
    *(undefined4 *)(param_1 + 0x7564) = 0;
  }
  return 0;
}

