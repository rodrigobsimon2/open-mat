// rea decompile_all
// name: FUN_82d8cbc0
// address: 0x82d8cbc0
// body: available
// range: 0x82d8cbc0-0x82d90453 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d90450 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d8cbc0(undefined8 param_1,double param_2,undefined8 param_3,ulonglong param_4,
                 ulonglong param_5,ulonglong param_6,undefined4 param_7,undefined8 param_8,
                 int param_9,undefined8 param_10)

{
  bool bVar1;
  bool bVar2;
  float fVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  float *pfVar7;
  bool bVar8;
  undefined8 in_r0;
  ulonglong uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  int iVar13;
  uint uVar14;
  int iVar15;
  undefined4 *puVar16;
  int iVar17;
  ulonglong uVar12;
  int iVar18;
  uint uVar19;
  int iVar20;
  undefined4 uVar21;
  int iVar22;
  int iVar23;
  uint uVar24;
  short sVar27;
  char cVar28;
  int iVar25;
  int iVar26;
  uint uVar29;
  ulonglong uVar30;
  longlong lVar31;
  uint uVar32;
  bool bVar33;
  longlong lVar34;
  ulonglong uVar35;
  undefined *puVar36;
  uint *puVar37;
  undefined8 *puVar38;
  int *piVar39;
  longlong lVar40;
  double extraout_f1;
  double dVar41;
  double dVar42;
  double dVar43;
  double dVar44;
  double dVar45;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar46 [16];
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  undefined1 auVar47 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  uint in_stack_00000054;
  uint in_stack_0000005c;
  int in_stack_00000074;
  int in_stack_0000007c;
  int in_stack_00000084;
  int in_stack_0000008c;
  int in_stack_00000094;
  undefined8 local_4c0;
  uint local_4b8;
  uint local_4b4;
  uint local_4b0;
  undefined8 local_4a0;
  undefined8 local_498;
  int local_490;
  int local_48c;
  undefined *local_488;
  int local_484;
  int local_480;
  int local_47c;
  int local_478;
  undefined *local_474;
  int local_470;
  uint local_46c;
  uint local_468;
  undefined4 local_460;
  undefined4 local_45c;
  undefined4 local_458;
  undefined1 local_454;
  undefined1 uStack_453;
  undefined1 uStack_452;
  undefined1 uStack_451;
  undefined2 local_450;
  undefined2 local_44e;
  uint local_44c;
  uint local_448;
  undefined2 local_444;
  undefined2 local_442;
  undefined4 local_440;
  undefined4 local_43c;
  undefined4 local_438;
  uint local_434;
  int local_430;
  uint local_42c;
  int local_428;
  int local_424;
  uint local_420;
  int local_41c;
  undefined4 uStack_414;
  uint local_410;
  uint local_40c;
  uint local_408;
  uint local_404;
  undefined8 local_400;
  ulonglong local_3f8;
  undefined8 local_3f0;
  undefined8 local_3e8;
  uint local_3e0;
  float local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  uint local_3a8;
  undefined4 local_3a4;
  int local_3a0;
  undefined4 local_39c;
  ulonglong local_398;
  undefined4 local_390;
  undefined4 local_38c;
  undefined4 local_388;
  undefined4 local_384;
  float local_380;
  int local_37c;
  uint local_378;
  float local_374;
  undefined4 local_370;
  undefined4 local_36c;
  undefined4 local_368;
  undefined4 local_364;
  undefined4 local_360;
  undefined4 local_35c;
  undefined4 local_358;
  undefined4 local_354;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined4 local_344;
  int local_340;
  undefined *local_33c;
  undefined4 local_330;
  undefined4 local_32c;
  undefined4 local_328 [4];
  uint local_318;
  uint local_314;
  uint local_310;
  undefined4 local_300;
  undefined4 local_2fc;
  int local_2f8;
  int local_2f4;
  float local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  float local_2e4;
  undefined4 local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  undefined4 local_2d4;
  undefined4 local_2d0;
  undefined4 local_2cc;
  undefined4 local_2c8;
  undefined4 local_2c4;
  undefined4 local_2c0;
  undefined4 local_2bc;
  undefined4 local_2b8;
  undefined4 local_2b4;
  int *local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  undefined4 local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  float local_298;
  undefined4 local_294;
  undefined4 local_290;
  float local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined4 local_278;
  undefined4 local_274;
  undefined4 local_270;
  undefined4 local_26c;
  undefined4 local_268;
  undefined4 local_264;
  undefined4 local_260;
  undefined4 local_25c;
  int *local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  float local_238;
  undefined4 local_234;
  undefined4 local_230;
  float local_22c;
  undefined4 local_228;
  undefined4 local_224;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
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
  undefined1 local_1a0 [8];
  undefined8 local_198;
  undefined1 local_190 [8];
  undefined8 local_188;
  undefined4 local_180;
  uint local_17c;
  undefined4 local_178;
  undefined4 local_170;
  int local_16c;
  undefined4 local_168 [10];
  undefined1 auStack_140 [320];
  
  FUN_82efc8d0();
  uVar9 = FUN_82efd1b4();
  uVar29 = (uint)param_5;
  iVar26 = (int)param_6;
  if (in_stack_00000074 == 0) goto LAB_82d90444;
  local_198 = *(undefined8 *)(in_stack_00000094 + 8);
  dVar43 = extraout_f1;
  FUN_82efca20(uVar9 + 0x2f04,0,0xe4);
  lVar34 = (ulonglong)in_stack_00000054 + 1;
  lVar31 = (ulonglong)in_stack_0000005c + 1;
  lVar34 = lVar34 - ((ulonglong)in_stack_00000054 + (ulonglong)(lVar34 == 0));
  local_424 = (int)lVar31 - (in_stack_0000005c + (lVar31 == 0));
  if ((lVar34 != 0) || (local_4b0 = 0, local_424 != 0)) {
    local_4b0 = 1;
  }
  piVar5 = (int *)uVar9;
  local_340 = piVar5[0x3bc];
  if ((param_5 & 0xffffffff) < 7) {
    bVar1 = uVar29 != 0;
    if ((param_5 == 1 && bVar1) || (param_5 == 2 && bVar1)) {
LAB_82d8ccb4:
      iVar25 = 1;
    }
    else if ((param_5 == 3 && bVar1) || (param_5 == 4 && bVar1)) {
      if (piVar5[0xc1c] != 0) goto LAB_82d8ccb4;
      iVar25 = 0;
    }
    else if ((param_5 == 5 && bVar1) || (bVar1)) {
      iVar25 = 2;
    }
    else {
      iVar25 = 0;
    }
  }
  else {
    iVar25 = 3;
  }
  if ((param_6 & 0xffffffff) == 0) {
    local_434 = 0xffffffff;
  }
  else {
    local_434 = *(byte *)(iVar26 + 0x24) & 0x1f;
  }
  piVar5[0xbf1] = 0;
  piVar5[0xbf2] = 0;
  piVar5[0xbf3] = 0;
  dVar45 = 0.0;
  piVar5[0xbf4] = 0;
  piVar5[0xbf5] = 0;
  piVar5[0xbf6] = 0;
  dVar42 = -1.0;
  local_478 = (int)lVar34;
  uVar10 = func_0x82d8a398(0xbff0000000000000,param_4,uVar9 + 0x2fc4,local_4b0,param_5,param_10,
                           in_stack_0000007c,0);
  piVar6 = (int *)param_4;
  local_47c = (int)uVar10;
  piVar6[0xc95] = local_47c;
  iVar17 = *(int *)(piVar5[0x1bb9] + 0xb8c);
  if ((param_6 & 0xffffffff) == 0) {
    iVar13 = 0;
  }
  else {
    iVar13 = (int)(*(uint *)(iVar26 + 0x48) << 0x10 | *(uint *)(iVar26 + 0x48) >> 0x10) >> 0x1c;
  }
  uVar11 = func_0x82d89bc8(uVar9,lVar34,iVar13,in_stack_00000084,iVar17,uVar10);
  iVar13 = DAT_83574a08;
  local_470 = (int)uVar11;
  if (DAT_83574a08 != 0) {
    *(float *)(DAT_83574a08 + 0x3a38) = (float)dVar45;
    *(undefined4 *)(iVar13 + 0x3a3c) = 0;
  }
  local_41c = -1;
  local_4b8 = 0;
  local_428 = 0;
  local_42c = 7;
  local_488 = &DAT_8333a0b0;
  if ((param_6 & 0xffffffff) != 0) {
    iVar13 = func_0x822c2840(uVar9);
    uVar14 = (**(code **)(*piVar5 + 0x1a8))
                       (uVar9,*(undefined2 *)(iVar26 + 0x34),lVar34,
                        (int)(*(uint *)(iVar26 + 0x48) << 0x10 | *(uint *)(iVar26 + 0x48) >> 0x10)
                        >> 0x1c,in_stack_00000084,iVar17,uVar10,&local_42c);
    if (((DAT_8333b76c != 0) && (piVar6[0xe46] != 0)) && ((uVar14 == 0 || (uVar14 == 1)))) {
      uVar14 = uVar14 + 1;
    }
    if ((piVar5[0x3e6] != 7) &&
       (((iVar13 == 0 || ((*(short *)(iVar13 + 6) != 0x130 && (*(short *)(iVar13 + 6) != 0x131))))
        || ((piVar5[0xf41] != 0 && (iVar15 = func_0x82c1e6d8(piVar5[0xf43]), iVar15 == 0)))))) {
      uVar14 = 0;
    }
    iVar15 = func_0x82e387f0(param_6);
    if ((iVar15 == 0) && ((piVar5[0xf43] == 2 || (piVar5[0xf43] == 5)))) {
      uVar14 = -(uint)(piVar5[0xf41] == 0) & uVar14;
    }
    if (piVar5[0xf43] == 0x32) {
      uVar14 = -(uint)(piVar5[0xf41] == 0) & uVar14;
    }
    if (((iVar13 != 0) &&
        (((sVar27 = *(short *)(iVar13 + 6), sVar27 == 0x192 || (sVar27 == 0x19e)) ||
         (sVar27 == 0x19f)))) && (piVar5[0xf43] == -1)) {
      puVar16 = (undefined4 *)func_0x8223c4f8(param_6 + 0x10);
      local_474 = (undefined *)*puVar16;
      iVar13 = func_0x82c1d898(&local_474);
      if (iVar13 != 0) {
        uVar11 = 0x20;
        local_470 = 0x20;
      }
    }
    local_4b8 = 0xffffffffU - ((int)uVar14 >> 0x1f) & uVar14;
  }
  if (local_4b0 == 0) {
    if (((int)uVar29 < 3) || (uVar14 = 3, 4 < (int)uVar29)) {
      uVar14 = 0;
    }
  }
  else if ((int)lVar34 == 0) {
    uVar14 = -(uint)(local_424 != 0) & 2;
  }
  else {
    uVar14 = 1;
  }
  if ((piVar5[0xb25] != 0) || (uVar10 = 0, piVar5[0xb26] != 0)) {
    uVar10 = 1;
  }
  iVar13 = func_0x82b99218(param_4,uVar11,param_6,uVar10);
  uVar35 = 0;
  if ((param_6 & 0xffffffff) != 0) {
    uVar35 = (~(ulonglong)*(uint *)(iVar26 + 0x60) & 0xffffffff) >> 0x1c & 1;
  }
  local_484 = 0x14;
  if ((-1 < (int)uVar29) && ((int)uVar29 < 7)) {
    local_484 = piVar5[uVar29 + 0xcac];
  }
  iVar15 = func_0x82d62e58(in_stack_00000074,0);
  if (iVar15 == 0) goto LAB_82d90444;
  if (DAT_8344ac98 != 0) {
    if (piVar5[0x199] == 0) {
      uVar10 = 5;
    }
    else {
      if (piVar5[0x199] != 1) goto LAB_82d8d084;
      uVar10 = 6;
    }
    func_0x82b87d80(DAT_8344ac98,uVar10,1);
  }
LAB_82d8d084:
  FUN_82efcac0(uVar9 + 0x2f04,param_7,0x50);
  iVar18 = local_484;
  piVar5[0xbd7] = (int)(float)dVar43;
  piVar5[0xbe2] = (int)(float)param_2;
  piVar5[0xbd8] = (int)param_10;
  piVar5[0xbda] = local_478;
  piVar5[0xbdb] = in_stack_00000054;
  piVar5[0xbd5] = iVar26;
  piVar5[0xbd6] = param_9;
  piVar5[0xbdc] = in_stack_0000005c;
  piVar5[0xbdd] = uVar29;
  piVar5[0xbde] = local_484;
  piVar5[0xbdf] = in_stack_00000084;
  piVar5[0xbe0] = in_stack_0000008c;
  piVar5[0xbe1] = local_470;
  piVar5[0xbe4] = iVar25;
  piVar5[0xbe5] = 0;
  piVar5[0xbe6] = 0;
  piVar5[0xbe7] = 0;
  piVar5[0xbf0] = local_47c;
  piVar5[0xbf7] = iVar17;
  if ((in_stack_0000007c == 0) && (local_4b0 == 0)) {
    if ((2 < (int)uVar29) && ((int)uVar29 < 5)) {
      piVar5[0xbe5] = 1;
      piVar5[0xbe6] = 1;
    }
    iVar17 = func_0x82cfa0a0(local_484);
    if ((((iVar17 != 0) || (iVar17 = func_0x82cfa118(iVar18), iVar17 != 0)) &&
        (uVar12 = func_0x82ba4bd8(uVar9), (uVar12 & 0xffffffff) != 0)) &&
       ((iVar17 = func_0x82b9c870(uVar9,uVar12 + 0x330), iVar17 != 0 &&
        (iVar18 = func_0x82efa278(*(uint *)(iVar17 + 0x18) & 0x1f), iVar18 != 0)))) {
      uVar19 = func_0x82efa230(*(uint *)(iVar17 + 0x18) & 0x1f);
      iVar17 = (**(code **)(*piVar5 + 0x180))(uVar9);
      if (iVar17 != 0) {
        uVar19 = (uint)LZCOUNT(uVar19) >> 5;
      }
      iVar17 = func_0x82cfa118(local_484);
      if ((uVar19 == (iVar17 != 0)) && (iVar17 = func_0x82efa258(piVar6[0xc10]), iVar17 != 0)) {
        piVar5[0xbe6] = 1;
        piVar5[0xbe7] = 1;
      }
    }
  }
  piVar5[0xbf9] = iVar15;
  if ((piVar6[0x1b32] != 0) || (piVar6[0x1b33] != 0)) {
    piVar5[0xbe6] = 0;
  }
  bVar1 = false;
  bVar2 = false;
  local_480 = 0;
  if (piVar5[0x3bf] == 0) {
    if (((piVar5[0x3c0] != 0) || (piVar5[0x3c1] != 0)) || (piVar5[0x3c2] != 0)) {
      bVar2 = true;
    }
  }
  else {
    bVar1 = true;
    local_480 = 1;
  }
  dVar43 = 1.0;
  if (0 < piVar6[0xe37]) {
    dVar44 = 0.5;
    if (piVar6[0xe3f] == 0) {
      iVar17 = func_0x82edf5a0();
      piVar6[0xe3d] = (int)(float)dVar43;
      piVar6[0xe3e] = (int)(float)dVar43;
      piVar6[0xe3c] = iVar17 + piVar6[0xe3c];
      dVar41 = (double)func_0x82edf640();
      piVar6[0xe3d] = (int)(float)(dVar41 * (double)(float)piVar6[0xe3d]);
      if (dVar44 < (double)(float)piVar6[0xe3e]) {
        dVar41 = (double)func_0x82edf690();
LAB_82d8d338:
        piVar6[0xe3e] = (int)(float)(dVar41 * (double)(float)piVar6[0xe3e]);
      }
    }
    else {
      iVar17 = func_0x82edf5f0();
      piVar6[0xe3c] = iVar17 + piVar6[0xe3c];
      if ((piVar5[0xb25] == 0) && (piVar5[0xb26] == 0)) {
        if (dVar44 < (double)(float)piVar6[0xe3d]) {
          dVar41 = (double)func_0x82edf6e0();
          piVar6[0xe3d] = (int)(float)(dVar41 * (double)(float)piVar6[0xe3d]);
        }
        if (dVar44 < (double)(float)piVar6[0xe3e]) {
          dVar41 = (double)func_0x82edf730();
          goto LAB_82d8d338;
        }
      }
    }
    if ((double)(float)piVar6[0xe3d] < dVar44) {
      piVar6[0xe3d] = (int)(float)dVar44;
    }
    if ((double)(float)piVar6[0xe3e] < dVar44) {
      piVar6[0xe3e] = (int)(float)dVar44;
    }
  }
  iVar18 = local_47c;
  iVar17 = piVar6[0xe3c];
  uVar12 = 0;
  local_468 = 0;
  if (!bVar1) {
    uVar12 = func_0x82c7a2c8(uVar9,iVar26,local_478,uVar29,(ulonglong)in_stack_0000005c,local_47c,
                             in_stack_00000084);
    local_468 = (uint)uVar12;
    local_4b8 = -(uint)(iVar26 != 0) & local_4b8;
  }
  uVar19 = local_4b8;
  local_4b4 = local_42c;
  if (local_42c == 7) {
    local_4b4 = func_0x82d89de0(uVar9,uVar12,in_stack_00000084,uVar29,iVar18,uVar35);
  }
  uVar35 = uVar9;
  if ((((piVar5[0x1b0e] != 0) && (piVar5[0x1b18] != -1)) ||
      ((piVar6[0x1b32] != 0 || (piVar6[0x1b33] != 0)))) && (DAT_83574a08 != 0)) {
    uVar35 = param_4;
  }
  if (((((uVar35 & 0xffffffff) != 0) && (*(int *)((int)uVar35 + 0x546c) != 0)) &&
      (*(int *)((int)uVar35 + 0x54c4) == -1)) && (local_4b4 != 5)) {
    local_4b4 = 2;
  }
  uVar24 = local_4b4;
  iVar20 = func_0x82e387f0(iVar26);
  if (iVar20 != 0) {
    if ((piVar5[0xb25] == 0) && (piVar5[0xb26] == 0)) {
      uVar24 = 2;
      local_4b4 = uVar24;
    }
    else {
      uVar24 = 5;
      local_4b4 = uVar24;
    }
  }
  uVar4 = piVar5[0x3e6];
  if ((uVar4 != 7) &&
     (((6 < uVar4 ||
       (((uVar4 != 1 && (uVar4 != 2)) && ((uVar4 == 3 || ((uVar4 != 4 && (uVar4 == 5)))))))) ||
      (uVar24 != 5)))) {
    uVar24 = 7;
    local_4b4 = 7;
  }
  if (piVar5[0xe2f] != 0) {
    lVar31 = func_0x82efb568(DAT_83577bfc,param_4,uVar9);
    uVar19 = -(uint)(lVar31 != 1) & uVar19;
    local_4b8 = uVar19;
  }
  iVar20 = (int)uVar12;
  piVar5[0xbd9] = iVar20;
  piVar5[0xe26] = uVar19;
  local_33c = &DAT_83541fe0;
  piVar5[0xe56] = uVar14;
  piVar5[0xe28] = local_41c;
  piVar5[0xe29] = local_428;
  if (((piVar5[0x3bb] != 0) && (iVar26 != 0)) &&
     ((DAT_83574a08 == 0 ||
      (((DAT_83574900 != 0xd && (DAT_83574900 != 0x15)) || (*(int *)(DAT_83574a08 + 0x39d4) == 0))))
     )) {
    lVar31 = 0;
    puVar16 = &uStack_414;
    do {
      uVar21 = func_0x82c6fbc8(piVar5[0x3bb],lVar31);
      lVar31 = lVar31 + 1;
      puVar16 = puVar16 + 1;
      *puVar16 = uVar21;
    } while ((int)lVar31 < 0xb);
    func_0x82c73138(piVar5[0x3bb],param_4,uVar9 + 0x2f04,0);
    lVar31 = 0;
    puVar37 = &local_410;
    do {
      if ((*puVar37 == 0) && (uVar10 = func_0x82c6fbc8(piVar5[0x3bb],lVar31), (int)uVar10 != 0)) {
        func_0x82ee8800((double)(float)piVar5[0x3c7],uVar10,piVar5[0xbd5],piVar5[0xbdd]);
        func_0x82c7b988(uVar9);
      }
      lVar31 = lVar31 + 1;
      puVar37 = puVar37 + 1;
    } while ((int)lVar31 < 0xb);
  }
  if ((*(int *)(DAT_83574a08 + 0x3d10) == -1) && (iVar22 = func_0x82b446c0(), iVar22 == 0)) {
    if (uVar24 == 7) goto LAB_82d8d670;
LAB_82d8d680:
    bVar1 = true;
  }
  else {
    uVar24 = 7;
    local_4b4 = 7;
LAB_82d8d670:
    bVar1 = false;
    if (piVar5[0x3e6] != 7) goto LAB_82d8d680;
  }
  if (((local_470 == 0x20) || (iVar26 == 0)) || (bVar1)) {
    local_430 = 0;
  }
  else {
    local_430 = 1;
  }
  piVar5[0xbe3] = uVar24;
  func_0x82d8ab70(uVar9);
  local_420 = -(uint)(piVar5[0xbf8] == 0) & iVar13 - iVar17;
  if ((piVar5[0xbe6] == 0) && (DAT_8344ac98 != 0)) {
    func_0x82b8b9f8(DAT_8344ac98,piVar5[0x199],uVar19,uVar29,uVar12);
  }
  if (piVar5[0xbe7] == 0) {
    if (piVar5[0xbe6] == 0) goto LAB_82d8d72c;
  }
  else {
    iVar18 = 1;
LAB_82d8d72c:
    func_0x82d8c9a0(param_4,iVar18,local_4b0);
  }
  puVar36 = local_488;
  if (((DAT_83574a68 != 0) && (iVar17 = piVar5[0x199], -1 < iVar17)) &&
     ((iVar17 < 2 && (iVar17 = *(int *)((iVar17 + 1) * 4 + DAT_83574a68), iVar17 != 0)))) {
    iVar18 = (int)(((ulonglong)(uint)piVar5[0xbdd] + 0xc8e & 0xffffffff) << 2);
    iVar13 = *(int *)(iVar18 + iVar17);
    *(int *)((int)(((ulonglong)(uint)piVar5[0xbdd] + 0xc95 & 0xffffffff) << 2) + iVar17) = iVar20;
    *(int *)(iVar18 + iVar17) = iVar20 + iVar13;
  }
  uVar35 = (ulonglong)local_4b8;
  iVar17 = 0;
  local_48c = 0;
  local_46c = -(uint)(uVar35 != 0xffffffffffffffff) & local_4b8;
  if ((piVar5[0xb25] != 0) || (piVar5[0xb26] != 0)) {
    iVar17 = 0;
    if ((*(int *)(local_488 + 0x9e4) != 0) && (piVar5[0xb33] == 0)) {
      iVar17 = 1;
      local_48c = 1;
    }
    iVar13 = func_0x822c2840(uVar9);
    if ((((iVar13 != 0) && (*(short *)(iVar13 + 2) == 5)) && (*(short *)(iVar13 + 6) == 400)) &&
       ((piVar5[0xbd5] != 0 && ((*(uint *)(piVar5[0xbd5] + 0x60) & 0x800000) != 0)))) {
      iVar17 = 1;
      local_48c = 1;
    }
  }
  iVar13 = local_480;
  piVar5[0xbef] = iVar17;
  if (local_480 == 0) {
    func_0x82d8c138(uVar9);
  }
  if (((piVar5[0x3bc] == 0) && (piVar5[0x3be] == 0)) &&
     ((piVar5[0x3c0] == 0 &&
      (((piVar5[0x3c1] == 0 && (piVar5[0x3c2] == 0)) && (piVar5[0x3c3] == 0)))))) {
    if ((piVar5[0xb47] != 0) || (piVar5[0xb48] != 0)) {
      func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x2af1d5,0xffffffffc36ef2e3);
    }
    if (piVar5[0xb45] != 0) {
      if (DAT_8344ac98 != 0) {
        func_0x82b93aa8(DAT_8344ac98,piVar5[0x199]);
      }
      iVar17 = func_0x822c2840(uVar9);
      if (iVar17 != 0) {
        if ((*(short *)(iVar17 + 10) == 0x25e) || (*(short *)(iVar17 + 10) == 0x26e)) {
          sVar27 = *(short *)(iVar17 + 6);
          bVar1 = true;
          if ((sVar27 == 0x192) || ((sVar27 == 0x19e || (sVar27 == 0x19f)))) goto LAB_82d8d95c;
        }
        else {
LAB_82d8d95c:
          bVar1 = false;
        }
        if (((*(short *)(iVar17 + 8) == 0x204) || (bVar1)) &&
           (iVar17 = (**(code **)(*piVar5 + 0x140))(uVar9), iVar17 == 0)) {
          uVar10 = func_0x82b33760();
          func_0x82b3a0b0(uVar10,piVar5[0x199]);
          lVar31 = func_0x82b33760();
          func_0x82cce6a8(lVar31 + 0x80,piVar5[0x199],1);
        }
      }
    }
  }
  iVar17 = (int)in_r0;
  if ((((*(int *)(puVar36 + 0x4f8) != 0) && (piVar5[0xb45] != 0)) &&
      ((*(int *)(DAT_83574a08 + 0x300) == 0 &&
       ((*(int *)(DAT_83574a08 + 0x2fc) == 0 && (*(int *)(DAT_83574a08 + 0x3a48) == 0)))))) &&
     (*(int *)(DAT_83574a08 + 0x3d10) == -1)) {
    if ((*(int *)(puVar36 + 0x650) == 0) && (piVar5[0xb46] != 0)) {
      *(undefined4 *)(DAT_83574a08 + 0x314) = 1;
      iVar18 = DAT_83574a08;
      *(float *)(DAT_83574a08 + 0x318) = (float)dVar45;
      *(int *)(iVar18 + 0x31c) = (int)(float)piVar5[0xb28];
    }
    else {
      *(undefined4 *)(DAT_83574a08 + 0x300) = 1;
      *(int *)(DAT_83574a08 + 0x30c) = piVar5[0x199];
      iVar17 = DAT_83574a08;
      *(float *)(DAT_83574a08 + 0x308) = (float)dVar45;
      *(undefined4 *)(iVar17 + 0x324) = 0;
      iVar17 = DAT_83574a08;
      *(float *)(DAT_83574a08 + 0x318) = (float)dVar45;
      if (piVar5[0xb46] != 0) {
        *(float *)(iVar17 + 800) = (float)dVar45;
      }
      iVar13 = func_0x822c2840(uVar9);
      iVar17 = (int)in_r0;
      if (iVar13 == 0) {
LAB_82d8dac0:
        *(undefined4 *)(DAT_83574a08 + 0x310) = 0;
      }
      else {
        sVar27 = *(short *)(iVar13 + 2);
        if ((sVar27 == 8) || (sVar27 == 9)) {
          *(undefined4 *)(DAT_83574a08 + 0x310) = 2;
        }
        else {
          if ((sVar27 != 6) && (sVar27 != 7)) goto LAB_82d8dac0;
          *(undefined4 *)(DAT_83574a08 + 0x310) = 1;
        }
      }
      iVar13 = *(int *)(DAT_83574a08 + 0x30c);
      if (iVar13 != -1) {
        lVar31 = 0;
        do {
          iVar17 = func_0x82b7b3a8(DAT_83574a08,lVar31);
          if (*(int *)(iVar17 + 0x89c) == 0) {
            if (*(int *)(iVar17 + 0x800) != 0) {
              func_0x82cd2ea8(iVar17 + 0x6a0,iVar13,lVar31);
            }
          }
          else {
            func_0x82cd3080(iVar17 + 0x6a0,iVar13,lVar31);
          }
          iVar17 = (int)in_r0;
          lVar31 = lVar31 + 1;
        } while ((int)lVar31 < 2);
      }
      uVar12 = (ulonglong)local_468;
      uVar35 = (ulonglong)local_4b8;
      *(int *)(DAT_83574a08 + 0x31c) = (int)(float)piVar5[0xb28];
      iVar13 = local_480;
      puVar36 = local_488;
    }
  }
  iVar18 = DAT_8344ac98;
  local_474 = &DAT_83530000;
  if ((DAT_8344ac98 != 0) && (piVar5[0xbe6] == 0)) {
    func_0x82b925c0(DAT_8344ac98,piVar6[0x199],uVar9 + 0x2f04);
    if ((piVar5[0xbd5] != 0) && (iVar20 = *(int *)(local_474 + 0x29a0), iVar20 != 0)) {
      puVar16 = &local_458;
      local_458 = 0;
      local_45c = 0xffffffff;
      lVar31 = 8;
      do {
        puVar16 = puVar16 + 1;
        *puVar16 = 0;
        lVar31 = lVar31 + -1;
      } while (lVar31 != 0);
      local_454 = 0xff;
      uStack_453 = 0xff;
      uStack_452 = 0xff;
      uStack_451 = 0;
      local_450 = 0xffff;
      local_448 = local_448 & 0x78000 | 0x280;
      local_44e = 0xffff;
      local_44c = 0xffffffff;
      local_444 = 0;
      local_442 = 0;
      local_440 = 0;
      local_43c = 0;
      local_438 = 0;
      local_460 = 3;
      local_45c = (**(code **)(*piVar5 + 0xbc))(uVar9);
      func_0x82d540b8(iVar20,&local_460,uVar9 + 0x2f04);
      bVar1 = false;
      local_44c = local_4b8;
      if ((piVar5[0x3bf] != 0) &&
         ((iVar22 = func_0x822c2840(uVar9), iVar22 == 0 ||
          ((*(short *)(iVar22 + 2) != 8 && (*(short *)(iVar22 + 2) != 9)))))) {
        bVar1 = true;
      }
      if ((local_4b4 != 7) || (bVar1)) {
        iVar22 = piVar5[0x199];
        local_448 = local_448 | 0x80000000;
        if (*(int *)(iVar22 * 0x1c + iVar18 + 0x41d4) == 0) {
          puVar16 = local_168;
          local_168[0] = 0;
          lVar31 = 8;
          do {
            puVar16 = puVar16 + 1;
            *puVar16 = 0;
            lVar31 = lVar31 + -1;
          } while (lVar31 != 0);
          local_170 = 0x1d;
          local_16c = iVar22;
          func_0x82d53c70(iVar20,&local_170);
        }
      }
      else {
        local_448 = local_448 & 0x7fffffff;
      }
      if (local_48c == 0) {
        local_448 = local_448 & 0xbfffffff;
      }
      else {
        local_448 = local_448 | 0x40000000;
      }
      uVar19 = local_448 | 0x20000000;
      if (*(int *)(piVar5[0x199] * 0x1b8 + iVar18 + 0x4b90) == 0) {
        uVar19 = local_448 & 0xdfffffff;
      }
      if (piVar5[0xbf0] == 0) {
        if (piVar6[0xc96] == 0) {
          uVar19 = uVar19 & 0xfff87fff | 0x10000;
        }
        else {
          uVar19 = uVar19 & 0xfff8ffff | 0x8000;
        }
      }
      else {
        uVar19 = uVar19 & 0xfff87fff;
      }
      iVar22 = piVar5[0x199] * 0x198 + iVar18;
      local_448 = uVar19;
      if (((*(uint *)(iVar22 + 0x38a0) & 0x40000000) != 0) &&
         (local_448 = uVar19 | 0x4000, (*(uint *)(iVar22 + 0x38a0) & 0x20000000) != 0)) {
        local_448 = uVar19 | 0x6000;
      }
      iVar22 = func_0x822c2840(uVar9);
      if (((dVar43 < (double)(float)piVar5[0x1d12]) && (iVar22 != 0)) &&
         ((*(short *)(iVar22 + 2) == 2 ||
          (((*(short *)(iVar22 + 2) == 3 || (*(short *)(iVar22 + 4) == 0x11)) ||
           (*(short *)(iVar22 + 4) == 8)))))) {
        local_448 = local_448 | 0x1000;
      }
      if (((dVar43 < (double)(float)piVar5[0x1d11]) &&
          (iVar23 = func_0x82b8f880(uVar9,8), iVar22 != 0)) &&
         (((*(short *)(iVar22 + 2) == 8 || (*(short *)(iVar22 + 2) == 9)) &&
          (((iVar23 != 0 && (*(short *)(iVar23 + 10) == 0x25b)) && (uVar29 == 0)))))) {
        local_448 = local_448 | 0x1000;
      }
      if ((iVar13 == 0) && (piVar5[0x3bf] != 0)) {
        local_448 = local_448 | 0x800;
      }
      func_0x82d53c70(iVar20,&local_460);
    }
    if ((piVar5[0xe2f] != 0) && (piVar5[0xbf0] == 1)) {
      func_0x82b894c0(iVar18,piVar5[0x199],0);
      func_0x82b89590(iVar18,piVar5[0x199],0);
    }
    uVar35 = (ulonglong)local_4b8;
  }
  local_4c0 = (ulonglong)(int)uVar12;
  piVar6[0x1b6e] = (int)(float)(longlong)local_4c0;
  fVar3 = *(float *)(piVar6[0x1bb9] + 0x30);
  piVar6[0x1b70] = 0;
  piVar6[0x1b6f] = (int)fVar3;
  if ((piVar5[0x2ed] != 0) && (iVar18 = func_0x82be1ab8(piVar5[0x2ed],0), iVar18 != 3)) {
    if (uVar35 == 0) {
      uVar19 = 0;
    }
    else if (uVar35 == 1) {
      uVar19 = 1;
    }
    else if (uVar35 < 3) {
      uVar19 = 2;
    }
    else {
      uVar19 = 3;
    }
    uVar19 = -(uint)(piVar5[0x199d] == 0) & uVar19;
    if (uVar14 == 1) {
      uVar14 = 4;
    }
    else if (uVar14 == 2) {
      uVar14 = 3;
    }
    else if (in_stack_00000084 == 0) {
      uVar14 = 1;
    }
    else {
      uVar14 = -(uint)(in_stack_00000084 == 1) & 2;
    }
    if (((piVar5[0x1bb7] != 0) && (*(int *)(iVar15 + 0x18) == 1)) &&
       ((((uVar24 = func_0x82d89840(uVar9), uVar24 != 3 && (uVar24 != 4)) ||
         (func_0x822c2840(uVar9), local_4b0 != 0)) && (uVar24 != 0xffffffff)))) {
      local_404 = 0x1b;
      if ((piVar5[0x2ed] != 0) &&
         (*(int *)(*(int *)(*(int *)(iVar15 + 0x10) * 4 + *(int *)(in_stack_00000074 + 0x18)) * 4 +
                  *(int *)(in_stack_00000074 + 4)) != 0)) {
        local_404 = func_0x82be2c50(piVar5[0x2ed]);
      }
      dVar44 = dVar43;
      if ((*(int *)(puVar36 + 0x16c0) != 0) &&
         (uVar35 = (ulonglong)((uint)piVar6[0x372] >> 10) & 0xfff,
         ((uint)piVar6[0x372] >> 10 & 0xfff) != 0)) {
        if (*(int *)(puVar36 + 0x16c4) == 0) {
          uVar30 = (ulonglong)((uint)piVar5[0x372] >> 10) & 0xfff;
          uVar12 = uVar35;
          if (((uint)piVar5[0x372] >> 10 & 0xfff) != 0) goto LAB_82d8e0cc;
        }
        else if (*(int *)(puVar36 + 0x16c8) != 0) {
          uVar30 = (ulonglong)(*(int *)(puVar36 + 0x16c8) * 10);
          uVar12 = uVar30;
LAB_82d8e0cc:
          local_4c0 = uVar12;
          dVar44 = (double)((float)uVar35 / (float)(longlong)uVar30);
        }
      }
      local_410 = uVar19;
      if (piVar5[0x3be] != 0) {
        local_410 = 4;
      }
      local_400 = *(longlong *)(iVar15 + 0x30);
      local_3f8 = *(ulonglong *)(iVar15 + 0x38);
      local_3f0 = *(undefined8 *)(iVar15 + 0x20);
      local_3e8 = *(undefined8 *)(iVar15 + 0x28);
      local_3dc = (float)dVar44;
      local_3e0 = local_4b8;
      local_40c = uVar14;
      local_408 = uVar24;
      if ((piVar5[0xbe3] == 7) && (iVar18 = func_0x82b7ac98(uVar9), iVar18 == 0)) {
        local_3d8 = 0;
      }
      else {
        local_3d8 = 1;
      }
      func_0x82d92ce0(piVar5[0x1bb7],&local_410);
      func_0x82d93188(piVar5[0x1bb7]);
    }
    iVar18 = func_0x822c2840(uVar9);
    if ((iVar18 == 0) ||
       (((((sVar27 = *(short *)(iVar18 + 10), sVar27 != 0x25f && (sVar27 != 0x26b)) &&
          (sVar27 != 0x25e)) && ((sVar27 != 0x26e && (*(short *)(iVar18 + 8) != 0x206)))) &&
        (*(short *)(iVar18 + 8) != 0x1fa)))) {
      if (piVar5[0xbe5] == 0) {
        iVar18 = piVar5[0x1bb7];
        if (iVar18 != 0) {
          if (piVar5[0xbe3] == 7) {
            iVar20 = func_0x82b7ac98(uVar9);
            uVar10 = 0;
            if (iVar20 != 0) goto LAB_82d8e298;
          }
          else {
LAB_82d8e298:
            uVar10 = 1;
          }
          func_0x82d915d0(iVar18,uVar19,uVar14,iVar25,uVar10);
        }
      }
      else if ((iVar18 == 0) || ((*(short *)(iVar18 + 2) != 6 && (*(short *)(iVar18 + 2) != 7)))) {
        func_0x82be6c68(dVar45,dVar43,dVar45,piVar5[0x2ed],6,6,0,4,0x3c0f0);
      }
      else {
        func_0x82be6c68(dVar45,dVar43,dVar45,piVar5[0x2ed],6,0xb,0,4,0x3c0f0);
      }
      if (piVar5[0x2ed] != 0) {
        func_0x82be1ba8((double)(DAT_833c80f0 * DAT_8333a044));
      }
    }
  }
  uVar14 = local_4b0;
  bVar1 = false;
  if (piVar5[0xbe6] == 0) {
    if ((iVar13 == 0) && (piVar5[0x3bf] != 0)) {
      uVar10 = 0xe;
LAB_82d8e448:
      func_0x82c1cc58(uVar9,uVar10);
      func_0x82c1cc58(param_4,uVar10);
    }
    else {
      if (((!bVar2) && (piVar5[0x3bf] == 0)) &&
         (((piVar5[0x3c0] != 0 || (piVar5[0x3c1] != 0)) || (piVar5[0x3c2] != 0)))) {
        uVar10 = 0x11;
        goto LAB_82d8e448;
      }
      if (local_48c != 0) {
        uVar10 = 0xf;
        goto LAB_82d8e448;
      }
      if (local_4b4 < 6) {
        if (local_4b4 == 1) {
LAB_82d8e434:
          uVar10 = 0x24;
        }
        else if (local_4b4 == 2) {
          uVar10 = 0x25;
        }
        else {
          if ((local_4b4 == 3) || (local_4b4 == 4)) goto LAB_82d8e468;
          if (local_4b4 == 0) goto LAB_82d8e434;
          uVar10 = 0x26;
        }
        goto LAB_82d8e448;
      }
LAB_82d8e468:
      if (iVar26 != 0) {
        bVar2 = local_4b8 == 0xffffffff;
        bVar8 = (*(uint *)(iVar26 + 0x48) & 0xf000) == 0x1000;
        uVar19 = *(uint *)(iVar26 + 0x20) >> 1 & 1;
        func_0x82d8ad58(uVar9,bVar8,uVar19,local_4b0,in_stack_00000084,bVar2);
        func_0x82d8ad58(param_4,bVar8,uVar19,uVar14,in_stack_00000084,bVar2);
      }
    }
    if (local_4b0 == 0) {
      if ((iVar26 != 0) && (DAT_8357776c != 0)) {
        func_0x82c78578(param_4,iVar26,1);
        func_0x82c752e0(param_4,param_7,1);
      }
    }
    else {
      if (local_424 != 0) {
        local_498 = CONCAT44((int)(uVar9 + 0x2f04),local_498._4_4_);
        (**(code **)(*piVar5 + 0xc0))(uVar9,0xb,&local_4a0);
      }
      iVar25 = piVar5[0x199];
      if (((-1 < iVar25) && (iVar25 < 2)) &&
         (iVar25 = *(int *)((iVar25 + 1) * 4 + DAT_83574a68), iVar25 != 0)) {
        func_0x82bb59f8(iVar25,0x10,*(uint *)(iVar26 + 0x5c) >> 0x17 & 7);
      }
      iVar25 = (**(code **)(*piVar5 + 0xbc))(uVar9);
      if (((-1 < iVar25) && (iVar25 < 2)) &&
         (iVar25 = *(int *)((iVar25 + 1) * 4 + DAT_83574a68), iVar25 != 0)) {
        func_0x82bb59f8(iVar25,0x11,*(uint *)(iVar26 + 0x5c) >> 0x17 & 7);
      }
      piVar5[0xc99] = 1;
    }
    if (piVar5[0x3bb] != 0) {
      func_0x82c6f3f0(piVar5[0x3bb],param_4,uVar9 + 0x2f04);
    }
    local_4c0 = func_0x82ccfe38(iVar26,DAT_8357776c,piVar6[0x199]);
    iVar25 = (**(code **)(*piVar5 + 0x140))(uVar9);
    if (iVar25 == 0) {
      uVar14 = local_4b0;
      if (iVar26 != 0) {
        iVar25 = func_0x82b33760();
        iVar18 = iVar25 + 0x80;
        iVar13 = func_0x822c2840(param_4);
        if ((iVar13 == 0) || (*(short *)(iVar13 + 4) != 0x1d)) {
LAB_82d8e704:
          uVar35 = local_4c0 & 0xffffffff;
        }
        else {
          sVar27 = *(short *)(iVar13 + 6);
          if ((sVar27 == 0x15) || ((sVar27 == 0x1c || (sVar27 == 0x16)))) {
            uVar35 = local_4c0 & 0xfffff8ff | 0x100;
            local_4c0 = CONCAT44(local_4c0._0_4_,(int)uVar35);
          }
          else if (((sVar27 == 0x19) || (sVar27 == 0x1a)) || (sVar27 == 0x18)) {
            uVar35 = local_4c0 & 0xfffff8ff | 0x200;
            local_4c0 = CONCAT44(local_4c0._0_4_,(int)uVar35);
          }
          else if (sVar27 == 0x17) {
            uVar35 = local_4c0 & 0xfffff8ff | 0x400;
            local_4c0 = CONCAT44(local_4c0._0_4_,(int)uVar35);
          }
          else {
            if (sVar27 != 0x1b) goto LAB_82d8e704;
            uVar35 = local_4c0 & 0xfffff8ff | 0x300;
            local_4c0 = CONCAT44(local_4c0._0_4_,(int)uVar35);
          }
        }
        uVar19 = piVar6[0x199];
        iVar20 = piVar5[0x199];
        uVar14 = (uVar29 & 0xf) << 8 | (uVar19 & 1) << 4 | local_4c0._0_4_ & 0xfffff0ef;
        local_4c0 = CONCAT44(uVar14,local_4c0._4_4_);
        if (uVar29 == 1) {
          lVar31 = (**(code **)(*piVar5 + 8))(uVar9,piVar5[0x16a]);
          iVar22 = piVar5[0x2fd];
          iVar23 = *(int *)(iVar22 + 0x168);
          if ((iVar23 < 0) || (*(int *)(iVar22 + 0xbc) <= iVar23)) {
            iVar22 = 0;
          }
          else {
            iVar22 = *(int *)(iVar22 + 0xb8) + iVar23 * 0x50;
          }
          dVar41 = (double)*(float *)(iVar22 + 0x34);
          dVar42 = (double)func_0x8279e058(lVar31 + 0x30,iVar15 + 0x20);
          uVar10 = *(undefined8 *)(iVar15 + 0x20);
          uVar11 = *(undefined8 *)(iVar15 + 0x28);
          altv207_13(in_vs32,in_vs63);
          auVar47 = vectorSplatImmediateSignedWord128(1);
          vectorSplatImmediateSignedWord128(0);
          altv207_13(in_vs32,in_vs62);
          auVar46 = vectorConvertFromSignedFixedPoint128(auVar47,1);
          altv207_13(in_vs32,in_vs40);
          pfVar7 = (float *)((int)&local_4a0 + iVar17 & 0xfffffff0);
          *pfVar7 = in_register_000103b0 - in_register_000103f0;
          pfVar7[1] = in_register_000103b4 - in_register_000103f4;
          pfVar7[2] = in_register_000103b8 - in_register_000103f8;
          pfVar7[3] = in_vr59 - in_vr63;
          altv207_13(in_vs32,in_vs38);
          fVar3 = in_register_000103f0 * in_register_000103f0 +
                  in_register_000103f4 * in_register_000103f4 +
                  in_register_000103f8 * in_register_000103f8;
          auVar47 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
          auVar47 = vectorMultiplyAddFloatingPoint(in_vs32,auVar47,in_vs32);
          vectorConditionalSelect(auVar47,in_vs43,in_vs41);
          pfVar7 = (float *)((int)&local_4a0 + iVar17 & 0xfffffff0);
          *pfVar7 = fVar3 * auVar46._0_4_;
          pfVar7[1] = fVar3 * auVar46._4_4_;
          pfVar7[2] = fVar3 * auVar46._8_4_;
          pfVar7[3] = fVar3 * auVar46._12_4_;
          local_498 = CONCAT44((int)((ulonglong)uVar11 >> 0x20),(float)dVar45);
          altv207_13(auVar47,in_vs36);
          fVar3 = in_register_00010380 * in_register_000103c0 +
                  in_register_00010384 * in_register_000103c4 +
                  in_register_00010388 * in_register_000103c8;
          pfVar7 = (float *)((int)&local_4a0 + iVar17 & 0xfffffff0);
          *pfVar7 = fVar3;
          pfVar7[1] = fVar3;
          pfVar7[2] = fVar3;
          pfVar7[3] = fVar3;
          local_4a0._0_4_ = (float)((ulonglong)uVar10 >> 0x20);
          dVar44 = (double)local_4a0._0_4_;
          local_4a0 = uVar10;
          if ((dVar44 < dVar45) || (dVar41 < dVar42)) {
LAB_82d8e968:
            uVar35 = local_4c0 & 0xffffffff;
            goto LAB_82d8e96c;
          }
          uVar35 = local_4c0 & 0xffffffff;
          uVar14 = local_4c0._0_4_ & 0xfffff0ff;
        }
        else {
          if (uVar29 == 5) {
            uVar14 = *(uint *)(iVar26 + 0x18) >> 5 & 7;
            dVar44 = param_2;
            iVar17 = (**(code **)(*piVar6 + 0x17c))(param_4);
            if (iVar17 != 0) {
              uVar14 = (uVar14 == 4 ^ 1) + 3;
            }
            iVar17 = (**(code **)(*piVar5 + 0x17c))(uVar9);
            if (iVar17 != 0) {
              dVar44 = (double)(float)(param_2 * dVar42);
            }
            if ((uVar14 != 3) || (dVar44 <= dVar45)) goto LAB_82d8e968;
            uVar35 = local_4c0 & 0xffffffff | 0x40;
            local_4c0 = CONCAT44(local_4c0._0_4_,(int)uVar35);
          }
          else {
            if (uVar29 != 6) goto LAB_82d8e970;
            uVar14 = *(uint *)(iVar26 + 0x18) >> 5 & 7;
            dVar44 = param_2;
            iVar17 = (**(code **)(*piVar6 + 0x17c))(param_4);
            if (iVar17 != 0) {
              uVar14 = (uVar14 == 4 ^ 1) + 3;
            }
            iVar17 = (**(code **)(*piVar5 + 0x17c))(uVar9);
            if (iVar17 != 0) {
              dVar44 = (double)(float)(param_2 * dVar42);
            }
            if ((uVar14 != 4) || (dVar44 <= dVar45)) goto LAB_82d8e968;
            uVar35 = local_4c0 & 0xffffffff | 0x40;
            local_4c0 = CONCAT44(local_4c0._0_4_,(int)uVar35);
          }
LAB_82d8e96c:
          uVar14 = local_4c0._0_4_;
        }
LAB_82d8e970:
        uVar4 = local_46c;
        bVar8 = false;
        bVar2 = false;
        uVar24 = (local_46c & 7) << 0xc | uVar14 & 0xffff8fff;
        local_4c0 = CONCAT44(uVar24,local_4c0._4_4_);
        if ((local_46c != 0) && (local_46c != 1)) {
          func_0x82cce190(iVar18,0x2b,0);
          uVar35 = local_4c0 & 0xffffffff;
          uVar24 = local_4c0._0_4_;
        }
        uVar32 = (uint)uVar35;
        if (iVar13 != 0) {
          bVar2 = bVar8;
          if ((*(short *)(iVar13 + 2) == 8) || (*(short *)(iVar13 + 2) == 9)) {
            iVar17 = func_0x82b9a478(param_4,0);
            uVar24 = local_4c0._0_4_;
            if ((iVar17 == 0) && (piVar6[0x158e] == 0x49303700)) {
              uVar24 = local_4c0._0_4_ & 0xffff8fff;
              local_4c0 = local_4c0 & 0xffffffff;
              bVar2 = true;
            }
            uVar35 = local_4c0 & 0xffffffff;
          }
          uVar32 = (uint)uVar35;
          if (((*(short *)(iVar13 + 2) == 6) || (*(short *)(iVar13 + 2) == 7)) &&
             ((uVar35 = uVar35 >> 0x13 & 0x1f, uVar35 == 9 || (uVar35 == 10)))) {
            uVar24 = uVar24 & 0xffff8fff;
          }
        }
        uVar14 = local_4b0;
        local_4c0 = CONCAT44(uVar24,(local_4b0 & 1) << 7 | uVar32 & 0xffffff5f) & 0xfffe7fffffffffff
                    | 0x1000000000000;
        iVar17 = (**(code **)(*piVar6 + 0x17c))(param_4);
        if (iVar17 != 0) {
          func_0x82ccf920(&local_4c0);
        }
        iVar17 = func_0x82ccfbb0(uVar19,0);
        uVar24 = local_4c0._4_4_ >> 0xd & 0x3f;
        if (uVar24 == 0xe) {
          func_0x82b3b4d8(iVar25);
        }
        else if (uVar24 == 0x1c) {
          func_0x82b3b400(iVar25);
        }
        else {
          func_0x822c2840(uVar9);
          if (((in_stack_00000084 == 0) && (iVar17 == 0)) &&
             (iVar13 = func_0x82b95f50(), iVar13 == 0)) {
            uVar24 = local_4c0._0_4_;
            local_4c0 = local_4c0 | 0x10;
            if ((piVar5[0xc96] != 0) && ((uVar24 & 0x7000) < 0x1001)) {
              func_0x82b3c298(iVar25,uVar19);
            }
          }
          iVar13 = func_0x82cce568(iVar18,uVar19,local_4c0._4_4_);
          if (iVar13 != 0) {
            local_4c0 = local_4c0 | 4;
          }
          func_0x82cce548(iVar18,uVar19,local_4c0._4_4_);
          func_0x82cce5a8(iVar18,uVar19,local_4c0);
          iVar13 = func_0x82ccea90(iVar18,uVar19);
          if (iVar13 != 0) {
            local_4c0 = local_4c0 & 0xffffffff0ffffff7 | 0x20000008;
            func_0x82b3eb98(iVar25,local_4c0);
          }
          func_0x82cce530(iVar18,uVar19 == 0);
        }
        bVar8 = false;
        if (((iVar17 == 0) || (iVar13 = piVar6[0x158e], iVar13 == 0x42303600)) ||
           ((iVar13 == 0x42303700 || (iVar13 == 0x42303800)))) {
          bVar8 = true;
        }
        iVar13 = func_0x82ccf2a0((int)&local_4c0 + 4);
        if ((iVar13 == 1) || (bVar33 = false, iVar13 == 0)) {
          bVar33 = true;
        }
        if ((((uVar14 == 0) && (bVar8)) && (bVar33)) && ((int)(-uVar4 & ~uVar4) < 0)) {
          func_0x82cce1d8(iVar18,uVar19);
          iVar13 = func_0x82cce218(iVar18);
          if (iVar13 != 0) {
            local_4c0 = local_4c0 & 0xffffffff0ffffffe | 0x30000001;
            func_0x82b3eb98(iVar25,local_4c0);
            func_0x82b33cc8(iVar25,1);
            func_0x82b33d18(iVar25,3);
            func_0x82cce2a0(iVar18);
          }
        }
        if ((piVar5[0xb25] == 0) && (piVar5[0xb26] == 0)) {
          bVar8 = false;
        }
        else {
          bVar8 = true;
          if ((((piVar5[0x3bc] == 0) && ((piVar5[0x3be] == 0 && (piVar5[0x3c0] == 0)))) &&
              (piVar5[0x3c1] == 0)) &&
             ((piVar5[0x3c2] == 0 && (iVar13 = func_0x82cce6d8(iVar18,iVar20), iVar13 != 0)))) {
            cVar28 = func_0x82cce0e8(iVar18,10);
            if (cVar28 == '\0') {
              if (((DAT_83574a08 != 0) && (iVar17 = func_0x82b48070(), iVar17 != 0)) &&
                 (iVar17 = func_0x82b7baa8(DAT_83574a08,0), iVar17 != 0)) {
                if (*(int *)(iVar17 + 0x74d4) == 0) {
                  func_0x82c4fb50(*(undefined4 *)(iVar17 + 0x77d0),2);
                }
                else {
                  func_0x82c4fb50(*(undefined4 *)(iVar17 + 0x77d0),3);
                }
              }
            }
            else {
              cVar28 = func_0x82cce0e8(iVar18,10);
              if (cVar28 == '\x01') {
                uVar21 = func_0x82cce0f8(iVar18,0x29);
                uVar24 = (uint)LZCOUNT(uVar21);
                if (iVar20 == 1) {
                  uVar21 = func_0x82cce0f8(iVar18,0x2a);
                  uVar24 = (uint)LZCOUNT(uVar21);
                }
                if ((uVar24 >> 5 == 0) && (iVar17 != 0)) {
                  func_0x82cce7a8(iVar18,iVar20,local_4c0);
                }
              }
            }
            func_0x82cce178(iVar18,10,1);
          }
        }
        if (((int)local_4b4 < 7) && (local_4b4 != 3)) {
          uVar24 = local_4c0._0_4_ >> 5 & 7;
          if ((uVar24 != 2) && (uVar24 != 3)) {
            iVar17 = func_0x82b96990(uVar9);
            if (iVar17 == 0) {
              if (bVar8) {
                local_4c0 = local_4c0 | 0x20;
                func_0x82cce6a8(iVar18,iVar20,1);
                func_0x82cce678(iVar18,uVar19);
              }
              if (((DAT_83574a08 != 0) &&
                  (iVar17 = func_0x82b7e0e0(), *(int *)(DAT_83574a08 + 0x3a48) == 0)) &&
                 (iVar17 == 0)) {
                *(undefined4 *)(iVar25 + 0x264) = 1;
              }
              local_4c0 = local_4c0 | 2;
              func_0x82cce708(iVar18,iVar20,local_4c0);
              func_0x82cce7d8(iVar18,iVar20,0);
              func_0x828d5820(iVar25,0);
            }
            goto LAB_82d8eebc;
          }
        }
        else {
LAB_82d8eebc:
        }
        if (bVar8) {
          if ((piVar5[0x3bc] == 0) && (piVar5[0x3be] == 0)) {
            if (!bVar2) {
              local_4c0 = CONCAT44(local_4c0._0_4_,local_4c0._4_4_) & 0xffff8fffffffffff |
                          0x200000000000;
            }
            iVar17 = func_0x82cce6d8(iVar18,iVar20);
            if (iVar17 == 0) {
              local_4c0 = local_4c0 | 0x20;
              func_0x82b3eb98(iVar25,local_4c0);
              func_0x82cce6a8(iVar18,iVar20,1);
              func_0x82cce678(iVar18,uVar19);
            }
          }
          lVar31 = func_0x82cce0d8(iVar18,1);
          if (lVar31 == 0) {
            func_0x82cce158(iVar18,1,local_4c0);
          }
        }
        iVar17 = func_0x82b7ac98(uVar9);
        if ((iVar17 != 0) && (iVar17 = func_0x82cce0f8(iVar18,3), iVar17 == 0)) {
          local_4c0 = local_4c0 | 0x20;
          *(ulonglong *)(iVar25 + 0x1b8) = local_4c0;
          func_0x82cce6a8(iVar18,iVar20,1);
          if ((piVar5[0x3c0] == 0) && ((piVar5[0x3c1] == 0 && (piVar5[0x3c2] == 0)))) {
            func_0x82cce678(iVar18,uVar19);
          }
          if (DAT_83541ebc == '\x03') {
            func_0x82b338a8(iVar25);
            func_0x82b39a40(iVar25,local_4c0);
            func_0x82b39b08(iVar25);
          }
          else if ((local_4c0 & 0xe000000000) == 0) {
            func_0x82b35be8(iVar25,local_4c0);
          }
          func_0x82cce190(iVar18,3,1);
        }
        iVar25 = func_0x82b7ac98(uVar9);
        if (iVar25 != 0) {
          iVar25 = func_0x82cce0f8(iVar18,0x2c);
          if (iVar25 == 0) {
            func_0x82cce190(iVar18,0x2c,1);
          }
          else {
            func_0x82cce178(iVar18,0xb,1);
          }
        }
        func_0x82d8b320(uVar9,local_4c0);
        if (((DAT_83541ebc == '\x03') && (-1 < *(int *)(local_33c + 0x32914))) &&
           (*(int *)(local_33c + 0x32914) < 0x14)) {
          uVar10 = func_0x82babc18();
          func_0x82bace70(uVar10,uVar19,0,1);
        }
      }
      if (((DAT_83574a68 != 0) && (iVar26 != 0)) && (uVar14 == 0)) {
        iVar25 = piVar5[0x199];
        if (((-1 < iVar25) && (iVar25 < 2)) &&
           (iVar25 = *(int *)((iVar25 + 1) * 4 + DAT_83574a68), iVar25 != 0)) {
          func_0x82bb59f8(iVar25,1,local_4c0._0_4_ >> 0xc & 7);
        }
        iVar25 = piVar6[0x199];
        if (((-1 < iVar25) && (iVar25 < 2)) &&
           (iVar25 = *(int *)((iVar25 + 1) * 4 + DAT_83574a68), iVar25 != 0)) {
          func_0x82bb59f8(iVar25,2,local_4c0._0_4_ >> 0xc & 7);
        }
      }
    }
    func_0x82b3c8f8(&local_410);
    func_0x82b7fe80(&local_410);
    uVar24 = local_468;
    uVar19 = local_46c;
    local_410 = piVar5[0x199];
    local_40c = piVar6[0x199];
    local_408 = local_468;
    local_404 = local_46c;
    FUN_82efcac0(&local_3f8,param_7,0x50);
    iVar25 = local_47c;
    uVar14 = local_4b0;
    local_3a4 = **(undefined4 **)(piVar5[0x3bb] + 0x1f8);
    local_3a0 = -1;
    local_398 = local_4c0;
    if ((iVar26 == 0) || ((*(uint *)(iVar26 + 0x60) & 0xe000000) == 0)) {
      uVar10 = 0;
    }
    else {
      uVar10 = 1;
    }
    local_3a8 = uVar29;
    if (local_47c == 0) {
      if (local_4b0 == 0) {
        func_0x82d8b3a0(uVar9,10,in_stack_00000084 == 0,&local_410,uVar10);
      }
    }
    else {
      func_0x82d8b3a0(uVar9,0,in_stack_00000084 == 0,&local_410,uVar10);
      uVar14 = local_4b0;
      if (piVar6[0xe7d] != 0) {
        func_0x82df8598(piVar6[0xe7d],0,0,0x11,0);
        uVar14 = local_4b0;
      }
    }
    if (local_340 != 0) {
      piVar5[0xe51] = piVar5[0xe51] + 1;
    }
    if (local_480 == 0) {
      if (local_430 != 0) {
        func_0x82ba4a98(param_4,piVar5[0x199],local_470,local_420);
      }
      piVar6[0xc94] = 0;
      if ((iVar26 == 0) || ((*(uint *)(iVar26 + 0x20) & 2) == 0)) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
        piVar6[0xc94] = 1;
      }
      if ((iVar26 == 0) || (lVar31 = 1, (*(uint *)(iVar26 + 0x60) & 0xe000000) == 0)) {
        lVar31 = 0;
      }
      if ((bVar2) && (uVar14 == 0)) {
        iVar26 = func_0x822c2840(uVar9);
        if (iVar26 == 0) {
LAB_82d8f358:
          if (in_stack_00000084 == 0) {
            uVar10 = 0x26;
          }
          else {
            if (iVar25 == 0) goto LAB_82d8f3f0;
            uVar10 = 0x25;
            if (lVar31 != 3) {
              uVar10 = 0x27;
            }
          }
        }
        else {
          sVar27 = *(short *)(iVar26 + 2);
          if ((sVar27 == 8) || (sVar27 == 9)) {
            if (iVar25 == 0) goto LAB_82d8f3f0;
            uVar10 = 0x29;
          }
          else {
            if ((sVar27 != 6) && (sVar27 != 7)) goto LAB_82d8f358;
            uVar10 = 0x28;
          }
        }
        func_0x82b3c8f8(&local_410);
        func_0x82b7fe80(&local_410);
        local_410 = piVar5[0x199];
        local_40c = piVar6[0x199];
        local_408 = uVar24;
        local_404 = uVar19;
        FUN_82efcac0(&local_3f8,param_7,0x50);
        local_3a4 = **(undefined4 **)(piVar5[0x3bb] + 0x1f8);
        local_398 = local_4c0;
        local_3a8 = uVar29;
        func_0x82b80278(DAT_83574a08,uVar10,&local_410,lVar31,0);
      }
LAB_82d8f3f0:
      uVar4 = local_4b4;
      if (in_stack_0000007c == 0) {
        local_380 = (float)dVar45;
        local_390 = 0;
        local_374 = (float)dVar45;
        local_38c = 0;
        local_388 = 0;
        local_384 = 0xffffffff;
        local_37c = 0;
        local_378 = 0;
        local_370 = 8;
        local_36c = 1;
        local_368 = 0;
        local_364 = 0xffffffff;
        local_360 = 0;
        local_35c = 0;
        local_358 = 0;
        local_354 = 0xffffffff;
        local_350 = 0xffffffff;
        local_34c = 0xffffffff;
        local_348 = 0;
        local_344 = 0;
        if ((piVar6[0x1b32] != 0) || (piVar6[0x1b33] != 0)) {
          uVar35 = uVar9;
          if ((((piVar5[0x1b0e] != 0) && (piVar5[0x1b18] != -1)) ||
              ((piVar6[0x1b32] != 0 || (piVar6[0x1b33] != 0)))) && (DAT_83574a08 != 0)) {
            uVar35 = param_4;
          }
          if ((((uVar35 & 0xffffffff) == 0) || (*(int *)((int)uVar35 + 0x546c) == 0)) ||
             ((local_4b4 != 5 &&
              ((local_4b4 != 2 || ((piVar5[0xb25] == 0 && (piVar5[0xb26] == 0)))))))) {
            uVar35 = (ulonglong)(piVar5[0x3dc] == 1);
          }
          else {
            uVar35 = (**(code **)(*piVar5 + 0x180))(uVar9);
          }
          piVar5[0xf6d] = (int)uVar35;
          piVar5[0x1076] = (int)uVar35;
          piVar5[0x1077] = (uint)(uVar35 != 0);
          func_0x82d817c8(uVar9);
          func_0x82d817c8(param_4);
        }
        uVar10 = (**(code **)(*piVar5 + 0x1a4))(&local_410,uVar9,param_4,uVar9 + 0x2f04);
        FUN_82efcac0(&local_390,uVar10,0x50);
        cVar28 = func_0x82b6f5d8(&local_390);
        if (((cVar28 != '\0') && (piVar5[0x1766] == 0)) && (piVar6[0x1055] != 0)) {
          piVar6[0x106e] = 1;
        }
        if ((((int)uVar4 < 7) && (*(int *)(DAT_83574a08 + 0x3d10) == -1)) &&
           (iVar26 = func_0x82b446c0(), iVar26 == 0)) {
          if (((uVar4 == 2) || (uVar4 == 3)) || ((uVar4 == 4 || (uVar4 == 5)))) {
            if (in_stack_00000084 == 0) {
              uVar10 = 0x10;
            }
            else if (local_48c == 0) {
              uVar10 = 0xd;
            }
            else {
              iVar26 = func_0x822c2840(uVar9);
              if ((iVar26 != 0) && ((*(short *)(iVar26 + 2) == 8 || (*(short *)(iVar26 + 2) == 9))))
              goto LAB_82d8f9bc;
              uVar10 = 9;
            }
LAB_82d8f8cc:
            func_0x82b3c8f8(&local_410);
            func_0x82b7fe80(&local_410);
            local_410 = piVar5[0x199];
            local_40c = piVar6[0x199];
            local_408 = uVar24;
            local_404 = uVar19;
            puVar16 = (undefined4 *)
                      func_0x82b9cb50(&local_420,uVar9,&local_390,(int)&local_400 + 4,0);
            local_400 = CONCAT44(*puVar16,local_400._4_4_);
            FUN_82efcac0(&local_3f8,param_7,0x50);
            local_3a4 = **(undefined4 **)(piVar5[0x3bb] + 0x1f8);
            local_3a8 = uVar29;
            local_3a0 = func_0x82efb598(local_484,local_434);
            iVar26 = DAT_8344ac98;
            if (local_3a0 == -1) {
              local_3a0 = 4;
            }
            if ((iVar25 == 0) || (local_39c = 1, local_3a0 == -1)) {
              local_39c = 0;
            }
            local_398 = local_4c0;
            if (DAT_8344ac98 != 0) {
              func_0x82b3c8f8(auStack_140);
              FUN_82efcac0(auStack_140,&local_410,0x80);
              func_0x82d88c58(iVar26,uVar10);
              func_0x82d88ca8(iVar26,auStack_140);
            }
          }
          else if (uVar4 == 6) {
            uVar10 = 0xf;
            goto LAB_82d8f8cc;
          }
LAB_82d8f9bc:
          if (((((uVar4 == 0) || (uVar4 == 1)) || (uVar4 == 2)) || (uVar4 == 5)) &&
             (piVar6[0xe7d] != 0)) {
            func_0x82df8598(piVar6[0xe7d],0,0,0x13,0);
          }
        }
        cVar28 = func_0x82904660(&local_390);
        if (cVar28 != '\0') {
          dVar42 = (double)func_0x827a47f8((double)((float)piVar5[0xf70] - (float)piVar5[0xf6f]));
          local_380 = (float)dVar42;
        }
        if ((piVar5[0xbd5] == 0) || ((*(uint *)(piVar5[0xbd5] + 0x48) & 0xf000) != 0)) {
LAB_82d8fb4c:
          piVar6[0xe43] = 0;
LAB_82d8fb50:
          piVar6[0xe44] = 0;
          if (uVar14 == 0) goto LAB_82d8fac4;
          piVar6[0xe3d] = (int)(float)dVar43;
          piVar6[0xe37] = 0;
          piVar6[0xe3e] = (int)(float)dVar43;
          piVar6[0xe3c] = 0;
          piVar6[0xe3f] = 0;
        }
        else {
          iVar26 = (**(code **)(*piVar5 + 0xbc))(uVar9);
          if ((iVar26 < 0) || (9 < iVar26)) {
            uVar21 = 0;
          }
          else {
            uVar21 = *(undefined4 *)((iVar26 + 0x5f) * 4 + DAT_83574a08);
          }
          if ((piVar5[0xe2f] != 0) &&
             (iVar26 = func_0x82efb568(DAT_83577bfc,uVar21,uVar9), iVar26 == 1)) goto LAB_82d8fb4c;
          piVar6[0xe43] = piVar6[0xe43] + 1;
          piVar6[0xe44] = piVar6[0xe44] + 1;
          if (uVar14 != 0) goto LAB_82d8fb50;
LAB_82d8fac4:
          piVar6[0xe37] = piVar6[0xe37] + 1;
          iVar26 = DAT_8344ac98;
          if (0 < piVar6[0xe35]) {
            if (piVar6[0xe3b] + 1 == piVar6[0xe35]) {
              bVar2 = DAT_8344ac98 != 0;
              piVar6[0xe3a] = piVar6[0xe3a] + 1;
              if ((bVar2) && ((undefined4 *)piVar5[0xbd5] != (undefined4 *)0x0)) {
                func_0x82b89010(iVar26,piVar6[0x199],*(undefined4 *)piVar5[0xbd5]);
                func_0x82b87738(iVar26,piVar6[0x199],piVar5[0xbd6]);
                func_0x82b88ef8(iVar26,piVar6[0x199],piVar6[0xe3a]);
              }
              uVar10 = 0;
            }
            else {
              bVar2 = DAT_8344ac98 != 0;
              piVar6[0xe3a] = 1;
              if ((bVar2) && (piVar5[0xbd5] != 0)) {
                func_0x82b890c0(iVar26,piVar6[0x199]);
                func_0x82b89010(iVar26,piVar6[0x199],*(undefined4 *)piVar5[0xbd5]);
                func_0x82b87738(iVar26,piVar6[0x199],piVar5[0xbd6]);
                func_0x82b88ef8(iVar26,piVar6[0x199],piVar6[0xe3a]);
              }
              uVar10 = 1;
            }
            piVar6[0xe3b] = piVar6[0xe35];
            iVar25 = DAT_8344ac98;
            iVar26 = *(int *)(local_474 + 0x29a0);
            if (((DAT_8344ac98 != 0) && (iVar26 != 0)) && (piVar5[0xbd5] != 0)) {
              puVar16 = local_328;
              local_32c = 0xffffffff;
              local_328[0] = 0;
              lVar31 = 8;
              do {
                puVar16 = puVar16 + 1;
                *puVar16 = 0;
                lVar31 = lVar31 + -1;
              } while (lVar31 != 0);
              local_330 = 0x26;
              local_32c = (**(code **)(*piVar5 + 0xbc))(uVar9);
              func_0x82d54648(iVar26,&local_330,uVar9 + 0x2f04,uVar10);
              local_314 = local_4b8;
              if (uVar4 == 7) {
                local_310 = local_310 & 0x7fffffff;
              }
              else {
                local_310 = local_310 | 0x80000000;
              }
              uVar14 = local_310 | 0x40000000;
              if (local_48c == 0) {
                uVar14 = local_310 & 0xbfffffff;
              }
              local_310 = uVar14 | 0x20000000;
              if (*(int *)(piVar5[0x199] * 0x1b8 + iVar25 + 0x4b90) == 0) {
                local_310 = uVar14 & 0xdfffffff;
              }
              if (piVar5[0xbf0] == 0) {
                if (piVar6[0xc96] == 0) {
                  local_318 = local_318 & 0xfff87fff | 0x10000;
                }
                else {
                  local_318 = local_318 & 0xfff8ffff | 0x8000;
                }
              }
              else {
                local_318 = local_318 & 0xfff87fff;
              }
              func_0x82d53c70(iVar26,&local_330);
            }
            if (piVar6[0xe3a] == 3) {
              func_0x82b3c8f8(&local_410);
              func_0x82b7fe80(&local_410);
              local_410 = piVar5[0x199];
              local_40c = piVar6[0x199];
              local_408 = uVar24;
              local_404 = uVar19;
              FUN_82efcac0(&local_3f8,param_7,0x50);
              local_3a4 = **(undefined4 **)(piVar5[0x3bb] + 0x1f8);
              local_3a8 = uVar29;
              func_0x82b80278(DAT_83574a08,0x33,&local_410,1,0);
            }
          }
        }
        piVar6[0x1b32] = 0;
        if (*(int *)(local_488 + 0x34) != 0) {
          bVar2 = false;
          if (piVar5[0x1bb9] != 0) {
            iVar26 = func_0x82c8cfe8(uVar9);
            if (iVar26 == 0) {
LAB_82d8fe00:
              bVar2 = true;
            }
            else {
              local_4a0 = 10;
              uVar14 = 0;
              local_498 = CONCAT44(0x14,local_498._4_4_);
              puVar38 = &local_4a0;
              do {
                dVar43 = (double)(**(code **)(*(int *)piVar5[0x1bb9] + 0x2c))
                                           ((int *)piVar5[0x1bb9],0xac,*(undefined4 *)puVar38);
                if (dVar45 <= dVar43) goto LAB_82d8fe00;
                uVar14 = uVar14 + 1;
                puVar38 = (undefined8 *)((int)puVar38 + 4);
              } while (uVar14 < 3);
            }
          }
          if ((piVar5[0xe2f] == 0) || (DAT_83577bfc == 0)) {
LAB_82d8fe38:
            bVar8 = false;
          }
          else {
            iVar26 = func_0x82efb568(DAT_83577bfc,param_4,uVar9);
            bVar8 = true;
            if (iVar26 != 1) goto LAB_82d8fe38;
          }
          if (((!bVar2) && (!bVar8)) &&
             ((cVar28 = func_0x82b6f5d8(&local_390), cVar28 != '\0' &&
              (*(int *)(piVar5[0x154a] + 0x1c) != *(int *)(piVar5[0x154a] + 0x18))))) {
            iVar26 = func_0x82e972b8(&local_4a0,uVar9,uVar9 + 0x2f04);
            if (iVar26 != 0) {
              local_40c = 1;
              piVar5[0x1c85] = local_498._0_4_;
              piVar5[0x1c86] = local_498._4_4_;
              local_410 = (uint)local_4a0._0_4_;
              piVar5[0x1c87] = local_490;
              local_408 = 0;
              local_404 = 0xffffffff;
              local_400 = (ulonglong)(uint)(float)dVar45 << 0x20;
              local_3f8 = (ulonglong)(uint)(float)dVar45;
              local_3f0 = 0x800000001;
              local_3e8 = 0xffffffff;
              local_3e0 = 0;
              local_3dc = 0.0;
              local_3d8 = 0;
              local_3d4 = 0xffffffff;
              local_3d0 = 0xffffffff;
              local_3cc = 0xffffffff;
              local_3c8 = 0;
              local_3c4 = 0;
              func_0x82d8b468(uVar9,&local_410,uVar9 + 0x2f04,local_4a0._4_4_);
            }
          }
        }
        cVar28 = func_0x82904660(&local_390);
        if ((cVar28 != '\0') ||
           (cVar28 = func_0x82904660((ulonglong)(uint)piVar5[0x1bb9] + 0x380), cVar28 != '\0')) {
          if (((int)uVar4 < 7) && (piVar5[0xf41] == 0)) {
            iVar26 = func_0x822c1278(uVar9,&local_390);
            iVar25 = func_0x822c1278(uVar9,(ulonglong)(uint)piVar5[0x1bb9] + 0x380);
            if (((iVar26 != 0) &&
                ((*(short *)(iVar26 + 6) == 0x130 || (*(short *)(iVar26 + 8) == 0x525)))) ||
               ((iVar25 != 0 &&
                ((*(short *)(iVar25 + 6) == 0x130 || (*(short *)(iVar25 + 8) == 0x525)))))) {
              FUN_82efcac0(uVar9 + 0x7380,uVar9 + 0x2f04,0x50);
              piVar5[0x1cf4] = piVar5[0xbd9];
              piVar5[0x1cf5] = piVar5[0xbe3];
              piVar5[0x1cf6] = (uint)LZCOUNT(piVar5[0xb33]) >> 5;
              if (piVar5[0xb44] == 4) {
                piVar5[0x1cdf] = 1;
              }
            }
          }
          if (local_48c != 0) {
            piVar5[0x1cf7] = 1;
            piVar5[0x1cf8] = 1;
            cVar28 = func_0x82904660(&local_390);
            if (cVar28 == '\0') {
              cVar28 = func_0x82904660((ulonglong)(uint)piVar5[0x1bb9] + 0x380);
              if (cVar28 == '\0') goto LAB_82d9004c;
              puVar16 = (undefined4 *)(piVar5[0x1bb9] + 0x380);
            }
            else {
              puVar16 = &local_390;
            }
            FUN_82efcac0(uVar9 + 0x73e4,puVar16,0x50);
          }
        }
LAB_82d9004c:
        cVar28 = func_0x82904660(&local_390);
        if (cVar28 != '\0') {
          func_0x82c5dce0(uVar9,&local_390);
          func_0x82c64728(uVar9,0x40,&local_390);
          if (*(int *)(piVar5[0x1bb9] + 0xbb4) != 0) {
            local_358 = 1;
          }
          func_0x82c8bde8(uVar9);
          func_0x82d8b6d0(uVar9);
          if (local_37c == 0) {
            func_0x8223a178((double)local_380,piVar5[0x1bb9]);
            uVar12 = (ulonglong)local_378;
            uVar35 = (**(code **)(*piVar5 + 0x17c))(uVar9);
            *(uint *)(piVar5[0x1bb9] + 0x56c) = (uint)(uVar12 != uVar35);
            FUN_82efcac0(uVar9 + 0x7450,&local_390,0x50);
            piVar5[0x1d28] = (int)(float)dVar45;
            piVar5[0x1d29] = -1;
            piVar5[0x1d2a] = 0;
            piVar5[0x1d2b] = 0;
          }
          else {
            iVar26 = (**(code **)(*piVar5 + 0xbc))(uVar9);
            if ((iVar26 < 0) || (9 < iVar26)) {
              piVar39 = (int *)0x0;
            }
            else {
              piVar39 = *(int **)((iVar26 + 0x5f) * 4 + DAT_83574a08);
            }
            func_0x8223a178((double)local_380,piVar39[0x1bb9]);
            uVar12 = (ulonglong)local_378;
            uVar35 = (**(code **)(*piVar39 + 0x17c))(piVar39);
            *(uint *)(piVar39[0x1bb9] + 0x56c) = (uint)(uVar12 != uVar35);
            FUN_82efcac0(piVar39 + 0x1d14,&local_390,0x50);
            piVar39[0x1d28] = (int)(float)dVar45;
            piVar39[0x1d29] = -1;
            piVar39[0x1d2a] = 0;
            piVar39[0x1d2b] = 0;
          }
        }
        if (*(short *)((int)piVar5 + 0x563e) == -1) {
          func_0x82dbebf0(piVar5[0x154a],0xffffffffffffffff);
        }
      }
      else {
        local_2f0 = (float)dVar45;
        local_2e4 = (float)dVar45;
        piVar6[0xf57] = 0;
        local_300 = 0;
        local_2fc = 0;
        local_2f8 = 0;
        local_2f4 = 0xffffffff;
        local_2ec = 0;
        local_2e8 = 0;
        local_2e0 = 8;
        local_2dc = 1;
        local_2d8 = 0;
        local_2d4 = 0xffffffff;
        local_2d0 = 0;
        local_2cc = 0;
        local_2c8 = 0;
        local_2c4 = 0xffffffff;
        local_2c0 = 0xffffffff;
        local_2bc = 0xffffffff;
        local_2b8 = 0;
        local_2b4 = 0;
        iVar26 = func_0x82ba4bd8(param_4);
        FUN_82efcac0(&local_300,iVar26 + 0x3d0,0x50);
        iVar25 = (local_478 == 0 ^ 1) + 10;
        if (((piVar5[0xb25] != 0) || (piVar5[0xb26] != 0)) &&
           (iVar17 = func_0x82ba1240(param_4,&local_300,0xc), iVar17 != 0)) {
          iVar25 = 0xc;
        }
        local_2f4 = piVar6[0x199];
        local_2cc = 1;
        iVar17 = *(int *)(local_488 + 0x324);
        local_2f8 = iVar25;
        if ((iVar17 != 0) && (iVar17 - 1U < 8)) {
          if (iVar17 == 2) {
LAB_82d8f514:
            local_2f8 = 0xb;
          }
          else if (((iVar17 != 3) && (iVar17 != 4)) && ((iVar17 != 5 && (iVar17 != 6)))) {
            if ((iVar17 != 7) && (iVar17 != 1)) goto LAB_82d8f514;
            local_2f8 = 10;
          }
        }
        func_0x82c00b38(piVar6[0x1bb3],1);
        piVar6[0x1b20] = 1;
        piVar5[0x1b20] = 1;
        if (piVar5[0x1b0e] != 0) {
          local_1e0 = (float)dVar45;
          local_1f0 = 0;
          local_1d4 = (float)dVar45;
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
          func_0x82c64728(param_4,1,&local_1f0);
          func_0x82d885d8(param_4,1);
        }
        if (*(int *)(iVar26 + 0x4c4) != 0x10) {
          *(undefined4 *)(piVar6[0x1bb9] + 0x21c) = 1;
          func_0x8223d580(piVar6[0x1bb9],iVar26);
        }
        piVar6[0x1079] = 0;
        FUN_82efcac0(param_4 + 0x7450,&local_300,0x50);
        piVar6[0x1d28] = (int)(float)dVar45;
        piVar6[0x14b2] = 0;
        piVar6[0x1d29] = -1;
        piVar6[0xc98] = 0;
        piVar6[0xc8d] = 0;
        piVar6[0x1d2a] = 0;
        piVar6[0x1d2b] = 0;
        piVar6[0x14b1] = 0;
        piVar6[0xc9e] = 0;
        func_0x8223a178((double)*(float *)(iVar26 + 0xc40),iVar26);
        iVar25 = *(int *)(iVar26 + 0xc3c);
        *(undefined4 *)(iVar26 + 0xc44) = 1;
        piVar6[0x19a7] = 1;
        lVar31 = uVar9 + 0x563c;
        piVar6[0x19a3] = iVar25;
        lVar34 = uVar9 + 0x6c92;
        piVar5[0x1b24] = 1;
        lVar40 = 10;
        piVar6[0x1b24] = 1;
        piVar6[0xfa3] = 0;
        do {
          lVar31 = lVar31 + 2;
          lVar34 = lVar34 + 2;
          *(undefined2 *)lVar34 = *(undefined2 *)lVar31;
          lVar40 = lVar40 + -1;
        } while (lVar40 != 0);
        lVar40 = 10;
        lVar31 = param_4 + 0x563c;
        lVar34 = param_4 + 0x6c92;
        do {
          lVar31 = lVar31 + 2;
          lVar34 = lVar34 + 2;
          *(undefined2 *)lVar34 = *(undefined2 *)lVar31;
          lVar40 = lVar40 + -1;
        } while (lVar40 != 0);
        func_0x82c7a080(param_4,1,0);
      }
    }
  }
  else {
    if (piVar5[0xbe7] == 0) {
      piVar6[0xc90] = 0;
      piVar6[0xc92] = 0;
    }
    if (piVar5[0xbe5] != 0) {
      piVar6[0xc93] = 1;
    }
    piVar5[0xe4b] = (int)(float)dVar45;
    bVar1 = true;
    sVar27 = func_0x82c5d3e8(uVar9);
    if ((199 < sVar27) && (sVar27 < 0xfe)) {
      uVar12 = func_0x82ccfe38(iVar26,DAT_8357776c,piVar6[0x199]);
      uVar35 = 0;
      local_4c0 = uVar12;
      if (uVar12 != 0) {
        local_4c0._0_4_ = (uint)(uVar12 >> 0x20);
        local_4c0._4_4_ = (uint)uVar12;
        local_4c0 = CONCAT44((uVar29 & 0xf) << 8 |
                             (local_46c & 7) << 0xc | 0x10000 | local_4c0._0_4_ & 0xffff00ff,
                             local_4c0._4_4_) | 0x80;
        uVar35 = local_4c0;
      }
      func_0x82d8b320(uVar9,uVar35);
    }
  }
  if (((0 < piVar5[0xbd9]) && (!bVar1)) &&
     ((*(int *)(local_488 + 0x550) == 0 || (*(int *)(DAT_83574a08 + 0x2fc) == 0)))) {
    local_498 = CONCAT44(piVar5 + 0xbc1,local_498._4_4_);
    func_0x82bc2ba8(DAT_83574a08,0,&local_4a0);
  }
  iVar26 = DAT_8344ac48;
  local_4a0 = CONCAT44(0xffffffff,uVar29);
  local_498 = CONCAT44(1,local_1a0);
  if (((DAT_8344ac48 != 0) && (iVar25 = func_0x82b3ed60(DAT_8344ac48), iVar25 == 2)) &&
     (iVar25 = func_0x82b3ec68(piVar5[0x199]), iVar25 != 0)) {
    local_180 = 0xffffffff;
    local_178 = 1;
    local_188 = local_198;
    local_17c = uVar29;
    func_0x82b40fc0(iVar26,uVar9,local_190,2);
  }
  if (piVar5[0x3b8] != 0) {
    func_0x82b68a88(piVar5[0x3b8],local_4a0,local_498);
    *(undefined4 *)(piVar5[0x3b8] + 0x18) = 1;
  }
  if (local_478 == 0) {
    local_250 = piVar5 + 0xbc1;
    local_238 = (float)dVar45;
    local_22c = (float)dVar45;
    local_248 = 0;
    local_240 = 0;
    local_234 = 0;
    local_230 = 0;
    local_228 = 8;
    local_224 = 1;
    local_220 = 0;
    local_21c = 0xffffffff;
    local_218 = 0;
    local_214 = 0;
    local_210 = 0;
    local_20c = 0xffffffff;
    local_208 = 0xffffffff;
    local_204 = 0xffffffff;
    local_200 = 0;
    local_1fc = 0;
    local_24c = 0;
    local_244 = 0;
    local_23c = 0xffffffff;
    if (piVar5[0xe7d] != 0) {
      func_0x82df8598(piVar5[0xe7d],0,0,1,&local_250);
    }
    if (piVar6[0xe7d] != 0) {
      func_0x82df8598(piVar6[0xe7d],0,0,0,&local_250);
    }
  }
  if (piVar6[0xe7d] != 0) {
    local_2b0 = piVar5 + 0xbc1;
    local_298 = (float)dVar45;
    local_28c = (float)dVar45;
    local_2a8 = 0;
    local_2a0 = 0;
    local_294 = 0;
    local_290 = 0;
    local_288 = 8;
    local_284 = 1;
    local_280 = 0;
    local_27c = 0xffffffff;
    local_278 = 0;
    local_274 = 0;
    local_270 = 0;
    local_26c = 0xffffffff;
    local_268 = 0xffffffff;
    local_264 = 0xffffffff;
    local_260 = 0;
    local_25c = 0;
    local_2ac = 0;
    local_2a4 = 0;
    local_29c = 0xffffffff;
    if (in_stack_00000084 == 0) {
      uVar10 = 0xe;
    }
    else {
      if (in_stack_00000084 != 1) goto LAB_82d9040c;
      uVar10 = 0xf;
    }
    func_0x82df8598(piVar6[0xe7d],0,0,uVar10,&local_2b0);
  }
LAB_82d9040c:
  if (((piVar5[0xbda] != 0) || (piVar5[0xbf0] != 0)) &&
     ((iVar26 = func_0x82ba4bd8(param_4), iVar26 != 0 && (*(int *)(iVar26 + 0x598) != 0)))) {
    *(undefined4 *)(iVar26 + 0x598) = 0;
  }
LAB_82d90444:
  FUN_82efd200();
  FUN_82efc920();
  return;
}

