// rea decompile_all
// name: FUN_82d52438
// address: 0x82d52438
// body: available
// range: 0x82d52438-0x82d52667 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82d52438(void)

{
  float fVar1;
  undefined4 *puVar2;
  float *pfVar3;
  int *piVar4;
  int in_r0;
  undefined4 *puVar5;
  int iVar6;
  undefined4 uVar7;
  ulonglong in_r6;
  int iVar8;
  longlong lVar9;
  double dVar10;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar12 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar13 [16];
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  float in_register_00010280;
  float in_register_00010284;
  float in_register_00010288;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined1 auVar14 [16];
  undefined1 auStack_90 [64];
  undefined1 auStack_50 [80];
  
  puVar5 = (undefined4 *)FUN_82efc900();
  dVar10 = 1.0;
  func_0x82d00470(0x3ff0000000000000);
  *puVar5 = &PTR_FUN_8214f4d8;
  if ((in_r6 & 0xffffffff) < 0x5555556) {
    lVar9 = (in_r6 + (in_r6 & 0x7fffffff) * 2 & 0xfffffff) << 4;
  }
  else {
    lVar9 = -1;
  }
  iVar6 = func_0x8279d3b0();
  if (iVar6 == 0) {
    uVar7 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar7 = func_0x8279cf88(lVar9);
  }
  puVar5[0x25] = (int)in_r6;
  puVar5[0x24] = uVar7;
  if (0 < (int)in_r6) {
    auVar14 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    iVar6 = 0;
    auVar13 = vectorConvertFromSignedFixedPoint128(auVar14,1);
    do {
      altv207_13(in_vs32,in_vs37);
      altv207_13(in_vs42,in_vs36);
      puVar2 = (undefined4 *)(iVar6 + puVar5[0x24] & 0xfffffff0);
      *puVar2 = in_register_000103d0;
      puVar2[1] = in_register_000103d4;
      puVar2[2] = in_register_000103d8;
      puVar2[3] = in_vr61;
      iVar8 = iVar6 + puVar5[0x24];
      auVar12 = altv207_13(in_vs32,in_vs41);
      altv207_13(in_vs41,in_vs62);
      altv207_13(in_vs41,in_vs35);
      altv207_13(in_vs41,in_vs36);
      *(float *)(iVar8 + 0x10) = (float)dVar10;
      *(undefined4 *)(iVar8 + 0x14) = 0;
      *(undefined4 *)(iVar8 + 0x18) = 0;
      *(float *)(iVar8 + 0x1c) = (float)dVar10;
      iVar8 = puVar5[0x24];
      puVar2 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
      *puVar2 = in_register_00010370;
      puVar2[1] = in_register_00010374;
      puVar2[2] = in_register_00010378;
      puVar2[3] = in_vr55;
      *(undefined1 (*) [16])((uint)(auStack_50 + in_r0) & 0xfffffff0) = auVar14;
      altv207_13(in_vs32,in_vs42);
      pfVar3 = (float *)(in_r0 + iVar6 + iVar8 + 0x10 & 0xfffffff0);
      *pfVar3 = in_register_00010300 * in_register_000103c0 +
                in_register_00010304 * in_register_000103b0 +
                in_register_00010308 * in_register_00010390 + in_vr48 * auVar14._0_4_;
      pfVar3[1] = in_register_00010300 * in_register_000103c4 +
                  in_register_00010304 * in_register_000103b4 +
                  in_register_00010308 * in_register_00010394 + in_vr48 * auVar14._4_4_;
      pfVar3[2] = in_register_00010300 * in_register_000103c8 +
                  in_register_00010304 * in_register_000103b8 +
                  in_register_00010308 * in_register_00010398 + in_vr48 * auVar14._8_4_;
      pfVar3[3] = in_register_00010300 * in_vr60 + in_register_00010304 * in_vr59 +
                  in_register_00010308 * in_vr57 + in_vr48 * auVar14._12_4_;
      iVar8 = iVar6 + puVar5[0x24];
      iVar6 = iVar6 + 0x30;
      auVar11 = altv207_13(in_vs32,in_vs42);
      fVar1 = in_register_00010280 * in_register_00010280 +
              in_register_00010284 * in_register_00010284 +
              in_register_00010288 * in_register_00010288;
      in_vs41 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs41,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,auVar11);
      pfVar3 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *pfVar3 = fVar1 * auVar13._0_4_;
      pfVar3[1] = fVar1 * auVar13._4_4_;
      pfVar3[2] = fVar1 * auVar13._8_4_;
      pfVar3[3] = fVar1 * auVar13._12_4_;
      altv207_13(in_vs32,auVar12);
      puVar2 = (undefined4 *)(in_r0 + iVar8 + 0x10 & 0xfffffff0);
      *puVar2 = in_register_00010260;
      puVar2[1] = in_register_00010264;
      puVar2[2] = in_register_00010268;
      puVar2[3] = in_vr38;
      in_r6 = in_r6 - 1;
    } while (in_r6 != 0);
  }
  iVar6 = 0;
  if (0 < (int)puVar5[0x18]) {
    iVar8 = 0;
    do {
      iVar6 = iVar6 + 1;
      piVar4 = (int *)(iVar8 + puVar5[0x19]);
      iVar8 = iVar8 + 4;
      *(uint *)(*piVar4 + 0x74) = *(uint *)(*piVar4 + 0x74) & 0xffff7fff;
    } while (iVar6 < (int)puVar5[0x18]);
  }
  return puVar5;
}

