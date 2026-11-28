// rea decompile_all
// name: FUN_82b68a88
// address: 0x82b68a88
// body: available
// range: 0x82b68a88-0x82b68cfb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b68a88(int *param_1,undefined8 param_2,undefined8 param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined1 auVar5 [12];
  undefined1 auVar6 [12];
  float *pfVar7;
  undefined4 *puVar8;
  int in_r0;
  uint uVar9;
  int iVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  longlong lVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar14 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar15 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar16 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  undefined1 in_vr13 [16];
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  float in_register_00010310;
  float in_register_00010314;
  float in_register_00010318;
  float in_vr49;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010370;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  undefined1 auVar21 [16];
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  int iStack00000028;
  int iStack0000002c;
  undefined1 auStack_70 [8];
  undefined8 uStack_68;
  undefined8 local_60 [9];
  
  _iStack00000028 = param_3;
  uVar9 = func_0x82b66e30();
  if (uVar9 < 0x10) {
    param_1[0xc] = (int)(param_1 + uVar9 * 0x140 + 0x10);
    *(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + uVar9 * 0x140 + 0x10);
    *(undefined8 *)(param_1 + 10) = *(undefined8 *)(param_1 + uVar9 * 0x140 + 0x12);
    if (iStack00000028 == 0) {
      altv207_13(in_vs32,in_vs63);
      auVar14 = vectorSplatImmediateSignedWord128(1);
      fVar1 = in_register_000103e4 * in_register_000103e4 + 0.0 +
              in_register_000103e8 * in_register_000103e8;
      vectorSplatImmediateSignedWord128(0);
      auVar16 = vectorConvertFromSignedFixedPoint128(auVar14,1);
      auVar15 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs42);
      auVar14 = vectorMultiplyAddFloatingPoint(in_vs32,auVar15,in_vs32);
      vectorConditionalSelect(auVar14,in_vs45,in_vs41);
      pfVar7 = (float *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
      *pfVar7 = fVar1 * auVar16._0_4_;
      pfVar7[1] = fVar1 * auVar16._4_4_;
      pfVar7[2] = fVar1 * auVar16._8_4_;
      pfVar7[3] = fVar1 * auVar16._12_4_;
      altv207_13(auVar14,auVar15);
      pfVar7 = (float *)((int)param_1 + in_r0 + 0x20 & 0xfffffff0);
      *pfVar7 = in_register_000103a0;
      pfVar7[1] = in_register_000103a4;
      pfVar7[2] = in_register_000103a8;
      pfVar7[3] = in_vr58;
    }
    else if (((int *)*param_1)[0x165] != -1) {
      iVar10 = (**(code **)(*(int *)*param_1 + 8))();
      puVar11 = &uStack_68;
      puVar12 = (undefined8 *)(iVar10 + -8);
      lVar13 = 8;
      do {
        puVar12 = puVar12 + 1;
        puVar11 = puVar11 + 1;
        *puVar11 = *puVar12;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      altv207_13(in_vs32,in_vs63);
      auVar21 = vectorSplatImmediateSignedWord128(1);
      fVar1 = in_register_000103d0 * in_register_000103d0 +
              in_register_000103d4 * in_register_000103d4 +
              in_register_000103d8 * in_register_000103d8;
      vectorSplatImmediateSignedWord128(0);
      auVar18 = vectorConvertFromSignedFixedPoint128(auVar21,1);
      auVar17 = altv207_13(in_vs32,in_vs38);
      auVar15._0_4_ = 1.0 / SQRT(fVar1);
      auVar15._8_8_ = in_vr13._8_8_;
      auVar15._4_4_ = 1.0 / SQRT(fVar1);
      auVar5._0_8_ = auVar15._0_8_;
      auVar5._8_4_ = 1.0 / SQRT(fVar1);
      auVar19._8_8_ = auVar5._4_8_ << 0x20;
      auVar14 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
      auVar16 = vectorMultiplyAddFloatingPoint(in_vs45,auVar14,in_vs45);
      auVar19._4_4_ = in_register_000103d4 * auVar15._4_4_;
      auVar19._0_4_ = in_register_000103d0 * auVar15._0_4_;
      auVar6._0_8_ = auVar19._0_8_;
      auVar6._8_4_ = in_register_000103d8 * (1.0 / SQRT(fVar1));
      auVar20._8_8_ = auVar6._4_8_ << 0x20;
      auVar15 = vectorConditionalSelect(auVar16,in_vs42,in_vs40);
      pfVar7 = (float *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
      *pfVar7 = fVar1 * auVar18._0_4_;
      pfVar7[1] = fVar1 * auVar18._4_4_;
      pfVar7[2] = fVar1 * auVar18._8_4_;
      pfVar7[3] = fVar1 * auVar18._12_4_;
      altv207_13(in_vs32,in_vs39);
      pfVar7 = (float *)((int)param_1 + in_r0 + 0x20 & 0xfffffff0);
      *pfVar7 = in_register_000103a0;
      pfVar7[1] = in_register_000103a4;
      pfVar7[2] = in_register_000103a8;
      pfVar7[3] = in_vr58;
      if (iStack0000002c != 0) {
        altv207_13(in_vs32,in_vs43);
        altv300_21(in_vs32,in_vs40);
        pfVar7 = (float *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
        *pfVar7 = in_register_00010390 * in_register_00010370;
        pfVar7[1] = in_register_00010394 * in_register_00010370;
        pfVar7[2] = in_register_00010398 * in_register_00010370;
        pfVar7[3] = in_vr57 * in_register_00010370;
        altv207_13(in_vs32,in_vs39);
        pfVar7 = (float *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
        *pfVar7 = in_register_000103a0 + in_register_00010340;
        pfVar7[1] = in_register_000103a4 + in_register_00010344;
        pfVar7[2] = in_register_000103a8 + in_register_00010348;
        pfVar7[3] = in_vr58 + in_vr52;
        altv207_13(in_vs32,in_vs37);
        puVar8 = (undefined4 *)((int)param_1 + in_r0 + 0x20 & 0xfffffff0);
        *puVar8 = in_register_00010320;
        puVar8[1] = in_register_00010324;
        puVar8[2] = in_register_00010328;
        puVar8[3] = in_vr50;
      }
      altv207_13(in_vs32,auVar17);
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs42);
      altv207_13(in_vs32,auVar14);
      fVar2 = in_register_00010310 * in_register_000103d0 + in_register_00010314 * fVar1 +
              in_register_00010318 * auVar21._0_4_ + in_vr49 * in_register_000103f0;
      fVar3 = in_register_00010310 * in_register_000103d4 + in_register_00010314 * fVar1 +
              in_register_00010318 * auVar21._4_4_ + in_vr49 * in_register_000103f4;
      fVar4 = in_register_00010310 * in_register_000103d8 + in_register_00010314 * fVar1 +
              in_register_00010318 * auVar21._8_4_ + in_vr49 * in_register_000103f8;
      pfVar7 = (float *)((int)param_1 + in_r0 + 0x20 & 0xfffffff0);
      *pfVar7 = fVar2;
      pfVar7[1] = fVar3;
      pfVar7[2] = fVar4;
      pfVar7[3] = in_register_00010310 * in_vr61 + in_register_00010314 * fVar1 +
                  in_register_00010318 * auVar21._12_4_ + in_vr49 * in_vr63;
      fVar1 = fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4;
      auVar20._0_4_ = 1.0 / SQRT(fVar1);
      auVar20._4_4_ = 1.0 / SQRT(fVar1);
      auVar17._0_8_ = auVar20._0_8_;
      auVar17._8_4_ = 1.0 / SQRT(fVar1);
      auVar17._12_4_ = 1.0 / SQRT(fVar1);
      auVar15 = vectorNegativeMultiplySubtractFloatingPoint(auVar15,in_vs43,in_vs32);
      auVar15 = vectorMultiplyAddFloatingPoint(auVar16,auVar15,auVar16);
      vectorConditionalSelect(auVar15,in_vs42,auVar14);
      *(undefined1 (*) [16])((uint)(auStack_70 + in_r0) & 0xfffffff0) = auVar17;
      altv207_13(auVar15,in_vs39);
      pfVar7 = (float *)((int)param_1 + in_r0 + 0x20 & 0xfffffff0);
      *pfVar7 = in_register_000103f0;
      pfVar7[1] = in_register_000103f4;
      pfVar7[2] = in_register_000103f8;
      pfVar7[3] = in_vr63;
    }
  }
  return;
}

