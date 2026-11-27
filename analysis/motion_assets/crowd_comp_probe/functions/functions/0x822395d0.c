// rea decompile_all
// name: FUN_822395d0
// address: 0x822395d0
// body: available
// range: 0x822395d0-0x82239847 inclusive
// range: 0x8223987c-0x82239e23 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822395d0(void)

{
  undefined *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined4 *puVar5;
  float *pfVar6;
  ulonglong in_r0;
  int *piVar7;
  undefined8 uVar8;
  uint uVar9;
  int iVar10;
  longlong lVar11;
  int *piVar12;
  int *piVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs53 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar28 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar29 [16];
  float in_register_00010210;
  float in_register_00010214;
  float in_register_00010218;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  float in_register_00010310;
  float in_register_00010314;
  float in_register_00010318;
  float in_vr49;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  undefined1 in_vr59 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  float local_190 [3];
  float local_184;
  undefined1 auStack_180 [64];
  undefined auStack_140 [12];
  float local_134;
  undefined1 auStack_130 [48];
  undefined8 local_100;
  undefined8 local_f8;
  float local_f0 [60];
  
  FUN_82efc8e4();
  piVar7 = (int *)FUN_82efd194();
  piVar13 = piVar7 + 0x350;
  dVar26 = 3.1415927410125732;
  lVar11 = 0xf;
  dVar22 = 0.0;
  dVar24 = 1.0;
  do {
    if (-1 < piVar13[0x11]) {
      in_vr50 = in_vr57;
      in_register_000102e8 = in_register_00010398;
      in_register_000102f8 = in_register_00010394;
      in_register_00010308 = in_register_00010390;
      (**(code **)(*(int *)*piVar7 + 4))();
      in_vs63 = altv207_13(in_vs32,in_vs35);
      in_vs62 = altv207_13(in_vs35,in_vs58);
      auVar28 = altv207_13(in_vs35,in_vs56);
      altv207_13(in_vs35,in_vs59);
      puVar5 = (undefined4 *)((uint)(piVar13 + -4) & 0xfffffff0);
      *puVar5 = in_register_000103e0;
      puVar5[1] = in_register_000103e4;
      puVar5[2] = in_register_000103e8;
      puVar5[3] = in_vr62;
      pfVar6 = (float *)((int)in_r0 + (int)(piVar13 + -8) & 0xfffffff0);
      *pfVar6 = in_register_000103f0;
      pfVar6[1] = in_register_000103f4;
      pfVar6[2] = in_register_000103f8;
      pfVar6[3] = in_vr63;
      puVar5 = (undefined4 *)((int)in_r0 + (int)piVar13 & 0xfffffff0);
      *puVar5 = in_register_000103d0;
      puVar5[1] = in_register_000103d4;
      puVar5[2] = in_register_000103d8;
      puVar5[3] = in_vr61;
      puVar5 = (undefined4 *)((uint)(piVar13 + 4) & 0xfffffff0);
      *puVar5 = in_register_000103c0;
      puVar5[1] = in_register_000103c4;
      puVar5[2] = in_register_000103c8;
      puVar5[3] = in_vr60;
      in_register_00010304 = in_register_00010350;
      in_register_000102f4 = in_register_00010354;
      in_register_000102e4 = in_register_00010358;
      in_register_00010318 = in_vr53;
      in_vr48 = in_register_00010360;
      in_vr47 = in_register_00010364;
      in_vr46 = in_register_00010368;
      in_vr49 = in_vr54;
      in_register_00010300 = in_register_00010380;
      in_register_000102f0 = in_register_00010384;
      in_register_000102e0 = in_register_00010388;
      in_register_00010328 = in_vr56;
      func_0x8279ed50(piVar13 + -8,piVar13 + 8);
      piVar13[0xc] = (int)(float)dVar24;
      piVar13[0xd] = (int)(float)dVar22;
      in_vr59 = vectorSplatImmediateSignedWord128(1);
      piVar13[0xe] = (int)(float)dVar22;
      vectorSplatImmediateSignedWord128(0);
      piVar13[0xf] = (int)(float)dVar22;
      altv207_13(in_vs62,in_vs59);
      in_vs53 = altv207_13(in_vs62,in_vs58);
      auVar29 = vectorConvertFromSignedFixedPoint128(in_vr59,1);
      in_vs55 = altv207_13(in_vs63,in_vs59);
      altv207_13(in_vs62,in_vs56);
      in_vs56 = altv207_13(in_vs32,in_vs62);
      fVar2 = in_register_00010370 * in_register_00010300 +
              in_register_00010374 * in_register_00010304 +
              in_register_00010378 * in_register_00010308 + in_vr55 * in_vr48;
      fVar3 = in_register_00010370 * in_register_000102f0 +
              in_register_00010374 * in_register_000102f4 +
              in_register_00010378 * in_register_000102f8 + in_vr55 * in_vr47;
      fVar4 = in_register_00010370 * in_register_000102e0 +
              in_register_00010374 * in_register_000102e4 +
              in_register_00010378 * in_register_000102e8 + in_vr55 * in_vr46;
      pfVar6 = (float *)((uint)(piVar13 + 0xc) & 0xfffffff0);
      *pfVar6 = fVar2;
      pfVar6[1] = fVar3;
      pfVar6[2] = fVar4;
      pfVar6[3] = in_register_00010370 * in_register_00010328 +
                  in_register_00010374 * in_register_00010318 + in_register_00010378 * in_vr50 +
                  in_vr55 * in_vr49;
      fVar2 = fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      pfVar6 = (float *)((int)&local_1b0 + (int)in_r0 & 0xfffffff0);
      *pfVar6 = fVar2 * auVar29._0_4_;
      pfVar6[1] = fVar2 * auVar29._4_4_;
      pfVar6[2] = fVar2 * auVar29._8_4_;
      pfVar6[3] = fVar2 * auVar29._12_4_;
      local_1a8 = CONCAT44(local_1a8._0_4_,(float)dVar22);
      in_vs35 = altv207_13(in_vs32,in_vs40);
      pfVar6 = (float *)((uint)(piVar13 + 0xc) & 0xfffffff0);
      *pfVar6 = in_register_00010230;
      pfVar6[1] = in_register_00010234;
      pfVar6[2] = in_register_00010238;
      pfVar6[3] = in_vr35;
      altv207_13(in_vs63,auVar28);
      fVar2 = in_register_00010210 * in_register_00010230 +
              in_register_00010214 * in_register_00010234 +
              in_register_00010218 * in_register_00010238;
      pfVar6 = (float *)((int)local_190 + (int)in_r0 & 0xfffffff0);
      *pfVar6 = fVar2;
      pfVar6[1] = fVar2;
      pfVar6[2] = fVar2;
      pfVar6[3] = fVar2;
      in_register_00010310 = in_register_000102e4;
      in_register_00010314 = in_vr46;
      in_register_00010320 = in_register_000102e0;
      in_register_00010324 = in_register_000102e8;
      in_register_00010330 = in_register_00010300;
      in_register_00010334 = in_register_00010308;
      in_register_00010338 = in_register_000102f0;
      in_vr51 = in_register_000102f8;
      in_register_00010340 = in_register_00010304;
      in_register_00010344 = in_vr48;
      in_register_00010348 = in_register_000102f4;
      in_vr52 = in_vr47;
      in_register_00010350 = in_register_00010304;
      in_register_00010354 = in_register_000102f4;
      in_register_00010358 = in_register_000102e4;
      in_vr53 = in_register_00010318;
      in_register_00010360 = in_vr48;
      in_register_00010364 = in_vr47;
      in_register_00010368 = in_vr46;
      in_vr54 = in_vr49;
      in_register_00010380 = in_register_00010300;
      in_register_00010384 = in_register_000102f0;
      in_register_00010388 = in_register_000102e0;
      in_vr56 = in_register_00010328;
      in_vr57 = in_vr50;
      in_register_00010398 = in_register_000102e8;
      in_register_00010394 = in_register_000102f8;
      in_register_00010390 = in_register_00010308;
      if (ABS((double)local_190[0]) < dVar24) {
        dVar16 = (double)FUN_82efd428();
        dVar16 = (double)(float)dVar16;
      }
      else {
        dVar16 = dVar26;
        if (dVar22 < (double)local_190[0]) {
          dVar16 = dVar22;
        }
      }
      piVar13[0x10] = (int)(float)dVar16;
    }
    lVar11 = lVar11 + -1;
    piVar13 = piVar13 + 0x34;
  } while (lVar11 != 0);
  dVar16 = 0.31830987334251404;
  dVar17 = 2.0;
  dVar18 = 3.0;
  dVar21 = 0.6366197466850281;
  dVar23 = 1.5707963705062866;
  piVar13 = piVar7 + 0x14;
  dVar20 = -1.5707963705062866;
  lVar11 = 0x1d;
  dVar25 = -3.1415927410125732;
  dVar27 = 6.2831854820251465;
  dVar19 = 0.5;
  do {
    if (piVar13[9] < 0) goto LAB_82239e08;
    iVar10 = piVar13[0xb];
    local_1b0 = *(undefined8 *)(piVar7 + (iVar10 + 0x10) * 0x34);
    uVar9 = piVar13[8] - 1;
    local_1c0 = *(ulonglong *)(piVar7 + iVar10 * 0x34 + 0x358);
    uVar8 = *(undefined8 *)(piVar7 + iVar10 * 0x34 + 0x35a);
    local_1a8 = *(undefined8 *)(piVar7 + (iVar10 + 0x10) * 0x34 + 2);
    if (0xc < uVar9) goto switchD_82239844_caseD_b;
    puVar1 = (&switchD_82239844::switchdataD_82239848)[uVar9];
    in_r0 = ZEXT48(puVar1);
    local_1b8._0_4_ = (float)((ulonglong)uVar8 >> 0x20);
    local_1b8._4_4_ = (undefined4)uVar8;
    local_1b8 = uVar8;
    switch(piVar13[8]) {
    default:
      func_0x8279e918(auStack_180,piVar7 + iVar10 * 0x34 + 0x330);
      func_0x82238ba0(auStack_180,piVar7 + iVar10 * 0x34 + 0x348);
      func_0x8279ef80(auStack_180,&local_1c0);
      dVar14 = (double)func_0x827a47f8((double)(local_1c0._0_4_ + local_1b8._0_4_));
      dVar14 = (double)(float)(dVar14 * dVar19);
      if (piVar7[iVar10 * 0x34 + 0x361] < piVar13[9]) {
        func_0x8279e318((double)local_1c0._0_4_,auStack_180);
        func_0x8279e7c8((double)local_1c0._4_4_,auStack_180,auStack_180);
        func_0x827a47f8((double)(float)(dVar14 - (double)local_1c0._0_4_));
        func_0x8279e728(auStack_180,auStack_180);
        func_0x82221ea8(auStack_130,piVar7 + iVar10 * 0x34 + 0x330,auStack_180);
        local_100 = *(undefined8 *)(piVar7 + iVar10 * 0x34 + 0x354);
        local_f8 = *(undefined8 *)(piVar7 + iVar10 * 0x34 + 0x356);
        func_0x82239000(*piVar7,auStack_130,piVar13[10]);
        func_0x8279ec00(auStack_130,piVar13 + -0xc);
        func_0x8279e318(dVar14,auStack_180);
        func_0x82221ea8(piVar13 + -8,auStack_180,auStack_130);
      }
      else {
        func_0x8279e318(-dVar14,auStack_180);
        func_0x82221ea8(auStack_130,auStack_180,piVar7 + iVar10 * 0x34 + 0x348);
        local_100 = *(undefined8 *)(piVar7 + iVar10 * 0x34 + 0x354);
        local_f8 = *(undefined8 *)(piVar7 + iVar10 * 0x34 + 0x356);
        func_0x82239000(*piVar7,auStack_130,piVar13[10]);
        func_0x8279ec00(auStack_130,piVar13 + -0xc);
        func_0x8279e318(dVar14,auStack_180);
        func_0x82221ea8(piVar13 + -8,auStack_130,auStack_180);
      }
      break;
    case 5:
      altv207_13(in_vs62,in_vs51);
      in_vs62 = altv207_13(in_vs62,in_vs52);
      altv207_13(in_vs62,in_vs53);
      auVar28 = vectorSplatImmediateSignedWord128(1);
      vectorSplatImmediateSignedWord128(0);
      auVar28 = vectorConvertFromSignedFixedPoint128(auVar28,1);
      in_vs44 = vectorNegativeMultiplySubtractFloatingPoint(in_vs32,in_vs45,in_vs44);
      pfVar6 = (float *)((uint)(auStack_140 + (int)puVar1) & 0xfffffff0);
      *pfVar6 = in_register_000103e8 * in_vr63;
      pfVar6[1] = in_vr62 * in_vr63;
      pfVar6[2] = in_vr62 * in_register_000103f4;
      pfVar6[3] = in_register_000103e4 * in_register_000103f8;
      local_134 = (float)dVar24;
      in_vs63 = altv207_13(in_vs32,in_vs42);
      fVar2 = in_register_000103f0 * in_register_000103f0 +
              in_register_000103f4 * in_register_000103f4 +
              in_register_000103f8 * in_register_000103f8;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      pfVar6 = (float *)((uint)((int)local_190 + (int)puVar1) & 0xfffffff0);
      *pfVar6 = fVar2 * auVar28._0_4_;
      pfVar6[1] = fVar2 * auVar28._4_4_;
      pfVar6[2] = fVar2 * auVar28._8_4_;
      pfVar6[3] = fVar2 * auVar28._12_4_;
      local_184 = (float)dVar22;
      in_vs55 = altv207_13(in_vs32,in_vs40);
      fVar2 = in_register_00010370 * in_vr59._0_4_ + in_register_00010374 * in_vr59._4_4_ +
              in_register_00010378 * in_vr59._8_4_;
      pfVar6 = (float *)((uint)((int)local_f0 + (int)puVar1) & 0xfffffff0);
      *pfVar6 = fVar2;
      pfVar6[1] = fVar2;
      pfVar6[2] = fVar2;
      pfVar6[3] = fVar2;
      dVar15 = (double)func_0x824bf0d0((double)local_f0[0],piVar7 + iVar10 * 0x34 + 0x358);
      dVar14 = dVar22;
      if (dVar22 <= dVar15) {
        if (dVar23 <= dVar15) {
          dVar14 = (double)(float)(dVar15 - dVar23);
        }
      }
      else if (dVar20 <= dVar15) {
        dVar14 = (double)(float)(dVar15 + dVar23);
      }
      dVar15 = (double)(float)(dVar14 * dVar21);
      if (dVar24 < (double)(float)(dVar14 * dVar21)) {
        dVar15 = dVar24;
      }
      func_0x8279e518((double)(float)(dVar15 * dVar23),auStack_180);
      func_0x8279e8b0(dVar24,(double)(float)(dVar15 * dVar18 + dVar24),dVar24,auStack_180,
                      auStack_180);
      piVar12 = piVar13 + -8;
      func_0x8279ec00(piVar12,piVar13 + -0xc);
      func_0x82221ea8(piVar12,piVar12,auStack_180);
      break;
    case 6:
      dVar14 = (double)((float)piVar7[iVar10 * 0x34 + 0x360] + (float)piVar13[-0xb]);
      if (dVar14 <= dVar26) {
LAB_822399fc:
        if (dVar14 < dVar25) {
          dVar14 = (double)(float)(dVar14 + dVar27);
        }
      }
      else {
        dVar14 = (double)(float)(dVar14 - dVar27);
      }
      goto LAB_82239a08;
    case 7:
      dVar14 = (double)((float)piVar13[-0xb] - (float)piVar7[iVar10 * 0x34 + 0x360]);
      if (dVar14 <= dVar26) goto LAB_822399fc;
      dVar14 = (double)(float)(dVar14 - dVar27);
      goto LAB_82239a08;
    case 8:
      if (((double)local_1b8._0_4_ <= dVar20) || (dVar23 <= (double)local_1b8._0_4_)) {
        dVar14 = (double)(local_1c0._4_4_ - local_1b0._4_4_);
        if (dVar14 <= dVar26) {
          if (dVar14 < dVar25) {
            dVar14 = (double)(float)(dVar14 + dVar27);
          }
        }
        else {
          dVar14 = (double)(float)(dVar14 - dVar27);
        }
        dVar14 = (double)(float)(-dVar14 - dVar26);
      }
      else {
        dVar14 = (double)(local_1c0._4_4_ - local_1b0._4_4_);
        if (dVar14 <= dVar26) {
          if (dVar14 < dVar25) {
            dVar14 = (double)(float)(dVar14 + dVar27);
          }
        }
        else {
          dVar14 = (double)(float)(dVar14 - dVar27);
        }
      }
      dVar14 = (double)(float)((double)(float)piVar13[-0xb] + dVar14);
      if (dVar14 <= dVar26) goto LAB_822399fc;
      dVar14 = (double)(float)(dVar14 - dVar27);
LAB_82239a08:
      local_1b8 = CONCAT44(piVar13[-10],local_1b8._4_4_);
      local_1c0 = (ulonglong)(uint)(float)dVar14;
      uVar8 = local_1b8;
    case 0xb:
switchD_82239844_caseD_b:
      local_1b8 = uVar8;
      func_0x8279ec00(piVar13 + -8,&local_1c0);
      break;
    case 9:
      if (((double)local_1b8._0_4_ <= dVar20) || (dVar23 <= (double)local_1b8._0_4_)) {
        dVar14 = (double)(local_1c0._4_4_ - local_1b0._4_4_);
        if (dVar14 <= dVar26) {
          if (dVar14 < dVar25) {
            dVar14 = (double)(float)(dVar14 + dVar27);
          }
        }
        else {
          dVar14 = (double)(float)(dVar14 - dVar27);
        }
        dVar14 = (double)(float)(-dVar14 - dVar26);
      }
      else {
        dVar14 = (double)(local_1c0._4_4_ - local_1b0._4_4_);
        if (dVar14 <= dVar26) {
          if (dVar14 < dVar25) {
            dVar14 = (double)(float)(dVar14 + dVar27);
          }
        }
        else {
          dVar14 = (double)(float)(dVar14 - dVar27);
        }
      }
      dVar14 = (double)(float)((double)(float)piVar13[-0xb] + dVar14);
      if (dVar14 <= dVar26) {
        if (dVar14 < dVar25) {
          dVar14 = (double)(float)(dVar14 + dVar27);
        }
        local_1b8 = CONCAT44(piVar13[-10],local_1b8._4_4_);
        local_1c0 = CONCAT44(piVar13[-0xc],(float)-dVar14);
        uVar8 = local_1b8;
      }
      else {
        local_1b8 = CONCAT44(piVar13[-10],local_1b8._4_4_);
        local_1c0 = CONCAT44(piVar13[-0xc],-(float)(dVar14 - dVar27));
        uVar8 = local_1b8;
      }
      goto switchD_82239844_caseD_b;
    case 10:
      dVar14 = (double)(float)((double)(local_1c0._4_4_ - local_1b0._4_4_) * dVar19 +
                              (double)(float)piVar13[-0xb]);
      if (dVar14 <= dVar26) {
        if (dVar14 < dVar25) {
          dVar14 = (double)(float)(dVar14 + dVar27);
        }
      }
      else {
        dVar14 = (double)(float)(dVar14 - dVar27);
      }
      local_1a8._0_4_ = (float)((ulonglong)local_1a8 >> 0x20);
      local_1c0 = CONCAT44(piVar13[-0xc],(float)dVar14);
      dVar14 = (double)(float)((double)(local_1b8._0_4_ - local_1a8._0_4_) * dVar17 +
                              (double)(float)piVar13[-10]);
      if (dVar14 <= dVar26) {
        if (dVar14 < dVar25) {
          dVar14 = (double)(float)(dVar14 + dVar27);
        }
        local_1b8 = CONCAT44((float)dVar14,local_1b8._4_4_);
        uVar8 = local_1b8;
      }
      else {
        local_1b8 = CONCAT44((float)(dVar14 - dVar27),local_1b8._4_4_);
        uVar8 = local_1b8;
      }
      goto switchD_82239844_caseD_b;
    case 0xc:
      local_19c = (float)dVar24;
      local_194 = (float)dVar24;
      local_1a0 = (float)(dVar24 - (double)(float)((double)(float)piVar7[iVar10 * 0x34 + 0x360] *
                                                  dVar16));
      local_198 = (float)((double)(float)((double)(float)piVar7[iVar10 * 0x34 + 0x360] * dVar16) +
                         dVar24);
      func_0x8279e818(piVar13 + -8,&local_1a0);
      break;
    case 0xd:
      local_19c = (float)((double)(float)piVar7[iVar10 * 0x34 + 0x360] * dVar21 + dVar24);
      local_1a0 = (float)dVar24;
      local_198 = (float)dVar24;
      local_194 = (float)dVar24;
      func_0x8279e818(piVar13 + -8,&local_1a0);
    }
    *(undefined8 *)(piVar13 + 4) = *(undefined8 *)(piVar13 + -0x10);
    *(undefined8 *)(piVar13 + 6) = *(undefined8 *)(piVar13 + -0xe);
    iVar10 = *piVar7;
    if (piVar13[9] == -1) {
      in_vs53 = altv207_13(in_vs32,in_vs62);
      in_vs52 = altv207_13(in_vs32,in_vs63);
      in_vs51 = altv207_13(in_vs63,in_vs55);
      altv207_13(in_vs63,in_vs58);
      pfVar6 = (float *)((int)in_r0 + iVar10 + 0x20 & 0xfffffff0);
      *pfVar6 = in_register_00010350;
      pfVar6[1] = in_register_00010354;
      pfVar6[2] = in_register_00010358;
      pfVar6[3] = in_vr53;
      pfVar6 = (float *)(iVar10 + 0x30U & 0xfffffff0);
      *pfVar6 = in_register_00010330;
      pfVar6[1] = in_register_00010334;
      pfVar6[2] = in_register_00010338;
      pfVar6[3] = in_vr51;
      pfVar6 = (float *)(iVar10 + 0x40U & 0xfffffff0);
      *pfVar6 = in_register_00010340;
      pfVar6[1] = in_register_00010344;
      pfVar6[2] = in_register_00010348;
      pfVar6[3] = in_vr52;
      pfVar6 = (float *)(iVar10 + 0x50U & 0xfffffff0);
      *pfVar6 = in_register_00010320;
      pfVar6[1] = in_register_00010324;
      pfVar6[2] = in_register_00010328;
      pfVar6[3] = in_vr50;
    }
    else {
      altv207_13(in_vs32,in_vs62);
      iVar10 = *(int *)(iVar10 + 0xb0) + piVar13[9] * 0x40;
      altv207_13(in_vs32,in_vs63);
      altv207_13(in_vs63,in_vs55);
      altv207_13(in_vs63,in_vs58);
      pfVar6 = (float *)((int)in_r0 + iVar10 & 0xfffffff0);
      *pfVar6 = in_register_00010310;
      pfVar6[1] = in_register_00010314;
      pfVar6[2] = in_register_00010318;
      pfVar6[3] = in_vr49;
      pfVar6 = (float *)(iVar10 + 0x10U & 0xfffffff0);
      *pfVar6 = in_register_000102f0;
      pfVar6[1] = in_register_000102f4;
      pfVar6[2] = in_register_000102f8;
      pfVar6[3] = in_vr47;
      pfVar6 = (float *)(iVar10 + 0x20U & 0xfffffff0);
      *pfVar6 = in_register_00010300;
      pfVar6[1] = in_register_00010304;
      pfVar6[2] = in_register_00010308;
      pfVar6[3] = in_vr48;
      pfVar6 = (float *)(iVar10 + 0x30U & 0xfffffff0);
      *pfVar6 = in_register_000102e0;
      pfVar6[1] = in_register_000102e4;
      pfVar6[2] = in_register_000102e8;
      pfVar6[3] = in_vr46;
    }
LAB_82239e08:
    lVar11 = lVar11 + -1;
    piVar13 = piVar13 + 0x1c;
    if (lVar11 == 0) {
      FUN_82efd1e0();
      return;
    }
  } while( true );
}

