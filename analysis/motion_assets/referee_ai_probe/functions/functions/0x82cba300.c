// rea decompile_all
// name: FUN_82cba300
// address: 0x82cba300
// body: available
// range: 0x82cba300-0x82cba53f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82cba300(void)

{
  uint uVar1;
  int iVar2;
  float fVar3;
  float *pfVar4;
  undefined4 *puVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  double dVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar11 [16];
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010380;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float fVar12;
  float fVar14;
  float fVar15;
  undefined1 auVar13 [16];
  ulonglong local_a0 [2];
  undefined1 auStack_90 [16];
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  
  iVar6 = FUN_82efc8f0();
  local_70 = *(undefined8 *)(iVar6 + 0x50);
  local_68 = *(undefined8 *)(iVar6 + 0x58);
  func_0x82d68f60(auStack_90);
  auVar13 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  iVar7 = *(int *)(iVar6 + 0x7518);
  iVar2 = *(int *)(iVar6 + 0x751c);
  auVar11 = vectorConvertFromSignedFixedPoint128(auVar13,1);
  altv207_13(in_vs32,in_vs58);
  altv207_13(in_vs32,in_vs39);
  fVar12 = auVar13._0_4_;
  fVar14 = auVar13._4_4_;
  fVar15 = auVar13._8_4_;
  fVar3 = fVar12 * fVar12 + fVar14 * fVar14 + fVar15 * fVar15;
  auVar9 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
  auVar10 = vectorMultiplyAddFloatingPoint(in_vs45,auVar9,in_vs45);
  auVar13 = vectorConditionalSelect(auVar10,in_vs42,in_vs40);
  pfVar4 = (float *)((int)local_a0 + in_r0 & 0xfffffff0);
  *pfVar4 = fVar3 * auVar11._0_4_;
  pfVar4[1] = fVar3 * auVar11._4_4_;
  pfVar4[2] = fVar3 * auVar11._8_4_;
  pfVar4[3] = fVar3 * auVar11._12_4_;
  auVar11 = altv207_13(in_vs32,in_vs36);
  pfVar4 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
  *pfVar4 = in_register_000103e0;
  pfVar4[1] = in_register_000103e4;
  pfVar4[2] = in_register_000103e8;
  pfVar4[3] = in_vr62;
  local_a0[0] = *(ulonglong *)(iVar7 + 0x50);
  local_78 = *(undefined8 *)(iVar2 + 0x58);
  local_a0[1] = *(ulonglong *)(iVar7 + 0x58);
  local_80 = *(undefined8 *)(iVar2 + 0x50);
  altv300_21(in_vs32,auVar11);
  altv207_13(in_vs32,in_vs37);
  auVar11 = altv207_13(in_vs32,in_vs39);
  pfVar4 = (float *)((int)local_a0 + in_r0 & 0xfffffff0);
  *pfVar4 = in_register_000103a0 + in_register_00010390;
  pfVar4[1] = in_register_000103a4 + in_register_00010394;
  pfVar4[2] = in_register_000103a8 + in_register_00010398;
  pfVar4[3] = in_vr58 + in_vr57;
  altv207_13(in_vs32,in_vs60);
  pfVar4 = (float *)((int)local_a0 + in_r0 & 0xfffffff0);
  *pfVar4 = in_register_00010350 * in_register_00010380;
  pfVar4[1] = in_register_00010354 * in_register_00010380;
  pfVar4[2] = in_register_00010358 * in_register_00010380;
  pfVar4[3] = in_vr53 * in_register_00010380;
  altv207_13(in_vs32,auVar11);
  pfVar4 = (float *)((int)local_a0 + in_r0 & 0xfffffff0);
  *pfVar4 = in_register_00010330 - in_register_000103b0;
  pfVar4[1] = in_register_00010334 - in_register_000103b4;
  pfVar4[2] = in_register_00010338 - in_register_000103b8;
  pfVar4[3] = in_vr51 - in_vr59;
  altv207_13(in_vs32,in_vs55);
  puVar5 = (undefined4 *)((int)local_a0 + in_r0 & 0xfffffff0);
  *puVar5 = in_register_00010310;
  puVar5[1] = in_register_00010314;
  puVar5[2] = in_register_00010318;
  puVar5[3] = in_vr49;
  local_a0[0] = local_a0[0] & 0xffffffff00000000;
  altv207_13(in_vs32,in_vs36);
  fVar3 = fVar12 * fVar12 + fVar14 * fVar14 + fVar15 * fVar15;
  auVar13 = vectorNegativeMultiplySubtractFloatingPoint(auVar13,in_vs43,in_vs32);
  auVar13 = vectorMultiplyAddFloatingPoint(auVar10,auVar13,auVar10);
  vectorConditionalSelect(auVar13,in_vs42,auVar9);
  pfVar4 = (float *)(in_r0 + (int)local_a0 & 0xfffffff0);
  *pfVar4 = 1.0 / SQRT(fVar3);
  pfVar4[1] = 1.0 / SQRT(fVar3);
  pfVar4[2] = 1.0 / SQRT(fVar3);
  pfVar4[3] = 1.0 / SQRT(fVar3);
  local_a0[1] = local_a0[1] & 0xffffffff00000000;
  altv207_13(auVar13,in_vs43);
  fVar3 = in_register_000102f0 * in_register_000103e0 + in_register_000102f4 * in_register_000103e4
          + in_register_000102f8 * in_register_000103e8;
  pfVar4 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
  *pfVar4 = fVar3;
  pfVar4[1] = fVar3;
  pfVar4[2] = fVar3;
  pfVar4[3] = fVar3;
  dVar8 = (double)func_0x824bf0d0(local_a0,local_a0,0xffffffff82180000,local_80,&local_80);
  fVar3 = (float)(dVar8 * 57.2957763671875);
  if (fVar3 < 0.0) {
    fVar3 = -fVar3;
  }
  if (20.0 < fVar3) {
    iVar7 = *(int *)(iVar6 + 0x7680) + 1;
  }
  else {
    iVar7 = 0;
  }
  *(int *)(iVar6 + 0x7680) = iVar7;
  uVar1 = (uint)(DAT_833c80f0 * DAT_8333a044 * 30.0);
  return ((~(ulonglong)(*(uint *)(iVar6 + 0x7680) ^ uVar1) & 0xffffffff) >> 0x1f) +
         (ulonglong)(*(uint *)(iVar6 + 0x7680) <= uVar1) & 1;
}

