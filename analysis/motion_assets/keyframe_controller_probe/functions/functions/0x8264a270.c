// rea decompile_all
// name: FUN_8264a270
// address: 0x8264a270
// body: available
// range: 0x8264a270-0x8264a41b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8264a270(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  short sVar1;
  int iVar2;
  float fVar3;
  float *pfVar4;
  uint uVar5;
  undefined4 *puVar6;
  float *pfVar7;
  int in_r0;
  int iVar8;
  ulonglong uVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs33 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar12 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined4 in_register_00010000;
  float fVar13;
  undefined4 in_ACC;
  float fVar14;
  undefined4 in_register_00010008;
  float fVar15;
  undefined4 in_vr0;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  undefined4 in_register_000100c0;
  undefined4 in_register_000100c4;
  undefined4 in_register_000100c8;
  undefined4 in_vr12;
  undefined1 auVar21 [16];
  undefined1 in_vr23 [16];
  undefined4 in_register_000101e0;
  undefined4 in_register_000101e4;
  undefined4 in_register_000101e8;
  undefined4 in_vr30;
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [16];
  undefined1 auStack_30 [48];
  
  iVar8 = FUN_82efc90c();
  iVar2 = *(int *)((int)((param_2 & 0xffffffff) << 2) + *(int *)(iVar8 + 0x20));
  if ((-1 < iVar2) && (uVar9 = (ulonglong)*(uint *)(iVar2 * 4 + *(int *)(iVar8 + 8)), uVar9 != 0)) {
    func_0x824b4588(param_3,uVar9 + 0xf0);
    func_0x8262a488(*(int *)(iVar8 + 0x2c),*(undefined4 *)(*(int *)(iVar8 + 0x2c) + 0x24),param_2,
                    param_3 + 0x20);
    return;
  }
  sVar1 = *(short *)(*(int *)(*(int *)(iVar8 + 0x2c) + 0xc) + (int)((param_2 & 0xffffffff) << 1));
  if (sVar1 < 0) {
    auVar10 = ZEXT416(0);
    in_vs32 = auVar10 | auVar10 << 0x20 | auVar10 << 0x40 | auVar10 << 0x60;
    puVar6 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
    *puVar6 = in_register_00010000;
    puVar6[1] = in_ACC;
    puVar6[2] = in_register_00010008;
    puVar6[3] = in_vr0;
    pfVar4 = (float *)((uint)(&UNK_820681d0 + in_r0) & 0xfffffff0);
    fVar13 = *pfVar4;
    fVar14 = pfVar4[1];
    fVar15 = pfVar4[2];
    fVar16 = pfVar4[3];
    puVar6 = (undefined4 *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
    *puVar6 = in_register_000100c0;
    puVar6[1] = in_register_000100c4;
    puVar6[2] = in_register_000100c8;
    puVar6[3] = in_vr12;
    pfVar4 = (float *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
    *pfVar4 = fVar13;
    pfVar4[1] = fVar14;
    pfVar4[2] = fVar15;
    pfVar4[3] = fVar16;
  }
  else {
    FUN_8264a270(iVar8,sVar1,auStack_50);
    pfVar4 = (float *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
    fVar13 = *pfVar4;
    fVar14 = pfVar4[1];
    fVar15 = pfVar4[2];
    fVar16 = pfVar4[3];
  }
  auVar11 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
            (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
  iVar8 = *(int *)(*(int *)(iVar8 + 0x2c) + 0x24) +
          (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 4);
  auVar12 = vectorMultiplyAddFloatingPoint(auVar11,auVar11,in_vs45);
  pfVar4 = (float *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
  fVar17 = *pfVar4;
  fVar18 = pfVar4[1];
  fVar19 = pfVar4[2];
  fVar20 = pfVar4[3];
  uVar5 = in_r0 + iVar8 & 0xfffffff0;
  fVar3 = fVar13 * 0.0 + fVar14 * *(float *)(uVar5 + 4) + fVar15 * *(float *)(uVar5 + 8);
  auVar10 = vectorSubtractFloatingPoint(in_vs33,in_vs34);
  auVar12 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs43,auVar12);
  auVar12 = vectorMultiplyAddFloatingPoint(auVar11,auVar10,auVar12);
  auVar10 = vectorAddFloatingPoint(auVar12,auVar12);
  vectorAddFloatingPoint(in_vs39,auVar10);
  iVar2 = (int)param_3;
  puVar6 = (undefined4 *)(in_r0 + iVar2 & 0xfffffff0);
  *puVar6 = in_register_000101e0;
  puVar6[1] = in_register_000101e4;
  puVar6[2] = in_register_000101e8;
  puVar6[3] = in_vr30;
  auVar21 = *(undefined1 (*) [16])(in_r0 + iVar8 + 0x10 & 0xfffffff0);
  auVar10 = vectorSubtractFloatingPoint(in_vs56,in_vs59);
  vectorSubtractFloatingPoint(in_vs57,in_vs58);
  vectorMultiplyAddFloatingPoint(auVar12,auVar11,auVar10);
  auVar10._8_8_ = auVar21._8_8_;
  auVar10._4_4_ = fVar14 * fVar3 + auVar21._4_4_;
  auVar10._0_4_ = fVar13 * fVar3 + auVar21._0_4_;
  auVar11._0_8_ = auVar10._0_8_;
  auVar11._8_4_ = fVar15 * fVar3 + auVar21._8_4_;
  auVar11._12_4_ = fVar16 * fVar3 + auVar21._12_4_;
  auVar10 = vectorRotateLeftImmediateMaskInsert128(auVar11,in_vr23,1,0);
  *(undefined1 (*) [16])(iVar2 + 0x10U & 0xfffffff0) = auVar10;
  pfVar4 = (float *)(iVar8 + 0x20U & 0xfffffff0);
  fVar13 = pfVar4[1];
  fVar14 = pfVar4[2];
  fVar15 = pfVar4[3];
  pfVar7 = (float *)(iVar2 + 0x20U & 0xfffffff0);
  *pfVar7 = fVar17 * *pfVar4;
  pfVar7[1] = fVar18 * fVar13;
  pfVar7[2] = fVar19 * fVar14;
  pfVar7[3] = fVar20 * fVar15;
  return;
}

