// rea decompile_all
// name: FUN_82cbb6c8
// address: 0x82cbb6c8
// body: available
// range: 0x82cbb6c8-0x82cbb7cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbb6c8(int param_1)

{
  char cVar3;
  undefined8 uVar1;
  int iVar2;
  undefined1 auStack_70 [88];
  
  if (*(int *)(param_1 + 0x74dc) == -1) {
    *(undefined4 *)(param_1 + 0x755c) = 0xffffffff;
    FUN_82cb92b0(auStack_70,param_1,0);
    cVar3 = func_0x82904660(auStack_70);
    if (cVar3 == '\0') {
      FUN_82efcac0(auStack_70,(ulonglong)*(uint *)(param_1 + 0x6ee4) + 0x330,0x50);
      uVar1 = func_0x822c1278(param_1,auStack_70);
      iVar2 = FUN_82cb7008(param_1);
      if ((iVar2 == 0) || (iVar2 = func_0x82b95cf8(uVar1), iVar2 == 0)) {
        *(undefined4 *)(param_1 + 0x7524) = *(undefined4 *)(param_1 + 0x7520);
        *(undefined4 *)(param_1 + 0x7520) = 0xc2c80000;
      }
      else {
        *(undefined4 *)(param_1 + 0x7554) = 0;
        *(undefined4 *)(param_1 + 0x74dc) = 6;
        *(undefined4 *)(param_1 + 0x76d8) = 0;
        *(undefined4 *)(param_1 + 0x7550) = 0;
      }
    }
    else {
      *(undefined4 *)(param_1 + 0x7524) = *(undefined4 *)(param_1 + 0x7520);
      *(undefined4 *)(param_1 + 0x7520) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x426c) + 0xb0) = 1;
    }
  }
  return 0;
}

