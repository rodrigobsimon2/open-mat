// rea decompile_all
// name: FUN_82605398
// address: 0x82605398
// body: available
// range: 0x82605398-0x826055c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82605398(undefined8 param_1,int param_2,undefined8 param_3,longlong param_4)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  int iVar4;
  undefined8 in_r0;
  ulonglong uVar5;
  longlong lVar6;
  undefined1 in_vs32 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 in_vs37 [16];
  undefined1 auVar9 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined1 in_vs46 [16];
  undefined1 in_vs48 [16];
  undefined1 in_vs50 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  float in_register_00010010;
  float in_register_00010014;
  float in_register_00010018;
  float in_vr1;
  undefined1 in_vr7 [16];
  undefined1 auVar16 [16];
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float in_register_000100f0;
  float in_register_000100f4;
  float in_register_000100f8;
  float in_vr15;
  float in_register_00010110;
  float in_register_00010114;
  float in_register_00010118;
  float in_vr17;
  float in_register_000101b0;
  float in_register_000101b4;
  float in_register_000101b8;
  float in_vr27;
  float local_70;
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  uVar5 = ZEXT48(&stack0x00000000);
  FUN_82efc90c();
  iVar2 = (int)in_r0;
  pfVar1 = (float *)(iVar2 + param_2 & 0xfffffff0);
  fVar17 = *pfVar1;
  fVar20 = pfVar1[2];
  auVar14 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
            (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
  iVar4 = (int)param_4;
  auVar7._8_8_ = in_vr7._8_8_;
  auVar7._4_4_ = fVar17;
  auVar7._0_4_ = fVar17;
  auVar15._0_8_ = auVar7._0_8_;
  auVar15._8_4_ = fVar20;
  auVar15._12_4_ = pfVar1[1];
  pfVar1 = (float *)((uint)(&DAT_82068200 + iVar2) & 0xfffffff0);
  auVar12 = vectorMultiplyAddFloatingPoint(auVar14,auVar14,in_vs44);
  pfVar3 = (float *)(iVar2 + iVar4 + 0x170 & 0xfffffff0);
  auVar8 = loadVectorLeftIndexed128(in_r0,uVar5 + 0x24);
  fVar21 = *pfVar3 * *pfVar1;
  fVar22 = pfVar3[1] * pfVar1[1];
  fVar24 = pfVar3[2] * pfVar1[2];
  fVar25 = pfVar3[3] * pfVar1[3];
  auVar11 = vectorSubtractFloatingPoint(in_vs62,in_vs63);
  auVar12 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs43,auVar12);
  auVar7 = vectorMultiplyAddFloatingPoint(auVar14,auVar11,auVar12);
  auVar12 = vectorAddFloatingPoint(auVar7,auVar7);
  auVar12 = vectorAddFloatingPoint(auVar12,in_vs41);
  vectorSubtractFloatingPoint(auVar12,in_vs37);
  pfVar1 = (float *)((uint)(auStack_40 + iVar2) & 0xfffffff0);
  *pfVar1 = in_register_000101b0 * in_register_00010010;
  pfVar1[1] = in_register_000101b4 * in_register_00010014;
  pfVar1[2] = in_register_000101b8 * in_register_00010018;
  pfVar1[3] = in_vr27 * in_vr1;
  fVar18 = fVar17;
  fVar19 = fVar17;
  func_0x825a0a90(param_4);
  lVar6 = param_4 + 0xe0;
  (**(code **)(*(int *)(iVar4 + 0xe0) + 0x40))(lVar6,uVar5 - 0x40);
  iVar2 = (int)in_r0;
  pfVar1 = (float *)(iVar2 + param_2 & 0xfffffff0);
  auVar12 = ZEXT416(0);
  auVar13 = auVar12 | auVar12 << 0x20 | auVar12 << 0x40 | auVar12 << 0x60;
  auVar10 = auVar14 & (undefined1  [16])0xffffffff | auVar14 << 0x20 |
            (auVar14 & (undefined1  [16])0xffffffff) << 0x40 | auVar14 << 0x60;
  pfVar3 = (float *)(iVar2 + iVar4 + 0x160 & 0xfffffff0);
  fVar23 = *pfVar1 * *pfVar3 + pfVar1[1] * pfVar3[1] + pfVar1[2] * pfVar3[2] + pfVar1[3] * pfVar3[3]
  ;
  auVar9 = in_vs55 & (undefined1  [16])0xffffffff | in_vs55 << 0x20 |
           (in_vs55 & (undefined1  [16])0xffffffff) << 0x40 | in_vs55 << 0x60;
  auVar12 = vectorSubtractFloatingPoint(in_vs50,in_vs51);
  vectorNegativeMultiplySubtractFloatingPoint(in_vs55,auVar10,auVar12);
  auVar14._8_8_ = auVar15._8_8_;
  auVar14._4_4_ = pfVar1[1] * fVar18 + auVar15._4_4_;
  auVar14._0_4_ = *pfVar1 * fVar17 + auVar15._0_4_;
  auVar16._0_8_ = auVar14._0_8_;
  auVar16._8_4_ = pfVar1[2] * fVar19 + auVar15._8_4_;
  auVar16._12_4_ = pfVar1[3] * fVar20 + auVar15._12_4_;
  auVar12._0_4_ = fVar23;
  auVar12._4_4_ = fVar23;
  auVar12._8_4_ = fVar23;
  auVar12._12_4_ = fVar23;
  vectorRotateLeftImmediateMaskInsert128(auVar16,auVar12,1,0);
  auVar15 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs48);
  auVar14 = vectorCompareEqualToFloatingPoint(auVar13,in_vs48);
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(auVar9,auVar10,auVar7);
  auVar10 = vectorMultiplyAddFloatingPoint(auVar15,auVar12,auVar15);
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(auVar9,in_vs43,auVar7);
  auVar12 = vectorMultiplyAddFloatingPoint(auVar10,auVar12,auVar10);
  auVar9 = vectorConditionalSelect(auVar12,auVar13,auVar14);
  in_register_00010110 = in_register_00010110 * in_register_000100f0;
  in_register_00010114 = in_register_00010114 * in_register_000100f4;
  in_register_00010118 = in_register_00010118 * in_register_000100f8;
  in_vr17 = in_vr17 * in_vr15;
  pfVar1 = (float *)((uint)(auStack_50 + iVar2) & 0xfffffff0);
  *pfVar1 = in_register_00010110;
  pfVar1[1] = in_register_00010114;
  pfVar1[2] = in_register_00010118;
  pfVar1[3] = in_vr17;
  auVar10 = vectorReciprocalSquareRootEstimateFloatingPoint(in_vs46);
  auVar14 = vectorCompareEqualToFloatingPoint(auVar13,in_vs46);
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(auVar9,auVar11,auVar7);
  auVar10 = vectorMultiplyAddFloatingPoint(auVar10,auVar12,auVar10);
  auVar12 = vectorNegativeMultiplySubtractFloatingPoint(auVar9,auVar11,auVar7);
  auVar12 = vectorMultiplyAddFloatingPoint(auVar10,auVar12,auVar10);
  vectorConditionalSelect(auVar12,auVar13,auVar14);
  altv300_30(auVar12,auVar8);
  if (local_70 <= 1.1920929e-07) {
    pfVar1 = (float *)((uint)(auStack_60 + iVar2) & 0xfffffff0);
    *pfVar1 = fVar21;
    pfVar1[1] = fVar22;
    pfVar1[2] = fVar24;
    pfVar1[3] = fVar25;
  }
  else {
    func_0x824bf188(uVar5 - 0x50);
    func_0x82604d58(uVar5 - 0x50,uVar5 - 0x60);
    loadVectorLeftIndexed128(in_r0,uVar5 - 0x70);
    pfVar1 = (float *)((uint)(auStack_60 + (int)in_r0) & 0xfffffff0);
    fVar23 = pfVar1[1];
    fVar21 = pfVar1[2];
    fVar22 = pfVar1[3];
    pfVar3 = (float *)((uint)(auStack_60 + (int)in_r0) & 0xfffffff0);
    *pfVar3 = *pfVar1 * in_register_00010110;
    pfVar3[1] = fVar23 * in_register_00010114;
    pfVar3[2] = fVar21 * in_register_00010118;
    pfVar3[3] = fVar22 * in_vr17;
  }
  func_0x825a0a90(param_4);
  (**(code **)(*(int *)lVar6 + 0x44))(lVar6,uVar5 - 0x60);
  return;
}

