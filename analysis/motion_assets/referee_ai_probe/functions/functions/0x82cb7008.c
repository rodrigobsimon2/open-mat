// rea decompile_all
// name: FUN_82cb7008
// address: 0x82cb7008
// body: available
// range: 0x82cb7008-0x82cb7193 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cb7008(int param_1)

{
  uint uVar1;
  int *piVar2;
  double dVar3;
  
  if (*(float *)(param_1 + 0x7760) < *(float *)(param_1 + 0x7550)) {
    uVar1 = *(uint *)(param_1 + 0x7754);
    if (uVar1 == 0) {
      if (DAT_833c80d4 * 5.0 < (float)(longlong)*(int *)(param_1 + 0x7554)) {
        piVar2 = *(int **)(param_1 + 0x6ee4);
        if (piVar2 == (int *)0x0) {
          return 1;
        }
        dVar3 = (double)(**(code **)(*piVar2 + 0x30))(piVar2,0xa6);
        if (dVar3 < 0.0) {
          return 1;
        }
        if ((double)*(float *)(*(int *)(param_1 + 0x6ee4) + 0x30) == dVar3) {
          return 1;
        }
        return 0;
      }
    }
    else if (uVar1 == 1) {
      if (DAT_833c80d4 * 5.0 < (float)(longlong)*(int *)(param_1 + 0x7554)) {
        return 1;
      }
    }
    else if (uVar1 < 3) {
      if (DAT_833c80d4 * 5.0 < (float)(longlong)*(int *)(param_1 + 0x7554)) {
        return 1;
      }
    }
    else if (*(float *)(param_1 + 0x7760) < (float)(longlong)*(int *)(param_1 + 0x7554)) {
      return 1;
    }
  }
  return 0;
}

