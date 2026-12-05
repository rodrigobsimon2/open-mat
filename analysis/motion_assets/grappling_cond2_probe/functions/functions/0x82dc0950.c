// rea decompile_all
// name: FUN_82dc0950
// address: 0x82dc0950
// body: available
// range: 0x82dc0950-0x82dc0aab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82dc0950(undefined8 param_1,undefined8 param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined8 uVar5;
  uint auStack_4c [19];
  
  iVar2 = FUN_82efc908();
  piVar4 = (int *)param_2;
  iVar3 = (**(code **)(*piVar4 + 0x180))(param_2);
  auStack_4c[1] = 7;
  auStack_4c[2] = 6;
  auStack_4c[0] = 0;
  uVar1 = *(uint *)(piVar4[0x109b] + 0x2b8);
  auStack_4c[3] = 5;
  auStack_4c[4] = 4;
  auStack_4c[5] = 3;
  auStack_4c[6] = 2;
  auStack_4c[7] = 1;
  if (iVar3 != 0) {
    uVar1 = auStack_4c[uVar1];
  }
  if (7 < uVar1) {
    return 0xffffffffffffffff;
  }
  if (uVar1 != 1) {
    if (uVar1 == 2) {
      uVar5 = 1;
      goto LAB_82dc0a28;
    }
    if (((uVar1 == 3) || (uVar1 == 4)) || (uVar1 == 5)) {
      uVar5 = 2;
      goto LAB_82dc0a28;
    }
    if (uVar1 == 6) {
      uVar5 = 3;
      goto LAB_82dc0a28;
    }
  }
  uVar5 = 0;
LAB_82dc0a28:
  iVar3 = func_0x822c2840(param_2);
  if (((iVar3 != 0) && (*(short *)(iVar3 + 2) == 7)) || (param_3 != 0)) {
    iVar2 = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
    if (iVar2 == 0) {
      if (*(float *)(piVar4[0x109b] + 0x2b0) < 0.0) {
        return 3;
      }
    }
    else if (0.0 <= *(float *)(piVar4[0x109b] + 0x2b0)) {
      return 3;
    }
    uVar5 = 1;
  }
  return uVar5;
}

