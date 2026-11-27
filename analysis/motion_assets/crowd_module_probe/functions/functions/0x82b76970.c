// rea decompile_all
// name: FUN_82b76970
// address: 0x82b76970
// body: available
// range: 0x82b76970-0x82b77557 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b769c8 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b77554 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b76970(void)

{
  float fVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 *puVar5;
  uint uVar6;
  int iVar7;
  bool bVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined8 uVar13;
  longlong lVar14;
  undefined8 uVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  ulonglong uVar19;
  longlong lVar20;
  int *piVar21;
  int *piVar22;
  int iVar23;
  double extraout_f1;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  uint *local_138;
  float local_134;
  int local_130;
  longlong local_128;
  undefined8 local_120;
  undefined8 local_118;
  longlong local_110;
  undefined8 local_108;
  longlong local_100;
  undefined8 local_f8;
  undefined1 auStack_f0 [16];
  undefined8 local_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  
  FUN_82efc8d0();
  iVar9 = FUN_82efd1b8();
  iVar23 = iVar9 + 0x184;
  dVar27 = extraout_f1;
  local_130 = iVar23;
  func_0x8324bda4(iVar23);
  *(undefined4 *)(iVar9 + 0x1a0) = 1;
  if (*(int *)(iVar9 + 0x17c) == 0) {
    *(undefined4 *)(iVar9 + 0x1a0) = 0;
    func_0x8324bdb4(iVar23);
    FUN_82efd204();
    FUN_82efc920();
    return;
  }
  *(undefined4 *)(iVar9 + 0x180) = 1;
  FUN_82b753f0(iVar9,auStack_f0);
  uVar19 = (ulonglong)*(uint *)(iVar9 + 0x43938);
  uVar6 = *(uint *)(iVar9 + 0x43964);
  iVar23 = *(int *)((int)((uVar19 + 0x6b & 0xffffffff) << 2) + iVar9);
  FUN_82b703d8(iVar9);
  dVar26 = 0.0;
  iVar12 = 0;
  dVar25 = 1500.0;
  dVar28 = 1.0;
  if (0 < *(int *)(iVar9 + 0x1664)) {
    iVar16 = uVar6 * 0x5dc;
    iVar11 = (int)((uVar19 + 0x10e49 & 0xffffffff) << 2);
    piVar22 = (int *)(iVar9 + 0x166c);
    do {
      iVar17 = *piVar22;
      bVar8 = false;
      iVar7 = *(int *)(iVar11 + iVar9);
      sVar2 = *(short *)(iVar17 + 0x94);
      iVar10 = *(int *)(iVar7 + 0x90);
      if ((iVar10 != 0) &&
         ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar10) >> ((int)sVar2 & 0x1fU) & 1) != 0)) {
        bVar8 = true;
      }
      iVar10 = *(int *)(iVar7 + 0x8c);
      if ((((iVar10 != 0) &&
           ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar10) >> ((int)sVar2 & 0x1fU) & 1) != 0)) ||
          (bVar8)) || (iVar23 != 0)) {
        local_d0 = *(undefined8 *)(iVar17 + 0x30);
        local_c8 = *(undefined8 *)(iVar17 + 0x38);
        dVar24 = (double)func_0x8279e118(&local_d0,auStack_f0);
        lVar14 = *(longlong *)(iVar17 + 0x40);
        uVar13 = *(undefined8 *)(iVar17 + 0x48);
        iVar10 = *piVar22;
        local_f8._0_4_ = (undefined4)((ulonglong)uVar13 >> 0x20);
        local_100._0_4_ = (undefined4)((ulonglong)lVar14 >> 0x20);
        *(float *)(iVar10 + 0x4c) = (float)dVar28;
        *(undefined4 *)(iVar10 + 0x40) = local_100._0_4_;
        *(undefined4 *)(iVar10 + 0x48) = local_f8._0_4_;
        *(float *)(iVar10 + 0x44) = (float)-dVar24;
        local_100 = lVar14;
        local_f8 = uVar13;
        func_0x8279ec00(iVar10 + 0x50,iVar10 + 0x40);
      }
      func_0x82c490d0(*(undefined4 *)(iVar11 + iVar9),sVar2,&local_138,&local_134);
      if (((double)(float)local_138 <= dVar25) || (iVar23 != 0)) {
        *(undefined2 *)(*piVar22 + 8) = 0;
        *(undefined2 *)(*piVar22 + 10) = 0;
      }
      else {
        *(undefined2 *)(*piVar22 + 8) = 1;
        *(ushort *)(*piVar22 + 10) = (ushort)iVar12 & 1;
      }
      if (*(int *)(iVar9 + 0x1a8) == 0) {
        uVar13 = 0;
        if ((*(int *)(iVar9 + 0x4393c) != 0) &&
           (iVar10 = func_0x82be03b8(*(int *)(iVar9 + 0x4393c),*(undefined4 *)(iVar17 + 0x10)),
           iVar10 != 0)) {
          iVar10 = func_0x82be03b8(*(undefined4 *)(iVar9 + 0x4393c),*(undefined4 *)(iVar17 + 0x10));
          local_128 = (longlong)*(int *)(iVar10 + 0x2d8);
          iVar10 = (int)((float)local_128 * *(float *)(iVar10 + 0x2e4));
          local_120 = (longlong)iVar10;
          local_118 = (longlong)iVar10;
          if ((float)local_118 <= *(float *)(iVar17 + 0xc)) {
            uVar13 = 1;
          }
        }
        func_0x82d55100(dVar27,piVar22 + -1,dVar27 != dVar26,uVar13);
        *(short *)((iVar16 + iVar12 + 0x10e5a) * 4 + iVar9) = (short)*(undefined4 *)(iVar17 + 0x10);
        fVar1 = *(float *)(iVar17 + 0xc);
        local_120._6_2_ = (undefined2)(int)fVar1;
        *(undefined2 *)((iVar16 + iVar12) * 4 + iVar9 + 0x4396a) = local_120._6_2_;
        local_120 = (longlong)(int)fVar1;
      }
      else {
        iVar17 = (int)*(short *)((iVar16 + iVar12 + 0x10e5a) * 4 + iVar9);
        if (-1 < iVar17) {
          *(undefined4 *)(*piVar22 + 0x18) = *(undefined4 *)(*piVar22 + 0x10);
          *(undefined4 *)(*piVar22 + 0x14) = *(undefined4 *)(*piVar22 + 0xc);
          *(int *)(*piVar22 + 0x10) = iVar17;
        }
        local_110 = (longlong)*(short *)((iVar16 + iVar12) * 4 + iVar9 + 0x4396a);
        *(float *)(*piVar22 + 0xc) = (float)local_110;
      }
      iVar12 = iVar12 + 1;
      piVar22 = piVar22 + 0xc;
    } while (iVar12 < *(int *)(iVar9 + 0x1664));
  }
  lVar14 = 0;
  local_138 = (uint *)(iVar9 + 0x31be8);
  if (0 < (int)*local_138) {
    lVar20 = (ulonglong)uVar6 * 0x78;
    iVar12 = (int)((uVar19 + 0x10e4b & 0xffffffff) << 2);
    piVar22 = (int *)(iVar9 + 0x31bf0);
    do {
      puVar5 = (undefined1 *)*piVar22;
      bVar8 = false;
      iVar16 = *(int *)(iVar12 + iVar9);
      sVar2 = *(short *)(puVar5 + 0x94);
      iVar11 = *(int *)(iVar16 + 0x90);
      if ((iVar11 != 0) &&
         ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar11) >> ((int)sVar2 & 0x1fU) & 1) != 0)) {
        bVar8 = true;
      }
      iVar11 = *(int *)(iVar16 + 0x8c);
      if ((((iVar11 != 0) &&
           ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar11) >> ((int)sVar2 & 0x1fU) & 1) != 0)) ||
          (bVar8)) || (iVar23 != 0)) {
        local_d0 = *(undefined8 *)(puVar5 + 0x30);
        local_c8 = *(undefined8 *)(puVar5 + 0x38);
        piVar21 = piVar22 + -1;
        iVar11 = func_0x82d55be0(piVar21);
        if (iVar11 != 0) {
          dVar24 = (double)func_0x8279e118(&local_d0,auStack_f0);
          uVar15 = *(undefined8 *)(puVar5 + 0x40);
          uVar13 = *(undefined8 *)(puVar5 + 0x48);
          iVar11 = *piVar22;
          local_d8._0_4_ = (undefined4)((ulonglong)uVar13 >> 0x20);
          local_e0._0_4_ = (undefined4)((ulonglong)uVar15 >> 0x20);
          *(float *)(iVar11 + 0x4c) = (float)dVar28;
          *(undefined4 *)(iVar11 + 0x40) = local_e0._0_4_;
          *(undefined4 *)(iVar11 + 0x48) = local_d8._0_4_;
          *(float *)(iVar11 + 0x44) = (float)-dVar24;
          local_e0 = uVar15;
          local_d8 = uVar13;
          func_0x8279ec00(iVar11 + 0x50,iVar11 + 0x40);
        }
        iVar11 = func_0x82d555e8(piVar21);
        if ((((iVar11 == 4) && (*(int *)(iVar9 + 0x120) != 0)) &&
            ((*(int *)(iVar9 + 0x43960) != 0 || (iVar11 = func_0x822ca7e0(), iVar11 == 0)))) &&
           (iVar11 = func_0x82d60360(*(undefined4 *)(iVar9 + 0x120),*puVar5,puVar5[2]), iVar11 != 0)
           ) {
          dVar24 = (double)func_0x8279e0b8(&local_d0,auStack_f0);
          fVar1 = *(float *)(iVar11 + 0xc);
          piVar22[0xe] = piVar22[0xe] + 1;
          if ((double)(fVar1 * fVar1) < dVar24) {
            func_0x82d55ef0(piVar21,0x1f);
            iVar16 = *(int *)(iVar11 + 0x14);
          }
          else {
            func_0x82d55ef0(piVar21,0x1e);
            iVar16 = *(int *)(iVar11 + 0x10);
          }
          if (iVar16 * 0x3c <= piVar22[0xe]) {
            piVar22[0xe] = 0;
            uVar18 = *(int *)(iVar9 + 0x47408) + 1;
            *(uint *)(iVar9 + 0x47408) = uVar18;
            uVar18 = *(int *)(((uVar18 & 0x1f) + 0x11d04) * 4 + iVar9) + uVar18 +
                     *(int *)(iVar9 + 0x4740c) & 0x1f;
            *(uint *)(iVar9 + 0x4740c) = uVar18;
            if ((int)(*(uint *)((uVar18 + 0x11d04) * 4 + iVar9) % 100) < *(int *)(iVar11 + 0x18)) {
              func_0x82d55ef0(piVar21,0x22);
            }
          }
        }
      }
      func_0x82c490d0(*(undefined4 *)(iVar12 + iVar9),sVar2,&local_134,&local_128);
      if (((double)local_134 <= dVar25) || (iVar23 != 0)) {
        *(undefined2 *)(*piVar22 + 8) = 0;
        *(undefined2 *)(*piVar22 + 10) = 0;
      }
      else {
        *(undefined2 *)(*piVar22 + 8) = 1;
        *(ushort *)(*piVar22 + 10) = (ushort)lVar14 & 1;
      }
      if (*(int *)(iVar9 + 0x1a8) == 0) {
        uVar13 = 0;
        iVar11 = *(int *)(iVar9 + 0x4393c);
        if ((iVar11 != 0) &&
           (iVar11 = func_0x82be03b8(iVar11,*(undefined4 *)(puVar5 + 0x10)), iVar11 != 0)) {
          iVar11 = func_0x82be03b8(*(int *)(iVar9 + 0x4393c),*(undefined4 *)(puVar5 + 0x10));
          local_110 = (longlong)*(int *)(iVar11 + 0x2d8);
          iVar11 = (int)((float)local_110 * *(float *)(iVar11 + 0x2e4));
          local_118 = (longlong)iVar11;
          local_120 = (longlong)iVar11;
          if (((float)local_120 <= *(float *)(puVar5 + 0xc)) || (iVar23 != 0)) {
            uVar13 = 1;
          }
        }
        func_0x82d56248(dVar27,piVar22 + -1,dVar27 != dVar26,uVar13);
        uVar19 = lVar20 + lVar14 + 0x5e11;
        iVar11 = ((int)lVar20 + (int)lVar14) * 0xc + iVar9;
        *(short *)(iVar11 + 0x468c8) = (short)*(undefined4 *)(puVar5 + 0x10);
        local_118._6_2_ = (undefined2)(int)*(float *)(puVar5 + 0xc);
        *(undefined2 *)(iVar11 + 0x468ca) = local_118._6_2_;
        *(short *)((int)((uVar19 + (uVar19 & 0x7fffffff) * 2 & 0xffffffff) << 2) + iVar9) =
             (short)*(undefined4 *)(puVar5 + 0x18);
        fVar1 = *(float *)(puVar5 + 0x14);
        local_118._6_2_ = (undefined2)(int)fVar1;
        *(undefined2 *)(iVar11 + 0x468ce) = local_118._6_2_;
        *(short *)(iVar11 + 0x468d0) = (short)(char)puVar5[3];
        *(short *)(iVar11 + 0x468d2) = (short)(char)puVar5[4];
        local_118 = (longlong)(int)fVar1;
      }
      else {
        iVar11 = ((int)lVar20 + (int)lVar14) * 0xc + iVar9;
        sVar2 = *(short *)(iVar11 + 0x468c8);
        if (-1 < sVar2) {
          *(undefined4 *)(*piVar22 + 0x18) = *(undefined4 *)(*piVar22 + 0x10);
          *(undefined4 *)(*piVar22 + 0x14) = *(undefined4 *)(*piVar22 + 0xc);
          *(int *)(*piVar22 + 0x10) = (int)sVar2;
        }
        local_108 = (longlong)*(short *)(iVar11 + 0x468ca);
        uVar19 = lVar20 + lVar14 + 0x5e11;
        *(float *)(*piVar22 + 0xc) = (float)local_108;
        iVar16 = (int)*(short *)((int)((uVar19 + (uVar19 & 0x7fffffff) * 2 & 0xffffffff) << 2) +
                                iVar9);
        if (-1 < iVar16) {
          *(int *)(*piVar22 + 0x18) = iVar16;
        }
        local_100 = (longlong)*(short *)(iVar11 + 0x468ce);
        *(float *)(*piVar22 + 0x14) = (float)local_100;
        *(char *)(*piVar22 + 3) = (char)*(undefined2 *)(iVar11 + 0x468d0);
        *(undefined1 *)(*piVar22 + 4) = 0;
        *(char *)(*piVar22 + 4) = (char)*(undefined2 *)(iVar11 + 0x468d2);
      }
      lVar14 = lVar14 + 1;
      piVar22 = piVar22 + 0x11;
    } while ((int)lVar14 < (int)*local_138);
  }
  dVar25 = (double)(DAT_833c80f0 * DAT_8333a044);
  iVar12 = func_0x82ecfa48();
  if (iVar12 != 0) {
    func_0x82ecfa28();
    dVar25 = (double)func_0x82c53af0();
  }
  lVar14 = 0;
  *(float *)(iVar9 + 0x43944) = (float)dVar25;
  if (0 < *(int *)(iVar9 + 0x36198)) {
    lVar20 = ((ulonglong)uVar6 & 0xfffffff) * 0x10;
    piVar22 = (int *)(iVar9 + 0x361a0);
    do {
      iVar12 = *piVar22;
      uVar6 = *(uint *)(iVar9 + 0x43940);
      uVar3 = *(ushort *)(iVar12 + 8);
      uVar4 = *(ushort *)(iVar12 + 10);
      if (*(int *)(iVar9 + 0x1a8) == 0) {
        uVar13 = 0;
        iVar11 = *(int *)(iVar9 + 0x4393c);
        if ((iVar11 != 0) &&
           (iVar11 = func_0x82be03b8(iVar11,*(undefined4 *)(iVar12 + 0x10)), iVar11 != 0)) {
          iVar11 = func_0x82be03b8(*(int *)(iVar9 + 0x4393c),*(undefined4 *)(iVar12 + 0x10));
          local_100 = (longlong)*(int *)(iVar11 + 0x2d8);
          iVar11 = (int)((float)local_100 * *(float *)(iVar11 + 0x2e4));
          local_108 = (longlong)iVar11;
          local_110 = (longlong)iVar11;
          if ((float)local_110 <= *(float *)(iVar12 + 0xc)) {
            uVar13 = 1;
          }
        }
        func_0x82d55100(dVar27,piVar22 + -1,dVar27 != dVar26 && (uVar3 & uVar6) == (uint)uVar4,
                        uVar13);
        *(short *)((int)((lVar20 + lVar14 + 0x11a12U & 0xffffffff) << 2) + iVar9) =
             (short)*(undefined4 *)(iVar12 + 0x10);
        fVar1 = *(float *)(iVar12 + 0xc);
        local_108._6_2_ = (undefined2)(int)fVar1;
        *(undefined2 *)((int)((lVar20 + lVar14 & 0xffffffffU) << 2) + iVar9 + 0x4684a) =
             local_108._6_2_;
        local_108 = (longlong)(int)fVar1;
      }
      else {
        iVar11 = (int)*(short *)((int)((lVar20 + lVar14 + 0x11a12U & 0xffffffff) << 2) + iVar9);
        if (-1 < iVar11) {
          *(undefined4 *)(iVar12 + 0x18) = *(undefined4 *)(iVar12 + 0x10);
          *(undefined4 *)(*piVar22 + 0x14) = *(undefined4 *)(*piVar22 + 0xc);
          *(int *)(*piVar22 + 0x10) = iVar11;
        }
        local_118 = (longlong)
                    *(short *)((int)((lVar20 + lVar14 & 0xffffffffU) << 2) + iVar9 + 0x4684a);
        *(float *)(*piVar22 + 0xc) = (float)local_118;
      }
      lVar14 = lVar14 + 1;
      piVar22 = piVar22 + 0xc;
    } while ((int)lVar14 < *(int *)(iVar9 + 0x36198));
  }
  FUN_82d61118(iVar9 + 0x5f0);
  func_0x82d56820(iVar9 + 0x36638);
  if (iVar23 != 0) {
    if ((*(int *)(iVar9 + 0x31be0) != 0) && (*(int *)(iVar9 + 0x31be4) != 0)) {
      uVar6 = *(uint *)(iVar9 + 0x1664);
      if (0 < (int)uVar6) {
        func_0x827a4840(*(int *)(iVar9 + 0x31be4),*(int *)(iVar9 + 0x31be0),
                        ((ulonglong)uVar6 + ((ulonglong)uVar6 & 0x3fffffff) * 4 & 0x7ffffff) << 5);
      }
    }
    if ((*(int *)(iVar9 + 0x36190) != 0) && (*(int *)(iVar9 + 0x36194) != 0)) {
      uVar6 = *local_138;
      if (0 < (int)uVar6) {
        func_0x827a4840(*(int *)(iVar9 + 0x36194),*(int *)(iVar9 + 0x36190),
                        ((ulonglong)uVar6 + ((ulonglong)uVar6 & 0x3fffffff) * 4 & 0x7ffffff) << 5);
      }
    }
    if ((*(int *)(iVar9 + 0x3649c) != 0) && (*(int *)(iVar9 + 0x364a0) != 0)) {
      func_0x827a4840(*(int *)(iVar9 + 0x364a0),*(int *)(iVar9 + 0x3649c),0xa00);
    }
    if (*(int *)(iVar9 + 0x17c) != 0) {
      FUN_82b73f18(iVar9);
      FUN_82b700a8(iVar9);
      FUN_82b70318(iVar9);
      func_0x828d5820(iVar9 + 0x36638);
    }
  }
  *(undefined4 *)(local_130 + 0x1c) = 0;
  func_0x8324bdb4();
  FUN_82efd204();
  FUN_82efc920();
  return;
}

