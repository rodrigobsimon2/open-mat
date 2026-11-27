// rea decompile_all
// name: FUN_82e94ba0
// address: 0x82e94ba0
// body: available
// range: 0x82e94ba0-0x82e951f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e94ba0(void)

{
  short sVar1;
  int iVar2;
  float fVar3;
  undefined4 *puVar4;
  int iVar5;
  int in_r0;
  ulonglong uVar6;
  int iVar9;
  undefined8 uVar7;
  int iVar10;
  longlong lVar8;
  float *pfVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double extraout_f1;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar22 [16];
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  undefined1 auVar23 [16];
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010360;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float local_100;
  float local_fc [3];
  float local_f0;
  float local_ec;
  float local_e8;
  float local_e4;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  int local_cc;
  
  uVar6 = ZEXT48(&stack0x00000000);
  FUN_82efc904();
  iVar9 = FUN_82efd1a0();
  *(undefined4 *)(*(int *)(iVar9 + 0x5c) + 0x3f44) = 0;
  iVar10 = *(int *)(*(int *)(iVar9 + 0x5c) + 0x6ee4);
  if (*(int *)(iVar10 + 0x564) == -1) {
    *(undefined4 *)(iVar10 + 0x564) = *(undefined4 *)(iVar10 + 0x560);
  }
  iVar10 = *(int *)(iVar9 + 0x5c);
  *(float *)(iVar9 + 0x84) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar9 + 0x84);
  dVar16 = 0.0;
  if (*(int *)(*(int *)(iVar10 + 0x6ee4) + 0x568) != 0) {
    *(undefined4 *)(iVar9 + 0x84) = 0;
  }
  dVar13 = (double)func_0x827a47f8((double)((*(float *)(*(int *)(iVar10 + 0x426c) + 0xa8) -
                                            *(float *)(*(int *)(iVar10 + 0x426c) + 0x418)) -
                                           *(float *)(iVar10 + 0x3dbc)));
  iVar10 = *(int *)(iVar9 + 0x5c);
  dVar18 = 1.0;
  dVar12 = (double)*(float *)(*(int *)(iVar10 + 0x426c) + 0xac);
  dVar15 = dVar16;
  if ((dVar16 <= dVar12) && (dVar15 = dVar12, 1.0 < dVar12)) {
    dVar15 = dVar18;
  }
  altv207_13(in_vs32,in_vs42);
  fVar3 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  pfVar11 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
  *pfVar11 = fVar3;
  pfVar11[1] = fVar3;
  pfVar11[2] = fVar3;
  pfVar11[3] = fVar3;
  dVar12 = dVar16;
  dVar19 = dVar13;
  if (dVar16 < (double)local_e0) {
    dVar12 = (double)FUN_82efda48((double)*(float *)(iVar10 + 0x2c60),
                                  (double)*(float *)(iVar10 + 0x2c64));
    dVar12 = (double)(float)dVar12;
  }
  iVar10 = *(int *)(iVar9 + 0x5c);
  FUN_82efcac0(uVar6 - 0xd0,(ulonglong)*(uint *)(iVar10 + 0x6ee4) + 0x330,0x50);
  if (local_cc == 3) {
    uVar7 = func_0x82b9c7e8(iVar10,uVar6 - 0xd0);
    iVar10 = func_0x82b97330(iVar10,uVar7);
  }
  else {
    uVar7 = func_0x82b994e8();
    iVar10 = func_0x82b99578(iVar10,uVar7);
  }
  dVar17 = (double)(float)(dVar19 * 1.2732394933700562);
  *(undefined8 *)(iVar9 + 0x70) = *(undefined8 *)(*(int *)(iVar9 + 0x5c) + 0x2c60);
  *(undefined8 *)(iVar9 + 0x78) = *(undefined8 *)(*(int *)(iVar9 + 0x5c) + 0x2c68);
  dVar19 = dVar18;
  dVar14 = (double)func_0x82f000a0(dVar17);
  dVar14 = (double)(float)dVar14;
  dVar20 = 0.5;
  fVar3 = (float)(dVar17 - dVar14);
  uVar7 = 0x4008000000000000;
  if (0.5 <= fVar3) {
    dVar17 = (double)func_0x82efefa8(-(double)(float)((double)(fVar3 - 0.5) * 2.0 - dVar19),
                                     0x4008000000000000);
    dVar17 = -(double)(float)((double)(float)dVar17 * dVar20 - dVar19);
  }
  else {
    dVar17 = (double)func_0x82efefa8((double)(fVar3 * 2.0),0x4008000000000000);
    dVar17 = (double)(float)((double)(float)dVar17 * dVar20);
  }
  dVar20 = 1.5707963705062866;
  dVar17 = (double)((float)(dVar17 + dVar14) * 0.7853982);
  dVar14 = dVar17;
  if (iVar10 != 0) {
    sVar1 = *(short *)(iVar10 + 4);
    if (sVar1 == 200) {
      dVar14 = -0.5235987901687622;
      if ((-0.5235987901687622 <= dVar17) && (dVar14 = dVar17, 0.5235987901687622 < dVar17)) {
        dVar14 = 0.5235987901687622;
      }
    }
    else if (sVar1 == 0xc9) {
      if (dVar17 < dVar16) {
        pfVar11 = local_fc;
        local_fc[0] = -2.6179938;
        if (dVar17 <= -2.6179938316345215) {
          pfVar11 = &local_100;
        }
      }
      else {
        pfVar11 = local_fc;
        local_fc[0] = 2.6179938;
        if (2.6179938316345215 <= dVar17) {
          dVar14 = (double)local_100;
          goto LAB_82e94e90;
        }
      }
      dVar14 = (double)*pfVar11;
    }
    else if ((uint)LZCOUNT(sVar1 + -0xca) >> 5 == 0) {
      if ((uint)LZCOUNT(sVar1 + -0xcb) >> 5 != 0) {
        dVar14 = dVar20;
      }
    }
    else {
      dVar14 = -1.5707963705062866;
    }
  }
LAB_82e94e90:
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  pfVar11 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
  *pfVar11 = fVar3;
  pfVar11[1] = fVar3;
  pfVar11[2] = fVar3;
  pfVar11[3] = fVar3;
  if (dVar16 < (double)local_e0) {
    dVar17 = (double)(float)(dVar14 - dVar12);
    dVar18 = (double)func_0x827a47f8(dVar17);
    dVar21 = 0.31830987334251404;
    dVar18 = (double)(float)((double)(float)(ABS(dVar18) * 0.31830987334251404) * -0.800000011920929
                            + dVar19);
    dVar14 = (double)func_0x827a47f8(dVar17);
    dVar21 = (double)((float)(ABS(dVar14) * dVar21) * 16.0 + 4.0);
    dVar17 = (double)func_0x827a47f8(dVar17);
    dVar14 = (double)(float)(dVar21 * -0.01745329238474369);
    if (((double)(float)(dVar21 * -0.01745329238474369) <= dVar17) &&
       (dVar14 = (double)(float)(dVar21 * 0.01745329238474369),
       dVar17 <= (double)(float)(dVar21 * 0.01745329238474369))) {
      dVar14 = dVar17;
    }
    dVar14 = (double)func_0x827a47f8((double)(float)(dVar14 + dVar12));
  }
  dVar12 = (double)FUN_82efdc58(dVar14);
  dVar12 = (double)(float)dVar12;
  lVar8 = FUN_82efdb78(dVar14);
  local_e4 = (float)dVar19;
  local_e0 = (float)extraout_f1;
  local_dc = (float)dVar12;
  altv207_13(in_vs32,in_vs43);
  local_d8 = (float)dVar16;
  local_d4 = (float)dVar19;
  local_f0 = -(float)((double)(DAT_833c80f0 * DAT_8333a044) * 0.10000000149011612 - dVar19);
  altv207_13(in_vs32,in_vs41);
  pfVar11 = (float *)(in_r0 + *(int *)(iVar9 + 0x5c) + 0x2c70 & 0xfffffff0);
  *pfVar11 = in_register_000103b0 * in_register_000103a0;
  pfVar11[1] = in_register_000103b4 * in_register_000103a4;
  pfVar11[2] = in_register_000103b8 * in_register_000103a8;
  pfVar11[3] = in_vr59 * in_vr58;
  local_ec = local_f0;
  local_e8 = local_f0;
  if (*(int *)(*(int *)(*(int *)(iVar9 + 0x5c) + 0x426c) + 0xb0) != 0) {
    dVar12 = (double)(float)(dVar18 * dVar15);
    dVar15 = dVar19;
    if ((dVar12 <= dVar19) && (dVar15 = dVar16, 0.6000000238418579 <= dVar12)) {
      dVar15 = (double)((float)(dVar12 - 0.6000000238418579) * 2.5000002);
    }
    dVar15 = (double)func_0x82efefa8(dVar15,uVar7);
    iVar2 = *(int *)(iVar9 + 0x5c);
    lVar8 = uVar6 - 0xe0;
    altv207_13(in_vs32,in_vs39);
    local_fc[0] = (float)dVar15 * 0.35 + 0.05;
    altv300_21(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs43);
    local_d4 = *(float *)(iVar2 + 0x2c7c);
    pfVar11 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
    *pfVar11 = in_register_00010380 * in_register_00010360;
    pfVar11[1] = in_register_00010384 * in_register_00010360;
    pfVar11[2] = in_register_00010388 * in_register_00010360;
    pfVar11[3] = in_vr56 * in_register_00010360;
    altv207_13(in_vs32,in_vs37);
    pfVar11 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
    *pfVar11 = in_register_00010370 + in_register_00010330;
    pfVar11[1] = in_register_00010374 + in_register_00010334;
    pfVar11[2] = in_register_00010378 + in_register_00010338;
    pfVar11[3] = in_vr55 + in_vr51;
    altv207_13(in_vs32,in_vs35);
    puVar4 = (undefined4 *)(in_r0 + iVar2 + 0x2c70 & 0xfffffff0);
    *puVar4 = in_register_00010310;
    puVar4[1] = in_register_00010314;
    puVar4[2] = in_register_00010318;
    puVar4[3] = in_vr49;
  }
  iVar2 = *(int *)(iVar9 + 0x5c);
  auVar23 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar22 = vectorConvertFromSignedFixedPoint128(auVar23,1);
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000102e0 * in_register_000102e0 + in_register_000102e4 * in_register_000102e4
          + in_register_000102e8 * in_register_000102e8;
  auVar23 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar23 = vectorMultiplyAddFloatingPoint(in_vs32,auVar23,in_vs32);
  vectorConditionalSelect(auVar23,in_vs43,in_vs41);
  pfVar11 = (float *)((int)&local_e0 + in_r0 & 0xfffffff0);
  *pfVar11 = fVar3 * auVar22._0_4_;
  pfVar11[1] = fVar3 * auVar22._4_4_;
  pfVar11[2] = fVar3 * auVar22._8_4_;
  pfVar11[3] = fVar3 * auVar22._12_4_;
  dVar15 = (double)local_e0;
  if (0.800000011920929 < dVar15) {
    local_fc[0] = (float)dVar19;
    iVar5 = -0xfc;
    if (dVar15 <= dVar19) {
      iVar5 = -0x100;
    }
    local_e0 = (float)((double)*(float *)(&stack0x00000000 + iVar5) / dVar15);
    altv207_13(auVar23,in_vs43);
    local_d4 = (float)dVar19;
    altv207_13(auVar23,in_vs41);
    pfVar11 = (float *)(in_r0 + iVar2 + 0x2c70 & 0xfffffff0);
    *pfVar11 = in_register_000102c0 * in_register_000102b0;
    pfVar11[1] = in_register_000102c4 * in_register_000102b4;
    pfVar11[2] = in_register_000102c8 * in_register_000102b8;
    pfVar11[3] = in_vr44 * in_vr43;
    local_dc = local_e0;
    local_d8 = local_e0;
  }
  iVar2 = *(int *)(iVar9 + 0x5c);
  *(undefined8 *)(iVar2 + 0x2c60) = *(undefined8 *)(iVar2 + 0x2c70);
  *(undefined8 *)(iVar2 + 0x2c68) = *(undefined8 *)(iVar2 + 0x2c78);
  iVar2 = *(int *)(iVar9 + 0x5c);
  *(undefined4 *)(iVar9 + 0x80) = 0;
  *(uint *)(iVar9 + 0x80) = (uint)(*(int *)(*(int *)(iVar2 + 0x426c) + 0xb0) == 0);
  if (iVar10 != 0) {
    sVar1 = *(short *)(iVar10 + 4);
    if (sVar1 == 200) {
      if (ABS(dVar13) < dVar20) goto LAB_82e951d0;
    }
    else if (sVar1 == 0xc9) {
      if (dVar20 <= ABS(dVar13)) goto LAB_82e951d0;
    }
    else if (sVar1 == 0xca) {
      if (dVar13 < dVar16) goto LAB_82e951d0;
    }
    else if ((sVar1 != 0xcb) || (dVar16 < dVar13)) goto LAB_82e951d0;
    *(undefined4 *)(iVar9 + 0x80) = 1;
  }
LAB_82e951d0:
  if (*(int *)(iVar2 + 0x7560) != *(int *)(iVar2 + 0x395c)) {
    *(int *)(iVar2 + 0x395c) = *(int *)(iVar2 + 0x7560);
  }
  FUN_82efd1ec(lVar8);
  return;
}

