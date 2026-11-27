// rea decompile_all
// name: FUN_82cbbff8
// address: 0x82cbbff8
// body: available
// range: 0x82cbbff8-0x82cbc1df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbbff8(void)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int in_r0;
  undefined8 *puVar5;
  undefined4 in_r6;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined4 in_register_000100d0;
  undefined4 in_register_000100d4;
  undefined4 in_register_000100d8;
  undefined4 in_vr13;
  undefined4 in_register_000102a0;
  undefined4 in_register_000102a4;
  undefined4 in_register_000102a8;
  undefined4 in_vr42;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  float in_register_000102f0;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  undefined1 auVar9 [16];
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
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [16];
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  
  puVar5 = (undefined8 *)FUN_82efc90c();
  altv207_13(in_vs32,in_vs40);
  auVar7 = altv207_13(in_vs32,in_vs42);
  auVar9 = vectorSplatImmediateSignedWord128(1);
  altv207_13(in_vs32,in_vs43);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs41);
  pfVar3 = (float *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
  *pfVar3 = in_register_00010390 - in_register_000103f0;
  pfVar3[1] = in_register_00010394 - in_register_000103f4;
  pfVar3[2] = in_register_00010398 - in_register_000103f8;
  pfVar3[3] = in_vr57 - in_vr63;
  vectorConvertFromSignedFixedPoint128(auVar9,1);
  pfVar3 = (float *)((int)&local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103e0 - in_register_000103f0;
  pfVar3[1] = in_register_000103e4 - in_register_000103f4;
  pfVar3[2] = in_register_000103e8 - in_register_000103f8;
  pfVar3[3] = in_vr62 - in_vr63;
  altv207_13(in_vs32,in_vs36);
  pfVar3 = (float *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
  *pfVar3 = in_register_000103d0 - in_register_000103f0;
  pfVar3[1] = in_register_000103d4 - in_register_000103f4;
  pfVar3[2] = in_register_000103d8 - in_register_000103f8;
  pfVar3[3] = in_vr61 - in_vr63;
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  pfVar3 = (float *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
  *pfVar3 = in_register_000103d0 - in_register_000103e0;
  pfVar3[1] = in_register_000103d4 - in_register_000103e4;
  pfVar3[2] = in_register_000103d8 - in_register_000103e8;
  pfVar3[3] = in_vr61 - in_vr62;
  auVar9 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs44,in_vs41);
  auVar6 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs42,in_vs40);
  puVar4 = (undefined4 *)((int)&local_30 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000100d0;
  puVar4[1] = in_register_000100d4;
  puVar4[2] = in_register_000100d8;
  puVar4[3] = in_vr13;
  pfVar3 = (float *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
  *pfVar3 = in_vr63 * in_vr63;
  pfVar3[1] = in_vr63 * in_vr63;
  pfVar3[2] = in_vr63 * in_register_000103f4;
  pfVar3[3] = in_register_000103f4 * in_register_000103f8;
  auVar8 = altv207_13(in_vs32,in_vs38);
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  altv207_13(in_vs32,auVar8);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  auVar8 = vectorNegativeMultiplySubtractFloatingPoint(in_vs38,in_vs39,in_vs32);
  auVar9 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,auVar9,in_vs32);
  auVar8 = vectorMultiplyAddFloatingPoint(auVar6,auVar8,auVar6);
  auVar9 = vectorMultiplyAddFloatingPoint(in_vs44,auVar9,in_vs44);
  altv207_13(auVar9,in_vs36);
  vectorConditionalSelect(auVar8,in_vs42,in_vs36);
  pfVar3 = (float *)((int)&local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = 1.0 / SQRT(fVar2);
  pfVar3[1] = 1.0 / SQRT(fVar2);
  pfVar3[2] = 1.0 / SQRT(fVar2);
  pfVar3[3] = 1.0 / SQRT(fVar2);
  vectorConditionalSelect(auVar9,in_vs43,in_vs37);
  pfVar3 = (float *)((int)&local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar1 * (1.0 / SQRT(fVar1));
  pfVar3[1] = fVar1 * (1.0 / SQRT(fVar1));
  pfVar3[2] = fVar1 * (1.0 / SQRT(fVar1));
  pfVar3[3] = fVar1 * (1.0 / SQRT(fVar1));
  altv300_21(auVar9,auVar7);
  pfVar3 = (float *)((int)&local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_00010300 * in_register_000102f0;
  pfVar3[1] = in_register_00010304 * in_register_000102f0;
  pfVar3[2] = in_register_00010308 * in_register_000102f0;
  pfVar3[3] = in_vr48 * in_register_000102f0;
  altv207_13(auVar9,in_vs42);
  pfVar3 = (float *)((int)&local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103e0 + in_register_000102c0;
  pfVar3[1] = in_register_000103e4 + in_register_000102c4;
  pfVar3[2] = in_register_000103e8 + in_register_000102c8;
  pfVar3[3] = in_vr62 + in_vr44;
  altv207_13(auVar9,in_vs40);
  puVar4 = (undefined4 *)((int)&local_30 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000102a0;
  puVar4[1] = in_register_000102a4;
  puVar4[2] = in_register_000102a8;
  puVar4[3] = in_vr42;
  *puVar5 = CONCAT44(local_30,uStack_2c);
  puVar5[1] = CONCAT44(local_28,in_r6);
  return;
}

