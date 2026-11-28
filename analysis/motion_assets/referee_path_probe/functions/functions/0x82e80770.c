// rea decompile_all
// name: FUN_82e80770
// address: 0x82e80770
// body: available
// range: 0x82e80770-0x82e808bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1ae2e2a436242ab18b6ded52df4233eaa20c095efc9b6a5f85c32fe8576f7042
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_path_probe/seeds.tsv (sha256 ec1ee93677d0c369ac4362cc26ac693d54a960618626f65cdbf8750286a84b3a: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e80770(void)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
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
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  undefined1 auVar6 [16];
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_30 [16];
  undefined1 local_20 [16];
  float local_10 [4];
  
  altv207_13(in_vs32,in_vs35);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs36);
  pfVar3 = (float *)((int)local_10 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103c0 - in_register_000103f0;
  pfVar3[1] = in_register_000103c4 - in_register_000103f4;
  pfVar3[2] = in_register_000103c8 - in_register_000103f8;
  pfVar3[3] = in_vr60 - in_vr63;
  altv207_13(in_vs32,in_vs35);
  puVar4 = (undefined4 *)((uint)(local_30 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_00010390;
  puVar4[1] = in_register_00010394;
  puVar4[2] = in_register_00010398;
  puVar4[3] = in_vr57;
  altv207_13(in_vs32,in_vs40);
  auVar6 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  pfVar3 = (float *)((int)local_10 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103a0 - in_register_000103f0;
  pfVar3[1] = in_register_000103a4 - in_register_000103f4;
  pfVar3[2] = in_register_000103a8 - in_register_000103f8;
  pfVar3[3] = in_vr58 - in_vr63;
  altv207_13(in_vs32,in_vs38);
  puVar4 = (undefined4 *)((uint)(local_20 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_00010360;
  puVar4[1] = in_register_00010364;
  puVar4[2] = in_register_00010368;
  puVar4[3] = in_vr54;
  fVar1 = in_register_000103e0 * in_register_000103e0 + in_register_000103e4 * in_register_000103e4
          + in_register_000103e8 * in_register_000103e8;
  altv207_13(in_vs32,in_vs36);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  vectorConvertFromSignedFixedPoint128(auVar6,1);
  auVar5 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,in_vs41,in_vs32);
  auVar6 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs39,in_vs32);
  auVar5 = vectorMultiplyAddFloatingPoint(in_vs45,auVar5,in_vs45);
  auVar6 = vectorMultiplyAddFloatingPoint(in_vs44,auVar6,in_vs44);
  vectorConditionalSelect(auVar5,in_vs38,in_vs36);
  vectorConditionalSelect(auVar6,in_vs43,in_vs37);
  pfVar3 = (float *)((int)local_10 + in_r0 & 0xfffffff0);
  *pfVar3 = 1.0 / SQRT(fVar1);
  pfVar3[1] = 1.0 / SQRT(fVar1);
  pfVar3[2] = 1.0 / SQRT(fVar1);
  pfVar3[3] = 1.0 / SQRT(fVar1);
  pfVar3 = (float *)((uint)(local_20 + in_r0) & 0xfffffff0);
  *pfVar3 = in_register_000103f0 * (1.0 / SQRT(fVar2));
  pfVar3[1] = in_register_000103f4 * (1.0 / SQRT(fVar2));
  pfVar3[2] = in_register_000103f8 * (1.0 / SQRT(fVar2));
  pfVar3[3] = in_vr63 * (1.0 / SQRT(fVar2));
  altv207_13(auVar6,in_vs42);
  altv207_13(auVar6,in_vs41);
  fVar1 = in_register_00010330 * in_register_00010320 + in_register_00010334 * in_register_00010324
          + in_register_00010338 * in_register_00010328;
  pfVar3 = (float *)((int)local_10 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar1;
  pfVar3[1] = fVar1;
  pfVar3[2] = fVar1;
  pfVar3[3] = fVar1;
  if (0.0 < local_10[0]) {
    return 1;
  }
  return 0;
}

