// rea decompile_all
// name: FUN_82dbaa38
// address: 0x82dbaa38
// body: available
// range: 0x82dbaa38-0x82dbaff7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_82dbaa38(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  bool bVar2;
  undefined4 uVar3;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar4;
  char cVar13;
  undefined2 uVar12;
  longlong lVar5;
  uint uVar11;
  byte bVar14;
  uint uVar15;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  
  piVar6 = (int *)FUN_82efc8f0();
  piVar1 = (int *)piVar6[1];
  bVar14 = 1;
  iVar7 = (**(code **)(*piVar1 + 0xbc))(piVar1);
  if ((iVar7 < 0) || (9 < iVar7)) {
    iVar7 = 0;
  }
  else {
    iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar8 = func_0x822c2840(piVar1);
  if (iVar7 == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x822c2840(iVar7);
    bVar14 = -(*(int *)(iVar7 + 0xefc) == 0) & 1;
  }
  if (5 < piVar1[0xbfb]) {
    return bVar14;
  }
  if (iVar8 == 0) {
    return bVar14;
  }
  if ((*(short *)(iVar8 + 2) != 8) && (*(short *)(iVar8 + 2) != 9)) {
    return bVar14;
  }
  if (*(short *)(iVar8 + 10) == 0x26a) {
    return bVar14;
  }
  if ((iVar9 != 0) && (*(short *)(iVar9 + 10) == 0x26a)) {
    return bVar14;
  }
  iVar10 = func_0x82db1668(piVar1);
  if (iVar10 != 0) {
    return bVar14;
  }
  if (*(short *)(iVar8 + 10) == 0x25f) {
    return bVar14;
  }
  if (*(short *)(iVar8 + 10) == 0x26b) {
    return bVar14;
  }
  iVar10 = func_0x82db1668(iVar7);
  if (iVar10 != 0) {
    return bVar14;
  }
  if (iVar9 != 0) {
    if (*(short *)(iVar9 + 10) == 0x25f) {
      return bVar14;
    }
    if (*(short *)(iVar9 + 10) == 0x26b) {
      return bVar14;
    }
  }
  iVar10 = func_0x82db4608(piVar1);
  if (((((iVar10 != 0) || (*(short *)(iVar8 + 10) == 0x25e)) || (*(short *)(iVar8 + 10) == 0x26e))
      || (iVar10 = func_0x82db4608(iVar7), iVar10 != 0)) ||
     ((iVar9 != 0 && ((*(short *)(iVar9 + 10) == 0x25e || (*(short *)(iVar9 + 10) == 0x26e)))))) {
    iVar8 = func_0x82db4608(piVar1);
    if (iVar8 != 0) {
      func_0x82baa568(piVar1,10,0);
    }
    iVar8 = func_0x82db4608(iVar7);
    if (iVar8 == 0) {
      return bVar14;
    }
    func_0x82baa568(iVar7,10,0);
    return bVar14;
  }
  iVar9 = func_0x82ba58f8(piVar1);
  if (((iVar9 != 0) || ((iVar7 != 0 && (iVar9 = func_0x82ba58f8(iVar7), iVar9 != 0)))) &&
     ((piVar1[0x3bf] == 0 && ((iVar7 != 0 && (*(int *)(iVar7 + 0xefc) == 0)))))) {
    return bVar14;
  }
  if (*(short *)(iVar8 + 4) == 0xe) {
    return bVar14;
  }
  iVar8 = func_0x82b9ed88(piVar1,10,1,1);
  if (((iVar8 != 0) && (iVar8 = func_0x82b8f880(piVar1,10), iVar8 != 0)) &&
     (*(short *)(iVar8 + 10) == 0x25c)) {
    return bVar14;
  }
  bVar2 = false;
  iVar8 = func_0x82b7baa8(DAT_83574a08,0);
  if (iVar8 == 0) {
    iVar8 = func_0x82b7ac98(piVar1);
    if (iVar8 != 0) goto LAB_82dbac80;
    if (iVar7 != 0) {
      iVar8 = func_0x82b7ac98(iVar7);
      goto LAB_82dbac7c;
    }
  }
  else {
    iVar8 = *(int *)(iVar8 + 0x770c);
LAB_82dbac7c:
    if (iVar8 != 0) {
LAB_82dbac80:
      bVar2 = true;
      goto LAB_82dbac84;
    }
  }
  iVar8 = (**(code **)(*piVar6 + 0xfc))(piVar6);
  uVar3 = DAT_83576fd8;
  if (iVar8 != 0) {
    uVar12 = func_0x82c5d490(piVar1);
    lVar5 = func_0x82eddc18(uVar3,0xd,0x49,uVar12,0,piVar1);
    if ((int)lVar5 < 2) {
      uVar15 = -(uint)(lVar5 == 1) & 2;
      uVar11 = func_0x82db44c0(piVar6[1]);
      if (uVar11 != uVar15) {
        iVar7 = piVar6[1];
        *(undefined4 *)(iVar7 + 0x3c9c) = 0xffffffff;
        if (uVar15 == 2) {
          *(undefined4 *)(iVar7 + 0x3ca0) = 2;
        }
        else {
          *(undefined4 *)(iVar7 + 0x3ca0) = 1;
        }
        func_0x82dba2b8(&local_b0,piVar6,0xffffffffffffffff,8,0);
        return bVar14;
      }
    }
  }
LAB_82dbac84:
  uVar4 = func_0x82d861c8(*(undefined4 *)(piVar6[1] + 0x552c),3);
  entry(&local_b0,param_2,uVar4);
  if (bVar2) {
    local_b0 = func_0x82d861c8(*(undefined4 *)(piVar6[1] + 0x552c),4);
    local_ac = 2;
    local_a8 = 0;
    local_a4 = 0xffffffff;
    local_9c = 0;
    local_98 = 0;
    local_a0 = 0;
    local_90 = 8;
    local_94 = 0;
    local_8c = 1;
    local_88 = 0;
    local_84 = 0xffffffff;
    local_80 = 0;
    local_7c = 0;
    local_78 = 0;
    local_74 = 0xffffffff;
    local_70 = 0xffffffff;
    local_6c = 0xffffffff;
    local_68 = 0;
    local_64 = 0;
    cVar13 = func_0x82904660(&local_b0);
    if (cVar13 != '\0') {
      FUN_82efcac0(param_2,&local_b0,0x50);
    }
  }
  cVar13 = func_0x82904660(param_2);
  if (cVar13 != '\0') {
    iVar8 = func_0x82ba56d0(piVar1);
    if ((iVar8 != 0) && (iVar8 = func_0x82ba4bd8(piVar1), iVar8 != 0)) {
      func_0x82baa7b0(piVar1);
    }
    func_0x82db01b8(piVar1,0);
    func_0x82baa568(piVar1,0xb,1);
    func_0x82d81568(piVar1,0,1,0xffffffffffffffff);
    func_0x82d81568(piVar1,1,1,0xffffffffffffffff);
    piVar1[0xbfb] = 6;
    if (iVar7 != 0) {
      iVar8 = func_0x82ba56d0(iVar7);
      if ((iVar8 != 0) && (iVar8 = func_0x82ba4bd8(iVar7), iVar8 != 0)) {
        func_0x82baa7b0(iVar7);
      }
      func_0x82db01b8(iVar7,0);
      func_0x82baa568(iVar7,0xb,1);
      func_0x82d81568(iVar7,0,1,0xffffffffffffffff);
      func_0x82d81568(iVar7,1,1,0xffffffffffffffff);
      *(undefined4 *)(iVar7 + 0x2fec) = 6;
    }
    iVar7 = func_0x82b9d000(piVar1,param_2,0,0);
    piVar6 = (int *)param_2;
    if (2 < iVar7) {
      iVar7 = func_0x82bfed68();
      piVar6[2] = iVar7;
    }
    iVar7 = (**(code **)(*piVar1 + 0x180))(piVar1);
    piVar6[6] = iVar7;
    if ((piVar6[1] == 2) && (*piVar6 == 0x31017)) {
      iVar7 = func_0x82bfed68();
      piVar6[6] = (uint)(iVar7 != 1);
    }
    bVar14 = 1;
  }
  return bVar14;
}

