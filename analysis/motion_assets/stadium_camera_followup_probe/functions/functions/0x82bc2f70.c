// rea decompile_all
// name: FUN_82bc2f70
// address: 0x82bc2f70
// body: available
// range: 0x82bc2f70-0x82bc318b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bc2f70(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  undefined1 auVar2 [12];
  float *pfVar3;
  undefined4 *puVar4;
  undefined1 auVar5 [12];
  undefined1 auVar6 [12];
  int in_r0;
  int iVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar12 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar13 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar14 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vr11 [16];
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  undefined1 auVar22 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_c0 [8];
  ulonglong uStack_b8;
  undefined1 auStack_b0 [12];
  undefined4 uStack_a4;
  undefined1 auStack_a0 [12];
  undefined4 uStack_94;
  undefined1 auStack_90 [12];
  undefined4 uStack_84;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined1 auStack_70 [112];
  undefined1 auVar17 [16];
  undefined1 auVar21 [16];
  
  iVar7 = FUN_82efc904();
  uStack_b8 = *(ulonglong *)(iVar7 + 0x2f8);
  auVar22 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs40);
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  auVar22 = vectorConvertFromSignedFixedPoint128(auVar22,1);
  altv207_13(in_vs32,in_vs40);
  auVar11._8_8_ = in_vr11._8_8_;
  auVar11._4_4_ = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
  auVar11._0_4_ = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
  auVar2._0_8_ = auVar11._0_8_;
  auVar2._8_4_ = (1.0 / SQRT(fVar1)) * (1.0 / SQRT(fVar1));
  auVar12._8_8_ = auVar2._4_8_ << 0x20;
  auVar11 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
  auVar14 = vectorMultiplyAddFloatingPoint(in_vs45,auVar11,in_vs45);
  auVar13 = vectorConditionalSelect(auVar14,in_vs42,in_vs39);
  pfVar3 = (float *)((uint)(auStack_c0 + in_r0) & 0xfffffff0);
  *pfVar3 = fVar1 * auVar22._0_4_;
  pfVar3[1] = fVar1 * auVar22._4_4_;
  pfVar3[2] = fVar1 * auVar22._8_4_;
  pfVar3[3] = fVar1 * auVar22._12_4_;
  altv207_13(in_vs32,in_vs37);
  puVar4 = (undefined4 *)((uint)(auStack_b0 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_00010390;
  puVar4[1] = in_register_00010394;
  puVar4[2] = in_register_00010398;
  puVar4[3] = in_vr57;
  uStack_a4 = 0;
  altv207_13(in_vs32,in_vs41);
  auVar12._4_4_ = in_vr63 * in_register_000103b8;
  auVar12._0_4_ = in_vr63 * in_vr59;
  auVar15._0_8_ = auVar12._0_8_;
  auVar15._8_4_ = in_vr63 * in_register_000103b4;
  auVar15._12_4_ = in_register_000103f4 * in_register_000103b8;
  auVar22._0_4_ = in_vr63;
  auVar22._4_4_ = in_vr63;
  auVar22._8_4_ = in_register_000103f4;
  auVar22._12_4_ = in_register_000103f8;
  auVar10._0_4_ = in_vr63;
  auVar10._4_4_ = in_vr63;
  auVar10._8_4_ = in_register_000103f4;
  auVar10._12_4_ = in_register_000103f8;
  auVar16._8_8_ = auVar22._8_8_ | auVar10._8_8_;
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(auVar14,in_vs41,in_vs43);
  *(undefined1 (*) [16])((uint)(auStack_c0 + in_r0) & 0xfffffff0) = auVar15;
  altv207_13(in_vs32,in_vs62);
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  auVar16._0_4_ = 1.0 / SQRT(fVar1);
  auVar16._4_4_ = 1.0 / SQRT(fVar1);
  auVar17._0_8_ = auVar16._0_8_;
  auVar17._8_4_ = 1.0 / SQRT(fVar1);
  auVar17._12_4_ = 1.0 / SQRT(fVar1);
  auVar10 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs42,in_vs32);
  auVar14 = vectorMultiplyAddFloatingPoint(auVar14,auVar10,auVar14);
  auVar18._8_8_ = auVar17._8_8_;
  auVar18._4_4_ = in_register_000103f4 * auVar16._4_4_;
  auVar18._0_4_ = in_register_000103f0 * auVar16._0_4_;
  auVar5._0_8_ = auVar18._0_8_;
  auVar5._8_4_ = in_register_000103f8 * auVar17._8_4_;
  auVar19._8_8_ = auVar5._4_8_ << 0x20;
  auVar22 = vectorConditionalSelect(auVar14,auVar12,auVar11);
  pfVar3 = (float *)((uint)(auStack_c0 + in_r0) & 0xfffffff0);
  *pfVar3 = auVar16._0_4_ * auVar16._0_4_;
  pfVar3[1] = auVar16._4_4_ * auVar16._4_4_;
  pfVar3[2] = auVar17._8_4_ * auVar17._8_4_;
  pfVar3[3] = auVar17._12_4_ * auVar17._12_4_;
  altv207_13(in_vs32,auVar11);
  uVar9 = *(undefined8 *)(iVar7 + 0x300);
  puVar4 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_00010360;
  puVar4[1] = in_register_00010364;
  puVar4[2] = in_register_00010368;
  puVar4[3] = in_vr54;
  uStack_84 = 0;
  altv207_13(in_vs32,in_vs60);
  auVar19._4_4_ = in_vr63;
  auVar19._0_4_ = in_vr63;
  auVar6._0_8_ = auVar19._0_8_;
  auVar6._8_4_ = in_register_000103f4;
  auVar20._8_8_ = auVar6._4_8_ << 0x20;
  auVar11 = vectorNegativeMultiplySubtractFloatingPoint(auVar14,auVar13,auVar12);
  pfVar3 = (float *)((uint)(auStack_c0 + in_r0) & 0xfffffff0);
  *pfVar3 = in_vr63 * in_vr63;
  pfVar3[1] = in_vr63 * in_vr63;
  pfVar3[2] = in_vr63 * in_register_000103f4;
  pfVar3[3] = in_register_000103f4 * in_register_000103f8;
  altv207_13(in_vs32,in_vs41);
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  uVar8 = *(undefined8 *)(iVar7 + 0x308);
  auVar20._0_4_ = 1.0 / SQRT(fVar1);
  auVar20._4_4_ = 1.0 / SQRT(fVar1);
  auVar21._0_8_ = auVar20._0_8_;
  auVar21._8_4_ = 1.0 / SQRT(fVar1);
  auVar21._12_4_ = 1.0 / SQRT(fVar1);
  auVar22 = vectorNegativeMultiplySubtractFloatingPoint(auVar22,auVar11,in_vs32);
  auVar22 = vectorMultiplyAddFloatingPoint(auVar14,auVar22,auVar14);
  vectorConditionalSelect(auVar22,auVar13,in_vs41);
  *(undefined1 (*) [16])((uint)(auStack_c0 + in_r0) & 0xfffffff0) = auVar21;
  uStack_b8 = uStack_b8 & 0xffffffff00000000;
  altv207_13(auVar22,auVar10);
  puVar4 = (undefined4 *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_00010330;
  puVar4[1] = in_register_00010334;
  puVar4[2] = in_register_00010338;
  puVar4[3] = in_vr51;
  uStack_94 = 0;
  _uStack_78 = CONCAT44((int)((ulonglong)uVar8 >> 0x20),0x3f800000);
  func_0x8279e918(auStack_70,auStack_b0,auStack_a0,uVar8,auStack_c0,uVar9,auStack_c0);
  func_0x82221ea8(param_2,auStack_70,param_2);
  iVar7 = (int)param_2;
  *(float *)(iVar7 + 4) = -*(float *)(iVar7 + 4);
  *(float *)(iVar7 + 8) = -*(float *)(iVar7 + 8);
  *(float *)(iVar7 + 0x10) = -*(float *)(iVar7 + 0x10);
  *(float *)(iVar7 + 0x20) = -*(float *)(iVar7 + 0x20);
  *(float *)(iVar7 + 0x30) = -*(float *)(iVar7 + 0x30);
  func_0x82221ea8(param_2,auStack_b0,param_2);
  return;
}

