// rea decompile_all
// name: FUN_82cb9af0
// address: 0x82cb9af0
// body: available
// range: 0x82cb9af0-0x82cb9d73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cb9af0(undefined8 param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float *pfVar3;
  int in_r0;
  undefined8 uVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  undefined1 in_vs32 [16];
  undefined1 auVar8 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_register_000103a0;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  undefined1 auVar18 [16];
  float fVar23;
  undefined1 auVar24 [16];
  float local_b0;
  int iStack_ac;
  undefined4 local_a8;
  undefined4 uStack_a4;
  undefined8 local_98;
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  float local_70 [4];
  float local_60 [24];
  
  dVar7 = (double)FUN_82efc908();
  iVar5 = DAT_8344ac50;
  if ((DAT_8344ac50 == 0) || (iVar1 = *(int *)(DAT_8344ac50 + 0x34), iVar1 < 1)) {
LAB_82cb9b24:
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined8 *)(param_2 + 8);
    auVar18 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    auVar24 = vectorConvertFromSignedFixedPoint128(auVar18,1);
    altv207_13(in_vs32,in_vs38);
    fVar16 = auVar18._0_4_;
    fVar19 = auVar18._4_4_;
    fVar21 = auVar18._8_4_;
    fVar13 = fVar16 * fVar16 + fVar19 * fVar19 + fVar21 * fVar21;
    fVar14 = fVar13 * auVar24._0_4_;
    fVar15 = fVar13 * auVar24._4_4_;
    fVar2 = fVar13 * auVar24._8_4_;
    auVar9._8_8_ = auVar24._8_8_;
    auVar9._4_4_ = auVar24._4_4_ - fVar15 * (1.0 / SQRT(fVar13)) * (1.0 / SQRT(fVar13));
    auVar9._0_4_ = auVar24._0_4_ - fVar14 * (1.0 / SQRT(fVar13)) * (1.0 / SQRT(fVar13));
    auVar8._4_8_ = auVar9._0_8_;
    auVar8._12_4_ = auVar24._8_4_ - fVar2 * (1.0 / SQRT(fVar13)) * (1.0 / SQRT(fVar13));
    auVar8._0_4_ = 0;
    auVar11 = auVar8 << 0x20;
    auVar8 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
    auVar9 = vectorConditionalSelect(auVar8,in_vs43,in_vs41);
    pfVar3 = (float *)((int)local_70 + in_r0 & 0xfffffff0);
    *pfVar3 = fVar14;
    pfVar3[1] = fVar15;
    pfVar3[2] = fVar2;
    pfVar3[3] = fVar13 * auVar24._12_4_;
    dVar6 = (double)local_70[0];
    if ((0.0 < dVar6) && ((double)(float)((double)*(float *)(iVar5 + 0xc) - dVar7) <= dVar6)) {
      local_98._4_4_ = (undefined4)uVar4;
      _local_b0 = CONCAT44((float)((double)(float)(dVar6 + dVar7) / dVar6),iVar1);
      altv300_21(auVar8,in_vs43);
      pfVar3 = (float *)((int)&local_b0 + in_r0 & 0xfffffff0);
      *pfVar3 = fVar16 * in_register_000103d0;
      pfVar3[1] = fVar19 * in_register_000103d0;
      pfVar3[2] = fVar21 * in_register_000103d0;
      pfVar3[3] = auVar18._12_4_ * in_register_000103d0;
      uStack_a4 = local_98._4_4_;
      local_98 = CONCAT44(local_a8,local_98._4_4_);
      fVar14 = fVar13;
      fVar15 = fVar13;
      dVar7 = (double)FUN_82efdc58((double)(3.1415927 / (float)(longlong)iVar1));
      iVar5 = 0;
      if (0 < iVar1) {
        altv300_21(auVar8,in_vs40);
        auVar24 = altv207_13(auVar8,in_vs41);
        do {
          altv207_13(auVar8,in_vs38);
          fVar17 = auVar18._0_4_;
          fVar20 = auVar18._4_4_;
          fVar22 = auVar18._8_4_;
          fVar23 = auVar18._12_4_;
          pfVar3 = (float *)((int)&local_b0 + in_r0 & 0xfffffff0);
          *pfVar3 = in_register_000103d0 - fVar17;
          pfVar3[1] = in_register_000103d4 - fVar20;
          pfVar3[2] = in_register_000103d8 - fVar22;
          pfVar3[3] = in_vr61 - fVar23;
          pfVar3 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
          *pfVar3 = fVar17 * in_register_000103a0;
          pfVar3[1] = fVar20 * in_register_000103a0;
          pfVar3[2] = fVar22 * in_register_000103a0;
          pfVar3[3] = fVar23 * in_register_000103a0;
          auVar10 = altv207_13(auVar8,in_vs36);
          altv207_13(auVar8,in_vs41);
          fVar2 = fVar13 * fVar13 + fVar14 * fVar14 + fVar15 * fVar15;
          fVar16 = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
          fVar19 = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
          fVar21 = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
          fVar2 = (1.0 / SQRT(fVar2)) * (1.0 / SQRT(fVar2));
          auVar12._8_8_ = auVar11._8_8_;
          auVar12._4_4_ = fVar19;
          auVar12._0_4_ = fVar16;
          auVar11._0_8_ = auVar12._0_8_;
          auVar11._8_4_ = fVar21;
          auVar11._12_4_ = fVar2;
          vectorMultiplyAddFloatingPoint(auVar8,in_vs36,auVar8);
          auVar8 = vectorMultiplyAddFloatingPoint(auVar9,in_vs40,auVar9);
          vectorConditionalSelect(auVar9,in_vs43,in_vs37);
          *(undefined1 (*) [16])((uint)(auStack_80 + in_r0) & 0xfffffff0) = auVar11;
          altv207_13(auVar8,auVar10);
          auVar9 = vectorConditionalSelect(auVar8,in_vs44,in_vs38);
          pfVar3 = (float *)((int)local_70 + in_r0 & 0xfffffff0);
          *pfVar3 = fVar17 * fVar16;
          pfVar3[1] = fVar20 * fVar19;
          pfVar3[2] = fVar22 * fVar21;
          pfVar3[3] = fVar23 * fVar2;
          altv207_13(auVar8,auVar24);
          fVar2 = in_register_00010350 * in_register_00010340 +
                  in_register_00010354 * in_register_00010344 +
                  in_register_00010358 * in_register_00010348;
          pfVar3 = (float *)((int)local_60 + in_r0 & 0xfffffff0);
          *pfVar3 = fVar2;
          pfVar3[1] = fVar2;
          pfVar3[2] = fVar2;
          pfVar3[3] = fVar2;
          if (local_60[0] < (float)dVar7) goto LAB_82cb9b24;
          iVar5 = iVar5 + 1;
        } while (iVar5 < iVar1);
      }
    }
    uVar4 = 1;
  }
  return uVar4;
}

