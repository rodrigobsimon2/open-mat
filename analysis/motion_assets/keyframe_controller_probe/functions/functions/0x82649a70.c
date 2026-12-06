// rea decompile_all
// name: FUN_82649a70
// address: 0x82649a70
// body: available
// range: 0x82649a70-0x82649c0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_82649a70(undefined8 param_1,longlong param_2,int param_3)

{
  undefined1 auVar1 [16];
  uint uVar2;
  float *pfVar3;
  float *pfVar4;
  int in_r0;
  int iVar5;
  ulonglong uVar6;
  undefined1 in_vs32 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  float fVar13;
  float fVar17;
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined4 in_register_00010020;
  undefined4 in_register_00010024;
  undefined4 in_register_00010028;
  undefined4 in_vr2;
  undefined1 in_vr11 [16];
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  undefined1 auVar16 [16];
  
  iVar5 = FUN_82efc90c();
  func_0x826498b8();
  uVar2 = in_r0 + param_3 & 0xfffffff0;
  fVar25 = *(float *)(uVar2 + 4);
  fVar26 = *(float *)(uVar2 + 8);
  fVar27 = *(float *)(uVar2 + 0xc);
  auVar1 = ZEXT416(0);
  pfVar3 = (float *)(in_r0 + param_3 + 0x10 & 0xfffffff0);
  fVar13 = *pfVar3;
  fVar17 = pfVar3[2];
  auVar12 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
            (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
  vectorMultiplyAddFloatingPoint(auVar12,auVar12,in_vs40);
  vectorRotateLeftImmediateMaskInsert128
            (*(undefined1 (*) [16])(param_3 + 0x20U & 0xfffffff0),_UNK_82068260,1,0);
  pfVar3 = (float *)((uint)(&UNK_8206b3f0 + in_r0) & 0xfffffff0);
  fVar18 = *pfVar3;
  fVar19 = pfVar3[1];
  fVar20 = pfVar3[2];
  fVar21 = pfVar3[3];
  in_vs45 = in_vs32 ^ in_vs45;
  auVar11 = vectorReciprocalEstimateFloatingPoint(in_vs60);
  in_vs61 = in_vs61 >> 0x60;
  uVar2 = *(uint *)(*(int *)(iVar5 + 0x2c) + 0x1c);
  uVar6 = (ulonglong)uVar2;
  auVar9 = vectorSubtractFloatingPoint(in_vs56,in_vs57);
  auVar10 = vectorNegativeMultiplySubtractFloatingPoint(auVar11,in_vs60,in_vs39);
  auVar7 = vectorMultiplyAddFloatingPoint
                     (in_vs61 & (undefined1  [16])0xffffffff | in_vs61 << 0x20 | in_vs61 << 0x40 |
                      in_vs61 << 0x60,in_vs32,in_vs36);
  vectorMultiplyAddFloatingPoint(auVar10,auVar11,auVar11);
  auVar11 = vectorMultiplyAddFloatingPoint(auVar12,auVar9,auVar7);
  auVar7._0_4_ = in_register_00010020;
  auVar7._4_4_ = in_register_00010024;
  auVar7._8_4_ = in_register_00010028;
  auVar7._12_4_ = in_vr2;
  auVar12 = vectorRotateLeftImmediateMaskInsert128(in_vr11,auVar7,1,0);
  auVar7 = vectorAddFloatingPoint(auVar11,auVar11);
  if (0 < (int)uVar2) {
    auVar11 = in_vs45 & (undefined1  [16])0xffffffff | in_vs45 << 0x20 |
              (in_vs45 & (undefined1  [16])0xffffffff) << 0x40 | in_vs45 << 0x60;
    param_2 = param_2 + 0x10;
    do {
      vectorMultiplyAddFloatingPoint(auVar11,auVar11,in_vs40);
      iVar5 = (int)param_2;
      uVar2 = iVar5 - 0x10U & 0xfffffff0;
      fVar22 = fVar18 * 0.0 + fVar19 * *(float *)(uVar2 + 4) + fVar20 * *(float *)(uVar2 + 8);
      auVar8 = vectorSubtractFloatingPoint
                         (auVar1 | auVar1 << 0x20 | auVar1 << 0x40 | auVar1 << 0x60,auVar9);
      auVar10 = vectorMultiplyAddFloatingPoint(in_vs45,in_vs40,auVar10);
      auVar8 = vectorMultiplyAddFloatingPoint(auVar11,auVar8,auVar10);
      auVar10 = vectorAddFloatingPoint(auVar8,auVar8);
      vectorAddFloatingPoint(auVar7 ^ in_vs38,auVar10);
      pfVar3 = (float *)(iVar5 - 0x10U & 0xfffffff0);
      *pfVar3 = fVar13;
      pfVar3[1] = fVar13;
      pfVar3[2] = fVar13;
      pfVar3[3] = fVar17;
      auVar14 = *(undefined1 (*) [16])(in_r0 + iVar5 & 0xfffffff0);
      in_vs40 = auVar8 & (undefined1  [16])0xffffffff | auVar8 << 0x20 |
                (auVar8 & (undefined1  [16])0xffffffff) << 0x40 | auVar8 << 0x60;
      auVar10 = vectorSubtractFloatingPoint(in_vs57,in_vs60);
      vectorSubtractFloatingPoint(in_vs58,in_vs59);
      vectorMultiplyAddFloatingPoint(auVar8,auVar11,auVar10);
      auVar15._8_8_ = auVar14._8_8_;
      auVar15._4_4_ = fVar19 * fVar22 + auVar14._4_4_;
      auVar15._0_4_ = fVar18 * fVar22 + auVar14._0_4_;
      auVar16._0_8_ = auVar15._0_8_;
      auVar16._8_4_ = fVar20 * fVar22 + auVar14._8_4_;
      auVar16._12_4_ = fVar21 * fVar22 + auVar14._12_4_;
      auVar8._0_4_ = fVar26 * fVar13;
      auVar8._4_4_ = fVar27 * fVar13;
      auVar8._8_4_ = fVar27 * fVar13;
      auVar8._12_4_ = fVar25 * fVar17;
      auVar8 = vectorRotateLeftImmediateMaskInsert128(auVar16,auVar8,1,0);
      *(undefined1 (*) [16])(in_r0 + iVar5 & 0xfffffff0) = auVar8;
      pfVar3 = (float *)(iVar5 + 0x10U & 0xfffffff0);
      fVar22 = pfVar3[1];
      fVar23 = pfVar3[2];
      fVar24 = pfVar3[3];
      pfVar4 = (float *)(iVar5 + 0x10U & 0xfffffff0);
      *pfVar4 = auVar12._0_4_ * *pfVar3;
      pfVar4[1] = auVar12._4_4_ * fVar22;
      pfVar4[2] = auVar12._8_4_ * fVar23;
      pfVar4[3] = auVar12._12_4_ * fVar24;
      param_2 = param_2 + 0x30;
      uVar6 = uVar6 - 1;
    } while (uVar6 != 0);
  }
  return;
}

