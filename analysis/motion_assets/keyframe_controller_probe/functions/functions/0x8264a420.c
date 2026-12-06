// rea decompile_all
// name: FUN_8264a420
// address: 0x8264a420
// body: available
// range: 0x8264a420-0x8264a5d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8264a420(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  int iVar1;
  float fVar2;
  float *pfVar3;
  uint uVar4;
  undefined4 *puVar5;
  float *pfVar6;
  int in_r0;
  int iVar7;
  ulonglong uVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs33 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined4 in_register_00010000;
  float fVar12;
  undefined4 in_ACC;
  float fVar13;
  undefined4 in_register_00010008;
  float fVar14;
  undefined4 in_vr0;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  undefined4 in_register_000100c0;
  undefined4 in_register_000100c4;
  undefined4 in_register_000100c8;
  undefined4 in_vr12;
  undefined1 auVar20 [16];
  undefined1 in_vr23 [16];
  undefined4 in_register_000101e0;
  undefined4 in_register_000101e4;
  undefined4 in_register_000101e8;
  undefined4 in_vr30;
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [96];
  
  iVar7 = FUN_82efc90c();
  iVar1 = *(int *)((int)((param_2 & 0xffffffff) << 2) + *(int *)(iVar7 + 0x20));
  if ((-1 < iVar1) && (uVar8 = (ulonglong)*(uint *)(iVar1 * 4 + *(int *)(iVar7 + 8)), uVar8 != 0)) {
    func_0x825c8bf0(uVar8 + 0xe0);
    func_0x824b4588(param_4,auStack_60);
    func_0x8262a488(*(int *)(iVar7 + 0x2c),*(undefined4 *)(*(int *)(iVar7 + 0x2c) + 0x24),param_2,
                    param_4 + 0x20);
    return;
  }
  if (*(short *)(*(int *)(*(int *)(iVar7 + 0x2c) + 0xc) + (int)((param_2 & 0xffffffff) << 1)) < 0) {
    auVar9 = ZEXT416(0);
    in_vs32 = auVar9 | auVar9 << 0x20 | auVar9 << 0x40 | auVar9 << 0x60;
    puVar5 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_00010000;
    puVar5[1] = in_ACC;
    puVar5[2] = in_register_00010008;
    puVar5[3] = in_vr0;
    pfVar3 = (float *)((uint)(&UNK_820681d0 + in_r0) & 0xfffffff0);
    fVar12 = *pfVar3;
    fVar13 = pfVar3[1];
    fVar14 = pfVar3[2];
    fVar15 = pfVar3[3];
    puVar5 = (undefined4 *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000100c0;
    puVar5[1] = in_register_000100c4;
    puVar5[2] = in_register_000100c8;
    puVar5[3] = in_vr12;
    pfVar3 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
    *pfVar3 = fVar12;
    pfVar3[1] = fVar13;
    pfVar3[2] = fVar14;
    pfVar3[3] = fVar15;
  }
  else {
    FUN_8264a420(iVar7);
    pfVar3 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
    fVar12 = *pfVar3;
    fVar13 = pfVar3[1];
    fVar14 = pfVar3[2];
    fVar15 = pfVar3[3];
  }
  auVar10 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
            (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
  iVar7 = *(int *)(*(int *)(iVar7 + 0x2c) + 0x24) +
          (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 4);
  auVar11 = vectorMultiplyAddFloatingPoint(auVar10,auVar10,in_vs45);
  pfVar3 = (float *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
  fVar16 = *pfVar3;
  fVar17 = pfVar3[1];
  fVar18 = pfVar3[2];
  fVar19 = pfVar3[3];
  uVar4 = in_r0 + iVar7 & 0xfffffff0;
  fVar2 = fVar12 * 0.0 + fVar13 * *(float *)(uVar4 + 4) + fVar14 * *(float *)(uVar4 + 8);
  auVar9 = vectorSubtractFloatingPoint(in_vs33,in_vs34);
  auVar11 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs43,auVar11);
  auVar11 = vectorMultiplyAddFloatingPoint(auVar10,auVar9,auVar11);
  auVar9 = vectorAddFloatingPoint(auVar11,auVar11);
  vectorAddFloatingPoint(in_vs39,auVar9);
  iVar1 = (int)param_4;
  puVar5 = (undefined4 *)(in_r0 + iVar1 & 0xfffffff0);
  *puVar5 = in_register_000101e0;
  puVar5[1] = in_register_000101e4;
  puVar5[2] = in_register_000101e8;
  puVar5[3] = in_vr30;
  auVar20 = *(undefined1 (*) [16])(in_r0 + iVar7 + 0x10 & 0xfffffff0);
  auVar9 = vectorSubtractFloatingPoint(in_vs56,in_vs59);
  vectorSubtractFloatingPoint(in_vs57,in_vs58);
  vectorMultiplyAddFloatingPoint(auVar11,auVar10,auVar9);
  auVar9._8_8_ = auVar20._8_8_;
  auVar9._4_4_ = fVar13 * fVar2 + auVar20._4_4_;
  auVar9._0_4_ = fVar12 * fVar2 + auVar20._0_4_;
  auVar10._0_8_ = auVar9._0_8_;
  auVar10._8_4_ = fVar14 * fVar2 + auVar20._8_4_;
  auVar10._12_4_ = fVar15 * fVar2 + auVar20._12_4_;
  auVar9 = vectorRotateLeftImmediateMaskInsert128(auVar10,in_vr23,1,0);
  *(undefined1 (*) [16])(iVar1 + 0x10U & 0xfffffff0) = auVar9;
  pfVar3 = (float *)(iVar7 + 0x20U & 0xfffffff0);
  fVar12 = pfVar3[1];
  fVar13 = pfVar3[2];
  fVar14 = pfVar3[3];
  pfVar6 = (float *)(iVar1 + 0x20U & 0xfffffff0);
  *pfVar6 = fVar16 * *pfVar3;
  pfVar6[1] = fVar17 * fVar12;
  pfVar6[2] = fVar18 * fVar13;
  pfVar6[3] = fVar19 * fVar14;
  return;
}

