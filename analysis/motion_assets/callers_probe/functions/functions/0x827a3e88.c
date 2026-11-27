// rea decompile_all
// name: FUN_827a3e88
// address: 0x827a3e88
// body: available
// range: 0x827a3e88-0x827a3f73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827a3e88(double param_1,float *param_2,undefined8 *param_3)

{
  float fVar1;
  float *pfVar2;
  undefined4 *puVar3;
  int in_r0;
  double dVar4;
  double dVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar6 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar7 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined1 auVar8 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  undefined8 uStack_30;
  ulonglong uStack_28;
  
  uStack_30 = *param_3;
  uStack_28 = param_3[1];
  auVar8 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs40);
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  auVar7 = vectorConvertFromSignedFixedPoint128(auVar8,1);
  auVar8 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs43);
  dVar5 = (double)(float)(param_1 * 0.5);
  auVar6 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar8 = vectorMultiplyAddFloatingPoint(auVar8,auVar6,auVar8);
  vectorConditionalSelect(auVar8,in_vs43,in_vs41);
  pfVar2 = (float *)((int)&uStack_30 + in_r0 & 0xfffffff0);
  *pfVar2 = fVar1 * auVar7._0_4_;
  pfVar2[1] = fVar1 * auVar7._4_4_;
  pfVar2[2] = fVar1 * auVar7._8_4_;
  pfVar2[3] = fVar1 * auVar7._12_4_;
  uStack_28 = uStack_28 & 0xffffffff00000000;
  altv207_13(auVar8,in_vs36);
  puVar3 = (undefined4 *)(in_r0 + (int)&uStack_30 & 0xfffffff0);
  *puVar3 = in_register_000103c0;
  puVar3[1] = in_register_000103c4;
  puVar3[2] = in_register_000103c8;
  puVar3[3] = in_vr60;
  dVar4 = (double)FUN_82efdb78(dVar5,&uStack_30,&uStack_30);
  fVar1 = (float)dVar4;
  *param_2 = uStack_30._0_4_ * fVar1;
  param_2[1] = uStack_30._4_4_ * fVar1;
  param_2[2] = uStack_28._0_4_ * fVar1;
  dVar4 = (double)FUN_82efdc58(dVar5);
  param_2[3] = (float)dVar4;
  return;
}

