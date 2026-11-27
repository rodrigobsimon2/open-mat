// rea decompile_all
// name: FUN_82d7b590
// address: 0x82d7b590
// body: available
// range: 0x82d7b590-0x82d7d577 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7b590(void)

{
  uint uVar1;
  short sVar2;
  float fVar3;
  int *piVar4;
  float *pfVar5;
  int *piVar6;
  uint uVar7;
  bool bVar8;
  int iVar9;
  int in_r0;
  longlong lVar10;
  undefined8 uVar11;
  int iVar13;
  int iVar14;
  int iVar15;
  longlong lVar12;
  undefined8 *puVar16;
  char cVar17;
  undefined4 *puVar18;
  undefined1 *puVar19;
  longlong lVar20;
  ulonglong uVar21;
  longlong lVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs52 [16];
  undefined1 auVar28 [16];
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  undefined1 auVar29 [16];
  undefined1 auStack_8a8 [28];
  float local_88c;
  float local_87c;
  ulonglong local_870 [2];
  undefined1 auStack_860 [80];
  undefined4 local_810;
  undefined4 local_80c;
  undefined4 local_808;
  undefined4 local_804;
  float local_800;
  undefined4 local_7fc;
  undefined4 local_7f8;
  float local_7f4;
  undefined4 local_7f0;
  undefined4 local_7ec;
  undefined4 local_7e8;
  undefined4 local_7e4;
  undefined4 local_7e0;
  undefined4 local_7dc;
  undefined4 local_7d8;
  undefined4 local_7d4;
  undefined4 local_7d0;
  undefined4 local_7cc;
  undefined4 local_7c8;
  undefined4 local_7c4;
  undefined4 local_7c0;
  undefined4 local_7bc;
  undefined4 local_7b8;
  undefined4 local_7b4;
  float local_7b0;
  undefined4 local_7ac;
  undefined4 local_7a8;
  float local_7a4;
  undefined4 local_7a0;
  undefined4 local_79c;
  undefined4 local_798;
  undefined4 local_794;
  undefined4 local_790;
  undefined4 local_78c;
  undefined4 local_788;
  undefined4 local_784;
  undefined4 local_780;
  undefined4 local_77c;
  undefined4 local_778;
  undefined4 local_774;
  undefined4 local_770;
  undefined4 local_76c;
  undefined4 local_768;
  undefined4 local_764;
  float local_760;
  undefined4 local_75c;
  undefined4 local_758;
  float local_754;
  undefined4 local_750;
  undefined4 local_74c;
  undefined4 local_748;
  undefined4 local_744;
  undefined4 local_740;
  undefined4 local_73c;
  undefined4 local_738;
  undefined4 local_734;
  undefined4 local_730;
  undefined4 local_72c;
  undefined4 local_728;
  undefined4 local_724;
  undefined4 local_720;
  undefined4 local_71c;
  undefined4 local_718;
  undefined4 local_714;
  float local_710;
  undefined4 local_70c;
  undefined4 local_708;
  float local_704;
  undefined4 local_700;
  undefined4 local_6fc;
  undefined4 local_6f8;
  undefined4 local_6f4;
  undefined4 local_6f0;
  undefined4 local_6ec;
  undefined4 local_6e8;
  undefined4 local_6e4;
  undefined4 local_6e0;
  undefined4 local_6dc;
  undefined4 local_6d8;
  undefined4 local_6d4;
  undefined4 local_6d0;
  undefined4 local_6cc;
  undefined4 local_6c8;
  undefined4 local_6c4;
  float local_6c0;
  undefined4 local_6bc;
  undefined4 local_6b8;
  float local_6b4;
  undefined4 local_6b0;
  undefined4 local_6ac;
  undefined4 local_6a8;
  undefined4 local_6a4;
  undefined4 local_6a0;
  undefined4 local_69c;
  undefined4 local_698;
  undefined4 local_694;
  undefined4 local_690;
  undefined4 local_68c;
  undefined4 local_688;
  undefined4 local_684;
  float local_680 [5];
  undefined4 local_66c;
  undefined4 local_668;
  float local_664;
  undefined4 local_660;
  undefined4 local_65c;
  undefined4 local_658;
  undefined4 local_654;
  undefined4 local_650;
  undefined4 local_64c;
  undefined4 local_648;
  undefined4 local_644;
  undefined4 local_640;
  undefined4 local_63c;
  undefined4 local_638;
  undefined4 local_634;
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
  undefined4 local_590;
  undefined4 local_58c;
  undefined4 local_588;
  undefined4 local_584;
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
  undefined4 local_4f0;
  undefined4 local_4ec;
  undefined4 local_4e8;
  undefined4 local_4e4;
  float local_4e0;
  undefined4 local_4dc;
  undefined4 local_4d8;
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
  undefined4 local_310;
  undefined4 local_30c;
  undefined4 local_308;
  undefined4 local_304;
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
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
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
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  float local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  float local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  int local_180;
  int iStack_17c;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined1 auStack_148 [24];
  undefined1 auStack_130 [80];
  undefined1 auStack_e0 [224];
  
  lVar10 = FUN_82efc8e4();
  piVar4 = (int *)lVar10;
  FUN_82efcac0(&local_180,(ulonglong)(uint)piVar4[0x1bb9] + 0x330,0x50);
  if (iStack_17c == 3) {
    uVar11 = func_0x82b9c7e8(lVar10,&local_180);
    iVar13 = func_0x82b97330(lVar10,uVar11);
  }
  else {
    uVar11 = func_0x82b994e8();
    iVar13 = func_0x82b99578(lVar10,uVar11);
  }
  func_0x82b9a790(lVar10 + 0x5654);
  dVar27 = 0.0;
  iVar14 = piVar4[0x154a];
  if (*(int *)(iVar14 + 0x1c) == *(int *)(iVar14 + 0x18)) {
LAB_82d7b6b0:
    iVar14 = (**(code **)(*piVar4 + 0xb8))(lVar10);
    if ((iVar14 == 0) &&
       ((iVar14 = func_0x822c2840(lVar10), iVar14 == 0 ||
        (((sVar2 = *(short *)(iVar14 + 2), sVar2 != 8 && (sVar2 != 9)) &&
         ((sVar2 != 6 && (sVar2 != 7)))))))) {
      piVar4[0x168a] = 0;
      piVar4[0x168c] = -1;
      func_0x82b9d1e0(dVar27,lVar10,0xb);
    }
  }
  else {
    FUN_82efcac0(auStack_8a8,auStack_148,0x18);
    iVar14 = func_0x82dbc480(iVar14,CONCAT44(local_180,iStack_17c),local_178,local_170,local_168,
                             local_160,local_158,local_150);
    iVar15 = func_0x82ba9be8(lVar10);
    if (((((iVar15 == 0) && (dVar23 = (double)func_0x82b97160(lVar10), dVar27 < dVar23)) &&
         (piVar4[0x109d] != 0)) && (piVar4[0x109d] != 0x1c)) || (iVar14 == 0)) goto LAB_82d7b6b0;
    iVar14 = piVar4[0x1bc6];
    *(undefined4 *)(iVar14 + 0x16e0) = 1;
    *(undefined4 *)(iVar14 + 0x16e4) = 1;
  }
  if ((iVar13 == 0) || ((*(short *)(iVar13 + 2) != 2 && (*(short *)(iVar13 + 2) != 3)))) {
    iVar14 = piVar4[0x1bbb];
    *(undefined4 *)(iVar14 + 0x1630) = 0;
    *(undefined4 *)(iVar14 + 0x163c) = 0;
    *(undefined4 *)(iVar14 + 0x1634) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1638) = 0;
    *(undefined4 *)(iVar14 + 0x1608) = 0xffffffff;
    *(float *)(iVar14 + 0x1618) = (float)dVar27;
    *(float *)(iVar14 + 0x1624) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1640) = 0;
    *(float *)(iVar14 + 0x1664) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1644) = 0xffffffff;
    *(float *)(iVar14 + 0x1668) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1648) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x164c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x160c) = 2;
    *(undefined4 *)(iVar14 + 0x1610) = 0;
    *(undefined4 *)(iVar14 + 0x1614) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1658) = 0;
    *(undefined4 *)(iVar14 + 0x165c) = 0;
    *(undefined4 *)(iVar14 + 0x1660) = 0;
    *(float *)(iVar14 + 0x167c) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x166c) = 0xffffffff;
    *(float *)(iVar14 + 0x1688) = (float)dVar27;
    *(float *)(iVar14 + 0x16c8) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1670) = 2;
    *(float *)(iVar14 + 0x16cc) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1674) = 0;
    *(undefined4 *)(iVar14 + 0x1678) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1694) = 0;
    *(undefined4 *)(iVar14 + 0x16a0) = 0;
    *(undefined4 *)(iVar14 + 0x1698) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x169c) = 0;
    *(undefined4 *)(iVar14 + 0x16a4) = 0;
    *(undefined4 *)(iVar14 + 0x16a8) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16ac) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16b0) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16bc) = 0;
    *(undefined4 *)(iVar14 + 0x16c0) = 0;
    *(undefined4 *)(iVar14 + 0x16c4) = 0;
    *(undefined4 *)(iVar14 + 0xbac) = 0xff;
    iVar14 = piVar4[0x1bbc];
    *(undefined4 *)(iVar14 + 0x1608) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x160c) = 2;
    *(undefined4 *)(iVar14 + 0x1610) = 0;
    *(undefined4 *)(iVar14 + 0x1614) = 0xffffffff;
    *(float *)(iVar14 + 0x1618) = (float)dVar27;
    *(float *)(iVar14 + 0x1624) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1630) = 0;
    *(undefined4 *)(iVar14 + 0x163c) = 0;
    *(undefined4 *)(iVar14 + 0x1634) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1638) = 0;
    *(undefined4 *)(iVar14 + 0x1640) = 0;
    *(undefined4 *)(iVar14 + 0x1644) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1648) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x164c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1658) = 0;
    *(undefined4 *)(iVar14 + 0x165c) = 0;
    *(undefined4 *)(iVar14 + 0x1660) = 0;
    *(float *)(iVar14 + 0x1664) = (float)dVar27;
    *(float *)(iVar14 + 0x1668) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x166c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1670) = 2;
    *(undefined4 *)(iVar14 + 0x1674) = 0;
    *(undefined4 *)(iVar14 + 0x1678) = 0xffffffff;
    *(float *)(iVar14 + 0x167c) = (float)dVar27;
    *(float *)(iVar14 + 0x1688) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1694) = 0;
    *(undefined4 *)(iVar14 + 0x16a0) = 0;
    *(undefined4 *)(iVar14 + 0x1698) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x169c) = 0;
    *(undefined4 *)(iVar14 + 0x16a4) = 0;
    *(undefined4 *)(iVar14 + 0x16a8) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16ac) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16b0) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16bc) = 0;
    *(undefined4 *)(iVar14 + 0x16c0) = 0;
    *(undefined4 *)(iVar14 + 0x16c4) = 0;
    *(float *)(iVar14 + 0x16c8) = (float)dVar27;
    *(float *)(iVar14 + 0x16cc) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0xbac) = 0xff;
    iVar14 = piVar4[0x1bbd];
    *(undefined4 *)(iVar14 + 0x1608) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x160c) = 2;
    *(undefined4 *)(iVar14 + 0x1610) = 0;
    *(undefined4 *)(iVar14 + 0x1614) = 0xffffffff;
    *(float *)(iVar14 + 0x1618) = (float)dVar27;
    *(float *)(iVar14 + 0x1624) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1630) = 0;
    *(undefined4 *)(iVar14 + 0x163c) = 0;
    *(undefined4 *)(iVar14 + 0x1634) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1638) = 0;
    *(undefined4 *)(iVar14 + 0x1640) = 0;
    *(undefined4 *)(iVar14 + 0x1644) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1648) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x164c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1658) = 0;
    *(undefined4 *)(iVar14 + 0x165c) = 0;
    *(undefined4 *)(iVar14 + 0x1660) = 0;
    *(float *)(iVar14 + 0x1664) = (float)dVar27;
    *(float *)(iVar14 + 0x1668) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x166c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1670) = 2;
    *(undefined4 *)(iVar14 + 0x1674) = 0;
    *(undefined4 *)(iVar14 + 0x1678) = 0xffffffff;
    *(float *)(iVar14 + 0x167c) = (float)dVar27;
    *(float *)(iVar14 + 0x1688) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1694) = 0;
    *(undefined4 *)(iVar14 + 0x16a0) = 0;
    *(undefined4 *)(iVar14 + 0x1698) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x169c) = 0;
    *(undefined4 *)(iVar14 + 0x16a4) = 0;
    *(undefined4 *)(iVar14 + 0x16a8) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16ac) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16b0) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16bc) = 0;
    *(undefined4 *)(iVar14 + 0x16c0) = 0;
    *(undefined4 *)(iVar14 + 0x16c4) = 0;
    *(float *)(iVar14 + 0x16c8) = (float)dVar27;
    *(float *)(iVar14 + 0x16cc) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0xbac) = 0xff;
    iVar14 = piVar4[0x1bbe];
    *(undefined4 *)(iVar14 + 0x1608) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x160c) = 2;
    *(undefined4 *)(iVar14 + 0x1610) = 0;
    *(undefined4 *)(iVar14 + 0x1614) = 0xffffffff;
    *(float *)(iVar14 + 0x1618) = (float)dVar27;
    *(float *)(iVar14 + 0x1624) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1630) = 0;
    *(undefined4 *)(iVar14 + 0x163c) = 0;
    *(undefined4 *)(iVar14 + 0x1634) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1638) = 0;
    *(undefined4 *)(iVar14 + 0x1640) = 0;
    *(undefined4 *)(iVar14 + 0x1644) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1648) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x164c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1658) = 0;
    *(undefined4 *)(iVar14 + 0x165c) = 0;
    *(undefined4 *)(iVar14 + 0x1660) = 0;
    *(float *)(iVar14 + 0x1664) = (float)dVar27;
    *(float *)(iVar14 + 0x1668) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x166c) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x1670) = 2;
    *(undefined4 *)(iVar14 + 0x1674) = 0;
    *(undefined4 *)(iVar14 + 0x1678) = 0xffffffff;
    *(float *)(iVar14 + 0x167c) = (float)dVar27;
    *(float *)(iVar14 + 0x1688) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0x1694) = 0;
    *(undefined4 *)(iVar14 + 0x16a0) = 0;
    *(undefined4 *)(iVar14 + 0x1698) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x169c) = 0;
    *(undefined4 *)(iVar14 + 0x16a4) = 0;
    *(undefined4 *)(iVar14 + 0x16a8) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16ac) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16b0) = 0xffffffff;
    *(undefined4 *)(iVar14 + 0x16bc) = 0;
    *(undefined4 *)(iVar14 + 0x16c0) = 0;
    *(undefined4 *)(iVar14 + 0x16c4) = 0;
    *(float *)(iVar14 + 0x16c8) = (float)dVar27;
    *(float *)(iVar14 + 0x16cc) = (float)dVar27;
    *(undefined4 *)(iVar14 + 0xbac) = 0xff;
  }
  piVar4[0xb21] = 0;
  piVar4[0xb22] = 0;
  if (iVar13 != 0) {
    if ((*(short *)(iVar13 + 4) == 1) || (*(short *)(iVar13 + 4) == 8)) {
      local_800 = (float)dVar27;
      local_7f4 = (float)dVar27;
      local_810 = 0;
      local_80c = 0;
      puVar18 = &local_810;
      local_808 = 0;
      local_804 = 0xffffffff;
      local_7fc = 0;
      local_7f8 = 0;
      local_7f0 = 8;
      local_7ec = 1;
      local_7e8 = 0;
      local_7e4 = 0xffffffff;
      local_7e0 = 0;
      local_7dc = 0;
      local_7d8 = 0;
      local_7d4 = 0xffffffff;
      local_7d0 = 0xffffffff;
      local_7cc = 0xffffffff;
      local_7c8 = 0;
      local_7c4 = 0;
LAB_82d7d008:
      func_0x82ba2510(dVar27,lVar10,puVar18);
      goto LAB_82d7d010;
    }
    sVar2 = *(short *)(iVar13 + 2);
    if ((((sVar2 == 8) || (sVar2 == 9)) || (sVar2 == 6)) || (sVar2 == 7)) {
      sVar2 = *(short *)(iVar13 + 10);
      dVar23 = 1.0;
      local_870[0] = (ulonglong)(DAT_833c80c0 >> 2);
      dVar26 = (double)(float)(1.0 / (double)local_870[0]);
      if ((sVar2 == 600) || (*(short *)(iVar13 + 8) == 500)) {
        func_0x82dbc720(auStack_130,piVar4[0x154a],lVar10);
        cVar17 = func_0x82904660(auStack_130);
        if ((cVar17 == '\0') || (iVar13 = func_0x82b97da0(lVar10), iVar13 == 0)) {
          if ((double)(float)piVar4[0x1097] <= dVar27) {
            local_760 = (float)dVar27;
            local_754 = (float)dVar27;
            local_770 = 0xffffffff;
            local_76c = 2;
            local_768 = 0;
            local_764 = 0xffffffff;
            local_75c = 0;
            local_758 = 0;
            local_750 = 8;
            local_74c = 1;
            local_748 = 0;
            local_744 = 0xffffffff;
            local_740 = 0;
            local_73c = 0;
            local_738 = 0;
            local_734 = 0xffffffff;
            local_730 = 0xffffffff;
            local_72c = 0xffffffff;
            local_728 = 0;
            local_724 = 0;
            func_0x82ba2348(dVar27,0x4020000000000000,lVar10,&local_770,0);
            goto LAB_82d7d010;
          }
          dVar25 = (double)(float)((double)(float)piVar4[0x1097] - dVar26);
          dVar26 = dVar27;
          if ((dVar27 <= dVar25) && (dVar26 = dVar25, dVar23 < dVar25)) {
            dVar26 = dVar23;
          }
          piVar4[0x1097] = (int)(float)dVar26;
          if (dVar26 < dVar27) {
LAB_82d7cf08:
            func_0x82b9d1e0(dVar27,lVar10,0);
          }
          else {
            if (dVar23 < dVar26) {
              if (dVar26 < dVar27) goto LAB_82d7cf08;
              if (dVar23 < dVar26) {
                dVar26 = dVar23;
              }
            }
            func_0x82b9d1e0(dVar26,lVar10,0);
          }
          goto LAB_82d7d010;
        }
        puVar16 = (undefined8 *)func_0x82b98d40(lVar10,0);
        FUN_82efcac0(auStack_8a8,puVar16 + 7,0x18);
        cVar17 = func_0x82b7be60(auStack_130,*puVar16,puVar16[1],puVar16[2],puVar16[3],puVar16[4],
                                 puVar16[5],puVar16[6]);
        if (cVar17 != '\0') {
          dVar24 = (double)(float)piVar4[0x1097];
          dVar25 = dVar27;
          if ((dVar27 <= dVar24) && (dVar25 = dVar24, dVar23 < dVar24)) {
            dVar25 = dVar23;
          }
          func_0x82ba2348(dVar25,0x4020000000000000,lVar10,auStack_130,0);
        }
        if (dVar23 <= (double)(float)piVar4[0x1097]) goto LAB_82d7d010;
        dVar25 = (double)(float)((double)(float)piVar4[0x1097] + dVar26);
        dVar26 = dVar27;
        if ((dVar27 <= dVar25) && (dVar26 = dVar25, dVar23 < dVar25)) {
          dVar26 = dVar23;
        }
        piVar4[0x1097] = (int)(float)dVar26;
        if (dVar26 < dVar27) {
LAB_82d7ce8c:
          func_0x82b9d1e0(dVar27,lVar10,0);
        }
        else {
          if (dVar23 < dVar26) {
            if (dVar26 < dVar27) goto LAB_82d7ce8c;
            if (dVar23 < dVar26) {
              dVar26 = dVar23;
            }
          }
          func_0x82b9d1e0(dVar26,lVar10,0);
        }
        goto LAB_82d7d010;
      }
      if (((sVar2 == 0x25e) || (sVar2 == 0x26e)) && (*(int *)(piVar4[0x1bb9] + 0x588) != 0)) {
        if (piVar4[0x1b18] == -1) {
          local_7b0 = (float)dVar27;
          local_7a4 = (float)dVar27;
          local_7c0 = 0;
          local_7bc = 0;
          puVar18 = &local_7c0;
          local_7b8 = 0;
          local_7b4 = 0xffffffff;
          local_7ac = 0;
          local_7a8 = 0;
          local_7a0 = 8;
          local_79c = 1;
          local_798 = 0;
          local_794 = 0xffffffff;
          local_790 = 0;
          local_78c = 0;
          local_788 = 0;
          local_784 = 0xffffffff;
          local_780 = 0xffffffff;
          local_77c = 0xffffffff;
          local_778 = 0;
          local_774 = 0;
        }
        else {
          iVar13 = (**(code **)(*piVar4 + 0xbc))(lVar10);
          if (((iVar13 < 0) || (9 < iVar13)) || (*(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08) == 0))
          goto LAB_82d7d010;
          local_710 = (float)dVar27;
          local_704 = (float)dVar27;
          local_720 = 0;
          local_71c = 0;
          puVar18 = &local_720;
          local_718 = 0;
          local_714 = 0xffffffff;
          local_70c = 0;
          local_708 = 0;
          local_700 = 8;
          local_6fc = 1;
          local_6f8 = 0;
          local_6f4 = 0xffffffff;
          local_6f0 = 0;
          local_6ec = 0;
          local_6e8 = 0;
          local_6e4 = 0xffffffff;
          local_6e0 = 0xffffffff;
          local_6dc = 0xffffffff;
          local_6d8 = 0;
          local_6d4 = 0;
        }
        goto LAB_82d7d008;
      }
      dVar25 = (double)(float)piVar4[0x1097];
      if ((1.0 < dVar25) || (dVar25 <= dVar27)) {
        local_6c0 = (float)dVar27;
        local_6b4 = (float)dVar27;
        local_6d0 = 0xffffffff;
        local_6cc = 2;
        local_6c8 = 0;
        local_6c4 = 0xffffffff;
        local_6bc = 0;
        local_6b8 = 0;
        local_6b0 = 8;
        local_6ac = 1;
        local_6a8 = 0;
        local_6a4 = 0xffffffff;
        local_6a0 = 0;
        local_69c = 0;
        local_698 = 0;
        local_694 = 0xffffffff;
        local_690 = 0xffffffff;
        local_68c = 0xffffffff;
        local_688 = 0;
        local_684 = 0;
        func_0x82ba2348(dVar27,0x4020000000000000,lVar10,&local_6d0,0);
        goto LAB_82d7d010;
      }
      dVar25 = (double)(float)(dVar25 - dVar26);
      dVar26 = dVar27;
      if ((dVar27 <= dVar25) && (dVar26 = dVar25, 1.0 < dVar25)) {
        dVar26 = dVar23;
      }
      piVar4[0x1097] = (int)(float)dVar26;
      if (dVar26 < dVar27) {
LAB_82d7cce0:
        func_0x82b9d1e0(dVar27,lVar10,0);
      }
      else {
        if (1.0 < dVar26) {
          if (dVar26 < dVar27) goto LAB_82d7cce0;
          if (1.0 < dVar26) {
            dVar26 = dVar23;
          }
        }
        func_0x82b9d1e0(dVar26,lVar10,0);
      }
      goto LAB_82d7d010;
    }
  }
  if (local_180 == 0x17) {
    auVar29 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    auVar28 = vectorConvertFromSignedFixedPoint128(auVar29,1);
    altv207_13(in_vs32,in_vs43);
    fVar3 = in_register_000103d0 * in_register_000103d0 +
            in_register_000103d4 * in_register_000103d4 +
            in_register_000103d8 * in_register_000103d8;
    auVar29 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
    auVar29 = vectorMultiplyAddFloatingPoint(in_vs32,auVar29,in_vs32);
    vectorConditionalSelect(auVar29,in_vs43,in_vs41);
    pfVar5 = (float *)((int)local_870 + in_r0 & 0xfffffff0);
    *pfVar5 = fVar3 * auVar28._0_4_;
    pfVar5[1] = fVar3 * auVar28._4_4_;
    pfVar5[2] = fVar3 * auVar28._8_4_;
    pfVar5[3] = fVar3 * auVar28._12_4_;
    dVar23 = dVar27;
    if (0.001 < local_870[0]._0_4_) {
      dVar27 = (double)FUN_82efda48((double)(float)piVar4[0xc18],(double)(float)piVar4[0xc19]);
      dVar27 = (double)(float)dVar27;
      if (dVar27 < dVar23) {
        dVar27 = (double)(float)(dVar27 + 6.2831854820251465);
      }
    }
    local_680[4] = (float)dVar23;
    local_664 = (float)dVar23;
    local_620 = (float)dVar23;
    local_614 = (float)dVar23;
    local_5d0 = (float)dVar23;
    local_5c4 = (float)dVar23;
    local_580 = (float)dVar23;
    local_680[0] = 3.36312e-44;
    local_574 = (float)dVar23;
    local_680[1] = 2.8026e-45;
    local_530 = (float)dVar23;
    local_680[2] = 0.0;
    local_680[3] = -NAN;
    local_66c = 0;
    local_668 = 0;
    local_660 = 8;
    local_65c = 1;
    local_658 = 0;
    local_654 = 0xffffffff;
    local_650 = 0;
    local_64c = 0;
    local_648 = 0;
    local_644 = 0xffffffff;
    local_640 = 0xffffffff;
    local_63c = 0xffffffff;
    local_638 = 0;
    local_634 = 0;
    uVar1 = (uint)((float)(dVar27 * 4.0) * 0.31830987);
    local_870[0] = (ulonglong)(int)uVar1;
    local_630 = 0x19;
    local_62c = 2;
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
    local_5e0 = 0x1a;
    local_5dc = 2;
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
    local_590 = 0x1b;
    local_58c = 2;
    local_588 = 0;
    local_584 = 0xffffffff;
    local_524 = (float)dVar23;
    local_4e0 = (float)dVar23;
    local_4d4 = (float)dVar23;
    uVar1 = uVar1 & 7;
    local_490 = (float)dVar23;
    local_484 = (float)dVar23;
    local_57c = 0;
    local_440 = (float)dVar23;
    local_578 = 0;
    local_434 = (float)dVar23;
    local_570 = 8;
    local_3f0 = (float)dVar23;
    local_56c = 1;
    local_3e4 = (float)dVar23;
    local_568 = 0;
    local_3a0 = (float)dVar23;
    local_564 = 0xffffffff;
    local_560 = 0;
    local_55c = 0;
    local_558 = 0;
    local_554 = 0xffffffff;
    local_550 = 0xffffffff;
    local_54c = 0xffffffff;
    local_548 = 0;
    local_544 = 0;
    local_540 = 0x1c;
    local_53c = 2;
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
    local_4f0 = 0x1d;
    local_4ec = 2;
    local_4e8 = 0;
    local_4e4 = 0xffffffff;
    local_4dc = 0;
    local_4d8 = 0;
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
    local_4a0 = 0x1e;
    local_49c = 2;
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
    local_394 = (float)dVar23;
    local_458 = 0;
    local_350 = (float)dVar23;
    local_454 = 0;
    local_344 = (float)dVar23;
    local_450 = 0x1f;
    local_300 = (float)dVar23;
    local_44c = 2;
    local_2f4 = (float)dVar23;
    local_448 = 0;
    local_2b0 = (float)dVar23;
    local_444 = 0xffffffff;
    local_2a4 = (float)dVar23;
    local_43c = 0;
    local_260 = (float)dVar23;
    local_438 = 0;
    local_254 = (float)dVar23;
    local_430 = 8;
    local_210 = (float)dVar23;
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
    local_400 = 0x18;
    local_3fc = 2;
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
    local_3b0 = 0x1f;
    local_3ac = 2;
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
    local_360 = 0x1e;
    local_35c = 2;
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
    local_204 = (float)dVar23;
    local_310 = 0x1d;
    local_1c0 = (float)dVar23;
    local_1b4 = (float)dVar23;
    local_31c = 0xffffffff;
    local_318 = 0;
    local_314 = 0;
    local_30c = 2;
    local_308 = 0;
    local_304 = 0xffffffff;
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
    local_2c0 = 0x1c;
    local_2bc = 2;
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
    local_270 = 0x1b;
    local_26c = 2;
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
    local_220 = 0x1a;
    local_21c = 2;
    local_218 = 0;
    local_214 = 0xffffffff;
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
    local_1d0 = 0x19;
    local_1cc = 2;
    local_1c8 = 0;
    local_1c4 = 0xffffffff;
    local_1bc = 0;
    local_1b8 = 0;
    local_1b0 = 8;
    local_1ac = 1;
    local_1a8 = 0;
    local_1a4 = 0xffffffff;
    local_1a0 = 0;
    local_19c = 0;
    local_198 = 0;
    local_194 = 0xffffffff;
    local_190 = 0xffffffff;
    local_18c = 0xffffffff;
    local_188 = 0;
    local_184 = 0;
    lVar12 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    FUN_82efcac0(lVar10 + 0x56b4,local_680 + ((uint)(lVar12 != 0) * 8 + uVar1) * 0x14,0x50);
    lVar12 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    iVar13 = uVar1 + 1;
    FUN_82efcac0(lVar10 + 0x5704,
                 local_680 + ((uint)(lVar12 != 0) * 8 + iVar13 + (iVar13 >> 3) * -8) * 0x14,0x50);
    piVar4[0x15af] = 0;
    piVar4[0x15c3] = 0;
    piVar4[0x16ed] = 0;
    piVar4[0x16ee] = 0;
    piVar4[0x173d] = 0;
    piVar4[0x173e] = 0;
    dVar27 = dVar23;
    goto LAB_82d7d010;
  }
  if ((iVar13 == 0) || ((*(short *)(iVar13 + 2) != 2 && (*(short *)(iVar13 + 2) != 3))))
  goto LAB_82d7d010;
  auVar29 = vectorSplatImmediateSignedWord128(1);
  vectorSplatImmediateSignedWord128(0);
  auVar28 = vectorConvertFromSignedFixedPoint128(auVar29,1);
  altv207_13(in_vs32,in_vs52);
  fVar3 = in_register_00010390 * in_register_00010390 + in_register_00010394 * in_register_00010394
          + in_register_00010398 * in_register_00010398;
  auVar29 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar29 = vectorMultiplyAddFloatingPoint(in_vs32,auVar29,in_vs32);
  vectorConditionalSelect(auVar29,in_vs43,in_vs41);
  pfVar5 = (float *)((int)local_870 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3 * auVar28._0_4_;
  pfVar5[1] = fVar3 * auVar28._4_4_;
  pfVar5[2] = fVar3 * auVar28._8_4_;
  pfVar5[3] = fVar3 * auVar28._12_4_;
  dVar23 = dVar27;
  if (0.001 < local_870[0]._0_4_) {
    dVar27 = (double)FUN_82efda48((double)(float)piVar4[0xb18],(double)(float)piVar4[0xb19]);
    dVar27 = (double)(float)dVar27;
    if (dVar27 < -9.999999747378752e-05) {
      dVar27 = (double)(float)(dVar27 + 6.2831854820251465);
    }
  }
  local_870[0] = (ulonglong)(int)(dVar27 * 1.2732394933700562);
  uVar1 = (int)(dVar27 * 1.2732394933700562) & 7;
  piVar4[0xb21] = uVar1;
  uVar7 = uVar1 + 1 & 7;
  piVar4[0xb22] = uVar7;
  cVar17 = func_0x82904660((ulonglong)(uint)piVar4[0x1bb9] + 0x380);
  dVar27 = dVar23;
  if (cVar17 != '\0') {
    iVar13 = func_0x822c1278(lVar10,(ulonglong)(uint)piVar4[0x1bb9] + 0x380);
    dVar27 = dVar23;
  }
  FUN_82efcac0(auStack_130,lVar10 + 0x5754,0x50);
  FUN_82efcac0(auStack_e0,lVar10 + 0x57a4,0x50);
  piVar4[0x15ae] = 0;
  piVar4[0x15b0] = -1;
  piVar4[0x15c2] = 0;
  lVar20 = lVar10 + 0x56b4;
  piVar4[0x15c4] = -1;
  lVar12 = lVar10 + 0x5704;
  piVar4[0x15d6] = 0;
  piVar4[0x15d8] = -1;
  piVar4[0x15ea] = 0;
  piVar4[0x15ec] = -1;
  piVar4[0x16ed] = 0;
  piVar4[0x16ee] = 0;
  piVar4[0x16ef] = 0;
  piVar4[0x16f0] = 0;
  iVar14 = (**(code **)(*piVar4 + 0xb8))(lVar10);
  if (iVar14 == 0) {
    if (iVar13 != 0) {
      sVar2 = *(short *)(iVar13 + 4);
      if ((sVar2 != 100) && (sVar2 != 0x68)) {
        if ((sVar2 == 0x65) || (sVar2 == 0x69)) {
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e3b780(auStack_860,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e3b780(auStack_860,uVar11,uVar7);
          FUN_82efcac0(lVar12,uVar11,0x50);
          uVar11 = func_0x82b9e650(auStack_860,lVar10,uVar1);
          FUN_82efcac0(lVar10 + 0x5754,uVar11,0x50);
          uVar11 = func_0x82b9e650(auStack_860,lVar10,uVar7);
          lVar12 = lVar10 + 0x57a4;
        }
        else {
          if ((sVar2 != 200) && (sVar2 != 0xc9)) goto LAB_82d7c7b4;
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e3c7c0(auStack_860,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e3c7c0(auStack_860,uVar11,uVar7);
        }
        goto LAB_82d7c9c8;
      }
      sVar2 = *(short *)(iVar13 + 6);
      if (sVar2 == 100) {
        if (piVar4[0xb49] < piVar4[0x1a35]) {
          piVar4[0xb49] = piVar4[0x1a35];
          piVar4[0xb4a] = piVar4[0xb4b];
        }
        uVar11 = func_0x82e48918(auStack_860,lVar10,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        uVar11 = func_0x82e48918(auStack_860,lVar10,uVar7);
LAB_82d7c6a4:
        FUN_82efcac0(lVar12,uVar11,0x50);
      }
      else {
        if (sVar2 == 0x65) {
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4e170(auStack_860,lVar10,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4e170(auStack_860,lVar10,uVar11,uVar7);
          goto LAB_82d7c6a4;
        }
        if (sVar2 == 0x66) {
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4e6b8(auStack_860,lVar10,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4e6b8(auStack_860,lVar10,uVar11,uVar7);
          goto LAB_82d7c6a4;
        }
        if (sVar2 == 0x67) {
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4ec00(auStack_860,lVar10,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4ec00(auStack_860,lVar10,uVar11,uVar7);
          goto LAB_82d7c6a4;
        }
        if (sVar2 == 0x68) {
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4f148(auStack_860,lVar10,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = func_0x82e4f148(auStack_860,lVar10,uVar11,uVar7);
          goto LAB_82d7c6a4;
        }
      }
      uVar11 = func_0x82b9e650(auStack_860,lVar10,uVar1);
      FUN_82efcac0(lVar10 + 0x5754,uVar11,0x50);
      uVar11 = func_0x82b9e650(auStack_860,lVar10,uVar7);
      lVar12 = lVar10 + 0x57a4;
      goto LAB_82d7c9c8;
    }
LAB_82d7c7b4:
    iVar14 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    if (iVar13 == 0) {
LAB_82d7c7f8:
      iVar14 = (**(code **)(*piVar4 + 0x17c))(lVar10);
      if (iVar13 == 0) goto LAB_82d7c9d0;
      sVar2 = *(short *)(iVar13 + 4);
      iVar13 = sVar2 + -0xca;
      if (iVar14 == 0) {
        iVar13 = sVar2 + -0xcb;
      }
      if ((uint)LZCOUNT(iVar13) >> 5 != 0) goto LAB_82d7c90c;
      if ((sVar2 == 0x65) || (sVar2 == 0x6b)) {
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e3bc98(auStack_860,uVar11,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e3bc98(auStack_860,uVar11,uVar7);
      }
      else {
        if (sVar2 != 0x6c) goto LAB_82d7c9d0;
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e3c1b0(auStack_860,uVar11,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e3c1b0(auStack_860,uVar11,uVar7);
      }
    }
    else {
      if (iVar14 == 0) {
        iVar14 = *(ushort *)(iVar13 + 4) - 0xca;
      }
      else {
        iVar14 = *(ushort *)(iVar13 + 4) - 0xcb;
      }
      if ((uint)LZCOUNT(iVar14) >> 5 == 0) goto LAB_82d7c7f8;
LAB_82d7c90c:
      uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
      uVar11 = func_0x82e3cd00(auStack_860,uVar11,uVar1);
      FUN_82efcac0(lVar20,uVar11,0x50);
      uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
      uVar11 = func_0x82e3cd00(auStack_860,uVar11,uVar7);
    }
LAB_82d7c9c8:
    FUN_82efcac0(lVar12,uVar11,0x50);
  }
  else {
    if (iVar13 != 0) {
      sVar2 = *(short *)(iVar13 + 4);
      if ((sVar2 == 100) || (sVar2 == 0x68)) {
        iVar13 = piVar4[0xe5c];
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e900d8(auStack_860,uVar11,iVar13,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        iVar13 = piVar4[0xe5c];
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e900d8(auStack_860,uVar11,iVar13,uVar7);
      }
      else if ((sVar2 == 0x65) || (sVar2 == 0x69)) {
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e919d0(auStack_860,uVar11,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e919d0(auStack_860,uVar11,uVar7);
      }
      else {
        if ((sVar2 != 200) && (sVar2 != 0xc9)) goto LAB_82d7c338;
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e91b90(auStack_860,uVar11,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
        uVar11 = func_0x82e91b90(auStack_860,uVar11,uVar7);
      }
      goto LAB_82d7c9c8;
    }
LAB_82d7c338:
    iVar14 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    if (iVar13 != 0) {
      if (iVar14 == 0) {
        iVar14 = *(ushort *)(iVar13 + 4) - 0xca;
      }
      else {
        iVar14 = *(ushort *)(iVar13 + 4) - 0xcb;
      }
      if ((uint)LZCOUNT(iVar14) >> 5 == 0) goto LAB_82d7c37c;
LAB_82d7c3c0:
      uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
      uVar11 = func_0x82e92458(auStack_860,uVar11,uVar1);
      FUN_82efcac0(lVar20,uVar11,0x50);
      uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
      uVar11 = func_0x82e92458(auStack_860,uVar11,uVar7);
      goto LAB_82d7c9c8;
    }
LAB_82d7c37c:
    iVar14 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    if (iVar13 != 0) {
      if (iVar14 == 0) {
        iVar13 = *(ushort *)(iVar13 + 4) - 0xcb;
      }
      else {
        iVar13 = *(ushort *)(iVar13 + 4) - 0xca;
      }
      if ((uint)LZCOUNT(iVar13) >> 5 != 0) goto LAB_82d7c3c0;
    }
  }
LAB_82d7c9d0:
  uVar21 = 0;
  dVar26 = 1.0;
  dVar23 = 8.0;
  do {
    lVar12 = (uVar21 + (uVar21 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 + lVar10;
    iVar9 = (int)((uVar21 + 0x170d & 0xffffffff) << 2);
    *(undefined4 *)((int)lVar12 + 0x56bc) = 0;
    *(undefined4 *)((int)((uVar21 + 0x16ed & 0xffffffff) << 2) + (int)piVar4) = 0;
    iVar14 = (int)((uVar21 + 0x173d & 0x3fffffff) << 2);
    *(undefined4 *)(iVar14 + (int)piVar4) = 3;
    iVar15 = (int)((uVar21 + 0x1bbb & 0x3fffffff) << 2);
    iVar13 = *(int *)(iVar15 + (int)piVar4);
    *(float *)(iVar9 + (int)piVar4) = (float)dVar27;
    *(float *)(iVar13 + 0x1c8) = (float)dVar27;
    *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
    iVar13 = *(int *)(iVar15 + (int)piVar4);
    *(undefined4 *)(iVar13 + 0x16e0) = 1;
    *(undefined4 *)(iVar13 + 0x16e4) = 1;
    if ((int)uVar21 == 2) {
      puVar19 = auStack_130;
LAB_82d7ca6c:
      cVar17 = func_0x82904660(puVar19);
      if (cVar17 != '\0') {
        lVar12 = lVar12 + 0x56b4;
        cVar17 = func_0x82904660(lVar12);
        if (cVar17 != '\0') {
          iVar13 = func_0x82b9cd70(lVar10,puVar19,lVar12);
          if (iVar13 == 0) {
            iVar13 = *(int *)(iVar15 + (int)piVar4);
            dVar25 = (double)(*(float *)(iVar13 + 0x1d4) + *(float *)(iVar13 + 0x1d0));
            if (dVar25 < 0.0) {
              dVar25 = dVar27;
            }
            if ((dVar25 < (double)*(float *)(iVar13 + 0x1cc)) &&
               ((double)(float)(dVar25 / (double)*(float *)(iVar13 + 0x1cc)) < dVar26)) {
              *(undefined4 *)(iVar14 + (int)piVar4) = 4;
            }
          }
          else {
            *(undefined4 *)(iVar14 + (int)piVar4) = 4;
            *(float *)(iVar9 + (int)piVar4) = (float)dVar23;
            *(undefined4 *)((int)((uVar21 + 0x175d & 0xffffffff) << 2) + (int)piVar4) = 1;
            *(uint *)(*(int *)(iVar15 + (int)piVar4) + 0x1e0) =
                 *(uint *)(*(int *)(iVar15 + (int)piVar4) + 0x1e0) & 0xfffffffd;
          }
        }
      }
    }
    else if ((int)uVar21 == 3) {
      puVar19 = auStack_e0;
      goto LAB_82d7ca6c;
    }
    uVar21 = uVar21 + 1;
    *(undefined4 *)(*(int *)(iVar15 + (int)piVar4) + 0xbac) = 0x5e;
  } while ((int)uVar21 < 4);
LAB_82d7d010:
  lVar22 = lVar10 + 0x56b4;
  lVar20 = lVar10 + 0x5c34;
  lVar12 = 0x10;
  do {
    piVar6 = (int *)lVar22;
    if (piVar6[1] == 1) {
      if ((DAT_8335645c & 1) == 0) {
        DAT_83356458 = -1;
        DAT_8335645c = DAT_8335645c | 1;
      }
      if (*piVar6 == DAT_83356458) goto LAB_82d7d060;
LAB_82d7d08c:
      bVar8 = true;
    }
    else {
LAB_82d7d060:
      if (((piVar6[1] == 2) && (*piVar6 != -1)) || ((piVar6[1] == 3 && (*piVar6 != 0))))
      goto LAB_82d7d08c;
      bVar8 = false;
    }
    if (bVar8) {
      pfVar5 = (float *)lVar20;
      fVar3 = pfVar5[0x30];
      if (fVar3 != 7.00649e-45) {
        if (fVar3 == 0.0) {
          fVar3 = pfVar5[0x4ae];
          FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
          cVar17 = func_0x82b7be60((int)fVar3 + 0x330,*(undefined8 *)piVar6,
                                   *(undefined8 *)(piVar6 + 2),*(undefined8 *)(piVar6 + 4),
                                   *(undefined8 *)(piVar6 + 6),*(undefined8 *)(piVar6 + 8),
                                   *(undefined8 *)(piVar6 + 10),*(undefined8 *)(piVar6 + 0xc));
          iVar13 = piVar4[0x1bb9];
          if (*(int *)(iVar13 + 0x27c) == -1) {
            if (cVar17 == '\0') {
              if ((*(uint *)(iVar13 + 0x7c) & 2) != 0) {
                (**(code **)(*(int *)pfVar5[0x4ae] + 0x1c))((double)*(float *)(iVar13 + 0x30));
              }
              goto LAB_82d7d554;
            }
            dVar23 = (double)*(float *)(iVar13 + 0x30);
            *(undefined4 *)((int)fVar3 + 0x218) = 0;
            local_87c = 0.0;
            local_88c = pfVar5[-0x20];
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
          else {
            dVar23 = (double)*(float *)(iVar13 + 0x284);
            *(undefined4 *)((int)fVar3 + 0x218) = 0;
            local_88c = pfVar5[-0x20];
            local_87c = 0.0;
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
        }
        else if (fVar3 == 1.4013e-45) {
          fVar3 = pfVar5[0x4ae];
          FUN_82efcac0(auStack_e0,(int)fVar3 + 0x330,0x50);
          FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
          cVar17 = func_0x82b7be60(auStack_e0,*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                                   *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                                   *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                                   *(undefined8 *)(piVar6 + 0xc));
          if ((cVar17 == '\0') &&
             (((piVar4[0x1b0e] == 0 || (*(float *)((int)fVar3 + 0x29c) == pfVar5[-0x20])) &&
              (pfVar5[0x50] == 0.0)))) goto LAB_82d7d554;
          pfVar5[0x50] = 0.0;
          if ((dVar27 < (double)*pfVar5) && ((*(uint *)((int)pfVar5[0x4ae] + 0x1e0) & 2) == 0)) {
            *(float *)((int)pfVar5[0x4ae] + 0x1c8) = *pfVar5;
          }
          local_87c = 0.0;
          *(undefined4 *)((int)pfVar5[0x4ae] + 0x218) = 0;
          local_88c = pfVar5[-0x20];
          dVar23 = (double)pfVar5[-0x10];
          FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
          func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                          *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                          *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                          *(undefined8 *)(piVar6 + 0xc));
        }
        else if (fVar3 == 4.2039e-45) {
          fVar3 = pfVar5[0x4ae];
          FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
          cVar17 = func_0x82b7be60((int)fVar3 + 0x330,*(undefined8 *)piVar6,
                                   *(undefined8 *)(piVar6 + 2),*(undefined8 *)(piVar6 + 4),
                                   *(undefined8 *)(piVar6 + 6),*(undefined8 *)(piVar6 + 8),
                                   *(undefined8 *)(piVar6 + 10),*(undefined8 *)(piVar6 + 0xc));
          iVar13 = piVar4[0x1bb9];
          if (*(int *)(iVar13 + 0x27c) == -1) {
            if (cVar17 == '\0') {
              if (*(float *)((int)fVar3 + 0x30) != *(float *)(iVar13 + 0x30)) {
                (**(code **)(*(int *)pfVar5[0x4ae] + 0x1c))();
              }
              goto LAB_82d7d554;
            }
            dVar23 = (double)*(float *)(iVar13 + 0x30);
            *(undefined4 *)((int)fVar3 + 0x218) = 0;
            local_87c = 0.0;
            local_88c = pfVar5[-0x20];
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
          else {
            dVar23 = (double)*(float *)(iVar13 + 0x284);
            *(undefined4 *)((int)fVar3 + 0x218) = 0;
            local_88c = pfVar5[-0x20];
            local_87c = 0.0;
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
        }
        else {
          if (pfVar5[0x50] == 0.0) goto LAB_82d7d554;
          pfVar5[0x50] = 0.0;
          if ((dVar27 < (double)*pfVar5) && ((*(uint *)((int)pfVar5[0x4ae] + 0x1e0) & 2) == 0)) {
            *(float *)((int)pfVar5[0x4ae] + 0x1c8) = *pfVar5;
          }
          if (pfVar5[0x30] == 5.60519e-45) {
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82b7be60((ulonglong)(uint)pfVar5[0x4ae] + 0x330,*(undefined8 *)piVar6,
                            *(undefined8 *)(piVar6 + 2),*(undefined8 *)(piVar6 + 4),
                            *(undefined8 *)(piVar6 + 6),*(undefined8 *)(piVar6 + 8),
                            *(undefined8 *)(piVar6 + 10),*(undefined8 *)(piVar6 + 0xc));
            iVar13 = piVar4[0x1bb9];
            if (*(int *)(iVar13 + 0x27c) == -1) {
              fVar3 = *(float *)(iVar13 + 0x30);
            }
            else {
              fVar3 = *(float *)(iVar13 + 0x284);
            }
            pfVar5[-0x10] = fVar3;
          }
          iVar13 = piVar6[10];
          *(undefined4 *)((int)pfVar5[0x4ae] + 0x218) = 0;
          local_88c = pfVar5[-0x20];
          dVar23 = (double)pfVar5[-0x10];
          local_87c = pfVar5[0xb0];
          if (iVar13 == 6) {
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c27250(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
          else {
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
        }
        func_0x82ba47a0(lVar10,lVar22);
      }
    }
LAB_82d7d554:
    lVar12 = lVar12 + -1;
    lVar20 = lVar20 + 4;
    lVar22 = lVar22 + 0x50;
    if (lVar12 == 0) {
      return;
    }
  } while( true );
}

