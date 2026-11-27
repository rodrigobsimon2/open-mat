// rea decompile_all
// name: entry
// address: 0x82d7b590
// body: available
// range: 0x82d7b590-0x82d7d577 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 3d2a0d7233e677dc49d9cf982aa48c59eaeeabaace37fbebddfada22e50a90af
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_runtime_probe/seeds.tsv (sha256 564a442fc0a35df905c68bcee2c9b85110b43ca8b2c23f5d263658d80300ba49: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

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
  float fStack_88c;
  float fStack_87c;
  ulonglong auStack_870 [2];
  undefined1 auStack_860 [80];
  undefined4 uStack_810;
  undefined4 uStack_80c;
  undefined4 uStack_808;
  undefined4 uStack_804;
  float fStack_800;
  undefined4 uStack_7fc;
  undefined4 uStack_7f8;
  float fStack_7f4;
  undefined4 uStack_7f0;
  undefined4 uStack_7ec;
  undefined4 uStack_7e8;
  undefined4 uStack_7e4;
  undefined4 uStack_7e0;
  undefined4 uStack_7dc;
  undefined4 uStack_7d8;
  undefined4 uStack_7d4;
  undefined4 uStack_7d0;
  undefined4 uStack_7cc;
  undefined4 uStack_7c8;
  undefined4 uStack_7c4;
  undefined4 uStack_7c0;
  undefined4 uStack_7bc;
  undefined4 uStack_7b8;
  undefined4 uStack_7b4;
  float fStack_7b0;
  undefined4 uStack_7ac;
  undefined4 uStack_7a8;
  float fStack_7a4;
  undefined4 uStack_7a0;
  undefined4 uStack_79c;
  undefined4 uStack_798;
  undefined4 uStack_794;
  undefined4 uStack_790;
  undefined4 uStack_78c;
  undefined4 uStack_788;
  undefined4 uStack_784;
  undefined4 uStack_780;
  undefined4 uStack_77c;
  undefined4 uStack_778;
  undefined4 uStack_774;
  undefined4 uStack_770;
  undefined4 uStack_76c;
  undefined4 uStack_768;
  undefined4 uStack_764;
  float fStack_760;
  undefined4 uStack_75c;
  undefined4 uStack_758;
  float fStack_754;
  undefined4 uStack_750;
  undefined4 uStack_74c;
  undefined4 uStack_748;
  undefined4 uStack_744;
  undefined4 uStack_740;
  undefined4 uStack_73c;
  undefined4 uStack_738;
  undefined4 uStack_734;
  undefined4 uStack_730;
  undefined4 uStack_72c;
  undefined4 uStack_728;
  undefined4 uStack_724;
  undefined4 uStack_720;
  undefined4 uStack_71c;
  undefined4 uStack_718;
  undefined4 uStack_714;
  float fStack_710;
  undefined4 uStack_70c;
  undefined4 uStack_708;
  float fStack_704;
  undefined4 uStack_700;
  undefined4 uStack_6fc;
  undefined4 uStack_6f8;
  undefined4 uStack_6f4;
  undefined4 uStack_6f0;
  undefined4 uStack_6ec;
  undefined4 uStack_6e8;
  undefined4 uStack_6e4;
  undefined4 uStack_6e0;
  undefined4 uStack_6dc;
  undefined4 uStack_6d8;
  undefined4 uStack_6d4;
  undefined4 uStack_6d0;
  undefined4 uStack_6cc;
  undefined4 uStack_6c8;
  undefined4 uStack_6c4;
  float fStack_6c0;
  undefined4 uStack_6bc;
  undefined4 uStack_6b8;
  float fStack_6b4;
  undefined4 uStack_6b0;
  undefined4 uStack_6ac;
  undefined4 uStack_6a8;
  undefined4 uStack_6a4;
  undefined4 uStack_6a0;
  undefined4 uStack_69c;
  undefined4 uStack_698;
  undefined4 uStack_694;
  undefined4 uStack_690;
  undefined4 uStack_68c;
  undefined4 uStack_688;
  undefined4 uStack_684;
  float afStack_680 [5];
  undefined4 uStack_66c;
  undefined4 uStack_668;
  float fStack_664;
  undefined4 uStack_660;
  undefined4 uStack_65c;
  undefined4 uStack_658;
  undefined4 uStack_654;
  undefined4 uStack_650;
  undefined4 uStack_64c;
  undefined4 uStack_648;
  undefined4 uStack_644;
  undefined4 uStack_640;
  undefined4 uStack_63c;
  undefined4 uStack_638;
  undefined4 uStack_634;
  undefined4 uStack_630;
  undefined4 uStack_62c;
  undefined4 uStack_628;
  undefined4 uStack_624;
  float fStack_620;
  undefined4 uStack_61c;
  undefined4 uStack_618;
  float fStack_614;
  undefined4 uStack_610;
  undefined4 uStack_60c;
  undefined4 uStack_608;
  undefined4 uStack_604;
  undefined4 uStack_600;
  undefined4 uStack_5fc;
  undefined4 uStack_5f8;
  undefined4 uStack_5f4;
  undefined4 uStack_5f0;
  undefined4 uStack_5ec;
  undefined4 uStack_5e8;
  undefined4 uStack_5e4;
  undefined4 uStack_5e0;
  undefined4 uStack_5dc;
  undefined4 uStack_5d8;
  undefined4 uStack_5d4;
  float fStack_5d0;
  undefined4 uStack_5cc;
  undefined4 uStack_5c8;
  float fStack_5c4;
  undefined4 uStack_5c0;
  undefined4 uStack_5bc;
  undefined4 uStack_5b8;
  undefined4 uStack_5b4;
  undefined4 uStack_5b0;
  undefined4 uStack_5ac;
  undefined4 uStack_5a8;
  undefined4 uStack_5a4;
  undefined4 uStack_5a0;
  undefined4 uStack_59c;
  undefined4 uStack_598;
  undefined4 uStack_594;
  undefined4 uStack_590;
  undefined4 uStack_58c;
  undefined4 uStack_588;
  undefined4 uStack_584;
  float fStack_580;
  undefined4 uStack_57c;
  undefined4 uStack_578;
  float fStack_574;
  undefined4 uStack_570;
  undefined4 uStack_56c;
  undefined4 uStack_568;
  undefined4 uStack_564;
  undefined4 uStack_560;
  undefined4 uStack_55c;
  undefined4 uStack_558;
  undefined4 uStack_554;
  undefined4 uStack_550;
  undefined4 uStack_54c;
  undefined4 uStack_548;
  undefined4 uStack_544;
  undefined4 uStack_540;
  undefined4 uStack_53c;
  undefined4 uStack_538;
  undefined4 uStack_534;
  float fStack_530;
  undefined4 uStack_52c;
  undefined4 uStack_528;
  float fStack_524;
  undefined4 uStack_520;
  undefined4 uStack_51c;
  undefined4 uStack_518;
  undefined4 uStack_514;
  undefined4 uStack_510;
  undefined4 uStack_50c;
  undefined4 uStack_508;
  undefined4 uStack_504;
  undefined4 uStack_500;
  undefined4 uStack_4fc;
  undefined4 uStack_4f8;
  undefined4 uStack_4f4;
  undefined4 uStack_4f0;
  undefined4 uStack_4ec;
  undefined4 uStack_4e8;
  undefined4 uStack_4e4;
  float fStack_4e0;
  undefined4 uStack_4dc;
  undefined4 uStack_4d8;
  float fStack_4d4;
  undefined4 uStack_4d0;
  undefined4 uStack_4cc;
  undefined4 uStack_4c8;
  undefined4 uStack_4c4;
  undefined4 uStack_4c0;
  undefined4 uStack_4bc;
  undefined4 uStack_4b8;
  undefined4 uStack_4b4;
  undefined4 uStack_4b0;
  undefined4 uStack_4ac;
  undefined4 uStack_4a8;
  undefined4 uStack_4a4;
  undefined4 uStack_4a0;
  undefined4 uStack_49c;
  undefined4 uStack_498;
  undefined4 uStack_494;
  float fStack_490;
  undefined4 uStack_48c;
  undefined4 uStack_488;
  float fStack_484;
  undefined4 uStack_480;
  undefined4 uStack_47c;
  undefined4 uStack_478;
  undefined4 uStack_474;
  undefined4 uStack_470;
  undefined4 uStack_46c;
  undefined4 uStack_468;
  undefined4 uStack_464;
  undefined4 uStack_460;
  undefined4 uStack_45c;
  undefined4 uStack_458;
  undefined4 uStack_454;
  undefined4 uStack_450;
  undefined4 uStack_44c;
  undefined4 uStack_448;
  undefined4 uStack_444;
  float fStack_440;
  undefined4 uStack_43c;
  undefined4 uStack_438;
  float fStack_434;
  undefined4 uStack_430;
  undefined4 uStack_42c;
  undefined4 uStack_428;
  undefined4 uStack_424;
  undefined4 uStack_420;
  undefined4 uStack_41c;
  undefined4 uStack_418;
  undefined4 uStack_414;
  undefined4 uStack_410;
  undefined4 uStack_40c;
  undefined4 uStack_408;
  undefined4 uStack_404;
  undefined4 uStack_400;
  undefined4 uStack_3fc;
  undefined4 uStack_3f8;
  undefined4 uStack_3f4;
  float fStack_3f0;
  undefined4 uStack_3ec;
  undefined4 uStack_3e8;
  float fStack_3e4;
  undefined4 uStack_3e0;
  undefined4 uStack_3dc;
  undefined4 uStack_3d8;
  undefined4 uStack_3d4;
  undefined4 uStack_3d0;
  undefined4 uStack_3cc;
  undefined4 uStack_3c8;
  undefined4 uStack_3c4;
  undefined4 uStack_3c0;
  undefined4 uStack_3bc;
  undefined4 uStack_3b8;
  undefined4 uStack_3b4;
  undefined4 uStack_3b0;
  undefined4 uStack_3ac;
  undefined4 uStack_3a8;
  undefined4 uStack_3a4;
  float fStack_3a0;
  undefined4 uStack_39c;
  undefined4 uStack_398;
  float fStack_394;
  undefined4 uStack_390;
  undefined4 uStack_38c;
  undefined4 uStack_388;
  undefined4 uStack_384;
  undefined4 uStack_380;
  undefined4 uStack_37c;
  undefined4 uStack_378;
  undefined4 uStack_374;
  undefined4 uStack_370;
  undefined4 uStack_36c;
  undefined4 uStack_368;
  undefined4 uStack_364;
  undefined4 uStack_360;
  undefined4 uStack_35c;
  undefined4 uStack_358;
  undefined4 uStack_354;
  float fStack_350;
  undefined4 uStack_34c;
  undefined4 uStack_348;
  float fStack_344;
  undefined4 uStack_340;
  undefined4 uStack_33c;
  undefined4 uStack_338;
  undefined4 uStack_334;
  undefined4 uStack_330;
  undefined4 uStack_32c;
  undefined4 uStack_328;
  undefined4 uStack_324;
  undefined4 uStack_320;
  undefined4 uStack_31c;
  undefined4 uStack_318;
  undefined4 uStack_314;
  undefined4 uStack_310;
  undefined4 uStack_30c;
  undefined4 uStack_308;
  undefined4 uStack_304;
  float fStack_300;
  undefined4 uStack_2fc;
  undefined4 uStack_2f8;
  float fStack_2f4;
  undefined4 uStack_2f0;
  undefined4 uStack_2ec;
  undefined4 uStack_2e8;
  undefined4 uStack_2e4;
  undefined4 uStack_2e0;
  undefined4 uStack_2dc;
  undefined4 uStack_2d8;
  undefined4 uStack_2d4;
  undefined4 uStack_2d0;
  undefined4 uStack_2cc;
  undefined4 uStack_2c8;
  undefined4 uStack_2c4;
  undefined4 uStack_2c0;
  undefined4 uStack_2bc;
  undefined4 uStack_2b8;
  undefined4 uStack_2b4;
  float fStack_2b0;
  undefined4 uStack_2ac;
  undefined4 uStack_2a8;
  float fStack_2a4;
  undefined4 uStack_2a0;
  undefined4 uStack_29c;
  undefined4 uStack_298;
  undefined4 uStack_294;
  undefined4 uStack_290;
  undefined4 uStack_28c;
  undefined4 uStack_288;
  undefined4 uStack_284;
  undefined4 uStack_280;
  undefined4 uStack_27c;
  undefined4 uStack_278;
  undefined4 uStack_274;
  undefined4 uStack_270;
  undefined4 uStack_26c;
  undefined4 uStack_268;
  undefined4 uStack_264;
  float fStack_260;
  undefined4 uStack_25c;
  undefined4 uStack_258;
  float fStack_254;
  undefined4 uStack_250;
  undefined4 uStack_24c;
  undefined4 uStack_248;
  undefined4 uStack_244;
  undefined4 uStack_240;
  undefined4 uStack_23c;
  undefined4 uStack_238;
  undefined4 uStack_234;
  undefined4 uStack_230;
  undefined4 uStack_22c;
  undefined4 uStack_228;
  undefined4 uStack_224;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined4 uStack_218;
  undefined4 uStack_214;
  float fStack_210;
  undefined4 uStack_20c;
  undefined4 uStack_208;
  float fStack_204;
  undefined4 uStack_200;
  undefined4 uStack_1fc;
  undefined4 uStack_1f8;
  undefined4 uStack_1f4;
  undefined4 uStack_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 uStack_1e0;
  undefined4 uStack_1dc;
  undefined4 uStack_1d8;
  undefined4 uStack_1d4;
  undefined4 uStack_1d0;
  undefined4 uStack_1cc;
  undefined4 uStack_1c8;
  undefined4 uStack_1c4;
  float fStack_1c0;
  undefined4 uStack_1bc;
  undefined4 uStack_1b8;
  float fStack_1b4;
  undefined4 uStack_1b0;
  undefined4 uStack_1ac;
  undefined4 uStack_1a8;
  undefined4 uStack_1a4;
  undefined4 uStack_1a0;
  undefined4 uStack_19c;
  undefined4 uStack_198;
  undefined4 uStack_194;
  undefined4 uStack_190;
  undefined4 uStack_18c;
  undefined4 uStack_188;
  undefined4 uStack_184;
  int iStack_180;
  int iStack_17c;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined1 auStack_148 [24];
  undefined1 auStack_130 [80];
  undefined1 auStack_e0 [224];
  
  lVar10 = FUN_82efc8e4();
  piVar4 = (int *)lVar10;
  FUN_82efcac0(&iStack_180,(ulonglong)(uint)piVar4[0x1bb9] + 0x330,0x50);
  if (iStack_17c == 3) {
    uVar11 = func_0x82b9c7e8(lVar10,&iStack_180);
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
    iVar14 = func_0x82dbc480(iVar14,CONCAT44(iStack_180,iStack_17c),uStack_178,uStack_170,uStack_168
                             ,uStack_160,uStack_158,uStack_150);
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
      fStack_800 = (float)dVar27;
      fStack_7f4 = (float)dVar27;
      uStack_810 = 0;
      uStack_80c = 0;
      puVar18 = &uStack_810;
      uStack_808 = 0;
      uStack_804 = 0xffffffff;
      uStack_7fc = 0;
      uStack_7f8 = 0;
      uStack_7f0 = 8;
      uStack_7ec = 1;
      uStack_7e8 = 0;
      uStack_7e4 = 0xffffffff;
      uStack_7e0 = 0;
      uStack_7dc = 0;
      uStack_7d8 = 0;
      uStack_7d4 = 0xffffffff;
      uStack_7d0 = 0xffffffff;
      uStack_7cc = 0xffffffff;
      uStack_7c8 = 0;
      uStack_7c4 = 0;
LAB_82d7d008:
      func_0x82ba2510(dVar27,lVar10,puVar18);
      goto LAB_82d7d010;
    }
    sVar2 = *(short *)(iVar13 + 2);
    if ((((sVar2 == 8) || (sVar2 == 9)) || (sVar2 == 6)) || (sVar2 == 7)) {
      sVar2 = *(short *)(iVar13 + 10);
      dVar23 = 1.0;
      auStack_870[0] = (ulonglong)(uRam833c80c0 >> 2);
      dVar26 = (double)(float)(1.0 / (double)auStack_870[0]);
      if ((sVar2 == 600) || (*(short *)(iVar13 + 8) == 500)) {
        func_0x82dbc720(auStack_130,piVar4[0x154a],lVar10);
        cVar17 = func_0x82904660(auStack_130);
        if ((cVar17 == '\0') || (iVar13 = func_0x82b97da0(lVar10), iVar13 == 0)) {
          if ((double)(float)piVar4[0x1097] <= dVar27) {
            fStack_760 = (float)dVar27;
            fStack_754 = (float)dVar27;
            uStack_770 = 0xffffffff;
            uStack_76c = 2;
            uStack_768 = 0;
            uStack_764 = 0xffffffff;
            uStack_75c = 0;
            uStack_758 = 0;
            uStack_750 = 8;
            uStack_74c = 1;
            uStack_748 = 0;
            uStack_744 = 0xffffffff;
            uStack_740 = 0;
            uStack_73c = 0;
            uStack_738 = 0;
            uStack_734 = 0xffffffff;
            uStack_730 = 0xffffffff;
            uStack_72c = 0xffffffff;
            uStack_728 = 0;
            uStack_724 = 0;
            func_0x82ba2348(dVar27,0x4020000000000000,lVar10,&uStack_770,0);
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
          fStack_7b0 = (float)dVar27;
          fStack_7a4 = (float)dVar27;
          uStack_7c0 = 0;
          uStack_7bc = 0;
          puVar18 = &uStack_7c0;
          uStack_7b8 = 0;
          uStack_7b4 = 0xffffffff;
          uStack_7ac = 0;
          uStack_7a8 = 0;
          uStack_7a0 = 8;
          uStack_79c = 1;
          uStack_798 = 0;
          uStack_794 = 0xffffffff;
          uStack_790 = 0;
          uStack_78c = 0;
          uStack_788 = 0;
          uStack_784 = 0xffffffff;
          uStack_780 = 0xffffffff;
          uStack_77c = 0xffffffff;
          uStack_778 = 0;
          uStack_774 = 0;
        }
        else {
          iVar13 = (**(code **)(*piVar4 + 0xbc))(lVar10);
          if (((iVar13 < 0) || (9 < iVar13)) || (*(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08) == 0))
          goto LAB_82d7d010;
          fStack_710 = (float)dVar27;
          fStack_704 = (float)dVar27;
          uStack_720 = 0;
          uStack_71c = 0;
          puVar18 = &uStack_720;
          uStack_718 = 0;
          uStack_714 = 0xffffffff;
          uStack_70c = 0;
          uStack_708 = 0;
          uStack_700 = 8;
          uStack_6fc = 1;
          uStack_6f8 = 0;
          uStack_6f4 = 0xffffffff;
          uStack_6f0 = 0;
          uStack_6ec = 0;
          uStack_6e8 = 0;
          uStack_6e4 = 0xffffffff;
          uStack_6e0 = 0xffffffff;
          uStack_6dc = 0xffffffff;
          uStack_6d8 = 0;
          uStack_6d4 = 0;
        }
        goto LAB_82d7d008;
      }
      dVar25 = (double)(float)piVar4[0x1097];
      if ((1.0 < dVar25) || (dVar25 <= dVar27)) {
        fStack_6c0 = (float)dVar27;
        fStack_6b4 = (float)dVar27;
        uStack_6d0 = 0xffffffff;
        uStack_6cc = 2;
        uStack_6c8 = 0;
        uStack_6c4 = 0xffffffff;
        uStack_6bc = 0;
        uStack_6b8 = 0;
        uStack_6b0 = 8;
        uStack_6ac = 1;
        uStack_6a8 = 0;
        uStack_6a4 = 0xffffffff;
        uStack_6a0 = 0;
        uStack_69c = 0;
        uStack_698 = 0;
        uStack_694 = 0xffffffff;
        uStack_690 = 0xffffffff;
        uStack_68c = 0xffffffff;
        uStack_688 = 0;
        uStack_684 = 0;
        func_0x82ba2348(dVar27,0x4020000000000000,lVar10,&uStack_6d0,0);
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
  if (iStack_180 == 0x17) {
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
    pfVar5 = (float *)((int)auStack_870 + in_r0 & 0xfffffff0);
    *pfVar5 = fVar3 * auVar28._0_4_;
    pfVar5[1] = fVar3 * auVar28._4_4_;
    pfVar5[2] = fVar3 * auVar28._8_4_;
    pfVar5[3] = fVar3 * auVar28._12_4_;
    dVar23 = dVar27;
    if (0.001 < auStack_870[0]._0_4_) {
      dVar27 = (double)FUN_82efda48((double)(float)piVar4[0xc18],(double)(float)piVar4[0xc19]);
      dVar27 = (double)(float)dVar27;
      if (dVar27 < dVar23) {
        dVar27 = (double)(float)(dVar27 + 6.2831854820251465);
      }
    }
    afStack_680[4] = (float)dVar23;
    fStack_664 = (float)dVar23;
    fStack_620 = (float)dVar23;
    fStack_614 = (float)dVar23;
    fStack_5d0 = (float)dVar23;
    fStack_5c4 = (float)dVar23;
    fStack_580 = (float)dVar23;
    afStack_680[0] = 3.36312e-44;
    fStack_574 = (float)dVar23;
    afStack_680[1] = 2.8026e-45;
    fStack_530 = (float)dVar23;
    afStack_680[2] = 0.0;
    afStack_680[3] = -NAN;
    uStack_66c = 0;
    uStack_668 = 0;
    uStack_660 = 8;
    uStack_65c = 1;
    uStack_658 = 0;
    uStack_654 = 0xffffffff;
    uStack_650 = 0;
    uStack_64c = 0;
    uStack_648 = 0;
    uStack_644 = 0xffffffff;
    uStack_640 = 0xffffffff;
    uStack_63c = 0xffffffff;
    uStack_638 = 0;
    uStack_634 = 0;
    uVar1 = (uint)((float)(dVar27 * 4.0) * 0.31830987);
    auStack_870[0] = (ulonglong)(int)uVar1;
    uStack_630 = 0x19;
    uStack_62c = 2;
    uStack_628 = 0;
    uStack_624 = 0xffffffff;
    uStack_61c = 0;
    uStack_618 = 0;
    uStack_610 = 8;
    uStack_60c = 1;
    uStack_608 = 0;
    uStack_604 = 0xffffffff;
    uStack_600 = 0;
    uStack_5fc = 0;
    uStack_5f8 = 0;
    uStack_5f4 = 0xffffffff;
    uStack_5f0 = 0xffffffff;
    uStack_5ec = 0xffffffff;
    uStack_5e8 = 0;
    uStack_5e4 = 0;
    uStack_5e0 = 0x1a;
    uStack_5dc = 2;
    uStack_5d8 = 0;
    uStack_5d4 = 0xffffffff;
    uStack_5cc = 0;
    uStack_5c8 = 0;
    uStack_5c0 = 8;
    uStack_5bc = 1;
    uStack_5b8 = 0;
    uStack_5b4 = 0xffffffff;
    uStack_5b0 = 0;
    uStack_5ac = 0;
    uStack_5a8 = 0;
    uStack_5a4 = 0xffffffff;
    uStack_5a0 = 0xffffffff;
    uStack_59c = 0xffffffff;
    uStack_598 = 0;
    uStack_594 = 0;
    uStack_590 = 0x1b;
    uStack_58c = 2;
    uStack_588 = 0;
    uStack_584 = 0xffffffff;
    fStack_524 = (float)dVar23;
    fStack_4e0 = (float)dVar23;
    fStack_4d4 = (float)dVar23;
    uVar1 = uVar1 & 7;
    fStack_490 = (float)dVar23;
    fStack_484 = (float)dVar23;
    uStack_57c = 0;
    fStack_440 = (float)dVar23;
    uStack_578 = 0;
    fStack_434 = (float)dVar23;
    uStack_570 = 8;
    fStack_3f0 = (float)dVar23;
    uStack_56c = 1;
    fStack_3e4 = (float)dVar23;
    uStack_568 = 0;
    fStack_3a0 = (float)dVar23;
    uStack_564 = 0xffffffff;
    uStack_560 = 0;
    uStack_55c = 0;
    uStack_558 = 0;
    uStack_554 = 0xffffffff;
    uStack_550 = 0xffffffff;
    uStack_54c = 0xffffffff;
    uStack_548 = 0;
    uStack_544 = 0;
    uStack_540 = 0x1c;
    uStack_53c = 2;
    uStack_538 = 0;
    uStack_534 = 0xffffffff;
    uStack_52c = 0;
    uStack_528 = 0;
    uStack_520 = 8;
    uStack_51c = 1;
    uStack_518 = 0;
    uStack_514 = 0xffffffff;
    uStack_510 = 0;
    uStack_50c = 0;
    uStack_508 = 0;
    uStack_504 = 0xffffffff;
    uStack_500 = 0xffffffff;
    uStack_4fc = 0xffffffff;
    uStack_4f8 = 0;
    uStack_4f4 = 0;
    uStack_4f0 = 0x1d;
    uStack_4ec = 2;
    uStack_4e8 = 0;
    uStack_4e4 = 0xffffffff;
    uStack_4dc = 0;
    uStack_4d8 = 0;
    uStack_4d0 = 8;
    uStack_4cc = 1;
    uStack_4c8 = 0;
    uStack_4c4 = 0xffffffff;
    uStack_4c0 = 0;
    uStack_4bc = 0;
    uStack_4b8 = 0;
    uStack_4b4 = 0xffffffff;
    uStack_4b0 = 0xffffffff;
    uStack_4ac = 0xffffffff;
    uStack_4a8 = 0;
    uStack_4a4 = 0;
    uStack_4a0 = 0x1e;
    uStack_49c = 2;
    uStack_498 = 0;
    uStack_494 = 0xffffffff;
    uStack_48c = 0;
    uStack_488 = 0;
    uStack_480 = 8;
    uStack_47c = 1;
    uStack_478 = 0;
    uStack_474 = 0xffffffff;
    uStack_470 = 0;
    uStack_46c = 0;
    uStack_468 = 0;
    uStack_464 = 0xffffffff;
    uStack_460 = 0xffffffff;
    uStack_45c = 0xffffffff;
    fStack_394 = (float)dVar23;
    uStack_458 = 0;
    fStack_350 = (float)dVar23;
    uStack_454 = 0;
    fStack_344 = (float)dVar23;
    uStack_450 = 0x1f;
    fStack_300 = (float)dVar23;
    uStack_44c = 2;
    fStack_2f4 = (float)dVar23;
    uStack_448 = 0;
    fStack_2b0 = (float)dVar23;
    uStack_444 = 0xffffffff;
    fStack_2a4 = (float)dVar23;
    uStack_43c = 0;
    fStack_260 = (float)dVar23;
    uStack_438 = 0;
    fStack_254 = (float)dVar23;
    uStack_430 = 8;
    fStack_210 = (float)dVar23;
    uStack_42c = 1;
    uStack_428 = 0;
    uStack_424 = 0xffffffff;
    uStack_420 = 0;
    uStack_41c = 0;
    uStack_418 = 0;
    uStack_414 = 0xffffffff;
    uStack_410 = 0xffffffff;
    uStack_40c = 0xffffffff;
    uStack_408 = 0;
    uStack_404 = 0;
    uStack_400 = 0x18;
    uStack_3fc = 2;
    uStack_3f8 = 0;
    uStack_3f4 = 0xffffffff;
    uStack_3ec = 0;
    uStack_3e8 = 0;
    uStack_3e0 = 8;
    uStack_3dc = 1;
    uStack_3d8 = 0;
    uStack_3d4 = 0xffffffff;
    uStack_3d0 = 0;
    uStack_3cc = 0;
    uStack_3c8 = 0;
    uStack_3c4 = 0xffffffff;
    uStack_3c0 = 0xffffffff;
    uStack_3bc = 0xffffffff;
    uStack_3b8 = 0;
    uStack_3b4 = 0;
    uStack_3b0 = 0x1f;
    uStack_3ac = 2;
    uStack_3a8 = 0;
    uStack_3a4 = 0xffffffff;
    uStack_39c = 0;
    uStack_398 = 0;
    uStack_390 = 8;
    uStack_38c = 1;
    uStack_388 = 0;
    uStack_384 = 0xffffffff;
    uStack_380 = 0;
    uStack_37c = 0;
    uStack_378 = 0;
    uStack_374 = 0xffffffff;
    uStack_370 = 0xffffffff;
    uStack_36c = 0xffffffff;
    uStack_368 = 0;
    uStack_364 = 0;
    uStack_360 = 0x1e;
    uStack_35c = 2;
    uStack_358 = 0;
    uStack_354 = 0xffffffff;
    uStack_34c = 0;
    uStack_348 = 0;
    uStack_340 = 8;
    uStack_33c = 1;
    uStack_338 = 0;
    uStack_334 = 0xffffffff;
    uStack_330 = 0;
    uStack_32c = 0;
    uStack_328 = 0;
    uStack_324 = 0xffffffff;
    uStack_320 = 0xffffffff;
    fStack_204 = (float)dVar23;
    uStack_310 = 0x1d;
    fStack_1c0 = (float)dVar23;
    fStack_1b4 = (float)dVar23;
    uStack_31c = 0xffffffff;
    uStack_318 = 0;
    uStack_314 = 0;
    uStack_30c = 2;
    uStack_308 = 0;
    uStack_304 = 0xffffffff;
    uStack_2fc = 0;
    uStack_2f8 = 0;
    uStack_2f0 = 8;
    uStack_2ec = 1;
    uStack_2e8 = 0;
    uStack_2e4 = 0xffffffff;
    uStack_2e0 = 0;
    uStack_2dc = 0;
    uStack_2d8 = 0;
    uStack_2d4 = 0xffffffff;
    uStack_2d0 = 0xffffffff;
    uStack_2cc = 0xffffffff;
    uStack_2c8 = 0;
    uStack_2c4 = 0;
    uStack_2c0 = 0x1c;
    uStack_2bc = 2;
    uStack_2b8 = 0;
    uStack_2b4 = 0xffffffff;
    uStack_2ac = 0;
    uStack_2a8 = 0;
    uStack_2a0 = 8;
    uStack_29c = 1;
    uStack_298 = 0;
    uStack_294 = 0xffffffff;
    uStack_290 = 0;
    uStack_28c = 0;
    uStack_288 = 0;
    uStack_284 = 0xffffffff;
    uStack_280 = 0xffffffff;
    uStack_27c = 0xffffffff;
    uStack_278 = 0;
    uStack_274 = 0;
    uStack_270 = 0x1b;
    uStack_26c = 2;
    uStack_268 = 0;
    uStack_264 = 0xffffffff;
    uStack_25c = 0;
    uStack_258 = 0;
    uStack_250 = 8;
    uStack_24c = 1;
    uStack_248 = 0;
    uStack_244 = 0xffffffff;
    uStack_240 = 0;
    uStack_23c = 0;
    uStack_238 = 0;
    uStack_234 = 0xffffffff;
    uStack_230 = 0xffffffff;
    uStack_22c = 0xffffffff;
    uStack_228 = 0;
    uStack_224 = 0;
    uStack_220 = 0x1a;
    uStack_21c = 2;
    uStack_218 = 0;
    uStack_214 = 0xffffffff;
    uStack_20c = 0;
    uStack_208 = 0;
    uStack_200 = 8;
    uStack_1fc = 1;
    uStack_1f8 = 0;
    uStack_1f4 = 0xffffffff;
    uStack_1f0 = 0;
    uStack_1ec = 0;
    uStack_1e8 = 0;
    uStack_1e4 = 0xffffffff;
    uStack_1e0 = 0xffffffff;
    uStack_1dc = 0xffffffff;
    uStack_1d8 = 0;
    uStack_1d4 = 0;
    uStack_1d0 = 0x19;
    uStack_1cc = 2;
    uStack_1c8 = 0;
    uStack_1c4 = 0xffffffff;
    uStack_1bc = 0;
    uStack_1b8 = 0;
    uStack_1b0 = 8;
    uStack_1ac = 1;
    uStack_1a8 = 0;
    uStack_1a4 = 0xffffffff;
    uStack_1a0 = 0;
    uStack_19c = 0;
    uStack_198 = 0;
    uStack_194 = 0xffffffff;
    uStack_190 = 0xffffffff;
    uStack_18c = 0xffffffff;
    uStack_188 = 0;
    uStack_184 = 0;
    lVar12 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    FUN_82efcac0(lVar10 + 0x56b4,afStack_680 + ((uint)(lVar12 != 0) * 8 + uVar1) * 0x14,0x50);
    lVar12 = (**(code **)(*piVar4 + 0x17c))(lVar10);
    iVar13 = uVar1 + 1;
    FUN_82efcac0(lVar10 + 0x5704,
                 afStack_680 + ((uint)(lVar12 != 0) * 8 + iVar13 + (iVar13 >> 3) * -8) * 0x14,0x50);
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
  pfVar5 = (float *)((int)auStack_870 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar3 * auVar28._0_4_;
  pfVar5[1] = fVar3 * auVar28._4_4_;
  pfVar5[2] = fVar3 * auVar28._8_4_;
  pfVar5[3] = fVar3 * auVar28._12_4_;
  dVar23 = dVar27;
  if (0.001 < auStack_870[0]._0_4_) {
    dVar27 = (double)FUN_82efda48((double)(float)piVar4[0xb18],(double)(float)piVar4[0xb19]);
    dVar27 = (double)(float)dVar27;
    if (dVar27 < -9.999999747378752e-05) {
      dVar27 = (double)(float)(dVar27 + 6.2831854820251465);
    }
  }
  auStack_870[0] = (ulonglong)(int)(dVar27 * 1.2732394933700562);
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
          uVar11 = FUN_82e3c7c0(auStack_860,uVar11,uVar1);
          FUN_82efcac0(lVar20,uVar11,0x50);
          uVar11 = (**(code **)(*piVar4 + 0x17c))(lVar10);
          uVar11 = FUN_82e3c7c0(auStack_860,uVar11,uVar7);
        }
        goto LAB_82d7c9c8;
      }
      sVar2 = *(short *)(iVar13 + 6);
      if (sVar2 == 100) {
        if (piVar4[0xb49] < piVar4[0x1a35]) {
          piVar4[0xb49] = piVar4[0x1a35];
          piVar4[0xb4a] = piVar4[0xb4b];
        }
        uVar11 = FUN_82e48918(auStack_860,lVar10,uVar1);
        FUN_82efcac0(lVar20,uVar11,0x50);
        uVar11 = FUN_82e48918(auStack_860,lVar10,uVar7);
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
      if ((uRam8335645c & 1) == 0) {
        iRam83356458 = -1;
        uRam8335645c = uRam8335645c | 1;
      }
      if (*piVar6 == iRam83356458) goto LAB_82d7d060;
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
            fStack_87c = 0.0;
            fStack_88c = pfVar5[-0x20];
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
          else {
            dVar23 = (double)*(float *)(iVar13 + 0x284);
            *(undefined4 *)((int)fVar3 + 0x218) = 0;
            fStack_88c = pfVar5[-0x20];
            fStack_87c = 0.0;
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
          fStack_87c = 0.0;
          *(undefined4 *)((int)pfVar5[0x4ae] + 0x218) = 0;
          fStack_88c = pfVar5[-0x20];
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
            fStack_87c = 0.0;
            fStack_88c = pfVar5[-0x20];
            FUN_82efcac0(auStack_8a8,lVar22 + 0x38,0x18);
            func_0x82c26ac8(dVar23,pfVar5[0x4ae],*(undefined8 *)piVar6,*(undefined8 *)(piVar6 + 2),
                            *(undefined8 *)(piVar6 + 4),*(undefined8 *)(piVar6 + 6),
                            *(undefined8 *)(piVar6 + 8),*(undefined8 *)(piVar6 + 10),
                            *(undefined8 *)(piVar6 + 0xc));
          }
          else {
            dVar23 = (double)*(float *)(iVar13 + 0x284);
            *(undefined4 *)((int)fVar3 + 0x218) = 0;
            fStack_88c = pfVar5[-0x20];
            fStack_87c = 0.0;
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
          fStack_88c = pfVar5[-0x20];
          dVar23 = (double)pfVar5[-0x10];
          fStack_87c = pfVar5[0xb0];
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

