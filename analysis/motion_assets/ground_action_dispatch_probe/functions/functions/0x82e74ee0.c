// rea decompile_all
// name: FUN_82e74ee0
// address: 0x82e74ee0
// body: available
// range: 0x82e74ee0-0x82e775a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 664c325d7d5728f5b5a884a7f867376f37603bc6075abf63684c8455aaf139b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e775a4 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_action_dispatch_probe/seeds.tsv (sha256 b3ec1602aa97b661d71d62ed2ebfdee315c9fcc6b7aa8a768681afb6a413310d: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82e74ee0(void)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  float fVar4;
  byte bVar5;
  int *piVar11;
  int iVar12;
  char cVar19;
  int iVar13;
  undefined8 uVar6;
  int *piVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  longlong lVar7;
  longlong lVar8;
  ulonglong uVar9;
  undefined8 uVar10;
  undefined4 *puVar18;
  ulonglong uVar20;
  undefined8 uVar21;
  int *piVar22;
  uint *puVar23;
  int *piVar24;
  bool bVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  undefined1 auStack_740 [4];
  undefined4 local_73c;
  undefined1 auStack_738 [20];
  int *local_724;
  undefined1 auStack_720 [20];
  int *local_70c;
  int local_700;
  int local_6fc;
  ulonglong local_6f0 [2];
  undefined1 local_6e0 [4];
  int iStack_6dc;
  undefined8 local_6d8;
  undefined8 local_6d0;
  undefined4 local_6c8;
  undefined4 uStack_6c4;
  float local_6c0;
  undefined4 local_6b8;
  float fStack_6b4;
  undefined4 local_6b0;
  undefined4 uStack_6ac;
  undefined4 local_6a8;
  undefined4 uStack_6a4;
  undefined4 local_6a0;
  undefined4 uStack_69c;
  undefined4 local_698;
  undefined4 local_694;
  undefined4 local_690;
  undefined4 local_68c;
  undefined4 local_688;
  undefined4 local_684;
  undefined4 local_680 [4];
  undefined4 local_670;
  undefined4 local_66c;
  undefined4 local_668;
  ushort local_664;
  undefined2 uStack_662;
  undefined4 local_660;
  uint local_658;
  undefined4 local_654;
  undefined4 local_650;
  undefined4 local_64c;
  undefined4 local_648;
  int local_640;
  int local_63c;
  int local_638;
  undefined4 local_630;
  undefined4 local_62c;
  undefined4 local_628;
  undefined4 local_624;
  float local_620;
  undefined4 local_61c;
  undefined4 local_618;
  float local_614;
  undefined4 local_610;
  undefined4 local_60c;
  undefined4 local_608;
  undefined4 local_604;
  undefined4 local_600;
  undefined4 local_5fc;
  undefined4 local_5f8;
  undefined4 local_5f4;
  undefined4 local_5f0;
  undefined4 local_5ec;
  undefined4 local_5e8;
  undefined4 local_5e4;
  undefined4 local_5e0;
  undefined4 local_5dc;
  undefined4 local_5d8;
  undefined4 local_5d4;
  float local_5d0;
  undefined4 local_5cc;
  undefined4 local_5c8;
  float local_5c4;
  undefined4 local_5c0;
  undefined4 local_5bc;
  undefined4 local_5b8;
  undefined4 local_5b4;
  undefined4 local_5b0;
  undefined4 local_5ac;
  undefined4 local_5a8;
  undefined4 local_5a4;
  undefined4 local_5a0;
  undefined4 local_59c;
  undefined4 local_598;
  undefined4 local_594;
  int local_590 [4];
  float local_580;
  undefined4 local_57c;
  undefined4 local_578;
  float local_574;
  undefined4 local_570;
  undefined4 local_56c;
  undefined4 local_568;
  undefined4 local_564;
  undefined4 local_560;
  undefined4 local_55c;
  undefined4 local_558;
  undefined4 local_554;
  undefined4 local_550;
  undefined4 local_54c;
  undefined4 local_548;
  undefined4 local_544;
  undefined4 local_540;
  undefined4 local_53c;
  undefined4 local_538;
  undefined4 local_534;
  float local_530;
  undefined4 local_52c;
  undefined4 local_528;
  float local_524;
  undefined4 local_520;
  undefined4 local_51c;
  undefined4 local_518;
  undefined4 local_514;
  undefined4 local_510;
  undefined4 local_50c;
  undefined4 local_508;
  undefined4 local_504;
  undefined4 local_500;
  undefined4 local_4fc;
  undefined4 local_4f8;
  undefined4 local_4f4;
  int local_4f0 [4];
  float local_4e0;
  undefined4 local_4dc;
  int local_4d8;
  float local_4d4;
  undefined4 local_4d0;
  undefined4 local_4cc;
  undefined4 local_4c8;
  undefined4 local_4c4;
  undefined4 local_4c0;
  undefined4 local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  undefined4 local_4b0;
  undefined4 local_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined4 local_4a0;
  undefined4 local_49c;
  undefined4 local_498;
  undefined4 local_494;
  float local_490;
  undefined4 local_48c;
  undefined4 local_488;
  float local_484;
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
  float local_440;
  undefined4 local_43c;
  undefined4 local_438;
  float local_434;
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
  float local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e8;
  float local_3e4;
  undefined4 local_3e0;
  undefined4 local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined4 local_3bc;
  undefined4 local_3b8;
  undefined4 local_3b4;
  undefined4 local_3b0;
  undefined4 local_3ac;
  undefined4 local_3a8;
  undefined4 local_3a4;
  float local_3a0;
  undefined4 local_39c;
  undefined4 local_398;
  float local_394;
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
  float local_350;
  undefined4 local_34c;
  undefined4 local_348;
  float local_344;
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
  int local_310 [4];
  float local_300;
  undefined4 local_2fc;
  undefined4 local_2f8;
  float local_2f4;
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined4 local_2e4;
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
  float local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  float local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  undefined4 local_298;
  undefined4 local_294;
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
  float local_260;
  undefined4 local_25c;
  undefined4 local_258;
  float local_254;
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
  int local_220 [4];
  float local_210;
  undefined4 local_20c;
  undefined4 local_208;
  float local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined4 local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined1 auStack_1d0 [28];
  float local_1b4;
  undefined1 auStack_180 [28];
  float local_164;
  undefined4 local_130 [76];
  
  uVar10 = _local_6c0;
  piVar11 = (int *)FUN_82efc8d0();
  piVar11[0x1079] = 0;
  if (piVar11[0xb74] == 0) goto LAB_82e77594;
  iVar12 = func_0x82b98db0();
  dVar29 = 0.0;
  if (iVar12 == 0) {
    func_0x82b56648(piVar11);
    dVar28 = dVar29;
    if (dVar29 < (double)DAT_8333a044) {
      dVar28 = (double)(float)((double)DAT_8333a044 / (double)DAT_833c80d4);
    }
    func_0x82b5b960(dVar28,piVar11);
  }
  if (*(char *)(piVar11[0x1bb9] + 0x4d0) != '\0') {
    local_350 = (float)dVar29;
    local_360 = 0;
    local_344 = (float)dVar29;
    local_35c = 0;
    local_358 = 0;
    local_354 = 0xffffffff;
    local_34c = 0;
    local_348 = 0;
    local_340 = 8;
    local_33c = 1;
    local_338 = 0;
    local_334 = 0xffffffff;
    local_330 = 0;
    local_32c = 0;
    local_328 = 0;
    local_324 = 0xffffffff;
    local_320 = 0xffffffff;
    local_31c = 0xffffffff;
    local_318 = 0;
    local_314 = 0;
    func_0x82c64728(piVar11,*(undefined1 *)(piVar11[0x1bb9] + 0x4d0),&local_360);
    *(undefined1 *)(piVar11[0x1bb9] + 0x4d0) = 0;
    piVar11[0x19d5] = 0;
    piVar11[0x19d6] = 0;
  }
  iVar12 = piVar11[0x1c8a];
  if ((piVar11[0xc90] != 0) &&
     (cVar19 = func_0x82904660((ulonglong)(uint)piVar11[0x1bc5] + 0xb10), cVar19 != '\0')) {
    piVar11[0x1583] = piVar11[0x1582];
    *(undefined4 *)(piVar11[0x1bb9] + 0xbcc) = *(undefined4 *)(piVar11[0x1bb9] + 0xbc8);
    func_0x82c5dce0(piVar11,(ulonglong)(uint)piVar11[0x1bc5] + 0xb10);
    local_490 = (float)dVar29;
    local_484 = (float)dVar29;
    local_4a0 = 0;
    local_49c = 0;
    local_498 = 0;
    local_494 = 0xffffffff;
    local_48c = 0;
    local_488 = 0;
    local_480 = 8;
    local_47c = 1;
    local_478 = 0;
    local_474 = 0xffffffff;
    local_470 = 0;
    local_46c = 0;
    local_468 = 0;
    local_464 = 0xffffffff;
    local_460 = 0xffffffff;
    local_45c = 0xffffffff;
    local_458 = 0;
    local_454 = 0;
    func_0x82c64728(piVar11,1,&local_4a0);
    iVar13 = piVar11[0x1bb9];
    FUN_82efcac0(auStack_738,iVar13 + 0x408,0x18);
    cVar19 = func_0x82b7be60(iVar13 + 0x330,*(undefined8 *)(iVar13 + 0x3d0),
                             *(undefined8 *)(iVar13 + 0x3d8),*(undefined8 *)(iVar13 + 0x3e0),
                             *(undefined8 *)(iVar13 + 1000),*(undefined8 *)(iVar13 + 0x3f0),
                             *(undefined8 *)(iVar13 + 0x3f8),*(undefined8 *)(iVar13 + 0x400));
    if (cVar19 == '\0') {
      func_0x82ba8618(dVar29,piVar11,(ulonglong)(uint)piVar11[0x1bc5] + 0xb10);
    }
    else {
      FUN_82efcac0(&local_6d0,iVar13 + 0x330,0x50);
      local_6c8 = *(undefined4 *)(piVar11[0x1bc5] + 0xb18);
      func_0x82ba8618(dVar29,piVar11,piVar11[0x1bc5] + 0xb10);
      FUN_82efcac0((ulonglong)(uint)piVar11[0x1bb9] + 0x380,&local_6d0,0x50);
    }
    piVar11[0xc90] = 0;
    func_0x82c7a080(piVar11,0,0);
    if (piVar11[0x1bb3] != 0) {
      func_0x82c00b38(piVar11[0x1bb3],0);
    }
  }
  piVar14 = (int *)0x0;
  iVar13 = (**(code **)(*piVar11 + 0x128))(piVar11);
  if (iVar13 != 0) {
    uVar6 = (**(code **)(*piVar11 + 0x128))(piVar11);
    piVar14 = (int *)func_0x82d62e58(uVar6,0);
  }
  if (piVar11[0x3da] == 1) {
    if (piVar14 != (int *)0x0) {
      *piVar14 = 0;
    }
    *(undefined4 *)(iVar12 + 0x130) = 0;
  }
  if (((*(int *)(iVar12 + 0x130) != 0) && (*(int *)(iVar12 + 0x134) == 2)) &&
     (*(int *)(*(int *)(iVar12 + 0x130) + 0xf68) == 1)) {
    *(undefined4 *)(iVar12 + 0x130) = 0;
  }
  local_700 = 1;
  local_6fc = 1;
  if ((*(int *)(iVar12 + 0x130) != 0) && (*(int *)(iVar12 + 0x134) == 2)) {
    iVar13 = func_0x82ba7ad0(piVar11,piVar11 + 0xc86);
    piVar11[0xc85] = iVar13;
    if (piVar11[0xc6d] != 0) {
      iVar13 = func_0x82e987c0(piVar11);
      func_0x82c64120(piVar11,&local_700,*(undefined4 *)(iVar12 + 0x130),piVar11[0xc70]);
      if (iVar13 == 1) {
        iVar15 = local_6fc;
        if (local_700 != 0) goto LAB_82e75298;
      }
      else {
        iVar15 = local_700;
        if ((iVar13 == 2) || (iVar15 = local_6fc, iVar13 == 3)) {
LAB_82e75298:
          if (iVar15 != 0) goto LAB_82e752a4;
        }
      }
      *(undefined4 *)(iVar12 + 0x130) = 0;
    }
  }
LAB_82e752a4:
  func_0x82c64168(piVar11);
  iVar13 = 0;
  uVar6 = 0;
  iVar15 = func_0x822c2840(piVar11);
  if (((iVar15 == 0) || ((*(short *)(iVar15 + 10) != 0x25f && (*(short *)(iVar15 + 10) != 0x26b))))
     || ((iVar15 = func_0x822c2840(piVar11), iVar15 != 0 && (*(short *)(iVar15 + 4) == 3)))) {
    iVar15 = *(int *)(iVar12 + 0x130);
    iVar17 = *(int *)(iVar12 + 0x318);
    if (((((iVar15 != 0) && (*(int *)(iVar12 + 0x134) == 2)) &&
         (iVar16 = *(int *)(*(int *)(iVar15 + 0x6ee4) + 0xbe4), iVar16 != 10)) &&
        (((iVar16 != 0xb && (iVar16 != 0x14)) &&
         ((iVar16 != 0x15 && (iVar16 = func_0x829f68d8(piVar11,iVar15), iVar16 != 0)))))) &&
       ((iVar16 = func_0x82d51230(iVar12,iVar17), iVar16 != 0 ||
        ((-1 < *(int *)(iVar12 + 0x13c) && (iVar17 == 0)))))) {
      uVar6 = func_0x82c5ccf0(piVar11,&local_700);
      iVar13 = iVar15;
    }
  }
  if ((piVar11[0xc6d] != 0) && ((iVar13 == 0 || ((int)uVar6 == 0)))) {
    func_0x82c5ce28(piVar11,piVar11[0xc70],4,0);
  }
  if (piVar11[0xf35] != 0) {
    bVar25 = false;
    iVar15 = func_0x82b96218(piVar11);
    if ((iVar15 != 0) || (piVar11[0xe74] != 0)) {
      bVar25 = true;
    }
    if ((((((piVar11[0x1b0e] != 0) &&
           (iVar15 = (**(code **)(*piVar11 + 0xbc))(piVar11), -1 < iVar15)) && (iVar15 < 10)) &&
         (iVar15 = *(int *)((iVar15 + 0x5f) * 4 + DAT_83574a08), iVar15 != 0)) &&
        ((iVar17 = func_0x82b96218(iVar15), iVar17 != 0 || (*(int *)(iVar15 + 0x39d0) != 0)))) ||
       (bVar25)) {
      piVar11[0xf36] = (int)(float)dVar29;
      piVar11[0xf2f] = 0;
      piVar11[0xf37] = (int)(float)dVar29;
      piVar11[0xf30] = 0;
      piVar11[0xf31] = 0;
      piVar11[0xf32] = 0;
      piVar11[0xf33] = 0;
      piVar11[0xf34] = 0;
      piVar11[0xf35] = 0;
      piVar11[0xf38] = 0;
      piVar11[0xf39] = 0;
      func_0x82c61318(piVar11);
    }
  }
  iVar15 = 0;
  if (*(int *)(iVar12 + 0x270) != 0) {
    iVar15 = func_0x82c8bdb0(piVar11);
  }
  iVar17 = 0;
  if (*(int *)(iVar12 + 0x2c0) != 0) {
    iVar17 = func_0x82c8cce0(piVar11);
    iVar12 = (**(code **)(*piVar11 + 0x124))(piVar11);
    if (*(int *)(iVar12 + 0x2c0) != 0) {
      func_0x82c8bb08();
    }
    *(undefined4 *)(iVar12 + 0x2c0) = 0;
    *(undefined4 *)(iVar12 + 0x2c8) = 0;
    *(undefined4 *)(iVar12 + 0x2cc) = 0;
    *(undefined4 *)(iVar12 + 0x2c4) = 9;
    *(undefined4 *)(iVar12 + 0x2d0) = 0;
    *(undefined4 *)(iVar12 + 0x2d4) = 0;
    *(undefined4 *)(iVar12 + 0x2d8) = 0;
    *(float *)(iVar12 + 0x2e8) = (float)dVar29;
    *(float *)(iVar12 + 0x2e4) = (float)dVar29;
    *(float *)(iVar12 + 0x2e0) = (float)dVar29;
    *(undefined4 *)(iVar12 + 0x2ec) = 0x3f800000;
    *(float *)(iVar12 + 0x2f8) = (float)dVar29;
    *(float *)(iVar12 + 0x2f4) = (float)dVar29;
    *(float *)(iVar12 + 0x2f0) = (float)dVar29;
    *(undefined4 *)(iVar12 + 0x2fc) = 0x3f800000;
    *(undefined4 *)(iVar12 + 0x300) = 0;
    *(float *)(iVar12 + 0x304) = (float)dVar29;
  }
  dVar28 = -1.0;
  if ((float)piVar11[0x1993] != -1.0) {
    func_0x82c1cbc0(piVar11 + 0x1493);
    piVar11[0x1993] = (int)(float)dVar28;
  }
  if ((double)(float)piVar11[0x1995] != dVar28) {
    iVar12 = piVar11[0x1996];
    if (iVar12 != -1) {
      if (iVar12 == 0x10) {
        iVar12 = piVar11[0x1bb9];
      }
      else {
        iVar12 = piVar11[iVar12 + 0x1bbb];
      }
      dVar26 = (double)func_0x82c8bb88(piVar11,(ulonglong)(uint)piVar11[0x1bb9] + 0x330);
      if (*(float *)(iVar12 + 0x30) <
          -((float)(dVar26 * (double)DAT_833c80f0) * DAT_8333a044 * DAT_833c80f4 -
           (float)piVar11[0x1995])) goto LAB_82e755d8;
    }
    func_0x82c1cbc0(piVar11 + 0x1488);
    piVar11[0x1995] = (int)(float)dVar28;
  }
LAB_82e755d8:
  if ((double)(float)piVar11[0x1997] != dVar28) {
    iVar12 = piVar11[0x1998];
    if (iVar12 != -1) {
      if (iVar12 == 0x10) {
        iVar12 = piVar11[0x1bb9];
      }
      else {
        iVar12 = piVar11[iVar12 + 0x1bbb];
      }
      dVar27 = (double)(DAT_833c80f0 * DAT_8333a044);
      dVar26 = (double)func_0x82c8bcf0(piVar11);
      if (*(float *)(iVar12 + 0x30) <
          -((float)(dVar26 * dVar27) * DAT_833c80f4 - (float)piVar11[0x1997])) goto LAB_82e75648;
    }
    func_0x82c1cbc0(piVar11 + 0x149e);
    piVar11[0x1997] = (int)(float)dVar28;
  }
LAB_82e75648:
  uVar21 = 0xffffffffffffffff;
  iVar12 = func_0x82b9bae0(piVar11);
  bVar25 = false;
  if (((((DAT_8333aa8c == 0) || (piVar11[0xb23] == 0)) || (piVar11[0x3f2] != 0)) &&
      (((piVar11[0xb24] == 0 && (piVar11[0xb25] == 0)) && (piVar11[0xb26] == 0)))) &&
     ((piVar11[0xc8f] == 0 && (iVar12 != 0)))) {
    bVar25 = false;
    if (iVar12 == 2) {
      piVar22 = piVar11 + 0x1488;
      lVar7 = func_0x82c1cb68(piVar22);
      piVar24 = *(int **)(piVar11[0x154a] + 0x1c);
      lVar8 = lVar7;
      if (piVar24 != (int *)0x0) {
        lVar8 = (**(code **)(*piVar24 + 4))(piVar24,lVar7);
      }
      func_0x82c1cdf0(piVar22,lVar8,0);
      func_0x82c1cdf0(piVar11 + 0x1493,lVar8,0);
      func_0x82c1cdf0(piVar11 + 0x149e,lVar8,0);
      lVar8 = func_0x82c1cb68(piVar22);
      bVar25 = lVar8 != lVar7;
    }
    uVar21 = func_0x82e97840(piVar11,piVar11 + 0x14ad);
  }
  piVar24 = piVar11 + 0x1968;
  cVar19 = func_0x82904660(piVar24);
  if (cVar19 != '\0') {
    piVar22 = piVar11 + 0x1595;
    FUN_82efcac0(piVar22,piVar24,0x50);
    local_6c0 = (float)dVar29;
    fStack_6b4 = (float)dVar29;
    local_6c8 = 0;
    uStack_6c4 = 0xffffffff;
    local_6b8 = 0;
    local_6b0 = 8;
    uStack_6ac = 1;
    local_6a8 = 0;
    uStack_6a4 = 0xffffffff;
    local_6a0 = 0;
    uStack_69c = 0;
    local_698 = 0;
    local_694 = 0xffffffff;
    local_690 = 0xffffffff;
    local_68c = 0xffffffff;
    local_688 = 0;
    local_684 = 0;
    FUN_82efcac0(piVar24,&local_6d0,0x50);
    if ((piVar11[0x15a8] != 0) && (*(int *)(piVar11[0x1bb3] + 0x150) == 0)) {
      func_0x82b9cb50(local_6f0,piVar11,piVar22,local_680,0);
      iVar12 = (**(code **)(**(int **)(piVar11[0x1bb9] + 0x278) + 0x18))
                         (*(int **)(piVar11[0x1bb9] + 0x278),local_6f0[0]._0_4_,local_680[0]);
      if (((iVar12 == 2) &&
          (((iVar12 = piVar11[0xbb9], -1 < iVar12 && (iVar12 < 10)) &&
           (iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08), iVar12 != 0)))) &&
         (iVar12 = *(int *)(iVar12 + 0x6ecc), *(int *)(iVar12 + 0x150) != 0)) {
        func_0x82c06cc0(dVar29,piVar11[0x1bb3],piVar22,*(undefined4 *)(iVar12 + 0x1c),
                        *(undefined4 *)(iVar12 + 0x2c),0xffffffffffffffff,0xffffffffffffffff);
      }
    }
  }
  piVar24 = piVar11 + 0x1595;
  FUN_82efcac0(&local_6d0,piVar24,0x50);
  cVar19 = func_0x82904660((ulonglong)(uint)piVar11[0x1bb9] + 0x4fc);
  if ((cVar19 == '\0') || (piVar11[0x1b0e] == 0)) {
    if ((piVar14 == (int *)0x0) || (*piVar14 == 0)) {
      if (piVar11[0xe24] == 0) {
        if (iVar13 == 0) {
          if (iVar15 == 0) {
            if (iVar17 == 0) {
              if (*(int *)(piVar11[0x1bb9] + 0x88) == 0) {
                if ((int)uVar21 == -1) {
                  piVar14 = piVar11 + 0x1cca;
                  cVar19 = func_0x82904660(piVar14);
                  if (cVar19 == '\0') {
                    cVar19 = func_0x82904660(&local_6d0);
                    if (cVar19 != '\0') {
                      FUN_82efcac0(auStack_738,piVar11 + 0x15a3,0x18);
                      cVar19 = func_0x82b97cc0(&local_6d0,*(undefined8 *)piVar24,
                                               *(undefined8 *)(piVar11 + 0x1597),
                                               *(undefined8 *)(piVar11 + 0x1599),
                                               *(undefined8 *)(piVar11 + 0x159b),
                                               *(undefined8 *)(piVar11 + 0x159d),
                                               *(undefined8 *)(piVar11 + 0x159f),
                                               *(undefined8 *)(piVar11 + 0x15a1));
                      if (cVar19 != '\0') {
                        if (piVar11[0x1b18] != -1) {
                          func_0x8224e328(local_6f0,piVar24);
                          iVar12 = (**(code **)(**(int **)(piVar11[0x1bb9] + 0x278) + 0x18))
                                             (*(int **)(piVar11[0x1bb9] + 0x278),local_6f0[0]._0_4_,
                                              piVar11[0x1597]);
                          if (iVar12 == 2) {
                            func_0x8223a178((double)(float)piVar11[0x1599],piVar11[0x1bb9]);
                            local_3f0 = (float)dVar29;
                            local_400 = 0;
                            local_3e4 = (float)dVar29;
                            local_3fc = 0;
                            local_3f8 = 0;
                            local_3f4 = 0xffffffff;
                            local_3ec = 0;
                            local_3e8 = 0;
                            local_3e0 = 8;
                            local_3dc = 1;
                            local_3d8 = 0;
                            local_3d4 = 0xffffffff;
                            local_3d0 = 0;
                            local_3cc = 0;
                            local_3c8 = 0;
                            local_3c4 = 0xffffffff;
                            local_3c0 = 0xffffffff;
                            local_3bc = 0xffffffff;
                            local_3b8 = 0;
                            local_3b4 = 0;
                            func_0x82c64728(piVar11,1,&local_400);
                            uVar3 = piVar11[0x159b];
                            uVar9 = (**(code **)(*piVar11 + 0x17c))(piVar11);
                            *(uint *)(piVar11[0x1bb9] + 0x56c) = (uint)(uVar3 != uVar9);
                            func_0x82ba8618((double)(float)piVar11[0x159c],piVar11,piVar24,
                                            uVar3 != uVar9,piVar11[0x15a0],0,piVar11[0x159f]);
                            if (piVar11[0x15a1] != 0) {
                              *(undefined4 *)(piVar11[0x1bb9] + 0x28c) = 1;
                            }
                            piVar11[0x19a6] = piVar11[0x15aa];
                          }
                          goto LAB_82e77588;
                        }
                        func_0x82c5dce0(piVar11);
                        local_2b0 = (float)dVar29;
                        local_2c0 = 0;
                        local_2a4 = (float)dVar29;
                        local_2bc = 0;
                        local_2b8 = 0;
                        local_2b4 = 0xffffffff;
                        local_2ac = 0;
                        local_2a8 = 0;
                        local_2a0 = 8;
                        local_29c = 1;
                        local_298 = 0;
                        local_294 = 0xffffffff;
                        local_290 = 0;
                        local_28c = 0;
                        local_288 = 0;
                        local_284 = 0xffffffff;
                        local_280 = 0xffffffff;
                        local_27c = 0xffffffff;
                        local_278 = 0;
                        local_274 = 0;
                        func_0x82c64728(piVar11,1,&local_2c0);
                        iVar12 = piVar11[0x159d];
                        func_0x8223a178((double)(float)piVar11[0x1599],piVar11[0x1bb9]);
                        if (piVar11[0x159a] == 0) {
                          if (iVar12 != -1) {
                            local_6f0[0] = (ulonglong)iVar12;
                            *(undefined4 *)(piVar11[0x1bb9] + 0xce4) = 0;
                            *(float *)(piVar11[0x1bb9] + 0x1c8) = (float)(longlong)local_6f0[0];
                          }
                          uVar3 = piVar11[0x159b];
                          uVar9 = (**(code **)(*piVar11 + 0x17c))(piVar11);
                          *(uint *)(piVar11[0x1bb9] + 0x56c) = (uint)(uVar3 != uVar9);
                          func_0x82ba8618((double)(float)piVar11[0x159c],piVar11,piVar24,
                                          uVar3 != uVar9,piVar11[0x15a0],0,piVar11[0x159f]);
                          piVar14 = piVar11 + 0x1874;
                          cVar19 = func_0x82904660(piVar14);
                          if (cVar19 != '\0') {
                            if (piVar11[0x1b0e] != 0) {
                              iVar12 = (**(code **)(*piVar11 + 0xbc))(piVar11);
                              if ((iVar12 < 0) || (9 < iVar12)) {
                                uVar9 = 0;
                              }
                              else {
                                uVar9 = (ulonglong)*(uint *)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                              }
                              FUN_82efcac0(uVar9 + 0x61d0,piVar14,0x50);
                            }
                            iVar12 = piVar11[0x1bb9];
                            piVar11[0x1878] = *(int *)(iVar12 + 0x390);
                            piVar11[0x1879] = *(int *)(iVar12 + 0x394);
                            piVar11[0x187a] = *(int *)(iVar12 + 0x398);
                            piVar11[0x187b] = *(int *)(iVar12 + 0x39c);
                            piVar11[0x187e] = *(int *)(iVar12 + 0x3a8);
                            piVar11[0x187f] = *(int *)(iVar12 + 0x3ac);
                            piVar11[0x1880] = *(int *)(iVar12 + 0x3b0);
                            piVar11[0x187c] = *(int *)(iVar12 + 0x3a0);
                            piVar11[0x187d] = *(int *)(iVar12 + 0x3a4);
                            piVar11[0x1886] = *(int *)(iVar12 + 0x3c8);
                            piVar11[0x1887] = *(int *)(iVar12 + 0x3cc);
                            piVar11[0x1883] = *(int *)(iVar12 + 0x3bc);
                            piVar11[0x1884] = *(int *)(iVar12 + 0x3c0);
                            piVar11[0x1885] = *(int *)(iVar12 + 0x3c4);
                            FUN_82efcac0((ulonglong)(uint)piVar11[0x1bb9] + 0x380,piVar14,0x50);
                            piVar11[0x1875] = 0;
                            piVar11[0x1877] = -1;
                          }
                          if (piVar11[0xc5a] != 0) {
                            *(int *)(piVar11[0x1bb9] + 0xbcc) = piVar11[0xc5a];
                            piVar11[0xc5a] = 0;
                          }
                          if (piVar11[0x15a1] != 0) {
                            iVar12 = piVar11[0x1bb9];
                            goto LAB_82e76154;
                          }
                        }
                        else {
                          iVar12 = piVar11[0xbb9];
                          if ((iVar12 < 0) || (9 < iVar12)) {
                            piVar14 = (int *)0x0;
                          }
                          else {
                            piVar14 = *(int **)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                          }
                          uVar3 = piVar11[0x159b];
                          uVar9 = (**(code **)(*piVar14 + 0x17c))(piVar14);
                          *(uint *)(piVar14[0x1bb9] + 0x56c) = (uint)(uVar3 != uVar9);
                          piVar14[0x1079] = 0;
                          func_0x82ba8618((double)(float)piVar11[0x159c],piVar14,piVar24,
                                          uVar3 != uVar9,piVar11[0x15a0],0,piVar11[0x159f]);
                          cVar19 = func_0x82904660(piVar11 + 0x1874);
                          if (cVar19 != '\0') {
                            iVar12 = piVar11[0x1bb9];
                            piVar11[0x1878] = *(int *)(iVar12 + 0x390);
                            piVar11[0x1879] = *(int *)(iVar12 + 0x394);
                            piVar11[0x187a] = *(int *)(iVar12 + 0x398);
                            piVar11[0x187b] = *(int *)(iVar12 + 0x39c);
                            piVar11[0x187e] = *(int *)(iVar12 + 0x3a8);
                            piVar11[0x187f] = *(int *)(iVar12 + 0x3ac);
                            piVar11[0x1880] = *(int *)(iVar12 + 0x3b0);
                            piVar11[0x187c] = *(int *)(iVar12 + 0x3a0);
                            piVar11[0x187d] = *(int *)(iVar12 + 0x3a4);
                            piVar11[0x1886] = *(int *)(iVar12 + 0x3c8);
                            piVar11[0x1887] = *(int *)(iVar12 + 0x3cc);
                            piVar11[0x1883] = *(int *)(iVar12 + 0x3bc);
                            piVar11[0x1884] = *(int *)(iVar12 + 0x3c0);
                            piVar11[0x1885] = *(int *)(iVar12 + 0x3c4);
                            FUN_82efcac0((ulonglong)(uint)piVar11[0x1bb9] + 0x380,piVar11 + 0x1874,
                                         0x50);
                            piVar11[0x1875] = 0;
                            piVar11[0x1877] = -1;
                          }
                          if (piVar11[0xc5a] != 0) {
                            *(int *)(piVar11[0x1bb9] + 0xbcc) = piVar11[0xc5a];
                            piVar11[0xc5a] = 0;
                          }
                          if (piVar11[0x15a1] != 0) {
                            iVar12 = piVar14[0x1bb9];
LAB_82e76154:
                            *(undefined4 *)(iVar12 + 0x28c) = 1;
                          }
                        }
                        if (((DAT_83574a08 == 0) || (iVar12 = piVar11[0xbb9], iVar12 < 0)) ||
                           (9 < iVar12)) {
                          piVar14 = (int *)0x0;
                        }
                        else {
                          piVar14 = *(int **)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                        }
                        if (piVar14 != (int *)0x0) {
                          if (piVar11[0x1b33] != 0) {
                            puVar23 = (uint *)(piVar11 + 0x14eb);
                            cVar19 = func_0x82904660(puVar23);
                            if (cVar19 != '\0') {
                              piVar14[0x1077] = piVar11[0x14f1];
                              func_0x822c1278(piVar14,puVar23);
                              iVar12 = func_0x82b6dfa8();
                              if (iVar12 != 0) {
                                if (piVar11[0x14ec] == 2) {
                                  uVar9 = (ulonglong)*puVar23;
                                }
                                else {
                                  uVar9 = 0xffffffffffffffff;
                                }
                                uVar10 = (**(code **)(*piVar14 + 0x1b8))(&local_6d0,piVar14,uVar9);
                                FUN_82efcac0(puVar23,uVar10,0x50);
                                func_0x82c06cc0(dVar29,piVar14[0x1bb3],puVar23,0,piVar14[0xc10],
                                                0xffffffffffffffff,0xffffffffffffffff);
                                piVar11[0x14fe] = 1;
                              }
                              FUN_82efcac0(piVar14 + 0x1968,puVar23,0x50);
                              piVar11[0x14ec] = 0;
                              piVar11[0x14ee] = -1;
                            }
                            cVar19 = func_0x82904660(piVar11 + 0x1500);
                            if (cVar19 != '\0') {
                              func_0x82baa020(dVar29,piVar14,piVar11 + 0x1500);
                              piVar11[0x1501] = 0;
                              piVar11[0x1503] = -1;
                            }
                            cVar19 = func_0x82904660(piVar11 + 0x151d);
                            if (cVar19 != '\0') {
                              FUN_82efcac0(piVar14 + 0x1968,piVar11 + 0x151d,0x50);
                              piVar11[0x151e] = 0;
                              piVar11[0x1520] = -1;
                            }
                            cVar19 = func_0x82904660(piVar11 + 0x1532);
                            if (cVar19 != '\0') {
                              func_0x82baa020(dVar29,piVar14,piVar11 + 0x1532);
                              piVar11[0x1533] = 0;
                              piVar11[0x1535] = -1;
                            }
                          }
                          if (piVar14[0x1b33] != 0) {
                            puVar23 = (uint *)(piVar14 + 0x151d);
                            cVar19 = func_0x82904660(puVar23);
                            if (cVar19 != '\0') {
                              piVar11[0x1077] = piVar14[0x1523];
                              func_0x822c1278(piVar11,puVar23);
                              iVar12 = func_0x82b6dfa8();
                              if (iVar12 != 0) {
                                if (piVar14[0x151e] == 2) {
                                  uVar9 = (ulonglong)*puVar23;
                                }
                                else {
                                  uVar9 = 0xffffffffffffffff;
                                }
                                uVar10 = (**(code **)(*piVar11 + 0x1b8))(&local_6d0,piVar11,uVar9);
                                FUN_82efcac0(puVar23,uVar10,0x50);
                                func_0x82c06cc0(dVar29,piVar11[0x1bb3],puVar23,0,piVar14[0xc10],
                                                0xffffffffffffffff,0xffffffffffffffff);
                                piVar14[0x1530] = 1;
                              }
                              func_0x82ba8618(dVar29,piVar11,puVar23);
                              piVar14[0x151e] = 0;
                              piVar14[0x1520] = -1;
                            }
                            cVar19 = func_0x82904660(piVar14 + 0x1532);
                            if (cVar19 != '\0') {
                              func_0x82baa020(dVar29,piVar11,piVar14 + 0x1532);
                              piVar14[0x1533] = 0;
                              piVar14[0x1535] = -1;
                            }
                          }
                        }
                        piVar11[0x19a6] = piVar11[0x15aa];
                        if (piVar11[0x15ab] != 0) {
                          piVar11[0x19a7] = 1;
                          piVar11[0x19a3] = piVar11[0x15ac];
                        }
                        goto LAB_82e77588;
                      }
                    }
                    piVar14 = piVar11 + 0xb75;
                    cVar19 = func_0x82b6f5d8(piVar14);
                    if ((cVar19 == '\0') || (piVar11[0x19a0] == -1)) {
                      if (piVar11[0xf35] == 0) {
                        cVar19 = func_0x82904660(piVar11 + 0xb89);
                        if (cVar19 == '\0') {
                          cVar19 = func_0x82904660(piVar14);
                          if (cVar19 == '\0') {
                            if (piVar11[0xe7d] != 0) {
                              iVar12 = func_0x82df82f8(piVar11[0xe7d],1,&local_640,1);
                              if (iVar12 != 0) {
                                piVar11[0x14] = local_640;
                                piVar11[0x16] = local_638;
                                piVar11[0x15] = local_63c;
                                if (piVar11[0x1085] != 0) {
                                  piVar11[0x1084] = 1;
                                }
                                func_0x82b96b98(piVar11);
                              }
                              iVar12 = func_0x82df82f8(piVar11[0xe7d],2,&local_640,1);
                              if (iVar12 != 0) {
                                piVar11[0xf6f] = local_63c;
                              }
                            }
                          }
                          else {
                            func_0x82c5dce0(piVar11,piVar14);
                            local_3a0 = (float)dVar29;
                            local_3b0 = 0;
                            local_394 = (float)dVar29;
                            local_3ac = 0;
                            local_3a8 = 0;
                            local_3a4 = 0xffffffff;
                            local_39c = 0;
                            local_398 = 0;
                            local_390 = 8;
                            local_38c = 1;
                            local_388 = 0;
                            local_384 = 0xffffffff;
                            local_380 = 0;
                            local_37c = 0;
                            local_378 = 0;
                            local_374 = 0xffffffff;
                            local_370 = 0xffffffff;
                            local_36c = 0xffffffff;
                            local_368 = 0;
                            local_364 = 0;
                            func_0x82c64728(piVar11,1,&local_3b0);
                            if (piVar11[0xb9e] != 0) {
                              piVar11[0xb9f] = 1;
                            }
                            *(float *)(piVar11[0x1bb9] + 0xb60) = (float)dVar29;
                            *(float *)(piVar11[0x1bb9] + 0x210) = (float)dVar29;
                            uVar3 = piVar11[0xb7b];
                            uVar9 = (**(code **)(*piVar11 + 0x17c))(piVar11);
                            iVar12 = piVar11[0x1bb9];
                            *(uint *)(iVar12 + 0x56c) = (uint)(uVar3 != uVar9);
                            func_0x82ba8618(dVar29,piVar11,piVar14,iVar12,0xffffffffffffffff,0,0);
                            *(undefined2 *)(piVar11 + 0x1590) = 0;
                            *(undefined2 *)((int)piVar11 + 0x563e) = 1000;
                            *(undefined2 *)((int)piVar11 + 0x5642) = 0;
                            *(undefined2 *)(piVar11 + 0x1591) = 0;
                            *(undefined2 *)((int)piVar11 + 0x5646) = 0;
                            *(undefined2 *)(piVar11 + 0x1592) = 0;
                            func_0x82c5f358(piVar11,1000);
                            if (piVar11[0x154a] != 0) {
                              func_0x82dbebf0(piVar11[0x154a],0xffffffffffffffff);
                            }
                            func_0x82c75e98(piVar11 + 0x3bc,piVar11,0);
                            piVar11[0xe74] = 0;
                            if (piVar11[0xb76] == 2) {
                              local_310[0] = *piVar14;
                            }
                            else {
                              local_310[0] = -1;
                            }
                            local_300 = (float)dVar29;
                            local_2f4 = (float)dVar29;
                            local_310[1] = 2;
                            local_310[2] = 0;
                            local_310[3] = 0xffffffff;
                            local_2fc = 0;
                            local_2f8 = 0;
                            local_2f0 = 8;
                            local_2ec = 1;
                            local_2e8 = 0;
                            local_2e4 = 0xffffffff;
                            local_2e0 = 0;
                            local_2dc = 0;
                            local_2d8 = 0;
                            local_2d4 = 0xffffffff;
                            local_2d0 = 0xffffffff;
                            local_2cc = 0xffffffff;
                            local_2c8 = 0;
                            local_2c4 = 0;
                            puVar18 = (undefined4 *)
                                      func_0x82b9cb50(local_6f0,piVar11,local_310,piVar11 + 0xb77,0)
                            ;
                            iVar12 = (**(code **)(**(int **)(piVar11[0x1bb9] + 0x278) + 0x18))
                                               (*(int **)(piVar11[0x1bb9] + 0x278),*puVar18,
                                                piVar11[0xb77]);
                            if (iVar12 == 2) {
                              iVar12 = piVar11[0xbb9];
                              if (((iVar12 < 0) || (9 < iVar12)) ||
                                 (iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08), iVar12 == 0
                                 )) {
                                if ((piVar11[0x199] == 0) < 10) {
                                  iVar12 = *(int *)(((piVar11[0x199] == 0) + 0x5f) * 4 +
                                                   DAT_83574a08);
                                }
                                else {
                                  iVar12 = 0;
                                }
                              }
                              *(undefined2 *)(iVar12 + 0x563e) = 1000;
                              *(undefined2 *)(iVar12 + 0x5640) = 0;
                              *(undefined2 *)(iVar12 + 0x5642) = 0;
                              *(undefined2 *)(iVar12 + 0x5644) = 0;
                              *(undefined2 *)(iVar12 + 0x5646) = 0;
                              *(undefined2 *)(iVar12 + 0x5648) = 0;
                              func_0x82c5f358(piVar11,1000);
                              if (*(int *)(iVar12 + 0x5528) != 0) {
                                func_0x82dbebf0(*(int *)(iVar12 + 0x5528),0xffffffffffffffff);
                              }
                              func_0x82c75e98(iVar12 + 0xef0,iVar12,0);
                              *(undefined4 *)(iVar12 + 0x39d0) = 0;
                              iVar13 = piVar11[0xbb5];
                              local_6d8 = *(undefined8 *)(iVar12 + 0x58);
                              if (iVar13 != -1) {
                                if (((DAT_83574a08 == 0) || (iVar13 < 0)) || (9 < iVar13)) {
                                  iVar13 = 0;
                                }
                                else {
                                  iVar13 = *(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08);
                                }
                                if (iVar13 != 0) {
                                  local_6d8 = *(undefined8 *)(iVar13 + 0x58);
                                }
                                piVar11[0xbb5] = -1;
                              }
                              if ((DAT_8333b734 != 0) && (piVar11[0xbb4] != 0)) {
                                local_70c = piVar11;
                                FUN_82efcac0(auStack_720,local_6e0,0x10);
                                FUN_82efcac0(auStack_738,piVar11 + 0xb83,0x18);
                                iVar13 = func_0x82e744e8(local_6f0,*(undefined8 *)piVar14,
                                                         *(undefined8 *)(piVar11 + 0xb77),
                                                         *(undefined8 *)(piVar11 + 0xb79),
                                                         *(undefined8 *)(piVar11 + 0xb7b),
                                                         *(undefined8 *)(piVar11 + 0xb7d),
                                                         *(undefined8 *)(piVar11 + 0xb7f),
                                                         *(undefined8 *)(piVar11 + 0xb81));
                                local_6d8 = *(undefined8 *)(iVar13 + 8);
                              }
                              if (piVar11[0xe7d] != 0) {
                                func_0x82df82f8(piVar11[0xe7d],1,local_6e0,1);
                              }
                              func_0x82d67398(iVar12,local_6e0,&local_6d0,local_130,0);
                              local_6d8 = CONCAT44(local_6b8,fStack_6b4);
                              *(float *)(iVar12 + 0x50) = local_6c0;
                              iStack_6dc = (int)uVar10;
                              *(int *)(iVar12 + 0x54) = iStack_6dc;
                              *(undefined4 *)(iVar12 + 0x58) = local_6b8;
                              dVar28 = (double)(**(code **)(*piVar11 + 200))(piVar11);
                              if ((DAT_8333b734 != 0) && (piVar11[0xbb4] != 0)) {
                                local_724 = piVar11;
                                FUN_82efcac0(auStack_740,piVar11 + 0xb85,0x10);
                                dVar28 = (double)func_0x82e74478(dVar28,*(undefined8 *)piVar14,
                                                                 *(undefined8 *)(piVar11 + 0xb77),
                                                                 *(undefined8 *)(piVar11 + 0xb79),
                                                                 *(undefined8 *)(piVar11 + 0xb7b),
                                                                 *(undefined8 *)(piVar11 + 0xb7d),
                                                                 *(undefined8 *)(piVar11 + 0xb7f),
                                                                 *(undefined8 *)(piVar11 + 0xb81),
                                                                 *(undefined8 *)(piVar11 + 0xb83));
                              }
                              piVar11[0xf6f] = (int)(float)dVar28;
                              if ((piVar11[0xb76] == 2) && (0xdbc01 < *piVar14)) {
                                piVar11[0xfd8] = (int)(DAT_833c80f0 * DAT_8333a044 * 5.0);
                              }
                              if ((piVar11[0xe7d] != 0) &&
                                 (iVar13 = func_0x82df82f8(piVar11[0xe7d],2,local_6e0,1),
                                 iVar13 != 0)) {
                                piVar11[0xf6f] = iStack_6dc;
                              }
                              func_0x82b96b98(piVar11);
                              *(float *)(*(int *)(iVar12 + 0x6ee4) + 0xb60) = (float)dVar29;
                              *(float *)(*(int *)(iVar12 + 0x6ee4) + 0x210) = (float)dVar29;
                            }
                            piVar11[0xb76] = 0;
                            piVar11[0xb78] = -1;
                            piVar11[0xb9d] = 0;
                            if (piVar11[0xb9e] != 0) {
                              iVar12 = (**(code **)(*piVar11 + 0xbc))(piVar11);
                              if ((iVar12 < 0) || (9 < iVar12)) {
                                iVar12 = 0;
                              }
                              else {
                                iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                              }
                              piVar11[0xb9e] = 0;
                              if (iVar12 != 0) {
                                *(undefined4 *)(iVar12 + 0x2dd8) = 0;
                                *(undefined4 *)(iVar12 + 0x2de0) = 0xffffffff;
                                *(undefined4 *)(iVar12 + 0x2e74) = 0;
                                *(undefined4 *)(iVar12 + 0x2e78) = 0;
                              }
                            }
                            piVar11[0xb9f] = 0;
                          }
                        }
                        else {
                          local_73c = 1;
                          func_0x82ba1b58(dVar29,dVar29,0x4020000000000000,piVar11,piVar11 + 0xb89);
                          piVar11[0xb8a] = 0;
                          piVar11[0xb8c] = -1;
                        }
                      }
                      else {
                        iVar12 = func_0x822c1278(piVar11,(ulonglong)(uint)piVar11[0x1bb9] + 0x330);
                        iVar13 = func_0x82b95ed0();
                        if (iVar13 == 0) {
                          if (iVar12 != 0) {
                            sVar1 = *(short *)(iVar12 + 4);
                            if (((sVar1 == 4) || (sVar1 == 0x195)) || (sVar1 == 0xe)) {
                              func_0x82c8be58(piVar11);
                              func_0x82c8a7d0();
                              piVar11[0x14e6] = 0;
                              piVar11[0x14e7] = 0;
                              piVar11[0x14e8] = 0;
                              piVar11[0x14e9] = 0;
                              piVar11[0x14ea] = 0;
                              piVar11[0x14ec] = 0;
                              piVar11[0x14ee] = -1;
                              piVar11[0x14ff] = -1;
                              piVar11[0x1501] = 0;
                              piVar11[0x1503] = -1;
                              piVar11[0x1515] = (int)(float)dVar29;
                              piVar11[0x1519] = (int)(float)dVar28;
                              piVar11[0x1514] = -1;
                              piVar11[0x1516] = -1;
                              piVar11[0x1517] = 0;
                              piVar11[0x1518] = 0;
                              piVar11[0x151a] = 0;
                              piVar11[0x151b] = 0;
                              piVar11[0x151c] = 0;
                              piVar11[0x151e] = 0;
                              piVar11[0x1520] = -1;
                              piVar11[0x1531] = -1;
                              piVar11[0x1533] = 0;
                              piVar11[0x1535] = -1;
                              piVar11[0x1546] = (int)(float)dVar29;
                              piVar11[0x1549] = (int)(float)dVar28;
                              piVar11[0x1547] = -1;
                              piVar11[0x1548] = 0;
                              iVar15 = func_0x822c1278(piVar11,(ulonglong)(uint)piVar11[0x1bb9] +
                                                               0x166c);
                              iVar13 = DAT_835329a0;
                              if ((iVar15 == 0) ||
                                 ((*(short *)(iVar15 + 2) != 8 && (*(short *)(iVar15 + 2) != 9)))) {
                                func_0x82b33760();
                                func_0x82b3a1f0();
                              }
                              else {
                                if (DAT_835329a0 != 0) {
                                  puVar18 = &local_668;
                                  local_66c = 0xffffffff;
                                  local_668 = 0;
                                  lVar8 = 8;
                                  do {
                                    puVar18 = puVar18 + 1;
                                    *puVar18 = 0;
                                    lVar8 = lVar8 + -1;
                                  } while (lVar8 != 0);
                                  local_670 = 0xf;
                                  local_66c = (**(code **)(*piVar11 + 0xbc))(piVar11);
                                  local_664 = 0;
                                  uStack_662 = 0;
                                  local_660 = 0;
                                  local_658 = 0;
                                  local_654 = 0;
                                  local_650 = 0;
                                  local_64c = 0;
                                  local_648 = 0;
                                  iVar15 = func_0x82b994e8(piVar11,(ulonglong)(uint)piVar11[0x1bb9]
                                                                   + 0x330);
                                  if ((iVar15 != 0) &&
                                     (*(undefined4 **)(iVar15 + 0x14) != (undefined4 *)0x0)) {
                                    local_668 = **(undefined4 **)(iVar15 + 0x14);
                                    local_658 = (*(uint *)(*(int *)(iVar15 + 0x14) + 0x1c) & 0x100)
                                                << 0x17 | local_658 & 0x7fffffff;
                                  }
                                  if (((DAT_83574a08 == 0) || (iVar15 = piVar11[0xbb9], iVar15 < 0))
                                     || (9 < iVar15)) {
                                    iVar15 = 0;
                                  }
                                  else {
                                    iVar15 = *(int *)((iVar15 + 0x5f) * 4 + DAT_83574a08);
                                  }
                                  if (iVar15 != 0) {
                                    iVar17 = func_0x82c8be58(iVar15);
                                    if (*(int *)(iVar17 + 0x138) == 1) {
                                      local_664 = 1;
                                    }
                                    else {
                                      iVar15 = func_0x82c8be58(iVar15);
                                      local_664 = -(ushort)(*(int *)(iVar15 + 0x138) != 0) &
                                                  local_664;
                                    }
                                  }
                                  local_658 = local_658 | 0x40000000;
                                  func_0x82d53c70(iVar13,&local_670);
                                }
                                if (((DAT_83574a08 == 0) || (iVar13 = piVar11[0xbb9], iVar13 < 0))
                                   || (9 < iVar13)) {
                                  iVar13 = 0;
                                }
                                else {
                                  iVar13 = *(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08);
                                }
                                if ((iVar13 != 0) && (*(int *)(iVar13 + 0x39f4) != 0)) {
                                  func_0x82df8598(*(int *)(iVar13 + 0x39f4),0,0,8,0);
                                }
                              }
                              func_0x827d8ef8((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
                            }
                            goto LAB_82e76b78;
                          }
                        }
                        else {
                          if (piVar11[0x3e6] != 7) {
                            if ((piVar11[0xb25] != 0) || (bVar5 = 0, piVar11[0xb26] != 0)) {
                              bVar5 = 1;
                            }
                            lVar8 = (-(ulonglong)bVar5 & 0xfffffffc) + 0xe;
                            if ((int)lVar8 != -1) {
                              func_0x82b3c8f8(local_130);
                              func_0x82b7fe80(local_130);
                              local_130[0] = (**(code **)(*piVar11 + 0xbc))(piVar11);
                              func_0x82b80278(DAT_83574a08,lVar8,local_130,1,0);
                            }
                          }
LAB_82e76b78:
                          if (((iVar12 != 0) &&
                              ((*(short *)(iVar12 + 2) == 6 || (*(short *)(iVar12 + 2) == 7)))) &&
                             ((*(short *)(iVar12 + 8) == 0x1f5 || (*(short *)(iVar12 + 8) == 0x1fa))
                             )) {
                            func_0x82b33760();
                            func_0x82b3a2a0();
                          }
                        }
                        lVar8 = func_0x82b33760();
                        local_6f0[0] = func_0x82cce718(lVar8 + 0x80,piVar11[0x199]);
                        local_6f0[0] = local_6f0[0] & 0xfffffffffffffffd;
                        func_0x82cce708(lVar8 + 0x80,piVar11[0x199],local_6f0[0]);
                        iVar12 = (**(code **)(*piVar11 + 0xbc))(piVar11);
                        if ((iVar12 < 0) || (9 < iVar12)) {
                          iVar12 = 0;
                        }
                        else {
                          iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                        }
                        iVar13 = func_0x822c1278(piVar11,(ulonglong)(uint)piVar11[0x1bb9] + 0x330);
                        iVar15 = func_0x822c1278(piVar11,(ulonglong)*(uint *)(iVar12 + 0x6ee4) +
                                                         0x330);
                        if ((((iVar13 == 0) ||
                             ((*(short *)(iVar13 + 2) != 6 && (*(short *)(iVar13 + 2) != 7)))) &&
                            ((iVar15 == 0 ||
                             ((*(short *)(iVar15 + 2) != 6 && (*(short *)(iVar15 + 2) != 7)))))) ||
                           (piVar11[0x1b0e] != 0)) {
LAB_82e76cac:
                          bVar25 = true;
                        }
                        else {
                          iVar15 = func_0x82b95ed0(iVar13);
                          bVar25 = false;
                          if (iVar15 != 0) goto LAB_82e76cac;
                        }
                        dVar28 = dVar29;
                        if ((piVar11[0xe74] == 0) && (bVar25)) {
                          if ((iVar13 != 0) &&
                             (((*(short *)(iVar13 + 2) == 6 || (*(short *)(iVar13 + 2) == 7)) &&
                              (iVar13 = func_0x82ba4bd8(iVar12), iVar13 != 0)))) {
                            uVar9 = (ulonglong)
                                    (*(uint *)(*(int *)(*(int *)(iVar13 + 0x4c0) + 0x14) + 0x18) >>
                                    5) & 7;
                            uVar20 = uVar9 - 1;
                            if ((uVar20 & 0xffffffff) < 4) {
                              bVar25 = (int)uVar20 != 0;
                              if (uVar9 == 2 && bVar25) {
                                piVar11[0xeb6] = 0x14;
                              }
                              else if (uVar20 == 2 && bVar25) {
                                piVar11[0xeb6] = 0x1e;
                              }
                              else if (bVar25) {
                                piVar11[0xeb6] = 0x28;
                              }
                              else {
                                piVar11[0xeb6] = 10;
                              }
                            }
                            else {
                              piVar11[0xeb6] = 0;
                            }
                            iVar12 = func_0x82ba1240(iVar12,piVar11 + 0xeb4,piVar11[0xeb6]);
                            if (iVar12 == 0) {
                              piVar11[0xeb6] = 0;
                            }
                          }
                          piVar14 = piVar11;
                          if (piVar11[0x1b0e] == 0) {
                            func_0x82c5dce0(piVar11,piVar11 + 0xeb4);
                            dVar28 = dVar29;
                            if (piVar11[0xec8] != 0) {
                              iVar12 = (**(code **)(*piVar11 + 0x120))(piVar11,0x10);
                              dVar29 = (double)*(float *)(iVar12 + 0x30);
                            }
                            uVar3 = piVar11[0xeba];
                            iVar12 = piVar11[0x1bb9];
                            lVar8 = (**(code **)(*piVar11 + 0x17c))(piVar11);
                            lVar8 = (ulonglong)uVar3 - lVar8;
                          }
                          else {
                            if (piVar11[0xeb9] == 0) {
                              if (piVar11[0x1b18] != -1) goto LAB_82e76db0;
                            }
                            else if (piVar11[0x1b18] == -1) {
LAB_82e76db0:
                              iVar12 = (**(code **)(*piVar11 + 0xbc))(piVar11);
                              if ((iVar12 < 0) || (9 < iVar12)) {
                                piVar14 = (int *)0x0;
                              }
                              else {
                                piVar14 = *(int **)((iVar12 + 0x5f) * 4 + DAT_83574a08);
                              }
                            }
                            local_440 = (float)dVar29;
                            local_434 = (float)dVar29;
                            local_450 = 0;
                            local_44c = 0;
                            local_448 = 0;
                            local_444 = 0xffffffff;
                            local_43c = 0;
                            local_438 = 0;
                            local_430 = 8;
                            local_42c = 1;
                            local_428 = 0;
                            local_424 = 0xffffffff;
                            local_420 = 0;
                            local_41c = 0;
                            local_418 = 0;
                            local_414 = 0xffffffff;
                            local_410 = 0xffffffff;
                            local_40c = 0xffffffff;
                            local_408 = 0;
                            local_404 = 0;
                            func_0x82c64728(piVar11,1,&local_450);
                            piVar14[0x1079] = 0;
                            dVar28 = dVar29;
                            if (piVar11[0xec8] != 0) {
                              iVar12 = (**(code **)(*piVar14 + 0x120))(piVar14,0x10);
                              dVar29 = (double)*(float *)(iVar12 + 0x30);
                            }
                            uVar3 = piVar11[0xeba];
                            iVar12 = piVar14[0x1bb9];
                            lVar8 = (**(code **)(*piVar11 + 0x17c))(piVar11);
                            lVar8 = (ulonglong)uVar3 - lVar8;
                          }
                          *(uint *)(iVar12 + 0x56c) = (uint)(lVar8 != 0);
                          func_0x82ba8618(dVar29,piVar14,piVar11 + 0xeb4,lVar8 != 0,
                                          0xffffffffffffffff,0,0);
                        }
                        piVar11[0xf36] = (int)(float)dVar28;
                        piVar11[0xf2f] = 0;
                        piVar11[0xf37] = (int)(float)dVar28;
                        piVar11[0xf30] = 0;
                        piVar11[0xf31] = 0;
                        piVar11[0xf32] = 0;
                        piVar11[0xf33] = 0;
                        piVar11[0xf34] = 0;
                        piVar11[0xf35] = 0;
                        piVar11[0xf38] = 0;
                        piVar11[0xf39] = 0;
                        func_0x82c61318(piVar11);
                      }
                    }
                    else if (piVar11[0x19a1] == 0) {
                      local_210 = (float)dVar29;
                      local_204 = (float)dVar29;
                      local_220[1] = 2;
                      local_220[2] = 0;
                      local_220[3] = 0xffffffff;
                      local_20c = 0;
                      local_208 = 0;
                      local_200 = 8;
                      local_1fc = 1;
                      local_1f8 = 0;
                      local_1f4 = 0xffffffff;
                      local_1f0 = 0;
                      local_1ec = 0;
                      local_1e8 = 0;
                      local_1e4 = 0xffffffff;
                      local_1e0 = 0xffffffff;
                      local_1dc = 0xffffffff;
                      local_1d8 = 0;
                      local_1d4 = 0;
                      local_220[0] = piVar11[0x19a0];
                      func_0x82c5dce0(piVar11,local_220);
                      local_5d0 = (float)dVar29;
                      local_5c4 = (float)dVar29;
                      local_5e0 = 0;
                      local_5dc = 0;
                      local_5d8 = 0;
                      local_5d4 = 0xffffffff;
                      local_5cc = 0;
                      local_5c8 = 0;
                      local_5c0 = 8;
                      local_5bc = 1;
                      local_5b8 = 0;
                      local_5b4 = 0xffffffff;
                      local_5b0 = 0;
                      local_5ac = 0;
                      local_5a8 = 0;
                      local_5a4 = 0xffffffff;
                      local_5a0 = 0xffffffff;
                      local_59c = 0xffffffff;
                      local_598 = 0;
                      local_594 = 0;
                      func_0x82c64728(piVar11,1,&local_5e0);
                      fVar4 = (float)dVar29;
                      fStack_6b4 = (float)dVar29;
                      local_6c8 = 0;
                      uStack_6c4 = 0xffffffff;
                      local_6b8 = 0;
                      local_6b0 = 8;
                      uStack_6ac = 1;
                      local_6a8 = 0;
                      uStack_6a4 = 0xffffffff;
                      local_6a0 = 0;
                      uStack_69c = 0;
                      local_698 = 0;
                      local_694 = 0xffffffff;
                      local_690 = 0xffffffff;
                      local_68c = 0xffffffff;
                      local_688 = 0;
                      local_684 = 0;
                      iVar12 = piVar11[0x1bb9];
                      piVar11[0x1077] = piVar11[0x19a2];
                      FUN_82efcac0(auStack_738,&local_698,0x18);
                      iVar12 = func_0x82c26910(iVar12,local_6d0,CONCAT44(local_6c8,uStack_6c4),
                                               (ulonglong)(uint)fVar4 << 0x20,
                                               CONCAT44(local_6b8,fStack_6b4),
                                               CONCAT44(local_6b0,uStack_6ac),
                                               CONCAT44(local_6a8,uStack_6a4),
                                               CONCAT44(local_6a0,uStack_69c));
                      if (((1 < iVar12) &&
                          (iVar12 = (**(code **)(*piVar11 + 0xbc))(piVar11), -1 < iVar12)) &&
                         ((iVar12 < 10 &&
                          (iVar12 = *(int *)((iVar12 + 0x5f) * 4 + DAT_83574a08), iVar12 != 0)))) {
                        *(int *)(iVar12 + 0x41dc) = piVar11[0x19a2];
                      }
                      local_590[0] = piVar11[0x19a0];
                      local_580 = (float)dVar29;
                      local_574 = (float)dVar29;
                      local_590[1] = 2;
                      local_590[2] = 0;
                      local_590[3] = 0xffffffff;
                      local_57c = 0;
                      local_578 = 0;
                      local_570 = 8;
                      local_56c = 1;
                      local_568 = 0;
                      local_564 = 0xffffffff;
                      local_560 = 0;
                      local_55c = 0;
                      local_558 = 0;
                      local_554 = 0xffffffff;
                      local_550 = 0xffffffff;
                      local_54c = 0xffffffff;
                      local_548 = 0;
                      local_544 = 0;
                      func_0x82ba8618(dVar29,piVar11,local_590);
                    }
                    else {
                      cVar19 = func_0x82904660(piVar11 + 0x1639);
                      if (cVar19 == '\0') {
                        local_4f0[0] = piVar11[0x19a0];
                        local_4d8 = piVar11[0x19a2];
                        local_4e0 = (float)dVar29;
                        local_4f0[1] = 2;
                        local_4d4 = (float)dVar29;
                        local_4f0[2] = 0;
                        local_4f0[3] = 0xffffffff;
                        local_4dc = 0;
                        local_4d0 = 8;
                        local_4cc = 1;
                        local_4c8 = 0;
                        local_4c4 = 0xffffffff;
                        local_4c0 = 0;
                        local_4bc = 0;
                        local_4b8 = 0;
                        local_4b4 = 0xffffffff;
                        local_4b0 = 0xffffffff;
                        local_4ac = 0xffffffff;
                        local_4a8 = 0;
                        local_4a4 = 0;
                        func_0x82ba29f0(dVar29,dVar29,0x4020000000000000,piVar11,local_4f0,
                                        0xffffffff82000000,1,1,local_4d8,0);
                      }
                    }
                  }
                  else {
                    func_0x82c8bcf0(piVar11);
                    iVar12 = func_0x82c1d020(piVar11 + 0x149e);
                    piVar11[0x1455] = iVar12;
                    piVar11[0x1456] = -1;
                    func_0x82dbf430(auStack_180,piVar11[0x154a],piVar14);
                    cVar19 = func_0x82904660(auStack_180);
                    if (cVar19 != '\0') {
                      func_0x82c5dce0(piVar11,auStack_180);
                      local_620 = (float)dVar29;
                      local_630 = 0;
                      local_614 = (float)dVar29;
                      local_62c = 0;
                      local_628 = 0;
                      local_624 = 0xffffffff;
                      local_61c = 0;
                      local_618 = 0;
                      local_610 = 8;
                      local_60c = 1;
                      local_608 = 0;
                      local_604 = 0xffffffff;
                      local_600 = 0;
                      local_5fc = 0;
                      local_5f8 = 0;
                      local_5f4 = 0xffffffff;
                      local_5f0 = 0xffffffff;
                      local_5ec = 0xffffffff;
                      local_5e8 = 0;
                      local_5e4 = 0;
                      func_0x82c64728(piVar11,1,&local_630);
                      func_0x82ba8618((double)local_164,piVar11,auStack_180);
                      func_0x82c1cbc0(piVar11 + 0x1488);
                      func_0x82c1cbc0(piVar11 + 0x1493);
                      func_0x82c1cbc0(piVar11 + 0x149e);
                    }
                    piVar11[0x1cce] = (int)(float)dVar29;
                    piVar11[0x1cd1] = (int)(float)dVar29;
                    *piVar14 = -1;
                    piVar11[0x1ccb] = 2;
                    piVar11[0x1ccc] = 0;
                    piVar11[0x1ccd] = -1;
                    piVar11[0x1cd4] = 0;
                    piVar11[0x1cd7] = 0;
                    piVar11[0x1cd5] = -1;
                    piVar11[0x1cd6] = 0;
                    piVar11[0x1cd8] = 0;
                    piVar11[0x1cd9] = -1;
                    piVar11[0x1cda] = -1;
                    piVar11[0x1cdb] = -1;
                  }
                }
                else {
                  piVar11[0x1455] = (int)uVar21;
                  piVar11[0x1456] = -1;
                  piVar11[0x1457] = 1;
                  func_0x82dbf348(auStack_1d0,piVar11[0x154a],uVar21);
                  cVar19 = func_0x82904660(auStack_1d0);
                  if (cVar19 != '\0') {
                    func_0x82c5dce0(piVar11,auStack_1d0);
                    if (bVar25) {
                      *(undefined4 *)(piVar11[0x1bb9] + 0x56c) = 1;
                    }
                    local_260 = (float)dVar29;
                    local_270 = 0;
                    local_254 = (float)dVar29;
                    local_26c = 0;
                    local_268 = 0;
                    local_264 = 0xffffffff;
                    local_25c = 0;
                    local_258 = 0;
                    local_250 = 8;
                    local_24c = 1;
                    local_248 = 0;
                    local_244 = 0xffffffff;
                    local_240 = 0;
                    local_23c = 0;
                    local_238 = 0;
                    local_234 = 0xffffffff;
                    local_230 = 0xffffffff;
                    local_22c = 0xffffffff;
                    local_228 = 0;
                    local_224 = 0;
                    func_0x82c64728(piVar11,1,&local_270);
                    if (((piVar11[0xca1] == 0) &&
                        (iVar12 = func_0x82b9c870(piVar11,(ulonglong)(uint)piVar11[0x1bb9] + 0x330),
                        iVar12 != 0)) && ((*(uint *)(iVar12 + 0x18) & 0x1f) == 0)) {
                      piVar11[0xca1] = piVar11[0xc91];
                    }
                    func_0x82ba8618((double)local_1b4,piVar11,auStack_1d0);
                    cVar19 = func_0x82904660(piVar11 + 0x1874);
                    if (cVar19 != '\0') {
                      iVar12 = piVar11[0x1bb9];
                      piVar11[0x1878] = *(int *)(iVar12 + 0x390);
                      piVar11[0x1879] = *(int *)(iVar12 + 0x394);
                      piVar11[0x187a] = *(int *)(iVar12 + 0x398);
                      piVar11[0x187b] = *(int *)(iVar12 + 0x39c);
                      piVar11[0x187e] = *(int *)(iVar12 + 0x3a8);
                      piVar11[0x187f] = *(int *)(iVar12 + 0x3ac);
                      piVar11[0x1880] = *(int *)(iVar12 + 0x3b0);
                      piVar11[0x187c] = *(int *)(iVar12 + 0x3a0);
                      piVar11[0x187d] = *(int *)(iVar12 + 0x3a4);
                      piVar11[0x1886] = *(int *)(iVar12 + 0x3c8);
                      piVar11[0x1887] = *(int *)(iVar12 + 0x3cc);
                      piVar11[0x1883] = *(int *)(iVar12 + 0x3bc);
                      piVar11[0x1884] = *(int *)(iVar12 + 0x3c0);
                      piVar11[0x1885] = *(int *)(iVar12 + 0x3c4);
                      FUN_82efcac0((ulonglong)(uint)piVar11[0x1bb9] + 0x380,piVar11 + 0x1874,0x50);
                      piVar11[0x1875] = 0;
                      piVar11[0x1877] = -1;
                    }
                    if (piVar11[0xc5a] != 0) {
                      *(int *)(piVar11[0x1bb9] + 0xbcc) = piVar11[0xc5a];
                      piVar11[0xc5a] = 0;
                    }
                    piVar11[0xc90] = 0;
                    piVar11[0xc93] = 0;
                    func_0x82c1cbc0(piVar11 + 0x1488);
                    func_0x82c1cbc0(piVar11 + 0x1493);
                    func_0x82c1cbc0(piVar11 + 0x149e);
                  }
                }
              }
              else {
                func_0x82d7a6b0(piVar11);
              }
            }
            else {
              func_0x82c8ee98(piVar11);
            }
          }
          else {
            func_0x82c8ecb0(piVar11);
          }
        }
        else {
          func_0x82c8e628(piVar11,iVar13,uVar6);
        }
      }
      else {
        func_0x82d88d08(piVar11);
        piVar11[0xe24] = 0;
        piVar11[0xe25] = 0;
      }
    }
    else {
      (**(code **)(*piVar11 + 0x19c))(piVar11);
    }
  }
  else {
    iVar12 = func_0x82c5c9f8(piVar11,piVar11[0x199],1);
    if (iVar12 != 0) {
      func_0x82c5dce0(iVar12,(ulonglong)(uint)piVar11[0x1bb9] + 0x4fc);
      local_530 = (float)dVar29;
      local_540 = 0;
      local_524 = (float)dVar29;
      local_53c = 0;
      local_538 = 0;
      local_534 = 0xffffffff;
      local_52c = 0;
      local_528 = 0;
      local_520 = 8;
      local_51c = 1;
      local_518 = 0;
      local_514 = 0xffffffff;
      local_510 = 0;
      local_50c = 0;
      local_508 = 0;
      local_504 = 0xffffffff;
      local_500 = 0xffffffff;
      local_4fc = 0xffffffff;
      local_4f8 = 0;
      local_4f4 = 0;
      func_0x82c64728(piVar11,1,&local_540);
      uVar2 = *(undefined4 *)(piVar11[0x1bb9] + 0x56c);
      *(undefined4 *)(*(int *)(iVar12 + 0x6ee4) + 0x56c) = uVar2;
      *(undefined4 *)(iVar12 + 0x41e4) = 0;
      func_0x82ba8618(dVar29,iVar12,(ulonglong)(uint)piVar11[0x1bb9] + 0x4fc,uVar2,
                      0xffffffffffffffff,0,0);
    }
  }
LAB_82e77588:
  piVar11[0x19a0] = -1;
  piVar11[0x19a1] = 0;
  piVar11[0x19a2] = 0;
LAB_82e77594:
  FUN_82efc920();
  return;
}

