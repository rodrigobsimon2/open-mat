// rea decompile_all
// name: FUN_82e94460
// address: 0x82e94460
// body: available
// range: 0x82e94460-0x82e94b9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82e94460(void)

{
  undefined4 uVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  float fVar5;
  float fVar6;
  undefined4 *puVar7;
  bool bVar8;
  bool bVar9;
  int in_r0;
  int iVar11;
  int iVar12;
  undefined8 uVar10;
  bool bVar13;
  float *pfVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar23 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar24 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar25 [16];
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
  float in_register_00010310;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  undefined1 auVar26 [16];
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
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
  float local_b0 [2];
  longlong local_a8;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  undefined1 local_90 [8];
  undefined8 local_88;
  float local_80 [2];
  undefined4 local_78;
  undefined4 uStack_74;
  
  FUN_82efc904();
  iVar11 = FUN_82efd1ac();
  *(undefined4 *)(*(int *)(iVar11 + 0x5c) + 0x3f44) = 0;
  iVar12 = *(int *)(iVar11 + 0x5c);
  dVar18 = 0.0;
  dVar19 = 1.0;
  *(undefined8 *)(iVar11 + 0x70) = *(undefined8 *)(iVar12 + 0x2c60);
  *(undefined8 *)(iVar11 + 0x78) = *(undefined8 *)(iVar12 + 0x2c68);
  dVar15 = (double)*(float *)(*(int *)(iVar12 + 0x426c) + 0xac);
  dVar17 = dVar18;
  if ((0.0 <= dVar15) && (dVar17 = dVar15, 1.0 < dVar15)) {
    dVar17 = dVar19;
  }
  altv207_13(in_vs32,in_vs43);
  fVar5 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  local_b0[0] = (float)dVar17;
  pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
  *pfVar14 = fVar5;
  pfVar14[1] = fVar5;
  pfVar14[2] = fVar5;
  pfVar14[3] = fVar5;
  dVar15 = dVar18;
  if (0.0 < local_80[0]) {
    dVar18 = (double)FUN_82efda48((double)*(float *)(iVar12 + 0x2c60),
                                  (double)*(float *)(iVar12 + 0x2c64));
    dVar18 = (double)(float)dVar18;
  }
  iVar12 = *(int *)(*(int *)(iVar11 + 0x5c) + 0x426c);
  dVar16 = (double)func_0x827a47f8((double)((*(float *)(iVar12 + 0xa8) - *(float *)(iVar12 + 0x418))
                                           - *(float *)(*(int *)(iVar11 + 0x5c) + 0x3dbc)));
  dVar20 = (double)(float)(dVar16 * 1.2732394933700562);
  dVar16 = (double)func_0x82f000a0(dVar20);
  dVar21 = (double)(float)dVar16;
  dVar16 = 0.5;
  fVar5 = (float)(dVar20 - dVar21);
  if (0.5 <= fVar5) {
    dVar20 = (double)func_0x82efefa8(-(double)(float)((double)(fVar5 - 0.5) * 2.0 - dVar19),
                                     0x4008000000000000);
    dVar20 = -(double)(float)((double)(float)dVar20 * dVar16 - dVar19);
  }
  else {
    dVar20 = (double)func_0x82efefa8((double)(fVar5 * 2.0),0x4008000000000000);
    dVar20 = (double)(float)((double)(float)dVar20 * dVar16);
  }
  altv207_13(in_vs32,in_vs43);
  fVar5 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  dVar20 = (double)((float)(dVar20 + dVar21) * 0.7853982);
  pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
  *pfVar14 = fVar5;
  pfVar14[1] = fVar5;
  pfVar14[2] = fVar5;
  pfVar14[3] = fVar5;
  if (dVar15 < (double)local_80[0]) {
    dVar21 = (double)(float)(dVar20 - dVar18);
    dVar20 = (double)func_0x827a47f8(dVar21);
    iVar12 = *(int *)(iVar11 + 0x5c);
    if (dVar20 < 0.0) {
      dVar20 = -dVar20;
    }
    if (((((double)*(float *)(iVar12 + 0x3f54) <= dVar15) ||
         ((double)*(float *)(iVar12 + 0x3f58) <= dVar15)) && (0.5235987901687622 < dVar20)) &&
       (0.10000000149011612 < dVar17)) {
      iVar12 = func_0x82d7d7b0(iVar12,3);
      if (iVar12 == 0) {
        local_a8 = (longlong)DAT_8333a0f4;
        *(float *)(*(int *)(iVar11 + 0x5c) + 0x3f54) = (float)local_a8;
      }
      iVar12 = func_0x82d7d7b0(*(undefined4 *)(iVar11 + 0x5c),2);
      if (iVar12 == 0) {
        local_a8 = (longlong)DAT_8333a0f4;
        *(float *)(*(int *)(iVar11 + 0x5c) + 0x3f58) = (float)local_a8;
      }
    }
    dVar22 = (double)DAT_8333b040;
    dVar20 = (double)func_0x827a47f8(dVar21);
    dVar17 = (double)(float)(dVar22 * -0.01745329238474369);
    if (((double)(float)(dVar22 * -0.01745329238474369) <= dVar20) &&
       (dVar17 = (double)(float)(dVar22 * 0.01745329238474369),
       dVar20 <= (double)(float)(dVar22 * 0.01745329238474369))) {
      dVar17 = dVar20;
    }
    dVar20 = (double)func_0x827a47f8((double)(float)(dVar17 + dVar18));
  }
  dVar17 = (double)FUN_82efdc58();
  dVar18 = (double)(float)dVar17;
  dVar17 = (double)FUN_82efdb78(dVar20);
  local_a0 = (float)dVar17;
  iVar12 = *(int *)(iVar11 + 0x5c);
  local_9c = (float)dVar18;
  local_98 = (float)dVar15;
  fVar5 = DAT_833c80f0 * DAT_8333a044;
  altv207_13(in_vs32,in_vs36);
  iVar3 = *(int *)(*(int *)(iVar12 + 0x426c) + 0x2ac);
  puVar7 = (undefined4 *)((uint)(local_90 + in_r0) & 0xfffffff0);
  *puVar7 = in_register_000103b0;
  puVar7[1] = in_register_000103b4;
  puVar7[2] = in_register_000103b8;
  puVar7[3] = in_vr59;
  if (iVar3 != 0) {
    altv300_21(in_vs32,in_vs42);
    altv207_13(in_vs32,in_vs41);
    pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
    *pfVar14 = in_register_00010390 * in_register_000103a0;
    pfVar14[1] = in_register_00010394 * in_register_000103a0;
    pfVar14[2] = in_register_00010398 * in_register_000103a0;
    pfVar14[3] = in_vr57 * in_register_000103a0;
    local_88 = CONCAT44(local_78,(float)dVar19);
  }
  auVar26 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs43);
  altv300_21(in_vs32,in_vs41);
  uStack_74 = *(undefined4 *)(iVar12 + 0x2c7c);
  auVar25 = vectorConvertFromSignedFixedPoint128(auVar26,1);
  pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
  *pfVar14 = in_register_00010330 - in_register_00010340;
  pfVar14[1] = in_register_00010334 - in_register_00010344;
  pfVar14[2] = in_register_00010338 - in_register_00010348;
  pfVar14[3] = in_vr51 - in_vr52;
  altv207_13(in_vs32,in_vs39);
  pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
  *pfVar14 = in_register_000102e0 * in_register_00010310;
  pfVar14[1] = in_register_000102e4 * in_register_00010310;
  pfVar14[2] = in_register_000102e8 * in_register_00010310;
  pfVar14[3] = in_vr46 * in_register_00010310;
  auVar24 = altv207_13(in_vs32,in_vs37);
  pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
  *pfVar14 = in_register_00010340 + in_register_000102c0;
  pfVar14[1] = in_register_00010344 + in_register_000102c4;
  pfVar14[2] = in_register_00010348 + in_register_000102c8;
  pfVar14[3] = in_vr52 + in_vr44;
  auVar26 = altv207_13(in_vs32,in_vs35);
  puVar7 = (undefined4 *)(in_r0 + iVar12 + 0x2c70 & 0xfffffff0);
  *puVar7 = in_register_000102a0;
  puVar7[1] = in_register_000102a4;
  puVar7[2] = in_register_000102a8;
  puVar7[3] = in_vr42;
  iVar12 = *(int *)(iVar11 + 0x5c);
  auVar23 = altv207_13(in_vs32,in_vs43);
  fVar6 = in_register_00010290 * in_register_00010290 + in_register_00010294 * in_register_00010294
          + in_register_00010298 * in_register_00010298;
  auVar26 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,auVar24,auVar26);
  auVar26 = vectorMultiplyAddFloatingPoint(in_vs32,auVar26,in_vs32);
  vectorConditionalSelect(auVar26,in_vs43,auVar23);
  pfVar14 = (float *)((int)local_80 + in_r0 & 0xfffffff0);
  *pfVar14 = fVar6 * auVar25._0_4_;
  pfVar14[1] = fVar6 * auVar25._4_4_;
  pfVar14[2] = fVar6 * auVar25._8_4_;
  pfVar14[3] = fVar6 * auVar25._12_4_;
  dVar15 = (double)local_80[0];
  local_b0[0] = local_80[0];
  dVar17 = (double)fVar5 * dVar16;
  if (0.800000011920929 < dVar15) {
    pfVar14 = (float *)&local_a8;
    if (dVar15 <= dVar19) {
      pfVar14 = local_b0;
    }
    local_a0 = (float)((double)*pfVar14 / dVar15);
    altv207_13(auVar26,in_vs43);
    altv207_13(auVar26,auVar23);
    pfVar14 = (float *)(in_r0 + iVar12 + 0x2c70 & 0xfffffff0);
    *pfVar14 = in_register_00010270 * in_register_00010260;
    pfVar14[1] = in_register_00010274 * in_register_00010264;
    pfVar14[2] = in_register_00010278 * in_register_00010268;
    pfVar14[3] = in_vr39 * in_vr38;
    local_9c = local_a0;
    local_98 = local_a0;
    dVar17 = dVar19;
  }
  local_94 = (float)dVar19;
  local_a8 = CONCAT44((float)dVar17,local_a8._4_4_);
  iVar12 = *(int *)(iVar11 + 0x5c);
  *(undefined8 *)(iVar12 + 0x2c60) = *(undefined8 *)(iVar12 + 0x2c70);
  *(undefined8 *)(iVar12 + 0x2c68) = *(undefined8 *)(iVar12 + 0x2c78);
  if (*(int *)(*(int *)(*(int *)(iVar11 + 0x5c) + 0x426c) + 0x2ac) == 0) {
    *(undefined4 *)(*(int *)(iVar11 + 0x5c) + 0x3f48) = 1;
  }
  iVar12 = *(int *)(iVar11 + 0x5c);
  if (((*(int *)(iVar12 + 0x2c90) != 0) || (*(int *)(iVar12 + 0x2c94) != 0)) ||
     (bVar13 = true, *(int *)(iVar12 + 0x2c98) != 0)) {
    bVar13 = false;
  }
  iVar3 = *(int *)(*(int *)(iVar12 + 0x426c) + 0x2b8);
  if (((iVar3 == 0) || (iVar3 == 1)) || (bVar8 = false, iVar3 == 7)) {
    bVar8 = true;
  }
  uVar4 = *(uint *)(*(int *)(iVar12 + 0x426c) + 0x2a8);
  if (((uVar4 & 0x20000000) != 0) || (bVar9 = false, (uVar4 & 0x10000000) != 0)) {
    bVar9 = true;
  }
  if ((!bVar8) || (bVar8 = false, 0 < *(int *)(iVar12 + 0x395c))) {
    bVar8 = true;
  }
  if ((((!bVar13) || (*(float *)(*(int *)(iVar12 + 0x426c) + 0xc4) <= DAT_8333a440)) || (!bVar8)) ||
     ((bVar9 || (iVar3 == -1)))) {
    *(undefined4 *)(iVar11 + 0x90) = 0;
  }
  else {
    *(undefined4 *)(iVar11 + 0x90) = 1;
  }
  if (*(int *)(*(int *)(iVar12 + 0x6ee4) + 0x334) == 3) {
    uVar10 = func_0x82b9c7e8(iVar12,*(int *)(iVar12 + 0x6ee4) + 0x330,local_80);
    iVar12 = func_0x82b97330(iVar12,uVar10);
  }
  else {
    uVar10 = func_0x82b994e8();
    iVar12 = func_0x82b99578(iVar12,uVar10);
  }
  if (iVar12 == 0) goto LAB_82e94b8c;
  sVar2 = *(short *)(iVar12 + 6);
  if (((sVar2 == 100) && (*(short *)(iVar12 + 10) != 3)) && (*(short *)(iVar12 + 10) != 4)) {
    uVar10 = 0x4049000000000000;
    dVar20 = 50.0;
    dVar17 = (double)*(float *)(*(int *)(*(int *)(iVar11 + 0x5c) + 0x6ee4) + 0x30);
    dVar18 = (double)(float)(25.0 - dVar17);
    iVar12 = (uint)(*(int *)(*(int *)(iVar11 + 0x5c) + 0x395c) != 0) * 8;
    dVar16 = (double)(float)(dVar17 + dVar18);
    dVar17 = (double)func_0x82f04c30((double)((float)((double)*(float *)(&DAT_82159480 + iVar12) +
                                                     dVar18) + 50.0),0x4049000000000000);
    dVar15 = (double)(float)dVar17;
    dVar17 = (double)func_0x82f04c30((double)(float)((double)(float)((double)*(float *)(&
                                                  DAT_82159484 + iVar12) + dVar18) + dVar20),uVar10)
    ;
    iVar12 = -1;
    if (ABS((double)(float)(dVar16 - dVar15)) < dVar19) {
      iVar12 = 0;
    }
    if (dVar19 <= ABS((double)(float)(dVar16 - (double)(float)dVar17))) {
      if (iVar12 == -1) goto LAB_82e94b74;
    }
    else {
      iVar12 = 1;
    }
    iVar3 = *(int *)(iVar11 + 0x5c);
    if (*(int *)(iVar3 + 0x7560) != *(int *)(iVar3 + 0x395c)) {
      *(int *)(iVar3 + 0x395c) = *(int *)(iVar3 + 0x7560);
      iVar3 = *(int *)(*(int *)(iVar11 + 0x5c) + 0x395c);
      *(undefined4 *)(iVar11 + 0x80) = 1;
      uVar1 = *(undefined4 *)(&DAT_82159480 + ((uint)(iVar3 != 0) * 2 + iVar12) * 4);
      *(uint *)(iVar11 + 0x88) = (uint)LZCOUNT(iVar12 + -1) >> 5;
      *(undefined4 *)(iVar11 + 0x84) = uVar1;
    }
  }
  else if ((((sVar2 != 0x65) && (sVar2 != 0x66)) && (sVar2 != 0x67)) &&
          ((sVar2 = *(short *)(iVar12 + 4), sVar2 != 0x65 && (sVar2 != 0x69)))) {
    if ((sVar2 != 0x6b) && (sVar2 != 0x6c)) goto LAB_82e94b8c;
    iVar12 = *(int *)(iVar11 + 0x5c);
    if (*(int *)(iVar12 + 0x7560) != *(int *)(iVar12 + 0x395c)) {
      *(int *)(iVar12 + 0x395c) = *(int *)(iVar12 + 0x7560);
    }
  }
LAB_82e94b74:
  *(uint *)(iVar11 + 0x8c) =
       (uint)LZCOUNT(*(undefined4 *)(*(int *)(*(int *)(iVar11 + 0x5c) + 0x426c) + 0xb0)) >> 5;
LAB_82e94b8c:
  FUN_82efd1f8();
  return;
}

