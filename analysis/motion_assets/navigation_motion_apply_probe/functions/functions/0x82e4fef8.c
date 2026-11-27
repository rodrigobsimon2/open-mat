// rea decompile_all
// name: FUN_82e4fef8
// address: 0x82e4fef8
// body: available
// range: 0x82e4fef8-0x82e5088b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6041fffc720adb15164f4c06e95040eccbe7c78c30f55815ae2bf586cb3eecee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_apply_probe/seeds.tsv (sha256 b81624424f6bb48997430e272ad954626a445873566fb8a2cca64b7b1b1e5a36: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e4fef8(void)

{
  int *piVar1;
  uint uVar2;
  float fVar3;
  undefined4 *puVar4;
  int in_r0;
  int *piVar6;
  undefined8 uVar5;
  int iVar7;
  int iVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  longlong lVar11;
  float *pfVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  undefined8 uVar18;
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
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010370;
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
  float local_b0;
  float local_ac [3];
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  float local_8c;
  float local_88;
  float local_84;
  
  FUN_82efc900();
  piVar6 = (int *)FUN_82efd1a8();
  if ((uint)piVar6[0x78] < 0xffff) {
    piVar6[0x78] = piVar6[0x78] + 1;
  }
  *(undefined4 *)(piVar6[1] + 0x3f44) = 0;
  piVar1 = (int *)piVar6[1];
  dVar16 = 0.0;
  *(undefined8 *)(piVar6 + 0x50) = *(undefined8 *)(piVar1 + 0xb18);
  *(undefined8 *)(piVar6 + 0x52) = *(undefined8 *)(piVar1 + 0xb1a);
  piVar6[0x55] = (int)(DAT_833c80f0 * DAT_8333a044 + (float)piVar6[0x55]);
  if (*(int *)(piVar1[0x1bb9] + 0x568) != 0) {
    piVar6[0x55] = 0;
  }
  dVar20 = (double)(*(float *)(piVar1[0x109b] + 0xa8) - *(float *)(piVar1[0x109b] + 0x418));
  dVar14 = (double)(**(code **)(*piVar1 + 200))();
  dVar14 = (double)func_0x827a47f8((double)(float)(dVar20 - dVar14));
  iVar7 = piVar6[1];
  dVar19 = 1.0;
  dVar13 = (double)*(float *)(*(int *)(iVar7 + 0x426c) + 0xac);
  dVar20 = dVar16;
  if ((dVar16 <= dVar13) && (dVar20 = dVar13, 1.0 < dVar13)) {
    dVar20 = dVar19;
  }
  altv207_13(in_vs32,in_vs42);
  fVar3 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  pfVar12 = (float *)((int)&local_90 + in_r0 & 0xfffffff0);
  *pfVar12 = fVar3;
  pfVar12[1] = fVar3;
  pfVar12[2] = fVar3;
  pfVar12[3] = fVar3;
  dVar13 = dVar16;
  dVar15 = dVar14;
  if (dVar16 < (double)local_90) {
    dVar13 = (double)FUN_82efda48((double)*(float *)(iVar7 + 0x2c60),
                                  (double)*(float *)(iVar7 + 0x2c64));
    dVar13 = (double)(float)dVar13;
  }
  dVar17 = (double)(float)(dVar15 * 1.2732394933700562);
  dVar15 = (double)func_0x82f000a0(dVar17);
  dVar15 = (double)(float)dVar15;
  dVar21 = 0.5;
  fVar3 = (float)(dVar17 - dVar15);
  uVar18 = 0x4008000000000000;
  if (0.5 <= fVar3) {
    dVar17 = (double)func_0x82efefa8(-(double)(float)((double)(fVar3 - 0.5) * 2.0 - dVar19),
                                     0x4008000000000000);
    dVar17 = -(double)(float)((double)(float)dVar17 * dVar21 - dVar19);
  }
  else {
    dVar17 = (double)func_0x82efefa8((double)(fVar3 * 2.0),0x4008000000000000);
    dVar17 = (double)(float)((double)(float)dVar17 * dVar21);
  }
  iVar7 = piVar6[1];
  local_b0 = (float)(dVar17 + dVar15) * 0.7853982;
  dVar15 = (double)local_b0;
  if (*(int *)(*(int *)(iVar7 + 0x6ee4) + 0x334) == 3) {
    uVar5 = func_0x82b9c7e8(iVar7,*(int *)(iVar7 + 0x6ee4) + 0x330);
    iVar7 = func_0x82b97330(iVar7,uVar5);
  }
  else {
    uVar5 = func_0x82b994e8();
    iVar7 = func_0x82b99578(iVar7,uVar5);
  }
  uVar2 = DAT_8333a120;
  if (iVar7 == 0) {
LAB_82e50234:
    iVar8 = (**(code **)(*(int *)piVar6[1] + 0x180))();
    if (iVar7 == 0) {
LAB_82e50294:
      iVar8 = (**(code **)(*(int *)piVar6[1] + 0x180))();
      if (iVar7 != 0) {
        if (iVar8 == 0) {
          iVar8 = *(ushort *)(iVar7 + 4) - 0xcb;
        }
        else {
          iVar8 = *(ushort *)(iVar7 + 4) - 0xca;
        }
        if ((uint)LZCOUNT(iVar8) >> 5 != 0) {
          dVar17 = 1.0471975803375244;
          if (1.0471975803375244 <= dVar15) {
            fVar3 = 2.0943952;
            goto LAB_82e502f0;
          }
          goto LAB_82e502f8;
        }
      }
      goto LAB_82e5034c;
    }
    if (iVar8 == 0) {
      iVar8 = *(ushort *)(iVar7 + 4) - 0xca;
    }
    else {
      iVar8 = *(ushort *)(iVar7 + 4) - 0xcb;
    }
    if ((uint)LZCOUNT(iVar8) >> 5 == 0) goto LAB_82e50294;
    dVar17 = -2.094395160675049;
    if (dVar15 < -2.094395160675049) {
LAB_82e502f8:
      dVar15 = dVar17;
    }
    else {
      fVar3 = -1.0471976;
LAB_82e502f0:
      dVar17 = (double)fVar3;
      if (dVar17 < dVar15) goto LAB_82e502f8;
    }
    uVar2 = DAT_8333a120;
    if (*(int *)(*(int *)(piVar6[1] + 0x426c) + 0x2ac) != 0) {
      uVar10 = (ulonglong)(uint)piVar6[0x77] + 1;
      uVar9 = (uVar10 & 0xffffffff) << 1 | (uVar10 & 0xffffffff) >> 0x1f;
      lVar11 = uVar10 - (longlong)((int)uVar10 / (int)DAT_8333a120) * (longlong)(int)DAT_8333a120;
      piVar6[0x77] = (int)lVar11;
      *(float *)((int)((lVar11 + 0x57U & 0xffffffff) << 2) + (int)piVar6) = (float)dVar16;
LAB_82e5033c:
      trapWord(6,(ulonglong)uVar2,0);
      trapWord(5,(ulonglong)uVar2 & ~((uVar9 & 0xffffffff) - 1),0xffff);
    }
  }
  else if (*(short *)(iVar7 + 4) == 200) {
    dVar17 = dVar16;
    if ((DAT_8333a2f4 == 0) &&
       ((dVar21 = -0.5235987901687622, dVar15 < -0.5235987901687622 ||
        (dVar21 = 0.5235987901687622, dVar17 = dVar15, 0.5235987901687622 < dVar15)))) {
      dVar17 = dVar21;
    }
    dVar15 = dVar17;
    if (*(int *)(*(int *)(piVar6[1] + 0x426c) + 0x2ac) != 0) {
      uVar10 = (ulonglong)(uint)piVar6[0x77] + 1;
      uVar9 = (uVar10 & 0xffffffff) << 1 | (uVar10 & 0xffffffff) >> 0x1f;
      lVar11 = uVar10 - (longlong)((int)uVar10 / (int)DAT_8333a120) * (longlong)(int)DAT_8333a120;
      piVar6[0x77] = (int)lVar11;
      *(float *)((int)((lVar11 + 0x57U & 0xffffffff) << 2) + (int)piVar6) = (float)dVar15;
      goto LAB_82e5033c;
    }
  }
  else {
    if (*(short *)(iVar7 + 4) != 0xc9) goto LAB_82e50234;
    if (dVar15 < dVar16) {
      pfVar12 = local_ac;
      local_ac[0] = -2.6179938;
      if (dVar15 <= -2.6179938316345215) goto LAB_82e501cc;
    }
    else {
      pfVar12 = local_ac;
      local_ac[0] = 2.6179938;
      if (2.6179938316345215 <= dVar15) {
LAB_82e501cc:
        pfVar12 = &local_b0;
      }
    }
    dVar15 = (double)*pfVar12;
    if (*(int *)(*(int *)(piVar6[1] + 0x426c) + 0x2ac) != 0) {
      uVar10 = (ulonglong)DAT_8333a120;
      uVar9 = (ulonglong)(uint)piVar6[0x77] + 1;
      trapWord(6,uVar10,0);
      lVar11 = uVar9 - (longlong)((int)uVar9 / (int)DAT_8333a120) * (longlong)(int)DAT_8333a120;
      piVar6[0x77] = (int)lVar11;
      trapWord(5,uVar10 & ~(((uVar9 & 0x7fffffff) << 1 | (uVar9 & 0xffffffff) >> 0x1f) - 1),0xffff);
      *(float *)((int)((lVar11 + 0x57U & 0xffffffff) << 2) + (int)piVar6) =
           (float)(dVar15 - 3.1415927410125732);
    }
  }
LAB_82e5034c:
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000103d0 * in_register_000103d0 + in_register_000103d4 * in_register_000103d4
          + in_register_000103d8 * in_register_000103d8;
  pfVar12 = (float *)((int)&local_90 + in_r0 & 0xfffffff0);
  *pfVar12 = fVar3;
  pfVar12[1] = fVar3;
  pfVar12[2] = fVar3;
  pfVar12[3] = fVar3;
  dVar17 = dVar19;
  if (dVar16 < (double)local_90) {
    dVar21 = (double)func_0x827a47f8((double)(float)(dVar15 - dVar13));
    dVar15 = dVar21;
    if (dVar21 < 0.0) {
      dVar15 = -dVar21;
    }
    fVar3 = (float)((double)(float)((double)DAT_8333b048 - (double)DAT_8333b044) *
                    (double)(float)(dVar15 * 0.31830987334251404) + (double)DAT_8333b044);
    dVar17 = (double)(float)((double)(float)(dVar15 * 0.31830987334251404) * -0.800000011920929 +
                            dVar19);
    dVar15 = (double)(fVar3 * -0.017453292);
    if ((dVar15 <= dVar21) && (dVar15 = (double)(fVar3 * 0.017453292), dVar21 <= dVar15)) {
      dVar15 = dVar21;
    }
    dVar15 = (double)func_0x827a47f8((double)(float)(dVar15 + dVar13));
  }
  dVar13 = (double)FUN_82efdc58(dVar15);
  dVar21 = (double)(float)dVar13;
  dVar13 = (double)FUN_82efdb78(dVar15);
  local_94 = (float)dVar19;
  local_90 = (float)dVar13;
  local_8c = (float)dVar21;
  altv207_13(in_vs32,in_vs43);
  local_88 = (float)dVar16;
  local_84 = (float)dVar19;
  local_a0 = -(float)((double)(DAT_833c80f0 * DAT_8333a044) * 0.10000000149011612 - dVar19);
  altv207_13(in_vs32,in_vs41);
  pfVar12 = (float *)(in_r0 + piVar6[1] + 0x2c70 & 0xfffffff0);
  *pfVar12 = in_register_000103b0 * in_register_000103a0;
  pfVar12[1] = in_register_000103b4 * in_register_000103a4;
  pfVar12[2] = in_register_000103b8 * in_register_000103a8;
  pfVar12[3] = in_vr59 * in_vr58;
  local_9c = local_a0;
  local_98 = local_a0;
  if (*(int *)(*(int *)(piVar6[1] + 0x426c) + 0x2ac) != 0) {
    dVar13 = (double)(float)(dVar17 * dVar20);
    dVar20 = dVar19;
    if ((dVar13 <= dVar19) && (dVar20 = dVar16, 0.6000000238418579 <= dVar13)) {
      dVar20 = (double)((float)(dVar13 - 0.6000000238418579) * 2.5000002);
    }
    dVar20 = (double)func_0x82efefa8(dVar20,uVar18);
    iVar8 = piVar6[1];
    altv207_13(in_vs32,in_vs39);
    local_ac[0] = (float)dVar20 * 0.35 + 0.05;
    altv300_21(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs43);
    local_84 = *(float *)(iVar8 + 0x2c7c);
    pfVar12 = (float *)((int)&local_90 + in_r0 & 0xfffffff0);
    *pfVar12 = in_register_00010380 * in_register_00010370;
    pfVar12[1] = in_register_00010384 * in_register_00010370;
    pfVar12[2] = in_register_00010388 * in_register_00010370;
    pfVar12[3] = in_vr56 * in_register_00010370;
    altv207_13(in_vs32,in_vs37);
    pfVar12 = (float *)((int)&local_90 + in_r0 & 0xfffffff0);
    *pfVar12 = in_register_00010340 + in_register_00010330;
    pfVar12[1] = in_register_00010344 + in_register_00010334;
    pfVar12[2] = in_register_00010348 + in_register_00010338;
    pfVar12[3] = in_vr52 + in_vr51;
    altv207_13(in_vs32,in_vs35);
    puVar4 = (undefined4 *)(in_r0 + iVar8 + 0x2c70 & 0xfffffff0);
    *puVar4 = in_register_00010310;
    puVar4[1] = in_register_00010314;
    puVar4[2] = in_register_00010318;
    puVar4[3] = in_vr49;
  }
  iVar8 = piVar6[1];
  auVar23 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar22 = vectorConvertFromSignedFixedPoint128(auVar23,1);
  altv207_13(in_vs32,in_vs43);
  fVar3 = in_register_000102e0 * in_register_000102e0 + in_register_000102e4 * in_register_000102e4
          + in_register_000102e8 * in_register_000102e8;
  auVar23 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar23 = vectorMultiplyAddFloatingPoint(in_vs32,auVar23,in_vs32);
  vectorConditionalSelect(auVar23,in_vs43,in_vs41);
  pfVar12 = (float *)((int)&local_90 + in_r0 & 0xfffffff0);
  *pfVar12 = fVar3 * auVar22._0_4_;
  pfVar12[1] = fVar3 * auVar22._4_4_;
  pfVar12[2] = fVar3 * auVar22._8_4_;
  pfVar12[3] = fVar3 * auVar22._12_4_;
  dVar20 = (double)local_90;
  local_b0 = local_90;
  if (0.8999999761581421 < dVar20) {
    local_ac[0] = (float)dVar19;
    pfVar12 = local_ac;
    if (dVar20 <= dVar19) {
      pfVar12 = &local_b0;
    }
    local_90 = (float)((double)*pfVar12 / dVar20);
    altv207_13(auVar23,in_vs43);
    local_84 = (float)dVar19;
    altv207_13(auVar23,in_vs41);
    pfVar12 = (float *)(in_r0 + iVar8 + 0x2c70 & 0xfffffff0);
    *pfVar12 = in_register_000102c0 * in_register_000102b0;
    pfVar12[1] = in_register_000102c4 * in_register_000102b4;
    pfVar12[2] = in_register_000102c8 * in_register_000102b8;
    pfVar12[3] = in_vr44 * in_vr43;
    local_8c = local_90;
    local_88 = local_90;
  }
  iVar8 = piVar6[1];
  *(undefined8 *)(iVar8 + 0x2c60) = *(undefined8 *)(iVar8 + 0x2c70);
  *(undefined8 *)(iVar8 + 0x2c68) = *(undefined8 *)(iVar8 + 0x2c78);
  *(float *)(piVar6[1] + 0x68dc) = (float)dVar19;
  if (*(int *)(piVar6[1] + 0x664) < 2) {
    dVar20 = (double)func_0x82ede238(dVar19,1);
    if ((*(int *)(piVar6[1] + 0xfe0) != 0) || (*(int *)(piVar6[1] + 0xfe4) != 0)) {
      dVar20 = (double)func_0x82ee6c60(1);
    }
    iVar8 = piVar6[1];
    *(float *)(iVar8 + 0x6900) =
         (float)((double)(*(float *)(&DAT_8333a168 + *(int *)(iVar8 + 0x664) * 4) *
                         *(float *)(iVar8 + 0x2d40)) * dVar20);
  }
  iVar8 = piVar6[1];
  if (*(int *)(*(int *)(iVar8 + 0x426c) + 0x2ac) == 0) {
LAB_82e50758:
    iVar7 = 1;
  }
  else {
    piVar6[0x54] = 0;
    iVar8 = func_0x82b99fe8(iVar8,*(undefined4 *)(*(int *)(iVar8 + 0x426c) + 0x2b4),1);
    if ((iVar8 == 0) || (iVar8 = func_0x82b985a0(piVar6[1]), iVar8 == 0)) goto LAB_82e50758;
    if (iVar7 == 0) {
LAB_82e507dc:
      iVar8 = (**(code **)(*(int *)piVar6[1] + 0x180))();
      if (iVar7 != 0) {
        if (iVar8 == 0) {
          iVar8 = *(ushort *)(iVar7 + 4) - 0xca;
        }
        else {
          iVar8 = *(ushort *)(iVar7 + 4) - 0xcb;
        }
        if ((uint)LZCOUNT(iVar8) >> 5 != 0) {
          iVar7 = 1;
          if (dVar14 < dVar16) {
            iVar7 = 0;
          }
          goto LAB_82e5075c;
        }
      }
      iVar8 = (**(code **)(*(int *)piVar6[1] + 0x180))();
      if (iVar7 == 0) goto LAB_82e50760;
      if (iVar8 == 0) {
        iVar7 = *(ushort *)(iVar7 + 4) - 0xcb;
      }
      else {
        iVar7 = *(ushort *)(iVar7 + 4) - 0xca;
      }
      if ((uint)LZCOUNT(iVar7) >> 5 == 0) goto LAB_82e50760;
      iVar7 = 1;
      if (dVar16 < dVar14) {
        iVar7 = 0;
      }
    }
    else {
      if (*(short *)(iVar7 + 4) == 200) {
        if (dVar14 < 0.0) {
          dVar14 = -dVar14;
        }
        if (1.5707963705062866 <= dVar14) goto LAB_82e50758;
        iVar7 = func_0x82ca8280((ulonglong)*(uint *)(piVar6[1] + 0x426c) + 4);
        if (iVar7 != 0) goto LAB_82e50760;
        iVar7 = func_0x82c5f528(piVar6[1]);
        if (iVar7 == 0) {
          if (((DAT_83574a08 == 0) || (iVar7 = (**(code **)(*(int *)piVar6[1] + 0xbc))(), iVar7 < 0)
              ) || (9 < iVar7)) {
            iVar7 = 0;
          }
          else {
            iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
          }
          if ((iVar7 != 0) && (iVar7 = func_0x82c5f678(), iVar7 != 0)) goto LAB_82e50744;
          iVar7 = func_0x82c5eaa8(dVar16,piVar6[1],0);
        }
        else {
LAB_82e50744:
          iVar7 = func_0x82c635a0(piVar6[1],0);
        }
        if (iVar7 != 0) goto LAB_82e50760;
        goto LAB_82e50758;
      }
      if (*(short *)(iVar7 + 4) != 0xc9) goto LAB_82e507dc;
      iVar7 = 1;
      if (dVar14 < 0.0) {
        dVar14 = -dVar14;
      }
      if (1.5707963705062866 <= dVar14) {
        iVar7 = 0;
      }
    }
  }
LAB_82e5075c:
  piVar6[0x54] = iVar7;
LAB_82e50760:
  uVar18 = (**(code **)(*piVar6 + 0xc4))(piVar6,1);
  func_0x82c8f0e8(dVar16,dVar16,piVar6[1],uVar18);
  FUN_82efd1f4();
  return;
}

