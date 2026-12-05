// rea decompile_all
// name: FUN_82dcef50
// address: 0x82dcef50
// body: available
// range: 0x82dcef50-0x82dcf14f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82dcf0bc to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dcf140 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dcf14c to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dcef50(undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar6;
  int iVar7;
  longlong lVar3;
  longlong lVar4;
  ulonglong uVar5;
  int *piVar8;
  longlong lVar9;
  int *piVar10;
  uint local_60 [24];
  
  iVar6 = FUN_82efc8f8();
  piVar8 = (int *)param_2;
  iVar7 = (**(code **)(*piVar8 + 0xbc))(param_2);
  if ((iVar7 < 0) || (9 < iVar7)) {
    piVar10 = (int *)0x0;
  }
  else {
    piVar10 = *(int **)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  lVar3 = (**(code **)(*piVar8 + 0x180))(param_2);
  lVar4 = (**(code **)(*piVar10 + 0x180))(piVar10);
  if (param_4 == 0) {
    iVar7 = piVar8[0x3dd];
    uVar5 = (**(code **)(*piVar8 + 0x180))(param_2);
    if (uVar5 != (iVar7 == 1)) {
      uVar1 = *(uint *)(iVar6 + 8);
      local_60[0] = 2;
      local_60[1] = 3;
      local_60[2] = 3;
      local_60[3] = 2;
      uVar2 = (int)uVar1 / 10 + ((int)uVar1 >> 0x1f);
      uVar5 = (longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f);
      lVar9 = ((ulonglong)local_60[(uint)(lVar3 != 0) * 2 + (uint)(lVar4 != 0)] +
               ((ulonglong)local_60[(uint)(lVar3 != 0) * 2 + (uint)(lVar4 != 0)] & 0x3fffffff) * 4 &
              0x7fffffff) * 2 +
              (ulonglong)uVar1 + (uVar5 + (uVar5 & 0x3fffffff) * 4 & 0x7fffffff) * -2;
      iVar7 = func_0x82ba1240(param_2,iVar6,lVar9);
      if (iVar7 != 0) {
        *(int *)(iVar6 + 8) = (int)lVar9;
        FUN_82efc948(1);
        return;
      }
    }
  }
  local_60[0] = 0;
  local_60[3] = 0;
  local_60[1] = 1;
  local_60[2] = 1;
  uVar1 = *(uint *)(iVar6 + 8);
  uVar2 = (int)uVar1 / 10 + ((int)uVar1 >> 0x1f);
  uVar5 = (longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f);
  lVar3 = ((ulonglong)local_60[(uint)(lVar3 != 0) * 2 + (uint)(lVar4 != 0)] +
           ((ulonglong)local_60[(uint)(lVar3 != 0) * 2 + (uint)(lVar4 != 0)] & 0x3fffffff) * 4 &
          0x7fffffff) * 2 + (ulonglong)uVar1 + (uVar5 + (uVar5 & 0x3fffffff) * 4 & 0x7fffffff) * -2;
  iVar7 = func_0x82ba1240(param_2,iVar6,lVar3);
  if (iVar7 != 0) {
    *(int *)(iVar6 + 8) = (int)lVar3;
    FUN_82efc948(1);
    return;
  }
  FUN_82efc948(0);
  return;
}

