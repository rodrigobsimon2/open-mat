// rea decompile_all
// name: FUN_82b757e0
// address: 0x82b757e0
// body: available
// range: 0x82b757e0-0x82b7696f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b7696c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b757e0(void)

{
  char cVar1;
  short sVar2;
  ulonglong *puVar3;
  int *piVar4;
  char *pcVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  int iVar10;
  float *pfVar11;
  undefined1 auVar12 [12];
  undefined1 auVar13 [12];
  int in_r0;
  longlong lVar14;
  int iVar16;
  undefined8 uVar15;
  int iVar17;
  int iVar18;
  bool bVar19;
  undefined4 *puVar20;
  int iVar21;
  int *piVar22;
  int *piVar23;
  ulonglong uVar24;
  longlong lVar25;
  ulonglong uVar26;
  longlong lVar27;
  double dVar28;
  double dVar29;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar30 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 in_vs47 [16];
  undefined1 in_vs53 [16];
  undefined1 auVar33 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar34 [16];
  float fVar35;
  float fVar37;
  float fVar38;
  undefined1 auVar36 [16];
  float fVar39;
  undefined4 in_register_00010270;
  undefined4 in_register_00010274;
  undefined4 in_register_00010278;
  undefined4 in_vr39;
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 auVar42 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar46 [16];
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float fVar47;
  float fVar48;
  float fVar49;
  undefined1 in_vr55 [16];
  float fVar50;
  undefined1 auVar51 [16];
  undefined1 auVar52 [16];
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  float local_980 [4];
  undefined1 auStack_970 [12];
  float local_964;
  int *local_960;
  undefined1 *local_95c;
  int local_958;
  int *local_954;
  ulonglong local_950;
  ulonglong local_948;
  undefined4 local_940;
  float local_93c;
  float local_938;
  float local_934;
  undefined8 local_930;
  undefined1 local_920 [8];
  undefined8 local_918;
  undefined1 local_910 [8];
  undefined8 local_908;
  undefined1 local_900 [8];
  undefined8 local_8f8;
  undefined1 local_8f0 [8];
  undefined8 local_8e8;
  undefined1 local_8e0 [8];
  undefined8 local_8d8;
  undefined1 local_8d0 [8];
  undefined8 local_8c8;
  undefined1 local_8c0 [8];
  undefined8 local_8b8;
  undefined1 local_8b0 [8];
  undefined8 local_8a8;
  longlong local_8a0;
  ulonglong local_898;
  undefined1 local_890 [8];
  undefined8 local_888;
  undefined1 local_880 [8];
  undefined8 local_878;
  undefined8 local_868;
  undefined8 local_858;
  undefined8 local_848;
  undefined8 local_838;
  undefined8 local_828;
  undefined1 auStack_820 [8];
  undefined8 uStack_818;
  float local_810 [2];
  undefined8 local_808;
  undefined4 local_800;
  undefined4 local_7fc;
  undefined4 local_7f8;
  undefined4 local_7f4;
  undefined8 local_7e8;
  undefined4 local_750;
  undefined8 local_708;
  float local_700 [2];
  undefined8 local_6f8;
  undefined4 local_570;
  undefined4 local_56c;
  undefined4 local_568;
  undefined4 local_564;
  undefined1 auStack_4a0 [384];
  undefined4 local_320 [72];
  undefined4 local_200;
  undefined1 auStack_180 [12];
  undefined4 local_174;
  undefined1 auVar43 [16];
  undefined1 auVar53 [16];
  
  lVar14 = FUN_82efc8d0();
  iVar9 = (int)lVar14;
  if (*(int *)(iVar9 + 0x17c) != 0) {
    piVar23 = (int *)(iVar9 + 0x43938);
    iVar21 = *(int *)((*piVar23 + 0x6b) * 4 + iVar9);
    if (*(uint *)(DAT_833c80b4 + 0x18) < 0x20) {
      uVar26 = 0;
    }
    else {
      uVar26 = (ulonglong)*(uint *)(*(int *)(DAT_833c80b4 + 0x1c) + 0x7c);
    }
    if ((0x1d < DAT_835748f4) && (DAT_835748f4 < 0x28)) {
      if (*(uint *)(DAT_833c80b4 + 0x18) < 0x21) {
        uVar26 = 0;
      }
      else {
        uVar26 = (ulonglong)*(uint *)(*(int *)(DAT_833c80b4 + 0x1c) + 0x80);
      }
    }
    dVar28 = 1.0;
    local_93c = *(float *)(iVar9 + 0x1638) * 0.5;
    local_938 = 1.0 / *(float *)(iVar9 + 0x1630);
    local_934 = 1.0 / *(float *)(iVar9 + 0x1638);
    iVar10 = (int)uVar26;
    puVar3 = *(ulonglong **)(iVar10 + 0x1c8);
    if (puVar3 == *(ulonglong **)(DAT_833b98b8 + 0x90)) {
      puVar20 = (undefined4 *)
                (*(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar10) +
                *(int *)(iVar10 + 0x1e8) * 0x10);
      puVar20[2] = 2;
      *puVar20 = 0x13;
      puVar20[4] = 0xce;
      puVar20[5] = 1;
      puVar20[8] = local_940;
      puVar20[9] = local_93c;
      puVar20[10] = local_938;
      puVar20[0xb] = local_934;
      iVar16 = puVar20[2];
      iVar17 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar17 + iVar10) = *(int *)(iVar17 + iVar10) + 1;
      *(int *)(iVar10 + 0x1e8) = *(int *)(iVar10 + 0x1e8) + iVar16 + 1;
    }
    else {
      *(float *)(puVar3 + 0x28c) = *(float *)(iVar9 + 0x1630) * 0.5;
      *(float *)((int)puVar3 + 0x1464) = local_93c;
      *(float *)(puVar3 + 0x28d) = local_938;
      *(float *)((int)puVar3 + 0x146c) = local_934;
      *puVar3 = *puVar3 | 0x1000;
    }
    iVar16 = *(int *)(iVar10 + 0x1c8);
    if (iVar16 == *(int *)(DAT_833b98b8 + 0x90)) {
      puVar20 = (undefined4 *)
                (*(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar10) +
                *(int *)(iVar10 + 0x1e8) * 0x10);
      puVar20[2] = 2;
      *puVar20 = 0x1f;
      puVar20[5] = 1;
      puVar20[4] = 0xee;
      puVar20[8] = *(undefined4 *)(iVar9 + 0x140);
      puVar20[9] = *(undefined4 *)(iVar9 + 0x144);
      puVar20[10] = *(undefined4 *)(iVar9 + 0x148);
      puVar20[0xb] = *(undefined4 *)(iVar9 + 0x14c);
      iVar16 = puVar20[2];
      iVar17 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar17 + iVar10) = *(int *)(iVar17 + iVar10) + 1;
      *(int *)(iVar10 + 0x1e8) = *(int *)(iVar10 + 0x1e8) + iVar16 + 1;
    }
    else {
      *(undefined4 *)(iVar16 + 0x2660) = *(undefined4 *)(iVar9 + 0x140);
      *(undefined4 *)(iVar16 + 0x2664) = *(undefined4 *)(iVar9 + 0x144);
      *(undefined4 *)(iVar16 + 0x2668) = *(undefined4 *)(iVar9 + 0x148);
      *(undefined4 *)(iVar16 + 0x266c) = *(undefined4 *)(iVar9 + 0x14c);
      *(ulonglong *)(iVar16 + 8) = *(ulonglong *)(iVar16 + 8) | 0x10;
    }
    local_958 = iVar21;
    local_954 = piVar23;
    FUN_82efcac0(auStack_4a0,lVar14 + 0x1c0,0x3f0);
    local_200 = 1;
    altv207_13(in_vs53,in_vs43);
    piVar22 = (int *)(iVar9 + 0x43934);
    piVar4 = (int *)*piVar22;
    auVar34 = altv207_13(in_vs32,in_vs42);
    pfVar11 = (float *)((int)local_980 + in_r0 & 0xfffffff0);
    *pfVar11 = in_register_000103e0 * in_register_000103f0;
    pfVar11[1] = in_register_000103e4 * in_register_000103f4;
    pfVar11[2] = in_register_000103e8 * in_register_000103f8;
    pfVar11[3] = in_vr62 * in_vr63;
    local_980[3] = (float)local_174;
    altv207_13(in_vs32,in_vs40);
    puVar20 = (undefined4 *)((uint)(auStack_180 + in_r0) & 0xfffffff0);
    *puVar20 = in_register_000103c0;
    puVar20[1] = in_register_000103c4;
    puVar20[2] = in_register_000103c8;
    puVar20[3] = in_vr60;
    local_960 = piVar22;
    if ((*piVar4 != 0) && (piVar4[0x8b] != 0)) {
      if (*(uint *)(DAT_833c80b4 + 0x18) < 4) {
        uVar24 = 0;
      }
      else {
        uVar24 = (ulonglong)*(uint *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xc);
      }
      FUN_82efcac0(local_890,lVar14 + 0x1c0,0x3f0,*piVar4,auStack_180,local_980);
      dVar29 = 0.0;
      local_570 = 0;
      local_56c = 0;
      local_568 = 0;
      local_564 = 0;
      altv207_13(in_vs32,in_vs38);
      puVar20 = (undefined4 *)((uint)(local_880 + in_r0) & 0xfffffff0);
      *puVar20 = in_register_000103b0;
      puVar20[1] = in_register_000103b4;
      puVar20[2] = in_register_000103b8;
      puVar20[3] = in_vr59;
      local_808 = local_7e8;
      local_888 = local_868;
      local_800 = 0;
      local_7fc = 0;
      local_750 = 0;
      local_7f8 = 0;
      local_7f4 = 0;
      local_6f8 = local_708;
      if (((int *)piVar4[0x8b] != (int *)0x0) &&
         (iVar16 = (**(code **)(*(int *)piVar4[0x8b] + 8))(), iVar16 != 0)) {
        func_0x82746028();
        auVar51 = vectorSplatImmediateSignedWord128(1);
        vectorSplatImmediateSignedWord128(0);
        altv207_13(in_vs32,in_vs43);
        auVar36 = vectorConvertFromSignedFixedPoint128(auVar51,1);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        altv207_13(in_vs32,in_vs43);
        auVar33 = altv207_13(in_vs43,in_vs40);
        altv207_13(in_vs43,in_vs41);
        altv207_13(in_vs43,in_vs42);
        fVar47 = in_vr55._0_4_;
        fVar48 = in_vr55._4_4_;
        fVar49 = in_vr55._8_4_;
        fVar50 = in_vr55._12_4_;
        fVar35 = auVar36._0_4_;
        fVar37 = auVar36._4_4_;
        fVar38 = auVar36._8_4_;
        fVar39 = auVar36._12_4_;
        auVar36 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs32);
        auVar31 = vectorMultiplyAddFloatingPoint(in_vs45,auVar36,in_vs45);
        auVar30 = vectorConditionalSelect(auVar31,in_vs42,in_vs40);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        auVar36 = altv207_13(in_vs32,in_vs38);
        puVar20 = (undefined4 *)((uint)(local_920 + in_r0) & 0xfffffff0);
        *puVar20 = in_register_00010270;
        puVar20[1] = in_register_00010274;
        puVar20[2] = in_register_00010278;
        puVar20[3] = in_vr39;
        altv207_13(in_vs32,auVar34);
        altv207_13(in_vs32,in_vs58);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        pfVar11 = (float *)((uint)(local_920 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_000103f0 * in_register_00010360 +
                   in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
                   in_vr63 * in_register_00010350;
        pfVar11[1] = in_register_000103f0 * in_register_00010364 +
                     in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
                     in_vr63 * in_register_00010354;
        pfVar11[2] = in_register_000103f0 * in_register_00010368 +
                     in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
                     in_vr63 * in_register_00010358;
        pfVar11[3] = in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
                     in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        local_888 = local_918;
        auVar34 = vectorNegativeMultiplySubtractFloatingPoint(auVar30,in_vs43,in_vs32);
        auVar32 = vectorMultiplyAddFloatingPoint(auVar31,auVar34,auVar31);
        auVar52._8_8_ = auVar51._8_8_;
        auVar52._4_4_ = in_register_00010358;
        auVar52._0_4_ = in_register_00010348;
        auVar53._0_8_ = auVar52._0_8_;
        auVar53._8_4_ = in_vr52;
        auVar53._12_4_ = in_vr53;
        auVar31._8_8_ = in_vr55._8_8_;
        auVar31._4_4_ = in_register_00010344;
        auVar31._0_4_ = in_register_00010364;
        auVar41._0_8_ = auVar31._0_8_;
        auVar41._8_4_ = fVar48;
        auVar41._12_4_ = in_register_00010354;
        local_948 = 0xffffffff833c0000;
        auVar31 = vectorConditionalSelect(auVar32,in_vs42,in_vs40);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        auVar30 = altv207_13(in_vs32,in_vs47);
        pfVar11 = (float *)((uint)(local_910 + in_r0) & 0xfffffff0);
        *pfVar11 = in_vr54;
        pfVar11[1] = in_vr52;
        pfVar11[2] = fVar50;
        pfVar11[3] = in_vr53;
        altv207_13(in_vs32,in_vs42);
        altv207_13(in_vs32,auVar34);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        pfVar11 = (float *)((uint)(local_910 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_000103f0 * in_register_00010360 +
                   in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
                   in_vr63 * in_register_00010350;
        pfVar11[1] = in_register_000103f0 * in_register_00010364 +
                     in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
                     in_vr63 * in_register_00010354;
        pfVar11[2] = in_register_000103f0 * in_register_00010368 +
                     in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
                     in_vr63 * in_register_00010358;
        pfVar11[3] = in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
                     in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        local_878 = local_908;
        auVar34 = vectorNegativeMultiplySubtractFloatingPoint(auVar31,in_vs43,in_vs32);
        auVar31 = vectorMultiplyAddFloatingPoint(auVar32,auVar34,auVar32);
        auVar34 = vectorConditionalSelect(auVar31,in_vs42,auVar30);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        altv207_13(in_vs32,auVar36);
        pfVar11 = (float *)((uint)(local_900 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_000103f0;
        pfVar11[1] = in_register_000103f4;
        pfVar11[2] = in_register_000103f8;
        pfVar11[3] = in_vr63;
        auVar42._8_8_ = auVar41._8_8_;
        auVar42._4_4_ = in_register_00010348;
        auVar42._0_4_ = in_register_00010368;
        auVar43._0_8_ = auVar42._0_8_;
        auVar43._8_4_ = fVar49;
        auVar43._12_4_ = in_register_00010358;
        local_930 = 0xffffffff83541fe0;
        altv207_13(in_vs32,auVar36);
        auVar32 = altv207_13(in_vs32,in_vs38);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        pfVar11 = (float *)((uint)(local_900 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_000103f0 * in_register_00010360 +
                   in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
                   in_vr63 * in_register_00010350;
        pfVar11[1] = in_register_000103f0 * in_register_00010364 +
                     in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
                     in_vr63 * in_register_00010354;
        pfVar11[2] = in_register_000103f0 * in_register_00010368 +
                     in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
                     in_vr63 * in_register_00010358;
        pfVar11[3] = in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
                     in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        local_868 = local_8f8;
        auVar34 = vectorNegativeMultiplySubtractFloatingPoint(auVar34,in_vs43,in_vs32);
        auVar31 = vectorMultiplyAddFloatingPoint(auVar31,auVar34,auVar31);
        auVar36 = vectorConditionalSelect(auVar31,in_vs42,auVar30);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        altv207_13(in_vs32,auVar32);
        *(undefined1 (*) [16])((uint)(local_8f0 + in_r0) & 0xfffffff0) = auVar53;
        altv207_13(in_vs32,in_vs42);
        fVar7 = in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
                in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        fVar6 = in_register_000103f0 * in_register_00010368 +
                in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
                in_vr63 * in_register_00010358;
        auVar44._8_8_ = auVar43._8_8_;
        auVar44._4_4_ = fVar6;
        auVar44._0_4_ = fVar6;
        auVar12._0_8_ = auVar44._0_8_;
        auVar12._8_4_ = fVar6;
        auVar45._8_8_ = auVar12._4_8_ << 0x20;
        auVar51._8_8_ = auVar53._8_8_;
        auVar51._4_4_ =
             in_register_000103f0 * in_register_00010364 +
             in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
             in_vr63 * in_register_00010354;
        auVar51._0_4_ =
             in_register_000103f0 * in_register_00010360 +
             in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
             in_vr63 * in_register_00010350;
        auVar40._0_8_ = auVar51._0_8_;
        auVar40._8_4_ = fVar6;
        auVar40._12_4_ = fVar7;
        *(undefined1 (*) [16])((uint)(local_8f0 + in_r0) & 0xfffffff0) = auVar40;
        local_858 = local_8e8;
        altv207_13(in_vs32,auVar34);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        auVar34 = vectorNegativeMultiplySubtractFloatingPoint(auVar36,in_vs43,in_vs32);
        auVar36 = vectorMultiplyAddFloatingPoint(auVar31,auVar34,auVar31);
        auVar34 = vectorConditionalSelect(auVar36,in_vs42,auVar30);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        altv207_13(in_vs32,in_vs61);
        pfVar11 = (float *)((uint)(local_8e0 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar7;
        pfVar11[1] = fVar7;
        pfVar11[2] = fVar7;
        pfVar11[3] = fVar7;
        altv207_13(in_vs32,in_vs36);
        fVar7 = in_register_000103f0 * in_register_00010368 +
                in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
                in_vr63 * in_register_00010358;
        auVar45._4_4_ = fVar7;
        auVar45._0_4_ = fVar7;
        auVar13._0_8_ = auVar45._0_8_;
        auVar13._8_4_ = fVar7;
        auVar46._8_8_ = auVar13._4_8_ << 0x20;
        fVar8 = in_register_000103f0 * in_register_00010360 +
                in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
                in_vr63 * in_register_00010350;
        altv207_13(in_vs32,in_vs35);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        pfVar11 = (float *)((uint)(local_8e0 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar8;
        pfVar11[1] = in_register_000103f0 * in_register_00010364 +
                     in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
                     in_vr63 * in_register_00010354;
        pfVar11[2] = fVar7;
        pfVar11[3] = in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
                     in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        local_848 = local_8d8;
        auVar34 = vectorNegativeMultiplySubtractFloatingPoint(auVar34,in_vs43,in_vs32);
        auVar31 = vectorMultiplyAddFloatingPoint(auVar36,auVar34,auVar36);
        vectorConditionalSelect(auVar31,in_vs42,auVar30);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        auVar34 = altv207_13(in_vs32,auVar30);
        pfVar11 = (float *)((uint)(local_8d0 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_00010340;
        pfVar11[1] = in_register_00010350;
        pfVar11[2] = in_register_00010344;
        pfVar11[3] = in_register_00010354;
        auVar36._4_4_ = in_register_00010348;
        auVar36._8_8_ = auVar51._8_8_;
        auVar36._0_4_ = in_register_00010368;
        auVar32._0_8_ = auVar36._0_8_;
        auVar32._8_4_ = fVar49;
        auVar32._12_4_ = in_register_00010358;
        local_95c = auStack_820;
        altv207_13(in_vs32,in_vs42);
        altv207_13(in_vs32,auVar30);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        pfVar11 = (float *)((uint)(local_8d0 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_000103f0 * in_register_00010360 +
                   in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
                   in_vr63 * in_register_00010350;
        pfVar11[1] = in_register_000103f0 * in_register_00010364 +
                     in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
                     in_vr63 * in_register_00010354;
        pfVar11[2] = in_register_000103f0 * in_register_00010368 +
                     in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
                     in_vr63 * in_register_00010358;
        pfVar11[3] = in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
                     in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        auVar36 = vectorNegativeMultiplySubtractFloatingPoint(auVar34,in_vs43,in_vs32);
        auVar31 = vectorMultiplyAddFloatingPoint(auVar31,auVar36,auVar31);
        local_838 = local_8c8;
        auVar34 = vectorConditionalSelect(auVar31,in_vs42,auVar30);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar6 * fVar35;
        pfVar11[1] = fVar6 * fVar37;
        pfVar11[2] = fVar6 * fVar38;
        pfVar11[3] = fVar6 * fVar39;
        altv207_13(in_vs32,auVar33);
        pfVar11 = (float *)((uint)(local_8c0 + in_r0) & 0xfffffff0);
        *pfVar11 = in_register_00010368;
        pfVar11[1] = fVar49;
        pfVar11[2] = in_vr54;
        pfVar11[3] = fVar50;
        altv207_13(in_vs32,in_vs37);
        altv207_13(in_vs32,in_vs36);
        fVar6 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
        auVar46._4_4_ =
             in_register_000103f0 * in_register_00010364 +
             in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
             in_vr63 * in_register_00010354;
        auVar46._0_4_ =
             in_register_000103f0 * in_register_00010360 +
             in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
             in_vr63 * in_register_00010350;
        auVar33._0_8_ = auVar46._0_8_;
        auVar33._8_4_ =
             in_register_000103f0 * in_register_00010368 +
             in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
             in_vr63 * in_register_00010358;
        auVar33._12_4_ =
             in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
             in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        *(undefined1 (*) [16])((uint)(local_8c0 + in_r0) & 0xfffffff0) = auVar33;
        local_828 = local_8b8;
        auVar34 = vectorNegativeMultiplySubtractFloatingPoint(auVar34,in_vs43,in_vs32);
        auVar34 = vectorMultiplyAddFloatingPoint(auVar31,auVar34,auVar31);
        vectorConditionalSelect(auVar34,in_vs42,auVar36);
        pfVar11 = (float *)((uint)(auStack_970 + in_r0) & 0xfffffff0);
        *pfVar11 = 1.0 / SQRT(fVar6);
        pfVar11[1] = 1.0 / SQRT(fVar6);
        pfVar11[2] = 1.0 / SQRT(fVar6);
        pfVar11[3] = 1.0 / SQRT(fVar6);
        local_964 = (float)dVar29;
        altv207_13(auVar34,auVar30);
        pfVar11 = (float *)((uint)(local_8b0 + in_r0) & 0xfffffff0);
        *pfVar11 = fVar8;
        pfVar11[1] = fVar8;
        pfVar11[2] = fVar8;
        pfVar11[3] = fVar8;
        local_980[2] = (float)((ulonglong)local_8a8 >> 0x20);
        local_980[3] = (float)dVar29;
        altv207_13(auVar34,in_vs37);
        auVar34._8_8_ = auVar32._8_8_;
        auVar34._4_4_ =
             in_register_000103f0 * in_register_00010364 +
             in_register_000103f4 * in_register_00010344 + in_register_000103f8 * fVar48 +
             in_vr63 * in_register_00010354;
        auVar34._0_4_ =
             in_register_000103f0 * in_register_00010360 +
             in_register_000103f4 * in_register_00010340 + in_register_000103f8 * fVar47 +
             in_vr63 * in_register_00010350;
        auVar30._0_8_ = auVar34._0_8_;
        auVar30._8_4_ =
             in_register_000103f0 * in_register_00010368 +
             in_register_000103f4 * in_register_00010348 + in_register_000103f8 * fVar49 +
             in_vr63 * in_register_00010358;
        auVar30._12_4_ =
             in_register_000103f0 * in_vr54 + in_register_000103f4 * in_vr52 +
             in_register_000103f8 * fVar50 + in_vr63 * in_vr53;
        *(undefined1 (*) [16])((uint)(local_8b0 + in_r0) & 0xfffffff0) = auVar30;
        uStack_818 = local_8a8;
        iVar21 = local_958;
        piVar23 = local_954;
        piVar22 = local_960;
        local_950 = uVar26;
        local_8a0 = lVar14;
        local_898 = uVar24;
      }
      func_0x8275d4f0(local_980,local_890,0,local_700,local_890,local_810,0,0);
      iVar16 = 0;
      iVar17 = 0;
      lVar27 = 4;
      do {
        if ((double)*(float *)((int)local_980 + iVar17) < dVar28) {
          *(float *)((int)local_980 + iVar17) = (float)dVar28;
        }
        if (iVar16 != 3) {
          fVar6 = (float)(dVar28 / (double)*(float *)((int)local_980 + iVar17));
          *(float *)((int)local_810 + iVar17) = fVar6 * *(float *)((int)local_810 + iVar17);
          *(float *)((int)local_700 + iVar17) = fVar6 * *(float *)((int)local_700 + iVar17);
        }
        iVar16 = iVar16 + 1;
        *(undefined4 *)((int)local_320 + iVar17) = *(undefined4 *)((int)local_980 + iVar17);
        iVar17 = iVar17 + 4;
        lVar27 = lVar27 + -1;
      } while (lVar27 != 0);
      func_0x8273d210(DAT_833c7ce0,uVar24,local_890);
      func_0x828d5820(local_890);
    }
    func_0x8273d210(DAT_833c7ce0,uVar26,auStack_4a0);
    func_0x828d5820(auStack_4a0);
    iVar17 = (*piVar23 + 0x10e49) * 4;
    uVar15 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49628(*(undefined4 *)(iVar17 + iVar9),uVar15);
    uVar15 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49af0(*(undefined4 *)(iVar17 + iVar9),uVar15);
    iVar16 = 0;
    if (0 < *(int *)(iVar9 + 0x1664)) {
      lVar27 = lVar14 + 0x166c;
      do {
        pcVar5 = (char *)*(undefined4 *)lVar27;
        bVar19 = false;
        sVar2 = *(short *)(pcVar5 + 0x94);
        if (pcVar5[5] == '\0') {
          iVar18 = *(int *)(*(int *)(iVar17 + iVar9) + 0x90);
          if ((iVar18 != 0) &&
             ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar18) >> ((int)sVar2 & 0x1fU) & 1) != 0)) {
            bVar19 = true;
          }
          iVar18 = *(int *)(*(int *)(iVar17 + iVar9) + 0x8c);
          if (((iVar18 == 0) ||
              ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar18) >> ((int)sVar2 & 0x1fU) & 1) == 0)) &&
             (!bVar19)) goto LAB_82b76464;
LAB_82b7646c:
          cVar1 = *pcVar5;
          if ((-1 < cVar1) && (cVar1 < '\x14')) {
            if (pcVar5[1] == '\0') {
              iVar18 = cVar1 + 0xd92a;
            }
            else {
              iVar18 = cVar1 + 0xd93e;
            }
            iVar18 = *(int *)(iVar18 * 4 + iVar9);
            if (iVar18 != 0) {
              func_0x82d58ee0(iVar18,*(undefined4 *)(pcVar5 + 0x20),*(undefined4 *)(pcVar5 + 0x20),
                              pcVar5[2]);
            }
          }
        }
        else {
LAB_82b76464:
          if (iVar21 != 0) goto LAB_82b7646c;
        }
        iVar16 = iVar16 + 1;
        lVar27 = lVar27 + 0x30;
      } while (iVar16 < *(int *)(iVar9 + 0x1664));
    }
    lVar27 = 0x14;
    lVar25 = lVar14 + 0x364f8;
    do {
      piVar4 = (int *)((int *)lVar25)[-0x14];
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 0x74))(piVar4,uVar26);
      }
      piVar4 = (int *)*(int *)lVar25;
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 0x74))(piVar4,uVar26);
      }
      lVar27 = lVar27 + -1;
      lVar25 = lVar25 + 4;
    } while (lVar27 != 0);
    iVar16 = (*piVar23 + 0x10e4b) * 4;
    uVar15 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49628(*(undefined4 *)(iVar16 + iVar9),uVar15);
    uVar15 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49af0(*(undefined4 *)(iVar16 + iVar9),uVar15);
    func_0x82c490f0(*(undefined4 *)(iVar16 + iVar9));
    if ((DAT_835769e0 == 0) ||
       ((*(int *)(DAT_835769e0 + 0x7a8) == 0 && (iVar17 = func_0x82bc4580(), iVar17 == 0)))) {
      local_958 = 0;
      local_960 = (int *)0x0;
      local_950 = local_950 & 0xffffffff;
      local_95c = (undefined1 *)0x0;
      local_948 = local_948 & 0xffffffff;
      iVar17 = func_0x82bc4430(DAT_835748fc,&local_960,&local_958,&local_95c,&local_950,&local_948);
      if (iVar17 != 0) {
        local_980[2] = 0.8;
        local_980[3] = (float)dVar28;
        func_0x82c49e28(*(undefined4 *)(iVar16 + iVar9),local_960,local_958,local_95c,
                        local_950._0_4_,local_948._0_4_,local_980,0);
      }
    }
    iVar17 = 0;
    if (0 < *(int *)(iVar9 + 0x31be8)) {
      lVar27 = lVar14 + 0x31c2c;
      do {
        pcVar5 = (char *)((int *)lVar27)[-0xf];
        if (*(int *)((*(int *)lVar27 + 0xd854) * 4 + iVar9) != 0) {
          sVar2 = *(short *)(pcVar5 + 0x94);
          bVar19 = false;
          if (pcVar5[5] == '\0') {
            iVar18 = *(int *)(iVar16 + iVar9);
            if ((*(int *)(iVar18 + 0x90) != 0) &&
               ((*(uint *)(((int)sVar2 >> 5) * 4 + *(int *)(iVar18 + 0x90)) >> ((int)sVar2 & 0x1fU)
                & 1) != 0)) {
              bVar19 = true;
            }
            if ((*(int *)(iVar18 + 0x8c) != 0) &&
               ((*(uint *)(((int)sVar2 >> 5) * 4 + *(int *)(iVar18 + 0x8c)) >> ((int)sVar2 & 0x1fU)
                & 1) != 0)) {
              bVar19 = true;
            }
            iVar18 = func_0x82c49150(iVar18,*(undefined2 *)(pcVar5 + 0x96));
            if ((iVar18 != 0) || (!bVar19)) goto LAB_82b76720;
          }
          else {
LAB_82b76720:
            if (iVar21 == 0) goto LAB_82b7677c;
          }
          cVar1 = *pcVar5;
          if ((-1 < cVar1) && (cVar1 < '\x14')) {
            if (pcVar5[1] == '\0') {
              iVar18 = cVar1 + 0xd98f;
            }
            else {
              iVar18 = cVar1 + 0xd9a3;
            }
            iVar18 = *(int *)(iVar18 * 4 + iVar9);
            if (iVar18 != 0) {
              func_0x82d58ee0(iVar18,*(undefined4 *)(pcVar5 + 0x20),*(undefined4 *)(pcVar5 + 0x20),
                              pcVar5[2]);
            }
          }
        }
LAB_82b7677c:
        iVar17 = iVar17 + 1;
        lVar27 = lVar27 + 0x44;
      } while (iVar17 < *(int *)(iVar9 + 0x31be8));
    }
    lVar27 = 0x14;
    lVar25 = lVar14 + 0x3668c;
    do {
      piVar23 = (int *)((int *)lVar25)[-0x14];
      if (piVar23 != (int *)0x0) {
        (**(code **)(*piVar23 + 0x74))(piVar23,uVar26);
      }
      piVar23 = (int *)*(int *)lVar25;
      if (piVar23 != (int *)0x0) {
        (**(code **)(*piVar23 + 0x74))(piVar23,uVar26);
      }
      lVar27 = lVar27 + -1;
      lVar25 = lVar25 + 4;
    } while (lVar27 != 0);
    iVar21 = *(int *)(iVar10 + 0x1c8);
    if (iVar21 == *(int *)(DAT_833b98b8 + 0x90)) {
      puVar20 = (undefined4 *)
                (*(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar10) +
                *(int *)(iVar10 + 0x1e8) * 0x10);
      puVar20[2] = 2;
      *puVar20 = 0x1f;
      puVar20[4] = 0xee;
      puVar20[5] = 1;
      puVar20[8] = *(undefined4 *)(iVar9 + 0x150);
      puVar20[9] = *(undefined4 *)(iVar9 + 0x154);
      puVar20[10] = *(undefined4 *)(iVar9 + 0x158);
      puVar20[0xb] = *(undefined4 *)(iVar9 + 0x15c);
      iVar21 = puVar20[2];
      iVar16 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar16 + iVar10) = *(int *)(iVar16 + iVar10) + 1;
      *(int *)(iVar10 + 0x1e8) = iVar21 + 1 + *(int *)(iVar10 + 0x1e8);
    }
    else {
      *(undefined4 *)(iVar21 + 0x2660) = *(undefined4 *)(iVar9 + 0x150);
      *(undefined4 *)(iVar21 + 0x2664) = *(undefined4 *)(iVar9 + 0x154);
      *(undefined4 *)(iVar21 + 0x2668) = *(undefined4 *)(iVar9 + 0x158);
      *(undefined4 *)(iVar21 + 0x266c) = *(undefined4 *)(iVar9 + 0x15c);
      *(ulonglong *)(iVar21 + 8) = *(ulonglong *)(iVar21 + 8) | 0x10;
    }
    piVar23 = (int *)*piVar22;
    if ((*piVar23 != 0) && (piVar23[0x8b] != 0)) {
      if (piVar23[0x8b] != 0) {
        (**(code **)(*(int *)piVar23[0x8b] + 0x14))();
      }
      piVar23 = *(int **)(*piVar22 + 0x22c);
      if (piVar23 != (int *)0x0) {
        (**(code **)(*piVar23 + 0x18))(piVar23,*(undefined4 *)(iVar9 + 0x1658));
      }
      piVar23 = *(int **)(*piVar22 + 0x22c);
      if (piVar23 != (int *)0x0) {
        (**(code **)(*piVar23 + 0x1c))(piVar23,*(undefined4 *)(iVar9 + 0x1660));
      }
      FUN_82b72140(*piVar22,uVar26,*local_954);
    }
    FUN_82b740e8(lVar14);
  }
  FUN_82efc920();
  return;
}

