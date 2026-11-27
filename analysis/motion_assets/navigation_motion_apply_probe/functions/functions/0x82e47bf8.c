// rea decompile_all
// name: FUN_82e47bf8
// address: 0x82e47bf8
// body: available
// range: 0x82e47bf8-0x82e48913 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e48910 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82e47bf8(void)

{
  short sVar1;
  int *piVar2;
  float fVar3;
  float fVar4;
  undefined4 *puVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  int in_r0;
  int *piVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined8 uVar11;
  uint uVar17;
  float *pfVar18;
  undefined4 uVar19;
  ulonglong uVar20;
  int iVar21;
  ulonglong uVar22;
  uint uVar23;
  int iVar24;
  bool bVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar36 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar37 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar38 [16];
  float in_register_00010240;
  float in_register_00010244;
  float in_register_00010248;
  float in_register_00010260;
  float in_register_00010264;
  float in_register_00010268;
  float in_vr38;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  float in_register_00010290;
  float in_register_00010294;
  float in_register_00010298;
  undefined4 in_register_000102a0;
  undefined4 in_register_000102a4;
  undefined4 in_register_000102a8;
  undefined4 in_vr42;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_00010300;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  undefined1 auVar39 [16];
  float in_register_00010390;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float local_120 [2];
  longlong local_118;
  float local_110;
  float local_10c;
  float local_108;
  float local_104;
  undefined1 local_100 [8];
  undefined8 local_f8;
  float local_f0 [60];
  
  FUN_82efc8d4();
  piVar12 = (int *)FUN_82efd1a4();
  *(undefined4 *)(piVar12[1] + 0x3f44) = 0;
  piVar2 = (int *)piVar12[1];
  *(undefined8 *)(piVar12 + 0x50) = *(undefined8 *)(piVar2 + 0xb18);
  *(undefined8 *)(piVar12 + 0x52) = *(undefined8 *)(piVar2 + 0xb1a);
  dVar34 = (double)(*(float *)(piVar2[0x109b] + 0xa8) - *(float *)(piVar2[0x109b] + 0x418));
  dVar26 = (double)(**(code **)(*piVar2 + 200))();
  dVar27 = (double)func_0x827a47f8((double)(float)(dVar34 - dVar26));
  iVar14 = piVar12[1];
  iVar15 = *(int *)(iVar14 + 0x426c);
  dVar31 = 0.0;
  dVar34 = 1.0;
  iVar21 = *(int *)(iVar15 + 0x2ac);
  uVar20 = (ulonglong)*(uint *)(iVar15 + 0x2b4);
  uVar22 = (ulonglong)*(uint *)(iVar15 + 0x2b8);
  dVar26 = dVar31;
  if ((0.0 <= *(float *)(iVar15 + 0xac)) &&
     (dVar26 = (double)*(float *)(*(int *)(iVar14 + 0x426c) + 0xac), 1.0 < dVar26)) {
    dVar26 = dVar34;
  }
  dVar30 = (double)*(float *)(*(int *)(iVar14 + 0x426c) + 0xc4);
  uVar13 = func_0x82a785b8(*(int *)(iVar14 + 0x426c) + 4);
  iVar14 = piVar12[1];
  dVar32 = 0.5;
  bVar6 = false;
  uVar23 = *(uint *)(*(int *)(iVar14 + 0x426c) + 0x2a8) >> 0x17 & 1;
  if (iVar21 == 0) {
    if (*(int *)(iVar14 + 0x3e60) < 0x7fffffff) {
      if (SQRT(*(float *)(iVar14 + 0x3e40) * *(float *)(iVar14 + 0x3e40) +
               *(float *)(iVar14 + 0x3e48) * *(float *)(iVar14 + 0x3e48)) <= 0.5) {
        *(int *)(iVar14 + 0x3e60) = *(int *)(iVar14 + 0x3e60) + 1;
      }
      else {
        *(undefined4 *)(iVar14 + 0x3e60) = 0;
        iVar14 = piVar12[1];
        *(undefined8 *)(iVar14 + 0x3e50) = *(undefined8 *)(iVar14 + 0x3e40);
        *(undefined8 *)(iVar14 + 0x3e58) = *(undefined8 *)(iVar14 + 0x3e48);
      }
    }
    iVar14 = piVar12[1];
    local_118 = (longlong)*(int *)(iVar14 + 0x3e60);
    if ((float)local_118 < DAT_833c80f0 * DAT_8333a044 * 15.0) {
      iVar21 = 1;
      dVar26 = (double)FUN_82efda48((double)*(float *)(iVar14 + 0x3e50),
                                    -(double)*(float *)(iVar14 + 0x3e58));
      dVar27 = (double)func_0x827a47f8((double)((float)dVar26 - *(float *)(piVar12[1] + 0x3dbc)));
      uVar20 = func_0x82bc3f20();
      dVar26 = dVar34;
      dVar30 = dVar31;
      uVar22 = func_0x82bc3fb0(dVar27);
      uVar13 = 0;
      uVar23 = 0;
      bVar6 = true;
      dVar34 = dVar26;
      dVar31 = dVar30;
    }
  }
  if ((int)uVar22 != -1) {
    if ((bVar6) ||
       (iVar14 = func_0x82c5db78(piVar12[1],*(undefined4 *)(piVar12[1] + 0x2c80),uVar22),
       iVar14 != 0)) {
      iVar14 = piVar12[1];
    }
    else {
      iVar15 = func_0x82c5dbd0(piVar12[1],uVar22);
      iVar14 = piVar12[1];
      if (iVar15 == 0) {
        uVar22 = (ulonglong)*(uint *)(iVar14 + 0x2c80);
        goto LAB_82e47e38;
      }
    }
    *(int *)(iVar14 + 0x2c80) = (int)uVar22;
  }
LAB_82e47e38:
  bVar7 = false;
  if ((!bVar6) && (0.05 < (float)((double)(float)piVar12[0x5a] - dVar26))) {
    dVar26 = (double)(float)((double)(float)piVar12[0x5a] - 0.05000000074505806);
    if (dVar26 < dVar31) {
      dVar26 = dVar31;
    }
    bVar7 = true;
    iVar21 = 1;
    if (dVar26 <= (double)DAT_8333a458) {
      iVar21 = 0;
    }
  }
  piVar12[0x5a] = (int)(float)dVar26;
  if ((dVar31 < (double)*(float *)(DAT_83574a08 + 0x3d1c)) ||
     (bVar6 = false, (*(uint *)(DAT_83574a08 + 0x3d70) & 0x40000) == 0)) {
    bVar6 = true;
  }
  dVar29 = dVar31;
  if ((dVar31 <= dVar26) && (dVar29 = dVar26, dVar34 < dVar26)) {
    dVar29 = dVar34;
  }
  iVar14 = piVar12[1];
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
  *pfVar18 = fVar3;
  pfVar18[1] = fVar3;
  pfVar18[2] = fVar3;
  pfVar18[3] = fVar3;
  dVar28 = dVar31;
  if (dVar31 < (double)local_f0[0]) {
    dVar28 = (double)FUN_82efda48((double)*(float *)(iVar14 + 0x2c60),
                                  (double)*(float *)(iVar14 + 0x2c64));
    dVar28 = (double)(float)dVar28;
  }
  dVar33 = (double)(float)(dVar27 * 1.2732394933700562);
  dVar27 = (double)func_0x82f000a0(dVar33);
  dVar35 = (double)(float)dVar27;
  dVar27 = (double)(float)(dVar33 - dVar35);
  if (dVar32 <= dVar27) {
    dVar27 = (double)func_0x82efefa8(-(double)(float)((double)(float)(dVar27 - dVar32) * 2.0 -
                                                     dVar34),0x4008000000000000);
    dVar27 = -(double)(float)((double)(float)dVar27 * dVar32 - dVar34);
  }
  else {
    dVar27 = (double)func_0x82efefa8((double)(float)(dVar27 * 2.0),0x4008000000000000);
    dVar27 = (double)(float)((double)(float)dVar27 * dVar32);
  }
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  dVar27 = (double)((float)(dVar27 + dVar35) * 0.7853982);
  pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
  *pfVar18 = fVar3;
  pfVar18[1] = fVar3;
  pfVar18[2] = fVar3;
  pfVar18[3] = fVar3;
  if (dVar31 < (double)local_f0[0]) {
    dVar33 = (double)(float)(dVar27 - dVar28);
    dVar27 = (double)func_0x827a47f8(dVar33);
    iVar14 = piVar12[1];
    if (dVar27 < 0.0) {
      dVar27 = -dVar27;
    }
    if (((((double)*(float *)(iVar14 + 0x3f54) <= dVar31) ||
         ((double)*(float *)(iVar14 + 0x3f58) <= dVar31)) && (0.5235987901687622 < dVar27)) &&
       (0.10000000149011612 < dVar29)) {
      iVar14 = func_0x82d7d7b0(iVar14,3);
      if (iVar14 == 0) {
        local_118 = (longlong)DAT_8333a0f4;
        *(float *)(piVar12[1] + 0x3f54) = (float)local_118;
      }
      iVar14 = func_0x82d7d7b0(piVar12[1],2);
      if (iVar14 == 0) {
        local_118 = (longlong)DAT_8333a0f4;
        *(float *)(piVar12[1] + 0x3f58) = (float)local_118;
      }
    }
    dVar35 = (double)DAT_8333b040;
    dVar29 = (double)func_0x827a47f8(dVar33);
    dVar27 = (double)(float)(dVar35 * -0.01745329238474369);
    if (((double)(float)(dVar35 * -0.01745329238474369) <= dVar29) &&
       (dVar27 = (double)(float)(dVar35 * 0.01745329238474369),
       dVar29 <= (double)(float)(dVar35 * 0.01745329238474369))) {
      dVar27 = dVar29;
    }
    dVar27 = (double)func_0x827a47f8((double)(float)(dVar27 + dVar28));
  }
  if (bVar7) {
    dVar29 = (double)(float)piVar12[0x5b];
    if (0.06981316953897476 < ABS((double)(float)(dVar27 - dVar29))) {
      if (dVar31 <= (double)(float)(dVar27 - dVar29)) {
        dVar29 = dVar29 - 0.06981316953897476;
      }
      else {
        dVar29 = dVar29 + 0.06981316953897476;
      }
      dVar27 = (double)func_0x827a47f8((double)(float)dVar29);
    }
  }
  piVar12[0x5b] = (int)(float)dVar27;
  dVar29 = (double)FUN_82efdc58();
  dVar29 = (double)(float)dVar29;
  dVar27 = (double)FUN_82efdb78(dVar27);
  fVar3 = DAT_833c80f0 * DAT_8333a044;
  local_110 = (float)dVar27;
  local_10c = (float)dVar29;
  local_108 = (float)dVar31;
  altv207_13(in_vs32,in_vs41);
  puVar5 = (undefined4 *)((uint)(local_100 + in_r0) & 0xfffffff0);
  *puVar5 = in_register_000103b0;
  puVar5[1] = in_register_000103b4;
  puVar5[2] = in_register_000103b8;
  puVar5[3] = in_vr59;
  if ((bVar6) && (iVar21 != 0)) {
    altv300_21(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
    *pfVar18 = in_register_000103a0 * in_register_00010390;
    pfVar18[1] = in_register_000103a4 * in_register_00010390;
    pfVar18[2] = in_register_000103a8 * in_register_00010390;
    pfVar18[3] = in_vr58 * in_register_00010390;
    local_f8 = CONCAT44(local_f0[2],(float)dVar34);
  }
  iVar14 = piVar12[1];
  auVar39 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs42);
  altv300_21(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs43);
  local_f0[3] = *(float *)(iVar14 + 0x2c7c);
  auVar38 = vectorConvertFromSignedFixedPoint128(auVar39,1);
  pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
  *pfVar18 = in_register_00010340 - in_register_00010330;
  pfVar18[1] = in_register_00010344 - in_register_00010334;
  pfVar18[2] = in_register_00010348 - in_register_00010338;
  pfVar18[3] = in_vr52 - in_vr51;
  altv207_13(in_vs32,in_vs40);
  pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
  *pfVar18 = in_register_000102e0 * in_register_00010300;
  pfVar18[1] = in_register_000102e4 * in_register_00010300;
  pfVar18[2] = in_register_000102e8 * in_register_00010300;
  pfVar18[3] = in_vr46 * in_register_00010300;
  auVar37 = altv207_13(in_vs32,in_vs37);
  pfVar18 = (float *)(in_r0 + (int)local_f0 & 0xfffffff0);
  *pfVar18 = in_register_00010330 + in_register_000102c0;
  pfVar18[1] = in_register_00010334 + in_register_000102c4;
  pfVar18[2] = in_register_00010338 + in_register_000102c8;
  pfVar18[3] = in_vr51 + in_vr44;
  auVar39 = altv207_13(in_vs32,in_vs35);
  puVar5 = (undefined4 *)(in_r0 + iVar14 + 0x2c70 & 0xfffffff0);
  *puVar5 = in_register_000102a0;
  puVar5[1] = in_register_000102a4;
  puVar5[2] = in_register_000102a8;
  puVar5[3] = in_vr42;
  iVar14 = piVar12[1];
  auVar36 = altv207_13(in_vs32,in_vs43);
  fVar4 = in_register_00010290 * in_register_00010290 + in_register_00010294 * in_register_00010294
          + in_register_00010298 * in_register_00010298;
  auVar37 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,auVar37,auVar39);
  auVar39 = vectorMultiplyAddFloatingPoint(in_vs32,auVar37,in_vs32);
  vectorConditionalSelect(auVar39,in_vs43,auVar36);
  pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
  *pfVar18 = fVar4 * auVar38._0_4_;
  pfVar18[1] = fVar4 * auVar38._4_4_;
  pfVar18[2] = fVar4 * auVar38._8_4_;
  pfVar18[3] = fVar4 * auVar38._12_4_;
  dVar29 = (double)local_f0[0];
  local_120[0] = local_f0[0];
  dVar27 = (double)fVar3 * dVar32;
  if (0.800000011920929 < dVar29) {
    pfVar18 = (float *)&local_118;
    if (dVar29 <= dVar34) {
      pfVar18 = local_120;
    }
    local_110 = (float)((double)*pfVar18 / dVar29);
    altv207_13(auVar39,in_vs43);
    altv207_13(auVar39,auVar37);
    pfVar18 = (float *)(in_r0 + iVar14 + 0x2c70 & 0xfffffff0);
    *pfVar18 = in_register_00010270 * in_register_00010260;
    pfVar18[1] = in_register_00010274 * in_register_00010264;
    pfVar18[2] = in_register_00010278 * in_register_00010268;
    pfVar18[3] = in_vr39 * in_vr38;
    local_10c = local_110;
    local_108 = local_110;
    dVar27 = dVar34;
  }
  local_104 = (float)dVar34;
  local_118 = CONCAT44((float)dVar27,local_118._4_4_);
  iVar14 = piVar12[1];
  *(undefined8 *)(iVar14 + 0x2c60) = *(undefined8 *)(iVar14 + 0x2c70);
  *(undefined8 *)(iVar14 + 0x2c68) = *(undefined8 *)(iVar14 + 0x2c78);
  iVar14 = piVar12[1];
  iVar15 = *(int *)(iVar14 + 0x664);
  dVar27 = dVar34;
  if (iVar15 < 2) {
    dVar27 = (double)*(float *)(&DAT_8333a158 + iVar15 * 4);
  }
  uVar17 = *(uint *)(*(int *)(iVar14 + 0x426c) + 0x2a8);
  if (((uVar17 & 0x20000000) == 0) && ((uVar17 & 0x10000000) == 0)) {
    if (*(int *)(iVar14 + 0x395c) == 0) {
      dVar27 = dVar34;
    }
  }
  else if (iVar15 < 2) {
    dVar27 = (double)*(float *)(&DAT_8333a160 + iVar15 * 4);
  }
  dVar27 = (double)func_0x82ede238(dVar27,0,local_f0,iVar14 + 0xd14);
  if ((*(int *)(piVar12[1] + 0xfe0) != 0) || (*(int *)(piVar12[1] + 0xfe4) != 0)) {
    dVar27 = (double)func_0x82ee6c60(0);
  }
  *(float *)(piVar12[1] + 0x68dc) = (float)dVar34;
  *(float *)(piVar12[1] + 0x68fc) = (float)((double)*(float *)(piVar12[1] + 0x2d3c) * dVar27);
  if ((!bVar6) || (iVar21 == 0)) {
    *(undefined4 *)(piVar12[1] + 0x3f48) = 1;
  }
  iVar14 = (int)uVar22;
  if (bVar6) {
    iVar15 = piVar12[1];
    iVar24 = (((int)*(uint *)(iVar15 + 0x395c) >> 0x1f) - ((int)DAT_8333a56c >> 0x1f)) +
             (uint)(DAT_8333a56c <= *(uint *)(iVar15 + 0x395c));
    if ((*(int *)(iVar15 + 0x3160) == 1) || (*(int *)(iVar15 + 0x3104) != 0)) {
      iVar24 = 1;
    }
    iVar15 = func_0x82b985a0();
    if (((iVar14 == 4) || (iVar14 == 3)) || (iVar14 == 5)) {
      bVar7 = true;
LAB_82e48420:
      bVar8 = bVar7;
      bVar7 = true;
    }
    else {
      bVar8 = false;
      iVar16 = func_0x82c5f528(piVar12[1]);
      bVar7 = false;
      if ((iVar16 != 0) ||
         ((iVar24 != 0 && (iVar24 = func_0x82c5eaa8(dVar31,piVar12[1],1), iVar24 != 0))))
      goto LAB_82e48420;
      bVar7 = false;
    }
    uVar17 = *(uint *)(*(int *)(piVar12[1] + 0x426c) + 0x2a8);
    if (((uVar17 & 0x20000000) != 0) || (uVar19 = 0, (uVar17 & 0x10000000) != 0)) {
      uVar19 = 1;
    }
    if ((bVar8) || (iVar24 = func_0x82c5f528(), iVar24 == 0)) {
LAB_82e48484:
      bVar8 = true;
    }
    else {
      iVar24 = func_0x82c635a0(piVar12[1],1);
      bVar8 = false;
      if (iVar24 != 0) goto LAB_82e48484;
    }
    bVar9 = false;
    bVar10 = false;
    uVar17 = 0;
    if (DAT_8333a59c == 0) {
      uVar17 = 1;
      if ((double)DAT_8333a43c < dVar26) {
        bVar25 = (double)DAT_8333a440 < dVar30;
        uVar17 = 1;
        goto LAB_82e484f4;
      }
LAB_82e484fc:
      bVar9 = false;
    }
    else if (DAT_8333a59c == 1) {
      uVar17 = uVar13;
      if (dVar26 <= (double)DAT_8333a43c) goto LAB_82e484fc;
      bVar25 = (double)DAT_8333a440 < dVar30;
LAB_82e484f4:
      bVar9 = true;
      if (!bVar25) goto LAB_82e484fc;
    }
    else if (DAT_8333a59c == 2) {
      bVar25 = (double)DAT_8333a43c < dVar26;
      uVar17 = uVar23;
      goto LAB_82e484f4;
    }
    if (DAT_8333a574 == 0) {
LAB_82e4857c:
      bVar10 = true;
    }
    else {
      if (piVar12[0x58] == 0) {
        if (bVar9) {
          piVar12[0x58] = 1;
        }
        piVar12[0x59] = (int)(float)dVar31;
      }
      if (piVar12[0x58] == 0) {
        piVar12[0x59] = (int)(float)dVar31;
      }
      else {
        dVar27 = (double)DAT_8333a444;
        if (dVar26 <= dVar27) {
          piVar12[0x59] = (int)(float)dVar31;
          piVar12[0x58] = 0;
        }
        local_118 = (longlong)DAT_8333a448;
        if ((float)local_118 <= (float)piVar12[0x59]) {
          bVar9 = true;
          goto LAB_82e4857c;
        }
        if (dVar26 > dVar27) {
          piVar12[0x59] = (int)(DAT_833c80f0 * DAT_8333a044 + (float)piVar12[0x59]);
        }
      }
    }
    bVar25 = true;
    if (((*(uint *)(piVar12[1] + 0x3ce0) & 0xd) != 0) &&
       (((iVar14 == 4 || (iVar14 == 5)) || (iVar14 == 3)))) {
      bVar25 = false;
    }
    if (((((iVar15 == 0) || (!bVar9)) ||
         ((!bVar10 || ((!bVar7 || ((uint)LZCOUNT(uVar19) >> 5 == 0)))))) || (!bVar8)) ||
       (((iVar14 == -1 || (!bVar25)) || (uVar17 == 0)))) goto LAB_82e48634;
    piVar12[0x57] = 1;
  }
  else {
    piVar12[0x59] = (int)(float)dVar31;
    piVar12[0x58] = 0;
LAB_82e48634:
    piVar12[0x57] = 0;
  }
  iVar15 = piVar12[1];
  if (*(int *)(*(int *)(iVar15 + 0x6ee4) + 0x334) == 3) {
    uVar11 = func_0x82b9c7e8(iVar15,*(int *)(iVar15 + 0x6ee4) + 0x330);
    iVar15 = func_0x82b97330(iVar15,uVar11);
  }
  else {
    uVar11 = func_0x82b994e8();
    iVar15 = func_0x82b99578(iVar15,uVar11);
  }
  if ((6 < iVar14) || (bVar7 = false, iVar14 < 2)) {
    bVar7 = true;
  }
  if ((iVar14 == 6) || (bVar8 = true, iVar14 == 2)) {
    bVar8 = false;
  }
  if (((iVar14 == 0) || (iVar14 == 7)) || (bVar9 = false, iVar14 == 1)) {
    bVar9 = true;
  }
  if (((int)uVar20 == 3) || (bVar10 = false, (int)uVar20 == 1)) {
    bVar10 = true;
  }
  bVar25 = false;
  if (((DAT_83574a08 == 0) || (iVar14 = (**(code **)(*(int *)piVar12[1] + 0xbc))(), iVar14 < 0)) ||
     (9 < iVar14)) {
    iVar14 = 0;
  }
  else {
    iVar14 = *(int *)((iVar14 + 0x5f) * 4 + DAT_83574a08);
  }
  if ((iVar14 != 0) && (iVar14 = func_0x823d7f70(), iVar14 != 0)) {
    bVar25 = true;
  }
  iVar14 = func_0x82b99fe8(piVar12[1],uVar20,piVar12[0x57]);
  if (iVar14 == 0) {
    iVar14 = piVar12[1];
    *(float *)(iVar14 + 0x2c78) = (float)dVar31;
    *(float *)(iVar14 + 0x2c74) = (float)dVar31;
    *(float *)(iVar14 + 0x2c70) = (float)dVar31;
    *(float *)(iVar14 + 0x2c7c) = (float)dVar34;
    iVar14 = piVar12[1];
    *(float *)(iVar14 + 0x2c68) = (float)dVar31;
    *(float *)(iVar14 + 0x2c64) = (float)dVar31;
    *(float *)(iVar14 + 0x2c60) = (float)dVar31;
    *(float *)(iVar14 + 0x2c6c) = (float)dVar34;
  }
  else if (((!bVar25) && ((*(int *)(piVar12[1] + 0x398c) == 0 || (!bVar8)))) &&
          ((iVar14 = func_0x82e3b498(piVar12), iVar14 == 0 || (!bVar7)))) {
    iVar14 = piVar12[1];
    if (((*(int *)(iVar14 + 0x3994) == 0) ||
        ((((*(int *)(iVar14 + 0x39a8) == 0 && (*(int *)(iVar14 + 0x39b8) == 0)) || (!bVar9)) &&
         (((*(int *)(iVar14 + 0x3994) == 0 || (*(int *)(iVar14 + 0x39a4) == 0)) || (!bVar10)))))) &&
       (iVar14 = func_0x82e38f80(piVar12), iVar14 == 0)) {
      if (iVar15 != 0) {
        sVar1 = *(short *)(iVar15 + 6);
        if (((sVar1 == 100) || (sVar1 == 0x65)) ||
           ((sVar1 == 0x66 ||
            ((((sVar1 == 0x67 || (sVar1 == 0x68)) || (sVar1 = *(short *)(iVar15 + 4), sVar1 == 0x65)
              ) || (sVar1 == 0x69)))))) {
          if ((!bVar6) || (iVar14 = 0, iVar21 == 0)) {
            iVar14 = 1;
          }
        }
        else {
          if ((sVar1 != 0x6b) && (sVar1 != 0x6c)) goto LAB_82e488d8;
          altv207_13(auVar39,in_vs43);
          iVar14 = 1;
          fVar3 = in_register_00010240 * in_register_00010240 +
                  in_register_00010244 * in_register_00010244 +
                  in_register_00010248 * in_register_00010248;
          pfVar18 = (float *)((int)local_f0 + in_r0 & 0xfffffff0);
          *pfVar18 = fVar3;
          pfVar18[1] = fVar3;
          pfVar18[2] = fVar3;
          pfVar18[3] = fVar3;
          if (0.16000001 < local_f0[0]) {
            iVar14 = 0;
          }
        }
        piVar12[0x56] = iVar14;
      }
      goto LAB_82e488d8;
    }
  }
  piVar12[0x56] = 1;
LAB_82e488d8:
  uVar11 = (**(code **)(*piVar12 + 0xc4))(piVar12,1);
  func_0x82c8f0e8(dVar31,dVar31,piVar12[1],uVar11);
  FUN_82efd1f0();
  FUN_82efc924();
  return;
}

