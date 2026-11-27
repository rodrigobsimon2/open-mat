// rea decompile_all
// name: FUN_82cbbcd8
// address: 0x82cbbcd8
// body: available
// range: 0x82cbbcd8-0x82cbbe03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82cbbcd8(void)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 auVar5 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar6 [16];
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float fVar7;
  float fVar9;
  float fVar10;
  undefined1 auVar8 [16];
  float local_40 [4];
  undefined1 local_30 [40];
  
  auVar8 = vectorSplatImmediateSignedWord128(1);
  altv207_13(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs43);
  vectorConvertFromSignedFixedPoint128(auVar8,1);
  vectorSplatImmediateSignedWord128(0);
  pfVar3 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103e0 - in_register_000103d0;
  pfVar3[1] = in_register_000103e4 - in_register_000103d4;
  pfVar3[2] = in_register_000103e8 - in_register_000103d8;
  pfVar3[3] = in_vr62 - in_vr61;
  altv207_13(in_vs32,in_vs41);
  puVar4 = (undefined4 *)((uint)(local_30 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_000103a0;
  puVar4[1] = in_register_000103a4;
  puVar4[2] = in_register_000103a8;
  puVar4[3] = in_vr58;
  altv207_13(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs37);
  fVar7 = auVar8._0_4_;
  fVar9 = auVar8._4_4_;
  fVar10 = auVar8._8_4_;
  fVar1 = fVar7 * fVar7 + fVar9 * fVar9 + fVar10 * fVar10;
  fVar2 = in_register_000103e0 * in_register_000103e0 + in_register_000103e4 * in_register_000103e4
          + in_register_000103e8 * in_register_000103e8;
  auVar5 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs40,in_vs32);
  auVar6 = vectorMultiplyAddFloatingPoint(in_vs45,auVar5,in_vs45);
  auVar5 = vectorNegativeMultiplySubtractFloatingPoint(in_vs39,in_vs38,in_vs32);
  auVar5 = vectorMultiplyAddFloatingPoint(in_vs44,auVar5,in_vs44);
  vectorConditionalSelect(auVar6,in_vs42,in_vs36);
  pfVar3 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
  *pfVar3 = 1.0 / SQRT(fVar2);
  pfVar3[1] = 1.0 / SQRT(fVar2);
  pfVar3[2] = 1.0 / SQRT(fVar2);
  pfVar3[3] = 1.0 / SQRT(fVar2);
  altv207_13(auVar5,in_vs43);
  vectorConditionalSelect(auVar5,in_vs43,in_vs37);
  pfVar3 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar7 * (1.0 / SQRT(fVar1));
  pfVar3[1] = fVar9 * (1.0 / SQRT(fVar1));
  pfVar3[2] = fVar10 * (1.0 / SQRT(fVar1));
  pfVar3[3] = auVar8._12_4_ * (1.0 / SQRT(fVar1));
  altv207_13(auVar5,in_vs40);
  fVar1 = in_register_00010370 * in_register_00010360 + in_register_00010374 * in_register_00010364
          + in_register_00010378 * in_register_00010368;
  pfVar3 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar1;
  pfVar3[1] = fVar1;
  pfVar3[2] = fVar1;
  pfVar3[3] = fVar1;
  return local_40[0] < 0.0;
}

