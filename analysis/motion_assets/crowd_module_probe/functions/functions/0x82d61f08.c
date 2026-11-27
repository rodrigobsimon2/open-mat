// rea decompile_all
// name: FUN_82d61f08
// address: 0x82d61f08
// body: available
// range: 0x82d61f08-0x82d6215f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d61f08(void)

{
  float fVar1;
  float *pfVar2;
  int in_r0;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  double dVar6;
  double dVar7;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar8 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar10 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar11 [16];
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_000103c0;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float fVar12;
  float fVar14;
  float fVar15;
  undefined1 auVar13 [16];
  undefined1 local_60 [8];
  undefined8 local_58;
  undefined1 local_50 [8];
  ulonglong local_48;
  
  iVar3 = FUN_82efc900();
  if ((DAT_83574a08 == 0) || (iVar4 = func_0x8273aed0(DAT_833b98b8,1), iVar4 == 0)) {
    *(undefined4 *)(iVar3 + 0x2dec) = 1;
    *(undefined4 *)(iVar3 + 0x2df0) = 0;
    *(undefined4 *)(iVar3 + 0x2df8) = 0x3f800000;
    *(undefined4 *)(iVar3 + 0x2df4) = 0x3f800000;
    *(undefined4 *)(iVar3 + 0x2dfc) = 0x3c9374bc;
  }
  else {
    local_58 = *(undefined8 *)(iVar3 + 0x58);
    auVar13 = vectorSplatImmediateSignedWord128(1);
    uVar5 = *(undefined8 *)(iVar4 + 0x1e0);
    vectorSplatImmediateSignedWord128(0);
    dVar7 = 0.0;
    auVar11 = vectorConvertFromSignedFixedPoint128(auVar13,1);
    altv207_13(in_vs32,in_vs39);
    local_48 = *(ulonglong *)(iVar4 + 0x1e8);
    altv300_21(in_vs32,in_vs42);
    altv300_21(in_vs32,in_vs43);
    fVar12 = auVar13._0_4_;
    fVar14 = auVar13._4_4_;
    fVar15 = auVar13._8_4_;
    fVar1 = fVar12 * fVar12 + fVar14 * fVar14 + fVar15 * fVar15;
    altv207_13(in_vs32,in_vs41);
    auVar8 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
    auVar10 = vectorMultiplyAddFloatingPoint(in_vs45,auVar8,in_vs45);
    auVar9 = vectorConditionalSelect(auVar10,in_vs42,in_vs40);
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = fVar1 * auVar11._0_4_;
    pfVar2[1] = fVar1 * auVar11._4_4_;
    pfVar2[2] = fVar1 * auVar11._8_4_;
    pfVar2[3] = fVar1 * auVar11._12_4_;
    auVar11 = altv207_13(in_vs32,in_vs36);
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = in_register_000103e0 * in_register_000103c0;
    pfVar2[1] = in_register_000103e4 * in_register_000103c0;
    pfVar2[2] = in_register_000103e8 * in_register_000103c0;
    pfVar2[3] = in_vr62 * in_register_000103c0;
    altv207_13(in_vs32,in_vs42);
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = in_register_00010350 * in_register_00010390;
    pfVar2[1] = in_register_00010354 * in_register_00010390;
    pfVar2[2] = in_register_00010358 * in_register_00010390;
    pfVar2[3] = in_vr53 * in_register_00010390;
    altv207_13(in_vs32,in_vs40);
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = fVar12 + in_register_00010330;
    pfVar2[1] = fVar14 + in_register_00010334;
    pfVar2[2] = fVar15 + in_register_00010338;
    pfVar2[3] = auVar13._12_4_ + in_vr51;
    altv207_13(in_vs32,auVar11);
    *(undefined1 (*) [16])((uint)(local_60 + in_r0) & 0xfffffff0) = auVar13;
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = fVar12 - in_register_00010380;
    pfVar2[1] = fVar14 - in_register_00010384;
    pfVar2[2] = fVar15 - in_register_00010388;
    pfVar2[3] = auVar13._12_4_ - in_vr56;
    altv207_13(in_vs32,in_vs59);
    fVar1 = fVar12 * fVar12 + fVar14 * fVar14 + fVar15 * fVar15;
    auVar9 = vectorNegativeMultiplySubtractFloatingPoint(auVar9,in_vs43,in_vs32);
    auVar9 = vectorMultiplyAddFloatingPoint(auVar10,auVar9,auVar10);
    vectorConditionalSelect(auVar9,in_vs42,auVar8);
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = 1.0 / SQRT(fVar1);
    pfVar2[1] = 1.0 / SQRT(fVar1);
    pfVar2[2] = 1.0 / SQRT(fVar1);
    pfVar2[3] = 1.0 / SQRT(fVar1);
    local_48 = local_48 & 0xffffffff00000000;
    altv207_13(auVar9,in_vs42);
    fVar1 = in_register_000103e0 * in_register_000102f0 +
            in_register_000103e4 * in_register_000102f4 +
            in_register_000103e8 * in_register_000102f8;
    pfVar2 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
    *pfVar2 = fVar1;
    pfVar2[1] = fVar1;
    pfVar2[2] = fVar1;
    pfVar2[3] = fVar1;
    dVar6 = (double)(float)((ulonglong)uVar5 >> 0x20);
    if (dVar6 < -1.0) {
      dVar6 = -1.0;
    }
    dVar6 = (double)func_0x824bf0d0(dVar6,iVar4 + 0x1e0,local_50);
    if (dVar6 <= 2.0071287155151367) {
      dVar7 = 1.0;
    }
    *(float *)(iVar3 + 0x2df4) = (float)dVar7;
    func_0x82ceb638((double)(DAT_833c80f0 * DAT_8333a044),iVar3 + 0x2dec);
    func_0x82b5d2b0((double)*(float *)(iVar3 + 0x2df8),iVar3);
  }
  return;
}

