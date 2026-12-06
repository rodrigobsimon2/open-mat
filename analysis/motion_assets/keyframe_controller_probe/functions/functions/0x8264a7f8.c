// rea decompile_all
// name: FUN_8264a7f8
// address: 0x8264a7f8
// body: available
// range: 0x8264a7f8-0x8264a9ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8264a7f8(undefined8 param_1,undefined8 param_2,longlong param_3)

{
  int iVar1;
  int iVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int iVar5;
  float *pfVar6;
  int iVar7;
  undefined8 in_r0;
  int iVar8;
  ulonglong uVar9;
  int iVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  undefined8 extraout_f1;
  double dVar14;
  undefined8 uVar15;
  undefined1 in_vs32 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar18 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float in_register_000100b0;
  float in_register_000100b4;
  float in_register_000100b8;
  float in_vr11;
  undefined1 in_vr13 [16];
  undefined1 auVar27 [16];
  undefined1 in_vr24 [16];
  undefined4 in_register_000101f0;
  undefined4 in_register_000101f4;
  undefined4 in_register_000101f8;
  undefined4 in_vr31;
  undefined1 auStack_f0 [16];
  undefined1 auStack_e0 [16];
  float afStack_d0 [4];
  undefined1 auStack_c0 [192];
  
  iVar8 = FUN_82efc8e8();
  lVar12 = 0;
  iVar1 = *(int *)(*(int *)(iVar8 + 0x2c) + 0x1c);
  if (0 < iVar1) {
    iVar10 = 0;
    iVar11 = 0;
    dVar14 = 1.0;
    lVar13 = param_3 + 0x20;
    uVar15 = extraout_f1;
    do {
      iVar2 = *(int *)(iVar11 + *(int *)(iVar8 + 0x20));
      if (iVar2 < 0) {
LAB_8264a8b4:
        if (*(short *)(*(int *)(*(int *)(iVar8 + 0x2c) + 0xc) + iVar10) < 0) {
          afStack_d0[0] = (float)dVar14;
          auVar16 = ZEXT416(0);
          in_vs45 = auVar16 | auVar16 << 0x20 | auVar16 << 0x40 | auVar16 << 0x60;
          iVar2 = (int)in_r0;
          pfVar3 = (float *)((uint)(&UNK_820681d0 + iVar2) & 0xfffffff0);
          fVar19 = *pfVar3;
          fVar20 = pfVar3[1];
          fVar21 = pfVar3[2];
          fVar22 = pfVar3[3];
          *(undefined1 (*) [16])((uint)(auStack_f0 + iVar2) & 0xfffffff0) = in_vr13;
          pfVar3 = (float *)((uint)(auStack_e0 + iVar2) & 0xfffffff0);
          *pfVar3 = fVar19;
          pfVar3[1] = fVar20;
          pfVar3[2] = fVar21;
          pfVar3[3] = fVar22;
          pfVar3 = (float *)((int)afStack_d0 + iVar2 & 0xfffffff0);
          *pfVar3 = in_register_000100b0;
          pfVar3[1] = in_register_000100b4;
          pfVar3[2] = in_register_000100b8;
          pfVar3[3] = in_vr11;
        }
        else {
          FUN_8264a420(uVar15,iVar8);
          pfVar3 = (float *)((uint)(auStack_e0 + (int)in_r0) & 0xfffffff0);
          fVar19 = *pfVar3;
          fVar20 = pfVar3[1];
          fVar21 = pfVar3[2];
          fVar22 = pfVar3[3];
        }
        auVar17 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                  (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
        auVar16 = vectorMultiplyAddFloatingPoint(auVar17,auVar17,in_vs45);
        iVar2 = (int)in_r0;
        pfVar3 = (float *)((int)afStack_d0 + iVar2 & 0xfffffff0);
        fVar23 = *pfVar3;
        fVar24 = pfVar3[1];
        fVar25 = pfVar3[2];
        fVar26 = pfVar3[3];
        iVar7 = (int)lVar13;
        iVar5 = *(int *)(*(int *)(iVar8 + 0x2c) + 0x24) + (-0x20 - (int)param_3) + iVar7;
        pfVar3 = (float *)(iVar2 + iVar5 & 0xfffffff0);
        in_register_000100b0 = *pfVar3 * in_register_000100b0;
        in_register_000100b4 = pfVar3[1] * in_register_000100b4;
        in_register_000100b8 = pfVar3[2] * in_register_000100b8;
        in_vr11 = pfVar3[3] * in_vr11;
        auVar16 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs45,auVar16);
        auVar18 = vectorSubtractFloatingPoint(in_vs34,in_vs35);
        auVar18 = vectorMultiplyAddFloatingPoint(auVar17,auVar18,auVar16);
        auVar16 = vectorAddFloatingPoint(auVar18,auVar18);
        vectorAddFloatingPoint(in_vs40,auVar16);
        puVar4 = (undefined4 *)(iVar7 - 0x20U & 0xfffffff0);
        *puVar4 = in_register_000101f0;
        puVar4[1] = in_register_000101f4;
        puVar4[2] = in_register_000101f8;
        puVar4[3] = in_vr31;
        auVar27 = *(undefined1 (*) [16])(iVar2 + iVar5 + 0x10 & 0xfffffff0);
        auVar16 = vectorSubtractFloatingPoint(in_vs57,in_vs60);
        vectorSubtractFloatingPoint(in_vs58,in_vs59);
        in_vs45 = vectorMultiplyAddFloatingPoint(auVar18,auVar17,auVar16);
        auVar16._8_8_ = auVar27._8_8_;
        auVar16._4_4_ = fVar20 * in_register_000100b4 + auVar27._4_4_;
        auVar16._0_4_ = fVar19 * in_register_000100b0 + auVar27._0_4_;
        auVar17._0_8_ = auVar16._0_8_;
        auVar17._8_4_ = fVar21 * in_register_000100b8 + auVar27._8_4_;
        auVar17._12_4_ = fVar22 * in_vr11 + auVar27._12_4_;
        in_vr13 = vectorRotateLeftImmediateMaskInsert128(auVar17,in_vr24,1,0);
        *(undefined1 (*) [16])(iVar7 - 0x10U & 0xfffffff0) = in_vr13;
        pfVar3 = (float *)(iVar5 + 0x20U & 0xfffffff0);
        fVar19 = pfVar3[1];
        fVar20 = pfVar3[2];
        fVar21 = pfVar3[3];
        pfVar6 = (float *)(iVar2 + iVar7 & 0xfffffff0);
        *pfVar6 = fVar23 * *pfVar3;
        pfVar6[1] = fVar24 * fVar19;
        pfVar6[2] = fVar25 * fVar20;
        pfVar6[3] = fVar26 * fVar21;
      }
      else {
        uVar9 = (ulonglong)*(uint *)(iVar2 * 4 + *(int *)(iVar8 + 8));
        if (uVar9 == 0) goto LAB_8264a8b4;
        func_0x825c8bf0(uVar15,uVar9 + 0xe0);
        func_0x824b4588(lVar13 + -0x20,auStack_c0);
        func_0x8262a488(*(int *)(iVar8 + 0x2c),*(undefined4 *)(*(int *)(iVar8 + 0x2c) + 0x24),lVar12
                        ,lVar13);
      }
      lVar12 = lVar12 + 1;
      iVar11 = iVar11 + 4;
      iVar10 = iVar10 + 2;
      lVar13 = lVar13 + 0x30;
    } while ((int)lVar12 < iVar1);
  }
  return;
}

