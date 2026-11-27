// rea decompile_all
// name: FUN_82dc4650
// address: 0x82dc4650
// body: available
// range: 0x82dc4650-0x82dc590f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82dc48bc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc48d0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc4abc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc4b20 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc4b90 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc4c10 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc4c74 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82dc590c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dc4650(undefined8 param_1,int param_2,ulonglong param_3,ulonglong param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  ulonglong uVar11;
  uint uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  longlong lVar15;
  double dVar16;
  uint local_580;
  int local_57c;
  uint local_578;
  uint local_570;
  undefined4 local_560 [42];
  undefined8 local_4b8;
  undefined4 local_4b0;
  undefined4 uStack_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined4 local_4a0;
  undefined4 local_49c;
  undefined4 local_498;
  undefined4 local_494;
  undefined4 local_490;
  undefined4 local_48c;
  undefined4 local_488;
  undefined4 local_484;
  undefined4 local_480;
  undefined4 local_47c;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  undefined4 local_46c;
  undefined4 local_468;
  undefined4 local_464;
  undefined4 local_460;
  undefined4 local_45c;
  undefined4 local_458;
  undefined4 local_454;
  undefined4 local_450;
  undefined4 local_44c;
  undefined4 local_448;
  undefined4 local_444;
  undefined4 local_440;
  undefined4 local_43c;
  undefined4 local_438;
  undefined4 local_434;
  undefined4 local_430;
  undefined4 local_42c;
  undefined4 local_428;
  undefined4 local_424;
  undefined4 local_420;
  undefined4 local_41c;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  undefined4 local_3f4;
  undefined4 local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e8;
  undefined4 local_3e4;
  undefined4 local_3e0;
  undefined4 local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined4 uStack_3bc;
  undefined4 local_3b8;
  undefined4 local_3b4;
  undefined4 local_3b0;
  undefined4 local_3ac;
  undefined4 local_3a8;
  undefined4 local_3a4;
  undefined4 local_3a0;
  undefined4 local_39c;
  undefined4 local_398;
  undefined4 local_394;
  undefined4 local_390;
  undefined4 local_38c;
  undefined4 local_388;
  undefined4 local_384;
  undefined4 local_380;
  undefined4 local_37c;
  undefined4 local_378;
  undefined4 local_374;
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
  undefined4 local_340;
  undefined4 local_33c;
  undefined4 local_338;
  undefined4 local_334;
  undefined4 local_330;
  undefined4 local_32c;
  undefined4 local_328;
  undefined4 local_324;
  undefined4 local_320;
  undefined4 local_31c;
  undefined4 local_318;
  undefined4 local_314;
  undefined4 local_310;
  undefined4 local_30c;
  undefined4 local_308;
  undefined4 local_304;
  undefined4 local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  undefined4 local_2f4;
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined4 local_2e4;
  undefined4 local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  undefined4 local_2d4;
  undefined4 local_290;
  undefined4 local_28c;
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
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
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
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  uint local_1a0;
  undefined4 local_190 [12];
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined1 auStack_f0 [240];
  
  puVar5 = (undefined4 *)FUN_82efc8d0();
  local_160 = 0;
  local_15c = 0;
  dVar16 = 0.0;
  local_150 = 0;
  local_144 = 0;
  local_158 = 0;
  local_154 = 0xffffffff;
  local_14c = 0;
  local_148 = 0;
  local_140 = 8;
  local_13c = 1;
  local_138 = 0;
  local_134 = 0xffffffff;
  local_130 = 0;
  local_12c = 0;
  local_128 = 0;
  local_124 = 0xffffffff;
  local_120 = 0xffffffff;
  local_11c = 0xffffffff;
  local_118 = 0;
  local_114 = 0;
  if ((param_4 & 0xffffffff) == 0) goto LAB_82dc58f0;
  iVar4 = (int)param_4;
  uVar2 = *(uint *)(iVar4 + 0x5c);
  uVar11 = (ulonglong)uVar2;
  local_1a0 = uVar2;
  if (((int)uVar2 < 0) || (4 < (int)uVar2)) goto LAB_82dc58f0;
  lVar15 = 0;
  iVar7 = -1;
  local_57c = 0;
  local_578 = *(uint *)(*(int *)(param_2 + 4) + 0x3898);
  uVar13 = (ulonglong)local_578;
  if (*(int *)(iVar4 + 0xb8) == 0) {
    if ((*(int *)(iVar4 + 100) != 0) || (bVar1 = false, *(int *)(iVar4 + 0x6c) != -1)) {
      bVar1 = true;
    }
    if ((1 < *(uint *)(iVar4 + 0x78)) && (bVar1)) {
      if (*(int *)(iVar4 + 100) == 0) {
        iVar6 = *(int *)(iVar4 + 0x6c);
        if (iVar6 == -1) goto LAB_82dc4784;
      }
      else {
        iVar6 = *(int *)(iVar4 + 0x68);
      }
      lVar15 = 1;
      local_57c = 1;
      iVar7 = iVar6;
    }
LAB_82dc4784:
    uVar14 = (ulonglong)DAT_8333a40c;
    if (-1 < (int)DAT_8333a40c) goto LAB_82dc479c;
  }
  else {
    uVar14 = 3;
    local_57c = 0;
LAB_82dc479c:
    local_578 = (uint)uVar14;
    uVar13 = uVar14;
  }
  uVar12 = *(uint *)(iVar4 + 0xd8);
  iVar6 = (**(code **)(**(int **)(param_2 + 4) + 0x17c))();
  if (((iVar6 != 0) && (-1 < (int)uVar12)) && ((int)uVar12 < 4)) {
    uVar12 = uVar12 ^ 1;
  }
  uVar3 = *(uint *)(param_2 + 4);
  uVar14 = (ulonglong)uVar3;
  if ((((*(int *)(uVar3 + 0x6c38) != 0) && (*(int *)(uVar3 + 0x6c60) != -1)) ||
      (((param_3 & 0xffffffff) != 0 &&
       ((*(int *)((int)param_3 + 0x6cc8) != 0 || (*(int *)((int)param_3 + 0x6ccc) != 0)))))) &&
     (DAT_83574a08 != 0)) {
    uVar14 = param_3;
  }
  if ((uVar14 & 0xffffffff) != 0) {
    iVar6 = (int)uVar14;
    if (*(int *)(iVar6 + 0x546c) != 0) {
      iVar4 = *(int *)(param_2 + 4);
      puVar5[4] = (float)dVar16;
      puVar5[7] = (float)dVar16;
      puVar5[2] = 0;
      puVar5[3] = 0xffffffff;
      puVar5[5] = 0;
      iVar4 = *(int *)(iVar4 + 0xf70);
      puVar5[6] = 0;
      puVar5[8] = 8;
      puVar5[9] = 1;
      puVar5[10] = 0;
      puVar5[0xb] = 0xffffffff;
      puVar5[0xc] = 0;
      puVar5[0xd] = 0;
      puVar5[0xe] = 0;
      puVar5[0xf] = 0xffffffff;
      puVar5[0x10] = 0xffffffff;
      puVar5[0x11] = 0xffffffff;
      puVar5[0x12] = 0;
      puVar5[0x13] = 0;
      puVar5[1] = 2;
      if (iVar4 != 1) {
        *puVar5 = 0xa28;
        FUN_82efc920(puVar5);
        return;
      }
      *puVar5 = 0xa29;
      FUN_82efc920(puVar5);
      return;
    }
    if (((*(int *)(iVar6 + 0x53a4) != 0) && (2 < *(int *)(iVar6 + 0x5398))) &&
       (*(int *)(iVar6 + 0x5398) < 5)) {
      if ((int)uVar13 < 2) {
        uVar13 = 2;
        local_578 = 2;
      }
      if (*(int *)(iVar6 + 0x53fc) != -1) {
        lVar15 = 1;
        local_57c = 1;
        iVar7 = *(int *)(iVar6 + 0x53fc);
      }
    }
  }
  local_580 = *(uint *)(iVar4 + 0x8c);
  uVar14 = (ulonglong)local_580;
  if (((int)local_580 < 0) || (2 < (int)local_580)) {
    uVar14 = 0;
    local_580 = 0;
  }
  if (*(int *)(iVar4 + 100) != 0) {
    if (*(int *)(*(int *)(param_2 + 4) + 0x30bc) == 0) {
      if (iVar7 == 0) goto LAB_82dc498c;
      if (iVar7 == 1) goto LAB_82dc4984;
    }
    else {
      uVar3 = *(uint *)(*(int *)(param_2 + 4) + 0x30b8);
      if (uVar3 == 0) {
LAB_82dc498c:
        uVar14 = 0;
      }
      else if (uVar3 == 1) {
LAB_82dc4984:
        uVar14 = 1;
      }
      else {
        if (2 < uVar3) goto LAB_82dc4994;
        uVar14 = 2;
      }
      local_580 = (uint)uVar14;
    }
  }
LAB_82dc4994:
  iVar7 = func_0x82efa278(*(undefined4 *)(iVar4 + 0x54));
  local_570 = (uint)(iVar7 != 0);
  iVar7 = (**(code **)(**(int **)(param_2 + 4) + 0x180))();
  if (iVar7 == 0) {
    bVar1 = *(int *)(iVar4 + 0x70) == 6;
  }
  else {
    bVar1 = *(int *)(iVar4 + 0x70) == 5;
  }
  if (*(int *)(iVar4 + 100) != 0) {
    if ((param_3 & 0xffffffff) == 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = entry(param_3,param_4);
    }
    uVar9 = (ulonglong)*(uint *)(*(int *)(param_2 + 4) + 0x5638);
    if (uVar9 < 0x42303601) {
      if ((uVar9 == 0x42303600) || (uVar9 - 0x42303400 == 0)) {
        if (uVar14 == 0) {
LAB_82dc4ac0:
          puVar5[4] = (float)dVar16;
          puVar5[7] = (float)dVar16;
          puVar5[1] = 2;
          *puVar5 = 0xa5a;
          puVar5[2] = 0;
          puVar5[3] = 0xffffffff;
          puVar5[5] = 0;
          puVar5[6] = 0;
          puVar5[8] = 8;
          puVar5[9] = 1;
          puVar5[10] = 0;
          puVar5[0xb] = 0xffffffff;
          puVar5[0xc] = 0;
          puVar5[0xd] = 0;
          puVar5[0xe] = 0;
          puVar5[0xf] = 0xffffffff;
          puVar5[0x10] = 0xffffffff;
          puVar5[0x11] = 0xffffffff;
          puVar5[0x12] = 0;
          puVar5[0x13] = 0;
          FUN_82efc920(puVar5);
          return;
        }
        if (uVar14 == 1) {
          puVar5[4] = (float)dVar16;
          puVar5[7] = (float)dVar16;
          puVar5[1] = 2;
          *puVar5 = 0xa5b;
          puVar5[2] = 0;
          puVar5[3] = 0xffffffff;
          puVar5[5] = 0;
          puVar5[6] = 0;
          puVar5[8] = 8;
          puVar5[9] = 1;
          puVar5[10] = 0;
          puVar5[0xb] = 0xffffffff;
          puVar5[0xc] = 0;
          puVar5[0xd] = 0;
          puVar5[0xe] = 0;
          puVar5[0xf] = 0xffffffff;
          puVar5[0x10] = 0xffffffff;
          puVar5[0x11] = 0xffffffff;
          puVar5[0x12] = 0;
          puVar5[0x13] = 0;
          FUN_82efc920(puVar5);
          return;
        }
      }
      else if ((uVar9 - 0x42303400 & 0xffffffff) == 0x100) {
        if ((iVar7 != 0) && (*(short *)(iVar7 + 8) == 0x202)) {
          if (uVar14 == 0) goto LAB_82dc4ac0;
          if (uVar14 == 1) {
            puVar5[4] = (float)dVar16;
            puVar5[7] = (float)dVar16;
            puVar5[1] = 2;
            *puVar5 = 0xa5b;
            puVar5[2] = 0;
            puVar5[3] = 0xffffffff;
            puVar5[5] = 0;
            puVar5[6] = 0;
            puVar5[8] = 8;
            puVar5[9] = 1;
            puVar5[10] = 0;
            puVar5[0xb] = 0xffffffff;
            puVar5[0xc] = 0;
            puVar5[0xd] = 0;
            puVar5[0xe] = 0;
            puVar5[0xf] = 0xffffffff;
            puVar5[0x10] = 0xffffffff;
            puVar5[0x11] = 0xffffffff;
            puVar5[0x12] = 0;
            puVar5[0x13] = 0;
            FUN_82efc920(puVar5);
            return;
          }
        }
        goto LAB_82dc4ba4;
      }
    }
    else if (uVar9 == 0x42303700) {
LAB_82dc4ba4:
      if (uVar14 == 0) {
        puVar5[4] = (float)dVar16;
        puVar5[7] = (float)dVar16;
        puVar5[1] = 2;
        *puVar5 = 0xa64;
        puVar5[2] = 0;
        puVar5[3] = 0xffffffff;
        puVar5[5] = 0;
        puVar5[6] = 0;
        puVar5[8] = 8;
        puVar5[9] = 1;
        puVar5[10] = 0;
        puVar5[0xb] = 0xffffffff;
        puVar5[0xc] = 0;
        puVar5[0xd] = 0;
        puVar5[0xe] = 0;
        puVar5[0xf] = 0xffffffff;
        puVar5[0x10] = 0xffffffff;
        puVar5[0x11] = 0xffffffff;
        puVar5[0x12] = 0;
        puVar5[0x13] = 0;
        FUN_82efc920(puVar5);
        return;
      }
      if (uVar14 == 1) {
        puVar5[4] = (float)dVar16;
        puVar5[7] = (float)dVar16;
        puVar5[1] = 2;
        *puVar5 = 0xa65;
        puVar5[2] = 0;
        puVar5[3] = 0xffffffff;
        puVar5[5] = 0;
        puVar5[6] = 0;
        puVar5[8] = 8;
        puVar5[9] = 1;
        puVar5[10] = 0;
        puVar5[0xb] = 0xffffffff;
        puVar5[0xc] = 0;
        puVar5[0xd] = 0;
        puVar5[0xe] = 0;
        puVar5[0xf] = 0xffffffff;
        puVar5[0x10] = 0xffffffff;
        puVar5[0x11] = 0xffffffff;
        puVar5[0x12] = 0;
        puVar5[0x13] = 0;
        FUN_82efc920(puVar5);
        return;
      }
    }
  }
  if (*(int *)(iVar4 + 0xdc) == 0) {
    local_560[0xc] = 0xffffffff;
    local_560[0xd] = 0xffffffff;
    local_560[0xe] = 0xffffffff;
    local_560[0xf] = 0xffffffff;
    if (uVar12 == 3) {
      local_560[0] = 0xffffffff;
      local_560[1] = 0xffffffff;
      local_560[10] = 0x852;
      local_560[2] = 0x851;
      local_560[3] = 0x8b5;
      local_560[6] = 0x850;
      local_560[7] = 0x8b4;
      local_560[0xb] = 0x8b6;
      local_4b8._0_4_ = 0x85b;
      local_560[0x1e] = 0x857;
      local_4a8 = 0x85b;
      local_498 = 0x85b;
      local_560[4] = 0xffffffff;
      local_560[5] = 0xffffffff;
      local_560[8] = 0xffffffff;
      local_560[9] = 0xffffffff;
      local_560[0x10] = 0xffffffff;
      local_560[0x11] = 0xffffffff;
      local_560[0x12] = 0xffffffff;
      local_560[0x13] = 0xffffffff;
      local_560[0x14] = 0xffffffff;
      local_560[0x15] = 0xffffffff;
      local_560[0x16] = 0x856;
      local_560[0x17] = 0x8ba;
      local_560[0x18] = 0xffffffff;
      local_560[0x19] = 0xffffffff;
      local_560[0x1a] = 0x855;
      local_560[0x1b] = 0x8b9;
      local_560[0x1c] = 0xffffffff;
      local_560[0x1d] = 0xffffffff;
      local_560[0x1f] = 0x8bb;
      local_560[0x20] = 0xffffffff;
      local_560[0x21] = 0xffffffff;
      local_560[0x22] = 0xffffffff;
      local_560[0x23] = 0xffffffff;
      local_560[0x24] = 0xffffffff;
      local_560[0x25] = 0xffffffff;
      local_560[0x26] = 0xffffffff;
      local_560[0x27] = 0xffffffff;
      local_560[0x28] = 0xffffffff;
      local_4b8._4_4_ = 0x8bf;
      local_4b0 = 0xffffffff;
      uStack_4ac = 0xffffffff;
      local_4a4 = 0x8bf;
      local_4a0 = 0xffffffff;
      local_49c = 0xffffffff;
      local_494 = 0x8bf;
      local_490 = 0xffffffff;
      local_48c = 0xffffffff;
      local_488 = 0xffffffff;
      local_484 = 0xffffffff;
      local_480 = 0xffffffff;
      local_47c = 0xffffffff;
      local_478 = 0xffffffff;
      local_474 = 0xffffffff;
      local_470 = 0xffffffff;
      local_46c = 0xffffffff;
      local_468 = 0x97d;
      local_464 = 0x97d;
      local_460 = 0xffffffff;
      local_458 = 0x97d;
      local_454 = 0x97d;
      local_448 = 0x97d;
      local_444 = 0x97d;
      local_45c = 0xffffffff;
      local_450 = 0xffffffff;
      local_44c = 0xffffffff;
      uVar14 = lVar15 * 3 + uVar14;
      local_440 = 0xffffffff;
      local_43c = 0xffffffff;
      local_438 = 0xffffffff;
      local_434 = 0xffffffff;
      local_430 = 0xffffffff;
      local_42c = 0xffffffff;
      local_428 = 0xffffffff;
      local_424 = 0xffffffff;
      local_420 = 0xffffffff;
      local_41c = 0xffffffff;
      local_418 = 0xffffffff;
      local_414 = 0xffffffff;
      local_410 = 0xffffffff;
      local_40c = 0xffffffff;
      local_408 = 0xffffffff;
      local_404 = 0xffffffff;
      local_400 = 0xffffffff;
      local_3fc = 0xffffffff;
      local_3f8 = 0xffffffff;
      local_3f4 = 0xffffffff;
      local_3f0 = 0xffffffff;
      local_3ec = 0xffffffff;
      local_3e8 = 0xffffffff;
      local_3e4 = 0xffffffff;
      local_3e0 = 0xffffffff;
      local_3dc = 0xffffffff;
      local_3d8 = 0xffffffff;
      local_3d4 = 0xffffffff;
      local_3d0 = 0xffffffff;
      local_3c8 = 0xffffffff;
      local_3c4 = 0xffffffff;
      local_3c0 = 0xffffffff;
      uStack_3bc = 0xffffffff;
      local_3b8 = 0xffffffff;
      local_3b4 = 0xffffffff;
      local_3b0 = 0xffffffff;
      local_3ac = 0xffffffff;
      local_3a8 = 0xffffffff;
      local_3a4 = 0xffffffff;
      local_3a0 = 0xffffffff;
      local_39c = 0xffffffff;
      local_398 = 0xffffffff;
      local_394 = 0xffffffff;
      local_390 = 0xffffffff;
      local_38c = 0xffffffff;
      local_388 = 0xffffffff;
      local_384 = 0xffffffff;
      uVar8 = *(undefined4 *)
               ((int)local_560 +
               (int)(((uVar14 + (uVar14 & 0x3fffffff) * 4 + uVar11 & 0x3fffffff) * 4 + uVar13 &
                     0xffffffff) << 2));
    }
    else if (uVar12 == 2) {
      local_560[0] = 0xffffffff;
      local_560[1] = 0xffffffff;
      local_560[2] = 0x860;
      local_560[6] = 0x85f;
      local_560[7] = 0x8c3;
      local_560[10] = 0x861;
      local_560[0xb] = 0x8c5;
      local_560[3] = 0x8c4;
      local_560[0x16] = 0x865;
      local_560[0x17] = 0x8c9;
      local_560[4] = 0xffffffff;
      local_560[5] = 0xffffffff;
      local_560[8] = 0xffffffff;
      local_560[9] = 0xffffffff;
      local_560[0x10] = 0xffffffff;
      local_560[0x11] = 0xffffffff;
      local_560[0x12] = 0xffffffff;
      local_560[0x13] = 0xffffffff;
      local_560[0x14] = 0xffffffff;
      local_560[0x15] = 0xffffffff;
      local_560[0x18] = 0xffffffff;
      local_560[0x19] = 0xffffffff;
      local_560[0x1a] = 0x864;
      local_560[0x1b] = 0x8c8;
      local_560[0x1c] = 0xffffffff;
      local_560[0x1d] = 0xffffffff;
      local_560[0x1e] = 0x866;
      local_560[0x1f] = 0x8ca;
      local_560[0x20] = 0xffffffff;
      local_560[0x21] = 0xffffffff;
      local_560[0x22] = 0xffffffff;
      local_560[0x23] = 0xffffffff;
      local_560[0x24] = 0xffffffff;
      local_560[0x25] = 0xffffffff;
      local_560[0x26] = 0xffffffff;
      local_560[0x27] = 0xffffffff;
      local_560[0x28] = 0xffffffff;
      local_4b8._0_4_ = 0x86a;
      local_4b8._4_4_ = 0x8ce;
      local_4b0 = 0xffffffff;
      uStack_4ac = 0xffffffff;
      local_4a8 = 0x869;
      local_4a4 = 0x8cd;
      local_4a0 = 0xffffffff;
      local_49c = 0xffffffff;
      local_498 = 0x86b;
      local_494 = 0x8cf;
      local_490 = 0xffffffff;
      local_48c = 0xffffffff;
      local_488 = 0xffffffff;
      local_484 = 0xffffffff;
      local_480 = 0xffffffff;
      local_47c = 0xffffffff;
      local_478 = 0xffffffff;
      local_474 = 0xffffffff;
      local_464 = 0x9e6;
      local_454 = 0x9e6;
      local_444 = 0x9e6;
      local_468 = 0x98c;
      local_458 = 0x98c;
      local_448 = 0x98c;
      local_470 = 0xffffffff;
      uVar14 = lVar15 * 3 + uVar14;
      local_46c = 0xffffffff;
      local_460 = 0xffffffff;
      local_45c = 0xffffffff;
      local_450 = 0xffffffff;
      local_44c = 0xffffffff;
      local_440 = 0xffffffff;
      local_43c = 0xffffffff;
      local_438 = 0xffffffff;
      local_434 = 0xffffffff;
      local_430 = 0xffffffff;
      local_42c = 0xffffffff;
      local_428 = 0xffffffff;
      local_424 = 0xffffffff;
      local_420 = 0xffffffff;
      local_41c = 0xffffffff;
      local_418 = 0xffffffff;
      local_414 = 0xffffffff;
      local_410 = 0xffffffff;
      local_40c = 0xffffffff;
      local_408 = 0xffffffff;
      local_404 = 0xffffffff;
      local_400 = 0xffffffff;
      local_3fc = 0xffffffff;
      local_3f8 = 0xffffffff;
      local_3f4 = 0xffffffff;
      local_3f0 = 0xffffffff;
      local_3ec = 0xffffffff;
      local_3e8 = 0xffffffff;
      local_3e4 = 0xffffffff;
      local_3e0 = 0xffffffff;
      local_3dc = 0xffffffff;
      local_3d8 = 0xffffffff;
      local_3d4 = 0xffffffff;
      local_3d0 = 0xffffffff;
      local_3c8 = 0xffffffff;
      local_3c4 = 0xffffffff;
      local_3c0 = 0xffffffff;
      uStack_3bc = 0xffffffff;
      local_3b8 = 0xffffffff;
      local_3b4 = 0xffffffff;
      local_3b0 = 0xffffffff;
      local_3ac = 0xffffffff;
      local_3a8 = 0xffffffff;
      local_3a4 = 0xffffffff;
      local_3a0 = 0xffffffff;
      local_39c = 0xffffffff;
      local_398 = 0xffffffff;
      local_394 = 0xffffffff;
      local_390 = 0xffffffff;
      local_38c = 0xffffffff;
      local_388 = 0xffffffff;
      local_384 = 0xffffffff;
      uVar8 = *(undefined4 *)
               ((int)local_560 +
               (int)(((uVar14 + (uVar14 & 0x3fffffff) * 4 + uVar11 & 0x3fffffff) * 4 + uVar13 &
                     0xffffffff) << 2));
    }
    else {
      if ((int)uVar14 == 2) {
        local_560[0x10] = 0xffffffff;
        local_560[0x11] = 0xffffffff;
        local_560[0] = 0x7db;
        local_560[1] = 0x80d;
        local_560[2] = 0x849;
        local_560[3] = 0x8ad;
        local_560[4] = 0x7da;
        local_560[5] = 0x80c;
        local_560[6] = 0x848;
        local_560[9] = 0x80e;
        local_560[7] = 0x8ac;
        local_560[8] = 0x7dc;
        local_560[10] = 0x84a;
        local_560[0xb] = 0x8ae;
        local_560[0x14] = 0x7df;
        local_560[0x15] = 0x811;
        local_560[0x16] = 0x84d;
        local_560[0x17] = 0x8b1;
        local_560[0x1a] = 0x84c;
        local_560[0x18] = 0x7de;
        local_560[0x19] = 0x810;
        local_560[0x1b] = 0x8b0;
        local_560[0x1c] = 0x7e0;
        local_560[0x1d] = 0x812;
        local_560[0x1e] = 0x84e;
        local_560[0x1f] = 0x8b2;
        local_560[0x28] = 0x907;
        local_4b8._4_4_ = 0x9cf;
        local_560[0x12] = 0xffffffff;
        local_560[0x13] = 0xffffffff;
        local_560[0x20] = 0xffffffff;
        local_560[0x21] = 0xffffffff;
        local_560[0x22] = 0xffffffff;
        local_560[0x23] = 0xffffffff;
        local_560[0x24] = 0xffffffff;
        local_560[0x25] = 0xffffffff;
        local_560[0x26] = 0xffffffff;
        local_560[0x27] = 0xffffffff;
        local_4b8._0_4_ = 0x975;
        local_4b0 = 0x906;
        uStack_4ac = 0x938;
        local_4a8 = 0x974;
        local_4a4 = 0x9ce;
        local_4a0 = 0x908;
        local_498 = 0x976;
        local_49c = 0x93a;
        local_494 = 0x9d0;
        local_460 = 0x90a;
        local_458 = 0x978;
        local_490 = 0xffffffff;
        local_464 = 0x9d3;
        local_45c = 0x93c;
        local_454 = 0x9d2;
        local_48c = 0xffffffff;
        local_488 = 0xffffffff;
        local_484 = 0xffffffff;
        local_474 = 0xffffffff;
        local_470 = 0x90b;
        local_450 = 0x90c;
        local_44c = 0x93e;
        local_430 = 0xffffffff;
        local_46c = 0x93d;
        local_468 = 0x979;
        local_428 = 0xffffffff;
        local_480 = 0xffffffff;
        local_47c = 0xffffffff;
        local_478 = 0xffffffff;
        local_448 = 0x97a;
        local_444 = 0x9d4;
        local_440 = 0xffffffff;
        local_43c = 0xffffffff;
        local_438 = 0xffffffff;
        local_434 = 0xffffffff;
        local_42c = 0xffffffff;
        local_424 = 0xffffffff;
        uVar8 = *(undefined4 *)
                 ((int)local_560 +
                 (int)((((lVar15 * 2 + (ulonglong)bVar1) * 5 + uVar11 & 0x3fffffff) * 4 + uVar13 &
                       0xffffffff) << 2));
      }
      else {
        local_560[0x28] = 0;
        local_560[0x20] = 0xffffffff;
        local_560[0x21] = 0xffffffff;
        local_560[2] = 0x835;
        local_560[3] = 0x899;
        local_560[7] = 0x898;
        local_560[6] = 0x834;
        local_560[10] = 0x836;
        local_560[0x12] = 0x837;
        local_560[0xb] = 0x89a;
        local_560[0x13] = 0x89b;
        local_560[0x17] = 0x8a3;
        local_560[0x16] = 0x83f;
        local_560[0x1a] = 0x83e;
        local_560[0x1b] = 0x8a2;
        local_560[0x22] = 0xffffffff;
        local_560[0x1e] = 0x840;
        local_560[0] = 0x7d1;
        local_560[1] = 0x803;
        local_560[4] = 2000;
        local_560[5] = 0x802;
        local_560[8] = 0x7d2;
        local_560[9] = 0x804;
        local_560[0x10] = 0x7d3;
        local_560[0x11] = 0x805;
        local_560[0x14] = 0x7d6;
        local_560[0x15] = 0x808;
        local_560[0x18] = 0x7d5;
        local_560[0x19] = 0x807;
        local_560[0x1c] = 0x7d7;
        local_560[0x1d] = 0x809;
        local_560[0x23] = 0xffffffff;
        local_560[0x24] = 0x7d8;
        local_560[0x1f] = 0x8a4;
        puVar10 = &local_4b8;
        local_560[0x25] = 0x80a;
        local_560[0x26] = 0x841;
        lVar15 = 8;
        local_560[0x27] = 0x8a5;
        local_560[0x29] = 0;
        local_4b8._0_4_ = 0;
        local_4b8._4_4_ = 0;
        do {
          puVar10 = puVar10 + 1;
          *puVar10 = 0;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
        local_470 = 0x7d1;
        local_46c = 0x803;
        local_468 = 0x83a;
        local_460 = 2000;
        local_45c = 0x802;
        local_458 = 0x839;
        local_454 = 0x89d;
        local_450 = 0x7d2;
        local_44c = 0x804;
        local_448 = 0x83b;
        local_444 = 0x89f;
        local_3d0 = 0;
        local_464 = 0xffffffff;
        local_440 = 0xffffffff;
        local_43c = 0xffffffff;
        local_438 = 0xffffffff;
        local_434 = 0xffffffff;
        puVar10 = (undefined8 *)&local_3c8;
        local_430 = 0x7d3;
        local_42c = 0x805;
        lVar15 = 8;
        local_428 = 0x83c;
        local_424 = 0x8a0;
        local_420 = 0x7d6;
        local_41c = 0x808;
        local_418 = 0x844;
        local_414 = 0x8a8;
        local_410 = 0x7d5;
        local_40c = 0x807;
        local_408 = 0x843;
        local_404 = 0x8a7;
        local_400 = 0x7d7;
        local_3fc = 0x809;
        local_3f8 = 0x845;
        local_3f4 = 0x8a9;
        local_3f0 = 0xffffffff;
        local_3ec = 0xffffffff;
        local_3e8 = 0xffffffff;
        local_3e4 = 0xffffffff;
        local_3e0 = 0x7d8;
        local_3dc = 0x80a;
        local_3d8 = 0x846;
        local_3d4 = 0x8aa;
        local_3cc = 0;
        local_3c8 = 0;
        local_3c4 = 0;
        do {
          puVar10 = puVar10 + 1;
          *puVar10 = 0;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
        local_350 = 0xffffffff;
        local_34c = 0xffffffff;
        local_378 = 0x961;
        local_380 = 0x8fd;
        local_368 = 0x960;
        local_358 = 0x962;
        local_338 = 0x963;
        local_30c = 0x935;
        local_310 = 0x903;
        local_304 = 0x9cb;
        local_37c = 0x92f;
        local_328 = 0x96b;
        local_318 = 0x96a;
        local_110 = 0x9cb;
        local_108 = 0x935;
        local_100 = 0x903;
        puVar10 = (undefined8 *)&local_2d8;
        local_348 = 0xffffffff;
        local_344 = 0xffffffff;
        local_374 = 0x9c5;
        local_370 = 0x8fc;
        local_36c = 0x92e;
        local_364 = 0x9c4;
        local_360 = 0x8fe;
        local_35c = 0x930;
        local_354 = 0x9c6;
        local_340 = 0x8ff;
        local_33c = 0x931;
        local_334 = 0x9c7;
        local_330 = 0x902;
        local_32c = 0x934;
        local_324 = 0x9ca;
        local_320 = 0x901;
        local_31c = 0x933;
        local_314 = 0x9c9;
        local_300 = 0xffffffff;
        local_2fc = 0xffffffff;
        lVar15 = 8;
        local_2f8 = 0xffffffff;
        local_308 = 0x96c;
        local_2f4 = 0xffffffff;
        local_2f0 = 0x904;
        local_2ec = 0x936;
        local_2e8 = 0x96d;
        local_2e4 = 0x9cc;
        local_2e0 = 0;
        local_2dc = 0;
        local_2d8 = 0;
        local_2d4 = 0;
        do {
          puVar10 = puVar10 + 1;
          *puVar10 = 0;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
        local_27c = 0x92e;
        local_1f4 = 0x9cc;
        local_280 = 0x8fc;
        local_28c = 0x92f;
        local_288 = 0x966;
        lVar15 = 8;
        local_238 = 0x970;
        local_284 = 0x9c5;
        local_290 = 0x8fd;
        local_274 = 0x9c4;
        local_270 = 0x8fe;
        puVar10 = (undefined8 *)&local_1e8;
        local_278 = 0x965;
        local_26c = 0x930;
        local_268 = 0x967;
        local_264 = 0x9c6;
        local_260 = 0xffffffff;
        local_25c = 0xffffffff;
        local_258 = 0xffffffff;
        local_254 = 0xffffffff;
        local_250 = 0x8ff;
        local_24c = 0x931;
        local_248 = 0x968;
        local_244 = 0x9c7;
        local_240 = 0x902;
        local_23c = 0x934;
        local_234 = 0x9ca;
        local_230 = 0x901;
        local_22c = 0x933;
        local_224 = 0x9c9;
        local_220 = 0x903;
        local_228 = 0x96f;
        local_21c = 0x935;
        local_218 = 0x971;
        local_214 = 0x9cb;
        local_210 = 0xffffffff;
        local_20c = 0xffffffff;
        local_208 = 0xffffffff;
        local_204 = 0xffffffff;
        local_200 = 0x904;
        local_1fc = 0x936;
        local_1f8 = 0x972;
        local_1f0 = 0;
        local_1ec = 0;
        local_1e8 = 0;
        local_1e4 = 0;
        do {
          puVar10 = puVar10 + 1;
          *puVar10 = 0;
          lVar15 = lVar15 + -1;
        } while (lVar15 != 0);
        uVar8 = local_560[(((local_57c * 2 + local_570) * 3 + local_580) * 5 + local_1a0) * 4 +
                          local_578];
      }
      local_434 = 0xffffffff;
      local_438 = 0xffffffff;
      local_43c = 0xffffffff;
      local_440 = 0xffffffff;
      local_560[0x23] = 0xffffffff;
      local_560[0x22] = 0xffffffff;
      local_560[0x21] = 0xffffffff;
      local_560[0x20] = 0xffffffff;
    }
  }
  else if ((int)uVar14 == 2) {
    local_190[0] = 0xa96;
    local_190[1] = 0xa96;
    local_190[3] = 0xa96;
    local_190[4] = 0xa96;
    local_190[5] = 0xa96;
    local_190[8] = 0xa96;
    local_190[9] = 0xa96;
    local_190[2] = 0xa98;
    local_190[6] = 0xa9b;
    local_190[7] = 0xa9d;
    uVar8 = *(undefined4 *)
             ((int)local_190 + (int)(((ulonglong)bVar1 * 5 + uVar11 & 0xffffffff) << 2));
  }
  else {
    local_190[0] = 0xa8d;
    local_190[3] = 0xa8d;
    local_190[1] = 0xa8c;
    local_190[2] = 0xa8e;
    local_190[4] = 0xa8f;
    uVar8 = local_190[uVar2];
  }
  func_0x82b7fe00(auStack_f0,&local_160,uVar8);
LAB_82dc58f0:
  FUN_82efcac0(puVar5,&local_160,0x50);
  FUN_82efc920(puVar5);
  return;
}

