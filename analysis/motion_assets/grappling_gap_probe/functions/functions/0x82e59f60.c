// rea decompile_all
// name: FUN_82e59f60
// address: 0x82e59f60
// body: available
// range: 0x82e59f60-0x82e5a69f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e59f60(undefined8 param_1,undefined8 param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  undefined4 *puVar7;
  undefined8 uVar3;
  int iVar8;
  int iVar9;
  longlong lVar4;
  undefined8 uVar5;
  undefined4 uVar10;
  int iVar11;
  undefined8 uVar6;
  char cVar12;
  ulonglong uVar13;
  uint uVar14;
  int *piVar15;
  undefined1 auStack_3d8 [24];
  undefined1 auStack_3c0 [80];
  undefined4 local_370;
  undefined4 local_36c;
  undefined4 local_368;
  undefined4 local_364;
  undefined4 local_360;
  undefined4 local_35c;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined4 local_344;
  undefined4 local_340;
  undefined4 local_33c;
  undefined1 auStack_330 [4];
  int local_32c;
  undefined1 auStack_2e0 [8];
  int local_2d8;
  undefined1 auStack_290 [80];
  undefined1 auStack_240 [80];
  undefined1 auStack_1f0 [80];
  undefined1 auStack_1a0 [80];
  undefined1 auStack_150 [80];
  undefined1 auStack_100 [80];
  undefined1 auStack_b0 [176];
  
  puVar7 = (undefined4 *)FUN_82efc8f0();
  *puVar7 = 0;
  puVar7[4] = 0;
  puVar7[1] = 0;
  puVar7[7] = 0;
  puVar7[2] = 0;
  puVar7[3] = 0xffffffff;
  puVar7[5] = 0;
  puVar7[6] = 0;
  puVar7[8] = 8;
  puVar7[9] = 1;
  puVar7[10] = 0;
  puVar7[0xb] = 0xffffffff;
  puVar7[0xc] = 0;
  puVar7[0xd] = 0;
  puVar7[0xe] = 0;
  puVar7[0xf] = 0xffffffff;
  puVar7[0x10] = 0xffffffff;
  puVar7[0x11] = 0xffffffff;
  puVar7[0x12] = 0;
  puVar7[0x13] = 0;
  iVar2 = (int)param_2;
  iVar8 = *(int *)(iVar2 + 4);
  FUN_82efcac0(auStack_330,(ulonglong)*(uint *)(iVar8 + 0x6ee4) + 0x330,0x50);
  if (local_32c == 3) {
    uVar3 = FUN_82b9c7e8(iVar8,auStack_330);
    iVar8 = func_0x82b97330(iVar8,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar8 = FUN_82b99578(iVar8,uVar3);
  }
  piVar15 = *(int **)(iVar2 + 4);
  if (((piVar15[0x1b0e] != 0) && (piVar15[0x1b18] != -1)) && (DAT_83574a08 != 0)) {
    iVar9 = (**(code **)(*piVar15 + 0xbc))();
    if (iVar9 < 0) {
      return puVar7;
    }
    if (9 < iVar9) {
      return puVar7;
    }
    piVar15 = *(int **)((iVar9 + 0x5f) * 4 + DAT_83574a08);
  }
  if (piVar15 == (int *)0x0) {
    return puVar7;
  }
  iVar9 = (**(code **)(*piVar15 + 0xbc))(piVar15);
  if ((iVar9 < 0) || (9 < iVar9)) {
    iVar9 = 0;
  }
  else {
    iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
  }
  if (param_3 != 1) {
    if (param_3 == 3) {
      *(undefined4 *)(*(int *)(iVar2 + 4) + 0x3d1c) = 1;
    }
    else if (param_3 != 4) {
      return puVar7;
    }
    FUN_82efcac0(puVar7,auStack_330,0x50);
    puVar7[2] = 1;
    *(undefined4 *)(*(int *)(iVar2 + 4) + 0x3d08) = 1;
    return puVar7;
  }
  if (((iVar8 != 0) && (*(short *)(iVar8 + 4) == 3)) && (*(short *)(iVar8 + 6) != 0x12)) {
    uVar3 = FUN_82e47318(auStack_100,param_2);
    FUN_82efcac0(puVar7,uVar3,0x50);
    return puVar7;
  }
  if (piVar15[0x14e8] != 0) {
    lVar4 = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
    uVar13 = (ulonglong)(uint)piVar15[0x14e8] - 6;
    if (3 < (uVar13 & 0xffffffff)) {
      return puVar7;
    }
    bVar1 = (int)uVar13 != 0;
    if ((ulonglong)(uint)piVar15[0x14e8] == 7 && bVar1) {
      uVar3 = FUN_82c8ad30(auStack_1a0,piVar15,1,2,2,0);
      FUN_82efcac0(puVar7,uVar3,0x50);
      puVar7[6] = (uint)LZCOUNT((int)lVar4) >> 5;
      return puVar7;
    }
    if (uVar13 == 2 && bVar1) {
      uVar3 = FUN_82c8ad30(auStack_240,piVar15,0xc,1,1,0);
      FUN_82efcac0(puVar7,uVar3,0x50);
      puVar7[6] = (uint)(lVar4 != 0);
      return puVar7;
    }
    if (!bVar1) {
      uVar3 = FUN_82c8ad30(auStack_290,piVar15,1,1,1,0);
      FUN_82efcac0(puVar7,uVar3,0x50);
      puVar7[6] = (uint)(lVar4 != 0);
      return puVar7;
    }
    uVar3 = FUN_82c8ad30(auStack_1f0,piVar15,0xc,2,2,0);
    FUN_82efcac0(puVar7,uVar3,0x50);
    puVar7[6] = (uint)LZCOUNT((int)lVar4) >> 5;
    return puVar7;
  }
  if (*(int *)(iVar2 + 0x68) != 0) {
    *(undefined4 *)(iVar2 + 0x68) = 0;
    if (DAT_83574a08 != 0) {
      if (*(int *)(DAT_83574a08 + 0x3780) == *(int *)(*(int *)(iVar2 + 4) + 0x664)) {
        uVar10 = *(undefined4 *)(iVar2 + 0x70);
        local_33c = FUN_82c911b0(*(undefined4 *)(*(int *)(iVar2 + 4) + 0x426c));
        local_350 = *(undefined4 *)(iVar2 + 0x6c);
        local_34c = 0xffffffff;
        local_348 = 0xffffffff;
        local_340 = 0;
        local_344 = uVar10;
        func_0x82b45878(DAT_83574a08 + 0x3780,&local_350);
      }
      if (*(int *)(DAT_83574a08 + 0x3884) == *(int *)(*(int *)(iVar2 + 4) + 0x664)) {
        uVar10 = *(undefined4 *)(iVar2 + 0x70);
        local_35c = FUN_82c911b0(*(undefined4 *)(*(int *)(iVar2 + 4) + 0x426c));
        local_370 = *(undefined4 *)(iVar2 + 0x6c);
        local_36c = 0xffffffff;
        local_368 = 0xffffffff;
        local_360 = 0;
        local_364 = uVar10;
        func_0x82b45878(DAT_83574a08 + 0x3884,&local_370);
      }
    }
    *(undefined4 *)(iVar2 + 0x70) = 0;
    *(undefined4 *)(iVar2 + 0x6c) = 0xfffffffe;
    lVar4 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    FUN_82efcac0(puVar7,lVar4 + 0x154,0x50);
    uVar10 = *(undefined4 *)(iVar2 + 4);
    uVar3 = func_0x82c8be58(uVar10);
    FUN_82c8ba38(uVar3,uVar10,puVar7);
    uVar3 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    func_0x828fbb08(uVar3,0);
    uVar3 = entry(*(undefined4 *)(iVar2 + 4),puVar7);
    uVar3 = FUN_82c88220(0,*(undefined4 *)(iVar2 + 4),uVar3);
    uVar5 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    func_0x82c888b0(uVar5,uVar3);
    uVar5 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    func_0x82c888a0(uVar5,uVar3);
    iVar8 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    *(undefined4 *)(iVar8 + 0x1a4) = 0;
    uVar10 = FUN_82c885f8(*(undefined4 *)(iVar2 + 4),puVar7);
    iVar8 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    *(undefined4 *)(iVar8 + 0x144) = uVar10;
    if (DAT_83574a68 == 0) {
      return puVar7;
    }
    uVar14 = *(uint *)(*(int *)(iVar2 + 4) + 0x664);
    if ((int)uVar14 < 0) {
      return puVar7;
    }
    if (1 < (int)uVar14) {
      return puVar7;
    }
    if (*(int *)((int)(((ulonglong)uVar14 + 1 & 0xffffffff) << 2) + DAT_83574a68) == 0) {
      return puVar7;
    }
    if ((-1 < (int)uVar14) && ((int)uVar14 < 2)) {
      FUN_82bb59f8(*(undefined4 *)((int)(((ulonglong)uVar14 + 1 & 0xffffffff) << 2) + DAT_83574a68),
                   3,0);
      return puVar7;
    }
    FUN_82bb59f8(0,3,0);
    return puVar7;
  }
  iVar11 = FUN_82e39458(*(undefined4 *)(iVar2 + 4));
  if (iVar11 != 0) {
    iVar8 = *(int *)(iVar2 + 4);
    lVar4 = (ulonglong)*(uint *)(iVar8 + 0x6ee4) + 0x330;
    FUN_82efcac0(auStack_2e0,lVar4,0x50);
    if (local_2d8 != 0) {
      return puVar7;
    }
    uVar14 = *(uint *)(iVar9 + 0x3084);
    if (DAT_8333a6c0 == 0) {
      uVar14 = (uint)LZCOUNT(uVar14) >> 5;
    }
    else {
      uVar14 = (int)((ulonglong)uVar14 + 1) - (uVar14 + ((ulonglong)uVar14 + 1 == 0));
    }
    if (uVar14 == 0) {
      return puVar7;
    }
    if (*(int *)(iVar8 + 0x3d28) != 0) {
      return puVar7;
    }
    iVar8 = FUN_82ba1240(iVar8,lVar4,0x1e);
    if (iVar8 == 0) {
      return puVar7;
    }
    FUN_82efcac0(puVar7,lVar4,0x50);
    puVar7[2] = 0x1e;
    func_0x82c8be68(*(undefined4 *)(iVar2 + 4));
    func_0x82cf8390();
    return puVar7;
  }
  if (iVar8 != 0) {
    if (*(short *)(iVar8 + 4) == 0xd) {
      iVar8 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
      uVar10 = *(undefined4 *)(iVar8 + 0x14c);
      func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
      uVar3 = func_0x82c88898();
      func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
      uVar5 = func_0x82c888a8();
      func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
      uVar6 = func_0x82c888b8();
      uVar3 = FUN_82c8ad30(auStack_150,*(undefined4 *)(iVar2 + 4),uVar6,uVar5,uVar3,uVar10);
    }
    else {
      if (*(short *)(iVar8 + 4) != 0xc) goto LAB_82e5a620;
      uVar3 = FUN_82c5ef00(auStack_b0,*(undefined4 *)(iVar2 + 4));
    }
    FUN_82efcac0(puVar7,uVar3,0x50);
  }
LAB_82e5a620:
  cVar12 = func_0x82904660(puVar7);
  if (cVar12 != '\0') {
    iVar8 = func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    FUN_82efcac0(auStack_3c0,puVar7,0x50);
    FUN_82efcac0(auStack_3d8,iVar8 + 0x18c,0x18);
    FUN_82c883f8(*(undefined4 *)(iVar2 + 4),*(undefined8 *)(iVar8 + 0x154),
                 *(undefined8 *)(iVar8 + 0x15c),*(undefined8 *)(iVar8 + 0x164),
                 *(undefined8 *)(iVar8 + 0x16c),*(undefined8 *)(iVar8 + 0x174),
                 *(undefined8 *)(iVar8 + 0x17c),*(undefined8 *)(iVar8 + 0x184));
    func_0x82c8be58(*(undefined4 *)(iVar2 + 4));
    FUN_82c88b70();
  }
  return puVar7;
}

