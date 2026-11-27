// rea decompile_all
// name: FUN_82ca3520
// address: 0x82ca3520
// body: available
// range: 0x82ca3520-0x82ca4ee3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2d9a474a430cf1cf5ac08ac783ae23caa6b1cf32f1037ee9aec3ecdee77e2c69
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/driver_writer_probe/seeds.tsv (sha256 8dd0c96629b9912099997433b2d5fc63cca9031b6b133372b8e07288ad10a5e5: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ca3520(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 ulonglong param_5,int param_6,ulonglong param_7,int param_8)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar8;
  int iVar9;
  ulonglong uVar3;
  int iVar10;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong lVar6;
  uint *puVar11;
  int iVar12;
  undefined8 uVar7;
  int *piVar13;
  undefined4 *puVar14;
  int *piVar15;
  uint *puVar16;
  int iVar17;
  float *pfVar18;
  int iVar19;
  int iVar20;
  longlong lVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  float local_740 [4];
  uint local_730;
  float local_72c;
  float local_728;
  uint local_724;
  float local_720;
  float local_71c;
  uint local_718;
  float local_714;
  float local_710;
  uint local_70c;
  float local_708;
  float local_704 [9];
  longlong local_6e0;
  undefined *local_6d0;
  int local_6cc;
  char *local_6c8;
  undefined4 local_6c4;
  char *local_6c0;
  undefined4 local_6bc;
  char *local_6b8;
  undefined4 local_6b4;
  char *local_6b0;
  undefined4 local_6ac;
  char *local_6a8;
  undefined4 local_6a4;
  char *local_6a0;
  undefined4 local_69c;
  char *local_698;
  undefined4 local_694;
  char *local_690;
  undefined4 local_68c;
  char *local_688;
  undefined4 local_684;
  char *local_680;
  undefined4 local_67c;
  char *local_678;
  char *local_674;
  char *local_670;
  char *local_66c;
  char *local_668;
  undefined4 local_664;
  char *local_660;
  undefined4 local_65c;
  char *local_658;
  undefined4 local_654;
  char *local_650;
  undefined4 local_64c;
  char *local_648;
  undefined4 local_644;
  char *local_640;
  undefined4 local_63c;
  char *local_638;
  undefined4 local_634;
  char *local_630;
  undefined4 local_62c;
  longlong local_628;
  longlong local_620;
  longlong local_618;
  longlong local_610;
  longlong local_608;
  longlong local_600;
  longlong local_5f8;
  longlong local_5f0;
  longlong local_5e8;
  float local_5e0 [376];
  
  FUN_82efc8d4();
  piVar8 = (int *)FUN_82efd1b4();
  dVar25 = (double)*(float *)((int)param_4 + 0x188);
  piVar8[0x1a0] = param_6;
  iVar12 = (int)param_2;
  if ((int)param_7 == -1) {
    param_7 = (ulonglong)*(uint *)(iVar12 + 0x28);
  }
  func_0x8279d358(param_7);
  if ((param_5 & 0xffffffff) == 0) {
    piVar8[0x1c9f] = 0;
  }
  else {
    piVar8[0x1c9f] = *(int *)param_5;
  }
  iVar9 = func_0x8279c6c8();
  piVar8[0x344] = iVar9;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(0x42,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x41c);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x82c908b8(uVar3,piVar8);
  }
  piVar8[0x109b] = iVar9;
  piVar8[0x1bd1] = *(int *)(DAT_83574a08 + 0x2a0);
  piVar8[0x1ca6] = 0;
  (**(code **)(*piVar8 + 0xb8))(piVar8);
  func_0x82b65288(dVar25,piVar8,param_2,param_3,param_4,param_7);
  if ((piVar8[0x1e3] != 0) &&
     (puVar14 = *(undefined4 **)(piVar8[0x1e3] + 0xf8), puVar14 != (undefined4 *)0x0)) {
    *puVar14 = piVar8;
  }
  piVar15 = piVar8 + 0x1c93;
  piVar13 = piVar8 + 0x36c;
  piVar8[0x1c93] = piVar8[0x36c];
  lVar21 = 5;
  do {
    piVar13 = piVar13 + 1;
    piVar15 = piVar15 + 1;
    *piVar15 = *piVar13;
    lVar21 = lVar21 + -1;
  } while (lVar21 != 0);
  piVar13 = piVar8 + 0x36c;
  piVar15 = piVar8 + 0x1c99;
  piVar8[0x1c99] = piVar8[0x36c];
  lVar21 = 5;
  do {
    piVar13 = piVar13 + 1;
    piVar15 = piVar15 + 1;
    *piVar15 = *piVar13;
    lVar21 = lVar21 + -1;
  } while (lVar21 != 0);
  piVar8[0x1ca0] = 0;
  piVar8[0x1ca1] = 0;
  piVar8[0x1ca2] = 0;
  piVar8[0x1ca3] = 0;
  uVar2 = DAT_835749f0;
  iVar9 = func_0x8224a5b8(DAT_835749f0,0xffffffff82135164);
  if ((iVar9 != 0) && (iVar9 = func_0x8224c598(uVar2,&local_730), iVar9 != 0)) {
    iVar10 = (**(code **)(*piVar8 + 0xb8))(piVar8);
    if (iVar10 == 0) {
      uVar7 = func_0x8279c638();
      uVar4 = func_0x8279c6c8();
      func_0x8279d358(uVar7);
      uVar7 = func_0x82249e18(iVar9);
      uVar5 = func_0x827a9df0(*(undefined4 *)(iVar9 + 0x10));
      piVar8[0x1991] = (int)uVar5;
      FUN_82efcac0(uVar5,uVar7);
      piVar8[0x1992] = 1;
      func_0x8279d358(uVar4);
      (**(code **)(*piVar8 + 0x1ec))(piVar8,param_2);
      if (piVar8[0x1991] != 0) {
        func_0x82efadf8(piVar8[0x1991],piVar8[0x1c92]);
      }
      if (piVar8[0x154b] != 0) {
        func_0x82d88558();
      }
    }
    else {
      iVar10 = func_0x82249e18(iVar9);
      piVar8[0x1991] = iVar10;
    }
    func_0x8224bc88(DAT_835749f0,iVar9);
  }
  dVar24 = (double)func_0x82f9ca20(piVar8,*(undefined1 *)((int)piVar8 + 0x724d));
  piVar8[0x1a36] = (int)(float)dVar24;
  (**(code **)(*piVar8 + 0xd4))(piVar8);
  lVar21 = (**(code **)(*piVar8 + 0xb8))(piVar8);
  (**(code **)(*piVar8 + 0x1dc))(piVar8);
  if ((piVar8[0x1bc6] != 0) && (piVar8[0x1bcb] != 0)) {
    *(int *)(piVar8[0x1bc6] + 0xc28) = piVar8[0x1bcb];
  }
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(0x15,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x150);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x82b55f98(uVar3,piVar8[0x2ec]);
  }
  piVar8[0x1bab] = iVar9;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(0x31,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x310);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x82c0a678(uVar3,piVar8);
  }
  piVar8[0x1bb3] = iVar9;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(1,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x10);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x82c0b8c8(uVar3,piVar8);
  }
  piVar8[0x1bb4] = iVar9;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(2,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x14);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x82c0bad8(uVar3,piVar8);
  }
  piVar8[0x1bb5] = iVar9;
  iVar9 = func_0x8279d3b0();
  if (iVar9 == 0) {
    uVar3 = func_0x8279dd90(0xf,1);
  }
  else {
    uVar3 = func_0x8279cf88(0xf0);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar9 = 0;
  }
  else {
    iVar9 = func_0x82e72158(uVar3,piVar8);
  }
  piVar8[0x1bb8] = iVar9;
  dVar24 = 1.0;
  dVar28 = 0.0;
  if (piVar8[0x1991] != 0) {
    uVar1 = *(uint *)(piVar8[0x1991] + 8);
    uVar3 = (ulonglong)uVar1;
    local_6cc = 0;
    local_6c4 = 0;
    local_6bc = 0;
    local_6d0 = &DAT_82001950;
    local_6c8 = "Bip Pelvis";
    local_6b4 = 0;
    local_6ac = 0;
    local_6a4 = 0;
    local_690 = "Bip R Thigh";
    local_688 = "Bip L Calf";
    local_680 = "Bip R Calf";
    local_69c = 0;
    local_694 = 0;
    local_68c = 0;
    local_684 = 0;
    local_67c = 0;
    local_678 = "Bip L Foot";
    local_674 = "Bip L Toe0";
    local_664 = 0;
    local_65c = 0;
    local_6c0 = "Bip Spine";
    local_670 = "Bip R Foot";
    local_6b8 = "Bip Spine1";
    local_6b0 = "Bip Spine2";
    local_6a8 = "Bip Neck";
    local_6a0 = "Bip Head";
    local_698 = "Bip L Thigh";
    local_66c = "Bip R Toe0";
    local_668 = "Bip L Clavicle";
    local_660 = "Bip R Clavicle";
    local_658 = "Bip L UpperArm";
    local_654 = 0;
    local_650 = "Bip R UpperArm";
    local_64c = 0;
    local_648 = "Bip L Forearm";
    local_644 = 0;
    local_640 = "Bip R Forearm";
    local_63c = 0;
    local_638 = "Bip L Hand";
    local_634 = 0;
    local_630 = "Bip R Hand";
    local_62c = 0;
    if ((0x4924924 < uVar3) || (lVar6 = uVar3 * 0x38 + 4, 0xfffffffb < (uVar3 * 0x38 & 0xffffffff)))
    {
      lVar6 = -1;
    }
    puVar11 = (uint *)func_0x827a9df0(lVar6);
    if (puVar11 == (uint *)0x0) {
      puVar16 = (uint *)0x0;
    }
    else {
      puVar16 = puVar11 + 1;
      *puVar11 = uVar1;
      puVar11 = puVar16;
      while (uVar3 = uVar3 - 1, -1 < (longlong)uVar3) {
        func_0x82c009e8(puVar11);
        puVar11 = puVar11 + 0xe;
      }
    }
    piVar8[0x1bb0] = (int)puVar16;
    iVar9 = 0;
    if (0 < *(int *)(piVar8[0x1991] + 8)) {
      local_740[0] = (float)dVar28;
      lVar6 = 0;
      iVar10 = 0;
      dVar26 = 0.009999999776482582;
      dVar27 = 0.000244140625;
      do {
        func_0x82bff070(lVar6 + (ulonglong)(uint)piVar8[0x1bb0],piVar8[0x2fd],0,0);
        iVar20 = iVar10 + 0x1c;
        iVar17 = *(int *)(piVar8[0x1991] + 0xc) + piVar8[0x1991];
        iVar19 = iVar10 + iVar17;
        local_5f8 = (longlong)(int)(uint)*(ushort *)(iVar20 + iVar17 + -4);
        local_610 = (longlong)*(short *)(iVar19 + 0x16);
        dVar22 = (double)(float)((double)local_610 * dVar27);
        dVar23 = dVar28;
        if ((dVar28 <= dVar22) && (dVar23 = dVar22, dVar24 < dVar22)) {
          dVar23 = dVar24;
        }
        local_72c = (float)dVar23;
        pfVar18 = local_740;
        if (dVar28 <= (double)local_5f8) {
          pfVar18 = &local_728;
        }
        local_728 = *pfVar18;
        local_5f0 = (longlong)(int)(uint)*(ushort *)(iVar20 + iVar17);
        local_730 = (uint)(dVar28 < dVar23);
        local_600 = (longlong)*(short *)(iVar19 + 0x1a);
        dVar22 = (double)(float)((double)local_600 * dVar27);
        dVar23 = dVar28;
        if ((dVar28 <= dVar22) && (dVar23 = dVar22, dVar24 < dVar22)) {
          dVar23 = dVar24;
        }
        local_720 = (float)dVar23;
        pfVar18 = local_740;
        if (dVar28 <= (double)local_5f0) {
          pfVar18 = &local_71c;
        }
        local_71c = *pfVar18;
        local_724 = (uint)(dVar28 < dVar23);
        local_628 = (longlong)*(short *)(iVar19 + 0x1e);
        local_618 = (longlong)(int)(uint)*(ushort *)(iVar20 + iVar17 + 4);
        dVar22 = (double)(float)((double)local_628 * dVar27);
        dVar23 = dVar28;
        if ((dVar28 <= dVar22) && (dVar23 = dVar22, dVar24 < dVar22)) {
          dVar23 = dVar24;
        }
        local_714 = (float)dVar23;
        pfVar18 = local_740;
        if (dVar28 <= (double)local_618) {
          pfVar18 = &local_710;
        }
        local_710 = *pfVar18;
        local_718 = (uint)(dVar28 < dVar23);
        local_5e8 = (longlong)*(short *)(iVar19 + 0x22);
        local_608 = (longlong)(int)(uint)*(ushort *)(iVar20 + iVar17 + 8);
        dVar22 = (double)(float)((double)local_5e8 * dVar27);
        dVar23 = dVar28;
        if ((dVar28 <= dVar22) && (dVar23 = dVar22, dVar24 < dVar22)) {
          dVar23 = dVar24;
        }
        local_708 = (float)dVar23;
        pfVar18 = local_740;
        if (dVar28 <= (double)local_608) {
          pfVar18 = local_704;
        }
        local_704[0] = *pfVar18;
        local_70c = (uint)(dVar28 < dVar23);
        FUN_82efcac0(lVar6 + (ulonglong)(uint)piVar8[0x1bb0] + 8,&local_730,0x30);
        iVar20 = 0;
        piVar13 = &local_6cc;
        do {
          local_620 = (longlong)*(char *)(iVar19 + iVar20);
          func_0x82bff1b0((double)(float)((double)local_620 * dVar26),
                          lVar6 + (ulonglong)(uint)piVar8[0x1bb0],piVar13[-1]);
          if (*piVar13 != 0) {
            local_6e0 = (longlong)*(char *)(iVar19 + iVar20);
            func_0x82bff1b0((double)(float)((double)local_6e0 * dVar26),
                            lVar6 + (ulonglong)(uint)piVar8[0x1bb0]);
          }
          iVar20 = iVar20 + 1;
          piVar13 = piVar13 + 2;
        } while (iVar20 < 0x15);
        iVar9 = iVar9 + 1;
        iVar10 = iVar10 + 0x26;
        lVar6 = lVar6 + 0x38;
      } while (iVar9 < *(int *)(piVar8[0x1991] + 8));
    }
    uVar3 = func_0x82bff220(piVar8[0x1bb0]);
    lVar6 = (uVar3 & 0x3fffffff) << 2;
    if (0x3fffffff < (uVar3 & 0xffffffff)) {
      lVar6 = -1;
    }
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      iVar9 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar9 = func_0x8279cf88(lVar6);
    }
    piVar8[0x1bb1] = iVar9;
    if (iVar9 != 0) {
      uVar3 = func_0x82bff220(piVar8[0x1bb0]);
      piVar8[0x1bb2] = (int)uVar3;
      FUN_82efca20(piVar8[0x1bb1],0,(uVar3 & 0x3fffffff) << 2);
    }
  }
  piVar8[0x40] = 0;
  func_0x82754e60(piVar8,0,piVar8[0x165]);
  func_0x82b98140(piVar8);
  if (param_8 == 0) {
    (**(code **)(*piVar8 + 0xdc))(piVar8);
  }
  puVar14 = *(undefined4 **)(iVar12 + 0x244);
  if (puVar14 != (undefined4 *)0x0) {
    uVar2 = *puVar14;
    func_0x82b60480(piVar8,local_5e0);
    local_5e0[0] = (float)dVar25;
    iVar9 = func_0x8279d3b0();
    if (iVar9 == 0) {
      uVar3 = func_0x8279dd90(1,1);
    }
    else {
      uVar3 = func_0x8279cf88(0xc);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      iVar9 = 0;
    }
    else {
      iVar9 = func_0x82c06978(uVar3,piVar8,puVar14 + 4,uVar2,local_5e0);
    }
    piVar8[0x1c88] = iVar9;
  }
  puVar14 = *(undefined4 **)(iVar12 + 0x250);
  if (puVar14 != (undefined4 *)0x0) {
    uVar2 = *puVar14;
    func_0x82b60480(piVar8,local_5e0);
    local_5e0[0] = (float)dVar25;
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar3 = func_0x8279dd90(1,1);
    }
    else {
      uVar3 = func_0x8279cf88(0xc);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      iVar12 = 0;
    }
    else {
      iVar12 = func_0x82c06978(uVar3,piVar8,puVar14 + 4,uVar2,local_5e0);
    }
    piVar8[0x1c89] = iVar12;
  }
  func_0x82d6b688(piVar8,param_2);
  uVar7 = func_0x82efad00(&local_730,DAT_83577bc0,piVar8,0,1,0);
  piVar13 = piVar8 + 0x184c;
  FUN_82efcac0(piVar13,uVar7,0x50);
  iVar12 = (**(code **)(*piVar8 + 0xb8))(piVar8);
  if (iVar12 != 0) {
    piVar8[0x184d] = 2;
    piVar8[0x1859] = 0;
    piVar8[0x1850] = (int)(float)dVar28;
    piVar8[0x1858] = 0;
    piVar8[0x1853] = (int)(float)dVar28;
    piVar8[0x1856] = 0;
    piVar8[0x1857] = -1;
    piVar8[0x185b] = -1;
    piVar8[0x185a] = 0;
    *piVar13 = 500000;
    piVar8[0x184e] = 0;
    piVar8[0x184f] = -1;
    piVar8[0x185c] = -1;
    piVar8[0x185d] = -1;
    if (piVar8[0x1a0] != 8) {
      iVar12 = func_0x82b96c88(piVar8);
      piVar8[0x1850] = (int)(float)dVar28;
      piVar8[0x1853] = (int)(float)dVar28;
      piVar8[0x184d] = 2;
      piVar8[0x184e] = 0;
      piVar8[0x184f] = -1;
      piVar8[0x1856] = 0;
      piVar8[0x1859] = 0;
      piVar8[0x1857] = -1;
      piVar8[0x1858] = 0;
      piVar8[0x185a] = 0;
      piVar8[0x185b] = -1;
      piVar8[0x185c] = -1;
      piVar8[0x185d] = -1;
      *piVar13 = iVar12;
    }
  }
  piVar8[0x1861] = 0;
  piVar8[0x1863] = -1;
  piVar8[0x1867] = (int)(float)dVar28;
  piVar8[0x186c] = 0;
  piVar8[0x1864] = (int)(float)dVar28;
  piVar8[0x186a] = 0;
  piVar8[0x186b] = -1;
  piVar8[0x1860] = -1;
  piVar8[0x1861] = 2;
  piVar8[0x1862] = 0;
  piVar8[0x1863] = -1;
  piVar8[0x186d] = 0;
  piVar8[0x186e] = 0;
  piVar8[0x186f] = -1;
  piVar8[0x1870] = -1;
  piVar8[0x1871] = -1;
  (**(code **)(*piVar8 + 0x1d8))(piVar8);
  (**(code **)(*piVar8 + 0x1e0))(piVar8);
  iVar12 = piVar8[0x2fd];
  local_728 = *(float *)(iVar12 + 0x180);
  local_72c = *(float *)(iVar12 + 0x178);
  local_730 = *(uint *)(iVar12 + 0x170);
  local_71c = *(float *)(iVar12 + 0x184);
  local_720 = *(float *)(iVar12 + 0x17c);
  local_724 = *(undefined4 *)(iVar12 + 0x174);
  func_0x8223a290(piVar8[0x1bb9],&local_730);
  if (piVar8[0x1bd2] != 0) {
    func_0x8223a290(piVar8[0x1bd2],&local_730);
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90(0x27,1);
  }
  else {
    iVar12 = func_0x8279cf88(0x270);
  }
  if (iVar12 == 0) {
    piVar13 = (int *)0x0;
  }
  else {
    piVar13 = (int *)func_0x8223e6d0();
  }
  piVar13[6] = 0;
  piVar13[5] = -(uint)(lVar21 == 0) & 1;
  (**(code **)(*piVar13 + 0xc))(piVar13,piVar8[0x2fd],0,0);
  (**(code **)(*(int *)piVar8[0x1bb9] + 0x48))((int *)piVar8[0x1bb9],piVar13);
  piVar13 = piVar8 + 0x1888;
  lVar21 = 0x10;
  do {
    func_0x82bff070(piVar13,piVar8[0x2fd],0,0);
    lVar21 = lVar21 + -1;
    piVar13 = piVar13 + 0xe;
  } while (lVar21 != 0);
  piVar8[0x1ba9] = -1;
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    iVar12 = func_0x8279dd90(8,1);
  }
  else {
    iVar12 = func_0x8279cf88(0x80);
  }
  if (iVar12 == 0) {
    puVar14 = (undefined4 *)0x0;
  }
  else {
    puVar14 = (undefined4 *)func_0x82b3c8f8();
  }
  piVar8[0x1baa] = (int)puVar14;
  puVar14[2] = 0;
  puVar14[3] = 0xffffffff;
  puVar14[0x1a] = 0xffffffff;
  puVar14[0x1d] = 0;
  puVar14[5] = 0;
  puVar14[1] = 0xffffffff;
  *(undefined8 *)(puVar14 + 0x1e) = 0;
  *puVar14 = 0xffffffff;
  puVar14[0x1b] = 0xffffffff;
  puVar14[0x1c] = 0xffffffff;
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = 0xffffffff;
  }
  puVar14[4] = DAT_83356458;
  puVar14[7] = 0;
  puVar14[9] = 0xffffffff;
  piVar8[0xb74] = 1;
  piVar8[0xf4c] = 1;
  iVar12 = piVar8[0x1a0];
  if ((iVar12 == 7) || (iVar12 == 8)) {
    piVar8[0xb74] = 0;
  }
  else if ((iVar12 != 10) && (iVar12 != 9)) goto LAB_82ca435c;
  piVar8[0xf4c] = 0;
LAB_82ca435c:
  piVar8[0xf6f] = (int)(float)dVar28;
  piVar8[0xf71] = (int)(float)dVar28;
  piVar8[0xe58] = 3;
  piVar8[0xf70] = (int)(float)dVar28;
  piVar8[0xe57] = 3;
  piVar8[0x1b10] = (int)(float)dVar28;
  piVar8[0xe5a] = 3;
  piVar8[0x1a11] = (int)(float)dVar28;
  piVar8[0xe59] = 3;
  piVar8[0x1a12] = (int)(float)dVar28;
  piVar8[0xe5c] = 3;
  piVar8[0x1a13] = (int)(float)dVar28;
  piVar8[0xe5d] = 3;
  lVar21 = 2;
  piVar8[0xbc0] = 1;
  pfVar18 = (float *)(piVar8 + 0x1a1b);
  piVar8[0xe5b] = 1;
  piVar8[0xe61] = -1;
  piVar8[0xf6e] = 0;
  piVar8[0x1b0f] = -1;
  piVar8[0xf72] = 0;
  piVar8[0x1a0b] = 0;
  piVar8[0x1a0f] = 0;
  piVar8[0x1a10] = 0;
  piVar8[0x1a14] = 0;
  piVar8[0x1a17] = 0;
  piVar8[0x1a18] = 0;
  piVar8[0x1a1b] = 0;
  do {
    pfVar18[-6] = (float)dVar24;
    pfVar18[-2] = (float)dVar28;
    pfVar18 = pfVar18 + 1;
    *pfVar18 = (float)dVar24;
    lVar21 = lVar21 + -1;
  } while (lVar21 != 0);
  piVar8[0x1a1e] = (int)(float)dVar28;
  piVar8[0xfa4] = 0;
  piVar8[0x1a1f] = (int)(float)dVar28;
  piVar8[0x1a21] = 0;
  piVar8[0x1a23] = (int)(float)dVar24;
  piVar13 = piVar8 + 0x1a42;
  piVar8[0x1a36] = (int)(float)dVar24;
  piVar8[0x1a22] = 0;
  lVar21 = 0xb;
  do {
    piVar13[-0xb] = (int)(float)dVar24;
    pfVar18 = (float *)(piVar13 + -0xb);
    lVar6 = 0x10;
    do {
      pfVar18 = pfVar18 + 0xb;
      *pfVar18 = (float)dVar24;
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
    lVar21 = lVar21 + -1;
    piVar13 = piVar13 + 1;
  } while (lVar21 != 0);
  piVar8[0xf74] = (int)(float)dVar28;
  piVar8[0x1b18] = -1;
  piVar8[0xf84] = (int)(float)dVar28;
  piVar8[0x1b0e] = 0;
  piVar8[0xf85] = (int)(float)dVar28;
  piVar8[0x1b19] = 0;
  piVar8[0xf86] = (int)(float)dVar28;
  piVar8[0x1b1f] = 0;
  piVar8[0x1b1b] = piVar8[0x199];
  piVar8[0xf73] = (int)(float)dVar28;
  piVar8[0xf78] = (int)(float)dVar28;
  piVar8[0x1b20] = 0;
  piVar8[0xf79] = (int)(float)dVar24;
  piVar8[0x1b34] = -1;
  piVar8[0xf7a] = (int)(float)dVar28;
  piVar8[0x1085] = 0;
  piVar8[0x1086] = 0;
  dVar25 = -1.0;
  piVar8[0x1af3] = -0x40800000;
  piVar8[0x1087] = 0;
  piVar8[0x1088] = 0;
  piVar8[0x1082] = (int)(float)dVar28;
  piVar8[0x1081] = (int)(float)dVar28;
  piVar8[0x1080] = (int)(float)dVar28;
  piVar8[0x1083] = (int)(float)dVar24;
  piVar8[0x1084] = 1;
  piVar8[0x108e] = (int)(float)dVar28;
  piVar8[0x108d] = (int)(float)dVar28;
  piVar8[0x108c] = (int)(float)dVar28;
  piVar8[0x108f] = (int)(float)dVar24;
  piVar8[0x1090] = 0;
  piVar8[0x1b2c] = (int)(float)dVar28;
  piVar8[0xf9c] = 1;
  piVar8[0x1b2d] = (int)(float)dVar28;
  piVar8[0xf9d] = 0;
  piVar8[0x1b2e] = (int)(float)dVar28;
  piVar8[0xf9e] = (int)(float)dVar28;
  piVar8[0x1838] = 0;
  piVar8[0x183a] = -1;
  piVar8[0x183b] = (int)(float)dVar28;
  piVar8[0x183e] = (int)(float)dVar28;
  piVar8[0x1837] = -1;
  piVar8[0x1838] = 2;
  piVar8[0x1839] = 0;
  piVar8[0x183a] = -1;
  piVar8[0x1841] = 0;
  piVar8[0x1844] = 0;
  piVar8[0x1842] = -1;
  piVar8[0x1843] = 0;
  piVar8[0x1845] = 0;
  piVar8[0x1846] = -1;
  piVar8[0x1847] = -1;
  piVar8[0x1848] = -1;
  piVar8[0x1875] = 0;
  piVar8[0x1877] = -1;
  piVar8[0xf57] = 0;
  piVar8[0xfa2] = 0;
  piVar8[0x19a3] = 0;
  piVar8[0x19a4] = 0;
  piVar8[0x19a5] = piVar8[0x19a5] & 0x1fffffff;
  piVar8[0xe7e] = 0;
  piVar8[0xe80] = 0;
  piVar8[0xe82] = -1;
  piVar8[0xf3e] = 2;
  piVar8[0xf3f] = -1;
  piVar8[0xf40] = 4;
  piVar8[0xf41] = 0;
  piVar8[0xf42] = 0;
  piVar8[0xf46] = 0;
  piVar8[0xf47] = 0;
  piVar8[0xf48] = 0;
  piVar8[0xf49] = 0;
  piVar8[0xf4a] = 0;
  piVar8[0xf4b] = 0;
  piVar8[0xf43] = -1;
  piVar8[0xf44] = -1;
  piVar8[4000] = 0;
  piVar8[0xe72] = 0;
  piVar8[0xe73] = 0;
  piVar8[0xe74] = 0;
  piVar8[0xe78] = 0;
  piVar8[0xe79] = (int)(float)dVar28;
  piVar8[0xe7a] = 0;
  piVar8[0xe7b] = 0;
  piVar8[0xe7c] = (int)(float)dVar28;
  piVar8[0x19d0] = 0;
  piVar8[0x158d] = 0;
  piVar8[0xfa6] = 0;
  piVar8[0xfc1] = 0;
  func_0x82b98e48(piVar8);
  piVar8[0xfd1] = 1;
  piVar8[0xfd2] = 0;
  piVar8[0xfd3] = 0;
  piVar8[0xe75] = 0;
  piVar8[0xe76] = 0;
  piVar8[0xe77] = -1;
  piVar8[0x1070] = (int)(float)dVar28;
  piVar8[0x1072] = (int)(float)dVar28;
  piVar8[0x1074] = 0;
  piVar8[0x1073] = 0;
  piVar8[0x106f] = 0;
  piVar8[0x1071] = 0;
  piVar8[0x1055] = 0;
  piVar8[0x1057] = -1;
  piVar8[0x1056] = -1;
  piVar8[0x1058] = 0x20;
  piVar8[0x105a] = 0;
  piVar8[0x105c] = -1;
  piVar8[0x105d] = (int)(float)dVar28;
  piVar8[0x1060] = (int)(float)dVar28;
  piVar8[0x1059] = -1;
  piVar8[0x105a] = 2;
  piVar8[0x105b] = 0;
  piVar8[0x105c] = -1;
  piVar8[0x1063] = 0;
  piVar8[0x1066] = 0;
  piVar8[0x1064] = -1;
  piVar8[0x1065] = 0;
  piVar8[0x1067] = 0;
  piVar8[0x1068] = -1;
  piVar8[0x1069] = -1;
  piVar8[0x106a] = -1;
  piVar8[0x106d] = 0x10;
  piVar8[0x106e] = 0;
  piVar8[0x1075] = 0;
  piVar8[0xc10] = 0;
  piVar8[0x184b] = 0;
  piVar8[0xc97] = 0;
  piVar8[0xc9f] = 0;
  piVar8[0xbfa] = 0;
  piVar8[0xc11] = -1;
  piVar8[0xc12] = 2;
  piVar8[0x1455] = -1;
  piVar8[0x1456] = -1;
  piVar8[0x1453] = 0x27;
  if (piVar8[0x1454] != 0) {
    func_0x828d5820(piVar8,0x38);
    piVar8[0x1454] = 0;
  }
  func_0x82c1cbc0(piVar8 + 0x1488);
  func_0x82c1cbc0(piVar8 + 0x1493);
  func_0x82c1cbc0(piVar8 + 0x149e);
  piVar8[0x1458] = -2;
  piVar8[0x145a] = 0;
  piVar8[0x145c] = -1;
  piVar8[0x146d] = 0;
  piVar8[0x146e] = 0;
  piVar8[0x146f] = 0;
  piVar8[0x1470] = -2;
  piVar8[0x1472] = 0;
  piVar8[0x1474] = -1;
  piVar8[0x1485] = 0;
  piVar8[0x1486] = -2;
  piVar8[0xe37] = 0;
  piVar8[0xe3c] = 0;
  piVar8[0xe3d] = (int)(float)dVar24;
  piVar8[0xe3e] = (int)(float)dVar24;
  piVar8[0xe3f] = 0;
  piVar8[0xe40] = 0;
  piVar8[0xe42] = 0;
  piVar8[0xe41] = 0;
  piVar8[0xc1c] = 0;
  piVar8[0xc1d] = (int)(float)dVar28;
  piVar8[0xc1e] = 0;
  piVar8[0xc1f] = 0;
  piVar8[0xc20] = 0;
  piVar8[0xc22] = -1;
  piVar8[0xc21] = -1;
  piVar8[0xc23] = (int)(float)dVar28;
  piVar8[0xc24] = 0;
  piVar8[0xc25] = (int)(float)dVar28;
  piVar8[0xc26] = (int)(float)dVar28;
  piVar8[0xc27] = -1;
  piVar8[0xc28] = (int)(float)dVar28;
  piVar8[0xc29] = 0;
  piVar8[0xc2b] = (int)(float)dVar28;
  piVar8[0xc2a] = 0;
  piVar8[0xc2c] = 0;
  piVar8[0xc33] = (int)(float)dVar28;
  piVar8[0xc2d] = -1;
  piVar8[0xc2e] = -1;
  piVar8[0xc2f] = 0;
  piVar8[0xc30] = 0;
  piVar8[0xc31] = 0;
  piVar8[0xc32] = 0;
  piVar8[0xc34] = -1;
  piVar8[0xc3b] = (int)(float)dVar28;
  piVar8[0xc35] = -1;
  piVar8[0xc36] = -1;
  piVar8[0xc37] = 0;
  piVar8[0xc38] = 0;
  piVar8[0xc39] = 0;
  piVar8[0xc3a] = 0;
  piVar8[0xc3c] = -1;
  piVar8[0xc3d] = 0;
  piVar8[0xc3e] = (int)(float)dVar28;
  piVar8[0xc3f] = (int)(float)dVar28;
  piVar8[0xc40] = (int)(float)dVar28;
  piVar8[0xc41] = 0;
  piVar8[0xc42] = 0;
  piVar8[0xc43] = -1;
  piVar8[0xc58] = 0;
  piVar8[0xc59] = -1;
  piVar8[0xc5a] = 0;
  piVar8[0xc5b] = 0;
  piVar8[0xc5e] = (int)(float)dVar28;
  piVar8[0xc5d] = (int)(float)dVar28;
  piVar8[0xc61] = 0;
  piVar8[0xc5c] = (int)(float)dVar28;
  piVar8[0xc62] = 0;
  piVar8[0xc5f] = (int)(float)dVar24;
  piVar8[0xc60] = (int)(float)dVar28;
  piVar8[0xc64] = 0;
  piVar8[0xc65] = 0;
  piVar8[0xc66] = 0;
  piVar8[0xc67] = 0;
  piVar8[0xc68] = 0;
  piVar8[0xc69] = 0;
  piVar8[0xc6a] = 0;
  piVar8[0xc6b] = 0;
  piVar8[0xc6c] = 0;
  piVar8[0xc6d] = 0;
  piVar8[0xc6e] = (int)(float)dVar24;
  piVar8[0xc6f] = (int)(float)dVar25;
  piVar8[0xc71] = -1;
  piVar8[0xc75] = (int)(float)dVar28;
  piVar8[0xc72] = 2;
  piVar8[0xc78] = (int)(float)dVar28;
  piVar8[0xc73] = 0;
  piVar8[0xc74] = -1;
  piVar8[0xc7b] = 0;
  piVar8[0xc7e] = 0;
  piVar8[0xc7c] = -1;
  piVar8[0xc7d] = 0;
  piVar8[0xc7f] = 0;
  piVar8[0xc80] = -1;
  piVar8[0xc81] = -1;
  piVar8[0xc82] = -1;
  piVar8[0xc85] = 0;
  piVar8[0xc86] = 0;
  func_0x82c5ce60(piVar8);
  piVar8[0xe4b] = (int)(float)dVar28;
  piVar8[0x19d7] = (int)(float)dVar28;
  piVar8[0x19d8] = (int)(float)dVar28;
  piVar8[0x19e1] = 0;
  piVar8[0x19d9] = (int)(float)dVar28;
  piVar8[0x19e2] = 0;
  piVar8[0x19e3] = (int)(float)dVar28;
  piVar8[0x19da] = (int)(float)dVar25;
  piVar8[0x19db] = (int)(float)dVar28;
  piVar8[0x19dc] = (int)(float)dVar28;
  piVar8[0x19dd] = (int)(float)dVar28;
  piVar8[0x19de] = (int)(float)dVar25;
  piVar8[0x19df] = (int)(float)dVar28;
  piVar8[0x19e0] = (int)(float)dVar28;
  piVar8[0x19e4] = (int)(float)dVar25;
  piVar8[0x19e5] = (int)(float)dVar28;
  piVar8[0x19e6] = (int)(float)dVar28;
  piVar8[0x19e7] = (int)(float)dVar28;
  piVar8[0x19e8] = (int)(float)dVar25;
  piVar8[0x19e9] = (int)(float)dVar28;
  piVar8[0x19ea] = (int)(float)dVar28;
  piVar8[0x19eb] = 0;
  piVar8[0x19ec] = 0;
  piVar8[0x19ed] = (int)(float)dVar28;
  piVar8[0x19ee] = (int)(float)dVar25;
  piVar8[0x19ef] = (int)(float)dVar28;
  piVar8[0x19f0] = (int)(float)dVar28;
  piVar8[0x19f1] = (int)(float)dVar28;
  piVar8[0x19f2] = (int)(float)dVar25;
  piVar8[0x19f3] = (int)(float)dVar28;
  piVar8[0x19f4] = (int)(float)dVar28;
  piVar8[0x19f5] = 0;
  piVar8[0x19f6] = 0;
  piVar8[0x19f7] = (int)(float)dVar28;
  piVar8[0x19f8] = (int)(float)dVar25;
  piVar8[0x19f9] = (int)(float)dVar28;
  piVar8[0x19fa] = (int)(float)dVar28;
  piVar8[0x19fb] = (int)(float)dVar28;
  piVar8[0x19fc] = (int)(float)dVar25;
  piVar8[0x19fd] = (int)(float)dVar28;
  piVar8[0x19fe] = (int)(float)dVar28;
  piVar8[0x19ff] = 0;
  piVar8[0x1a00] = 0;
  piVar8[0x1a01] = (int)(float)dVar28;
  piVar8[0x1a02] = (int)(float)dVar25;
  piVar8[0x1a03] = (int)(float)dVar28;
  piVar8[0x1a04] = (int)(float)dVar28;
  piVar8[0x1a05] = (int)(float)dVar28;
  piVar8[0x1a06] = (int)(float)dVar25;
  piVar8[0x1a07] = (int)(float)dVar28;
  piVar8[0x1a08] = (int)(float)dVar28;
  piVar8[0x1a09] = 0;
  piVar8[0x1a0a] = 0;
  piVar8[0xc8d] = 0;
  piVar8[0x1b0c] = 0;
  piVar8[0x14b9] = (int)(float)dVar28;
  piVar8[0x14ba] = (int)(float)dVar28;
  piVar8[0xe4c] = (int)(float)dVar28;
  piVar8[0xe4d] = (int)(float)dVar28;
  piVar8[0xe22] = 0;
  piVar8[0xe21] = -1;
  piVar8[0x109c] = (int)(float)dVar28;
  piVar8[0x109e] = 0;
  piVar8[0xbbc] = -1;
  piVar8[0x1b1d] = -1;
  piVar8[0xb76] = 0;
  piVar8[0xb78] = -1;
  piVar8[0xb79] = (int)(float)dVar28;
  piVar8[0xb7c] = (int)(float)dVar28;
  piVar8[0xb75] = -1;
  piVar8[0xb76] = 2;
  piVar8[0xb77] = 0;
  piVar8[0xb78] = -1;
  piVar8[0xb7f] = 0;
  piVar8[0xb82] = 0;
  piVar8[0xb80] = -1;
  piVar8[0xb81] = 0;
  piVar8[0xb83] = 0;
  piVar8[0xb84] = -1;
  piVar8[0xb85] = -1;
  piVar8[0xb86] = -1;
  piVar8[0xb8a] = 0;
  piVar8[0xb8c] = -1;
  piVar8[0xb8d] = (int)(float)dVar28;
  piVar8[0xb90] = (int)(float)dVar28;
  piVar8[0xb89] = -1;
  piVar8[0xb8a] = 2;
  piVar8[0xb8b] = 0;
  piVar8[0xb8c] = -1;
  piVar8[0xb93] = 0;
  piVar8[0xb96] = 0;
  piVar8[0xb94] = -1;
  piVar8[0xb95] = 0;
  piVar8[0xb97] = 0;
  piVar8[0xb98] = -1;
  piVar8[0xb99] = -1;
  piVar8[0xb9a] = -1;
  piVar8[0xb9d] = 0;
  piVar8[0xb9e] = 0;
  piVar8[0xb9f] = 0;
  piVar8[0xba1] = 0;
  piVar8[0xba3] = -1;
  piVar8[0xba4] = (int)(float)dVar28;
  piVar8[0xba7] = (int)(float)dVar28;
  piVar8[0xba0] = -1;
  piVar8[0xba1] = 2;
  piVar8[0xba2] = 0;
  piVar8[0xba3] = -1;
  piVar8[0xbaa] = 0;
  piVar8[0xbad] = 0;
  piVar8[0xbab] = -1;
  piVar8[0xbac] = 0;
  piVar8[0xbae] = 0;
  piVar8[0xbaf] = -1;
  piVar8[0xbb0] = -1;
  piVar8[0xbb1] = -1;
  piVar8[0xbb4] = 1;
  piVar8[0xbb5] = -1;
  piVar8[0x1b6d] = (int)(float)dVar28;
  piVar8[0x1b1e] = 0;
  piVar8[0xbb6] = 0;
  piVar8[0xc14] = 0;
  piVar8[0xfd4] = 0;
  piVar8[0xfd5] = (int)(float)dVar28;
  piVar8[0xfd6] = (int)(float)dVar28;
  piVar8[0xfd8] = (int)(float)dVar28;
  piVar8[0x1b74] = 0;
  piVar8[0x1b7a] = (int)(float)dVar28;
  piVar8[0x1b79] = (int)(float)dVar28;
  piVar8[0x1b78] = (int)(float)dVar28;
  piVar8[0x1b7b] = (int)(float)dVar24;
  piVar8[0x1b7c] = -1;
  piVar8[0x1b80] = 0;
  piVar8[0x1b81] = 0;
  piVar8[0x1b83] = 0;
  piVar8[0x1b85] = -1;
  piVar8[0x1b96] = 0;
  piVar8[0x1b97] = -1;
  piVar8[0x1b98] = -1;
  piVar8[0x1b99] = (int)(float)dVar28;
  piVar8[0x1b9a] = (int)(float)dVar28;
  piVar8[0x1b9c] = 0;
  piVar8[0x1b9b] = (int)(float)dVar28;
  piVar8[0x1b9d] = 0;
  piVar8[0x1b9e] = (int)(float)dVar28;
  piVar8[0x1b9f] = (int)(float)dVar28;
  piVar8[0x1ba0] = 0;
  piVar8[0x1ba1] = 0;
  piVar8[0x1ba2] = 0;
  piVar8[0x1ba3] = 0;
  piVar8[0x1ba4] = 0;
  piVar8[0x1ba5] = 0;
  piVar8[0x1ba6] = 0;
  piVar8[0x1ba7] = 0;
  piVar8[0x1ba8] = 0;
  piVar8[0xf4d] = 0;
  piVar8[0x1af8] = (int)(float)dVar28;
  piVar8[0x1af7] = -1;
  piVar8[0x1af9] = -1;
  piVar8[0x1afa] = 0;
  piVar8[0x1afb] = 0;
  piVar8[0x1afc] = 0x10;
  piVar8[0x1afd] = 0;
  piVar8[0x1b00] = -1;
  piVar8[0x1afe] = -1;
  piVar8[0x1aff] = (int)(float)dVar28;
  piVar8[0x1b01] = 0;
  piVar8[0x1b02] = 0;
  piVar8[0x1b03] = 0x10;
  piVar8[0x1b04] = 0;
  piVar8[0x1b07] = -1;
  piVar8[0x1b05] = -1;
  piVar8[0x1b06] = (int)(float)dVar28;
  piVar8[0x1b08] = 0;
  piVar8[0x1b09] = 0;
  piVar8[0x1b0a] = 0x10;
  piVar8[0x1b0b] = 0;
  piVar8[0xf58] = (int)(float)dVar28;
  piVar8[0xf59] = (int)(float)dVar28;
  piVar8[0xf5a] = (int)(float)dVar28;
  piVar8[0xf5c] = 0;
  func_0x82c75be8(piVar8 + 0x3bc,piVar8,1);
  piVar8[0xe4e] = 0;
  piVar8[6999] = (int)(float)dVar28;
  piVar8[0x1b5a] = (int)(float)dVar28;
  piVar8[0x1b53] = -1;
  piVar8[0x1b54] = 2;
  piVar13 = piVar8 + 0xcb9;
  piVar8[0x1b55] = 0;
  lVar21 = 7;
  piVar8[0x1b56] = -1;
  piVar8[0x1b5d] = 0;
  piVar8[0x1b60] = 0;
  piVar8[0x1b5e] = -1;
  piVar8[0x1b5f] = 0;
  piVar8[0x1b61] = 0;
  piVar8[0x1b62] = -1;
  piVar8[0x1b63] = -1;
  piVar8[0x1b64] = -1;
  do {
    piVar13[-0x14] = 0;
    piVar13[-0xd] = 0x14;
    piVar13[-6] = 0;
    piVar13 = piVar13 + 1;
    *piVar13 = 0x14;
    lVar21 = lVar21 + -1;
  } while (lVar21 != 0);
  piVar8[0xf79] = (int)(float)dVar24;
  piVar8[0xf78] = (int)(float)dVar28;
  piVar8[0xf7a] = (int)(float)dVar28;
  dVar24 = (double)(float)piVar8[0xf73];
  local_6e0 = (longlong)(piVar8[0x199] * 100);
  dVar25 = (double)local_6e0;
  iVar12 = (**(code **)(*piVar8 + 4))(piVar8,0xffffffffffffffff);
  *(float *)(iVar12 + 0x30) = (float)dVar25;
  *(float *)(iVar12 + 0x34) = (float)dVar24;
  *(float *)(iVar12 + 0x38) = (float)dVar28;
  (**(code **)(*piVar8 + 0x18))(piVar8);
  piVar8[0x1098] = 0;
  piVar8[0x1099] = 0;
  FUN_82efca20(piVar8 + 0xbc1,0,0xe4);
  piVar8[0x1d2c] = 0;
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar3 = func_0x8279dd90(0xf3,1);
  }
  else {
    uVar3 = func_0x8279cf88(0xf30);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82e63150(uVar3,piVar8);
  }
  piVar8[0x1d2e] = iVar12;
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar3 = func_0x8279dd90(199,1);
  }
  else {
    uVar3 = func_0x8279cf88(0xc6c);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82e741d0(uVar3,piVar8);
  }
  piVar8[0x1d2f] = iVar12;
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar3 = func_0x8279dd90(5,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x48);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82e73dc8(uVar3,piVar8);
  }
  piVar8[0x1d30] = iVar12;
  iVar12 = (**(code **)(*piVar8 + 0xb8))(piVar8);
  if (iVar12 == 0) {
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar3 = func_0x8279dd90(0x50c,1);
    }
    else {
      uVar3 = func_0x8279cf88(0x50c0);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      iVar12 = 0;
    }
    else {
      iVar12 = func_0x82b69720(uVar3,piVar8,param_2,0);
    }
    piVar8[0x3b8] = iVar12;
  }
  iVar12 = func_0x8279d3b0();
  if (iVar12 == 0) {
    uVar3 = func_0x8279dd90(0x5b,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x5b0);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar12 = 0;
  }
  else {
    iVar12 = func_0x82d91798(uVar3,piVar8);
  }
  piVar8[0x1bb7] = iVar12;
  (**(code **)(*piVar8 + 0xf8))(piVar8,param_2);
  piVar8[0xe7d] = 0;
  if (((DAT_83574928 == 0) || (DAT_83574928 == 4)) &&
     ((DAT_83574900 == 0xe ||
      (((DAT_83574900 == 0xf || (DAT_83574900 == 5)) || (DAT_83574900 == 0x15)))))) {
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar3 = func_0x8279dd90(8,1);
    }
    else {
      uVar3 = func_0x8279cf88(0x7c);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      iVar12 = 0;
    }
    else {
      iVar12 = func_0x82df87a0(uVar3,piVar8);
    }
    piVar8[0xe7d] = iVar12;
  }
  func_0x82c78630(piVar8,0,DAT_83574900 == 0x15);
  if ((piVar8[0x1a0] == 7) || (piVar8[0x1a0] == 8)) {
    piVar8[0x109a] = 0;
  }
  else {
    piVar8[0x109a] = (uint)LZCOUNT(piVar8[0x19c] + 1) >> 5;
  }
  if (piVar8[0x1bce] == 0) {
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      uVar3 = func_0x8279dd90(0xf2,1);
    }
    else {
      uVar3 = func_0x8279cf88(0xf20);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      iVar12 = 0;
    }
    else {
      iVar12 = func_0x82e72db0(uVar3,piVar8);
    }
    piVar8[0x1bce] = iVar12;
  }
  func_0x8279c638();
  func_0x8279d358();
  FUN_82efd200();
  return;
}

