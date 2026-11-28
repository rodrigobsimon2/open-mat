// rea decompile_all
// name: FUN_82d69030
// address: 0x82d69030
// body: available
// range: 0x82d69030-0x82d691a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82d6914c) */

void FUN_82d69030(int param_1,int param_2)

{
  int *piVar1;
  float fVar2;
  float *pfVar3;
  ulonglong uVar4;
  int in_r0;
  int iVar5;
  ulonglong *puVar6;
  ulonglong uVar7;
  double dVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  float fVar12;
  float fVar14;
  float fVar15;
  undefined1 auVar13 [16];
  ulonglong local_40;
  undefined8 local_38;
  ulonglong local_30 [3];
  
  piVar1 = *(int **)(param_1 + 0xbf4);
  iVar5 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[param_2 + 0x54]);
  piVar1 = *(int **)(param_1 + 0xbf4);
  local_40 = *(ulonglong *)(iVar5 + 0x20);
  local_38 = *(undefined8 *)(iVar5 + 0x28);
  puVar6 = (ulonglong *)(**(code **)(*piVar1 + 8))(piVar1,piVar1[param_2 + 0x54]);
  uVar7 = *puVar6;
  local_30[1] = puVar6[1];
  auVar13 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar10 = vectorConvertFromSignedFixedPoint128(auVar13,1);
  uVar4 = local_40 >> 0x20;
  local_40 = local_40 & 0xffffffff00000000;
  altv207_13(in_vs32,in_vs38);
  fVar12 = auVar13._0_4_;
  fVar14 = auVar13._4_4_;
  fVar15 = auVar13._8_4_;
  fVar2 = fVar12 * fVar12 + fVar14 * fVar14 + fVar15 * fVar15;
  local_30[0] = uVar7 & 0xffffffff00000000;
  altv207_13(in_vs32,in_vs37);
  fVar12 = fVar12 * fVar12 + fVar14 * fVar14 + fVar15 * fVar15;
  auVar9 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs42,in_vs32);
  auVar13 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,in_vs40,in_vs32);
  auVar9 = vectorMultiplyAddFloatingPoint(in_vs45,auVar9,in_vs45);
  vectorMultiplyAddFloatingPoint(in_vs44,auVar13,in_vs44);
  auVar10._4_4_ = fVar2 * (1.0 / SQRT(fVar2));
  auVar10._0_4_ = fVar2 * (1.0 / SQRT(fVar2));
  auVar11._0_8_ = auVar10._0_8_;
  auVar11._8_4_ = fVar2 * (1.0 / SQRT(fVar2));
  auVar11._12_4_ = fVar2 * (1.0 / SQRT(fVar2));
  vectorConditionalSelect(auVar13,in_vs39,in_vs36);
  pfVar3 = (float *)((int)local_30 + in_r0 & 0xfffffff0);
  *pfVar3 = 1.0 / SQRT(fVar12);
  pfVar3[1] = 1.0 / SQRT(fVar12);
  pfVar3[2] = 1.0 / SQRT(fVar12);
  pfVar3[3] = 1.0 / SQRT(fVar12);
  vectorConditionalSelect(auVar9,in_vs38,in_vs35);
  *(undefined1 (*) [16])(in_r0 + (int)local_30 & 0xfffffff0) = auVar11;
  dVar8 = (double)FUN_82efda48((double)(float)uVar4,-(double)local_38._0_4_,puVar6,uVar7,local_30,
                               &local_40,0xffffffff82140000,local_30,local_30);
  func_0x827a47f8((double)(float)dVar8);
  return;
}

