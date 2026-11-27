// rea decompile_all
// name: FUN_82e3f560
// address: 0x82e3f560
// body: available
// range: 0x82e3f560-0x82e405cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e405cc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e3f560(undefined8 param_1,int param_2,ulonglong param_3,ulonglong param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar7;
  int iVar8;
  longlong lVar6;
  int iVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  uint uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  longlong lVar17;
  int local_560;
  int local_55c;
  uint local_558;
  uint local_554;
  undefined4 local_550 [42];
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined4 local_4a0;
  undefined4 uStack_49c;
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
  undefined4 local_3b8;
  undefined4 local_3b4;
  undefined4 local_3b0;
  undefined4 uStack_3ac;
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
  undefined4 local_2d0;
  undefined4 local_2c8;
  undefined4 local_2c4;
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
  undefined4 local_1e0;
  undefined4 local_1d8;
  undefined4 local_1d4;
  uint local_190;
  undefined8 *local_18c;
  undefined8 local_188;
  undefined8 local_180;
  undefined8 local_178;
  undefined4 local_170 [20];
  undefined4 local_120 [30];
  undefined8 local_a8;
  
  puVar7 = (undefined4 *)FUN_82efc8d0();
  *puVar7 = 0;
  puVar7[1] = 0;
  puVar7[4] = 0;
  puVar7[7] = 0;
  puVar7[2] = 0;
  puVar7[3] = 0xffffffff;
  puVar7[5] = 0;
  puVar7[6] = 0;
  puVar7[8] = 8;
  puVar7[9] = 1;
  puVar7[10] = 0;
  puVar7[0xb] = 0xffffffff;
  puVar7[0xc] = 0;
  puVar7[0xd] = 0;
  puVar7[0xe] = 0;
  puVar7[0xf] = 0xffffffff;
  puVar7[0x10] = 0xffffffff;
  puVar7[0x11] = 0xffffffff;
  puVar7[0x12] = 0;
  puVar7[0x13] = 0;
  if ((param_4 & 0xffffffff) == 0) goto LAB_82e405c4;
  iVar4 = (int)param_4;
  uVar2 = *(uint *)(iVar4 + 0x5c);
  uVar13 = (ulonglong)uVar2;
  local_190 = uVar2;
  if (((int)uVar2 < 0) || (4 < (int)uVar2)) goto LAB_82e405c4;
  lVar17 = 0;
  iVar9 = -1;
  local_55c = 0;
  local_558 = *(uint *)(*(int *)(param_2 + 4) + 0x3898);
  uVar15 = (ulonglong)local_558;
  if (*(int *)(iVar4 + 0xb8) == 0) {
    if ((*(int *)(iVar4 + 100) != 0) || (bVar1 = false, *(int *)(iVar4 + 0x6c) != -1)) {
      bVar1 = true;
    }
    if ((1 < *(uint *)(iVar4 + 0x78)) && (bVar1)) {
      if (*(int *)(iVar4 + 100) == 0) {
        iVar8 = *(int *)(iVar4 + 0x6c);
        if (iVar8 == -1) goto LAB_82e3f698;
      }
      else {
        iVar8 = *(int *)(iVar4 + 0x68);
      }
      lVar17 = 1;
      local_55c = 1;
      iVar9 = iVar8;
    }
LAB_82e3f698:
    uVar16 = (ulonglong)DAT_8333a40c;
    if (-1 < (int)DAT_8333a40c) goto LAB_82e3f6b0;
  }
  else {
    uVar16 = 3;
    local_55c = 0;
LAB_82e3f6b0:
    local_558 = (uint)uVar16;
    uVar15 = uVar16;
  }
  uVar14 = *(uint *)(iVar4 + 0xd8);
  iVar8 = (**(code **)(**(int **)(param_2 + 4) + 0x17c))();
  if (((iVar8 != 0) && (-1 < (int)uVar14)) && ((int)uVar14 < 4)) {
    uVar14 = uVar14 ^ 1;
  }
  uVar3 = *(uint *)(param_2 + 4);
  uVar16 = (ulonglong)uVar3;
  iVar8 = (int)param_3;
  if ((((*(int *)(uVar3 + 0x6c38) != 0) && (*(int *)(uVar3 + 0x6c60) != -1)) ||
      (((param_3 & 0xffffffff) != 0 &&
       ((*(int *)(iVar8 + 0x6cc8) != 0 || (*(int *)(iVar8 + 0x6ccc) != 0)))))) &&
     (DAT_83574a08 != 0)) {
    uVar16 = param_3;
  }
  if ((uVar16 & 0xffffffff) == 0) {
LAB_82e3f820:
    if ((*(int *)(iVar4 + 0xdc) == 0) && ((int)uVar15 < 2)) goto LAB_82e405c4;
    uVar3 = *(uint *)(iVar4 + 0x8c);
    uVar16 = (ulonglong)uVar3;
    if (((int)uVar3 < 0) || (2 < (int)uVar3)) {
      uVar16 = 0;
    }
    lVar6 = func_0x82cf9f60(*(undefined4 *)(iVar4 + 0x74));
    uVar16 = -(ulonglong)(lVar6 == 0) & uVar16;
    local_560 = (int)uVar16;
    if (*(int *)(iVar4 + 100) != 0) {
      if (*(int *)(*(int *)(param_2 + 4) + 0x30bc) == 0) {
        if (iVar9 == 0) goto LAB_82e3f8b4;
        if (iVar9 == 1) goto LAB_82e3f8ac;
      }
      else {
        uVar3 = *(uint *)(*(int *)(param_2 + 4) + 0x30b8);
        if (uVar3 == 0) {
LAB_82e3f8b4:
          uVar16 = 0;
        }
        else if (uVar3 == 1) {
LAB_82e3f8ac:
          uVar16 = 1;
        }
        else {
          if (2 < uVar3) goto LAB_82e3f8bc;
          uVar16 = 2;
        }
        local_560 = (int)uVar16;
      }
    }
LAB_82e3f8bc:
    iVar9 = func_0x82efa278(*(undefined4 *)(iVar4 + 0x54));
    local_554 = (uint)(iVar9 != 0);
    iVar9 = (**(code **)(**(int **)(param_2 + 4) + 0x180))();
    if (iVar9 == 0) {
      bVar1 = *(int *)(iVar4 + 0x70) == 6;
    }
    else {
      bVar1 = *(int *)(iVar4 + 0x70) == 5;
    }
    if (*(int *)(iVar4 + 0xdc) != 0) {
      puVar10 = local_120;
      if ((int)uVar16 == 2) {
        local_170[0] = 0xa96;
        local_170[1] = 0xa96;
        local_170[3] = 0xa96;
        local_170[4] = 0xa96;
        local_170[5] = 0xa96;
        local_170[8] = 0xa96;
        local_170[9] = 0xa96;
        local_170[2] = 0xa98;
        local_170[6] = 0xa9b;
        local_170[7] = 0xa9d;
        uVar11 = *(undefined4 *)
                  ((int)local_170 + (int)(((ulonglong)bVar1 * 5 + uVar13 & 0xffffffff) << 2));
      }
      else {
        local_170[0] = 0xa8d;
        local_170[3] = 0xa8d;
        local_170[1] = 0xa8c;
        local_170[2] = 0xa8e;
        local_170[4] = 0xa8f;
        uVar11 = local_170[uVar2];
      }
      goto LAB_82e4058c;
    }
    local_550[0xc] = 0xffffffff;
    local_550[0xd] = 0xffffffff;
    local_550[0xe] = 0xffffffff;
    local_550[0xf] = 0xffffffff;
    if (uVar14 == 3) {
      local_550[0] = 0xffffffff;
      local_550[1] = 0xffffffff;
      local_550[10] = 0x852;
      local_550[2] = 0x851;
      local_550[3] = 0x8b5;
      local_550[6] = 0x850;
      local_550[7] = 0x8b4;
      local_550[0xb] = 0x8b6;
      local_4a8 = 0x85b;
      local_550[0x1e] = 0x857;
      local_498 = 0x85b;
      local_488 = 0x85b;
      local_550[4] = 0xffffffff;
      local_550[5] = 0xffffffff;
      local_550[8] = 0xffffffff;
      local_550[9] = 0xffffffff;
      local_550[0x10] = 0xffffffff;
      local_550[0x11] = 0xffffffff;
      local_550[0x12] = 0xffffffff;
      local_550[0x13] = 0xffffffff;
      local_550[0x14] = 0xffffffff;
      local_550[0x15] = 0xffffffff;
      local_550[0x16] = 0x856;
      local_550[0x17] = 0x8ba;
      local_550[0x18] = 0xffffffff;
      local_550[0x19] = 0xffffffff;
      local_550[0x1a] = 0x855;
      local_550[0x1b] = 0x8b9;
      local_550[0x1c] = 0xffffffff;
      local_550[0x1d] = 0xffffffff;
      local_550[0x1f] = 0x8bb;
      local_550[0x20] = 0xffffffff;
      local_550[0x21] = 0xffffffff;
      local_550[0x22] = 0xffffffff;
      local_550[0x23] = 0xffffffff;
      local_550[0x24] = 0xffffffff;
      local_550[0x25] = 0xffffffff;
      local_550[0x26] = 0xffffffff;
      local_550[0x27] = 0xffffffff;
      local_550[0x28] = 0xffffffff;
      local_4a4 = 0x8bf;
      local_4a0 = 0xffffffff;
      uStack_49c = 0xffffffff;
      local_494 = 0x8bf;
      local_490 = 0xffffffff;
      local_48c = 0xffffffff;
      local_484 = 0x8bf;
      local_480 = 0xffffffff;
      local_47c = 0xffffffff;
      local_478 = 0xffffffff;
      local_474 = 0xffffffff;
      local_470 = 0xffffffff;
      local_46c = 0xffffffff;
      local_468 = 0xffffffff;
      local_464 = 0xffffffff;
      local_460 = 0xffffffff;
      local_45c = 0xffffffff;
      local_458 = 0x97d;
      local_454 = 0x97d;
      local_450 = 0xffffffff;
      local_448 = 0x97d;
      local_444 = 0x97d;
      local_438 = 0x97d;
      local_434 = 0x97d;
      local_44c = 0xffffffff;
      puVar10 = local_120;
      local_440 = 0xffffffff;
      local_43c = 0xffffffff;
      uVar16 = lVar17 * 3 + uVar16;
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
      local_3cc = 0xffffffff;
      local_3c8 = 0xffffffff;
      local_3c4 = 0xffffffff;
      local_3c0 = 0xffffffff;
      local_3b8 = 0xffffffff;
      local_3b4 = 0xffffffff;
      local_3b0 = 0xffffffff;
      uStack_3ac = 0xffffffff;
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
      local_380 = 0xffffffff;
      local_37c = 0xffffffff;
      local_378 = 0xffffffff;
      local_374 = 0xffffffff;
      uVar11 = *(undefined4 *)
                ((int)local_550 +
                (int)(((uVar16 + (uVar16 & 0x3fffffff) * 4 + uVar13 & 0x3fffffff) * 4 + uVar15 &
                      0xffffffff) << 2));
      goto LAB_82e4058c;
    }
    if (uVar14 == 2) {
      local_550[0] = 0xffffffff;
      local_550[1] = 0xffffffff;
      local_550[2] = 0x860;
      local_550[6] = 0x85f;
      local_550[7] = 0x8c3;
      local_550[10] = 0x861;
      local_550[0xb] = 0x8c5;
      local_550[3] = 0x8c4;
      local_550[0x16] = 0x865;
      local_550[0x17] = 0x8c9;
      local_550[4] = 0xffffffff;
      local_550[5] = 0xffffffff;
      local_550[8] = 0xffffffff;
      local_550[9] = 0xffffffff;
      local_550[0x10] = 0xffffffff;
      local_550[0x11] = 0xffffffff;
      local_550[0x12] = 0xffffffff;
      local_550[0x13] = 0xffffffff;
      local_550[0x14] = 0xffffffff;
      local_550[0x15] = 0xffffffff;
      local_550[0x18] = 0xffffffff;
      local_550[0x19] = 0xffffffff;
      local_550[0x1a] = 0x864;
      local_550[0x1b] = 0x8c8;
      local_550[0x1c] = 0xffffffff;
      local_550[0x1d] = 0xffffffff;
      local_550[0x1e] = 0x866;
      local_550[0x1f] = 0x8ca;
      local_550[0x20] = 0xffffffff;
      local_550[0x21] = 0xffffffff;
      local_550[0x22] = 0xffffffff;
      local_550[0x23] = 0xffffffff;
      local_550[0x24] = 0xffffffff;
      local_550[0x25] = 0xffffffff;
      local_550[0x26] = 0xffffffff;
      local_550[0x27] = 0xffffffff;
      local_550[0x28] = 0xffffffff;
      local_4a8 = 0x86a;
      local_4a4 = 0x8ce;
      local_4a0 = 0xffffffff;
      uStack_49c = 0xffffffff;
      local_498 = 0x869;
      local_494 = 0x8cd;
      local_490 = 0xffffffff;
      local_48c = 0xffffffff;
      local_488 = 0x86b;
      local_484 = 0x8cf;
      local_480 = 0xffffffff;
      local_47c = 0xffffffff;
      local_478 = 0xffffffff;
      local_474 = 0xffffffff;
      local_470 = 0xffffffff;
      local_46c = 0xffffffff;
      local_468 = 0xffffffff;
      local_464 = 0xffffffff;
      local_454 = 0x9e6;
      local_444 = 0x9e6;
      local_434 = 0x9e6;
      local_458 = 0x98c;
      local_448 = 0x98c;
      puVar10 = local_120;
      local_438 = 0x98c;
      local_460 = 0xffffffff;
      uVar16 = lVar17 * 3 + uVar16;
      local_45c = 0xffffffff;
      local_450 = 0xffffffff;
      local_44c = 0xffffffff;
      local_440 = 0xffffffff;
      local_43c = 0xffffffff;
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
      local_3cc = 0xffffffff;
      local_3c8 = 0xffffffff;
      local_3c4 = 0xffffffff;
      local_3c0 = 0xffffffff;
      local_3b8 = 0xffffffff;
      local_3b4 = 0xffffffff;
      local_3b0 = 0xffffffff;
      uStack_3ac = 0xffffffff;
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
      local_380 = 0xffffffff;
      local_37c = 0xffffffff;
      local_378 = 0xffffffff;
      local_374 = 0xffffffff;
      uVar11 = *(undefined4 *)
                ((int)local_550 +
                (int)(((uVar16 + (uVar16 & 0x3fffffff) * 4 + uVar13 & 0x3fffffff) * 4 + uVar15 &
                      0xffffffff) << 2));
      goto LAB_82e4058c;
    }
    if ((int)uVar16 == 2) {
      local_550[0x10] = 0xffffffff;
      local_550[0x11] = 0xffffffff;
      local_550[0] = 0x7db;
      local_550[1] = 0x80d;
      local_550[2] = 0x849;
      local_550[3] = 0x8ad;
      local_550[4] = 0x7da;
      local_550[5] = 0x80c;
      local_550[6] = 0x848;
      local_550[9] = 0x80e;
      local_550[7] = 0x8ac;
      local_550[8] = 0x7dc;
      local_550[10] = 0x84a;
      local_550[0xb] = 0x8ae;
      local_550[0x14] = 0x7df;
      local_550[0x15] = 0x811;
      local_550[0x16] = 0x84d;
      local_550[0x17] = 0x8b1;
      local_550[0x1a] = 0x84c;
      local_550[0x18] = 0x7de;
      local_550[0x19] = 0x810;
      local_550[0x1b] = 0x8b0;
      local_550[0x1c] = 0x7e0;
      local_550[0x1d] = 0x812;
      local_550[0x1e] = 0x84e;
      local_550[0x1f] = 0x8b2;
      local_550[0x28] = 0x907;
      local_4a4 = 0x9cf;
      local_550[0x12] = 0xffffffff;
      local_550[0x13] = 0xffffffff;
      local_550[0x20] = 0xffffffff;
      local_550[0x21] = 0xffffffff;
      local_550[0x22] = 0xffffffff;
      local_550[0x23] = 0xffffffff;
      local_550[0x24] = 0xffffffff;
      local_550[0x25] = 0xffffffff;
      local_550[0x26] = 0xffffffff;
      local_550[0x27] = 0xffffffff;
      local_4a8 = 0x975;
      local_4a0 = 0x906;
      uStack_49c = 0x938;
      local_498 = 0x974;
      local_494 = 0x9ce;
      local_490 = 0x908;
      local_488 = 0x976;
      local_48c = 0x93a;
      local_484 = 0x9d0;
      local_454 = 0x9d3;
      local_480 = 0xffffffff;
      local_45c = 0x93d;
      local_460 = 0x90b;
      local_458 = 0x979;
      local_44c = 0x93c;
      local_448 = 0x978;
      local_444 = 0x9d2;
      local_440 = 0x90c;
      local_43c = 0x93e;
      local_438 = 0x97a;
      local_434 = 0x9d4;
      local_430 = 0xffffffff;
      local_41c = 0xffffffff;
      local_450 = 0x90a;
      local_47c = 0xffffffff;
      local_478 = 0xffffffff;
      puVar10 = local_120;
      local_474 = 0xffffffff;
      local_470 = 0xffffffff;
      local_46c = 0xffffffff;
      local_468 = 0xffffffff;
      local_464 = 0xffffffff;
      local_42c = 0xffffffff;
      local_428 = 0xffffffff;
      local_424 = 0xffffffff;
      local_420 = 0xffffffff;
      local_418 = 0xffffffff;
      local_414 = 0xffffffff;
      uVar11 = *(undefined4 *)
                ((int)local_550 +
                (int)((((lVar17 * 2 + (ulonglong)bVar1) * 5 + uVar13 & 0x3fffffff) * 4 + uVar15 &
                      0xffffffff) << 2));
      goto LAB_82e4058c;
    }
    local_550[0x28] = 0;
    local_550[0x20] = 0xffffffff;
    local_550[0x21] = 0xffffffff;
    local_550[3] = 0x899;
    local_550[6] = 0x834;
    lVar17 = 8;
    local_550[10] = 0x836;
    local_550[2] = 0x835;
    local_550[0xb] = 0x89a;
    local_550[7] = 0x898;
    local_550[0x13] = 0x89b;
    local_550[0x12] = 0x837;
    local_550[0x16] = 0x83f;
    local_550[0x17] = 0x8a3;
    local_550[0x1a] = 0x83e;
    local_550[0x1b] = 0x8a2;
    local_550[0x1e] = 0x840;
    local_550[0] = 0x7d1;
    local_550[1] = 0x803;
    local_550[4] = 2000;
    local_550[5] = 0x802;
    local_550[8] = 0x7d2;
    local_550[9] = 0x804;
    local_550[0x10] = 0x7d3;
    local_550[0x11] = 0x805;
    local_550[0x14] = 0x7d6;
    local_550[0x15] = 0x808;
    local_550[0x18] = 0x7d5;
    local_550[0x19] = 0x807;
    local_550[0x1c] = 0x7d7;
    local_550[0x1d] = 0x809;
    local_550[0x22] = 0xffffffff;
    local_550[0x23] = 0xffffffff;
    local_550[0x1f] = 0x8a4;
    puVar12 = (undefined8 *)&local_4a8;
    local_550[0x24] = 0x7d8;
    local_550[0x25] = 0x80a;
    local_550[0x26] = 0x841;
    local_550[0x27] = 0x8a5;
    local_4a8 = 0;
    local_4a4 = 0;
    do {
      puVar12 = puVar12 + 1;
      *puVar12 = 0;
      lVar17 = lVar17 + -1;
    } while (lVar17 != 0);
    local_460 = 0x7d1;
    local_45c = 0x803;
    local_450 = 2000;
    local_458 = 0x83a;
    local_454 = 0x89e;
    lVar17 = 8;
    local_44c = 0x802;
    local_448 = 0x839;
    local_444 = 0x89d;
    local_440 = 0x7d2;
    local_43c = 0x804;
    local_434 = 0x89f;
    local_438 = 0x83b;
    local_3c0 = 0;
    local_430 = 0xffffffff;
    local_42c = 0xffffffff;
    local_428 = 0xffffffff;
    local_424 = 0xffffffff;
    puVar12 = (undefined8 *)&local_3b8;
    local_420 = 0x7d3;
    local_41c = 0x805;
    local_418 = 0x83c;
    local_414 = 0x8a0;
    local_410 = 0x7d6;
    local_40c = 0x808;
    local_408 = 0x844;
    local_404 = 0x8a8;
    local_400 = 0x7d5;
    local_3fc = 0x807;
    local_3f8 = 0x843;
    local_3f4 = 0x8a7;
    local_3f0 = 0x7d7;
    local_3ec = 0x809;
    local_3e8 = 0x845;
    local_3e4 = 0x8a9;
    local_3e0 = 0xffffffff;
    local_3dc = 0xffffffff;
    local_3d8 = 0xffffffff;
    local_3d4 = 0xffffffff;
    local_3d0 = 0x7d8;
    local_3cc = 0x80a;
    local_3c8 = 0x846;
    local_3c4 = 0x8aa;
    local_3b8 = 0;
    local_3b4 = 0;
    do {
      puVar12 = puVar12 + 1;
      *puVar12 = 0;
      lVar17 = lVar17 + -1;
    } while (lVar17 != 0);
    local_340 = 0xffffffff;
    local_33c = 0xffffffff;
    local_368 = 0x961;
    local_370 = 0x8fd;
    local_348 = 0x962;
    local_328 = 0x963;
    local_300 = 0x903;
    local_2fc = 0x935;
    local_2f4 = 0x9cb;
    local_358 = 0x960;
    local_318 = 0x96b;
    local_308 = 0x96a;
    local_178 = 0x9cb;
    local_180 = 0x935;
    local_188 = 0x903;
    local_18c = (undefined8 *)&local_2c8;
    local_338 = 0xffffffff;
    local_334 = 0xffffffff;
    local_36c = 0x92f;
    local_364 = 0x9c5;
    local_360 = 0x8fc;
    local_35c = 0x92e;
    local_354 = 0x9c4;
    local_350 = 0x8fe;
    local_34c = 0x930;
    local_344 = 0x9c6;
    local_330 = 0x8ff;
    local_32c = 0x931;
    local_324 = 0x9c7;
    local_320 = 0x902;
    local_31c = 0x934;
    local_314 = 0x9ca;
    local_310 = 0x901;
    local_30c = 0x933;
    local_304 = 0x9c9;
    local_2f0 = 0xffffffff;
    local_2ec = 0xffffffff;
    lVar17 = 8;
    local_2e8 = 0xffffffff;
    local_2f8 = 0x96c;
    local_2e4 = 0xffffffff;
    local_2e0 = 0x904;
    local_2dc = 0x936;
    local_2d8 = 0x96d;
    local_2d4 = 0x9cc;
    local_2d0 = 0;
    local_2c8 = 0;
    local_2c4 = 0;
    puVar12 = local_18c;
    do {
      puVar12 = puVar12 + 1;
      *puVar12 = 0;
      lVar17 = lVar17 + -1;
    } while (lVar17 != 0);
    local_1e4 = 0x9cc;
    local_274 = 0x9c5;
    local_270 = 0x8fc;
    local_278 = 0x966;
    local_27c = 0x92f;
    local_280 = 0x8fd;
    local_26c = 0x92e;
    local_268 = 0x965;
    local_264 = 0x9c4;
    lVar17 = 8;
    local_258 = 0x967;
    puVar12 = (undefined8 *)&local_1d8;
    local_260 = 0x8fe;
    local_25c = 0x930;
    local_254 = 0x9c6;
    local_250 = 0xffffffff;
    local_24c = 0xffffffff;
    local_248 = 0xffffffff;
    local_244 = 0xffffffff;
    local_240 = 0x8ff;
    local_23c = 0x931;
    local_238 = 0x968;
    local_234 = 0x9c7;
    local_230 = 0x902;
    local_22c = 0x934;
    local_228 = 0x970;
    local_224 = 0x9ca;
    local_220 = 0x901;
    local_21c = 0x933;
    local_218 = 0x96f;
    local_214 = 0x9c9;
    local_210 = 0x903;
    local_20c = 0x935;
    local_208 = 0x971;
    local_204 = 0x9cb;
    local_200 = 0xffffffff;
    local_1fc = 0xffffffff;
    local_1f8 = 0xffffffff;
    local_1f4 = 0xffffffff;
    local_1f0 = 0x904;
    local_1ec = 0x936;
    local_1e8 = 0x972;
    local_1e0 = 0;
    local_1d8 = 0;
    local_1d4 = 0;
    do {
      puVar12 = puVar12 + 1;
      *puVar12 = 0;
      lVar17 = lVar17 + -1;
    } while (lVar17 != 0);
    func_0x82b7fe00(local_120,puVar7,
                    local_550[(((local_55c * 2 + local_554) * 3 + local_560) * 5 + local_190) * 4 +
                              local_558]);
  }
  else {
    iVar5 = (int)uVar16;
    if (*(int *)(iVar5 + 0x546c) == 0) {
      if (((*(int *)(iVar5 + 0x53a4) != 0) && (2 < *(int *)(iVar5 + 0x5398))) &&
         (*(int *)(iVar5 + 0x5398) < 5)) {
        if ((int)uVar15 < 2) {
          uVar15 = 2;
          local_558 = 2;
        }
        if (*(int *)(iVar5 + 0x53fc) == -1) {
          if ((param_3 & 0xffffffff) != 0) {
            func_0x82b3c8f8(local_120);
            func_0x82b7fe80(local_120);
            local_120[0] = *(undefined4 *)(*(int *)(param_2 + 4) + 0x664);
            local_a8 = func_0x82ccfe38(*(undefined4 *)(iVar4 + 0x50),DAT_8357776c,
                                       *(undefined4 *)(iVar8 + 0x664));
            func_0x82b80278(DAT_83574a08,0x1c,local_120,1,0);
          }
        }
        else {
          lVar17 = 1;
          local_55c = 1;
          iVar9 = *(int *)(iVar5 + 0x53fc);
        }
      }
      goto LAB_82e3f820;
    }
    puVar10 = local_170;
    uVar11 = 0xa28;
    if (*(int *)(*(int *)(param_2 + 4) + 0xf70) == 1) {
      uVar11 = 0xa29;
    }
LAB_82e4058c:
    func_0x82b7fe00(puVar10,puVar7,uVar11);
  }
  if (DAT_8344fb98 != 0) {
    func_0x82c001f0(DAT_8344fb98,0xffffffff82158188,*(undefined4 *)(*(int *)(param_2 + 4) + 0x38a4),
                    puVar7,puVar7,*(int *)(param_2 + 4),0xffffffffffffffff);
  }
LAB_82e405c4:
  FUN_82efc920(puVar7);
  return;
}

