// rea decompile_all
// name: FUN_82239070
// address: 0x82239070
// body: available
// range: 0x82239070-0x822391fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82239070(undefined8 param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  undefined4 *puVar4;
  float *pfVar5;
  int iVar6;
  int in_r0;
  undefined4 *puVar7;
  int *piVar8;
  int iVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined4 in_register_00010230;
  undefined4 in_register_00010234;
  undefined4 in_register_00010238;
  undefined4 in_vr35;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  undefined1 auVar12 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined1 auStack_50 [80];
  
  puVar7 = (undefined4 *)FUN_82efc8fc();
  iVar9 = 0;
  piVar8 = puVar7 + 0x361;
  while( true ) {
    if (param_2 == *piVar8) {
      return iVar9;
    }
    if (*piVar8 == -1) break;
    iVar9 = iVar9 + 1;
    piVar8 = piVar8 + 0x34;
    if (0xe < iVar9) {
      return -1;
    }
  }
  puVar7[iVar9 * 0x34 + 0x361] = param_2;
  (**(code **)(*(int *)*puVar7 + 4))();
  auVar11 = altv207_13(in_vs32,in_vs35);
  altv207_13(in_vs35,in_vs58);
  altv207_13(in_vs35,in_vs59);
  auVar10 = altv207_13(in_vs35,in_vs60);
  puVar4 = (undefined4 *)(in_r0 + (int)(puVar7 + iVar9 * 0x34 + 0x330) & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  puVar4 = (undefined4 *)((uint)(puVar7 + iVar9 * 0x34 + 0x334) & 0xfffffff0);
  *puVar4 = in_register_000103e0;
  puVar4[1] = in_register_000103e4;
  puVar4[2] = in_register_000103e8;
  puVar4[3] = in_vr62;
  puVar4 = (undefined4 *)((uint)(puVar7 + iVar9 * 0x34 + 0x338) & 0xfffffff0);
  *puVar4 = in_register_000103d0;
  puVar4[1] = in_register_000103d4;
  puVar4[2] = in_register_000103d8;
  puVar4[3] = in_vr61;
  puVar4 = (undefined4 *)((uint)(puVar7 + iVar9 * 0x34 + 0x33c) & 0xfffffff0);
  *puVar4 = in_register_000103c0;
  puVar4[1] = in_register_000103c4;
  puVar4[2] = in_register_000103c8;
  puVar4[3] = in_vr60;
  func_0x8279ed50(puVar7 + iVar9 * 0x34 + 0x330,puVar7 + (iVar9 + 0x10) * 0x34);
  auVar12 = vectorSplatImmediateSignedWord128(1);
  iVar6 = iVar9 * 0xd0 + 0xd10;
  vectorSplatImmediateSignedWord128(0);
  auVar12 = vectorConvertFromSignedFixedPoint128(auVar12,1);
  puVar7[iVar9 * 0x34 + 0x344] = 0x3f800000;
  puVar7[iVar9 * 0x34 + 0x345] = 0;
  puVar7[iVar9 * 0x34 + 0x346] = 0;
  puVar7[iVar9 * 0x34 + 0x347] = 0;
  altv207_13(auVar11,auVar10);
  altv207_13(auVar11,in_vs58);
  altv207_13(in_vs32,in_vs43);
  altv207_13(auVar11,in_vs59);
  altv207_13(in_vs32,auVar11);
  fVar1 = in_register_00010370 * in_register_00010380 + in_register_00010374 * in_register_00010350
          + in_register_00010378 * in_register_00010390 + in_vr55 * in_register_00010360;
  fVar2 = in_register_00010370 * in_register_00010384 + in_register_00010374 * in_register_00010354
          + in_register_00010378 * in_register_00010394 + in_vr55 * in_register_00010364;
  fVar3 = in_register_00010370 * in_register_00010388 + in_register_00010374 * in_register_00010358
          + in_register_00010378 * in_register_00010398 + in_vr55 * in_register_00010368;
  pfVar5 = (float *)((int)puVar7 + in_r0 + iVar6 & 0xfffffff0);
  *pfVar5 = fVar1;
  pfVar5[1] = fVar2;
  pfVar5[2] = fVar3;
  pfVar5[3] = in_register_00010370 * in_vr56 + in_register_00010374 * in_vr53 +
              in_register_00010378 * in_vr57 + in_vr55 * in_vr54;
  fVar1 = fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3;
  auVar10 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar10 = vectorMultiplyAddFloatingPoint(in_vs32,auVar10,in_vs32);
  vectorConditionalSelect(auVar10,in_vs43,in_vs41);
  pfVar5 = (float *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
  *pfVar5 = fVar1 * auVar12._0_4_;
  pfVar5[1] = fVar1 * auVar12._4_4_;
  pfVar5[2] = fVar1 * auVar12._8_4_;
  pfVar5[3] = fVar1 * auVar12._12_4_;
  altv207_13(auVar10,in_vs37);
  puVar7 = (undefined4 *)((int)puVar7 + in_r0 + iVar6 & 0xfffffff0);
  *puVar7 = in_register_00010230;
  puVar7[1] = in_register_00010234;
  puVar7[2] = in_register_00010238;
  puVar7[3] = in_vr35;
  return iVar9;
}

