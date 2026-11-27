// rea decompile_all
// name: FUN_82cbc3b8
// address: 0x82cbc3b8
// body: available
// range: 0x82cbc3b8-0x82cbc53f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82cbc3b8(double param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  float fVar1;
  float *pfVar2;
  int in_r0;
  double dVar3;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar4 [16];
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010360;
  undefined1 auVar5 [16];
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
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
  undefined8 uStack00000020;
  undefined8 uStack00000028;
  undefined8 uStack00000030;
  undefined8 uStack00000038;
  undefined8 uStack00000040;
  undefined8 uStack00000048;
  undefined1 auStack_30 [16];
  float local_20 [8];
  
  uStack00000020 = param_3;
  uStack00000028 = param_4;
  uStack00000030 = param_5;
  uStack00000038 = param_6;
  uStack00000040 = param_7;
  uStack00000048 = param_8;
  dVar3 = (double)func_0x82cbbf40();
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs41);
  pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
  *pfVar2 = in_register_000103e0 - in_register_000103f0;
  pfVar2[1] = in_register_000103e4 - in_register_000103f4;
  pfVar2[2] = in_register_000103e8 - in_register_000103f8;
  pfVar2[3] = in_vr62 - in_vr63;
  pfVar2 = (float *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
  *pfVar2 = in_register_000103d0 - in_register_000103f0;
  pfVar2[1] = in_register_000103d4 - in_register_000103f4;
  pfVar2[2] = in_register_000103d8 - in_register_000103f8;
  pfVar2[3] = in_vr61 - in_vr63;
  altv207_13(in_vs32,in_vs37);
  altv207_13(in_vs32,in_vs38);
  fVar1 = in_register_000103e0 * in_register_000103a0 + in_register_000103e4 * in_register_000103a4
          + in_register_000103e8 * in_register_000103a8;
  pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
  *pfVar2 = fVar1;
  pfVar2[1] = fVar1;
  pfVar2[2] = fVar1;
  pfVar2[3] = fVar1;
  fVar1 = local_20[0] / (float)(dVar3 * dVar3);
  pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
  *pfVar2 = in_register_000103e0;
  pfVar2[1] = in_register_000103e4;
  pfVar2[2] = in_register_000103e8;
  pfVar2[3] = in_vr62;
  if ((0.0 <= fVar1) && (fVar1 <= 1.0)) {
    auVar5 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    altv300_21(in_vs32,in_vs43);
    auVar4 = vectorConvertFromSignedFixedPoint128(auVar5,1);
    pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
    *pfVar2 = in_register_000103e0 * in_register_00010360;
    pfVar2[1] = in_register_000103e4 * in_register_00010360;
    pfVar2[2] = in_register_000103e8 * in_register_00010360;
    pfVar2[3] = in_vr62 * in_register_00010360;
    altv207_13(in_vs32,in_vs41);
    pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
    *pfVar2 = in_register_000103f0 + in_register_00010330;
    pfVar2[1] = in_register_000103f4 + in_register_00010334;
    pfVar2[2] = in_register_000103f8 + in_register_00010338;
    pfVar2[3] = in_vr63 + in_vr51;
    altv207_13(in_vs32,in_vs39);
    pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
    *pfVar2 = in_register_000103f0;
    pfVar2[1] = in_register_000103f4;
    pfVar2[2] = in_register_000103f8;
    pfVar2[3] = in_vr63;
    pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
    *pfVar2 = in_register_000103f0 - in_register_000103d0;
    pfVar2[1] = in_register_000103f4 - in_register_000103d4;
    pfVar2[2] = in_register_000103f8 - in_register_000103d8;
    pfVar2[3] = in_vr63 - in_vr61;
    altv207_13(in_vs32,in_vs36);
    fVar1 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    auVar5 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs42);
    auVar5 = vectorMultiplyAddFloatingPoint(in_vs32,auVar5,in_vs32);
    vectorConditionalSelect(auVar5,in_vs45,in_vs41);
    pfVar2 = (float *)((int)local_20 + in_r0 & 0xfffffff0);
    *pfVar2 = fVar1 * auVar4._0_4_;
    pfVar2[1] = fVar1 * auVar4._4_4_;
    pfVar2[2] = fVar1 * auVar4._8_4_;
    pfVar2[3] = fVar1 * auVar4._12_4_;
    if ((double)local_20[0] < param_1) {
      return 1;
    }
  }
  return 0;
}

