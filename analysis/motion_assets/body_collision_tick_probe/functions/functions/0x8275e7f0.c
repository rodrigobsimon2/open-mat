// rea decompile_all
// name: FUN_8275e7f0
// address: 0x8275e7f0
// body: available
// range: 0x8275e7f0-0x82760337 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x827600ec to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82760198 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82760230 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8276029c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82760334 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_8275e7f0(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4,
                 uint param_5)

{
  uint uVar1;
  ulonglong *puVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [12];
  undefined1 auVar14 [12];
  undefined1 auVar15 [12];
  undefined1 auVar16 [12];
  undefined1 auVar17 [16];
  undefined1 auVar18 [12];
  undefined1 auVar19 [12];
  undefined1 auVar20 [12];
  undefined1 auVar21 [12];
  int iVar22;
  int in_r0;
  ulonglong uVar23;
  int iVar24;
  int iVar25;
  undefined8 *puVar26;
  ulonglong uVar27;
  longlong lVar28;
  ulonglong uVar29;
  longlong lVar30;
  longlong lVar31;
  undefined8 uVar32;
  int iVar34;
  longlong lVar33;
  int iVar35;
  undefined4 *puVar36;
  int iVar37;
  float *pfVar38;
  int iVar39;
  longlong lVar40;
  double dVar41;
  double dVar42;
  double dVar43;
  double dVar44;
  double dVar45;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar46 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 auVar47 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar48 [16];
  undefined1 in_vs47 [16];
  undefined1 in_vs48 [16];
  undefined1 in_vs49 [16];
  undefined1 in_vs50 [16];
  undefined1 in_vs52 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar49 [16];
  undefined1 in_vr12 [16];
  undefined1 auVar50 [16];
  undefined1 auVar51 [16];
  undefined1 auVar52 [16];
  undefined1 auVar53 [16];
  undefined1 auVar54 [16];
  undefined1 auVar55 [16];
  undefined8 uVar57;
  undefined1 auVar56 [16];
  undefined1 in_vr13 [16];
  undefined1 auVar58 [16];
  undefined1 auVar59 [16];
  undefined1 auVar60 [16];
  undefined1 auVar61 [16];
  undefined1 auVar62 [16];
  undefined1 auVar64 [16];
  undefined1 auVar65 [16];
  undefined1 auVar66 [16];
  undefined1 auVar68 [16];
  undefined1 auVar69 [16];
  undefined1 auVar70 [16];
  undefined1 auVar71 [16];
  undefined1 auVar73 [16];
  undefined1 auVar74 [16];
  undefined1 auVar75 [16];
  undefined1 auVar77 [16];
  undefined1 auVar78 [16];
  undefined1 auVar79 [16];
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
  undefined1 in_vr36 [16];
  undefined1 auVar81 [16];
  undefined1 auVar82 [16];
  undefined1 in_vr37 [16];
  undefined1 auVar83 [16];
  undefined1 auVar85 [16];
  undefined1 auVar87 [16];
  float in_register_00010260;
  float in_register_00010264;
  float in_register_00010268;
  float in_vr38;
  undefined4 in_register_00010270;
  undefined4 in_register_00010274;
  undefined4 in_register_00010278;
  undefined4 in_vr39;
  float in_register_00010280;
  float in_register_00010284;
  float in_register_00010288;
  float in_vr40;
  undefined1 in_vr41 [16];
  undefined1 auVar88 [16];
  undefined1 auVar89 [16];
  undefined1 auVar90 [16];
  undefined1 auVar92 [16];
  undefined1 in_vr42 [16];
  undefined1 auVar93 [16];
  undefined1 auVar94 [16];
  undefined1 auVar95 [16];
  undefined4 in_register_000102b0;
  undefined4 in_register_000102b4;
  undefined4 in_register_000102b8;
  undefined4 in_vr43;
  float in_register_000102c0;
  float in_register_000102c4;
  float in_register_000102c8;
  float in_vr44;
  undefined1 in_vr45 [16];
  undefined1 auVar96 [16];
  undefined1 auVar97 [16];
  undefined1 auVar98 [16];
  undefined1 in_vr46 [16];
  undefined1 auVar99 [16];
  undefined1 auVar100 [16];
  undefined1 in_vr47 [16];
  undefined1 auVar101 [16];
  undefined1 auVar102 [16];
  undefined1 in_vr48 [16];
  undefined1 auVar103 [16];
  undefined1 auVar104 [16];
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  undefined1 in_vr56 [16];
  undefined1 auVar106 [16];
  undefined1 in_vr57 [16];
  undefined1 auVar107 [16];
  undefined1 auVar108 [16];
  float fVar109;
  undefined1 in_vr58 [16];
  float fVar110;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float fVar115;
  undefined1 in_vr61 [16];
  undefined1 auVar111 [16];
  undefined1 auVar112 [16];
  undefined1 auVar113 [16];
  float fVar116;
  undefined1 auVar114 [16];
  float fVar117;
  float fVar119;
  float fVar120;
  float fVar121;
  undefined1 in_vr62 [16];
  float fVar122;
  undefined1 auVar118 [16];
  float fVar123;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_4a0;
  undefined8 local_498;
  undefined8 local_490;
  float local_488;
  float local_484;
  undefined8 local_478;
  undefined8 local_468;
  undefined8 local_458;
  undefined8 local_448;
  undefined8 local_438;
  undefined8 local_428;
  undefined8 local_418;
  undefined8 local_408;
  longlong local_400;
  undefined4 local_3f0;
  float local_3ec;
  float local_3e8;
  float local_3e4;
  float local_3e0;
  float local_3dc;
  float local_3d8;
  float local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  float local_3c4;
  undefined4 local_3c0;
  float local_3bc;
  undefined4 local_3b8;
  float local_3b4;
  float local_3b0;
  longlong local_3a8;
  undefined1 local_3a0 [8];
  undefined8 local_398;
  undefined1 local_390 [8];
  undefined8 local_388;
  undefined1 local_380 [8];
  undefined8 local_378;
  undefined1 local_370 [8];
  undefined8 local_368;
  undefined1 local_360 [8];
  undefined8 local_358;
  undefined1 local_350 [8];
  undefined8 local_348;
  undefined1 local_340 [8];
  undefined8 local_338;
  undefined1 local_330 [8];
  undefined8 local_328;
  undefined1 local_320 [8];
  undefined8 local_318;
  float local_310;
  float local_30c;
  float local_308;
  float local_304;
  float local_300;
  float local_2fc;
  float local_2f8;
  float local_2f4;
  float local_2f0;
  float local_2ec;
  float local_2e8;
  float local_2e4;
  undefined4 local_2e0;
  float local_2dc;
  float local_2d8;
  float local_2d4;
  undefined4 local_2d0;
  float local_2cc;
  float local_2c8;
  float local_2c4;
  undefined4 local_2c0;
  float local_2bc;
  float local_2b8;
  float local_2b4;
  undefined4 local_2b0;
  float local_2ac;
  float local_2a8;
  float local_2a4;
  undefined4 local_2a0;
  float local_29c;
  float local_298;
  float local_294;
  undefined4 local_290;
  float local_28c;
  float local_288;
  float local_284;
  undefined4 local_280;
  float local_27c;
  float local_278;
  float local_274;
  undefined4 local_270;
  float local_26c;
  float local_268;
  float local_264;
  longlong local_260;
  undefined4 local_248;
  float fStack_244;
  undefined4 local_238;
  float fStack_234;
  undefined1 auStack_230 [12];
  float local_224;
  undefined1 auStack_220 [12];
  undefined4 local_214;
  undefined4 local_208;
  float fStack_204;
  undefined1 auStack_200 [12];
  undefined4 local_1f4;
  undefined1 auStack_1f0 [12];
  float local_1e4;
  undefined1 auStack_1e0 [12];
  undefined4 local_1d4;
  undefined1 auStack_1d0 [12];
  float local_1c4;
  undefined1 auStack_1c0 [12];
  float local_1b4;
  undefined1 auStack_1b0 [12];
  float local_1a4;
  ulonglong local_1a0;
  ulonglong local_198;
  undefined1 auStack_190 [12];
  float local_184;
  undefined1 auStack_180 [12];
  float local_174;
  undefined1 auStack_170 [12];
  float local_164;
  undefined1 auStack_160 [12];
  float local_154;
  undefined1 auStack_150 [12];
  float local_144;
  undefined4 local_138;
  float fStack_134;
  undefined1 auStack_130 [12];
  float local_124;
  undefined1 auStack_120 [12];
  float local_114;
  undefined1 auStack_110 [12];
  float local_104;
  undefined1 auVar63 [16];
  undefined1 auVar67 [16];
  undefined1 auVar72 [16];
  undefined1 auVar76 [16];
  undefined1 auVar80 [16];
  undefined1 auVar84 [16];
  undefined1 auVar86 [16];
  undefined1 auVar91 [16];
  undefined1 auVar105 [16];
  
  uVar23 = ZEXT48(&stack0x00000000);
  FUN_82efc8d0();
  iVar24 = FUN_82efd1b8();
  dVar43 = 1.0;
  dVar45 = 0.0;
  iVar22 = (int)param_2;
  if ((param_3 & 0xffffffff) != 0) {
    iVar25 = func_0x8273aed0(DAT_833b98b8,1);
    dVar41 = (double)func_0x82eeb500();
    uVar57 = in_vr56._8_8_;
    iVar37 = (int)param_3;
    uVar29 = param_4 & 2;
    local_3b0 = (float)((double)*(float *)(iVar37 + 0x3e0) * dVar41);
    dVar41 = (double)local_3b0;
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x140) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x140) != 0)))) {
      altv207_13(in_vs32,in_vs43);
      local_478 = CONCAT44((float)dVar45,(float)dVar45);
      *(undefined1 (*) [16])((uint)(local_3a0 + in_r0) & 0xfffffff0) = in_vr58;
    }
    else {
      local_398 = *(undefined8 *)(iVar37 + 8);
      in_vr62 = vectorSplatImmediateSignedWord128(1);
      in_vr61 = vectorSplatImmediateSignedWord128(0);
      altv207_13(in_vs32,in_vs38);
      in_register_000103c0 =
           in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
           + in_register_000103f8 * in_register_000103f8;
      auVar49 = vectorConvertFromSignedFixedPoint128(in_vr62,1);
      auVar47._8_8_ = in_vr13._8_8_;
      auVar47._4_4_ = in_register_000103c0 * auVar49._4_4_;
      auVar47._0_4_ = in_register_000103c0 * auVar49._0_4_;
      in_vr13._0_8_ = auVar47._0_8_;
      in_vr13._8_4_ = in_register_000103c0 * auVar49._8_4_;
      in_vr13._12_4_ = in_register_000103c0 * auVar49._12_4_;
      local_478 = *(undefined8 *)(iVar37 + 0x88);
      auVar46._8_8_ = in_vr12._8_8_;
      auVar46._4_4_ = (1.0 / SQRT(in_register_000103c0)) * (1.0 / SQRT(in_register_000103c0));
      auVar46._0_4_ = (1.0 / SQRT(in_register_000103c0)) * (1.0 / SQRT(in_register_000103c0));
      auVar49._4_8_ = auVar46._0_8_;
      auVar49._12_4_ = (1.0 / SQRT(in_register_000103c0)) * (1.0 / SQRT(in_register_000103c0));
      auVar49._0_4_ = 0;
      in_vr12 = auVar49 << 0x20;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr13;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      altv207_13(in_vs32,in_vs36);
      pfVar38 = (float *)((uint)(local_3a0 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_000103b0;
      pfVar38[1] = in_register_000103b4;
      pfVar38[2] = in_register_000103b8;
      pfVar38[3] = in_vr59;
      in_register_000103c4 = in_register_000103c0;
      in_register_000103c8 = in_register_000103c0;
      in_vr60 = in_register_000103c0;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x144) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x144) != 0)))) {
      altv207_13(in_vs32,in_vs43);
      local_468 = CONCAT44((float)dVar45,(float)dVar45);
      puVar36 = (undefined4 *)((uint)(local_390 + in_r0) & 0xfffffff0);
      *puVar36 = in_register_00010350;
      puVar36[1] = in_register_00010354;
      puVar36[2] = in_register_00010358;
      puVar36[3] = in_vr53;
    }
    else {
      local_388 = *(undefined8 *)(iVar37 + 0x18);
      in_vr57 = vectorSplatImmediateSignedWord128(1);
      auVar49 = vectorSplatImmediateSignedWord128(0);
      uVar57 = auVar49._8_8_;
      altv207_13(in_vs32,in_vs38);
      in_register_00010370 =
           in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
           + in_register_000103f8 * in_register_000103f8;
      auVar49 = vectorConvertFromSignedFixedPoint128(in_vr57,1);
      auVar58._8_8_ = in_vr13._8_8_;
      auVar58._4_4_ = in_register_00010370 * auVar49._4_4_;
      auVar58._0_4_ = in_register_00010370 * auVar49._0_4_;
      in_vr13._0_8_ = auVar58._0_8_;
      in_vr13._8_4_ = in_register_00010370 * auVar49._8_4_;
      in_vr13._12_4_ = in_register_00010370 * auVar49._12_4_;
      local_468 = *(undefined8 *)(iVar37 + 0x98);
      auVar103._8_8_ = in_vr12._8_8_;
      auVar103._4_4_ = (1.0 / SQRT(in_register_00010370)) * (1.0 / SQRT(in_register_00010370));
      auVar103._0_4_ = (1.0 / SQRT(in_register_00010370)) * (1.0 / SQRT(in_register_00010370));
      auVar48._4_8_ = auVar103._0_8_;
      auVar48._12_4_ = (1.0 / SQRT(in_register_00010370)) * (1.0 / SQRT(in_register_00010370));
      auVar48._0_4_ = 0;
      in_vr12 = auVar48 << 0x20;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr13;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      altv207_13(in_vs32,in_vs36);
      puVar36 = (undefined4 *)((uint)(local_390 + in_r0) & 0xfffffff0);
      *puVar36 = in_register_00010360;
      puVar36[1] = in_register_00010364;
      puVar36[2] = in_register_00010368;
      puVar36[3] = in_vr54;
      in_register_00010374 = in_register_00010370;
      in_register_00010378 = in_register_00010370;
      in_vr55 = in_register_00010370;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x148) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x148) != 0)))) {
      in_vs48 = altv207_13(in_vs32,in_vs43);
      local_458 = CONCAT44((float)dVar45,(float)dVar45);
      *(undefined1 (*) [16])((uint)(local_380 + in_r0) & 0xfffffff0) = in_vr48;
    }
    else {
      local_378 = *(undefined8 *)(iVar37 + 0x28);
      auVar49 = vectorSplatImmediateSignedWord128(1);
      vectorSplatImmediateSignedWord128(0);
      auVar49 = vectorConvertFromSignedFixedPoint128(auVar49,1);
      local_458 = *(undefined8 *)(iVar37 + 0xa8);
      altv207_13(in_vs32,in_vs38);
      fVar116 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
      auVar59._8_8_ = in_vr13._8_8_;
      auVar59._4_4_ = fVar116 * auVar49._4_4_;
      auVar59._0_4_ = fVar116 * auVar49._0_4_;
      in_vr13._0_8_ = auVar59._0_8_;
      in_vr13._8_4_ = fVar116 * auVar49._8_4_;
      in_vr13._12_4_ = fVar116 * auVar49._12_4_;
      auVar50._8_8_ = in_vr12._8_8_;
      auVar50._4_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar50._0_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar9._4_8_ = auVar50._0_8_;
      auVar9._12_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar9._0_4_ = 0;
      in_vr12 = auVar9 << 0x20;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr13;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      in_vs49 = altv207_13(in_vs32,in_vs36);
      puVar36 = (undefined4 *)((uint)(local_380 + in_r0) & 0xfffffff0);
      *puVar36 = in_register_00010310;
      puVar36[1] = in_register_00010314;
      puVar36[2] = in_register_00010318;
      puVar36[3] = in_vr49;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x14c) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x14c) != 0)))) {
      in_vs43 = altv207_13(in_vs32,in_vs43);
      local_448 = CONCAT44((float)dVar45,(float)dVar45);
      puVar36 = (undefined4 *)((uint)(local_370 + in_r0) & 0xfffffff0);
      *puVar36 = in_register_000102b0;
      puVar36[1] = in_register_000102b4;
      puVar36[2] = in_register_000102b8;
      puVar36[3] = in_vr43;
    }
    else {
      local_368 = *(undefined8 *)(iVar37 + 0x38);
      in_vr47 = vectorSplatImmediateSignedWord128(1);
      in_vr46 = vectorSplatImmediateSignedWord128(0);
      auVar49 = vectorConvertFromSignedFixedPoint128(in_vr47,1);
      local_448 = *(undefined8 *)(iVar37 + 0xb8);
      altv207_13(in_vs32,in_vs38);
      fVar116 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
      auVar96._8_8_ = in_vr45._8_8_;
      auVar96._4_4_ = fVar116;
      auVar96._0_4_ = fVar116;
      in_vr45._0_8_ = auVar96._0_8_;
      in_vr45._8_4_ = fVar116;
      in_vr45._12_4_ = fVar116;
      auVar60._8_8_ = in_vr13._8_8_;
      auVar60._4_4_ = fVar116 * auVar49._4_4_;
      auVar60._0_4_ = fVar116 * auVar49._0_4_;
      in_vr13._0_8_ = auVar60._0_8_;
      in_vr13._8_4_ = fVar116 * auVar49._8_4_;
      in_vr13._12_4_ = fVar116 * auVar49._12_4_;
      auVar51._8_8_ = in_vr12._8_8_;
      auVar51._4_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar51._0_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar10._4_8_ = auVar51._0_8_;
      auVar10._12_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar10._0_4_ = 0;
      in_vr12 = auVar10 << 0x20;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr13;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      in_vs44 = altv207_13(in_vs32,in_vs36);
      pfVar38 = (float *)((uint)(local_370 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_000102c0;
      pfVar38[1] = in_register_000102c4;
      pfVar38[2] = in_register_000102c8;
      pfVar38[3] = in_vr44;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x150) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x150) != 0)))) {
      in_vs38 = altv207_13(in_vs32,in_vs43);
      local_438 = CONCAT44((float)dVar45,(float)dVar45);
      pfVar38 = (float *)((uint)(local_360 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_00010260;
      pfVar38[1] = in_register_00010264;
      pfVar38[2] = in_register_00010268;
      pfVar38[3] = in_vr38;
    }
    else {
      local_358 = *(undefined8 *)(iVar37 + 0x48);
      in_vr42 = vectorSplatImmediateSignedWord128(1);
      in_vr41 = vectorSplatImmediateSignedWord128(0);
      auVar49 = vectorConvertFromSignedFixedPoint128(in_vr42,1);
      local_438 = *(undefined8 *)(iVar37 + 200);
      altv207_13(in_vs32,in_vs38);
      in_register_00010280 =
           in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
           + in_register_000103f8 * in_register_000103f8;
      auVar61._8_8_ = in_vr13._8_8_;
      auVar61._4_4_ = in_register_00010280 * auVar49._4_4_;
      auVar61._0_4_ = in_register_00010280 * auVar49._0_4_;
      in_vr13._0_8_ = auVar61._0_8_;
      in_vr13._8_4_ = in_register_00010280 * auVar49._8_4_;
      in_vr13._12_4_ = in_register_00010280 * auVar49._12_4_;
      auVar52._8_8_ = in_vr12._8_8_;
      auVar52._4_4_ = (1.0 / SQRT(in_register_00010280)) * (1.0 / SQRT(in_register_00010280));
      auVar52._0_4_ = (1.0 / SQRT(in_register_00010280)) * (1.0 / SQRT(in_register_00010280));
      auVar11._4_8_ = auVar52._0_8_;
      auVar11._12_4_ = (1.0 / SQRT(in_register_00010280)) * (1.0 / SQRT(in_register_00010280));
      auVar11._0_4_ = 0;
      in_vr12 = auVar11 << 0x20;
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs45 = vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr13;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      in_vs39 = altv207_13(in_vs32,in_vs36);
      puVar36 = (undefined4 *)((uint)(local_360 + in_r0) & 0xfffffff0);
      *puVar36 = in_register_00010270;
      puVar36[1] = in_register_00010274;
      puVar36[2] = in_register_00010278;
      puVar36[3] = in_vr39;
      in_register_00010284 = in_register_00010280;
      in_register_00010288 = in_register_00010280;
      in_vr40 = in_register_00010280;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x154) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x154) != 0)))) {
      altv207_13(in_vs32,in_vs43);
      local_428 = CONCAT44((float)dVar45,(float)dVar45);
      pfVar38 = (float *)((uint)(local_350 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_00010210;
      pfVar38[1] = in_register_00010214;
      pfVar38[2] = in_register_00010218;
      pfVar38[3] = in_vr33;
    }
    else {
      local_348 = *(undefined8 *)(iVar37 + 0x58);
      in_vr37 = vectorSplatImmediateSignedWord128(1);
      in_vr36 = vectorSplatImmediateSignedWord128(0);
      vectorConvertFromSignedFixedPoint128(in_vr37,1);
      local_428 = *(undefined8 *)(iVar37 + 0xd8);
      altv207_13(in_vs32,in_vs38);
      in_register_00010230 =
           in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
           + in_register_000103f8 * in_register_000103f8;
      auVar5._0_4_ = in_register_00010230;
      auVar5._4_4_ = in_register_00010230;
      auVar5._8_4_ = in_register_00010230;
      auVar5._12_4_ = in_register_00010230;
      auVar6._0_4_ = in_register_00010230;
      auVar6._4_4_ = in_register_00010230;
      auVar6._8_4_ = in_register_00010230;
      auVar6._12_4_ = in_register_00010230;
      in_vr13 = auVar5 | auVar6;
      auVar53._8_8_ = in_vr12._8_8_;
      auVar53._4_4_ = (1.0 / SQRT(in_register_00010230)) * (1.0 / SQRT(in_register_00010230));
      auVar53._0_4_ = (1.0 / SQRT(in_register_00010230)) * (1.0 / SQRT(in_register_00010230));
      in_vr12._0_8_ = auVar53._0_8_;
      in_vr12._8_4_ = (1.0 / SQRT(in_register_00010230)) * (1.0 / SQRT(in_register_00010230));
      in_vr12._12_4_ = (1.0 / SQRT(in_register_00010230)) * (1.0 / SQRT(in_register_00010230));
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs44 = vectorConditionalSelect(in_vs32,in_vs45,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr12;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      altv207_13(in_vs32,in_vs36);
      pfVar38 = (float *)((uint)(local_350 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_00010220;
      pfVar38[1] = in_register_00010224;
      pfVar38[2] = in_register_00010228;
      pfVar38[3] = in_vr34;
      in_register_00010234 = in_register_00010230;
      in_register_00010238 = in_register_00010230;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x158) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x158) != 0)))) {
      altv207_13(in_vs32,in_vs43);
      local_418 = CONCAT44((float)dVar45,(float)dVar45);
      pfVar38 = (float *)((uint)(local_340 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_000103b0;
      pfVar38[1] = in_register_000103b4;
      pfVar38[2] = in_register_000103b8;
      pfVar38[3] = in_vr59;
    }
    else {
      local_338 = *(undefined8 *)(iVar37 + 0x68);
      auVar49 = vectorSplatImmediateSignedWord128(1);
      in_vr62 = vectorSplatImmediateSignedWord128(0);
      vectorConvertFromSignedFixedPoint128(auVar49,1);
      local_418 = *(undefined8 *)(iVar37 + 0xe8);
      altv207_13(in_vs32,in_vs38);
      fVar116 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
      auVar111._8_8_ = in_vr61._8_8_;
      auVar111._4_4_ = fVar116;
      auVar111._0_4_ = fVar116;
      in_vr13._0_8_ = auVar111._0_8_;
      in_vr13._8_4_ = fVar116;
      in_vr13._12_4_ = fVar116;
      auVar54._8_8_ = in_vr12._8_8_;
      auVar54._4_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar54._0_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      in_vr12._0_8_ = auVar54._0_8_;
      in_vr12._8_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      in_vr12._12_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs44 = vectorConditionalSelect(in_vs32,in_vs45,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr12;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      altv207_13(in_vs32,in_vs36);
      pfVar38 = (float *)((uint)(local_340 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_000103c0;
      pfVar38[1] = in_register_000103c4;
      pfVar38[2] = in_register_000103c8;
      pfVar38[3] = in_vr60;
      in_vr61 = in_vr13;
    }
    if (((uVar29 == 0) || (*(int *)(iVar37 + 0x15c) == 0)) &&
       (((param_4 & 1) == 0 || (*(int *)(iVar37 + 0x15c) != 0)))) {
      altv207_13(in_vs32,in_vs43);
      local_408 = CONCAT44((float)dVar45,(float)dVar45);
      puVar36 = (undefined4 *)((uint)(local_330 + in_r0) & 0xfffffff0);
      *puVar36 = in_register_00010360;
      puVar36[1] = in_register_00010364;
      puVar36[2] = in_register_00010368;
      puVar36[3] = in_vr54;
    }
    else {
      local_328 = *(undefined8 *)(iVar37 + 0x78);
      in_vr58 = vectorSplatImmediateSignedWord128(1);
      in_vr57 = vectorSplatImmediateSignedWord128(0);
      vectorConvertFromSignedFixedPoint128(in_vr58,1);
      local_408 = *(undefined8 *)(iVar37 + 0xf8);
      altv207_13(in_vs32,in_vs39);
      fVar116 = in_register_000103f0 * in_register_000103f0 +
                in_register_000103f4 * in_register_000103f4 +
                in_register_000103f8 * in_register_000103f8;
      auVar106._4_4_ = fVar116;
      auVar106._8_8_ = uVar57;
      auVar106._0_4_ = fVar116;
      in_vr13._0_8_ = auVar106._0_8_;
      in_vr13._8_4_ = fVar116;
      in_vr13._12_4_ = fVar116;
      auVar55._8_8_ = in_vr12._8_8_;
      auVar55._4_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      auVar55._0_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      in_vr12._0_8_ = auVar55._0_8_;
      in_vr12._8_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      in_vr12._12_4_ = (1.0 / SQRT(fVar116)) * (1.0 / SQRT(fVar116));
      in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,in_vs44,in_vs42);
      in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
      in_vs44 = vectorConditionalSelect(in_vs32,in_vs45,in_vs41);
      *(undefined1 (*) [16])((int)&local_4a0 + in_r0 & 0xfffffff0) = in_vr12;
      local_498 = CONCAT44(local_498._0_4_,(float)dVar45);
      altv207_13(in_vs32,in_vs37);
      pfVar38 = (float *)((uint)(local_330 + in_r0) & 0xfffffff0);
      *pfVar38 = in_register_00010370;
      pfVar38[1] = in_register_00010374;
      pfVar38[2] = in_register_00010378;
      pfVar38[3] = in_vr55;
    }
    dVar44 = 0.0010000000474974513;
    if (0.0010000000474974513 < dVar41) {
      if (((uVar29 != 0) && (*(int *)(iVar37 + 0x2a0) != 0)) ||
         (((param_4 & 1) != 0 && (*(int *)(iVar37 + 0x2a0) == 0)))) {
        local_478 = CONCAT44((float)((double)(float)((double)*(float *)(iVar37 + 0x328) -
                                                    (double)local_478._0_4_) * dVar41 +
                                    (double)local_478._0_4_),
                             (float)((double)(float)((double)*(float *)(iVar37 + 0x32c) -
                                                    (double)local_478._4_4_) * dVar41 +
                                    (double)local_478._4_4_));
      }
      if (((uVar29 != 0) && (*(int *)(iVar37 + 0x2a4) != 0)) ||
         (((param_4 & 1) != 0 && (*(int *)(iVar37 + 0x2a4) == 0)))) {
        local_468 = CONCAT44((float)((double)(float)((double)*(float *)(iVar37 + 0x338) -
                                                    (double)local_468._0_4_) * dVar41 +
                                    (double)local_468._0_4_),
                             (float)((double)(float)((double)*(float *)(iVar37 + 0x33c) -
                                                    (double)local_468._4_4_) * dVar41 +
                                    (double)local_468._4_4_));
      }
      if (((uVar29 != 0) && (*(int *)(iVar37 + 0x2a8) != 0)) ||
         (((param_4 & 1) != 0 && (*(int *)(iVar37 + 0x2a8) == 0)))) {
        local_458 = CONCAT44((float)((double)(float)((double)*(float *)(iVar37 + 0x348) -
                                                    (double)local_458._0_4_) * dVar41 +
                                    (double)local_458._0_4_),
                             (float)((double)(float)((double)*(float *)(iVar37 + 0x34c) -
                                                    (double)local_458._4_4_) * dVar41 +
                                    (double)local_458._4_4_));
      }
      if (((uVar29 != 0) && (*(int *)(iVar37 + 0x2ac) != 0)) ||
         (((param_4 & 1) != 0 && (*(int *)(iVar37 + 0x2ac) == 0)))) {
        local_448 = CONCAT44((float)((double)(float)((double)*(float *)(iVar37 + 0x358) -
                                                    (double)local_448._0_4_) * dVar41 +
                                    (double)local_448._0_4_),
                             (float)((double)(float)((double)*(float *)(iVar37 + 0x35c) -
                                                    (double)local_448._4_4_) * dVar41 +
                                    (double)local_448._4_4_));
      }
      if (((uVar29 != 0) && (*(int *)(iVar37 + 0x2b0) != 0)) ||
         (((param_4 & 1) != 0 && (*(int *)(iVar37 + 0x2b0) == 0)))) {
        local_438 = CONCAT44((float)((double)(float)((double)*(float *)(iVar37 + 0x368) -
                                                    (double)local_438._0_4_) * dVar41 +
                                    (double)local_438._0_4_),
                             (float)((double)(float)((double)*(float *)(iVar37 + 0x36c) -
                                                    (double)local_438._4_4_) * dVar41 +
                                    (double)local_438._4_4_));
      }
      if (((uVar29 != 0) && (*(int *)(iVar37 + 0x2b4) != 0)) ||
         (((param_4 & 1) != 0 && (*(int *)(iVar37 + 0x2b4) == 0)))) {
        local_428 = CONCAT44((float)((double)(float)((double)*(float *)(iVar37 + 0x378) -
                                                    (double)local_428._0_4_) * dVar41 +
                                    (double)local_428._0_4_),
                             (float)((double)(float)((double)*(float *)(iVar37 + 0x37c) -
                                                    (double)local_428._4_4_) * dVar41 +
                                    (double)local_428._4_4_));
      }
    }
    if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
      iVar34 = *(int *)(iVar22 + 0x1e8) * 0x10;
      iVar35 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
      iVar39 = iVar35 + iVar34;
      *(undefined4 *)(iVar35 + iVar34) = 0x13;
      *(undefined4 *)(iVar39 + 8) = 9;
      *(undefined4 *)(iVar39 + 0x10) = 0;
      *(undefined4 *)(iVar39 + 0x14) = 8;
      FUN_82efcac0(iVar39 + 0x20,uVar23 - 0x480,0x80);
      iVar35 = *(int *)(iVar39 + 8);
      iVar34 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar34 + iVar22) = *(int *)(iVar34 + iVar22) + 1;
      *(int *)(iVar22 + 0x1e8) = iVar35 + 1 + *(int *)(iVar22 + 0x1e8);
    }
    else {
      func_0x82371440(*(int *)(iVar22 + 0x1c8),0,uVar23 - 0x480,8,0xc000000000000000);
    }
    if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
      iVar34 = *(int *)(iVar22 + 0x1e8) * 0x10;
      iVar35 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
      iVar39 = iVar35 + iVar34;
      *(undefined4 *)(iVar35 + iVar34) = 0x1f;
      *(undefined4 *)(iVar39 + 8) = 9;
      *(undefined4 *)(iVar39 + 0x10) = 0;
      *(undefined4 *)(iVar39 + 0x14) = 8;
      FUN_82efcac0(iVar39 + 0x20,uVar23 - 0x480,0x80);
      iVar35 = *(int *)(iVar39 + 8);
      iVar34 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar34 + iVar22) = *(int *)(iVar34 + iVar22) + 1;
      *(int *)(iVar22 + 0x1e8) = iVar35 + 1 + *(int *)(iVar22 + 0x1e8);
    }
    else {
      func_0x82371518(*(int *)(iVar22 + 0x1c8),0,uVar23 - 0x480,8,0xc000000000000000);
    }
    if (iVar25 != 0) {
      lVar30 = uVar23 - 0x108;
      lVar40 = 8;
      puVar26 = (undefined8 *)(iVar25 + 0x1a8);
      do {
        puVar26 = puVar26 + 1;
        lVar30 = lVar30 + 8;
        *(undefined8 *)lVar30 = *puVar26;
        lVar40 = lVar40 + -1;
      } while (lVar40 != 0);
      altv207_13(in_vs32,in_vs36);
      altv207_13(in_vs32,in_vs35);
      lVar30 = 0;
      auVar49 = altv207_13(in_vs32,in_vs62);
      lVar33 = uVar23 - 0x3a0;
      altv207_13(in_vs32,auVar49);
      lVar28 = param_3 + 0x2a0;
      lVar31 = param_3 + 0x2c0;
      lVar40 = 8;
      do {
        uVar1 = ((int *)lVar28)[-0x58];
        uVar29 = (ulonglong)uVar1;
        fVar110 = in_vr58._12_4_;
        fVar109 = in_vr58._8_4_;
        fVar115 = in_vr58._4_4_;
        fVar116 = in_vr58._0_4_;
        puVar2 = (ulonglong *)lVar33;
        if ((uVar1 != 0) && ((param_4 & 4) == 0)) {
          auVar101._8_8_ = in_vr47._8_8_;
          auVar99._8_8_ = in_vr46._8_8_;
          auVar97._8_8_ = in_vr45._8_8_;
          auVar93._8_8_ = in_vr42._8_8_;
          auVar88._8_8_ = in_vr41._8_8_;
          if (uVar1 == 1) {
            uVar29 = *puVar2;
            _local_208 = CONCAT44((int)(puVar2[1] >> 0x20),(float)dVar45);
            auVar101._4_4_ = in_register_000103b8;
            auVar101._0_4_ = fVar109;
            in_vr47._0_8_ = auVar101._0_8_;
            in_vr47._8_4_ = in_register_000103f8;
            in_vr47._12_4_ = in_register_000103c8;
            auVar99._4_4_ = in_vr59;
            auVar99._0_4_ = fVar110;
            in_vr46._0_8_ = auVar99._0_8_;
            in_vr46._8_4_ = in_vr63;
            in_vr46._12_4_ = in_vr60;
            in_vs62 = altv207_13(in_vs32,auVar49);
            fVar117 = in_vr62._0_4_;
            fVar119 = in_vr62._4_4_;
            fVar120 = in_vr62._8_4_;
            fVar122 = in_vr62._12_4_;
            fVar121 = fVar117 * fVar116 + fVar119 * in_register_000103b0 +
                      fVar120 * in_register_000103f0 + fVar122 * in_register_000103c0;
            auVar97._4_4_ = fVar121;
            auVar97._0_4_ = fVar121;
            in_vr45._0_8_ = auVar97._0_8_;
            in_vr45._8_4_ = fVar121;
            in_vr45._12_4_ = fVar121;
            in_register_00010280 =
                 fVar117 * fVar115 + fVar119 * in_register_000103b4 + fVar120 * in_register_000103f4
                 + fVar122 * in_register_000103c4;
            fVar123 = fVar117 * fVar109 + fVar119 * in_register_000103b8 +
                      fVar120 * in_register_000103f8 + fVar122 * in_register_000103c8;
            in_register_00010284 =
                 fVar117 * fVar110 + fVar119 * in_vr59 + fVar120 * in_vr63 + fVar122 * in_vr60;
            auVar93._4_4_ = in_register_00010284;
            auVar93._0_4_ = in_register_00010284;
            in_vr42._0_8_ = auVar93._0_8_;
            in_vr42._8_4_ = in_register_00010284;
            in_vr42._12_4_ = in_register_00010284;
            auVar88._4_4_ = fVar123;
            auVar88._0_4_ = fVar121;
            auVar12._4_8_ = auVar88._0_8_;
            auVar12._12_4_ = fVar121;
            auVar12._0_4_ = 0;
            in_vr41 = auVar12 << 0x20;
            pfVar38 = (float *)(in_r0 + (int)puVar2 & 0xfffffff0);
            *pfVar38 = fVar121;
            pfVar38[1] = in_register_00010280;
            pfVar38[2] = fVar123;
            pfVar38[3] = in_register_00010284;
            in_register_00010288 = in_register_00010280;
            in_vr40 = in_register_00010284;
            in_register_000102c0 = in_register_00010280;
            in_register_000102c4 = in_register_00010280;
            in_register_000102c8 = in_register_00010280;
            in_vr44 = in_register_00010280;
          }
          else {
            fVar121 = in_register_000103f0 * in_register_000103f0 +
                      in_register_000103f4 * in_register_000103f4 +
                      in_register_000103f8 * in_register_000103f8;
            in_vr37 = vectorSplatImmediateSignedWord128(1);
            in_vr36 = vectorSplatImmediateSignedWord128(0);
            in_vs35 = altv300_21(in_vs32,in_vs52);
            altv207_13(in_vs32,in_vs40);
            auVar118._8_8_ = in_vr62._8_8_;
            auVar118._4_4_ = in_register_00010230;
            auVar118._0_4_ = in_register_00010230;
            in_vr62._0_8_ = auVar118._0_8_;
            in_vr62._8_4_ = in_register_00010230;
            in_vr62._12_4_ = in_register_00010230;
            vectorConvertFromSignedFixedPoint128(in_vr37,1);
            fVar123 = in_register_00010220 * in_register_00010230;
            fVar117 = in_register_00010224 * in_register_00010230;
            fVar119 = in_register_00010228 * in_register_00010230;
            fVar120 = in_vr34 * in_register_00010230;
            auVar112._8_8_ = in_vr61._8_8_;
            auVar112._4_4_ = fVar117;
            auVar112._0_4_ = fVar123;
            in_vr61._0_8_ = auVar112._0_8_;
            in_vr61._8_4_ = fVar119;
            in_vr61._12_4_ = fVar120;
            altv207_13(in_vs32,in_vs36);
            uVar27 = puVar2[1];
            auVar62._0_4_ = 1.0 / SQRT(fVar121);
            auVar62._8_8_ = in_vr13._8_8_;
            auVar62._4_4_ = 1.0 / SQRT(fVar121);
            auVar63._0_8_ = auVar62._0_8_;
            auVar63._8_4_ = 1.0 / SQRT(fVar121);
            auVar63._12_4_ = 1.0 / SQRT(fVar121);
            *(undefined1 (*) [16])((uint)(auStack_180 + in_r0) & 0xfffffff0) = in_vr61;
            local_174 = (float)dVar45;
            auVar46 = vectorNegativeMultiplySubtractFloatingPoint(in_vs40,in_vs41,in_vs32);
            auVar47 = vectorMultiplyAddFloatingPoint(in_vs45,auVar46,in_vs45);
            auVar64._8_8_ = auVar63._8_8_;
            auVar64._4_4_ = in_register_000103f4 * auVar62._4_4_;
            auVar64._0_4_ = in_register_000103f0 * auVar62._0_4_;
            auVar13._0_8_ = auVar64._0_8_;
            auVar13._8_4_ = in_register_000103f8 * auVar63._8_4_;
            auVar65._8_8_ = auVar13._4_8_ << 0x20;
            in_vs41 = vectorConditionalSelect(auVar47,in_vs42,in_vs39);
            pfVar38 = (float *)((uint)(auStack_130 + in_r0) & 0xfffffff0);
            *pfVar38 = auVar62._0_4_ * auVar62._0_4_;
            pfVar38[1] = auVar62._4_4_ * auVar62._4_4_;
            pfVar38[2] = auVar63._8_4_ * auVar63._8_4_;
            pfVar38[3] = auVar63._12_4_ * auVar63._12_4_;
            local_124 = (float)dVar45;
            altv207_13(in_vs32,in_vs35);
            auVar65._4_4_ = in_register_00010230;
            auVar65._0_4_ = in_register_00010230;
            auVar14._0_8_ = auVar65._0_8_;
            auVar14._8_4_ = in_register_00010230;
            auVar66._8_8_ = auVar14._4_8_ << 0x20;
            auVar46 = vectorNegativeMultiplySubtractFloatingPoint(auVar47,in_vs43,in_vs42);
            pfVar38 = (float *)((uint)(auStack_110 + in_r0) & 0xfffffff0);
            *pfVar38 = in_register_00010230 * in_register_00010228;
            pfVar38[1] = in_register_00010230 * in_register_00010220;
            pfVar38[2] = in_register_00010230 * in_register_00010220;
            pfVar38[3] = in_register_00010230 * in_register_00010228;
            local_104 = (float)dVar43;
            altv207_13(in_vs32,auVar49);
            fVar121 = in_register_00010230 * in_register_00010230 +
                      in_register_00010230 * in_register_00010230 +
                      in_register_00010230 * in_register_00010230;
            auVar66._0_4_ = 1.0 / SQRT(fVar121);
            auVar66._4_4_ = 1.0 / SQRT(fVar121);
            auVar67._0_8_ = auVar66._0_8_;
            auVar67._8_4_ = 1.0 / SQRT(fVar121);
            auVar67._12_4_ = 1.0 / SQRT(fVar121);
            in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,auVar46,in_vs32);
            auVar47 = vectorMultiplyAddFloatingPoint(auVar47,in_vs39,auVar47);
            auVar68._8_8_ = auVar67._8_8_;
            auVar68._4_4_ = in_register_00010230 * auVar66._4_4_;
            auVar68._0_4_ = in_register_00010230 * auVar66._0_4_;
            auVar15._0_8_ = auVar68._0_8_;
            auVar15._8_4_ = in_register_00010230 * auVar67._8_4_;
            auVar69._8_8_ = auVar15._4_8_ << 0x20;
            in_vs42 = vectorConditionalSelect(auVar47,in_vs43,in_vs40);
            pfVar38 = (float *)((uint)(auStack_120 + in_r0) & 0xfffffff0);
            *pfVar38 = auVar66._0_4_ * auVar66._0_4_;
            pfVar38[1] = auVar66._4_4_ * auVar66._4_4_;
            pfVar38[2] = auVar67._8_4_ * auVar67._8_4_;
            pfVar38[3] = auVar67._12_4_ * auVar67._12_4_;
            local_114 = (float)dVar45;
            altv207_13(in_vs32,in_vs49);
            auVar69._4_4_ = in_register_00010230;
            auVar69._0_4_ = in_register_00010230;
            auVar16._0_8_ = auVar69._0_8_;
            auVar16._8_4_ = in_register_00010230;
            auVar70._8_8_ = auVar16._4_8_ << 0x20;
            in_vs43 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,auVar47,in_vs43);
            pfVar38 = (float *)((uint)(auStack_230 + in_r0) & 0xfffffff0);
            *pfVar38 = in_register_00010228 * in_register_00010230;
            pfVar38[1] = in_register_00010220 * in_register_00010230;
            pfVar38[2] = in_register_00010228 * in_register_00010230;
            pfVar38[3] = in_register_00010224 * in_register_00010230;
            local_224 = (float)dVar43;
            altv207_13(in_vs32,in_vs47);
            fVar121 = fVar123 * fVar123 + fVar117 * fVar117 + fVar119 * fVar119;
            auVar70._0_4_ = 1.0 / SQRT(fVar121);
            auVar70._4_4_ = 1.0 / SQRT(fVar121);
            in_vr13._0_8_ = auVar70._0_8_;
            in_vr13._8_4_ = 1.0 / SQRT(fVar121);
            in_vr13._12_4_ = 1.0 / SQRT(fVar121);
            auVar7._0_4_ = fVar121;
            auVar7._4_4_ = fVar121;
            auVar7._8_4_ = fVar121;
            auVar7._12_4_ = fVar121;
            auVar8._0_4_ = fVar121;
            auVar8._4_4_ = fVar121;
            auVar8._8_4_ = fVar121;
            auVar8._12_4_ = fVar121;
            in_vr12 = auVar7 | auVar8;
            auVar46 = vectorNegativeMultiplySubtractFloatingPoint(in_vs42,in_vs43,in_vs32);
            in_vs32 = vectorMultiplyAddFloatingPoint(auVar47,auVar46,auVar47);
            uVar29 = uVar23 - 400;
            altv207_13(in_vs32,in_vs39);
            _local_248 = CONCAT44((int)(uVar27 >> 0x20),(float)dVar45);
            in_vs45 = vectorConditionalSelect(in_vs32,in_vs44,in_vs41);
            *(undefined1 (*) [16])((uint)(auStack_190 + in_r0) & 0xfffffff0) = in_vr13;
            local_184 = (float)dVar45;
            altv207_13(in_vs32,in_vs41);
            in_vs62 = altv207_13(in_vs32,in_vs35);
            auVar102._4_4_ = fVar117;
            auVar102._8_8_ = auVar101._8_8_;
            auVar102._0_4_ = in_register_00010230;
            in_vr47._0_8_ = auVar102._0_8_;
            in_vr47._8_4_ = fVar117;
            in_vr47._12_4_ = in_vr57._4_4_;
            auVar100._4_4_ = fVar119;
            auVar100._8_8_ = auVar99._8_8_;
            auVar100._0_4_ = in_register_00010230;
            in_vr46._0_8_ = auVar100._0_8_;
            in_vr46._8_4_ = fVar119;
            in_vr46._12_4_ = in_vr57._8_4_;
            auVar98._4_4_ = fVar120;
            auVar98._8_8_ = auVar97._8_8_;
            auVar98._0_4_ = in_register_00010230;
            in_vr45._0_8_ = auVar98._0_8_;
            in_vr45._8_4_ = fVar120;
            in_vr45._12_4_ = in_vr57._12_4_;
            in_register_00010260 =
                 in_register_00010230 * in_register_00010230 + in_register_00010230 * fVar123 +
                 in_register_00010230 * fVar123 + in_register_00010230 * in_vr57._0_4_;
            in_register_00010264 =
                 in_register_00010230 * in_register_00010230 + in_register_00010230 * fVar117 +
                 in_register_00010230 * fVar117 + in_register_00010230 * in_vr57._4_4_;
            in_register_00010268 =
                 in_register_00010230 * in_register_00010230 + in_register_00010230 * fVar119 +
                 in_register_00010230 * fVar119 + in_register_00010230 * in_vr57._8_4_;
            auVar94._4_4_ = in_register_00010268;
            auVar94._8_8_ = auVar93._8_8_;
            auVar94._0_4_ = in_register_00010268;
            in_vr42._0_8_ = auVar94._0_8_;
            in_vr42._8_4_ = in_register_00010268;
            in_vr42._12_4_ = in_register_00010268;
            in_vr38 = in_register_00010230 * in_register_00010230 + in_register_00010230 * fVar120 +
                      in_register_00010230 * fVar120 + in_register_00010230 * in_vr57._12_4_;
            auVar89._4_4_ = in_vr38;
            auVar89._8_8_ = auVar88._8_8_;
            auVar89._0_4_ = in_vr38;
            auVar17._4_8_ = auVar89._0_8_;
            auVar17._12_4_ = in_vr38;
            auVar17._0_4_ = 0;
            in_vr41 = auVar17 << 0x20;
            pfVar38 = (float *)(in_r0 + (int)puVar2 & 0xfffffff0);
            *pfVar38 = in_register_00010260;
            pfVar38[1] = in_register_00010264;
            pfVar38[2] = in_register_00010268;
            pfVar38[3] = in_vr38;
            in_register_00010210 = in_register_00010228;
            in_register_00010214 = in_register_00010220;
            in_register_00010218 = in_register_00010220;
            in_vr33 = in_register_00010228;
            in_register_00010280 = in_register_00010260;
            in_register_00010284 = in_register_00010268;
            in_register_00010288 = in_register_00010260;
            in_vr40 = in_register_00010268;
            in_register_000102c0 = in_register_00010260;
            in_register_000102c4 = in_register_00010260;
            in_register_000102c8 = in_register_00010260;
            in_vr44 = in_register_00010260;
            local_4a0 = lVar30;
            local_490 = lVar40;
            local_400 = lVar28;
            local_3a8 = -0x7dffdd70;
            local_260 = lVar31;
          }
        }
        uVar57 = in_vr12._8_8_;
        auVar83._8_8_ = in_vr37._8_8_;
        auVar90._8_8_ = in_vr41._8_8_;
        if (((int)lVar30 < 6) && (dVar44 < dVar41)) {
          local_318 = *(undefined8 *)((int)lVar31 + 8);
          iVar25 = *(int *)lVar28;
          if ((iVar25 != 0) && ((param_4 & 4) == 0)) {
            fVar123 = in_vr62._12_4_;
            fVar121 = in_vr62._8_4_;
            in_register_00010218 = in_vr62._4_4_;
            in_register_00010210 = in_vr62._0_4_;
            auVar81._8_8_ = in_vr36._8_8_;
            auVar113._8_8_ = in_vr61._8_8_;
            auVar107._8_8_ = in_vr57._8_8_;
            if (iVar25 == 1) {
              auVar83._4_4_ = in_register_000103f0;
              auVar83._0_4_ = fVar116;
              auVar84._0_8_ = auVar83._0_8_;
              auVar84._8_4_ = fVar115;
              auVar84._12_4_ = in_register_000103f4;
              auVar83._8_8_ = auVar84._8_8_;
              auVar81._4_4_ = in_register_000103c0;
              auVar81._0_4_ = in_register_000103b0;
              in_vr36._0_8_ = auVar81._0_8_;
              in_vr36._8_4_ = in_register_000103b4;
              in_vr36._12_4_ = in_register_000103c4;
              _local_138 = CONCAT44((int)((ulonglong)local_318 >> 0x20),(float)dVar45);
              auVar113._4_4_ = in_register_000103b8;
              auVar113._0_4_ = fVar109;
              in_vr61._0_8_ = auVar113._0_8_;
              in_vr61._8_4_ = in_register_000103f8;
              in_vr61._12_4_ = in_register_000103c8;
              auVar107._4_4_ = in_vr59;
              auVar107._0_4_ = fVar110;
              in_vr57._0_8_ = auVar107._0_8_;
              in_vr57._8_4_ = in_vr63;
              in_vr57._12_4_ = in_vr60;
              in_vs62 = altv207_13(in_vs32,auVar49);
              pfVar38 = (float *)((uint)(local_320 + in_r0) & 0xfffffff0);
              *pfVar38 = in_register_00010210 * fVar116 +
                         in_register_00010218 * in_register_000103b0 +
                         fVar121 * in_register_000103f0 + fVar123 * in_register_000103c0;
              pfVar38[1] = in_register_00010210 * fVar115 +
                           in_register_00010218 * in_register_000103b4 +
                           fVar121 * in_register_000103f4 + fVar123 * in_register_000103c4;
              pfVar38[2] = in_register_00010210 * fVar109 +
                           in_register_00010218 * in_register_000103b8 +
                           fVar121 * in_register_000103f8 + fVar123 * in_register_000103c8;
              pfVar38[3] = in_register_00010210 * fVar110 + in_register_00010218 * in_vr59 +
                           fVar121 * in_vr63 + fVar123 * in_vr60;
              in_register_00010210 = fVar116;
              in_register_00010214 = in_register_000103b0;
              in_register_00010218 = in_register_000103f0;
              in_vr33 = in_register_000103c0;
              in_register_00010230 = fVar109;
              in_register_00010234 = in_register_000103f8;
              in_register_00010238 = fVar110;
            }
            else {
              fVar116 = in_register_000103f0 * in_register_000103f0 +
                        in_register_000103f4 * in_register_000103f4 +
                        in_register_000103f8 * in_register_000103f8;
              auVar103 = vectorSplatImmediateSignedWord128(1);
              in_vr47 = vectorSplatImmediateSignedWord128(0);
              altv300_21(in_vs32,in_vs52);
              auVar48 = altv207_13(in_vs32,in_vs40);
              vectorConvertFromSignedFixedPoint128(auVar103,1);
              in_register_000102c0 = in_vr45._4_4_;
              in_register_000102c4 = in_vr45._12_4_;
              in_register_000102c8 = in_vr45._0_4_;
              in_vr44 = in_vr45._8_4_;
              fVar115 = in_vr46._0_4_;
              auVar95._8_8_ = in_vr42._8_8_;
              auVar95._4_4_ = fVar115;
              auVar95._0_4_ = fVar115;
              in_vr42._0_8_ = auVar95._0_8_;
              in_vr42._8_4_ = fVar115;
              in_vr42._12_4_ = fVar115;
              auVar90._4_4_ = in_register_000102c0 * fVar115;
              auVar90._0_4_ = in_register_000102c8 * fVar115;
              auVar91._0_8_ = auVar90._0_8_;
              auVar91._8_4_ = in_vr44 * fVar115;
              auVar91._12_4_ = in_register_000102c4 * fVar115;
              auVar90._8_8_ = auVar91._8_8_;
              auVar47 = altv207_13(in_vs32,in_vs36);
              uVar32 = *(undefined8 *)((int)lVar31 + 8);
              auVar71._0_4_ = 1.0 / SQRT(fVar116);
              auVar71._8_8_ = in_vr13._8_8_;
              auVar71._4_4_ = 1.0 / SQRT(fVar116);
              auVar72._0_8_ = auVar71._0_8_;
              auVar72._8_4_ = 1.0 / SQRT(fVar116);
              auVar72._12_4_ = 1.0 / SQRT(fVar116);
              *(undefined1 (*) [16])((uint)(auStack_1f0 + in_r0) & 0xfffffff0) = auVar91;
              local_1e4 = (float)dVar45;
              auVar46 = vectorNegativeMultiplySubtractFloatingPoint(auVar47,in_vs41,in_vs32);
              auVar48 = vectorMultiplyAddFloatingPoint(auVar48,auVar46,auVar48);
              auVar73._8_8_ = auVar72._8_8_;
              auVar73._4_4_ = in_register_000103f4 * auVar71._4_4_;
              auVar73._0_4_ = in_register_000103f0 * auVar71._0_4_;
              auVar18._0_8_ = auVar73._0_8_;
              auVar18._8_4_ = in_register_000103f8 * auVar72._8_4_;
              auVar74._8_8_ = auVar18._4_8_ << 0x20;
              in_vs41 = vectorConditionalSelect(auVar48,in_vs42,in_vs39);
              pfVar38 = (float *)((uint)(auStack_170 + in_r0) & 0xfffffff0);
              *pfVar38 = auVar71._0_4_ * auVar71._0_4_;
              pfVar38[1] = auVar71._4_4_ * auVar71._4_4_;
              pfVar38[2] = auVar72._8_4_ * auVar72._8_4_;
              pfVar38[3] = auVar72._12_4_ * auVar72._12_4_;
              local_164 = (float)dVar45;
              altv207_13(in_vs32,in_vs35);
              auVar74._4_4_ = fVar123;
              auVar74._0_4_ = fVar121;
              auVar19._0_8_ = auVar74._0_8_;
              auVar19._8_4_ = in_register_00010218;
              auVar75._8_8_ = auVar19._4_8_ << 0x20;
              auVar46 = vectorNegativeMultiplySubtractFloatingPoint(auVar48,in_vs43,in_vs42);
              pfVar38 = (float *)((uint)(auStack_1d0 + in_r0) & 0xfffffff0);
              *pfVar38 = fVar121 * in_register_000102c0;
              pfVar38[1] = fVar123 * in_register_000102c4;
              pfVar38[2] = fVar123 * in_register_000102c8;
              pfVar38[3] = in_register_00010218 * in_vr44;
              local_1c4 = (float)dVar43;
              altv207_13(in_vs32,auVar49);
              in_register_00010260 =
                   in_register_00010210 * in_register_00010210 +
                   in_register_00010218 * in_register_00010218 + fVar121 * fVar121;
              auVar75._0_4_ = 1.0 / SQRT(in_register_00010260);
              auVar75._4_4_ = 1.0 / SQRT(in_register_00010260);
              auVar76._0_8_ = auVar75._0_8_;
              auVar76._8_4_ = 1.0 / SQRT(in_register_00010260);
              auVar76._12_4_ = 1.0 / SQRT(in_register_00010260);
              in_vs39 = vectorNegativeMultiplySubtractFloatingPoint(in_vs41,auVar46,in_vs32);
              auVar48 = vectorMultiplyAddFloatingPoint(auVar48,in_vs39,auVar48);
              auVar77._8_8_ = auVar76._8_8_;
              auVar77._4_4_ = in_register_00010218 * auVar75._4_4_;
              auVar77._0_4_ = in_register_00010210 * auVar75._0_4_;
              auVar20._0_8_ = auVar77._0_8_;
              auVar20._8_4_ = fVar121 * auVar76._8_4_;
              auVar78._8_8_ = auVar20._4_8_ << 0x20;
              auVar46 = vectorConditionalSelect(auVar48,in_vs43,auVar47);
              pfVar38 = (float *)((uint)(auStack_160 + in_r0) & 0xfffffff0);
              *pfVar38 = auVar75._0_4_ * auVar75._0_4_;
              pfVar38[1] = auVar75._4_4_ * auVar75._4_4_;
              pfVar38[2] = auVar76._8_4_ * auVar76._8_4_;
              pfVar38[3] = auVar76._12_4_ * auVar76._12_4_;
              local_154 = (float)dVar45;
              altv207_13(in_vs32,in_vs50);
              auVar85._4_4_ = fVar123;
              auVar85._8_8_ = auVar83._8_8_;
              auVar85._0_4_ = fVar121;
              auVar86._0_8_ = auVar85._0_8_;
              auVar86._8_4_ = in_register_00010218;
              auVar86._12_4_ = fVar121;
              auVar83._8_8_ = auVar86._8_8_;
              auVar78._4_4_ = fVar123;
              auVar78._0_4_ = fVar121;
              auVar21._0_8_ = auVar78._0_8_;
              auVar21._8_4_ = fVar123;
              auVar79._8_8_ = auVar21._4_8_ << 0x20;
              in_vs43 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,auVar48,in_vs43);
              pfVar38 = (float *)((uint)(auStack_1b0 + in_r0) & 0xfffffff0);
              *pfVar38 = in_register_000102c0 * fVar121;
              pfVar38[1] = in_register_000102c4 * fVar123;
              pfVar38[2] = in_vr44 * in_register_00010218;
              pfVar38[3] = in_register_000102c0 * fVar121;
              local_1a4 = (float)dVar43;
              altv207_13(in_vs32,in_vs48);
              in_register_00010214 = in_vr61._0_4_;
              in_vr33 = in_vr61._4_4_;
              fVar115 = in_vr61._8_4_;
              fVar116 = in_register_00010214 * in_register_00010214 + in_vr33 * in_vr33 +
                        fVar115 * fVar115;
              auVar82._4_4_ = fVar116;
              auVar82._8_8_ = auVar81._8_8_;
              auVar82._0_4_ = fVar116;
              in_vr36._0_8_ = auVar82._0_8_;
              in_vr36._8_4_ = fVar116;
              in_vr36._12_4_ = fVar116;
              uVar57 = in_vr36._8_8_;
              auVar79._0_4_ = 1.0 / SQRT(fVar116);
              auVar79._4_4_ = 1.0 / SQRT(fVar116);
              auVar80._0_8_ = auVar79._0_8_;
              auVar80._8_4_ = 1.0 / SQRT(fVar116);
              auVar80._12_4_ = 1.0 / SQRT(fVar116);
              auVar46 = vectorNegativeMultiplySubtractFloatingPoint(auVar46,in_vs43,in_vs32);
              in_vs32 = vectorMultiplyAddFloatingPoint(auVar48,auVar46,auVar48);
              _local_238 = CONCAT44((int)((ulonglong)uVar32 >> 0x20),(float)dVar45);
              in_vs45 = vectorConditionalSelect(in_vs32,in_vs44,in_vs41);
              altv207_13(in_vs32,auVar47);
              fVar116 = in_vr61._12_4_;
              *(undefined1 (*) [16])((uint)(auStack_150 + in_r0) & 0xfffffff0) = auVar80;
              local_144 = (float)dVar45;
              altv207_13(in_vs32,in_vs41);
              in_vs62 = altv207_13(in_vs32,in_vs35);
              auVar114._4_4_ = in_register_00010214;
              auVar114._8_8_ = auVar113._8_8_;
              auVar114._0_4_ = in_register_00010210;
              in_vr61._0_8_ = auVar114._0_8_;
              in_vr61._8_4_ = in_register_00010214;
              in_vr61._12_4_ = in_register_00010280;
              auVar108._4_4_ = in_vr33;
              auVar108._8_8_ = auVar107._8_8_;
              auVar108._0_4_ = in_register_00010218;
              in_vr57._0_8_ = auVar108._0_8_;
              in_vr57._8_4_ = in_vr33;
              in_vr57._12_4_ = in_register_00010284;
              auVar104._8_8_ = auVar103._8_8_;
              auVar104._4_4_ =
                   in_register_00010210 * in_register_00010218 + in_register_00010218 * in_vr33 +
                   fVar121 * in_vr33 + fVar123 * in_register_00010284;
              auVar104._0_4_ =
                   in_register_00010210 * in_register_00010210 +
                   in_register_00010218 * in_register_00010214 + fVar121 * in_register_00010214 +
                   fVar123 * in_register_00010280;
              auVar105._0_8_ = auVar104._0_8_;
              auVar105._8_4_ =
                   in_register_00010210 * fVar121 + in_register_00010218 * fVar115 +
                   fVar121 * fVar115 + fVar123 * in_register_00010288;
              auVar105._12_4_ =
                   in_register_00010210 * fVar123 + in_register_00010218 * fVar116 +
                   fVar121 * fVar116 + fVar123 * in_vr40;
              *(undefined1 (*) [16])((uint)(local_320 + in_r0) & 0xfffffff0) = auVar105;
              in_register_00010230 = in_register_00010214;
              in_register_00010234 = in_register_00010280;
              in_register_00010238 = in_vr33;
              in_register_00010264 = in_register_00010260;
              in_register_00010268 = in_register_00010260;
              in_vr38 = in_register_00010260;
              local_490 = -0x7dffdd70;
              local_400 = lVar31;
              local_3a8 = lVar28;
            }
          }
          in_vs47 = altv207_13(in_vs32,in_vs43);
          in_vr46 = vectorSplatImmediateSignedWord128(1);
          in_vr45 = vectorSplatImmediateSignedWord128(0);
          auVar47 = altv207_13(in_vs32,in_vs41);
          vectorConvertFromSignedFixedPoint128(in_vr46,1);
          auVar46 = altv300_21(in_vs32,auVar49);
          fVar116 = in_vr42._0_4_;
          auVar92._4_4_ = fVar116;
          auVar92._8_8_ = auVar90._8_8_;
          auVar92._0_4_ = fVar116;
          in_vr41._0_8_ = auVar92._0_8_;
          in_vr41._8_4_ = fVar116;
          in_vr41._12_4_ = fVar116;
          pfVar38 = (float *)((uint)(auStack_220 + in_r0) & 0xfffffff0);
          *pfVar38 = in_register_000102c0 - in_vr47._0_4_;
          pfVar38[1] = in_register_000102c4 - in_vr47._4_4_;
          pfVar38[2] = in_register_000102c8 - in_vr47._8_4_;
          pfVar38[3] = in_vr44 - in_vr47._12_4_;
          local_214 = local_318._4_4_;
          in_vs40 = altv207_13(in_vs32,in_vs62);
          pfVar38 = (float *)((uint)(auStack_200 + in_r0) & 0xfffffff0);
          *pfVar38 = in_register_00010280 * fVar116;
          pfVar38[1] = in_register_00010284 * fVar116;
          pfVar38[2] = in_register_00010288 * fVar116;
          pfVar38[3] = in_vr40 * fVar116;
          local_1f4 = local_318._4_4_;
          altv207_13(in_vs32,in_vs41);
          auVar87._4_4_ = in_register_00010264 + in_vr47._4_4_;
          auVar87._8_8_ = auVar83._8_8_;
          auVar87._0_4_ = in_register_00010260 + in_vr47._0_4_;
          in_vr37._0_8_ = auVar87._0_8_;
          in_vr37._8_4_ = in_register_00010268 + in_vr47._8_4_;
          in_vr37._12_4_ = in_vr38 + in_vr47._12_4_;
          *(undefined1 (*) [16])((uint)(auStack_1e0 + in_r0) & 0xfffffff0) = in_vr37;
          local_1d4 = local_318._4_4_;
          in_vs36 = altv207_13(in_vs32,in_vs48);
          *(undefined1 (*) [16])((int)&local_1a0 + in_r0 & 0xfffffff0) = in_vr36;
          puVar2[1] = local_198;
          *puVar2 = local_1a0;
          in_vs35 = altv207_13(in_vs32,in_vs43);
          in_register_00010220 =
               in_register_00010230 * in_register_00010230 +
               in_register_00010234 * in_register_00010234 +
               in_register_00010238 * in_register_00010238;
          auVar3._0_4_ = in_register_00010220;
          auVar3._4_4_ = in_register_00010220;
          auVar3._8_4_ = in_register_00010220;
          auVar3._12_4_ = in_register_00010220;
          auVar4._0_4_ = in_register_00010220;
          auVar4._4_4_ = in_register_00010220;
          auVar4._8_4_ = in_register_00010220;
          auVar4._12_4_ = in_register_00010220;
          in_vr13 = auVar3 | auVar4;
          auVar56._4_4_ = (1.0 / SQRT(in_register_00010220)) * (1.0 / SQRT(in_register_00010220));
          auVar56._8_8_ = uVar57;
          auVar56._0_4_ = (1.0 / SQRT(in_register_00010220)) * (1.0 / SQRT(in_register_00010220));
          in_vr12._0_8_ = auVar56._0_8_;
          in_vr12._8_4_ = (1.0 / SQRT(in_register_00010220)) * (1.0 / SQRT(in_register_00010220));
          in_vr12._12_4_ = (1.0 / SQRT(in_register_00010220)) * (1.0 / SQRT(in_register_00010220));
          in_vs42 = vectorNegativeMultiplySubtractFloatingPoint(in_vs43,auVar47,auVar46);
          in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,in_vs42,in_vs32);
          in_vs44 = vectorConditionalSelect(in_vs32,in_vs45,in_vs41);
          *(undefined1 (*) [16])((uint)(auStack_1c0 + in_r0) & 0xfffffff0) = in_vr12;
          local_1b4 = (float)dVar45;
          altv207_13(in_vs32,in_vs42);
          pfVar38 = (float *)(in_r0 + (int)puVar2 & 0xfffffff0);
          *pfVar38 = in_register_00010210;
          pfVar38[1] = in_register_00010214;
          pfVar38[2] = in_register_00010218;
          pfVar38[3] = in_vr33;
          uVar29 = local_198;
          in_register_00010224 = in_register_00010220;
          in_register_00010228 = in_register_00010220;
          in_vr34 = in_register_00010220;
          local_4a0 = lVar31;
        }
        lVar40 = lVar40 + -1;
        lVar30 = lVar30 + 1;
        lVar28 = lVar28 + 4;
        lVar31 = lVar31 + 0x10;
        lVar33 = lVar33 + 0x10;
      } while (lVar40 != 0);
      if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
        iVar35 = *(int *)(iVar22 + 0x1e8) * 0x10;
        iVar25 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
        iVar34 = iVar25 + iVar35;
        *(undefined4 *)(iVar25 + iVar35) = 0x13;
        *(undefined4 *)(iVar34 + 8) = 9;
        *(undefined4 *)(iVar34 + 0x10) = 8;
        *(undefined4 *)(iVar34 + 0x14) = 8;
        FUN_82efcac0(iVar34 + 0x20,uVar23 - 0x3a0,0x80);
        iVar25 = *(int *)(iVar34 + 8);
        iVar35 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
        *(int *)(iVar35 + iVar22) = *(int *)(iVar35 + iVar22) + 1;
        *(int *)(iVar22 + 0x1e8) = iVar25 + 1 + *(int *)(iVar22 + 0x1e8);
      }
      else {
        func_0x82371440(*(int *)(iVar22 + 0x1c8),8,uVar23 - 0x3a0,8,0x3000000000000000,
                        0xffffffff82002290,uVar29);
      }
      if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
        iVar35 = *(int *)(iVar22 + 0x1e8) * 0x10;
        iVar25 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
        iVar34 = iVar25 + iVar35;
        *(undefined4 *)(iVar25 + iVar35) = 0x1f;
        *(undefined4 *)(iVar34 + 8) = 9;
        *(undefined4 *)(iVar34 + 0x10) = 8;
        *(undefined4 *)(iVar34 + 0x14) = 8;
        FUN_82efcac0(iVar34 + 0x20,uVar23 - 0x3a0,0x80);
        iVar25 = *(int *)(iVar34 + 8);
        iVar35 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
        *(int *)(iVar35 + iVar22) = *(int *)(iVar35 + iVar22) + 1;
        *(int *)(iVar22 + 0x1e8) = iVar25 + 1 + *(int *)(iVar22 + 0x1e8);
      }
      else {
        func_0x82371518(*(int *)(iVar22 + 0x1c8),8,uVar23 - 0x3a0,8,0x3000000000000000);
      }
    }
    local_2e0 = *(undefined4 *)(iVar37 + 0x160);
    local_2d0 = *(undefined4 *)(iVar37 + 0x164);
    local_2c0 = *(undefined4 *)(iVar37 + 0x168);
    local_2b0 = *(undefined4 *)(iVar37 + 0x16c);
    local_2a0 = *(undefined4 *)(iVar37 + 0x170);
    local_290 = *(undefined4 *)(iVar37 + 0x174);
    local_280 = *(undefined4 *)(iVar37 + 0x178);
    local_270 = *(undefined4 *)(iVar37 + 0x17c);
    local_2dc = (float)dVar45;
    local_2d8 = (float)dVar45;
    local_2d4 = (float)dVar45;
    local_2cc = (float)dVar45;
    local_2c8 = (float)dVar45;
    local_2c4 = (float)dVar45;
    local_294 = (float)dVar45;
    local_27c = (float)dVar45;
    local_268 = (float)dVar45;
    local_288 = (float)dVar45;
    local_284 = (float)dVar45;
    local_2bc = (float)dVar45;
    local_2b4 = (float)dVar45;
    local_298 = (float)dVar45;
    local_26c = (float)dVar45;
    local_2b8 = (float)dVar45;
    local_2a4 = (float)dVar45;
    local_29c = (float)dVar45;
    local_2ac = (float)dVar45;
    local_2a8 = (float)dVar45;
    local_28c = (float)dVar45;
    local_278 = (float)dVar45;
    local_274 = (float)dVar45;
    local_264 = (float)dVar45;
    if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
      iVar25 = *(int *)(iVar22 + 0x1e8) * 0x10;
      iVar37 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
      iVar35 = iVar37 + iVar25;
      *(undefined4 *)(iVar37 + iVar25) = 0x13;
      *(undefined4 *)(iVar35 + 8) = 9;
      *(undefined4 *)(iVar35 + 0x10) = 0x10;
      *(undefined4 *)(iVar35 + 0x14) = 8;
      FUN_82efcac0(iVar35 + 0x20,uVar23 - 0x2e0,0x80);
      iVar37 = *(int *)(iVar35 + 8);
      iVar25 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar25 + iVar22) = *(int *)(iVar25 + iVar22) + 1;
      *(int *)(iVar22 + 0x1e8) = iVar37 + 1 + *(int *)(iVar22 + 0x1e8);
    }
    else {
      func_0x82371440(*(int *)(iVar22 + 0x1c8),0x10,uVar23 - 0x2e0,8,0xc00000000000000);
    }
    if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
      iVar25 = *(int *)(iVar22 + 0x1e8) * 0x10;
      iVar37 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
      iVar35 = iVar37 + iVar25;
      *(undefined4 *)(iVar37 + iVar25) = 0x1f;
      *(undefined4 *)(iVar35 + 8) = 9;
      *(undefined4 *)(iVar35 + 0x10) = 0x10;
      *(undefined4 *)(iVar35 + 0x14) = 8;
      FUN_82efcac0(iVar35 + 0x20,uVar23 - 0x2e0,0x80);
      iVar37 = *(int *)(iVar35 + 8);
      iVar25 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
      *(int *)(iVar25 + iVar22) = *(int *)(iVar25 + iVar22) + 1;
      *(int *)(iVar22 + 0x1e8) = iVar37 + 1 + *(int *)(iVar22 + 0x1e8);
    }
    else {
      func_0x82371518(*(int *)(iVar22 + 0x1c8),0x10,uVar23 - 0x2e0,8,0xc00000000000000);
    }
    puVar26 = (undefined8 *)
              func_0x8275d4f0(uVar23 - 0x1a0,param_3,0,0,uVar23 - 0x390,uVar23 - 0x470,
                              uVar23 - 0x380,uVar23 - 0x460);
    local_4a0 = *puVar26;
    local_498 = puVar26[1];
    func_0x8273e658(DAT_833c7ce0,param_2,0x29,uVar23 - 0x4a0);
    dVar41 = dVar45;
    if ((double)local_4a0._0_4_ != dVar45) {
      dVar41 = dVar43 / (double)local_4a0._0_4_;
    }
    dVar44 = dVar45;
    if ((double)local_4a0._4_4_ != dVar45) {
      dVar44 = dVar43 / (double)local_4a0._4_4_;
    }
    local_490 = CONCAT44((float)dVar41,(float)dVar44);
    dVar41 = dVar45;
    if ((double)local_498._0_4_ != dVar45) {
      dVar41 = dVar43 / (double)local_498._0_4_;
    }
    local_488 = (float)dVar41;
    dVar41 = dVar45;
    if ((double)local_498._4_4_ != dVar45) {
      dVar41 = dVar43 / (double)local_498._4_4_;
    }
    local_484 = (float)dVar41;
    func_0x8273e658(DAT_833c7ce0,param_2,0x2a,uVar23 - 0x490);
    local_3e0 = (float)dVar45;
    local_3d8 = (float)dVar45;
    local_3d4 = (float)dVar45;
    dVar41 = dVar45;
    if (dVar45 < (double)local_4a0._0_4_) {
      local_3e0 = local_4a0._0_4_;
      dVar41 = (double)local_4a0._0_4_;
    }
    if (dVar41 < (double)local_4a0._4_4_) {
      local_3e0 = local_4a0._4_4_;
      dVar41 = (double)local_4a0._4_4_;
    }
    if (dVar41 < (double)local_498._0_4_) {
      local_3e0 = local_498._0_4_;
      dVar41 = (double)local_498._0_4_;
    }
    if (dVar41 < (double)local_498._4_4_) {
      local_3e0 = local_498._4_4_;
      dVar41 = (double)local_498._4_4_;
    }
    dVar44 = dVar45;
    if (dVar41 != dVar45) {
      dVar44 = dVar43 / dVar41;
    }
    local_3dc = (float)dVar44;
    func_0x8273e658(DAT_833c7ce0,param_2,0x2b,uVar23 - 0x3e0);
  }
  local_4a0 = (ulonglong)*(uint *)(iVar24 + 0xc);
  local_3b8 = 0xbf800000;
  local_3b4 = (float)dVar43;
  local_400 = (longlong)(1 << (param_5 & 0x3f));
  local_490 = (local_4a0 + ((ulonglong)*(uint *)(iVar24 + 0xc) & 0x7fffffff) * 2 & 0x7fffffff) << 1;
  puVar2 = *(ulonglong **)(iVar22 + 0x1c8);
  dVar41 = 2.0;
  fVar116 = (float)((double)local_4a0 * 0.0625);
  local_3bc = fVar116 * (float)(dVar43 / (double)local_400) * (float)(2.0 / (double)local_4a0);
  if (puVar2 == *(ulonglong **)(DAT_833b98b8 + 0x90)) {
    puVar36 = (undefined4 *)
              (*(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22) +
              *(int *)(iVar22 + 0x1e8) * 0x10);
    puVar36[2] = 2;
    *puVar36 = 0x13;
    puVar36[4] = 0xc9;
    puVar36[5] = 1;
    puVar36[8] = local_3c0;
    puVar36[9] = local_3bc;
    puVar36[10] = 0xbf800000;
    puVar36[0xb] = local_3b4;
    iVar37 = puVar36[2];
    iVar25 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
    *(int *)(iVar25 + iVar22) = *(int *)(iVar25 + iVar22) + 1;
    *(int *)(iVar22 + 0x1e8) = iVar37 + 1 + *(int *)(iVar22 + 0x1e8);
  }
  else {
    *(float *)(puVar2 + 0x282) =
         fVar116 * (float)(dVar43 / (double)local_400) * (float)(2.0 / (double)local_490);
    *(float *)((int)puVar2 + 0x1414) = local_3bc;
    *(undefined4 *)(puVar2 + 0x283) = 0xbf800000;
    *(float *)((int)puVar2 + 0x141c) = local_3b4;
    *puVar2 = *puVar2 | 0x2000;
  }
  iVar37 = *(int *)(iVar24 + 4);
  if (iVar37 == 2) {
    local_3cc = *(undefined4 *)(iVar24 + 0xec);
    iVar37 = *(int *)(iVar22 + 0x1c8);
    local_3c8 = *(undefined4 *)(iVar24 + 0xf0);
    local_3c4 = (float)dVar45;
    if (iVar37 != *(int *)(DAT_833b98b8 + 0x90)) {
      *(undefined4 *)(iVar37 + 0x2420) = *(undefined4 *)(iVar24 + 0xe8);
      *(undefined4 *)(iVar37 + 0x2424) = local_3cc;
      *(undefined4 *)(iVar37 + 0x2428) = local_3c8;
      *(float *)(iVar37 + 0x242c) = local_3c4;
      *(ulonglong *)(iVar37 + 8) = *(ulonglong *)(iVar37 + 8) | 0x2000;
      FUN_82efd204(1);
      FUN_82efc920();
      return;
    }
    puVar36 = (undefined4 *)
              (*(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22) +
              *(int *)(iVar22 + 0x1e8) * 0x10);
    puVar36[2] = 2;
    *puVar36 = 0x1f;
    puVar36[4] = 0xca;
    puVar36[5] = 1;
    puVar36[8] = local_3d0;
    puVar36[9] = local_3cc;
    puVar36[10] = local_3c8;
    puVar36[0xb] = local_3c4;
    iVar24 = puVar36[2];
    iVar37 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
    *(int *)(iVar37 + iVar22) = *(int *)(iVar37 + iVar22) + 1;
    *(int *)(iVar22 + 0x1e8) = iVar24 + 1 + *(int *)(iVar22 + 0x1e8);
    FUN_82efd204(1);
    FUN_82efc920();
    return;
  }
  if (iVar37 != 3) {
    if (iVar37 == 4) {
      uVar29 = 0xcc;
      pfVar38 = (float *)(iVar24 + 0xf4);
      lVar30 = 2;
      dVar45 = 0.5;
      do {
        dVar42 = (double)(float)((double)*pfVar38 * dVar45);
        local_308 = (float)dVar43;
        local_300 = (float)dVar43;
        local_2fc = (float)dVar43;
        local_2e4 = (float)dVar43;
        local_2f8 = (float)dVar45;
        local_2f4 = (float)dVar43;
        local_2f0 = (float)dVar43;
        dVar44 = (double)(float)((double)(float)(dVar43 - dVar42) * dVar41);
        local_304 = (float)(dVar45 - dVar42) / (float)((double)*pfVar38 + dVar43);
        local_30c = (float)(dVar44 - dVar41);
        local_2ec = local_30c * local_30c;
        local_310 = (float)((double)(float)((double)local_304 - dVar44) + dVar43);
        local_2e8 = (float)(dVar43 / (double)(float)((double)local_310 * dVar41));
        if (*(int *)(iVar22 + 0x1c8) == *(int *)(DAT_833b98b8 + 0x90)) {
          iVar37 = *(int *)(iVar22 + 0x1e8) * 0x10;
          iVar24 = *(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22);
          iVar25 = iVar24 + iVar37;
          *(undefined4 *)(iVar24 + iVar37) = 0x1f;
          *(undefined4 *)(iVar25 + 8) = 4;
          *(int *)(iVar25 + 0x10) = (int)uVar29;
          *(undefined4 *)(iVar25 + 0x14) = 3;
          FUN_82efcac0(iVar25 + 0x20,uVar23 - 0x310,0x30);
          iVar24 = *(int *)(iVar25 + 8);
          iVar37 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
          *(int *)(iVar37 + iVar22) = *(int *)(iVar37 + iVar22) + 1;
          *(int *)(iVar22 + 0x1e8) = iVar24 + 1 + *(int *)(iVar22 + 0x1e8);
        }
        else {
          uVar27 = (uVar29 & 0xffffffff) >> 2;
          func_0x82371518(*(int *)(iVar22 + 0x1c8),uVar29,uVar23 - 0x310,3,
                          (ulonglong)
                          (-0x8000000000000000 >> (((uVar29 + 2 & 0xffffffff) >> 2) - uVar27 & 0x7f)
                          ) >> (uVar27 & 0x7f));
        }
        lVar30 = lVar30 + -1;
        uVar29 = uVar29 + 3;
        pfVar38 = pfVar38 + 1;
      } while (lVar30 != 0);
    }
    FUN_82efd204(1);
    FUN_82efc920();
    return;
  }
  dVar41 = (double)*(float *)(iVar24 + 0xfc);
  if ((double)*(float *)(iVar24 + 0xfc) == dVar45) {
    dVar41 = dVar43;
  }
  local_3ec = *(float *)(iVar24 + 0x100);
  if ((double)local_3ec == dVar45) {
    local_3ec = (float)dVar43;
  }
  local_3e8 = *(float *)(iVar24 + 0x104);
  if ((double)local_3e8 == dVar45) {
    local_3e8 = (float)dVar43;
  }
  local_3e4 = *(float *)(iVar24 + 0x108);
  if ((double)local_3e4 == dVar45) {
    local_3e4 = (float)dVar43;
  }
  iVar24 = *(int *)(iVar22 + 0x1c8);
  if (iVar24 != *(int *)(DAT_833b98b8 + 0x90)) {
    *(float *)(iVar24 + 0x2430) = (float)dVar41;
    *(float *)(iVar24 + 0x2434) = local_3ec;
    *(float *)(iVar24 + 0x2438) = local_3e8;
    *(float *)(iVar24 + 0x243c) = local_3e4;
    *(ulonglong *)(iVar24 + 8) = *(ulonglong *)(iVar24 + 8) | 0x2000;
    FUN_82efd204(1);
    FUN_82efc920();
    return;
  }
  puVar36 = (undefined4 *)
            (*(int *)((*(int *)(DAT_833c80b4 + 0x28) + 0x7b) * 4 + iVar22) +
            *(int *)(iVar22 + 0x1e8) * 0x10);
  puVar36[2] = 2;
  *puVar36 = 0x1f;
  puVar36[5] = 1;
  puVar36[4] = 0xcb;
  puVar36[8] = local_3f0;
  puVar36[9] = local_3ec;
  puVar36[10] = local_3e8;
  puVar36[0xb] = local_3e4;
  iVar24 = puVar36[2];
  iVar37 = (*(int *)(DAT_833c80b4 + 0x28) + 0x7d) * 4;
  *(int *)(iVar37 + iVar22) = *(int *)(iVar37 + iVar22) + 1;
  *(int *)(iVar22 + 0x1e8) = iVar24 + 1 + *(int *)(iVar22 + 0x1e8);
  FUN_82efd204(1);
  FUN_82efc920();
  return;
}

