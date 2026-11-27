// rea decompile_all
// name: FUN_82d7ab48
// address: 0x82d7ab48
// body: available
// range: 0x82d7ab48-0x82d7b467 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7ab48(void)

{
  int iVar1;
  float fVar2;
  bool bVar3;
  bool bVar4;
  int in_r0;
  int iVar6;
  undefined8 uVar5;
  int iVar7;
  char cVar10;
  int *piVar8;
  int *piVar9;
  int *piVar11;
  undefined8 uVar12;
  uint uVar13;
  int *piVar14;
  float *pfVar15;
  char *pcVar16;
  longlong lVar17;
  longlong lVar18;
  code *pcVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar25 [16];
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  undefined1 auVar26 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  ulonglong local_120 [2];
  float local_110;
  float local_10c;
  float local_108 [2];
  undefined1 local_100 [48];
  int local_d0;
  int local_cc;
  
  FUN_82efc8ec();
  iVar6 = FUN_82efd1b8();
  FUN_82efcac0(&local_d0,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330,0x50);
  if (local_cc == 3) {
    uVar5 = func_0x82b9c7e8(iVar6,&local_d0);
    iVar7 = func_0x82b97330(iVar6,uVar5);
  }
  else {
    uVar5 = func_0x82b994e8();
    iVar7 = func_0x82b99578(iVar6,uVar5);
  }
  dVar21 = 0.0;
  if (ABS(*(float *)(iVar6 + 0x3060)) < 0.0001) {
    *(float *)(iVar6 + 0x3060) = 0.0;
  }
  if (ABS(*(float *)(iVar6 + 0x3064)) < 0.0001) {
    *(undefined4 *)(iVar6 + 0x3064) = 0;
  }
  piVar8 = (int *)(iVar6 + 0x56b4);
  cVar10 = func_0x82904660(piVar8);
  if (cVar10 == '\0') {
LAB_82d7ac24:
    bVar3 = false;
  }
  else {
    cVar10 = func_0x82904660(iVar6 + 0x5704);
    bVar3 = true;
    if (cVar10 == '\0') goto LAB_82d7ac24;
  }
  cVar10 = func_0x82904660(iVar6 + 0x5754);
  if (cVar10 == '\0') {
LAB_82d7ac54:
    bVar4 = false;
  }
  else {
    cVar10 = func_0x82904660(iVar6 + 0x57a4);
    bVar4 = true;
    if (cVar10 == '\0') goto LAB_82d7ac54;
  }
  dVar24 = 1.0;
  dVar23 = dVar24;
  if (local_d0 == 0x17) {
    altv207_13(in_vs32,in_vs60);
    auVar26 = vectorSplatImmediateSignedWord128(1);
    fVar2 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    vectorSplatImmediateSignedWord128(0);
    auVar25 = vectorConvertFromSignedFixedPoint128(auVar26,1);
    auVar26 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    auVar26 = vectorMultiplyAddFloatingPoint(in_vs32,auVar26,in_vs32);
    vectorConditionalSelect(auVar26,in_vs43,in_vs41);
    pfVar15 = (float *)((int)local_120 + in_r0 & 0xfffffff0);
    *pfVar15 = fVar2 * auVar25._0_4_;
    pfVar15[1] = fVar2 * auVar25._4_4_;
    pfVar15[2] = fVar2 * auVar25._8_4_;
    pfVar15[3] = fVar2 * auVar25._12_4_;
    dVar22 = (double)local_120[0]._0_4_;
    local_110 = local_120[0]._0_4_;
    dVar20 = dVar21;
    if ((dVar22 <= dVar21) || (!bVar3)) {
      *(undefined1 *)(iVar6 + 0x5f70) = 0;
    }
    else {
      dVar21 = (double)FUN_82efda48((double)*(float *)(iVar6 + 0x3060),
                                    (double)*(float *)(iVar6 + 0x3064));
      dVar21 = (double)(float)dVar21;
      if (dVar21 < dVar20) {
        dVar21 = (double)(float)(dVar21 + 6.2831854820251465);
      }
      *(undefined1 *)(iVar6 + 0x5f71) = 0;
      *(undefined1 *)(iVar6 + 0x5f72) = 1;
      local_108[0] = (float)dVar24;
      pfVar15 = local_108;
      local_120[0] = (ulonglong)(uint)(int)((float)(dVar21 * 4.0) * 0.31830987) & 7;
      *(float *)(iVar6 + 0x5f74) =
           -(float)((double)local_120[0] * 0.7853981852531433 - dVar21) * 1.2732395;
      *(undefined1 *)(iVar6 + 0x5f70) = 1;
      *(undefined4 *)(iVar6 + 0x5f78) = 0xffffffff;
      if (dVar22 <= dVar24) {
        pfVar15 = &local_110;
      }
      dVar22 = (double)*pfVar15;
      dVar21 = dVar20;
      dVar23 = dVar24;
      if ((((dVar20 <= dVar22) && (dVar21 = dVar22, dVar24 < dVar22)) &&
          (dVar21 = dVar20, dVar20 <= dVar22)) && (dVar21 = dVar22, dVar24 < dVar22)) {
        func_0x82b9d1e0(dVar24,iVar6,5);
        uVar5 = 5;
        dVar23 = dVar24;
        goto LAB_82d7af3c;
      }
    }
    func_0x82b9d1e0(dVar21,iVar6,5);
    uVar5 = 5;
LAB_82d7af3c:
    uVar12 = 0;
  }
  else {
    if ((iVar7 == 0) || ((*(short *)(iVar7 + 2) != 2 && (*(short *)(iVar7 + 2) != 3))))
    goto LAB_82d7af48;
    auVar26 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    auVar25 = vectorConvertFromSignedFixedPoint128(auVar26,1);
    altv207_13(in_vs32,in_vs43);
    fVar2 = in_register_00010390 * in_register_00010390 +
            in_register_00010394 * in_register_00010394 +
            in_register_00010398 * in_register_00010398;
    auVar26 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    auVar26 = vectorMultiplyAddFloatingPoint(in_vs32,auVar26,in_vs32);
    vectorConditionalSelect(auVar26,in_vs43,in_vs41);
    pfVar15 = (float *)((int)local_120 + in_r0 & 0xfffffff0);
    *pfVar15 = fVar2 * auVar25._0_4_;
    pfVar15[1] = fVar2 * auVar25._4_4_;
    pfVar15[2] = fVar2 * auVar25._8_4_;
    pfVar15[3] = fVar2 * auVar25._12_4_;
    dVar22 = (double)local_120[0]._0_4_;
    if (dVar22 <= dVar21) {
LAB_82d7aecc:
      *(undefined1 *)(iVar6 + 0x5f70) = 0;
      dVar20 = dVar21;
    }
    else {
      dVar24 = (double)FUN_82efda48((double)*(float *)(iVar6 + 0x2c60),
                                    (double)*(float *)(iVar6 + 0x2c64));
      fVar2 = (float)dVar24;
      if (fVar2 < -0.0001) {
        fVar2 = fVar2 + 6.2831855;
      }
      local_120[0] = (ulonglong)(uint)(int)(fVar2 * 1.2732395) & 7;
      fVar2 = fVar2 * 1.2732395 - (float)local_120[0];
      dVar24 = (double)fVar2;
      if (!bVar3) goto LAB_82d7aecc;
      *(undefined1 *)(iVar6 + 0x5f71) = 0;
      *(undefined1 *)(iVar6 + 0x5f72) = 1;
      *(float *)(iVar6 + 0x5f74) = fVar2;
      *(undefined1 *)(iVar6 + 0x5f70) = 1;
      *(undefined4 *)(iVar6 + 0x5f78) = 0x10;
      dVar20 = dVar21;
      if ((dVar23 < dVar22) || (dVar21 = dVar22, dVar23 < dVar22)) {
        dVar21 = dVar23;
      }
    }
    func_0x82b9d1e0(dVar21,iVar6,5);
    if ((dVar22 <= dVar20) || (!bVar4)) {
      *(undefined1 *)(iVar6 + 0x5f7c) = 0;
      func_0x82b9d1e0(dVar20,iVar6,6);
      uVar5 = 6;
      goto LAB_82d7af3c;
    }
    *(undefined1 *)(iVar6 + 0x5f7d) = 2;
    *(undefined1 *)(iVar6 + 0x5f7e) = 3;
    *(float *)(iVar6 + 0x5f80) = (float)dVar24;
    *(undefined1 *)(iVar6 + 0x5f7c) = 1;
    *(undefined4 *)(iVar6 + 0x5f84) = 0x10;
    func_0x82b9d1e0(dVar23,iVar6,6);
    uVar12 = 0x18;
    uVar5 = 6;
  }
  func_0x82b98c68(iVar6,uVar5,uVar12);
  dVar21 = dVar20;
  dVar24 = dVar23;
LAB_82d7af48:
  iVar7 = func_0x82e31530(iVar6);
  if (iVar7 == 0) {
    *(undefined1 *)(iVar6 + 0x5fdc) = 0;
  }
  else {
    *(undefined1 *)(iVar6 + 0x5fdd) = 10;
    *(undefined1 *)(iVar6 + 0x5fde) = 0xc;
    *(undefined4 *)(iVar6 + 0x5fe0) = *(undefined4 *)(iVar6 + 0x3cb8);
    *(undefined1 *)(iVar6 + 0x5fdc) = 1;
    *(undefined4 *)(iVar6 + 0x5fe4) = 0xffffffff;
    *(undefined4 *)(iVar6 + 0x5d6c) = *(undefined4 *)(iVar6 + 0x5d5c);
    *(undefined4 *)(iVar6 + 0x5d2c) = *(undefined4 *)(iVar6 + 0x5d1c);
    func_0x82b98da0(iVar6,10);
    func_0x82b98d68(iVar6,0xe);
    *(undefined4 *)(iVar6 + 0x5cac) = *(undefined4 *)(iVar6 + 0x5c9c);
    func_0x82b98c68(iVar6,0xe,*(undefined4 *)(iVar6 + 0x5e1c));
    iVar7 = *(int *)(iVar6 + 0x6f24);
    *(float *)(iVar7 + 0x1c8) = (float)dVar21;
    *(uint *)(iVar7 + 0x1e0) = *(uint *)(iVar7 + 0x1e0) | 2;
    iVar7 = *(int *)(iVar6 + 0x6f24);
    *(undefined4 *)(iVar7 + 0x16e0) = 0;
    *(undefined4 *)(iVar7 + 0x16e4) = 0;
  }
  dVar23 = 0.5;
  if ((double)*(float *)(iVar6 + 0x4250) <= dVar21) {
    func_0x82b9d1e0(dVar21,iVar6,4);
  }
  else {
    cVar10 = func_0x82904660(iVar6 + 0x57f4);
    dVar22 = dVar21;
    if (cVar10 != '\0') {
      local_120[0] = (ulonglong)*(int *)(iVar6 + 0x4258);
      dVar22 = (double)(*(float *)(iVar6 + 0x4250) / (float)(longlong)local_120[0]);
      if (dVar24 < dVar22) {
        dVar22 = dVar24;
      }
      dVar22 = (double)FUN_82efdc58((double)(float)(dVar22 * 3.1415927410125732));
      dVar22 = -(double)(float)((double)(float)dVar22 * dVar23 - dVar23);
      dVar20 = dVar21;
      if ((dVar21 <= dVar22) && (dVar20 = dVar22, dVar24 < dVar22)) {
        dVar20 = dVar24;
      }
      dVar22 = dVar21;
      if (((dVar21 <= dVar20) && (dVar22 = dVar20, dVar24 < dVar20)) &&
         ((dVar22 = dVar21, dVar21 <= dVar20 && (dVar22 = dVar20, dVar24 < dVar20)))) {
        dVar22 = dVar24;
      }
    }
    func_0x82b9d1e0(dVar22,iVar6,4);
    *(float *)(iVar6 + 0x4250) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar6 + 0x4250);
  }
  *(undefined4 *)(iVar6 + 0x5ea0) = 2;
  lVar17 = 0x10;
  piVar14 = (int *)(iVar6 + 0x5cf4);
  uVar13 = DAT_8335645c;
  piVar11 = piVar8;
  do {
    if (piVar11[1] == 1) {
      if ((uVar13 & 1) == 0) {
        DAT_8335645c = uVar13 | 1;
        DAT_83356458 = -1;
        uVar13 = DAT_8335645c;
      }
      if (*piVar11 == DAT_83356458) goto LAB_82d7b12c;
LAB_82d7b158:
      bVar3 = true;
    }
    else {
LAB_82d7b12c:
      if (((piVar11[1] == 2) && (*piVar11 != -1)) || ((piVar11[1] == 3 && (*piVar11 != 0))))
      goto LAB_82d7b158;
      bVar3 = false;
    }
    if ((((bVar3) && (iVar7 = *piVar14, iVar7 != 1)) && (iVar7 != 2)) &&
       ((iVar7 != 4 && ((double)(float)piVar14[-0x30] == dVar21)))) {
      iVar7 = piVar14[0x47e];
      *(float *)(iVar7 + 0x1cc) = (float)dVar21;
      *(uint *)(iVar7 + 0x1e0) = *(uint *)(iVar7 + 0x1e0) | 1;
      iVar7 = piVar14[0x47e];
      *(float *)(iVar7 + 0x1c8) = (float)dVar21;
      *(uint *)(iVar7 + 0x1e0) = *(uint *)(iVar7 + 0x1e0) | 2;
      uVar13 = DAT_8335645c;
    }
    piVar14 = piVar14 + 1;
    piVar11 = piVar11 + 0x14;
    lVar17 = lVar17 + -1;
  } while (lVar17 != 0);
  piVar14 = (int *)(iVar6 + 0x6eec);
  lVar17 = 0x10;
  piVar11 = piVar14;
  do {
    if (piVar8[1] == 1) {
      if ((uVar13 & 1) == 0) {
        DAT_8335645c = uVar13 | 1;
        DAT_83356458 = -1;
        uVar13 = DAT_8335645c;
      }
      if (*piVar8 == DAT_83356458) goto LAB_82d7b210;
LAB_82d7b23c:
      bVar3 = true;
    }
    else {
LAB_82d7b210:
      if (((piVar8[1] == 2) && (*piVar8 != -1)) || ((piVar8[1] == 3 && (*piVar8 != 0))))
      goto LAB_82d7b23c;
      bVar3 = false;
    }
    if ((bVar3) && ((int *)*piVar11 != (int *)0x0)) {
      (**(code **)(*(int *)*piVar11 + 0x20))();
      uVar13 = DAT_8335645c;
    }
    lVar17 = lVar17 + -1;
    piVar11 = piVar11 + 1;
    piVar8 = piVar8 + 0x14;
  } while (lVar17 != 0);
  if (dVar21 < (double)DAT_8333a144) {
    local_110 = (float)dVar23;
    local_10c = (float)dVar23;
    func_0x8223ae58(local_100,4,&local_110);
    pcVar16 = (char *)(iVar6 + 0x5f34);
    lVar17 = 0x10;
    do {
      iVar7 = *(int *)(pcVar16 + 8);
      if (iVar7 != -1) {
        if (iVar7 == 0x10) {
          piVar8 = *(int **)(iVar6 + 0x6ee4);
        }
        else {
          if ((iVar7 < 0) || (0xf < iVar7)) goto LAB_82d7b448;
          piVar8 = *(int **)((iVar7 + 0x1bbb) * 4 + iVar6);
        }
        if (piVar8 != (int *)0x0) {
          if (*pcVar16 == '\0') {
            if (pcVar16[3] == '\0') goto LAB_82d7b448;
            dVar23 = (double)(float)piVar8[0x73];
            if ((double)(float)piVar8[0x73] < (double)DAT_8333a144) {
              dVar23 = (double)DAT_8333a144;
            }
            pfVar15 = local_108;
            piVar11 = piVar8 + 0x4a;
            lVar18 = 6;
            do {
              piVar11 = piVar11 + 2;
              pfVar15 = pfVar15 + 2;
              *(undefined8 *)pfVar15 = *(undefined8 *)piVar11;
              lVar18 = lVar18 + -1;
            } while (lVar18 != 0);
            piVar11 = (int *)*piVar14;
LAB_82d7b42c:
            pcVar19 = *(code **)(*piVar8 + 0x50);
            piVar9 = piVar8;
          }
          else {
            if (pcVar16[3] != '\0') {
              if (pcVar16[1] == 0x10) {
                if ((*(int *)(*(int *)(iVar6 + 0x6ee4) + 0x280) != -1) &&
                   (*(int *)(*(int *)(iVar6 + 0x6ee4) + 0x2b4) == 0)) {
                  piVar8 = (int *)*piVar14;
                  dVar23 = (double)DAT_8333a144;
                  piVar11 = piVar8;
                  goto LAB_82d7b42c;
                }
LAB_82d7b378:
                if (pcVar16[2] == 0x10) {
                  iVar7 = *(int *)(iVar6 + 0x6ee4);
                  iVar1 = *(int *)(iVar7 + 0x280);
                }
                else {
                  iVar7 = *(int *)(((byte)pcVar16[2] + 0x1bbb) * 4 + iVar6);
                  iVar1 = *(int *)(iVar7 + 0x280);
                }
                if ((iVar1 == -1) || (*(int *)(iVar7 + 0x2b4) != 0)) goto LAB_82d7b448;
              }
              else {
                iVar7 = *(int *)(((byte)pcVar16[1] + 0x1bbb) * 4 + iVar6);
                if ((*(int *)(iVar7 + 0x280) == -1) || (*(int *)(iVar7 + 0x2b4) != 0))
                goto LAB_82d7b378;
              }
              piVar8 = (int *)*piVar14;
              dVar23 = (double)DAT_8333a144;
              piVar11 = piVar8;
              goto LAB_82d7b42c;
            }
            piVar9 = (int *)*piVar14;
            pcVar19 = *(code **)(*piVar9 + 0x50);
            dVar23 = dVar21;
            piVar11 = piVar8;
          }
          (*pcVar19)(dVar21,dVar23,piVar9,piVar11);
        }
      }
LAB_82d7b448:
      lVar17 = lVar17 + -1;
      piVar14 = piVar14 + 1;
      pcVar16 = pcVar16 + 0xc;
    } while (lVar17 != 0);
  }
  FUN_82efd204();
  return;
}

