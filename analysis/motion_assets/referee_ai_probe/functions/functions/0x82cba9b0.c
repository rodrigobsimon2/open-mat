// rea decompile_all
// name: FUN_82cba9b0
// address: 0x82cba9b0
// body: available
// range: 0x82cba9b0-0x82cbb22f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cba9b0(undefined8 param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  int iVar2;
  float *pfVar3;
  undefined4 *puVar4;
  uint uVar5;
  int in_r0;
  undefined8 *puVar6;
  int iVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  undefined8 uVar12;
  uint uVar13;
  double extraout_f1;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar19 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar20 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar21 [16];
  float in_register_00010210;
  float in_register_00010214;
  float in_register_00010218;
  float in_vr33;
  float in_register_00010240;
  float in_register_00010260;
  float in_register_00010264;
  float in_register_00010268;
  float in_register_000102a0;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  float in_register_000102b0;
  float in_register_000102b4;
  float in_register_000102b8;
  float in_vr43;
  float in_register_000102d0;
  float in_register_000102d4;
  float in_register_000102d8;
  float in_vr45;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  undefined1 auVar22 [16];
  undefined4 in_register_00010300;
  undefined4 in_register_00010304;
  undefined4 in_register_00010308;
  undefined4 in_vr48;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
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
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auVar23 [16];
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  undefined1 auVar28 [16];
  float local_1a0 [2];
  undefined8 local_198;
  float local_190 [2];
  undefined8 local_188;
  undefined8 local_180;
  undefined8 local_178;
  undefined1 local_170 [8];
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  float local_150 [4];
  undefined8 local_140;
  undefined8 local_138;
  undefined1 local_130 [8];
  undefined8 local_128;
  undefined1 local_120 [8];
  undefined8 local_118;
  undefined1 auStack_110 [272];
  
  FUN_82efc8ec();
  FUN_82efd1b0();
  puVar6 = (undefined8 *)FUN_82efd6a4();
  dVar17 = 0.0;
  dVar18 = 1.0;
  local_168 = 0x3f800000;
  iVar2 = (int)param_2;
  dVar15 = extraout_f1;
  if ((param_3 & 0xffffffff) < 7) {
    bVar1 = (int)param_3 != 0;
    if ((param_3 == 1 && bVar1) || (param_3 == 2 && bVar1)) {
      iVar7 = *(int *)(iVar2 + 0x751c);
      iVar2 = *(int *)(iVar2 + 0x7518);
      auVar28 = vectorSplatImmediateSignedWord128(0);
      uVar8 = *(undefined8 *)(iVar7 + 0x50);
      lVar9 = *(longlong *)(iVar7 + 0x58);
      auVar23 = vectorUnpackD3D128(auVar28,4);
      auVar21 = altv207_13(in_vs32,in_vs37);
      local_158 = *(undefined8 *)(iVar2 + 0x58);
      altv207_13(in_vs32,in_vs40);
      altv207_13(in_vs32,in_vs35);
      uVar12 = *(undefined8 *)(iVar7 + 0x50);
      uVar10 = *(undefined8 *)(iVar7 + 0x58);
      local_178 = *(undefined8 *)(iVar2 + 0x58);
      altv207_13(in_vs32,in_vs40);
      auVar28 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs32,in_vs42);
      altv207_13(in_vs32,in_vs39);
      auVar28 = vectorMultiplyAddFloatingPoint(in_vs32,auVar28,in_vs32);
      pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
      *pfVar3 = in_register_000103d0 - in_register_000103c0;
      pfVar3[1] = in_register_000103d4 - in_register_000103c4;
      pfVar3[2] = in_register_000103d8 - in_register_000103c8;
      pfVar3[3] = in_vr61 - in_vr60;
      local_198._0_4_ = (uint)((ulonglong)uVar10 >> 0x20);
      altv207_13(auVar28,in_vs37);
      puVar4 = (undefined4 *)(in_r0 + (int)local_190 & 0xfffffff0);
      *puVar4 = in_register_00010380;
      puVar4[1] = in_register_00010384;
      puVar4[2] = in_register_00010388;
      puVar4[3] = in_vr56;
      auVar20 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,auVar28,in_vs42);
      local_188._0_4_ = (float)((ulonglong)lVar9 >> 0x20);
      dVar16 = (double)local_188._0_4_;
      local_190[0] = (float)((ulonglong)uVar8 >> 0x20);
      auVar19 = vectorCompareEqualToFloatingPoint(auVar28,auVar28);
      pfVar3 = (float *)(in_r0 + (int)local_1a0 & 0xfffffff0);
      *pfVar3 = in_register_00010390 + in_register_000103a0;
      pfVar3[1] = in_register_00010394 + in_register_000103a4;
      pfVar3[2] = in_register_00010398 + in_register_000103a8;
      pfVar3[3] = in_vr57 + in_vr58;
      local_198._4_4_ = (float)local_178._4_4_;
      altv207_13(auVar28,auVar19);
      auVar28 = vectorMultiplyAddFloatingPoint(auVar28,auVar20,auVar28);
      vectorConditionalSelect(in_vs32,auVar28,auVar19);
      in_register_00010360 = in_register_00010360 * in_register_000103e0;
      in_register_00010364 = in_register_00010364 * in_register_000103e4;
      in_register_00010368 = in_register_00010368 * in_register_000103e8;
      in_vr54 = in_vr54 * in_vr62;
      pfVar3 = (float *)((uint)(local_170 + in_r0) & 0xfffffff0);
      *pfVar3 = in_register_00010360;
      pfVar3[1] = in_register_00010364;
      pfVar3[2] = in_register_00010368;
      pfVar3[3] = in_vr54;
      local_188 = lVar9;
      dVar16 = (double)FUN_82efda48((double)local_190[0],dVar16,local_1a0,local_190,local_1a0,
                                    iVar2 + 0x50,iVar7 + 0x50,local_170,local_1a0);
      dVar16 = (double)func_0x827a47f8((double)((float)dVar16 + 1.5707964));
      dVar14 = (double)FUN_82efdc58();
      dVar14 = (double)(float)dVar14;
      FUN_82efdb78(dVar16);
      local_158 = CONCAT44((float)(dVar14 * dVar15),(float)dVar18);
      altv207_13(auVar28,in_vs36);
      pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
      *pfVar3 = in_register_00010350 + in_register_00010360;
      pfVar3[1] = in_register_00010354 + in_register_00010364;
      pfVar3[2] = in_register_00010358 + in_register_00010368;
      pfVar3[3] = in_vr53 + in_vr54;
      local_198._4_4_ = (float)dVar18;
      altv207_13(auVar28,auVar20);
      pfVar3 = (float *)((int)&local_160 + in_r0 & 0xfffffff0);
      *pfVar3 = in_register_00010330;
      pfVar3[1] = in_register_00010334;
      pfVar3[2] = in_register_00010338;
      pfVar3[3] = in_vr51;
      uVar8 = func_0x827a47f8((double)(float)(dVar16 + 3.1415927410125732),&local_160,&local_160);
      dVar16 = (double)FUN_82efdc58();
      dVar14 = (double)(float)dVar16;
      dVar16 = (double)FUN_82efdb78(uVar8);
      local_150[2] = (float)(dVar14 * dVar15);
      local_150[1] = (float)dVar17;
      local_150[3] = (float)dVar18;
      local_150[0] = (float)((double)(float)dVar16 * dVar15);
      altv207_13(auVar28,in_vs40);
      pfVar3 = (float *)(in_r0 + (int)local_1a0 & 0xfffffff0);
      *pfVar3 = in_register_00010320 + in_register_00010360;
      pfVar3[1] = in_register_00010324 + in_register_00010364;
      pfVar3[2] = in_register_00010328 + in_register_00010368;
      pfVar3[3] = in_vr50 + in_vr54;
      local_198 = CONCAT44(local_198._0_4_,(float)dVar18);
      altv207_13(auVar28,in_vs37);
      puVar4 = (undefined4 *)(in_r0 + (int)local_150 & 0xfffffff0);
      *puVar4 = in_register_00010300;
      puVar4[1] = in_register_00010304;
      puVar4[2] = in_register_00010308;
      puVar4[3] = in_vr48;
      dVar15 = (double)func_0x8279e0f0(param_2 + 0x50,&local_160,local_1a0,local_1a0,local_150,
                                       local_150);
      dVar18 = (double)func_0x8279e0f0(param_2 + 0x50,local_150);
      uVar13 = (uint)(dVar18 < dVar15);
      if ((int)param_3 == 2) {
        uVar8 = (&local_160)[uVar13 * 2];
        auVar22 = vectorSplatImmediateSignedWord128(1);
        uVar10 = (&local_158)[uVar13 * 2];
        auVar22 = vectorConvertFromSignedFixedPoint128(auVar22,1);
        altv207_13(auVar28,in_vs40);
        pfVar3 = (float *)(in_r0 + (int)local_1a0 & 0xfffffff0);
        *pfVar3 = in_register_000102e0 - in_register_00010360;
        pfVar3[1] = in_register_000102e4 - in_register_00010364;
        pfVar3[2] = in_register_000102e8 - in_register_00010368;
        pfVar3[3] = in_vr46 - in_vr54;
        local_198._0_4_ = (uint)((ulonglong)uVar10 >> 0x20);
        altv207_13(auVar28,in_vs37);
        fVar24 = auVar23._0_4_ * auVar23._0_4_ + auVar23._4_4_ * auVar23._4_4_ +
                 auVar23._8_4_ * auVar23._8_4_;
        auVar28 = vectorMultiplyAddFloatingPoint(auVar28,auVar20,auVar28);
        vectorConditionalSelect(auVar28,in_vs32,auVar19);
        pfVar3 = (float *)(in_r0 + (int)local_1a0 & 0xfffffff0);
        *pfVar3 = fVar24 * auVar22._0_4_;
        pfVar3[1] = fVar24 * auVar22._4_4_;
        pfVar3[2] = fVar24 * auVar22._8_4_;
        pfVar3[3] = fVar24 * auVar22._12_4_;
        local_198._4_4_ = (float)dVar17;
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        fVar24 = *pfVar3;
        fVar25 = pfVar3[1];
        fVar26 = pfVar3[2];
        fVar27 = pfVar3[3];
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = fVar24;
        pfVar3[1] = fVar25;
        pfVar3[2] = fVar26;
        pfVar3[3] = fVar27;
        func_0x8279e418(0x3fe921fb60000000,auStack_110,local_1a0,local_1a0,uVar8,local_1a0,local_1a0
                       );
        func_0x82254bb0(auStack_110,local_190,local_1a0);
        uVar5 = local_198._0_4_;
        local_178 = (&local_158)[uVar13 * 2];
        auVar21 = altv207_13(auVar28,auVar21);
        altv207_13(auVar28,in_vs35);
        auVar20 = altv207_13(auVar28,in_vs38);
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = fVar24 - in_register_000103d0;
        pfVar3[1] = fVar25 - in_register_000103d4;
        pfVar3[2] = fVar26 - in_register_000103d8;
        pfVar3[3] = fVar27 - in_vr61;
        altv207_13(auVar28,auVar20);
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = in_register_000102a0 - in_register_000102b0;
        pfVar3[1] = in_register_000102a4 - in_register_000102b4;
        pfVar3[2] = in_register_000102a8 - in_register_000102b8;
        pfVar3[3] = in_vr42 - in_vr43;
        altv207_13(auVar28,in_vs36);
        fVar24 = auVar23._0_4_ * auVar23._0_4_ + auVar23._4_4_ * auVar23._4_4_ +
                 auVar23._8_4_ * auVar23._8_4_;
        pfVar3 = (float *)((int)&local_180 + in_r0 & 0xfffffff0);
        *pfVar3 = in_register_000103e0;
        pfVar3[1] = in_register_000103e4;
        pfVar3[2] = in_register_000103e8;
        pfVar3[3] = in_vr62;
        auVar28 = vectorMultiplyAddFloatingPoint(auVar28,auVar20,auVar28);
        vectorConditionalSelect(auVar28,auVar21,auVar19);
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = fVar24 * auVar22._0_4_;
        pfVar3[1] = fVar24 * auVar22._4_4_;
        pfVar3[2] = fVar24 * auVar22._8_4_;
        pfVar3[3] = fVar24 * auVar22._12_4_;
        local_198 = (ulonglong)local_198._0_4_ << 0x20;
        auVar20 = altv207_13(auVar28,in_vs39);
        fVar24 = in_register_00010260 * in_register_000103e0 +
                 in_register_00010264 * in_register_000103e4 +
                 in_register_00010268 * in_register_000103e8;
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = fVar24;
        pfVar3[1] = fVar24;
        pfVar3[2] = fVar24;
        pfVar3[3] = fVar24;
        local_1a0[0] = (float)((ulonglong)uVar8 >> 0x20);
        if ((double)local_1a0[0] < dVar17) {
          altv300_21(auVar28,auVar19);
          pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
          *pfVar3 = in_register_000103e0 * in_register_00010240;
          pfVar3[1] = in_register_000103e4 * in_register_00010240;
          pfVar3[2] = in_register_000103e8 * in_register_00010240;
          pfVar3[3] = in_vr62 * in_register_00010240;
          altv207_13(auVar28,in_vs40);
          pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
          *pfVar3 = in_register_000103d0 + in_register_00010210;
          pfVar3[1] = in_register_000103d4 + in_register_00010214;
          pfVar3[2] = in_register_000103d8 + in_register_00010218;
          pfVar3[3] = in_vr61 + in_vr33;
          local_198 = CONCAT44(uVar5,local_188._4_4_);
          altv207_13(auVar28,auVar20);
          *(undefined1 (*) [16])((int)local_1a0 + in_r0 & 0xfffffff0) = auVar23;
          altv207_13(auVar28,auVar21);
          local_188 = local_198;
        }
        altv300_21(auVar28,auVar21);
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = in_register_000103d0 * in_register_000103e0;
        pfVar3[1] = in_register_000103d4 * in_register_000103e0;
        pfVar3[2] = in_register_000103d8 * in_register_000103e0;
        pfVar3[3] = in_vr61 * in_register_000103e0;
        altv207_13(auVar28,auVar19);
        pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *pfVar3 = in_register_00010360 + in_register_000103a0;
        pfVar3[1] = in_register_00010364 + in_register_000103a4;
        pfVar3[2] = in_register_00010368 + in_register_000103a8;
        pfVar3[3] = in_vr54 + in_vr58;
        local_198 = CONCAT44((int)((ulonglong)local_198 >> 0x20),local_168._4_4_);
        altv207_13(auVar28,in_vs39);
        puVar4 = (undefined4 *)((int)local_1a0 + in_r0 & 0xfffffff0);
        *puVar4 = in_register_00010380;
        puVar4[1] = in_register_00010384;
        puVar4[2] = in_register_00010388;
        puVar4[3] = in_vr56;
        *puVar6 = uVar12;
        puVar6[1] = local_198;
      }
      else {
        uVar12 = (&local_158)[uVar13 * 2];
        *puVar6 = (&local_160)[uVar13 * 2];
        puVar6[1] = uVar12;
      }
      goto LAB_82cbb214;
    }
    if (param_3 == 3 && bVar1) {
      iVar7 = func_0x82b9a478(*(undefined4 *)(DAT_83574a08 + 0x17c),0);
      if (iVar7 == 0) {
        iVar7 = func_0x8228df78(local_120,*(undefined4 *)(iVar2 + 0x7518),7);
        local_168 = *(undefined8 *)(iVar7 + 8);
      }
      else {
        iVar7 = func_0x8228df78(local_190,*(undefined4 *)(iVar2 + 0x751c),7);
        local_168 = *(undefined8 *)(iVar7 + 8);
      }
    }
    else if (param_3 == 4 && bVar1) {
      iVar7 = func_0x82b9a478(*(undefined4 *)(DAT_83574a08 + 0x17c),0);
      if (iVar7 == 0) {
        local_168 = *(undefined8 *)(*(int *)(iVar2 + 0x751c) + 0x58);
      }
      else {
        local_168 = *(undefined8 *)(*(int *)(iVar2 + 0x7518) + 0x58);
      }
    }
    else if (param_3 == 5 && bVar1) {
      iVar7 = *(int *)(iVar2 + 0x76c8);
      if (-1 < iVar7) {
        if (iVar7 < 10) {
          iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
        }
        else {
LAB_82cbb004:
          iVar7 = 0;
        }
LAB_82cbb008:
        local_168 = *(undefined8 *)(iVar7 + 0x58);
      }
    }
    else if (bVar1) {
      if (-1 < *(int *)(iVar2 + 0x76c8)) {
        iVar7 = -*(int *)(iVar2 + 0x76c8);
        *(uint *)(iVar2 + 0x7534) = -(uint)(iVar7 != -1) & 2;
        if ((iVar7 + 1 < 0) || (9 < iVar7 + 1)) goto LAB_82cbb004;
        iVar7 = *(int *)((iVar7 + 0x60) * 4 + DAT_83574a08);
        goto LAB_82cbb008;
      }
    }
    else {
      iVar7 = FUN_82cb6c88(local_130);
      local_168 = *(undefined8 *)(iVar7 + 8);
    }
  }
  iVar7 = *(int *)(iVar2 + 0x751c);
  iVar2 = *(int *)(iVar2 + 0x7518);
  local_138 = *(undefined8 *)(iVar7 + 0x58);
  uVar12 = *(undefined8 *)(iVar7 + 0x50);
  local_118 = *(undefined8 *)(iVar2 + 0x58);
  altv207_13(in_vs32,in_vs38);
  altv207_13(in_vs32,in_vs40);
  pfVar3 = (float *)((int)local_1a0 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_00010370 - in_register_00010360;
  pfVar3[1] = in_register_00010374 - in_register_00010364;
  pfVar3[2] = in_register_00010378 - in_register_00010368;
  pfVar3[3] = in_vr55 - in_vr54;
  altv207_13(in_vs32,in_vs61);
  puVar4 = (undefined4 *)((int)local_190 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_00010340;
  puVar4[1] = in_register_00010344;
  puVar4[2] = in_register_00010348;
  puVar4[3] = in_vr52;
  local_188._0_4_ = (float)((ulonglong)local_138 >> 0x20);
  local_190[0] = (float)((ulonglong)uVar12 >> 0x20);
  uVar12 = *(undefined8 *)(iVar2 + 0x50);
  local_128 = *(undefined8 *)(iVar2 + 0x58);
  local_198 = *(undefined8 *)(iVar7 + 0x58);
  altv207_13(in_vs32,in_vs36);
  altv207_13(in_vs32,in_vs39);
  pfVar3 = (float *)(in_r0 + (int)local_190 & 0xfffffff0);
  *pfVar3 = in_register_00010320 - in_register_00010330;
  pfVar3[1] = in_register_00010324 - in_register_00010334;
  pfVar3[2] = in_register_00010328 - in_register_00010338;
  pfVar3[3] = in_vr50 - in_vr51;
  local_188._4_4_ = local_198._4_4_;
  altv207_13(in_vs32,in_vs59);
  puVar4 = (undefined4 *)((int)local_1a0 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_00010300;
  puVar4[1] = in_register_00010304;
  puVar4[2] = in_register_00010308;
  puVar4[3] = in_vr48;
  local_178 = local_198;
  dVar17 = (double)FUN_82efda48((double)local_190[0],(double)local_188._0_4_,uVar12,local_1a0,
                                local_198,local_190,local_130);
  uVar12 = func_0x827a47f8((double)((float)dVar17 + 1.5707964));
  FUN_82efdb78();
  dVar17 = (double)FUN_82efdc58(uVar12);
  local_138 = CONCAT44((float)((double)(float)dVar17 * dVar15),local_138._4_4_);
  altv207_13(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs42);
  pfVar3 = (float *)(in_r0 + (int)local_1a0 & 0xfffffff0);
  *pfVar3 = in_register_000102f0 + in_register_000103f0;
  pfVar3[1] = in_register_000102f4 + in_register_000103f4;
  pfVar3[2] = in_register_000102f8 + in_register_000103f8;
  pfVar3[3] = in_vr47 + in_vr63;
  local_178 = CONCAT44(-(float)((double)(float)dVar17 * dVar15),local_178._4_4_);
  local_198 = CONCAT44(local_198._0_4_,local_138._4_4_);
  altv207_13(in_vs32,in_vs62);
  pfVar3 = (float *)((int)&local_140 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000102b0;
  pfVar3[1] = in_register_000102b4;
  pfVar3[2] = in_register_000102b8;
  pfVar3[3] = in_vr43;
  altv207_13(in_vs32,in_vs38);
  pfVar3 = (float *)(in_r0 + (int)local_190 & 0xfffffff0);
  *pfVar3 = in_register_000102d0 + in_register_000103f0;
  pfVar3[1] = in_register_000102d4 + in_register_000103f4;
  pfVar3[2] = in_register_000102d8 + in_register_000103f8;
  pfVar3[3] = in_vr45 + in_vr63;
  local_188 = CONCAT44(local_188._0_4_,local_178._4_4_);
  altv207_13(in_vs32,in_vs61);
  pfVar3 = (float *)((int)&local_180 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000102a0;
  pfVar3[1] = in_register_000102a4;
  pfVar3[2] = in_register_000102a8;
  pfVar3[3] = in_vr42;
  dVar15 = (double)func_0x8279e0f0(&local_140,param_2 + 0x50,&local_140,&local_180,&local_140,
                                   local_190,local_1a0,local_170);
  dVar17 = (double)func_0x8279e0f0(&local_180,param_2 + 0x50);
  puVar11 = &local_140;
  if (dVar17 <= dVar15) {
    puVar11 = &local_180;
  }
  uVar12 = *puVar11;
  puVar6[1] = puVar11[1];
  *puVar6 = uVar12;
LAB_82cbb214:
  FUN_82efd93c(puVar6);
  FUN_82efd1fc();
  return;
}

