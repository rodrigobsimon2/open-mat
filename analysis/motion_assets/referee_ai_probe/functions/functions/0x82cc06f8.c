// rea decompile_all
// name: FUN_82cc06f8
// address: 0x82cc06f8
// body: available
// range: 0x82cc06f8-0x82cc083f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cc06f8(int param_1)

{
  int *piVar1;
  int iVar2;
  double dVar3;
  undefined8 local_30;
  undefined8 local_28;
  
  piVar1 = *(int **)(*(int *)(param_1 + 0x7728) + 0xc);
  (**(code **)(*piVar1 + 0xc))(piVar1);
  if (piVar1[10] == 0) {
    local_28 = *(undefined8 *)(param_1 + 0x58);
    FUN_82cbde20(param_1,&local_30,1);
    *(undefined4 *)(param_1 + 0x7524) = *(undefined4 *)(param_1 + 0x7520);
    *(undefined4 *)(param_1 + 0x7520) = 0xc2c80000;
    *(undefined8 *)(param_1 + 0x7580) = local_30;
    *(undefined8 *)(param_1 + 0x7588) = local_28;
    if (*(int *)(param_1 + 0x74d8) != 1) {
      *(undefined4 *)(param_1 + 0x74d8) = 1;
      *(undefined4 *)(param_1 + 0x68dc) = 0x3f800000;
      *(undefined4 *)(param_1 + 0x7564) = 0;
      *(undefined4 *)(param_1 + 0x7568) = 0;
      *(undefined4 *)(param_1 + 0x756c) = 0;
      *(undefined4 *)(param_1 + 0x7684) = 1;
      *(undefined4 *)(param_1 + 0x7570) = 0;
    }
  }
  else {
    iVar2 = piVar1[4];
    if (((-1 < iVar2) && (iVar2 < piVar1[3])) && (iVar2 = iVar2 * 0x40 + piVar1[2], iVar2 != 0)) {
      FUN_82cbe4d8(param_1,*(undefined8 *)(iVar2 + 0x10),*(undefined8 *)(iVar2 + 0x18));
      dVar3 = (double)FUN_82cb7a50(param_1);
      *(undefined4 *)(param_1 + 0x7524) = *(undefined4 *)(param_1 + 0x7520);
      *(float *)(param_1 + 0x7520) = (float)dVar3;
    }
  }
  return 0;
}

