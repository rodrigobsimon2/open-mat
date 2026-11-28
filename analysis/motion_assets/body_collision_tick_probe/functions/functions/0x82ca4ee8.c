// rea decompile_all
// name: FUN_82ca4ee8
// address: 0x82ca4ee8
// body: available
// range: 0x82ca4ee8-0x82ca64af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ca64ac to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82ca4ee8(undefined8 param_1,undefined8 *param_2,undefined8 param_3,int param_4,
                 ulonglong param_5)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  int *piVar8;
  float fVar9;
  undefined8 in_r0;
  longlong lVar10;
  undefined8 uVar11;
  int iVar13;
  ulonglong uVar12;
  int *piVar14;
  uint *puVar15;
  int iVar16;
  undefined4 uVar17;
  ulonglong uVar18;
  longlong lVar19;
  undefined8 uVar20;
  longlong lVar21;
  uint *puVar22;
  longlong *plVar23;
  int iVar24;
  int iVar25;
  int *piVar26;
  int iVar27;
  longlong lVar28;
  longlong lVar29;
  double dVar30;
  double extraout_f1;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  undefined1 in_vs32 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs49 [16];
  undefined1 in_vs51 [16];
  undefined1 in_vs61 [16];
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined1 auVar36 [16];
  undefined1 auStack_2b8 [28];
  undefined4 local_29c;
  undefined4 local_28c;
  longlong local_280;
  longlong local_278;
  longlong local_270;
  uint local_260;
  float local_25c;
  undefined4 local_258;
  uint local_254;
  float local_250;
  undefined4 local_24c;
  uint local_248;
  float local_244;
  undefined4 local_240;
  uint local_23c;
  float local_238;
  undefined4 local_234 [9];
  longlong local_210;
  longlong local_200;
  undefined8 local_1f8;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  float local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  float local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined *local_1a0;
  int local_19c;
  char *local_198;
  undefined4 local_194;
  char *local_190;
  undefined4 local_18c;
  char *local_188;
  undefined4 local_184;
  char *local_180;
  undefined4 local_17c;
  char *local_178;
  undefined4 local_174;
  char *local_170;
  undefined4 local_16c;
  char *local_168;
  undefined4 local_164;
  char *local_160;
  undefined4 local_15c;
  char *local_158;
  undefined4 local_154;
  char *local_150;
  undefined4 local_14c;
  char *local_148;
  char *local_144;
  char *local_140;
  char *local_13c;
  char *local_138;
  undefined4 local_134;
  char *local_130;
  undefined4 local_12c;
  char *local_128;
  undefined4 local_124;
  char *local_120;
  undefined4 local_11c;
  char *local_118;
  undefined4 local_114;
  char *local_110;
  undefined4 local_10c;
  char *local_108;
  undefined4 local_104;
  char *local_100;
  undefined4 local_fc;
  longlong local_f8;
  longlong local_f0;
  longlong local_e8;
  longlong local_e0;
  longlong local_d8;
  longlong local_d0;
  
  FUN_82efc8d0();
  lVar10 = FUN_82efd1b4();
  piVar26 = (int *)param_5;
  piVar8 = (int *)lVar10;
  uVar17 = *(undefined4 *)(piVar8[0x1a3] + 0x28);
  dVar34 = extraout_f1;
  uVar11 = func_0x8279c6c8();
  func_0x8279d358(uVar17);
  if ((param_5 & 0xffffffff) == 0) {
    piVar26 = &DAT_83335ce4;
  }
  uVar20 = *param_2;
  local_1f8 = param_2[1];
  puVar1 = (undefined4 *)piVar8[0x154a];
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  piVar8[0x154a] = 0;
  iVar13 = func_0x8279d3b0();
  if (iVar13 == 0) {
    uVar12 = func_0x8279dd90(0x61,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x610);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    iVar13 = 0;
  }
  else {
    iVar13 = func_0x82dbe9e8(uVar12,lVar10);
  }
  piVar8[0x154a] = iVar13;
  (**(code **)(*piVar8 + 0x14))(lVar10);
  func_0x82c73580(lVar10);
  local_200._0_4_ = (float)((ulonglong)uVar20 >> 0x20);
  fVar9 = local_200._0_4_;
  dVar33 = (double)local_200._0_4_;
  dVar32 = (double)local_1f8._0_4_;
  dVar35 = 0.0;
  local_200 = (ulonglong)(uint)local_200._0_4_ << 0x20;
  uVar2 = (uint)LZCOUNT(piVar8[0x3dc] + -1) >> 5;
  piVar8[0x1077] = -1;
  piVar8[0xf6d] = uVar2;
  dVar31 = 1.0;
  piVar8[0x1076] = uVar2;
  piVar8[0x14] = (int)fVar9;
  piVar8[0x15] = 0;
  piVar8[0x16] = (int)local_1f8._0_4_;
  piVar8[0x1085] = 0;
  piVar8[0x1086] = 0;
  piVar8[0x1087] = 0;
  piVar8[0x1088] = 0;
  *(longlong *)(piVar8 + 0x1080) = local_200;
  *(undefined8 *)(piVar8 + 0x1082) = local_1f8;
  piVar8[0x1084] = 1;
  piVar8[0x108e] = 0;
  piVar8[0x108d] = 0;
  piVar8[0x108c] = 0;
  piVar8[0x108f] = 0x3f800000;
  piVar8[0x1090] = 0;
  func_0x82ba0118(lVar10 + 0x5654);
  piVar8[0xf78] = (int)(float)dVar35;
  piVar8[0xf79] = (int)(float)dVar31;
  piVar8[0xf7a] = (int)(float)dVar35;
  piVar8[0xf7b] = (int)(float)dVar31;
  piVar8[0xf7e] = (int)(float)dVar35;
  piVar8[0xf7d] = (int)(float)dVar35;
  piVar8[0xf7c] = (int)(float)dVar35;
  piVar8[0xf7f] = (int)(float)dVar31;
  piVar8[0xf82] = (int)(float)dVar35;
  piVar8[0xf81] = (int)(float)dVar35;
  piVar8[0xf80] = (int)(float)dVar35;
  piVar8[0xf83] = (int)(float)dVar31;
  piVar8[0xf86] = (int)(float)dVar35;
  piVar8[0xf85] = (int)(float)dVar35;
  piVar8[0xf84] = (int)(float)dVar35;
  piVar8[0xf87] = (int)(float)dVar31;
  piVar8[0xf8a] = (int)(float)dVar35;
  piVar8[0xf89] = (int)(float)dVar35;
  piVar8[0xf88] = (int)(float)dVar35;
  piVar8[0xf8b] = (int)(float)dVar31;
  piVar8[0xf8e] = (int)(float)dVar35;
  piVar8[0xf8d] = (int)(float)dVar35;
  piVar8[0xf8c] = (int)(float)dVar35;
  piVar8[0xf8f] = (int)(float)dVar31;
  piVar8[0xf92] = (int)(float)dVar35;
  piVar8[0xf91] = (int)(float)dVar35;
  piVar8[0xf90] = (int)(float)dVar35;
  piVar8[0xf93] = (int)(float)dVar31;
  piVar8[0xf96] = (int)(float)dVar35;
  piVar8[0xf95] = (int)(float)dVar35;
  piVar8[0xf94] = (int)(float)dVar35;
  piVar8[0xf97] = (int)(float)dVar31;
  piVar8[0xf98] = 0x7fffffff;
  piVar8[0x1b2d] = (int)(float)dVar35;
  piVar8[0xf6e] = 0;
  piVar8[0xf6f] = (int)(float)dVar34;
  piVar8[0x19b3] = 0;
  piVar8[0x1a13] = (int)(float)dVar34;
  piVar8[0x19b2] = 0;
  piVar8[0x1b2c] = (int)(float)dVar35;
  piVar8[0xfc0] = 0;
  piVar8[0x1b2e] = (int)(float)dVar35;
  piVar8[0x1b69] = -1;
  piVar8[0xfa5] = (int)(float)dVar35;
  piVar8[0x1b6a] = -1;
  piVar8[0x1b6b] = -1;
  piVar8[0x1b6c] = -1;
  iVar13 = *piVar26;
  piVar8[0xe5b] = 1;
  piVar8[0xe5f] = 0;
  piVar8[0xe60] = 0;
  piVar8[0xe62] = 0;
  piVar8[0xe5e] = iVar13;
  piVar8[0xe5d] = iVar13;
  piVar8[0xe5c] = iVar13;
  piVar8[0xe5a] = iVar13;
  piVar8[0xe59] = iVar13;
  piVar8[0xe58] = iVar13;
  piVar8[0xe57] = iVar13;
  piVar8[0xe63] = 0;
  piVar8[0xe64] = 0;
  piVar8[0xf42] = 0;
  piVar8[0xf43] = -1;
  piVar8[0xf44] = -1;
  piVar8[0xf45] = 0;
  piVar8[0xf46] = 0;
  piVar8[0xf47] = 0;
  piVar8[0xf48] = 0;
  piVar8[0xf49] = 0;
  piVar8[0xf4a] = 0;
  piVar8[0xf4b] = 0;
  func_0x82b97a90(lVar10);
  piVar8[0xe65] = 0;
  iVar13 = piVar26[1];
  piVar8[0xe79] = (int)(float)dVar35;
  piVar8[0xe7c] = (int)(float)dVar35;
  piVar8[0xe67] = iVar13;
  piVar8[0xe66] = iVar13;
  piVar8[0xe68] = 0;
  piVar8[0xe69] = 0;
  piVar8[0xe6a] = 0;
  piVar8[0xe6b] = 0;
  piVar8[0xe6c] = 0;
  piVar8[0xe6d] = 0;
  piVar8[0xe6e] = 0;
  piVar8[0xe6f] = 0;
  piVar8[0xe70] = 0;
  piVar8[0xe71] = 0;
  piVar8[0xe72] = 0;
  piVar8[0xe73] = 0;
  piVar8[0xe74] = 0;
  piVar8[0xe78] = 0;
  piVar8[0xe7a] = 0;
  piVar8[0xe7b] = 0;
  piVar8[0xe75] = 0;
  piVar8[0xe76] = 0;
  piVar8[0xe77] = -1;
  func_0x82b9a2f0(lVar10 + 0x3a50);
  piVar8[0xeb0] = 0;
  piVar8[0xeb1] = -1;
  iVar13 = piVar26[3];
  piVar8[0xf2e] = (int)(float)dVar35;
  piVar8[0x14bc] = (int)(float)dVar35;
  piVar8[0xeb1] = iVar13;
  piVar8[0x14bd] = (int)(float)dVar35;
  piVar8[0xf2d] = 0;
  piVar8[0x14c2] = (int)(float)dVar35;
  piVar8[0x14c5] = (int)(float)dVar35;
  piVar8[0x14be] = -1;
  piVar8[0x14bf] = 2;
  piVar8[0x14c0] = 0;
  piVar8[0x14c1] = -1;
  piVar8[0x14c8] = 0;
  piVar8[0x14cb] = 0;
  piVar8[0x14c9] = -1;
  piVar8[0x14ca] = 0;
  piVar8[0x14cc] = 0;
  piVar8[0x14cd] = -1;
  piVar8[0x14ce] = -1;
  piVar8[0x14cf] = -1;
  piVar8[0x14d6] = (int)(float)dVar35;
  piVar8[0x14d9] = (int)(float)dVar35;
  piVar8[0x14d2] = -1;
  piVar8[0x14d3] = 2;
  piVar8[0x14d4] = 0;
  piVar8[0x14d5] = -1;
  piVar8[0x14dc] = 0;
  piVar8[0x14df] = 0;
  piVar8[0x14dd] = -1;
  piVar8[0x14de] = 0;
  piVar8[0x14e0] = 0;
  piVar8[0x14e1] = -1;
  piVar8[0x14e2] = -1;
  piVar8[0x14e3] = -1;
  FUN_82efca20(lVar10 + 0x2f04,0,0xe4);
  lVar21 = lVar10 + 0x32e4;
  lVar28 = 7;
  do {
    iVar13 = (int)lVar21;
    *(undefined4 *)(iVar13 + -0x50) = 0;
    *(undefined4 *)(iVar13 + -0x34) = 0x14;
    *(undefined4 *)(iVar13 + -0x18) = 0;
    lVar21 = lVar21 + 4;
    *(undefined4 *)lVar21 = 0x14;
    lVar28 = lVar28 + -1;
  } while (lVar28 != 0);
  piVar8[0xe23] = -1;
  piVar8[0xbc0] = 1;
  piVar8[0xbfb] = -1;
  piVar8[0xbfd] = 0;
  piVar8[0xbff] = -1;
  piVar8[0xf73] = (int)(float)dVar35;
  piVar8[0xf74] = (int)(float)dVar35;
  *(undefined8 *)(piVar8 + 0xf80) = *(undefined8 *)(piVar8 + 0x14);
  *(undefined8 *)(piVar8 + 0xf7e) = *(undefined8 *)(piVar8 + 0x16);
  *(undefined8 *)(piVar8 + 0xf7c) = *(undefined8 *)(piVar8 + 0x14);
  *(undefined8 *)(piVar8 + 0xf82) = *(undefined8 *)(piVar8 + 0x16);
  iVar13 = (**(code **)(*piVar8 + 0xb8))(lVar10);
  if (iVar13 != 0) {
    piVar8[0xbc0] = 0;
  }
  piVar8[0x32f] = 1;
  if (piVar8[0x1a8] != 0) {
    *(undefined4 *)(piVar8[0x1a8] + 0x658) = 1;
  }
  if (piVar8[0x3b8] != 0) {
    func_0x82b69c00();
  }
  local_1e0 = (float)dVar35;
  local_1d4 = (float)dVar35;
  local_1f0 = 0;
  local_1ec = 0;
  local_1e8 = 0;
  local_1e4 = 0xffffffff;
  local_1dc = 0;
  local_1d8 = 0;
  local_1d0 = 8;
  local_1cc = 1;
  local_1c8 = 0;
  local_1c4 = 0xffffffff;
  local_1c0 = 0;
  local_1bc = 0;
  local_1b8 = 0;
  local_1b4 = 0xffffffff;
  local_1b0 = 0xffffffff;
  local_1ac = 0xffffffff;
  local_1a8 = 0;
  local_1a4 = 0;
  func_0x82c64728(lVar10,1,&local_1f0);
  lVar21 = 0;
  do {
    func_0x82d81568(lVar10,lVar21,1,0xffffffffffffffff);
    lVar21 = lVar21 + 1;
  } while ((int)lVar21 < 5);
  iVar13 = (**(code **)(*piVar8 + 4))(lVar10,0xffffffffffffffff);
  auVar36 = vectorSplatImmediateSignedWord128(0);
  auVar36 = vectorUnpackD3D128(auVar36,4);
  uVar17 = auVar36._8_4_;
  uVar4 = auVar36._12_4_;
  uVar20 = auVar36._8_8_;
  auVar7._0_8_ = uVar20;
  auVar7._8_4_ = uVar4;
  auVar7._12_4_ = uVar4;
  *(undefined1 (*) [16])((int)in_r0 + iVar13 & 0xfffffff0) = auVar7;
  auVar6._0_8_ = uVar20;
  auVar6._8_4_ = uVar4;
  auVar6._12_4_ = uVar17;
  *(undefined1 (*) [16])(iVar13 + 0x10U & 0xfffffff0) = auVar6;
  auVar5._0_8_ = uVar20;
  auVar5._8_4_ = uVar4;
  auVar5._12_4_ = uVar17;
  *(undefined1 (*) [16])(iVar13 + 0x20U & 0xfffffff0) = auVar5;
  auVar36._0_8_ = uVar20;
  auVar36._8_4_ = uVar4;
  auVar36._12_4_ = uVar17;
  *(undefined1 (*) [16])((int)in_r0 + iVar13 + 0x30 & 0xfffffff0) = auVar36;
  func_0x8279e7c8(0x400921fb60000000,iVar13,iVar13);
  func_0x8279e778((double)(float)piVar8[0xf6f],iVar13,iVar13);
  *(float *)(iVar13 + 0x30) = (float)dVar33;
  *(float *)(iVar13 + 0x34) = (float)dVar35;
  *(float *)(iVar13 + 0x38) = (float)dVar32;
  lVar21 = (**(code **)(*piVar8 + 0xb8))(lVar10);
  *(short *)(piVar8 + 0x158f) = (short)piVar26[4];
  piVar8[0x158e] = piVar26[5];
  if (DAT_83577bc0 == 0) {
    piVar8[0x1850] = (int)(float)dVar35;
    piVar8[0x1853] = (int)(float)dVar35;
    piVar8[0x184c] = 7;
    piVar8[0x184d] = 2;
    piVar8[0x184e] = 0;
    piVar8[0x184f] = -1;
    piVar8[0x1856] = 0;
    piVar8[0x1859] = 0;
    piVar8[0x1857] = -1;
    piVar8[0x1858] = 0;
    piVar8[0x185a] = 0;
    piVar8[0x185b] = -1;
    piVar8[0x185c] = -1;
    piVar8[0x185d] = -1;
  }
  else {
    uVar20 = func_0x82efad00(&local_260,DAT_83577bc0,lVar10,0,1,0);
    FUN_82efcac0(lVar10 + 0x6130,uVar20,0x50);
  }
  piVar26 = piVar8 + 0x184c;
  iVar13 = (**(code **)(*piVar8 + 0xb8))(lVar10);
  if (iVar13 != 0) {
    piVar8[0x1853] = (int)(float)dVar35;
    piVar8[0x1850] = (int)(float)dVar35;
    piVar8[0x184f] = -1;
    piVar8[0x1857] = -1;
    piVar8[0x185d] = -1;
    *piVar26 = 500000;
    piVar8[0x184d] = 2;
    piVar8[0x185c] = -1;
    piVar8[0x1856] = 0;
    piVar8[0x185a] = 0;
    piVar8[0x185b] = -1;
    piVar8[0x1858] = 0;
    piVar8[0x184e] = 0;
    piVar8[0x1859] = 0;
    if (piVar8[0x1a0] != 8) {
      iVar13 = func_0x82b96c88(lVar10);
      piVar8[0x1850] = (int)(float)dVar35;
      piVar8[0x1853] = (int)(float)dVar35;
      piVar8[0x184d] = 2;
      piVar8[0x184e] = 0;
      piVar8[0x184f] = -1;
      piVar8[0x1856] = 0;
      piVar8[0x1859] = 0;
      piVar8[0x1857] = -1;
      piVar8[0x1858] = 0;
      piVar8[0x185a] = 0;
      piVar8[0x185b] = -1;
      piVar8[0x185c] = -1;
      piVar8[0x185d] = -1;
      *piVar26 = iVar13;
    }
  }
  piVar8[0x1861] = 0;
  piVar8[0x1863] = -1;
  piVar8[0x1867] = (int)(float)dVar35;
  piVar8[0x1861] = 2;
  piVar8[0x1864] = (int)(float)dVar35;
  piVar8[0x1862] = 0;
  piVar8[0x1863] = -1;
  piVar8[0x186b] = -1;
  piVar8[0x186e] = 0;
  piVar8[0x1870] = -1;
  piVar8[0x186a] = 0;
  piVar8[0x186f] = -1;
  piVar8[0x186d] = 0;
  piVar8[0x1860] = -1;
  piVar8[0x186c] = 0;
  piVar8[0x1871] = -1;
  (**(code **)(*piVar8 + 0x1d8))(lVar10);
  (**(code **)(*piVar8 + 0x1e0))(lVar10);
  iVar13 = piVar8[0x2fd];
  local_258 = *(undefined4 *)(iVar13 + 0x180);
  local_25c = *(float *)(iVar13 + 0x178);
  local_260 = *(uint *)(iVar13 + 0x170);
  local_24c = *(undefined4 *)(iVar13 + 0x184);
  local_250 = *(float *)(iVar13 + 0x17c);
  local_254 = *(uint *)(iVar13 + 0x174);
  func_0x8223a290(piVar8[0x1bb9],&local_260);
  if (piVar8[0x1bd2] != 0) {
    func_0x8223a290(piVar8[0x1bd2],&local_260);
  }
  iVar13 = func_0x8279d3b0();
  if (iVar13 == 0) {
    iVar13 = func_0x8279dd90(0x27,1);
  }
  else {
    iVar13 = func_0x8279cf88(0x270);
  }
  if (iVar13 == 0) {
    piVar14 = (int *)0x0;
  }
  else {
    piVar14 = (int *)func_0x8223e6d0();
  }
  piVar14[5] = -(uint)(lVar21 == 0) & 1;
  piVar14[6] = 0;
  (**(code **)(*piVar14 + 0xc))(piVar14,piVar8[0x2fd],0,0);
  (**(code **)(*(int *)piVar8[0x1bb9] + 0x48))((int *)piVar8[0x1bb9],piVar14);
  lVar28 = lVar10 + 0x6220;
  lVar21 = 0x10;
  do {
    func_0x82e6a318(lVar28);
    func_0x82bff070(lVar28,piVar8[0x2fd],0,0);
    lVar21 = lVar21 + -1;
    lVar28 = lVar28 + 0x38;
  } while (lVar21 != 0);
  local_28c = 0;
  local_29c = 0;
  *(float *)(piVar8[0x1bb9] + 0x1c8) = (float)dVar35;
  FUN_82efcac0(auStack_2b8,lVar10 + 0x6168,0x18);
  func_0x82c238a8(dVar35,piVar8[0x1bb9],*(undefined8 *)piVar26,*(undefined8 *)(piVar8 + 0x184e),
                  *(undefined8 *)(piVar8 + 0x1850),*(undefined8 *)(piVar8 + 0x1852),
                  *(undefined8 *)(piVar8 + 0x1854),*(undefined8 *)(piVar8 + 0x1856),
                  *(undefined8 *)(piVar8 + 0x1858));
  iVar13 = piVar8[0x1bb9];
  *(float *)(iVar13 + 0x1c8) = (float)dVar35;
  *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
  (**(code **)(*(int *)piVar8[0x1bb9] + 0x28))(dVar35);
  func_0x822424c8(piVar8[0x1bb9],1,0);
  (**(code **)(*piVar8 + 0x1dc))(lVar10);
  if ((piVar8[0x1bc6] != 0) && (piVar8[0x1bcb] != 0)) {
    *(int *)(piVar8[0x1bc6] + 0xc28) = piVar8[0x1bcb];
  }
  lVar28 = 2;
  lVar21 = lVar10 + 0x6ee8;
  do {
    iVar16 = (int)lVar21;
    iVar13 = *(int *)(iVar16 + 4);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 4);
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    iVar13 = *(int *)(iVar16 + 8);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 8);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar16 + 0xc);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 0xc);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar16 + 0x10);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 0x10);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar16 + 0x14);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 0x14);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar16 + 0x18);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 0x18);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar16 + 0x1c);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    iVar13 = *(int *)(iVar16 + 0x1c);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar16 + 0x20);
    *(float *)(iVar13 + 0x1cc) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 1;
    lVar21 = lVar21 + 0x20;
    iVar13 = *(int *)lVar21;
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    lVar28 = lVar28 + -1;
  } while (lVar28 != 0);
  local_28c = 0;
  local_29c = 0;
  FUN_82efcac0(auStack_2b8,lVar10 + 0x6168,0x18);
  func_0x82c26ac8(dVar35,piVar8[0x1bc6],*(undefined8 *)piVar26,*(undefined8 *)(piVar8 + 0x184e),
                  *(undefined8 *)(piVar8 + 0x1850),*(undefined8 *)(piVar8 + 0x1852),
                  *(undefined8 *)(piVar8 + 0x1854),*(undefined8 *)(piVar8 + 0x1856),
                  *(undefined8 *)(piVar8 + 0x1858));
  *(undefined4 *)(piVar8[0x1bc4] + 0x16e4) = 2;
  puVar1 = (undefined4 *)piVar8[0x1bab];
  if (puVar1 != (undefined4 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  piVar8[0x1bab] = 0;
  iVar13 = func_0x8279d3b0();
  if (iVar13 == 0) {
    uVar12 = func_0x8279dd90(0x15,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x150);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    iVar13 = 0;
  }
  else {
    iVar13 = func_0x82b55f98(uVar12,piVar8[0x2ec]);
  }
  piVar8[0x1bab] = iVar13;
  iVar13 = piVar8[0x1bb3];
  if (iVar13 != 0) {
    func_0x82c00a38(iVar13);
    func_0x8279dfd0(iVar13,1);
  }
  piVar8[0x1bb3] = 0;
  iVar13 = func_0x8279d3b0();
  if (iVar13 == 0) {
    uVar12 = func_0x8279dd90(0x31,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x310);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    iVar13 = 0;
  }
  else {
    iVar13 = func_0x82c0a678(uVar12,lVar10);
  }
  piVar8[0x1bb3] = iVar13;
  iVar13 = piVar8[0x1bb4];
  if (iVar13 != 0) {
    func_0x82bff890(iVar13);
    func_0x8279dfd0(iVar13,1);
  }
  piVar8[0x1bb4] = 0;
  iVar13 = func_0x8279d3b0();
  if (iVar13 == 0) {
    uVar12 = func_0x8279dd90(1,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x10);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    iVar13 = 0;
  }
  else {
    iVar13 = func_0x82c0b8c8(uVar12,lVar10);
  }
  piVar8[0x1bb4] = iVar13;
  iVar13 = piVar8[0x1bb5];
  if (iVar13 != 0) {
    func_0x82bff890(iVar13);
    func_0x8279dfd0(iVar13,1);
  }
  piVar8[0x1bb5] = 0;
  iVar13 = func_0x8279d3b0();
  if (iVar13 == 0) {
    uVar12 = func_0x8279dd90(2,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x14);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    iVar13 = 0;
  }
  else {
    iVar13 = func_0x82c0bad8(uVar12,lVar10);
  }
  piVar8[0x1bb5] = iVar13;
  func_0x82b98140(lVar10);
  uVar12 = (ulonglong)(uint)piVar8[0x1bb0];
  if (uVar12 != 0) {
    uVar18 = (ulonglong)*(uint *)(piVar8[0x1bb0] - 4);
    lVar21 = uVar18 * 0x38 + uVar12;
    while (uVar18 = uVar18 - 1, -1 < (longlong)uVar18) {
      lVar21 = lVar21 + -0x38;
      func_0x82e6a318(lVar21);
    }
    func_0x8279dfd0(uVar12 - 4,2);
  }
  piVar8[0x1bb0] = 0;
  if (piVar8[0x1bb1] != 0) {
    func_0x8279dfd0(piVar8[0x1bb1],2);
  }
  iVar13 = (int)in_r0;
  piVar8[0x1bb1] = 0;
  piVar8[0x1bb2] = 0;
  if (piVar8[0x1991] != 0) {
    uVar2 = *(uint *)(piVar8[0x1991] + 8);
    uVar12 = (ulonglong)uVar2;
    local_270 = -1;
    local_210 = -1;
    local_1a0 = &DAT_82001950;
    local_198 = "Bip Pelvis";
    local_278 = 1;
    local_19c = 0;
    local_194 = 0;
    local_158 = "Bip L Calf";
    local_150 = "Bip R Calf";
    local_160 = "Bip R Thigh";
    local_18c = 0;
    local_184 = 0;
    local_17c = 0;
    local_174 = 0;
    local_16c = 0;
    local_164 = 0;
    local_15c = 0;
    local_144 = "Bip L Toe0";
    local_140 = "Bip R Foot";
    local_190 = "Bip Spine";
    local_188 = "Bip Spine1";
    local_148 = "Bip L Foot";
    local_154 = 0;
    local_14c = 0;
    local_180 = "Bip Spine2";
    local_178 = "Bip Neck";
    local_134 = 0;
    local_12c = 0;
    local_138 = "Bip L Clavicle";
    local_130 = "Bip R Clavicle";
    local_170 = "Bip Head";
    local_168 = "Bip L Thigh";
    local_13c = "Bip R Toe0";
    local_128 = "Bip L UpperArm";
    local_124 = 0;
    local_120 = "Bip R UpperArm";
    local_11c = 0;
    local_118 = "Bip L Forearm";
    local_114 = 0;
    local_110 = "Bip R Forearm";
    local_10c = 0;
    local_108 = "Bip L Hand";
    local_104 = 0;
    local_100 = "Bip R Hand";
    local_fc = 0;
    if ((0x4924924 < uVar12) ||
       (lVar21 = uVar12 * 0x38 + 4, 0xfffffffb < (uVar12 * 0x38 & 0xffffffff))) {
      lVar21 = -1;
    }
    local_280 = lVar10;
    iVar13 = func_0x8279d3b0();
    if (iVar13 == 0) {
      puVar15 = (uint *)func_0x8279dd90((lVar21 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      puVar15 = (uint *)func_0x8279cf88(lVar21);
    }
    if (puVar15 == (uint *)0x0) {
      puVar22 = (uint *)0x0;
    }
    else {
      puVar22 = puVar15 + 1;
      *puVar15 = uVar2;
      puVar15 = puVar22;
      while (uVar12 = uVar12 - 1, -1 < (longlong)uVar12) {
        func_0x82c009e8(puVar15);
        puVar15 = puVar15 + 0xe;
      }
    }
    iVar13 = (int)in_r0;
    piVar8[0x1bb0] = (int)puVar22;
    iVar16 = 0;
    if (0 < *(int *)(piVar8[0x1991] + 8)) {
      local_280 = CONCAT44((float)dVar35,local_280._4_4_);
      lVar21 = 0;
      iVar24 = 0;
      dVar34 = 0.009999999776482582;
      dVar32 = 0.000244140625;
      do {
        func_0x82bff070((ulonglong)(uint)piVar8[0x1bb0] + lVar21,piVar8[0x2fd],0,0);
        iVar13 = iVar24 + 0x1c;
        iVar27 = *(int *)(piVar8[0x1991] + 0xc) + piVar8[0x1991];
        iVar25 = iVar27 + iVar24;
        local_210 = (longlong)*(short *)(iVar25 + 0x16);
        local_278 = (longlong)(int)(uint)*(ushort *)(iVar27 + iVar13 + -4);
        dVar30 = (double)(float)((double)local_210 * dVar32);
        dVar33 = dVar35;
        if ((dVar35 <= dVar30) && (dVar33 = dVar30, dVar31 < dVar30)) {
          dVar33 = dVar31;
        }
        local_25c = (float)dVar33;
        plVar23 = &local_280;
        if (dVar35 <= (double)local_278) {
          plVar23 = (longlong *)&local_258;
        }
        local_258 = *(undefined4 *)plVar23;
        local_260 = (uint)(dVar35 < dVar33);
        local_f0 = (longlong)*(short *)(iVar25 + 0x1a);
        local_270 = (longlong)(int)(uint)*(ushort *)(iVar27 + iVar13);
        dVar30 = (double)(float)((double)local_f0 * dVar32);
        dVar33 = dVar35;
        if ((dVar35 <= dVar30) && (dVar33 = dVar30, dVar31 < dVar30)) {
          dVar33 = dVar31;
        }
        local_250 = (float)dVar33;
        plVar23 = &local_280;
        if (dVar35 <= (double)local_270) {
          plVar23 = (longlong *)&local_24c;
        }
        local_24c = *(undefined4 *)plVar23;
        local_254 = (uint)(dVar35 < dVar33);
        local_d8 = (longlong)*(short *)(iVar25 + 0x1e);
        local_f8 = (longlong)(int)(uint)*(ushort *)(iVar27 + iVar13 + 4);
        dVar30 = (double)(float)((double)local_d8 * dVar32);
        dVar33 = dVar35;
        if ((dVar35 <= dVar30) && (dVar33 = dVar30, dVar31 < dVar30)) {
          dVar33 = dVar31;
        }
        local_244 = (float)dVar33;
        plVar23 = &local_280;
        if (dVar35 <= (double)local_f8) {
          plVar23 = (longlong *)&local_240;
        }
        local_240 = *(undefined4 *)plVar23;
        local_248 = (uint)(dVar35 < dVar33);
        local_e0 = (longlong)*(short *)(iVar25 + 0x22);
        local_d0 = (longlong)(int)(uint)*(ushort *)(iVar27 + iVar13 + 8);
        dVar30 = (double)(float)((double)local_e0 * dVar32);
        dVar33 = dVar35;
        if ((dVar35 <= dVar30) && (dVar33 = dVar30, dVar31 < dVar30)) {
          dVar33 = dVar31;
        }
        local_238 = (float)dVar33;
        plVar23 = &local_280;
        if (dVar35 <= (double)local_d0) {
          plVar23 = (longlong *)local_234;
        }
        local_234[0] = *(undefined4 *)plVar23;
        local_23c = (uint)(dVar35 < dVar33);
        FUN_82efcac0((ulonglong)(uint)piVar8[0x1bb0] + lVar21 + 8,&local_260,0x30);
        iVar27 = 0;
        piVar26 = &local_19c;
        do {
          local_e8 = (longlong)*(char *)(iVar27 + iVar25);
          func_0x82bff1b0((double)(float)((double)local_e8 * dVar34),
                          (ulonglong)(uint)piVar8[0x1bb0] + lVar21,piVar26[-1]);
          if (*piVar26 != 0) {
            func_0x82bff1b0((double)(float)((double)(longlong)*(char *)(iVar27 + iVar25) * dVar34),
                            (ulonglong)(uint)piVar8[0x1bb0] + lVar21);
          }
          iVar13 = (int)in_r0;
          iVar27 = iVar27 + 1;
          piVar26 = piVar26 + 2;
        } while (iVar27 < 0x15);
        iVar16 = iVar16 + 1;
        iVar24 = iVar24 + 0x26;
        lVar21 = lVar21 + 0x38;
      } while (iVar16 < *(int *)(piVar8[0x1991] + 8));
    }
    uVar12 = func_0x82bff220(piVar8[0x1bb0]);
    lVar21 = (uVar12 & 0x3fffffff) << 2;
    if (0x3fffffff < (uVar12 & 0xffffffff)) {
      lVar21 = -1;
    }
    iVar16 = func_0x8279d3b0();
    if (iVar16 == 0) {
      iVar16 = func_0x8279dd90((lVar21 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar16 = func_0x8279cf88(lVar21);
    }
    piVar8[0x1bb1] = iVar16;
    if (iVar16 != 0) {
      uVar12 = func_0x82bff220(piVar8[0x1bb0]);
      piVar8[0x1bb2] = (int)uVar12;
      FUN_82efca20(piVar8[0x1bb1],0,(uVar12 & 0x3fffffff) << 2);
    }
  }
  iVar16 = piVar8[0x1bb7];
  if (iVar16 != 0) {
    func_0x828d5820(iVar16);
    func_0x8279dfd0(iVar16,1);
  }
  piVar8[0x1bb7] = 0;
  iVar16 = func_0x8279d3b0();
  if (iVar16 == 0) {
    uVar12 = func_0x8279dd90(0x5b,1);
  }
  else {
    uVar12 = func_0x8279cf88(0x5b0);
  }
  if ((uVar12 & 0xffffffff) == 0) {
    iVar16 = 0;
  }
  else {
    iVar16 = func_0x82d91798(uVar12,lVar10);
  }
  piVar8[0x1bb7] = iVar16;
  lVar28 = lVar10 + 0x6908;
  piVar8[0x1a35] = 0;
  piVar8[0x1a36] = (int)(float)dVar31;
  lVar21 = 0xb;
  do {
    *(float *)((int)lVar28 + -0x2c) = (float)dVar31;
    lVar19 = lVar28 + -0x2c;
    lVar29 = 0x10;
    do {
      lVar19 = lVar19 + 0x2c;
      *(float *)lVar19 = (float)dVar31;
      lVar29 = lVar29 + -1;
    } while (lVar29 != 0);
    lVar21 = lVar21 + -1;
    lVar28 = lVar28 + 4;
  } while (lVar21 != 0);
  piVar8[0x1af2] = 1;
  lVar28 = 2;
  lVar21 = lVar10 + 0x686c;
  piVar8[0x1af3] = -0x40800000;
  piVar8[0xc18] = (int)(float)dVar35;
  piVar8[0xc19] = (int)(float)dVar35;
  piVar8[0xc1a] = (int)(float)dVar35;
  piVar8[0xc1b] = (int)(float)dVar35;
  piVar8[0x1a0b] = 0;
  piVar8[0x1a0c] = 0;
  piVar8[0x1a0d] = 0;
  piVar8[0x1a20] = 0;
  piVar8[0x1a21] = 0;
  piVar8[0x1a22] = 0;
  piVar8[0x1a23] = (int)(float)dVar31;
  piVar8[0x1a0f] = 0;
  piVar8[0x1a10] = 0;
  piVar8[0x1a11] = (int)(float)dVar35;
  piVar8[0x1a12] = (int)(float)dVar35;
  piVar8[0x1a14] = 0;
  piVar8[0x1a17] = 0;
  piVar8[0x1a18] = 0;
  piVar8[0x1a1b] = 0;
  do {
    *(float *)((int)lVar21 + -0x18) = (float)dVar31;
    *(float *)((int)lVar21 + -8) = (float)dVar35;
    lVar21 = lVar21 + 4;
    *(float *)lVar21 = (float)dVar31;
    lVar28 = lVar28 + -1;
  } while (lVar28 != 0);
  piVar8[0x1a1e] = (int)(float)dVar35;
  piVar8[0x1a1f] = (int)(float)dVar35;
  piVar8[0x1a26] = (int)(float)dVar35;
  piVar8[0x1a25] = (int)(float)dVar35;
  piVar8[0x1a24] = (int)(float)dVar35;
  piVar8[0x1a27] = (int)(float)dVar31;
  piVar8[0x1a2a] = (int)(float)dVar35;
  piVar8[0x1a29] = (int)(float)dVar35;
  piVar8[0x1a28] = (int)(float)dVar35;
  piVar8[0x1a2b] = (int)(float)dVar31;
  piVar8[0x1a2e] = (int)(float)dVar35;
  piVar8[0x1a2d] = (int)(float)dVar35;
  piVar8[0x1a2c] = (int)(float)dVar35;
  piVar8[0x1a2f] = (int)(float)dVar31;
  piVar8[0x1a32] = (int)(float)dVar35;
  piVar8[0x1a31] = (int)(float)dVar35;
  piVar8[0x1a30] = (int)(float)dVar35;
  piVar8[0x1a33] = (int)(float)dVar31;
  piVar8[0x1a34] = (int)(float)dVar35;
  piVar8[0xb27] = (int)(float)dVar35;
  piVar8[0x3e6] = 7;
  piVar8[999] = 0;
  (**(code **)(*piVar8 + 4))(lVar10,0xffffffffffffffff);
  iVar16 = (**(code **)(*(int *)piVar8[0x2fd] + 4))((int *)piVar8[0x2fd],0xffffffffffffffff);
  altv207_13(in_vs32,in_vs61);
  altv207_13(in_vs61,in_vs51);
  altv207_13(in_vs61,in_vs49);
  altv207_13(in_vs61,in_vs43);
  puVar1 = (undefined4 *)(iVar13 + iVar16 & 0xfffffff0);
  *puVar1 = in_register_00010390;
  puVar1[1] = in_register_00010394;
  puVar1[2] = in_register_00010398;
  puVar1[3] = in_vr57;
  puVar1 = (undefined4 *)(iVar16 + 0x10U & 0xfffffff0);
  *puVar1 = in_register_00010380;
  puVar1[1] = in_register_00010384;
  puVar1[2] = in_register_00010388;
  puVar1[3] = in_vr56;
  puVar1 = (undefined4 *)(iVar16 + 0x20U & 0xfffffff0);
  *puVar1 = in_register_00010370;
  puVar1[1] = in_register_00010374;
  puVar1[2] = in_register_00010378;
  puVar1[3] = in_vr55;
  puVar1 = (undefined4 *)(iVar16 + 0x30U & 0xfffffff0);
  *puVar1 = in_register_00010360;
  puVar1[1] = in_register_00010364;
  puVar1[2] = in_register_00010368;
  puVar1[3] = in_vr54;
  (**(code **)(*(int *)piVar8[0x2fd] + 0x10))();
  func_0x822489e8(piVar8[0x2fd]);
  piVar8[0x1ca6] = 0;
  (**(code **)(*piVar8 + 0x18))(lVar10);
  func_0x82b5cfe8(lVar10,1);
  func_0x82b5cf40(lVar10);
  if (((param_4 != 0) || (piVar8[0x1a0] != 8)) &&
     (piVar26 = (int *)piVar8[0x2ed], piVar26 != (int *)0x0)) {
    (**(code **)(*piVar26 + 4))(piVar26,0);
  }
  func_0x82d4fc80(lVar10,piVar8[0x1a3]);
  if (piVar8[0x1bcc] != 0) {
    uVar2 = piVar8[0x199] - 1U & 1;
    if (uVar2 < 10) {
      uVar17 = *(undefined4 *)((uVar2 + 0x5f) * 4 + DAT_83574a08);
    }
    else {
      uVar17 = 0;
    }
    func_0x829f93e8(piVar8[0x1bcc],uVar17);
    func_0x82e305a8(piVar8[0x1bcc]);
  }
  func_0x82b5bc50(lVar10);
  piVar8[0x1094] = (int)(float)dVar35;
  (**(code **)(*piVar8 + 400))(lVar10);
  lVar28 = 2;
  lVar21 = lVar10 + 0x6ee8;
  do {
    iVar3 = (int)lVar21;
    iVar13 = *(int *)(iVar3 + 8);
    iVar16 = *(int *)(iVar3 + 0xc);
    iVar24 = *(int *)(iVar3 + 0x10);
    iVar27 = *(int *)(iVar3 + 0x14);
    iVar25 = *(int *)(iVar3 + 0x18);
    *(float *)(*(int *)(iVar3 + 4) + 0x1c8) = (float)dVar35;
    iVar3 = *(int *)(iVar3 + 0x1c);
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    lVar21 = lVar21 + 0x20;
    iVar13 = *(int *)lVar21;
    *(float *)(iVar16 + 0x1c8) = (float)dVar35;
    *(float *)(iVar24 + 0x1c8) = (float)dVar35;
    *(float *)(iVar27 + 0x1c8) = (float)dVar35;
    *(float *)(iVar25 + 0x1c8) = (float)dVar35;
    *(float *)(iVar3 + 0x1c8) = (float)dVar35;
    *(float *)(iVar13 + 0x1c8) = (float)dVar35;
    lVar28 = lVar28 + -1;
  } while (lVar28 != 0);
  piVar8[0x19a0] = -1;
  piVar8[0x19a1] = 0;
  piVar8[0x19a2] = 0;
  func_0x82b567c8(lVar10);
  func_0x82d7f2d8(lVar10,1);
  if ((int *)piVar8[0x109b] != (int *)0x0) {
    (**(code **)(*(int *)piVar8[0x109b] + 0xc))();
  }
  func_0x82b96f48(lVar10);
  func_0x8279d358(uVar11);
  FUN_82efd200();
  FUN_82efc920();
  return;
}

