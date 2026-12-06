// rea decompile_all
// name: FUN_82c9f6c8
// address: 0x82c9f6c8
// body: available
// range: 0x82c9f6c8-0x82ca016b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

ulonglong FUN_82c9f6c8(void)

{
  int iVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float *pfVar9;
  undefined4 *puVar10;
  undefined1 auVar11 [12];
  undefined1 auVar12 [12];
  int in_r0;
  ulonglong uVar13;
  int *piVar17;
  ulonglong uVar14;
  int *piVar18;
  undefined8 uVar15;
  ulonglong uVar16;
  int iVar19;
  int iVar20;
  int iVar21;
  uint uVar22;
  uint uVar23;
  byte bVar24;
  int iVar25;
  double extraout_f1;
  double dVar26;
  undefined1 in_vs32 [16];
  undefined1 in_vs33 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar27 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar33 [16];
  undefined1 in_vr11 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar36 [16];
  float in_register_00010200;
  float in_register_00010204;
  float in_register_00010208;
  undefined4 in_register_00010240;
  undefined4 in_register_00010244;
  undefined4 in_register_00010248;
  undefined4 in_vr36;
  undefined4 in_register_00010250;
  undefined4 in_register_00010254;
  undefined4 in_register_00010258;
  undefined4 in_vr37;
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_register_00010310;
  float in_register_00010314;
  float in_register_00010318;
  undefined1 auVar37 [16];
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  undefined1 in_vr63 [16];
  ulonglong local_1e0;
  undefined4 local_1d8;
  float fStack_1d4;
  float local_1d0 [2];
  float local_1c8;
  float fStack_1c4;
  float local_1c0 [2];
  undefined8 local_1b8;
  ulonglong local_1b0;
  undefined8 local_1a8;
  undefined1 local_1a0 [8];
  float local_198;
  float fStack_194;
  ulonglong local_190;
  undefined8 local_188;
  float local_180;
  undefined8 local_178;
  float local_134;
  float local_f4;
  undefined4 local_b4;
  float local_74;
  
  uVar13 = ZEXT48(&stack0x00000000);
  piVar17 = (int *)FUN_82efc8e8();
  piVar17[0x199f] = 0;
  uVar14 = func_0x82ba4bd8();
  if ((uVar14 & 0xffffffff) == 0) {
    return uVar14;
  }
  uVar14 = (**(code **)(*piVar17 + 0x128))(piVar17);
  if ((uVar14 & 0xffffffff) == 0) {
    return uVar14;
  }
  uVar14 = func_0x82b97648(piVar17);
  if ((int)uVar14 == 0) {
    return uVar14;
  }
  if (piVar17[0x2fd] == 0) {
    return uVar14;
  }
  piVar18 = (int *)func_0x82ba4bd8(piVar17);
  uVar14 = (**(code **)(*piVar18 + 0x30))(piVar18,0x20);
  dVar26 = 0.0;
  if (extraout_f1 < 0.0) {
    return uVar14;
  }
  if ((double)(float)piVar18[0xc] < extraout_f1) {
    return uVar14;
  }
  func_0x822c1278(piVar17,(ulonglong)(uint)piVar17[0x1bb9] + 0x330);
  uVar14 = func_0x82b7ac40();
  if ((int)uVar14 == 0) {
    return uVar14;
  }
  uVar14 = func_0x82b9c870(piVar17,piVar18 + 0xcc);
  if ((uVar14 & 0xffffffff) == 0) {
    return uVar14;
  }
  uVar15 = (**(code **)(*piVar17 + 0x128))(piVar17);
  uVar16 = func_0x82d62e58(uVar15,1);
  if ((uVar16 & 0xffffffff) == 0) {
    return uVar16;
  }
  piVar18 = (int *)uVar16;
  if (*piVar18 == 0) {
    return uVar16;
  }
  if (DAT_83574a08 == 0) {
    return uVar16;
  }
  uVar16 = (**(code **)(*piVar17 + 0xbc))(piVar17);
  if ((int)uVar16 < 0) {
    return uVar16;
  }
  if (9 < (int)uVar16) {
    return uVar16;
  }
  if (*(int *)((int)((uVar16 + 0x5f & 0xffffffff) << 2) + DAT_83574a08) == 0) {
    return uVar16;
  }
  iVar19 = (**(code **)(*piVar17 + 0xbc))(piVar17);
  if ((iVar19 < 0) || (9 < iVar19)) {
    iVar19 = 0;
  }
  else {
    iVar19 = *(int *)((iVar19 + 0x5f) * 4 + DAT_83574a08);
  }
  uVar22 = 1;
  uVar23 = 1;
  uVar16 = func_0x82efa298(piVar17[0xc10]);
  if ((int)uVar16 != 0) {
    return uVar16;
  }
  bVar24 = *(byte *)((int)uVar14 + 0x24) & 0x1f;
  if (0x13 < bVar24) {
    return uVar16;
  }
  if (bVar24 < 0x12) {
    if (1 < bVar24) {
      return uVar16;
    }
    bVar24 = 4;
  }
  else {
    iVar20 = func_0x82d90f38(iVar19,piVar17);
    bVar24 = iVar20 == 0;
    iVar20 = piVar18[3];
    uVar16 = func_0x82cfa0a0(iVar20);
    uVar23 = uVar22;
    if (((int)uVar16 == 0) && (uVar16 = func_0x82cfa118(iVar20), (int)uVar16 == 0)) {
      uVar22 = *(uint *)((int)uVar14 + 0x24) >> 8 & 0xf;
      if (uVar22 == 1) {
        uVar23 = 0;
      }
      else {
        if (uVar22 != 2) goto LAB_82c9f8fc;
        uVar23 = 1;
      }
      bVar24 = bVar24 | 2;
    }
LAB_82c9f8fc:
    if (bVar24 == 0) {
      return uVar16;
    }
  }
  iVar20 = 0;
  uVar14 = func_0x82ba5760(piVar17,3);
  if ((int)uVar14 == 0) {
    uVar14 = func_0x82ba5760(piVar17,4);
    if ((int)uVar14 != 0) {
      iVar20 = piVar18[2];
      if (iVar20 == 0x44) {
        iVar21 = 9;
        iVar25 = 0xd;
        iVar20 = 0xb;
      }
      else if ((iVar20 < 0x45) || (0x46 < iVar20)) {
        iVar21 = 0xd;
        iVar25 = 0xd;
        iVar20 = 0xb;
      }
      else {
        iVar21 = 0xb;
        iVar25 = 0xd;
        iVar20 = 0xb;
      }
      goto LAB_82c9f950;
    }
    uVar14 = func_0x82ba5760(piVar17,1);
    if ((int)uVar14 == 0) {
      uVar14 = func_0x82ba5760(piVar17,2);
      if ((int)uVar14 == 0) {
        return uVar14;
      }
      iVar25 = 0x17;
      iVar21 = 0x17;
    }
    else {
      iVar25 = 0x16;
      iVar21 = 0x16;
    }
  }
  else {
    iVar20 = piVar18[2];
    if (iVar20 == 0x3d) {
      iVar21 = 8;
    }
    else if ((iVar20 < 0x3e) || (0x3f < iVar20)) {
      iVar21 = 0xc;
    }
    else {
      iVar21 = 10;
    }
    iVar25 = 0xc;
    iVar20 = 10;
LAB_82c9f950:
    if (iVar21 == 0) {
      return uVar14;
    }
    if (iVar25 == 0) {
      return uVar14;
    }
  }
  if (((bVar24 & 1) != 0) &&
     (uVar14 = (ulonglong)(uint)piVar17[0x2fd], -1 < *(int *)((iVar21 + 0x54) * 4 + piVar17[0x2fd]))
     ) {
    uVar14 = func_0x8228dcf8(uVar14,uVar13 - 0x170);
  }
  iVar19 = *(int *)(iVar19 + 0xbf4);
  if (iVar19 == 0) {
    return uVar14;
  }
  iVar21 = piVar17[0x2fd];
  if ((bVar24 & 2) == 0) {
LAB_82c9ff84:
    local_1e0 = uVar14;
    if ((bVar24 & 4) != 0) {
      iVar20 = *(int *)(iVar19 + 0x16c);
      iVar25 = *(int *)((iVar25 + 0x54) * 4 + iVar21);
      if (((-1 < *(int *)(iVar21 + 0x158)) && (-1 < iVar20)) && (-1 < iVar25)) {
        func_0x8228dcf8(iVar21,uVar13 - 0x130);
        func_0x8228dcf8(iVar21,uVar13 - 0x170,iVar25);
        func_0x8228dcf8(iVar19,uVar13 - 0xf0,iVar20);
        altv207_13(in_vs32,in_vs43);
        altv207_13(in_vs32,in_vs42);
        local_1e0 = uVar13 - 400;
        altv207_13(in_vs32,in_vs38);
        pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
        *pfVar9 = in_register_000103b0 - in_vr63._0_4_;
        pfVar9[1] = in_register_000103b4 - in_vr63._4_4_;
        pfVar9[2] = in_register_000103b8 - in_vr63._8_4_;
        pfVar9[3] = in_vr59 - in_vr63._12_4_;
        altv207_13(in_vs32,in_vs40);
        puVar10 = (undefined4 *)((int)&local_190 + in_r0 & 0xfffffff0);
        *puVar10 = in_register_00010370;
        puVar10[1] = in_register_00010374;
        puVar10[2] = in_register_00010378;
        puVar10[3] = in_vr55;
        uVar15 = *(undefined8 *)local_1e0;
        pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
        *pfVar9 = in_register_00010390 - in_vr63._0_4_;
        pfVar9[1] = in_register_00010394 - in_vr63._4_4_;
        pfVar9[2] = in_register_00010398 - in_vr63._8_4_;
        pfVar9[3] = in_vr57 - in_vr63._12_4_;
        local_1c0[0] = (float)((ulonglong)uVar15 >> 0x20);
        altv207_13(in_vs32,in_vs37);
        puVar10 = (undefined4 *)((int)&local_190 + in_r0 & 0xfffffff0);
        *puVar10 = in_register_00010360;
        puVar10[1] = in_register_00010364;
        puVar10[2] = in_register_00010368;
        puVar10[3] = in_vr54;
        if (((double)(local_188._0_4_ + local_1c0[0]) != dVar26) &&
           ((double)(local_188._0_4_ + local_190._0_4_) != dVar26)) {
          auVar37 = vectorSplatImmediateSignedWord128(1);
          vectorSplatImmediateSignedWord128(0);
          vectorConvertFromSignedFixedPoint128(auVar37,1);
          altv207_13(in_vs32,in_vs43);
          fVar6 = in_register_000103e0 * in_register_000103e0 +
                  in_register_000103e4 * in_register_000103e4 +
                  in_register_000103e8 * in_register_000103e8;
          altv207_13(in_vs32,in_vs42);
          auVar27 = vectorNegativeMultiplySubtractFloatingPoint(in_vs38,in_vs39,in_vs32);
          auVar37 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs41,in_vs32);
          vectorMultiplyAddFloatingPoint(in_vs44,auVar27,in_vs44);
          auVar37 = vectorMultiplyAddFloatingPoint(in_vs45,auVar37,in_vs45);
          vectorConditionalSelect(in_vs45,in_vs42,in_vs36);
          vectorConditionalSelect(auVar37,in_vs43,in_vs37);
          pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
          *pfVar9 = 1.0 / SQRT(fVar6);
          pfVar9[1] = 1.0 / SQRT(fVar6);
          pfVar9[2] = 1.0 / SQRT(fVar6);
          pfVar9[3] = 1.0 / SQRT(fVar6);
          pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
          *pfVar9 = in_register_000103e0 * (1.0 / SQRT(fVar6));
          pfVar9[1] = in_register_000103e4 * (1.0 / SQRT(fVar6));
          pfVar9[2] = in_register_000103e8 * (1.0 / SQRT(fVar6));
          pfVar9[3] = in_vr62 * (1.0 / SQRT(fVar6));
          altv207_13(auVar37,in_vs39);
          altv207_13(auVar37,in_vs38);
          fVar6 = in_register_00010300 * in_register_00010310 +
                  in_register_00010304 * in_register_00010314 +
                  in_register_00010308 * in_register_00010318;
          pfVar9 = (float *)((int)&local_190 + in_r0 & 0xfffffff0);
          *pfVar9 = fVar6;
          pfVar9[1] = fVar6;
          pfVar9[2] = fVar6;
          pfVar9[3] = fVar6;
          if (local_190._0_4_ <= -0.25881904) goto LAB_82c9fd6c;
        }
      }
    }
    piVar17[0x199f] = 0;
  }
  else {
    uVar14 = (**(code **)(*piVar17 + 0x17c))(piVar17);
    if ((int)uVar14 != 0) {
      uVar23 = (uint)LZCOUNT(uVar23) >> 5;
    }
    iVar1 = *(int *)(iVar19 + 0x16c);
    iVar20 = *(int *)((iVar20 + 0x54) * 4 + iVar21);
    iVar2 = *(int *)((iVar25 + 0x54) * 4 + iVar21);
    if ((((*(int *)(iVar21 + 0x158) < 0) || (iVar1 < 0)) || (iVar2 < 0)) || (iVar20 < 0))
    goto LAB_82c9ff84;
    func_0x8228dcf8(iVar21,uVar13 - 0x130);
    func_0x8228dcf8(iVar21,uVar13 - 0xf0,iVar2);
    func_0x8228dcf8(iVar21,uVar13 - 0xb0,iVar20);
    func_0x8228dcf8(iVar19,uVar13 - 0x170,iVar1);
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    auVar37._8_8_ = in_vr63._8_8_;
    auVar37._4_4_ = in_register_000103a4 - in_register_000103b4;
    auVar37._0_4_ = in_register_000103a0 - in_register_000103b0;
    in_vr63._0_8_ = auVar37._0_8_;
    in_vr63._8_4_ = in_register_000103a8 - in_register_000103b8;
    in_vr63._12_4_ = in_vr58 - in_vr59;
    *(undefined1 (*) [16])((uint)(local_1a0 + in_r0) & 0xfffffff0) = in_vr63;
    fStack_194 = local_74;
    altv207_13(in_vs32,in_vs39);
    in_register_000103e0 = in_register_00010390 - in_register_000103b0;
    in_register_000103e4 = in_register_00010394 - in_register_000103b4;
    in_register_000103e8 = in_register_00010398 - in_register_000103b8;
    in_vr62 = in_vr57 - in_vr59;
    altv207_13(in_vs32,in_vs36);
    fVar6 = in_register_00010380 - in_register_000103b0;
    fVar7 = in_register_00010384 - in_register_000103b4;
    fVar8 = in_register_00010388 - in_register_000103b8;
    pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
    *pfVar9 = fVar6;
    pfVar9[1] = fVar7;
    pfVar9[2] = fVar8;
    pfVar9[3] = in_vr56 - in_vr59;
    _local_1d8 = CONCAT44(local_1d8,local_f4);
    pfVar9 = (float *)((int)local_1c0 + in_r0 & 0xfffffff0);
    *pfVar9 = in_register_000103e0;
    pfVar9[1] = in_register_000103e4;
    pfVar9[2] = in_register_000103e8;
    pfVar9[3] = in_vr62;
    altv207_13(in_vs32,in_vs37);
    pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
    *pfVar9 = in_register_000103c0;
    pfVar9[1] = in_register_000103c4;
    pfVar9[2] = in_register_000103c8;
    pfVar9[3] = in_vr60;
    altv207_13(in_vs32,in_vs41);
    local_1b8 = CONCAT44(local_1c8,fStack_1c4);
    altv207_13(in_vs32,in_vs43);
    puVar10 = (undefined4 *)((int)&local_1b0 + in_r0 & 0xfffffff0);
    *puVar10 = in_register_00010360;
    puVar10[1] = in_register_00010364;
    puVar10[2] = in_register_00010368;
    puVar10[3] = in_vr54;
    puVar10 = (undefined4 *)((int)local_1d0 + in_r0 & 0xfffffff0);
    *puVar10 = in_register_00010370;
    puVar10[1] = in_register_00010374;
    puVar10[2] = in_register_00010378;
    puVar10[3] = in_vr55;
    local_178 = local_1a8;
    uVar14 = local_1b0;
    if ((((double)(local_1c8 + local_1d0[0]) == dVar26) ||
        (local_178._0_4_ = (float)((ulonglong)local_1a8 >> 0x20),
        fVar3 = local_178._0_4_ + (float)(local_1b0 >> 0x20), (double)fVar3 == dVar26)) ||
       ((double)(local_1c8 + local_1d0[0]) == dVar26)) goto LAB_82c9ff84;
    auVar37 = vectorSplatImmediateSignedWord128(1);
    in_vr63 = vectorSplatImmediateSignedWord128(0);
    auVar33 = vectorConvertFromSignedFixedPoint128(auVar37,1);
    auVar31 = altv207_13(in_vs32,in_vs43);
    fVar3 = in_register_000103e0 * in_register_000103e0 +
            in_register_000103e4 * in_register_000103e4 +
            in_register_000103e8 * in_register_000103e8;
    auVar30 = altv207_13(in_vs32,in_vs42);
    auVar29 = altv207_13(in_vs32,in_vs41);
    fVar4 = fVar6 * fVar6 + fVar7 * fVar7 + fVar8 * fVar8;
    fVar5 = in_register_000103c0 * in_register_000103c0 +
            in_register_000103c4 * in_register_000103c4 +
            in_register_000103c8 * in_register_000103c8;
    altv207_13(in_vs32,in_vs37);
    auVar34._0_4_ = 1.0 / SQRT(fVar5);
    auVar34._8_8_ = in_vr11._8_8_;
    auVar34._4_4_ = 1.0 / SQRT(fVar5);
    auVar11._0_8_ = auVar34._0_8_;
    auVar11._8_4_ = 1.0 / SQRT(fVar5);
    auVar35._8_8_ = auVar11._4_8_ << 0x20;
    auVar32 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,in_vs41,in_vs32);
    auVar37 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs39,in_vs32);
    in_vs41 = vectorNegativeMultiplySubtractFloatingPoint(in_vs38,in_vs37,in_vs32);
    auVar28 = vectorMultiplyAddFloatingPoint(in_vs45,auVar32,in_vs45);
    auVar27 = vectorMultiplyAddFloatingPoint(in_vs44,auVar37,in_vs44);
    auVar37 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs41,in_vs43);
    auVar35._4_4_ = in_register_000103c4 * auVar34._4_4_;
    auVar35._0_4_ = in_register_000103c0 * auVar34._0_4_;
    auVar12._0_8_ = auVar35._0_8_;
    auVar12._8_4_ = in_register_000103c8 * (1.0 / SQRT(fVar5));
    auVar36._8_8_ = auVar12._4_8_ << 0x20;
    in_vs42 = vectorConditionalSelect(auVar28,in_vs36,auVar31);
    auVar28 = vectorConditionalSelect(auVar27,in_vs35,auVar30);
    auVar27 = vectorConditionalSelect(auVar37,in_vs34,auVar29);
    pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
    *pfVar9 = fVar3 * auVar33._0_4_;
    pfVar9[1] = fVar3 * auVar33._4_4_;
    pfVar9[2] = fVar3 * auVar33._8_4_;
    pfVar9[3] = fVar3 * auVar33._12_4_;
    altv207_13(in_vs32,in_vs38);
    pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
    *pfVar9 = fVar6 * (1.0 / SQRT(fVar4));
    pfVar9[1] = fVar7 * (1.0 / SQRT(fVar4));
    pfVar9[2] = fVar8 * (1.0 / SQRT(fVar4));
    pfVar9[3] = (in_vr56 - in_vr59) * (1.0 / SQRT(fVar4));
    pfVar9 = (float *)((uint)(local_1a0 + in_r0) & 0xfffffff0);
    *pfVar9 = in_register_000103e0 * (1.0 / SQRT(fVar3));
    pfVar9[1] = in_register_000103e4 * (1.0 / SQRT(fVar3));
    pfVar9[2] = in_register_000103e8 * (1.0 / SQRT(fVar3));
    pfVar9[3] = in_vr62 * (1.0 / SQRT(fVar3));
    fStack_194 = (float)dVar26;
    fStack_1c4 = (float)dVar26;
    in_vs44 = vectorNegativeMultiplySubtractFloatingPoint(auVar28,in_vs33,auVar27);
    pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
    *pfVar9 = in_register_000103e8 * in_register_00010314;
    pfVar9[1] = in_vr62 * in_register_00010310;
    pfVar9[2] = in_vr62 * in_register_00010314;
    pfVar9[3] = in_register_000103e4 * in_register_00010318;
    _local_1d8 = CONCAT44(local_1d8,0x3f800000);
    altv207_13(in_vs32,in_vs41);
    pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
    *pfVar9 = in_register_000103e0;
    pfVar9[1] = in_register_000103e4;
    pfVar9[2] = in_register_000103e8;
    pfVar9[3] = in_vr62;
    if (uVar23 == 0) {
      altv207_13(in_vs32,in_vs42);
      in_register_000103e0 = in_register_000103e0 * in_register_000102e0;
      in_register_000103e4 = in_register_000103e4 * in_register_000102e4;
      in_register_000103e8 = in_register_000103e8 * in_register_000102e8;
      in_vr62 = in_vr62 * in_vr46;
    }
    else {
      altv207_13(in_vs32,auVar37);
    }
    in_vs45 = altv207_13(in_vs32,auVar37);
    fVar6 = in_register_000102d0 * in_register_000103e0 +
            in_register_000102d4 * in_register_000103e4 +
            in_register_000102d8 * in_register_000103e8;
    pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
    *pfVar9 = fVar6;
    pfVar9[1] = fVar6;
    pfVar9[2] = fVar6;
    pfVar9[3] = fVar6;
    if (dVar26 < (double)local_1e0._0_4_) {
      in_vs43 = altv207_13(in_vs32,auVar37);
      fVar6 = in_register_000102b0 * in_register_000103e0 +
              in_register_000102b4 * in_register_000103e4 +
              in_register_000102b8 * in_register_000103e8;
      pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
      *pfVar9 = fVar6;
      pfVar9[1] = fVar6;
      pfVar9[2] = fVar6;
      pfVar9[3] = fVar6;
      uVar14 = local_1e0;
      in_register_00010300 = in_register_00010314;
      in_register_00010304 = in_register_00010310;
      in_register_00010308 = in_register_00010314;
      if ((double)local_1d0[0] <= dVar26) {
        pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
        *pfVar9 = in_register_00010380 - in_register_000103a0;
        pfVar9[1] = in_register_00010384 - in_register_000103a4;
        pfVar9[2] = in_register_00010388 - in_register_000103a8;
        pfVar9[3] = in_vr56 - in_vr58;
        fStack_1c4 = local_f4;
        pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
        *pfVar9 = in_register_00010390 - in_register_000103a0;
        pfVar9[1] = in_register_00010394 - in_register_000103a4;
        pfVar9[2] = in_register_00010398 - in_register_000103a8;
        pfVar9[3] = in_vr57 - in_vr58;
        _local_1d8 = CONCAT44(local_1d8,local_b4);
        pfVar9 = (float *)((uint)(local_1a0 + in_r0) & 0xfffffff0);
        *pfVar9 = in_register_000103b0 - in_register_000103a0;
        pfVar9[1] = in_register_000103b4 - in_register_000103a4;
        pfVar9[2] = in_register_000103b8 - in_register_000103a8;
        pfVar9[3] = in_vr59 - in_vr58;
        fStack_194 = local_134;
        in_vs38 = altv207_13(in_vs32,in_vs40);
        puVar10 = (undefined4 *)((uint)(local_1a0 + in_r0) & 0xfffffff0);
        *puVar10 = in_register_00010260;
        puVar10[1] = in_register_00010264;
        puVar10[2] = in_register_00010268;
        puVar10[3] = in_vr38;
        in_vs37 = altv207_13(in_vs32,in_vs42);
        local_178 = CONCAT44(local_198,local_134);
        puVar10 = (undefined4 *)((uint)(local_1a0 + in_r0) & 0xfffffff0);
        *puVar10 = in_register_00010250;
        puVar10[1] = in_register_00010254;
        puVar10[2] = in_register_00010258;
        puVar10[3] = in_vr37;
        in_vs36 = altv207_13(in_vs32,in_vs43);
        puVar10 = (undefined4 *)((int)&local_190 + in_r0 & 0xfffffff0);
        *puVar10 = in_register_00010240;
        puVar10[1] = in_register_00010244;
        puVar10[2] = in_register_00010248;
        puVar10[3] = in_vr36;
        local_180 = local_1a0._0_4_;
        local_1b8 = local_188;
        uVar14 = local_190;
        if ((((double)(local_198 + local_180) != dVar26) &&
            (local_1b8._0_4_ = (float)((ulonglong)local_188 >> 0x20),
            fVar6 = local_1b8._0_4_ + local_190._0_4_, (double)fVar6 != dVar26)) &&
           ((double)(local_198 + local_180) != dVar26)) {
          auVar28 = altv207_13(in_vs32,in_vs43);
          fVar6 = in_register_000103e0 * in_register_000103e0 +
                  in_register_000103e4 * in_register_000103e4 +
                  in_register_000103e8 * in_register_000103e8;
          altv207_13(in_vs32,in_vs42);
          altv207_13(in_vs32,in_vs41);
          fVar7 = in_register_000103c0 * in_register_000103c0 +
                  in_register_000103c4 * in_register_000103c4 +
                  in_register_000103c8 * in_register_000103c8;
          uVar14 = uVar13 - 0x1e0;
          auVar36._0_4_ = 1.0 / SQRT(fVar7);
          auVar36._4_4_ = 1.0 / SQRT(fVar7);
          auVar29._0_8_ = auVar36._0_8_;
          auVar29._8_4_ = 1.0 / SQRT(fVar7);
          auVar29._12_4_ = 1.0 / SQRT(fVar7);
          auVar27 = vectorNegativeMultiplySubtractFloatingPoint(in_vs39,in_vs38,in_vs32);
          in_vs38 = vectorNegativeMultiplySubtractFloatingPoint(in_vs37,in_vs36,in_vs32);
          auVar37 = vectorNegativeMultiplySubtractFloatingPoint(in_vs35,in_vs34,in_vs32);
          in_vs39 = vectorMultiplyAddFloatingPoint(in_vs45,auVar27,in_vs45);
          auVar27 = vectorMultiplyAddFloatingPoint(in_vs43,in_vs38,in_vs43);
          auVar37 = vectorMultiplyAddFloatingPoint(in_vs44,auVar37,in_vs44);
          in_vs43 = vectorConditionalSelect(in_vs44,in_vs40,auVar28);
          in_vs44 = vectorConditionalSelect(auVar27,in_vs41,auVar32);
          pfVar9 = (float *)((int)&local_1e0 + in_r0 & 0xfffffff0);
          *pfVar9 = in_register_000103e0 * fVar6 * auVar33._0_4_;
          pfVar9[1] = in_register_000103e4 * fVar6 * auVar33._4_4_;
          pfVar9[2] = in_register_000103e8 * fVar6 * auVar33._8_4_;
          pfVar9[3] = in_vr62 * fVar6 * auVar33._12_4_;
          in_vs45 = vectorConditionalSelect(auVar37,in_vs42,in_vs33);
          _local_1d8 = CONCAT44(local_1d8,(float)dVar26);
          *(undefined1 (*) [16])((int)local_1d0 + in_r0 & 0xfffffff0) = auVar29;
          in_vs32 = altv207_13(auVar37,in_vs39);
          pfVar9 = (float *)((int)local_1d0 + in_r0 & 0xfffffff0);
          *pfVar9 = in_register_000103c0 * (1.0 / SQRT(fVar6));
          pfVar9[1] = in_register_000103c4 * (1.0 / SQRT(fVar6));
          pfVar9[2] = in_register_000103c8 * (1.0 / SQRT(fVar6));
          pfVar9[3] = in_vr60 * (1.0 / SQRT(fVar6));
          fStack_1c4 = (float)dVar26;
          altv207_13(in_vs32,in_vs37);
          altv207_13(in_vs32,in_vs35);
          fVar6 = in_vr63._0_4_ * in_register_00010200 + in_vr63._4_4_ * in_register_00010204 +
                  in_vr63._8_4_ * in_register_00010208;
          fVar7 = in_vr63._0_4_ * in_register_000103e0 + in_vr63._4_4_ * in_register_000103e4 +
                  in_vr63._8_4_ * in_register_000103e8;
          pfVar9 = (float *)((int)&local_190 + in_r0 & 0xfffffff0);
          *pfVar9 = fVar7;
          pfVar9[1] = fVar7;
          pfVar9[2] = fVar7;
          pfVar9[3] = fVar7;
          pfVar9 = (float *)((int)&local_190 + in_r0 & 0xfffffff0);
          *pfVar9 = fVar6;
          pfVar9[1] = fVar6;
          pfVar9[2] = fVar6;
          pfVar9[3] = fVar6;
        }
      }
      goto LAB_82c9ff84;
    }
LAB_82c9fd6c:
    piVar17[0x199f] = 1;
  }
  return local_1e0;
}

