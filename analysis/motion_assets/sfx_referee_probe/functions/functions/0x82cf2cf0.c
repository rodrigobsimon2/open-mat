// rea decompile_all
// name: FUN_82cf2cf0
// address: 0x82cf2cf0
// body: available
// range: 0x82cf2cf0-0x82cf2f8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cf2cf0(void)

{
  undefined4 uVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  int in_r0;
  undefined8 uVar6;
  float fVar7;
  undefined8 in_r6;
  undefined8 in_r7;
  ulonglong in_r8;
  double dVar8;
  double dVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  float local_50 [3];
  undefined4 local_44;
  
  local_50[2] = (float)((ulonglong)in_r7 >> 0x20);
  fVar7 = (float)((ulonglong)in_r6 >> 0x20);
  FUN_82efc900();
  auVar13 = vectorSplatImmediateSignedWord128(1);
  auVar12 = vectorConvertFromSignedFixedPoint128(auVar13,1);
  altv207_13(in_vs32,in_vs43);
  fVar3 = auVar13._0_4_ * auVar13._0_4_ + auVar13._4_4_ * auVar13._4_4_ +
          auVar13._8_4_ * auVar13._8_4_;
  vectorSplatImmediateSignedWord128(0);
  auVar13 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
  auVar11 = vectorMultiplyAddFloatingPoint(in_vs45,auVar13,in_vs45);
  auVar10 = vectorConditionalSelect(auVar11,in_vs42,in_vs40);
  pfVar5 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3 * auVar12._0_4_;
  pfVar5[1] = fVar3 * auVar12._4_4_;
  pfVar5[2] = fVar3 * auVar12._8_4_;
  pfVar5[3] = fVar3 * auVar12._12_4_;
  if (local_50[0] < 1.0) {
    return 0;
  }
  altv207_13(in_vs32,in_vs61);
  fVar4 = fVar3 * fVar3 + fVar3 * fVar3 + fVar3 * fVar3;
  local_50[1] = 0.0;
  local_44 = 0x3f800000;
  altv207_13(in_vs32,in_vs60);
  fVar3 = fVar3 * fVar3 + fVar3 * fVar3 + fVar3 * fVar3;
  uVar1 = *(undefined4 *)(DAT_833dfa84 + 0x48);
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs39,in_vs32);
  auVar13 = vectorNegativeMultiplySubtractFloatingPoint(in_vs38,auVar13,in_vs32);
  auVar11 = vectorMultiplyAddFloatingPoint(auVar11,auVar12,auVar11);
  auVar13 = vectorMultiplyAddFloatingPoint(auVar10,auVar13,auVar10);
  vectorConditionalSelect(auVar11,in_vs42,in_vs36);
  pfVar5 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
  *pfVar5 = 1.0 / SQRT(fVar3);
  pfVar5[1] = 1.0 / SQRT(fVar3);
  pfVar5[2] = 1.0 / SQRT(fVar3);
  pfVar5[3] = 1.0 / SQRT(fVar3);
  dVar9 = (double)fVar7;
  vectorConditionalSelect(auVar13,in_vs43,in_vs37);
  pfVar5 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar4 * (1.0 / SQRT(fVar4));
  pfVar5[1] = fVar4 * (1.0 / SQRT(fVar4));
  pfVar5[2] = fVar4 * (1.0 / SQRT(fVar4));
  pfVar5[3] = fVar4 * (1.0 / SQRT(fVar4));
  local_50[0] = fVar7;
  func_0x827d6440(uVar1);
  if (((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) && (DAT_83574a08 != 0)) {
    if (((in_r8 & 0xffffffff) == 7) || ((in_r8 & 0xffffffff) == 9)) {
      iVar2 = *(int *)(DAT_83574a08 + 0x17c);
    }
    else {
      if (((in_r8 & 0xffffffff) != 8) && ((in_r8 & 0xffffffff) != 10)) goto LAB_82cf2ed4;
      iVar2 = *(int *)(DAT_83574a08 + 0x180);
    }
    if ((iVar2 != 0) && ((*(uint *)(iVar2 + 0xddc) & 1) != 0)) {
      uVar6 = 0x68fe5f41;
      goto LAB_82cf2edc;
    }
  }
LAB_82cf2ed4:
  uVar6 = 0x4bf9b405;
LAB_82cf2edc:
  func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff9654100c,uVar6);
  if (local_50[0] <= (float)(dVar9 * 4.0)) {
    dVar8 = 0.5;
    if ((0.5 <= dVar9) && (dVar8 = dVar9, 3.200000047683716 < dVar9)) {
      dVar8 = 3.200000047683716;
    }
    func_0x827d5c88((double)((float)(dVar8 - 0.5) * 37.037037),*(undefined4 *)(DAT_833dfa84 + 0x48),
                    0x6c5a9082);
    uVar6 = 0xffffffffa8bde4d3;
  }
  else {
    uVar6 = 0x3bc0d6d8;
  }
  uVar6 = FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar6,in_r8);
  return uVar6;
}

