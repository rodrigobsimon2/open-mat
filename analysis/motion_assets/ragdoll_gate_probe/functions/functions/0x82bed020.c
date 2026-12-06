// rea decompile_all
// name: FUN_82bed020
// address: 0x82bed020
// body: available
// range: 0x82bed020-0x82bed8d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82bed8d0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bed020(undefined8 param_1,ulonglong param_2,undefined4 param_3,undefined4 param_4,
                 longlong param_5)

{
  short sVar1;
  uint uVar2;
  float *pfVar3;
  uint *puVar4;
  undefined8 in_r0;
  int iVar6;
  undefined8 uVar5;
  int iVar7;
  ulonglong uVar8;
  undefined4 *puVar9;
  undefined8 *puVar10;
  int iVar11;
  longlong lVar12;
  int iVar13;
  int iVar14;
  int iVar16;
  longlong lVar15;
  int iVar17;
  longlong lVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  ulonglong uVar22;
  int iVar23;
  double dVar24;
  undefined1 in_vs32 [16];
  undefined1 in_vs34 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar25 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar26 [16];
  undefined1 in_vs48 [16];
  undefined1 in_vs49 [16];
  undefined1 in_vs50 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  float in_register_000100a0;
  float in_register_000100a4;
  float in_register_000100a8;
  float in_vr10;
  float in_register_000100b0;
  float in_register_000100b4;
  float in_register_000100b8;
  float in_vr11;
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  float in_register_00010210;
  float in_register_00010214;
  float in_register_00010218;
  float in_vr33;
  float in_register_00010220;
  float in_register_00010224;
  float in_register_00010228;
  float in_vr34;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_00010240;
  float in_register_00010244;
  float in_register_00010248;
  float in_vr36;
  float in_register_00010260;
  float in_register_00010264;
  float in_register_00010268;
  float in_vr38;
  float fVar31;
  float fVar32;
  float fVar33;
  float fVar34;
  undefined1 in_vr41 [16];
  undefined1 auVar35 [16];
  undefined1 auVar36 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined1 in_vr57 [16];
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float fVar38;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  float fVar43;
  float fVar44;
  float fVar45;
  float fVar46;
  float fVar49;
  float fVar50;
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  float fVar51;
  undefined4 uVar52;
  undefined4 uVar53;
  undefined4 uVar54;
  undefined4 uVar55;
  undefined4 uVar56;
  undefined4 uVar57;
  undefined4 uVar58;
  undefined4 uVar59;
  undefined1 auVar60 [16];
  int local_240;
  int local_23c;
  int local_238;
  uint local_234;
  int local_230;
  int local_22c;
  uint local_228;
  int local_224;
  int local_220;
  uint local_21c;
  undefined1 local_218;
  undefined1 local_217;
  int local_214;
  uint local_210;
  uint local_20c;
  int local_208;
  undefined1 auStack_204 [4];
  int local_200;
  int local_1fc;
  int local_1f8;
  int local_1f4;
  int local_1f0;
  undefined8 local_1e0;
  undefined8 local_1d8;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined1 auStack_1b0 [16];
  undefined1 auStack_1a0 [16];
  undefined1 auStack_190 [16];
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [80];
  undefined4 local_e0;
  undefined1 auVar37 [16];
  
  iVar6 = FUN_82efc8d0();
  if ((int)param_5 < 2) {
    local_240 = *(int *)(iVar6 + 0x24);
    local_234 = 0x80000000;
    local_228 = 0x80000000;
    local_21c = 0x80000000;
    local_20c = 0x80000000;
    local_214 = 0;
    local_210 = 0;
    local_23c = 0;
    local_238 = 0;
    local_230 = 0;
    local_22c = 0;
    local_224 = 0;
    local_220 = 0;
    local_218 = 0;
    local_217 = 0;
    iVar11 = *(int *)(local_240 + 0x1c);
    uVar2 = iVar11 + 3U & 0xfffffffc;
    if (0 < (int)uVar2) {
      func_0x824b39d0(0xffffffff8327bccc,&local_230,uVar2,0x30);
    }
    if ((int)(local_234 & 0x3fffffff) < (int)uVar2) {
      func_0x824b39d0(0xffffffff8327bccc,&local_23c,uVar2,0x30);
    }
    if ((int)(local_21c & 0x3fffffff) < (int)uVar2) {
      func_0x824b39d0(0xffffffff8327bccc,&local_224,uVar2,4);
    }
    if ((int)(local_228 & 0x3fffffff) < iVar11) {
      iVar16 = (local_228 & 0x3fffffff) << 1;
      if (iVar16 <= iVar11) {
        iVar16 = iVar11;
      }
      func_0x824b39d0(0xffffffff8327bccc,&local_230,iVar16,0x30);
    }
    local_22c = iVar11;
    if ((int)(local_234 & 0x3fffffff) < iVar11) {
      iVar16 = (local_234 & 0x3fffffff) << 1;
      if (iVar16 <= iVar11) {
        iVar16 = iVar11;
      }
      func_0x824b39d0(0xffffffff8327bccc,&local_23c,iVar16,0x30);
    }
    local_238 = iVar11;
    if ((int)(local_21c & 0x3fffffff) < iVar11) {
      iVar16 = (local_21c & 0x3fffffff) << 1;
      if (iVar16 <= iVar11) {
        iVar16 = iVar11;
      }
      func_0x824b39d0(0xffffffff8327bccc,&local_224,iVar16,4);
    }
    uVar2 = *(uint *)(local_240 + 0x40);
    uVar22 = (ulonglong)uVar2;
    uVar8 = uVar22 + 3 & 0xfffffffc;
    local_220 = iVar11;
    if ((int)(local_20c & 0x3fffffff) < (int)uVar8) {
      func_0x824b39d0(0xffffffff8327bccc,&local_214,uVar8,4);
    }
    if ((int)(local_20c & 0x3fffffff) < (int)uVar2) {
      uVar8 = ((ulonglong)local_20c & 0x3fffffff) << 1;
      if ((int)uVar8 <= (int)uVar2) {
        uVar8 = uVar22;
      }
      func_0x824b39d0(0xffffffff8327bccc,&local_214,uVar8,4);
    }
    uVar22 = uVar22 - local_210;
    if (0 < (longlong)uVar22) {
      puVar9 = (undefined4 *)(local_210 * 4 + local_214 + -4);
      uVar8 = uVar22 & 0xffffffff;
      while (uVar8 != 0) {
        puVar9 = puVar9 + 1;
        *puVar9 = 0;
        uVar22 = uVar22 - 1;
        uVar8 = uVar22;
      }
    }
    local_210 = uVar2;
    func_0x8262c048(&local_240);
    func_0x8262c048(param_2);
    auVar60 = vectorSplatImmediateSignedWord128(0);
    auVar47 = vectorUnpackD3D128(auVar60,4);
    fVar38 = auVar47._12_4_;
    fVar41 = auVar47._8_4_;
    iVar11 = (int)in_r0;
    pfVar3 = (float *)((uint)(auStack_170 + iVar11) & 0xfffffff0);
    *pfVar3 = fVar38;
    pfVar3[1] = fVar38;
    pfVar3[2] = fVar38;
    pfVar3[3] = fVar38;
    pfVar3 = (float *)((uint)(auStack_160 + iVar11) & 0xfffffff0);
    *pfVar3 = fVar38;
    pfVar3[1] = fVar38;
    pfVar3[2] = fVar38;
    pfVar3[3] = fVar41;
    pfVar3 = (float *)((uint)(auStack_150 + iVar11) & 0xfffffff0);
    *pfVar3 = fVar38;
    pfVar3[1] = fVar38;
    pfVar3[2] = fVar38;
    pfVar3[3] = fVar41;
    pfVar3 = (float *)((uint)(auStack_140 + iVar11) & 0xfffffff0);
    *pfVar3 = fVar38;
    pfVar3[1] = fVar38;
    pfVar3[2] = fVar38;
    pfVar3[3] = fVar41;
    fVar39 = fVar38;
    fVar40 = fVar38;
    fVar32 = fVar38;
    fVar33 = fVar38;
    fVar34 = fVar38;
    fVar31 = fVar41;
    fVar42 = fVar38;
    fVar43 = fVar38;
    fVar44 = fVar38;
    fVar45 = fVar38;
    func_0x8279e868(0x3f847ae140000000,auStack_170);
    local_1f8 = *(int *)(iVar6 + 0xec);
    dVar24 = 0.0;
    local_1e0 = 0;
    local_1d8 = 0x3f800000;
    local_e0 = 0x3f800000;
    altv207_13(in_vs32,in_vs41);
    local_1fc = *(int *)((int)((param_5 + 0x3fU & 0xffffffff) << 2) + iVar6);
    puVar9 = (undefined4 *)((uint)(&DAT_820681d0 + (int)in_r0) & 0xfffffff0);
    uVar56 = *puVar9;
    uVar57 = puVar9[1];
    uVar58 = puVar9[2];
    uVar59 = puVar9[3];
    local_200 = *(int *)(*(int *)(iVar6 + 0x24) + 0x1c);
    iVar11 = *(int *)(*(int *)(iVar6 + 0x24) + 0xc);
    if (0 < local_200) {
      iVar16 = local_1f8 - iVar11;
      local_1f4 = iVar11 + -2;
      local_208 = 2;
      iVar14 = 0;
      iVar11 = 0;
      lVar12 = 1;
      uVar55 = in_register_000103a0;
      uVar54 = in_register_000103a0;
      uVar53 = in_register_000103a0;
      uVar52 = in_register_000103a0;
      local_1f0 = iVar16;
      do {
        iVar19 = local_208;
        sVar1 = *(short *)(local_1f4 + local_208 + iVar16);
        iVar13 = (int)lVar12;
        if ((sVar1 == -1) &&
           ((sVar1 = *(short *)(local_1f4 + local_208), sVar1 == -1 ||
            (sVar1 = *(short *)(sVar1 * 2 + local_1f8), sVar1 == -1)))) {
          uVar2 = *(uint *)(local_240 + 0x1c);
          *(uint *)(iVar14 + local_224) = *(uint *)(iVar14 + local_224) | 4;
          if (iVar13 < (int)uVar2) {
            iVar17 = iVar14 + 4;
            lVar15 = (ulonglong)uVar2 - lVar12;
            lVar18 = lVar15;
            iVar19 = iVar17;
            iVar7 = local_224;
            iVar23 = local_208;
            iVar16 = iVar11;
            do {
              iVar16 = iVar16 + 0x30;
              sVar1 = *(short *)(*(int *)(local_240 + 0xc) + iVar23);
              if ((sVar1 != -1) && ((*(uint *)(sVar1 * 4 + iVar7) & 4) != 0)) {
                if ((*(uint *)(iVar19 + iVar7) & 1) != 0) {
                  iVar20 = local_230 + iVar16;
                  if (sVar1 == -1) {
                    altv207_13(in_vs32,in_vs63);
                    puVar9 = (undefined4 *)(local_23c + iVar16 & 0xfffffff0);
                    *puVar9 = in_register_000103a0;
                    puVar9[1] = in_register_000103a4;
                    puVar9[2] = in_register_000103a8;
                    puVar9[3] = in_vr58;
                    altv207_13(in_vs32,in_vs42);
                    *(undefined1 (*) [16])(local_23c + iVar16 + 0x10U & 0xfffffff0) = in_vr57;
                    altv207_13(in_vs63,in_vs59);
                    puVar9 = (undefined4 *)(local_23c + iVar16 + 0x20U & 0xfffffff0);
                    *puVar9 = in_register_00010380;
                    puVar9[1] = in_register_00010384;
                    puVar9[2] = in_register_00010388;
                    puVar9[3] = in_vr56;
                  }
                  else {
                    if ((*(uint *)(sVar1 * 4 + iVar7) & 2) == 0) {
                      iVar7 = sVar1 * 0x30 + local_230;
                    }
                    else {
                      iVar7 = func_0x8262c118(&local_240);
                    }
                    altv207_13(in_vs32,in_vs35);
                    auVar27 = altv207_13(in_vs32,in_vs49);
                    altv207_13(in_vs35,in_vs59);
                    altv207_13(in_vs32,auVar27);
                    iVar21 = (int)in_r0;
                    auVar29 = *(undefined1 (*) [16])(iVar21 + iVar7 + 0x10 & 0xfffffff0);
                    auVar28 = auVar29 ^ auVar47;
                    auVar27 = in_vs45 & (undefined1  [16])0xffffffff | in_vs45 << 0x20 |
                              (in_vs45 & (undefined1  [16])0xffffffff) << 0x40 | in_vs45 << 0x60;
                    in_vs63 = altv207_13(in_vs50,in_vs40);
                    in_vr57 = vectorRotateLeftImmediateMaskInsert128(in_vr57,auVar47,1,0);
                    pfVar3 = (float *)((uint)(&DAT_82068180 + iVar21) & 0xfffffff0);
                    fVar49 = auVar28._0_4_;
                    fVar50 = auVar28._8_4_;
                    vectorMultiplyAddFloatingPoint(auVar27,auVar27,in_vs41);
                    fVar51 = auVar28._4_4_;
                    altv207_13(in_vs32,in_vs48);
                    in_vs42 = vectorReciprocalEstimateFloatingPoint(in_vs40);
                    auVar25 = in_vs32 & (undefined1  [16])0xffffffff | in_vs32 << 0x20 |
                              (in_vs32 & (undefined1  [16])0xffffffff) << 0x40 | in_vs32 << 0x60;
                    in_vs38 = vectorMultiplyAddFloatingPoint(auVar25,auVar25,in_vs41);
                    in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,in_vs40,in_vs39);
                    auVar35._0_4_ = in_register_000100a0;
                    auVar35._4_4_ = in_register_000100a4;
                    auVar35._8_4_ = in_register_000100a8;
                    auVar35._12_4_ = in_vr10;
                    auVar26._0_4_ = in_register_000100a0;
                    auVar26._4_4_ = in_register_000100a4;
                    auVar26._8_4_ = in_register_000100a8;
                    auVar26._12_4_ = in_vr10;
                    auVar35 = auVar35 | auVar26;
                    auVar26 = vectorMultiplyAddFloatingPoint(in_vs37,in_vs45,in_vs36);
                    auVar36._8_8_ = auVar35._8_8_;
                    auVar36._4_4_ = pfVar3[1] * in_register_000100a4 + auVar35._4_4_;
                    auVar36._0_4_ = *pfVar3 * in_register_000100a0 + auVar35._0_4_;
                    auVar37._0_8_ = auVar36._0_8_;
                    auVar37._8_4_ = pfVar3[2] * in_register_000100a8 + auVar35._8_4_;
                    auVar37._12_4_ = pfVar3[3] * in_vr10 + auVar35._12_4_;
                    vectorMultiplyAddFloatingPoint(auVar27,in_vs35,auVar26);
                    auVar27 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs34,in_vs41);
                    in_vr41 = vectorRotateLeftImmediateMaskInsert128(auVar37,auVar60,1,0);
                    auVar27 = vectorMultiplyAddFloatingPoint(auVar25,in_vs40,auVar27);
                    fVar31 = auVar29._0_4_;
                    fVar32 = auVar29._4_4_;
                    fVar33 = auVar29._8_4_;
                    fVar34 = auVar29._12_4_;
                    in_vr38 = (float)((uint)(fVar34 + fVar34) ^ (uint)fVar45);
                    in_register_00010268 = (float)((uint)(fVar33 + fVar33) ^ (uint)fVar44);
                    in_register_00010264 = (float)((uint)(fVar32 + fVar32) ^ (uint)fVar43);
                    in_register_00010260 = (float)((uint)(fVar31 + fVar31) ^ (uint)fVar42);
                    in_register_00010240 = in_register_00010260 + fVar31 + fVar31;
                    in_register_00010244 = in_register_00010264 + fVar32 + fVar32;
                    in_register_00010248 = in_register_00010268 + fVar33 + fVar33;
                    in_vr36 = in_vr38 + fVar34 + fVar34;
                    pfVar3 = (float *)(local_23c + iVar16 & 0xfffffff0);
                    *pfVar3 = in_register_00010240;
                    pfVar3[1] = in_register_00010244;
                    pfVar3[2] = in_register_00010248;
                    pfVar3[3] = in_vr36;
                    auVar35 = *(undefined1 (*) [16])(iVar21 + iVar20 + 0x10 & 0xfffffff0);
                    in_register_00010220 = auVar35._4_4_;
                    in_register_00010224 = auVar35._12_4_;
                    in_vr34 = auVar35._8_4_;
                    in_register_00010228 = auVar35._0_4_;
                    in_register_00010210 = fVar49 * in_register_00010220;
                    in_register_00010214 = fVar49 * in_register_00010224;
                    in_register_00010218 = fVar49 * in_vr34;
                    in_vr33 = fVar50 * in_register_00010220;
                    fVar46 = fVar49 * in_register_00010228 + fVar51 * in_register_00010220 +
                             fVar50 * in_vr34;
                    fVar31 = auVar28._12_4_ * in_register_00010224;
                    auVar48._8_8_ = auVar47._8_8_;
                    auVar48._4_4_ = fVar51 * in_register_00010220;
                    auVar48._0_4_ = fVar49 * in_register_00010228;
                    auVar47._0_8_ = auVar48._0_8_;
                    auVar47._8_4_ = fVar50 * in_vr34;
                    auVar47._12_4_ = fVar31;
                    in_vs43 = auVar27 & (undefined1  [16])0xffffffff | auVar27 << 0x20 |
                              (auVar27 & (undefined1  [16])0xffffffff) << 0x40 | auVar27 << 0x60;
                    fVar42 = fVar49 * in_register_00010220;
                    fVar43 = fVar49 * in_register_00010224;
                    fVar44 = fVar50 * in_register_00010228;
                    fVar45 = fVar51 * in_vr34;
                    in_register_000100a0 = fVar42 - in_register_00010210;
                    in_register_000100a4 = fVar43 - in_register_00010214;
                    in_register_000100a8 = fVar44 - in_register_00010218;
                    in_vr10 = fVar45 - in_vr33;
                    fVar32 = fVar49 * in_register_00010228 - fVar46;
                    fVar33 = fVar51 * in_register_00010220 - fVar46;
                    fVar34 = fVar50 * in_vr34 - fVar46;
                    fVar31 = fVar31 - fVar46;
                    in_vs45 = vectorMultiplyAddFloatingPoint(auVar27,auVar25,in_vs42);
                    auVar29._8_8_ = auVar35._8_8_;
                    auVar29._4_4_ = fVar51 * in_register_000100b4 + in_register_00010220;
                    auVar29._0_4_ = fVar49 * in_register_000100b0 + in_register_00010228;
                    auVar30._0_8_ = auVar29._0_8_;
                    auVar30._8_4_ = fVar50 * in_register_000100b8 + in_vr34;
                    auVar30._12_4_ = auVar28._12_4_ * in_vr11 + in_register_00010224;
                    auVar25._0_4_ = fVar32;
                    auVar25._4_4_ = fVar33;
                    auVar25._8_4_ = fVar34;
                    auVar25._12_4_ = fVar31;
                    auVar27 = vectorRotateLeftImmediateMaskInsert128(auVar30,auVar25,1,0);
                    *(undefined1 (*) [16])(local_23c + iVar16 + 0x10U & 0xfffffff0) = auVar27;
                    altv207_13(in_vs63,in_vs59);
                    pfVar3 = (float *)(local_23c + iVar16 + 0x20U & 0xfffffff0);
                    *pfVar3 = in_vr41._0_4_ * fVar38;
                    pfVar3[1] = in_vr41._4_4_ * fVar39;
                    pfVar3[2] = in_vr41._8_4_ * fVar40;
                    pfVar3[3] = in_vr41._12_4_ * fVar41;
                    in_register_00010230 = in_register_00010220;
                    in_register_00010234 = in_register_00010224;
                    in_register_00010238 = in_vr34;
                    in_vr35 = in_register_00010220;
                  }
                  *(uint *)(iVar19 + local_224) = *(uint *)(iVar19 + local_224) & 0xfffffffe;
                  iVar7 = local_224;
                }
                *(uint *)(iVar19 + iVar7) = *(uint *)(iVar19 + iVar7) | 4;
                local_218 = 0;
                iVar7 = local_224;
              }
              lVar18 = lVar18 + -1;
              iVar23 = iVar23 + 2;
              iVar19 = iVar19 + 4;
            } while (lVar18 != 0);
            do {
              if ((*(uint *)(iVar17 + iVar7) & 4) != 0) {
                *(uint *)(iVar17 + iVar7) = *(uint *)(iVar17 + iVar7) & 0xfffffff9 | 2;
                iVar7 = local_224;
              }
              iVar17 = iVar17 + 4;
              lVar15 = lVar15 + -1;
              iVar16 = local_1f0;
            } while (lVar15 != 0);
          }
          *(undefined1 (*) [16])(iVar11 + local_230 & 0xfffffff0) = auVar60;
          puVar9 = (undefined4 *)(iVar11 + local_230 + 0x10U & 0xfffffff0);
          *puVar9 = uVar56;
          puVar9[1] = uVar57;
          puVar9[2] = uVar58;
          puVar9[3] = uVar59;
          puVar9 = (undefined4 *)(iVar11 + local_230 + 0x20U & 0xfffffff0);
          *puVar9 = uVar52;
          puVar9[1] = uVar53;
          puVar9[2] = uVar54;
          puVar9[3] = uVar55;
          *(undefined4 *)(iVar14 + local_224) = 1;
          iVar19 = local_208;
        }
        else {
          puVar10 = (undefined8 *)(sVar1 * 0x20 + local_1fc);
          altv207_13(in_vs32,in_vs38);
          local_1e0 = *puVar10;
          altv207_13(in_vs32,in_vs39);
          altv207_13(in_vs32,in_vs41);
          altv207_13(in_vs32,in_vs40);
          fVar46 = auVar47._0_4_;
          fVar49 = auVar47._4_4_;
          local_1d8 = puVar10[1];
          fVar50 = auVar47._8_4_;
          fVar51 = auVar47._12_4_;
          local_1c0 = puVar10[2];
          local_1b8 = CONCAT44((int)((ulonglong)puVar10[3] >> 0x20),(float)dVar24);
          in_vs63 = altv207_13(in_vs32,in_vs41);
          auVar27._8_8_ = in_vr41._8_8_;
          auVar27._4_4_ = fVar46 * fVar49 + fVar49 * fVar33 + fVar50 * fVar43 + fVar51 * fVar39;
          auVar27._0_4_ = fVar46 * fVar46 + fVar49 * fVar32 + fVar50 * fVar42 + fVar51 * fVar38;
          in_vr41._0_8_ = auVar27._0_8_;
          in_vr41._8_4_ = fVar46 * fVar50 + fVar49 * fVar34 + fVar50 * fVar44 + fVar51 * fVar40;
          in_vr41._12_4_ = fVar46 * fVar51 + fVar49 * fVar31 + fVar50 * fVar45 + fVar51 * fVar41;
          *(undefined1 (*) [16])((int)&local_1d0 + (int)in_r0 & 0xfffffff0) = in_vr41;
          func_0x827a3bb8(&local_1e0,auStack_1b0);
          auVar27 = vectorSplatImmediateSignedWord128(0xff);
          in_vs38 = altv207_13(in_vs32,in_vs38);
          local_180 = local_1d0;
          in_vs36 = altv207_13(in_vs32,in_vs43);
          pfVar3 = (float *)((uint)(auStack_1a0 + (int)in_r0) & 0xfffffff0);
          *pfVar3 = in_register_00010240;
          pfVar3[1] = in_register_00010244;
          pfVar3[2] = in_register_00010248;
          pfVar3[3] = in_vr36;
          local_17c = local_1cc;
          local_178 = local_1c8;
          puVar4 = (uint *)((uint)(auStack_190 + (int)in_r0) & 0xfffffff0);
          *puVar4 = (uint)in_register_00010260 ^ auVar27._0_4_ << (uint)(auVar27[3] & 0x1f);
          puVar4[1] = (uint)in_register_00010264 ^ auVar27._4_4_ << (uint)(auVar27[7] & 0x1f);
          puVar4[2] = (uint)in_register_00010268 ^ auVar27._8_4_ << (uint)(auVar27[0xb] & 0x1f);
          puVar4[3] = (uint)in_vr38 ^ auVar27._12_4_ << (uint)(auVar27[0xf] & 0x1f);
          func_0x824b48a8(auStack_204,auStack_130,auStack_1b0,auStack_1a0);
          iVar7 = *(int *)(local_240 + 0x1c);
          lVar18 = lVar12;
          iVar23 = iVar14;
          iVar17 = local_240;
          iVar20 = iVar19;
          iVar21 = iVar13;
          while (iVar21 < iVar7) {
            iVar23 = iVar23 + 4;
            if ((int)*(short *)(*(int *)(iVar17 + 0xc) + iVar20) == iVar13 + -1) {
              if ((*(uint *)(iVar23 + local_224) & 2) != 0) {
                func_0x8262c118(&local_240,lVar18);
              }
              *(undefined4 *)(iVar23 + local_224) = 1;
              local_217 = 0;
              iVar17 = local_240;
            }
            lVar18 = lVar18 + 1;
            iVar20 = iVar20 + 2;
            iVar21 = (int)lVar18;
          }
          in_vs35 = altv207_13(in_vs32,in_vs41);
          pfVar3 = (float *)(iVar11 + local_230 & 0xfffffff0);
          *pfVar3 = in_register_00010230;
          pfVar3[1] = in_register_00010234;
          pfVar3[2] = in_register_00010238;
          pfVar3[3] = in_vr35;
          in_vs34 = altv207_13(in_vs32,in_vs40);
          pfVar3 = (float *)(iVar11 + local_230 + 0x10U & 0xfffffff0);
          *pfVar3 = in_register_00010220;
          pfVar3[1] = in_register_00010224;
          pfVar3[2] = in_register_00010228;
          pfVar3[3] = in_vr34;
          altv207_13(in_vs32,in_vs39);
          pfVar3 = (float *)(iVar11 + local_230 + 0x20U & 0xfffffff0);
          *pfVar3 = in_register_00010210;
          pfVar3[1] = in_register_00010214;
          pfVar3[2] = in_register_00010218;
          pfVar3[3] = in_vr33;
          *(undefined4 *)(iVar14 + local_224) = 1;
        }
        lVar12 = lVar12 + 1;
        local_208 = iVar19 + 2;
        local_217 = 0;
        iVar11 = iVar11 + 0x30;
        iVar14 = iVar14 + 4;
      } while (iVar13 < local_200);
      param_2 = param_2 & 0xffffffff;
    }
    func_0x8262c928(&local_240);
    func_0x8262c340(&local_240);
    if (DAT_8333a0f0 != 0) {
      func_0x82be6438(iVar6,&local_240,param_3,param_4);
    }
    func_0x826192e0(*(undefined4 *)(iVar6 + 0x30),&local_240,param_2,2);
    func_0x8262c928(param_2);
    func_0x8262c340(param_2);
    func_0x8273a730(&local_240);
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  FUN_82efc920(uVar5);
  return;
}

