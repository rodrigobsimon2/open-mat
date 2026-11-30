// rea decompile_all
// name: FUN_82d82120
// address: 0x82d82120
// body: available
// range: 0x82d82120-0x82d822e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 489f24eeed766608970dcfb5e49da8c25df4c9c0821b4a6033792560a9448545
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d822c0 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d822d4 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d822e4 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_ik_probe/seeds.tsv (sha256 9739eee7625f677b7c45a8622a01356f7892cb8a383a0514a38b5a0fd7c28ad8: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d82120(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  undefined8 uVar10;
  uint uVar11;
  undefined8 uVar12;
  
  iVar5 = FUN_82efc8e8();
  uVar8 = (uint)param_3;
  if (((((int)uVar8 < 0) || (4 < (int)uVar8)) || ((int)param_2 < 0)) || (0xf < (int)param_2)) {
    FUN_82efc938(0);
    return;
  }
  iVar2 = *(int *)((int)((param_2 + 0x1bbbU & 0xffffffff) << 2) + iVar5);
  iVar4 = uVar8 * 0xb0 + iVar2;
  if (*(int *)(iVar4 + 0xd30) == 1) {
    if (*(int *)(iVar4 + 0xd34) == *(int *)(iVar5 + 0x2ee4)) {
      uVar10 = 0xe1;
    }
    else {
      if (*(int *)(iVar4 + 0xd34) != *(int *)(iVar5 + 0x664)) goto LAB_82d822a4;
      uVar10 = 0xfa;
    }
    uVar12 = 0;
    iVar6 = func_0x82c1e0b8(0,iVar2,uVar10);
    while ((iVar6 != 0 && (*(short *)(iVar6 + 2) == 0))) {
      iVar1 = *(int *)(iVar6 + 4);
      iVar7 = *(int *)(iVar6 + 8);
      iVar6 = *(int *)(iVar6 + 0xc);
      iVar3 = iVar1 / 100 + (iVar1 >> 0x1f);
      uVar11 = iVar1 + (iVar3 - (iVar3 >> 0x1f)) * -100;
      if ((*(int *)(iVar2 + 0x56c) != 0) || (*(int *)(iVar2 + 0x4c) != 0)) {
        if (uVar11 != 4) {
          uVar9 = uVar11 + 1;
          uVar11 = (((int)uVar11 >> 1) + (uint)((int)uVar11 < 0 && (uVar11 & 1) != 0)) * 2 +
                   uVar9 + (((int)uVar9 >> 1) + (uint)((int)uVar9 < 0 && (uVar9 & 1) != 0)) * -2;
        }
        iVar7 = func_0x82e16eb0(iVar7);
        iVar6 = func_0x82e16eb0(iVar6);
      }
      if (((uVar11 == uVar8) && (iVar7 == *(int *)(iVar4 + 0xd44))) &&
         (iVar6 == *(int *)(iVar4 + 0xd48))) {
        FUN_82efc938(1);
        return;
      }
      iVar6 = func_0x82c1e0b8(uVar12,iVar2,uVar10);
    }
  }
LAB_82d822a4:
  FUN_82d814a0(iVar5,param_2,param_3);
  FUN_82efc938(0);
  return;
}

