// rea decompile_all
// name: FUN_82649de0
// address: 0x82649de0
// body: available
// range: 0x82649de0-0x8264a26f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82649de0(undefined8 param_1,int param_2,int param_3,longlong param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  float *pfVar7;
  undefined1 auVar8 [12];
  undefined1 auVar9 [12];
  undefined1 auVar10 [12];
  undefined1 auVar11 [12];
  undefined1 auVar12 [12];
  undefined8 in_r0;
  ulonglong uVar13;
  int iVar14;
  ulonglong uVar15;
  int iVar16;
  int *piVar17;
  longlong lVar18;
  double dVar19;
  double dVar20;
  undefined1 in_vs32 [16];
  undefined1 in_vs33 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 auVar24 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar27 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar28 [16];
  undefined1 in_vs48 [16];
  undefined1 in_vs53 [16];
  undefined1 in_vs54 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  float fVar33;
  float fVar34;
  float fVar35;
  float fVar36;
  float fVar37;
  float fVar38;
  float in_register_00010060;
  float in_register_00010064;
  float in_register_00010068;
  float in_vr6;
  undefined1 in_vr10 [16];
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 auVar43 [16];
  undefined1 auVar45 [16];
  undefined1 auVar46 [16];
  undefined1 auVar47 [16];
  float fVar48;
  undefined1 auVar49 [16];
  undefined1 auVar50 [16];
  float fVar51;
  float fVar53;
  float fVar54;
  undefined1 auVar52 [16];
  float fVar55;
  float fVar56;
  float fVar61;
  float fVar62;
  undefined1 auVar57 [16];
  undefined1 auVar58 [16];
  float fVar64;
  undefined1 auVar59 [16];
  float fVar65;
  float fVar66;
  float fVar67;
  float in_register_00010270;
  float in_register_00010274;
  float in_register_00010278;
  float in_vr39;
  float in_register_00010290;
  float in_register_000102e0;
  float in_register_000102e4;
  float in_register_000102e8;
  float in_vr46;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float fVar68;
  float fVar69;
  float fVar70;
  undefined1 auVar71 [16];
  float fStack_160;
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [12];
  float fStack_134;
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [256];
  undefined1 auVar42 [16];
  undefined1 auVar44 [16];
  undefined1 auVar60 [16];
  float fVar63;
  
  uVar13 = ZEXT48(&stack0x00000000);
  FUN_82efc8d8();
  iVar14 = FUN_82efd1ac();
  dVar20 = 1.0;
  uVar1 = *(uint *)(*(int *)(iVar14 + 0x2c) + 0x1c);
  uVar15 = (ulonglong)uVar1;
  if (0 < (int)uVar1) {
    lVar18 = param_4 + 0x10;
    dVar19 = 1.1920928955078125e-07;
    iVar16 = 0;
    do {
      iVar2 = *(int *)(iVar16 + *(int *)(iVar14 + 0x20));
      if ((-1 < iVar2) && (iVar2 = *(int *)(iVar2 * 4 + *(int *)(iVar14 + 8)), iVar2 != 0)) {
        iVar4 = (int)lVar18;
        auVar52 = *(undefined1 (*) [16])((param_2 - (int)param_4) + iVar4 & 0xfffffff0);
        uVar1 = iVar4 - 0x10U & 0xfffffff0;
        iVar5 = (int)in_r0;
        fVar48 = *(float *)((uint)(&UNK_820681f0 + iVar5) & 0xfffffff0);
        pfVar6 = (float *)(iVar5 + param_3 + 0x10 & 0xfffffff0);
        fVar30 = *pfVar6;
        fVar31 = pfVar6[1];
        fVar33 = pfVar6[2];
        fVar32 = pfVar6[3];
        auVar57 = *(undefined1 (*) [16])(iVar5 + param_5 + 0x10 & 0xfffffff0);
        fVar51 = auVar52._0_4_;
        fVar53 = auVar52._4_4_;
        fVar54 = auVar52._8_4_;
        fVar56 = fVar30 * fVar51 + fVar31 * fVar53 + fVar33 * fVar54;
        fVar35 = auVar52._12_4_;
        fVar55 = auVar57._0_4_;
        fVar61 = auVar57._4_4_;
        fVar62 = auVar57._8_4_;
        fVar34 = fVar55 * 0.0 + fVar61 * *(float *)(uVar1 + 4) + fVar62 * *(float *)(uVar1 + 8);
        auVar26 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                  (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
        auVar25 = in_vs45 & (undefined1  [16])0xffffffff | in_vs45 << 0x20 |
                  (in_vs45 & (undefined1  [16])0xffffffff) << 0x40 | in_vs45 << 0x60;
        pfVar6 = (float *)(iVar5 + param_5 & 0xfffffff0);
        fVar65 = pfVar6[1];
        fVar66 = pfVar6[2];
        fVar67 = pfVar6[3];
        auVar22 = vectorMultiplyAddFloatingPoint(auVar25,auVar25,in_vs40);
        vectorMultiplyAddFloatingPoint(auVar26,auVar26,in_vs40);
        auVar71 = vectorSplatImmediateSignedWord128(0);
        pfVar7 = (float *)(iVar5 + param_3 & 0xfffffff0);
        auVar28 = altv207_13(in_vs63,in_vs53);
        auVar21 = vectorSubtractFloatingPoint(in_vs53,in_vs55);
        in_vs63 = vectorSubtractFloatingPoint(auVar28,in_vs48);
        vectorMultiplyAddFloatingPoint(in_vs44,auVar26,auVar21);
        auVar24 = vectorMultiplyAddFloatingPoint(in_vs45,in_vs35,auVar22);
        auVar23 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs33,in_vs34);
        auVar27 = vectorMultiplyAddFloatingPoint(auVar26,in_vs62,auVar23);
        auVar28._8_8_ = auVar52._8_8_;
        auVar28._4_4_ = fVar31 * in_register_00010064 + fVar53;
        auVar28._0_4_ = fVar30 * in_register_00010060 + fVar51;
        auVar52._0_8_ = auVar28._0_8_;
        auVar52._8_4_ = fVar33 * in_register_00010068 + fVar54;
        auVar52._12_4_ = fVar32 * in_vr6 + fVar35;
        auVar28 = vectorMultiplyAddFloatingPoint(auVar25,in_vs63,auVar24);
        auVar22._0_4_ = fVar30 * fVar51 - fVar56;
        auVar22._4_4_ = fVar31 * fVar53 - fVar56;
        auVar22._8_4_ = fVar33 * fVar54 - fVar56;
        auVar22._12_4_ = fVar32 * fVar35 - fVar56;
        auVar22 = vectorRotateLeftImmediateMaskInsert128(auVar52,auVar22,1,0);
        fVar64 = auVar22._0_4_;
        fVar68 = auVar22._4_4_;
        fVar69 = auVar22._8_4_;
        fVar70 = auVar22._12_4_;
        fVar63 = fVar64 * fVar64 + fVar68 * fVar68 + fVar69 * fVar69 + fVar70 * fVar70;
        fVar56 = *pfVar7 + fVar51 + fVar51;
        fVar51 = pfVar7[1] + fVar53 + fVar53;
        fVar53 = pfVar7[2] + fVar54 + fVar54;
        fVar54 = pfVar7[3] + fVar35 + fVar35;
        fVar29 = 1.0 / SQRT(fVar63);
        fVar35 = 0.0;
        if (auVar71._0_4_ == fVar63) {
          fVar35 = -NAN;
        }
        fVar36 = 0.0;
        if (auVar71._4_4_ == fVar63) {
          fVar36 = -NAN;
        }
        fVar37 = 0.0;
        if (auVar71._8_4_ == fVar63) {
          fVar37 = -NAN;
        }
        fVar38 = 0.0;
        if (auVar71._12_4_ == fVar63) {
          fVar38 = -NAN;
        }
        pfVar7 = (float *)((uint)(auStack_120 + iVar5) & 0xfffffff0);
        *pfVar7 = *pfVar6 + fVar30 + fVar30;
        pfVar7[1] = fVar65 + fVar31 + fVar31;
        pfVar7[2] = fVar66 + fVar33 + fVar33;
        pfVar7[3] = fVar67 + fVar32 + fVar32;
        auVar39._8_8_ = in_vr10._8_8_;
        auVar39._4_4_ = (1.0 / SQRT(fVar63)) * (1.0 / SQRT(fVar63));
        auVar39._0_4_ = fVar29 * fVar29;
        auVar8._0_8_ = auVar39._0_8_;
        auVar8._8_4_ = (1.0 / SQRT(fVar63)) * (1.0 / SQRT(fVar63));
        auVar40._8_8_ = auVar8._4_8_ << 0x20;
        auVar22 = vectorNegativeMultiplySubtractFloatingPoint(auVar24,auVar26,in_vs43);
        auVar22 = vectorMultiplyAddFloatingPoint(auVar28,auVar22,auVar28);
        fVar29 = fVar29 * fVar29;
        auVar28 = vectorNegativeMultiplySubtractFloatingPoint(auVar24,auVar27,in_vs43);
        auVar22 = vectorMultiplyAddFloatingPoint(auVar22,auVar28,auVar22);
        in_vs44 = vectorConditionalSelect(auVar22,in_vs39,auVar23);
        auVar26 = *(undefined1 (*) [16])(iVar5 + iVar4 & 0xfffffff0);
        fVar63 = fVar55 * auVar26._0_4_ + fVar61 * auVar26._4_4_ + fVar62 * auVar26._8_4_;
        auVar23 = auVar22 & (undefined1  [16])0xffffffff | auVar22 << 0x20 |
                  (auVar22 & (undefined1  [16])0xffffffff) << 0x40 | auVar22 << 0x60;
        altv207_13(in_vs60,in_vs54);
        fVar64 = fVar64 * fVar29;
        fVar68 = fVar68 * fVar29;
        fVar69 = fVar69 * fVar29;
        fVar70 = fVar70 * fVar29;
        auVar22 = vectorMultiplyAddFloatingPoint(auVar22,auVar25,auVar24);
        pfVar6 = (float *)((uint)(auStack_100 + iVar5) & 0xfffffff0);
        *pfVar6 = in_register_000102e0 * in_register_000102f0;
        pfVar6[1] = in_register_000102e4 * in_register_000102f4;
        pfVar6[2] = in_register_000102e8 * in_register_000102f8;
        pfVar6[3] = in_vr46 * in_vr47;
        auVar28 = vectorMultiplyAddFloatingPoint(in_vs45,auVar23,auVar22);
        auVar24._0_4_ = fVar55 * auVar26._0_4_ - fVar63;
        auVar24._4_4_ = fVar61 * auVar26._4_4_ - fVar63;
        auVar24._8_4_ = fVar62 * auVar26._8_4_ - fVar63;
        auVar24._12_4_ = auVar57._12_4_ * auVar26._12_4_ - fVar63;
        auVar22 = vectorRotateLeftImmediateMaskInsert128(auVar26,auVar24,1,0);
        fVar29 = auVar22._0_4_;
        fVar30 = auVar22._4_4_;
        fVar31 = auVar22._8_4_;
        fVar33 = auVar22._12_4_;
        fVar63 = fVar29 * fVar29 + fVar30 * fVar30 + fVar31 * fVar31 + fVar33 * fVar33;
        *(undefined1 (*) [16])((uint)(auStack_110 + iVar5) & 0xfffffff0) = auVar22;
        auVar58._0_4_ = 1.0 / SQRT(fVar63);
        auVar58._8_8_ = auVar57._8_8_;
        auVar58._4_4_ = 1.0 / SQRT(fVar63);
        fVar63 = 1.0 / SQRT(fVar63);
        auVar26._4_8_ = auVar58._0_8_;
        auVar26._12_4_ = fVar63;
        auVar26._0_4_ = 0;
        auVar26 = auVar26 << 0x20;
        auVar40._4_4_ = auVar58._4_4_ * auVar58._4_4_;
        auVar40._0_4_ = auVar58._0_4_ * auVar58._0_4_;
        auVar9._0_8_ = auVar40._0_8_;
        auVar9._8_4_ = fVar63 * fVar63;
        auVar57._8_8_ = auVar9._4_8_ << 0x20;
        auVar22 = vectorNegativeMultiplySubtractFloatingPoint(auVar25,auVar23,in_vs43);
        auVar52 = vectorMultiplyAddFloatingPoint(in_vs45,auVar22,in_vs45);
        auVar57._4_4_ = auVar58._4_4_ * auVar58._4_4_;
        auVar57._0_4_ = auVar58._0_4_ * auVar58._0_4_;
        auVar27._4_8_ = auVar57._0_8_;
        auVar27._12_4_ = fVar63 * fVar63;
        auVar27._0_4_ = 0;
        auVar27 = auVar27 << 0x20;
        auVar24 = vectorNegativeMultiplySubtractFloatingPoint(auVar25,auVar23,in_vs43);
        auVar24 = vectorMultiplyAddFloatingPoint(auVar52,auVar24,auVar52);
        in_vs43 = vectorConditionalSelect(auVar24,in_vs44,in_vs39);
        pfVar6 = (float *)((uint)(auStack_110 + iVar5) & 0xfffffff0);
        *pfVar6 = fVar29 * fVar48;
        pfVar6[1] = fVar30 * fVar48;
        pfVar6[2] = fVar31 * fVar48;
        pfVar6[3] = fVar33 * fVar48;
        fVar63 = fVar34;
        fVar29 = fVar34;
        fVar30 = fVar34;
        func_0x825a2950(iVar2,uVar13 - 0x120,uVar13 - 0x110);
        auVar24 = altv207_13(auVar28,in_vs39);
        auVar25 = altv300_21(auVar28,auVar22);
        pfVar6 = (float *)((uint)(auStack_130 + (int)in_r0) & 0xfffffff0);
        *pfVar6 = (in_register_00010270 - fVar56) * in_register_00010290;
        pfVar6[1] = (in_register_00010274 - fVar51) * in_register_00010290;
        pfVar6[2] = (in_register_00010278 - fVar53) * in_register_00010290;
        pfVar6[3] = (in_vr39 - fVar54) * in_register_00010290;
        func_0x825a0a90(iVar2);
        piVar17 = (int *)(iVar2 + 0xe0);
        (**(code **)(*(int *)(iVar2 + 0xe0) + 0x40))(piVar17,uVar13 - 0x130);
        iVar4 = (int)in_r0;
        pfVar6 = (float *)((uint)(auStack_110 + iVar4) & 0xfffffff0);
        fVar51 = *pfVar6;
        fVar53 = pfVar6[1];
        fVar54 = pfVar6[2];
        fVar56 = fVar51 * fVar64 + fVar53 * fVar68 + fVar54 * fVar69 + pfVar6[3] * fVar70;
        auVar41._8_8_ = auVar27._8_8_;
        auVar41._4_4_ = fVar70 * fVar51;
        auVar41._0_4_ = fVar68 * fVar51;
        auVar42._0_8_ = auVar41._0_8_;
        auVar42._8_4_ = fVar68 * fVar54;
        auVar42._12_4_ = fVar69 * fVar53;
        auVar22 = vectorSubtractFloatingPoint(auVar25,auVar23);
        auVar27 = vectorNegativeMultiplySubtractFloatingPoint
                            (in_vs44,auVar28 & (undefined1  [16])0xffffffff | auVar28 << 0x20 |
                                     (auVar28 & (undefined1  [16])0xffffffff) << 0x40 |
                                     auVar28 << 0x60,auVar22);
        auVar43._8_8_ = auVar42._8_8_;
        auVar43._4_4_ = fVar53 * fVar70 + fVar70 * fVar51;
        auVar43._0_4_ = fVar51 * fVar70 + fVar68 * fVar51;
        auVar44._0_8_ = auVar43._0_8_;
        auVar44._8_4_ = fVar54 * fVar70 + fVar68 * fVar54;
        auVar44._12_4_ = pfVar6[3] * fVar70 + fVar69 * fVar53;
        fVar51 = *(float *)(((uint)(&UNK_820681f0 + iVar4) & 0xfffffff0) + 4);
        fVar53 = *(float *)(((uint)(&UNK_820681f0 + iVar4) & 0xfffffff0) + 8);
        auVar23._0_4_ = fVar56;
        auVar23._4_4_ = fVar56;
        auVar23._8_4_ = fVar56;
        auVar23._12_4_ = fVar56;
        auVar22 = vectorRotateLeftImmediateMaskInsert128(auVar44,auVar23,1,0);
        auVar21 = vectorReciprocalSquareRootEstimateFloatingPoint(auVar21);
        fVar56 = auVar26._0_4_;
        fVar54 = auVar26._4_4_;
        fVar64 = auVar26._8_4_;
        auVar45._8_8_ = auVar22._8_8_;
        auVar45._4_4_ = fVar54 * fVar54;
        auVar45._0_4_ = fVar56 * fVar56;
        auVar10._0_8_ = auVar45._0_8_;
        auVar10._8_4_ = fVar64 * fVar64;
        auVar46._8_8_ = auVar10._4_8_ << 0x20;
        auVar22 = vectorNegativeMultiplySubtractFloatingPoint(auVar25,auVar27,auVar28);
        auVar22 = vectorMultiplyAddFloatingPoint(auVar21,auVar22,auVar21);
        auVar46._4_4_ = fVar54 * fVar54;
        auVar46._0_4_ = fVar56 * fVar56;
        auVar11._0_8_ = auVar46._0_8_;
        auVar11._8_4_ = fVar64 * fVar64;
        auVar47._8_8_ = auVar11._4_8_ << 0x20;
        in_vs40 = vectorNegativeMultiplySubtractFloatingPoint(auVar25,auVar27,auVar28);
        auVar22 = vectorMultiplyAddFloatingPoint(auVar22,in_vs40,auVar22);
        auVar23 = vectorConditionalSelect(auVar22,in_vs43,auVar24);
        auVar22 = auVar23 >> 0x60;
        in_vs35 = auVar22 & (undefined1  [16])0xffffffff | auVar22 << 0x20 | auVar22 << 0x40 |
                  auVar22 << 0x60;
        fVar35 = fVar35 * fVar34;
        fVar36 = fVar36 * fVar63;
        fVar37 = fVar37 * fVar29;
        auVar59._8_8_ = auVar26._8_8_;
        auVar59._4_4_ = fVar36;
        auVar59._0_4_ = fVar35;
        auVar60._0_8_ = auVar59._0_8_;
        auVar60._8_4_ = fVar37;
        auVar60._12_4_ = fVar38 * fVar30;
        fVar56 = fVar35 * fVar35 + fVar36 * fVar36 + fVar37 * fVar37;
        *(undefined1 (*) [16])((uint)(auStack_140 + iVar4) & 0xfffffff0) = auVar60;
        auVar22 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs34);
        auVar47._4_4_ = fVar56 * fVar51;
        auVar47._0_4_ = fVar56 * 0.0;
        in_vr10._4_8_ = auVar47._0_8_;
        in_vr10._12_4_ = fVar56 * fVar53;
        in_vr10._0_4_ = 0;
        in_vr10 = in_vr10 << 0x20;
        auVar25._8_8_ = auVar71._8_8_;
        auVar25._4_4_ = fVar36 * fVar36;
        auVar25._0_4_ = fVar35 * fVar35;
        auVar12._0_8_ = auVar25._0_8_;
        auVar12._8_4_ = fVar37 * fVar37;
        auVar49._8_8_ = auVar12._4_8_ << 0x20;
        in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(auVar23,in_vs43,auVar28);
        auVar24 = vectorMultiplyAddFloatingPoint(auVar22,in_vs39,auVar22);
        auVar49._4_4_ = fVar36 * fVar36;
        auVar49._0_4_ = fVar35 * fVar35;
        auVar21._4_8_ = auVar49._0_8_;
        auVar21._12_4_ = fVar37 * fVar37;
        auVar21._0_4_ = 0;
        auVar21 = auVar21 << 0x20;
        auVar22 = vectorNegativeMultiplySubtractFloatingPoint(auVar23,in_vs43,auVar28);
        in_vs32 = vectorMultiplyAddFloatingPoint(auVar24,auVar22,auVar24);
        in_vs45 = vectorConditionalSelect(in_vs32,in_vs44,in_vs40);
        uVar3 = storeVectorElementWordIndexed(in_vs33,0,uVar13 - 0x160);
        *(undefined4 *)(uVar13 - 0x160) = uVar3;
        if ((double)fStack_160 <= dVar19) {
          *(undefined1 (*) [16])((uint)(auStack_150 + iVar4) & 0xfffffff0) = auVar71;
        }
        else {
          if (ABS(ABS((double)fStack_134)) < dVar20) {
            FUN_82efd428(ABS((double)fStack_134));
          }
          func_0x82604d58(uVar13 - 0x140,uVar13 - 0x150);
          pfVar6 = (float *)((uint)(auStack_150 + (int)in_r0) & 0xfffffff0);
          in_vs32 = loadVectorLeftIndexed128(in_r0,uVar13 - 0x158);
          auVar22 = in_vs32 >> 0x60;
          in_vs45 = auVar22 & (undefined1  [16])0xffffffff | auVar22 << 0x20 | auVar22 << 0x40 |
                    auVar22 << 0x60;
          auVar71._8_8_ = auVar21._8_8_;
          auVar71._4_4_ = pfVar6[1] * auVar60._4_4_;
          auVar71._0_4_ = *pfVar6 * auVar60._0_4_;
          auVar50._0_8_ = auVar71._0_8_;
          auVar50._8_4_ = pfVar6[2] * auVar60._8_4_;
          auVar50._12_4_ = pfVar6[3] * auVar60._12_4_;
          *(undefined1 (*) [16])((uint)(auStack_150 + (int)in_r0) & 0xfffffff0) = auVar50;
        }
        func_0x825a0a90(iVar2);
        (**(code **)(*piVar17 + 0x44))(piVar17,uVar13 - 0x150);
      }
      uVar15 = uVar15 - 1;
      iVar16 = iVar16 + 4;
      lVar18 = lVar18 + 0x30;
    } while (uVar15 != 0);
  }
  FUN_82efd1f8();
  return;
}

