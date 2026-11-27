// rea decompile_all
// name: FUN_82d73908
// address: 0x82d73908
// body: available
// range: 0x82d73908-0x82d73bff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82d73908(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  float fVar4;
  float *pfVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int in_r0;
  int *piVar8;
  int iVar9;
  undefined4 *puVar10;
  ulonglong *puVar11;
  ulonglong *puVar12;
  ulonglong *puVar13;
  ulonglong *puVar14;
  undefined8 *puVar15;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar16 [16];
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010390;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float fVar17;
  float fVar19;
  float fVar20;
  undefined1 auVar18 [16];
  undefined4 uVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined1 auVar24 [16];
  ulonglong auStack_a0 [2];
  undefined8 uStack_90;
  undefined8 uStack_88;
  int aiStack_80 [32];
  
  piVar8 = (int *)FUN_82efc904();
  if ((((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) &&
     (*(int *)((int)param_3 + 0xbf4) != 0)) {
    uStack_88._0_4_ = 0x12;
    uStack_88._4_4_ = 0x13;
    aiStack_80[1] = 0x15;
    piVar8 = *(int **)(*piVar8 + 0xbf4);
    puVar10 = (undefined4 *)param_2;
    *puVar10 = (int)param_4;
    aiStack_80[0] = 0x14;
    aiStack_80[2] = 0x16;
    aiStack_80[3] = 0x17;
    uStack_90._4_4_ = 0x11;
    uStack_90._0_4_ = 2.24208e-44;
    iVar3 = (int)((param_4 & 0x3fffffff) << 2);
    iVar9 = *(int *)((int)&uStack_88 + iVar3);
    puVar10[1] = piVar8[*(int *)((int)&uStack_90 + iVar3) + 0x54];
    iVar2 = *(int *)((int)aiStack_80 + iVar3);
    iVar3 = *(int *)((int)aiStack_80 + iVar3 + 8);
    puVar10[2] = piVar8[iVar9 + 0x54];
    puVar10[3] = piVar8[iVar2 + 0x54];
    puVar10[4] = piVar8[iVar3 + 0x54];
    puVar10[5] = piVar8[0x55];
    piVar1 = *(int **)((int)param_3 + 0xbf4);
    iVar9 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x56]);
    auStack_a0[0] = *(ulonglong *)(iVar9 + 0x30);
    auStack_a0[1] = *(ulonglong *)(iVar9 + 0x38);
    iVar9 = (**(code **)(*piVar8 + 8))(piVar8,piVar8[0x56]);
    puVar13 = auStack_a0;
    auVar18 = vectorSplatImmediateSignedWord128(1);
    puVar12 = auStack_a0;
    vectorSplatImmediateSignedWord128(0);
    puVar11 = auStack_a0;
    auVar24 = vectorConvertFromSignedFixedPoint128(auVar18,1);
    altv207_13(in_vs32,in_vs39);
    auVar16 = altv207_13(in_vs35,in_vs59);
    pfVar5 = (float *)(in_r0 + (int)puVar12 & 0xfffffff0);
    *pfVar5 = in_register_000103e0 - in_register_000103d0;
    pfVar5[1] = in_register_000103e4 - in_register_000103d4;
    pfVar5[2] = in_register_000103e8 - in_register_000103d8;
    pfVar5[3] = in_vr62 - in_vr61;
    altv207_13(in_vs32,in_vs36);
    fVar4 = in_register_000103e0 * in_register_000103e0 +
            in_register_000103e4 * in_register_000103e4 +
            in_register_000103e8 * in_register_000103e8;
    puVar14 = auStack_a0;
    altv207_13(in_vs32,auVar16);
    puVar15 = (undefined8 *)&UNK_82180000;
    auVar16 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
    vectorConditionalSelect(auVar16,in_vs43,in_vs41);
    pfVar5 = (float *)(in_r0 + (int)puVar11 & 0xfffffff0);
    *pfVar5 = fVar4 * auVar24._0_4_;
    pfVar5[1] = fVar4 * auVar24._4_4_;
    pfVar5[2] = fVar4 * auVar24._8_4_;
    pfVar5[3] = fVar4 * auVar24._12_4_;
    auStack_a0[1] = auStack_a0[1] & 0xffffffff00000000;
    altv207_13(auVar16,in_vs43);
    fVar17 = auVar18._0_4_;
    fVar19 = auVar18._4_4_;
    fVar20 = auVar18._8_4_;
    fVar4 = in_register_000103e0 * fVar17 + in_register_000103e4 * fVar19 +
            in_register_000103e8 * fVar20;
    pfVar5 = (float *)(in_r0 + (int)puVar14 & 0xfffffff0);
    *pfVar5 = in_register_000103e0;
    pfVar5[1] = in_register_000103e4;
    pfVar5[2] = in_register_000103e8;
    pfVar5[3] = in_vr62;
    pfVar5 = (float *)((int)&uStack_90 + in_r0 & 0xfffffff0);
    *pfVar5 = fVar4;
    pfVar5[1] = fVar4;
    pfVar5[2] = fVar4;
    pfVar5[3] = fVar4;
    if (uStack_90._0_4_ * uStack_90._0_4_ < 1.0) {
      puVar15 = &uStack_90;
      puVar13 = &uStack_90;
      puVar11 = &uStack_90;
      altv300_21(auVar16,in_vs43);
      puVar14 = &uStack_90;
      puVar12 = &uStack_90;
      pfVar5 = (float *)((int)&uStack_90 + in_r0 & 0xfffffff0);
      *pfVar5 = fVar17 * in_register_00010390;
      pfVar5[1] = fVar19 * in_register_00010390;
      pfVar5[2] = fVar20 * in_register_00010390;
      pfVar5[3] = auVar18._12_4_ * in_register_00010390;
      altv207_13(auVar16,in_vs41);
      pfVar5 = (float *)(in_r0 + (int)puVar14 & 0xfffffff0);
      *pfVar5 = in_register_000103e0 - in_register_00010360;
      pfVar5[1] = in_register_000103e4 - in_register_00010364;
      pfVar5[2] = in_register_000103e8 - in_register_00010368;
      pfVar5[3] = in_vr62 - in_vr54;
      altv207_13(auVar16,in_vs39);
      fVar4 = fVar17 * fVar17 + fVar19 * fVar19 + fVar20 * fVar20;
      auVar16 = vectorMultiplyAddFloatingPoint(auVar16,in_vs41,auVar16);
      vectorConditionalSelect(auVar16,in_vs43,in_vs42);
      pfVar5 = (float *)(in_r0 + (int)puVar12 & 0xfffffff0);
      *pfVar5 = fVar4 * auVar24._0_4_;
      pfVar5[1] = fVar4 * auVar24._4_4_;
      pfVar5[2] = fVar4 * auVar24._8_4_;
      pfVar5[3] = fVar4 * auVar24._12_4_;
      uStack_88._4_4_ = 0;
      puVar6 = (undefined4 *)(in_r0 + (int)puVar11 & 0xfffffff0);
      uVar21 = puVar6[1];
      uVar22 = puVar6[2];
      uVar23 = puVar6[3];
      puVar7 = (undefined4 *)((int)auStack_a0 + in_r0 & 0xfffffff0);
      *puVar7 = *puVar6;
      puVar7[1] = uVar21;
      puVar7[2] = uVar22;
      puVar7[3] = uVar23;
    }
    else {
      puVar6 = (undefined4 *)(iVar9 + 0x10U & 0xfffffff0);
      uVar21 = puVar6[1];
      uVar22 = puVar6[2];
      uVar23 = puVar6[3];
      puVar7 = (undefined4 *)((int)auStack_a0 + in_r0 & 0xfffffff0);
      *puVar7 = *puVar6;
      puVar7[1] = uVar21;
      puVar7[2] = uVar22;
      puVar7[3] = uVar23;
    }
    iVar9 = (**(code **)(*piVar8 + 8))(piVar8,puVar10[2],puVar11,puVar12,puVar13,puVar14,puVar15);
    uStack_90 = *(ulonglong *)(iVar9 + 0x30);
    uStack_88 = *(undefined8 *)(iVar9 + 0x38);
    (**(code **)(*piVar8 + 8))(piVar8,puVar10[1]);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

