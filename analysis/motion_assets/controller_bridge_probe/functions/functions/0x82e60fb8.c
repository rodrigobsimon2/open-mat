// rea decompile_all
// name: FUN_82e60fb8
// address: 0x82e60fb8
// body: available
// range: 0x82e60fb8-0x82e6164b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e61098 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e610d4 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e612e4 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e61494 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e614c0 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e61564 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e615e0 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82e61648 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e60fb8(undefined8 param_1,longlong param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  undefined4 *puVar9;
  char cVar12;
  undefined8 uVar7;
  undefined8 uVar8;
  int iVar10;
  int iVar11;
  ulonglong uVar13;
  double dVar14;
  double dVar15;
  undefined1 auStack_d0 [208];
  
  puVar9 = (undefined4 *)FUN_82efc8e4();
  piVar3 = (int *)param_2;
  if ((((piVar3[99] != 0) && (piVar3[100] == 0)) ||
      (*(int *)(*(int *)(piVar3[1] + 0x6ee4) + 0x580) != 0)) ||
     (*(int *)(*(int *)(piVar3[1] + 0x6ee4) + 0x57c) != 0)) {
    cVar12 = func_0x82904660(param_2 + 0x134);
    if ((cVar12 != '\0') && ((piVar3[0x65] == 0 || (*(int *)(piVar3[1] + 0x3280) != 0)))) {
      FUN_82efcac0(auStack_d0,param_2 + 0x134,0x50);
      func_0x82e56ca8(param_2,auStack_d0,0);
      if (piVar3[0x62] != -1) {
        func_0x82b98eb0(piVar3[1],piVar3[0x62],0,0,0);
      }
      FUN_82efcac0(puVar9,auStack_d0,0x50);
      FUN_82efc934(puVar9);
      return;
    }
  }
  iVar10 = piVar3[1];
  if ((*(int *)(*(int *)(iVar10 + 0x6ee4) + 0x580) != 0) ||
     (*(int *)(*(int *)(iVar10 + 0x6ee4) + 0x57c) != 0)) {
    func_0x82e5d7f8(puVar9,param_2);
    FUN_82efc934(puVar9);
    return;
  }
  dVar15 = 0.0;
  if (DAT_8333a4dc != 0) {
    bVar4 = false;
    bVar6 = false;
    bVar5 = true;
    if ((*(int *)(iVar10 + 0x39ec) != 0) || (0.0 < *(float *)(iVar10 + 0x39f0))) {
      bVar5 = false;
    }
    uVar1 = *(undefined4 *)(piVar3[1] + 0x5154);
    uVar7 = func_0x82c1cb68(piVar3[1] + 0x5220);
    uVar8 = func_0x82dbc590(*(undefined4 *)(piVar3[1] + 0x5528),0);
    if (piVar3[0x61] < 4) {
      iVar10 = func_0x82d72028(param_2,uVar8);
      iVar11 = (**(code **)(*piVar3 + 0x40))(param_2,uVar8);
      bVar4 = iVar11 != 0 || iVar10 != 0;
      iVar10 = (**(code **)(*piVar3 + 0x3c))(param_2,uVar8);
      if (iVar10 != 0) {
        bVar4 = true;
      }
    }
    if ((((piVar3[0x61] < 3) && (iVar10 = func_0x82d726f8(uVar8,0xd80000), iVar10 != 0)) &&
        ((ulonglong)(uint)piVar3[1] != 0xffffffffffffa9c2)) &&
       (*(short *)(piVar3[1] + 0x5642) == 0x1a)) {
      bVar6 = true;
    }
    iVar10 = piVar3[1];
    *(undefined4 *)(iVar10 + 0x5154) = uVar1;
    *(undefined4 *)(iVar10 + 0x5158) = 0xffffffff;
    uVar13 = (ulonglong)(uint)piVar3[1];
    func_0x82c1cdf0(uVar13 + 0x5220,uVar7,0);
    func_0x82c1cdf0(uVar13 + 0x524c,uVar7,0);
    func_0x82c1cdf0(uVar13 + 0x5278,uVar7,0);
    if (bVar4) {
      iVar10 = (**(code **)(*piVar3 + 0x118))(param_2);
      if (((iVar10 != 0) && (iVar10 = (**(code **)(*piVar3 + 0x124))(param_2,uVar8), iVar10 != 0))
         && ((bVar5 && ((iVar10 = (**(code **)(*piVar3 + 0x120))(param_2), iVar10 != 0 ||
                        (iVar10 = (**(code **)(*piVar3 + 0x11c))(param_2), iVar10 != 0)))))) {
        func_0x82e5d7f8(auStack_d0,param_2);
        FUN_82efcac0(puVar9,auStack_d0,0x50);
        FUN_82efc934(puVar9);
        return;
      }
      iVar10 = (**(code **)(*piVar3 + 0x3c))(param_2,uVar8);
      if (iVar10 != 0) {
        uVar8 = (**(code **)(*(int *)piVar3[1] + 0x180))();
        iVar10 = func_0x82ea2b88((ulonglong)*(uint *)(piVar3[1] + 0x426c) + 0x2ac,uVar8);
        if (((DAT_83574a08 == 0) || (iVar11 = (**(code **)(*(int *)piVar3[1] + 0xbc))(), iVar11 < 0)
            ) || (9 < iVar11)) {
          iVar11 = 0;
        }
        else {
          iVar11 = *(int *)((iVar11 + 0x5f) * 4 + DAT_83574a08);
        }
        if (((iVar11 != 0) &&
            (dVar14 = (double)func_0x82c5ea88(piVar3[1],iVar11,0), dVar14 <= (double)DAT_8333a9e0))
           && ((((iVar10 == 0 && (uVar2 = piVar3[1], (ulonglong)uVar2 != 0xffffffffffffa9c2)) &&
                (((*(short *)(uVar2 + 0x5642) == 0x1f || (*(short *)(uVar2 + 0x5642) == 0x20)) &&
                 (*(int *)(*(int *)(uVar2 + 0x6ee4) + 0x580) == 0)))) &&
               (*(int *)(*(int *)(uVar2 + 0x6ee4) + 0x57c) == 0)))) goto LAB_82e615e4;
      }
      if (bVar5) {
        iVar10 = piVar3[1];
        if ((iVar10 != -0x563e) && (*(short *)(iVar10 + 0x5642) == 0x20)) {
          uVar8 = func_0x82dbc590(*(undefined4 *)(iVar10 + 0x5528),0);
          func_0x82e5ccf0(auStack_d0,param_2,uVar8);
          cVar12 = func_0x82b6f5d8(auStack_d0);
          if (cVar12 != '\0') {
            iVar10 = piVar3[1];
            *(undefined4 *)(iVar10 + 0x5158) = 0xffffffff;
            *(undefined4 *)(iVar10 + 0x5154) = uVar1;
            uVar13 = (ulonglong)(uint)piVar3[1];
            func_0x82c1cdf0(uVar13 + 0x5220,uVar7,0);
            func_0x82c1cdf0(uVar13 + 0x524c,uVar7,0);
            func_0x82c1cdf0(uVar13 + 0x5278,uVar7,0);
          }
          FUN_82efcac0(puVar9,auStack_d0,0x50);
          FUN_82efc934(puVar9);
          return;
        }
        uVar7 = func_0x82dbc590(*(undefined4 *)(iVar10 + 0x5528),0);
        func_0x82e5ccf0(puVar9,param_2,uVar7);
        FUN_82efc934(puVar9);
        return;
      }
    }
    if ((bVar6) && (bVar5)) {
      uVar8 = func_0x82dbc590(*(undefined4 *)(piVar3[1] + 0x5528),0);
      func_0x82e5ccf0(auStack_d0,param_2,uVar8);
      cVar12 = func_0x82b6f5d8(auStack_d0);
      if (cVar12 != '\0') {
        iVar10 = piVar3[1];
        *(undefined4 *)(iVar10 + 0x5154) = uVar1;
        *(undefined4 *)(iVar10 + 0x5158) = 0xffffffff;
        uVar13 = (ulonglong)(uint)piVar3[1];
        func_0x82c1cdf0(uVar13 + 0x5220,uVar7,0);
        func_0x82c1cdf0(uVar13 + 0x524c,uVar7,0);
        func_0x82c1cdf0(uVar13 + 0x5278,uVar7,0);
      }
      FUN_82efcac0(puVar9,auStack_d0,0x50);
      FUN_82efc934(puVar9);
      return;
    }
  }
  iVar10 = piVar3[1];
  if ((((iVar10 == -0x563e) ||
       ((*(short *)(iVar10 + 0x5646) != 0x21 &&
        ((iVar10 == -0x563e || (*(short *)(iVar10 + 0x5646) != 0x22)))))) &&
      (*(int *)(*(int *)(iVar10 + 0x6ee4) + 0xb64) == 0)) && (*(int *)(iVar10 + 0x52c8) != 0)) {
    *(undefined4 *)(piVar3[1] + 0x52c8) = 0;
    (**(code **)(*(int *)piVar3[1] + 0x20c))(puVar9);
    FUN_82efc934(puVar9);
    return;
  }
LAB_82e615e4:
  puVar9[7] = (float)dVar15;
  puVar9[4] = (float)dVar15;
  puVar9[0x13] = 0;
  puVar9[0x12] = 0;
  puVar9[0x11] = 0xffffffff;
  puVar9[0x10] = 0xffffffff;
  puVar9[0xf] = 0xffffffff;
  puVar9[0xe] = 0;
  puVar9[0xd] = 0;
  puVar9[0xc] = 0;
  puVar9[0xb] = 0xffffffff;
  puVar9[10] = 0;
  puVar9[9] = 1;
  puVar9[8] = 8;
  puVar9[6] = 0;
  puVar9[5] = 0;
  puVar9[3] = 0xffffffff;
  puVar9[2] = 0;
  puVar9[1] = 2;
  *puVar9 = 0xffffffff;
  FUN_82efc934(puVar9);
  return;
}

