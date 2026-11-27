// rea decompile_all
// name: FUN_82236e80
// address: 0x82236e80
// body: available
// range: 0x82236e80-0x82237547 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7c39c59cc794f8a0d41ad210fe056ea3a064b8cf1cdb375098497684eec376ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82237544 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_bounds_probe/seeds.tsv (sha256 c0c5c5315d6792b136f45e59a901260155861b33287eae03c7f507f747428688: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82236e80(undefined8 param_1,longlong param_2)

{
  uint uVar1;
  char *pcVar4;
  int iVar5;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined4 *puVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  int *piVar13;
  ulonglong uVar14;
  longlong lVar15;
  longlong lVar16;
  longlong lVar17;
  char *pcVar18;
  uint uVar19;
  ulonglong uVar20;
  undefined2 uVar21;
  longlong lVar22;
  longlong lVar23;
  int iVar24;
  char *pcVar25;
  undefined8 local_130;
  undefined8 local_128;
  undefined1 local_110 [8];
  undefined8 local_108;
  undefined1 local_100 [8];
  undefined8 local_f8;
  undefined1 local_f0 [8];
  undefined8 local_e8;
  undefined1 local_e0 [8];
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [16];
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [144];
  
  pcVar4 = (char *)FUN_82efc8e0();
  func_0x82236440();
  lVar22 = param_2 + 0x24;
  iVar5 = func_0x82235bc8(lVar22,1,0);
  if ((((iVar5 == 0) && (iVar5 = func_0x82235bc8(lVar22,2,0), iVar5 == 0)) &&
      (iVar5 = func_0x82235bc8(lVar22,3,0), iVar5 == 0)) &&
     ((iVar5 = func_0x82235bc8(lVar22,4,0), iVar5 == 0 &&
      (iVar5 = func_0x82235bc8(lVar22,5,0), iVar5 == 0)))) goto LAB_82237540;
  piVar13 = (int *)param_2;
  iVar7 = piVar13[8];
  uVar1 = (uint)((float)*(ushort *)(iVar5 + 2) * *(float *)(pcVar4 + 0x2e8));
  if (iVar7 == 0) {
    pcVar4[0x2e0] = '\0';
    pcVar4[0x2e1] = '\0';
    pcVar4[0x2e2] = '\0';
    pcVar4[0x2e3] = '\x01';
  }
  else {
    *(undefined4 *)(pcVar4 + 0x2e0) = *(undefined4 *)(iVar7 + 0xbc);
  }
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  uVar3 = func_0x82220188(0x13a0);
  if ((uVar3 & 0xffffffff) == 0) {
    puVar6 = (undefined4 *)0x0;
  }
  else {
    puVar6 = (undefined4 *)func_0x82235260(uVar3,*(undefined4 *)(pcVar4 + 0x2e0),uVar1);
  }
  func_0x8279d358(uVar2);
  func_0x82235188(puVar6);
  uVar9 = *(undefined4 *)(pcVar4 + 0x2e0);
  lVar22 = 0;
  puVar6[1] = uVar1;
  *puVar6 = uVar9;
  if (0 < (int)uVar1) {
    do {
      lVar23 = 0;
      if (0 < *(int *)(pcVar4 + 0x2e0)) {
        iVar5 = 0;
        do {
          iVar24 = (int)lVar23;
          if (((piVar13[0x14] == 0) || (iVar24 < 0)) ||
             (puVar12 = (undefined8 *)(iVar5 + piVar13[0x14]), piVar13[0x1e] <= iVar24)) {
            puVar12 = (undefined8 *)0x0;
          }
          uVar11 = puVar12[2];
          uVar2 = puVar12[3];
          local_d0 = *puVar12;
          local_c8 = puVar12[1];
          local_130 = uVar11;
          local_128 = uVar2;
          if (iVar7 != 0) {
            if ((iVar24 < 0) || (*(int *)(iVar7 + 0xbc) <= iVar24)) {
              iVar24 = 0;
            }
            else {
              iVar24 = *(int *)(iVar7 + 0xb8) + iVar5;
            }
            local_130._0_4_ = (float)((ulonglong)uVar11 >> 0x20);
            local_130._4_4_ = (float)uVar11;
            local_128._0_4_ = (float)((ulonglong)uVar2 >> 0x20);
            local_130 = CONCAT44(local_130._0_4_ - *(float *)(iVar24 + 0x10),
                                 local_130._4_4_ - *(float *)(iVar24 + 0x14));
            local_128 = CONCAT44(local_128._0_4_ - *(float *)(iVar24 + 0x18),(int)uVar2);
          }
          func_0x82234f68(puVar6,lVar23,lVar22,&local_d0,local_130,local_128);
          lVar23 = lVar23 + 1;
          iVar5 = iVar5 + 0x50;
        } while ((int)lVar23 < *(int *)(pcVar4 + 0x2e0));
      }
      (**(code **)(*piVar13 + 0x28))((double)*(float *)(pcVar4 + 0x2e4),param_2);
      lVar22 = lVar22 + 1;
    } while ((int)lVar22 < (int)uVar1);
  }
  func_0x822358a0(puVar6);
  lVar22 = (longlong)((int)uVar1 >> 2) + (ulonglong)((int)uVar1 < 0 && (uVar1 & 3) != 0);
  if (uVar1 != (((int)uVar1 >> 2) + (uint)((int)uVar1 < 0 && (uVar1 & 3) != 0)) * 4) {
    lVar22 = lVar22 + 1;
  }
  uVar20 = 0;
  iVar5 = (int)lVar22;
  *(int *)(pcVar4 + 0x2dc) = iVar5;
  uVar3 = 0;
  lVar23 = 0;
  lVar16 = 0;
  if (*(int *)(pcVar4 + 0x2e0) < 1) {
LAB_822371e0:
    uVar9 = (undefined4)uVar20;
    lVar16 = (uVar20 & 0xfffffff) << 4;
  }
  else {
    pcVar25 = pcVar4 + 0x1f6;
    piVar13 = puVar6 + 5;
    uVar14 = uVar3;
    pcVar18 = pcVar4;
    do {
      uVar21 = (undefined2)uVar20;
      if (piVar13[-1] == 0) {
        lVar15 = func_0x82235128(puVar6,lVar16);
        *(undefined2 *)(pcVar25 + -2) = uVar21;
        uVar20 = lVar15 + 1 + uVar20;
      }
      else {
        *pcVar18 = '\x01';
        uVar20 = uVar20 + 1;
        *(undefined2 *)(pcVar25 + -2) = uVar21;
      }
      uVar9 = (undefined4)uVar20;
      lVar23 = lVar23 + lVar22;
      if (*piVar13 == 0) {
        uVar3 = uVar14 + lVar22;
      }
      else {
        pcVar18[1] = '\x01';
        uVar3 = uVar14 + 1;
      }
      lVar16 = lVar16 + 1;
      *(short *)pcVar25 = (short)uVar14;
      piVar13 = piVar13 + 0x18;
      pcVar18 = pcVar18 + 2;
      pcVar25 = pcVar25 + 4;
      uVar14 = uVar3;
    } while ((int)lVar16 < *(int *)(pcVar4 + 0x2e0));
    if ((uVar20 & 0xffffffff) < 0x10000000) goto LAB_822371e0;
    lVar16 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar8 = func_0x8279dd90((lVar16 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar8 = func_0x8279cf88(lVar16);
  }
  *(undefined4 *)(pcVar4 + 0x2c4) = uVar9;
  *(undefined4 *)(pcVar4 + 700) = uVar8;
  lVar16 = (uVar3 & 0xfffffff) << 4;
  if (0xfffffff < (uVar3 & 0xffffffff)) {
    lVar16 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar9 = func_0x8279dd90((lVar16 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar16);
  }
  *(int *)(pcVar4 + 0x2c8) = (int)uVar3;
  *(undefined4 *)(pcVar4 + 0x2c0) = uVar9;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar9 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar9 = func_0x8279cf88(lVar23);
  }
  uVar20 = 0;
  *(int *)(pcVar4 + 0x2d0) = (int)lVar23;
  uVar3 = 0;
  lVar23 = 0;
  *(undefined4 *)(pcVar4 + 0x2cc) = uVar9;
  if (0 < *(int *)(pcVar4 + 0x2e0)) {
    lVar16 = 0;
    pcVar18 = pcVar4;
    do {
      uVar19 = 0;
      if (0 < iVar5) {
        lVar17 = (uVar20 & 0xfffffff) << 4;
        lVar15 = (uVar3 & 0xfffffff) << 4;
        do {
          if (*pcVar18 == '\x01') {
            if (uVar19 == 0) {
              func_0x82234fe8(puVar6,lVar23,0,local_110);
              func_0x82234fe8(puVar6,lVar23,0,local_100);
              func_0x82234fe8(puVar6,lVar23,0,local_f0);
              func_0x82234fe8(puVar6,lVar23,0,local_e0);
LAB_82237404:
              func_0x8224e270((ulonglong)*(uint *)(pcVar4 + 700) + lVar15,local_110,0);
              lVar15 = lVar15 + 0x10;
              uVar3 = uVar3 + 1;
            }
          }
          else {
            uVar10 = func_0x822350e8(puVar6,lVar23,uVar19 & 0x3fffffff);
            *(undefined1 *)(*(int *)(pcVar4 + 0x2cc) + uVar19 + (int)lVar16) = uVar10;
            iVar7 = func_0x82235128(puVar6,lVar23);
            if ((int)uVar19 <= iVar7) {
              func_0x82235030(puVar6,lVar23,uVar19,0,local_110);
              local_f8 = local_108;
              func_0x82235030(puVar6,lVar23,uVar19,1,local_100);
              local_e8 = local_f8;
              func_0x82235030(puVar6,lVar23,uVar19,2,local_f0);
              local_d8 = local_e8;
              func_0x82235030(puVar6,lVar23,uVar19,3,local_e0);
              goto LAB_82237404;
            }
          }
          if (pcVar18[1] == '\x01') {
            if (uVar19 == 0) {
              func_0x822350a0(puVar6,lVar23,0,auStack_c0);
              func_0x822350a0(puVar6,lVar23,0,auStack_b0);
              func_0x822350a0(puVar6,lVar23,0,auStack_a0);
              func_0x822350a0(puVar6,lVar23,0,auStack_90);
              iVar7 = 0;
              goto LAB_822374e4;
            }
          }
          else {
            iVar7 = uVar19 * 4;
            func_0x822350a0(puVar6,lVar23,iVar7,auStack_c0);
            func_0x822350a0(puVar6,lVar23,iVar7 + 1,auStack_b0);
            func_0x822350a0(puVar6,lVar23,iVar7 + 2,auStack_a0);
            func_0x822350a0(puVar6,lVar23,iVar7 + 3,auStack_90);
LAB_822374e4:
            func_0x8224e280(lVar17 + (ulonglong)*(uint *)(pcVar4 + 0x2c0),auStack_c0,iVar7);
            lVar17 = lVar17 + 0x10;
            uVar20 = uVar20 + 1;
          }
          uVar19 = uVar19 + 1;
        } while ((int)uVar19 < iVar5);
      }
      lVar23 = lVar23 + 1;
      pcVar18 = pcVar18 + 2;
      lVar16 = lVar16 + lVar22;
    } while ((int)lVar23 < *(int *)(pcVar4 + 0x2e0));
  }
  *(uint *)(pcVar4 + 0x2d8) = uVar1;
  pcVar4[0x2d4] = '\0';
  pcVar4[0x2d5] = '\0';
  pcVar4[0x2d6] = '\0';
  pcVar4[0x2d7] = '\x01';
  func_0x82235348(puVar6);
  func_0x8279dfd0(puVar6,1);
  pcVar4[0x2f8] = '\0';
  pcVar4[0x2f9] = '\0';
  pcVar4[0x2fa] = '\0';
  pcVar4[0x2fb] = '\x01';
LAB_82237540:
  FUN_82efc930();
  return;
}

