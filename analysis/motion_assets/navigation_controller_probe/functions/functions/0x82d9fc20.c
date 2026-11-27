// rea decompile_all
// name: entry
// address: 0x82d9fc20
// body: available
// range: 0x82d9fc20-0x82d9fea3 inclusive
// range: 0x82da71b4-0x82da7263 inclusive
// range: 0x82da7568-0x82da7beb inclusive
// range: 0x82da80e8-0x82da8133 inclusive
// range: 0x82da90a0-0x82da90b3 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 35d0345e943acbb3b9493e0e748b4cf85274c01cca8bf3b2558900cf9afddf3a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_controller_probe/seeds.tsv (sha256 4d8b1c699af8e57bfc403bcd016e3647542daa18dec47c7365687e9c0c2b5f1e: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void entry(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  float fVar1;
  uint uVar2;
  ulonglong uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  uint *puVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  ulonglong uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  undefined8 uVar16;
  undefined4 uVar17;
  int iVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  undefined4 uStack_648;
  uint uStack_644;
  uint auStack_640 [3];
  uint uStack_634;
  uint auStack_630 [4];
  undefined4 uStack_620;
  undefined4 uStack_61c;
  undefined4 uStack_618;
  uint auStack_614 [2];
  undefined4 uStack_60c;
  undefined4 uStack_608;
  uint uStack_604;
  undefined4 uStack_600;
  undefined4 uStack_5fc;
  undefined4 uStack_5f8;
  uint auStack_5f4 [5];
  undefined4 uStack_5e0;
  undefined4 uStack_5dc;
  undefined4 uStack_5d8;
  uint auStack_5d4 [5];
  undefined4 uStack_5c0;
  undefined4 uStack_5bc;
  undefined4 uStack_5b8;
  uint auStack_5b4 [4];
  uint uStack_5a4;
  uint auStack_5a0 [3];
  uint uStack_594;
  uint auStack_590 [3];
  uint uStack_584;
  uint auStack_580 [3];
  uint uStack_574;
  uint auStack_570 [3];
  uint uStack_564;
  uint auStack_560 [3];
  uint uStack_554;
  uint auStack_550 [3];
  uint uStack_544;
  uint auStack_540 [3];
  uint uStack_534;
  uint auStack_530 [3];
  uint uStack_524;
  uint auStack_520 [3];
  uint uStack_514;
  uint auStack_510 [4];
  undefined4 uStack_500;
  undefined4 uStack_4fc;
  undefined4 uStack_4f8;
  undefined4 uStack_4f4;
  undefined4 uStack_4f0;
  undefined4 uStack_4ec;
  uint auStack_4e8 [3];
  uint uStack_4dc;
  uint auStack_4d8 [3];
  uint uStack_4cc;
  uint auStack_4c8 [3];
  uint uStack_4bc;
  uint auStack_4b8 [3];
  uint uStack_4ac;
  uint auStack_4a8 [3];
  uint uStack_49c;
  uint auStack_498 [3];
  undefined4 uStack_48c;
  undefined4 uStack_488;
  undefined4 uStack_484;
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
  uint auStack_450 [4];
  undefined4 uStack_440;
  undefined4 uStack_43c;
  undefined4 uStack_438;
  undefined4 uStack_434;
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
  uint auStack_3f0 [11];
  undefined4 uStack_3c4;
  uint auStack_3c0 [3];
  undefined4 uStack_3b4;
  uint auStack_3b0 [3];
  undefined4 uStack_3a4;
  uint auStack_3a0 [3];
  undefined4 uStack_394;
  uint auStack_390 [3];
  undefined4 uStack_384;
  uint auStack_380 [3];
  undefined4 uStack_374;
  undefined4 uStack_370;
  undefined4 uStack_36c;
  undefined4 uStack_368;
  undefined4 uStack_364;
  undefined4 uStack_360;
  undefined4 uStack_35c;
  undefined4 uStack_358;
  undefined4 uStack_354;
  undefined4 uStack_350;
  undefined4 uStack_34c;
  undefined4 uStack_348;
  undefined4 uStack_344;
  uint uStack_340;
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
  undefined4 uStack_300;
  undefined4 uStack_2fc;
  undefined4 uStack_2f8;
  undefined4 uStack_2f4;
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
  undefined4 uStack_2b0;
  undefined4 uStack_2ac;
  undefined4 uStack_2a8;
  undefined4 uStack_2a4;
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
  undefined4 uStack_260;
  undefined4 uStack_25c;
  undefined4 uStack_258;
  undefined4 uStack_254;
  undefined4 uStack_250;
  undefined4 uStack_24c;
  undefined4 uStack_248;
  undefined4 uStack_244;
  undefined4 uStack_240;
  undefined4 uStack_23c;
  uint uStack_238;
  undefined4 uStack_234;
  undefined4 uStack_230;
  undefined4 uStack_22c;
  undefined4 uStack_228;
  undefined4 uStack_224;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined4 uStack_218;
  undefined4 uStack_214;
  undefined4 uStack_210;
  undefined4 uStack_20c;
  undefined4 uStack_208;
  undefined4 uStack_204;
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
  undefined4 uStack_1c0;
  undefined4 uStack_1bc;
  undefined4 uStack_1b8;
  undefined4 uStack_1b4;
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
  undefined4 uStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 uStack_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  uint auStack_158 [86];
  
  uVar3 = FUN_82efc8dc();
  piVar9 = (int *)param_3;
  iVar6 = piVar9[0x199];
  iVar5 = 0;
  if ((iVar6 < 0) || (1 < iVar6)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 1) * 4 + iRam83574a68);
  }
  iVar4 = (**(code **)(*piVar9 + 0xbc))(param_3);
  if ((iVar4 < 0) || (1 < iVar4)) {
    iVar4 = 0;
  }
  else {
    iVar4 = *(int *)((iVar4 + 1) * 4 + iRam83574a68);
  }
  uVar2 = *(uint *)(iVar6 + 0x7c4);
  iVar10 = iVar4 + 0xe88;
  iVar18 = iVar6 + 0x778;
  iVar11 = iVar6 + 0xe88;
  iVar13 = (int)uVar3;
  iVar14 = (int)param_2;
  if ((iVar13 == 0xd2) || (iVar13 == 0xd3)) {
    if (-1 < iVar14) goto LAB_82d9fd70;
  }
  else if (iVar13 != 0x21f) {
LAB_82d9fd70:
    if (*(int *)(iVar6 + 0x358c) != 0) {
      piVar9 = (int *)(iVar6 + 0x3590);
      do {
        if (*piVar9 < 0) {
          *(int *)((iVar5 + 0xd64) * 4 + iVar6) = iVar13;
          return;
        }
        iVar5 = iVar5 + 1;
        piVar9 = piVar9 + 1;
      } while (iVar5 < 5);
      return;
    }
    iVar5 = func_0x82ba58f8(param_3);
    if ((iVar5 != 0) && (*(int *)(piVar9[0x1bb9] + 0x580) == 0)) {
      *(int *)(iVar6 + 0x3590) = iVar13;
      *(undefined4 *)(iVar6 + 0x358c) = 1;
      return;
    }
  }
  dVar20 = (double)*(float *)(iVar6 + 0x2ebc);
  uVar12 = 0x1e;
  uVar15 = 0;
  dVar21 = 0.0;
  func_0x82bb4a40(0,0,iVar18);
  func_0x82bb4ad8(dVar21,dVar21,iVar18);
  iVar5 = func_0x82b97298(param_3);
  if (((iVar5 != 0) && (iVar5 = func_0x82b7ac40(iVar11), iVar5 != 0)) && (iVar13 < 0x6a)) {
    if (uVar3 == ((longlong)(iVar13 >> 1) + (ulonglong)(iVar13 < 0 && (uVar3 & 1) != 0) & 0x7fffffff
                 ) << 1) {
      uVar3 = uVar3 + 1;
    }
    else {
      uVar3 = uVar3 - 1;
    }
  }
  uVar16 = 0xfffffffffffffffe;
  iVar5 = (int)uVar3;
  if (iVar5 < 0x6a) {
    uVar16 = func_0x82d9f918(uVar3,param_3,iVar11);
    *(int *)(iVar6 + 0x3984) = iVar5;
  }
  else {
    func_0x82bb4bf0(iVar18,0x36,0,0xffffffffffffffff);
    *(undefined4 *)(iVar6 + 0x3984) = 0xffffffff;
  }
  if (0x95 < iVar5) {
    *(undefined4 *)(iVar6 + 0x764) = 0;
  }
  if (999 < iVar5) goto LAB_82da90a0;
  if (0x135 < iVar5) {
    if (iVar5 < 0x20b) {
      if (iVar5 == 0x20a) {
        *(int *)(iVar6 + 0x3098) = iVar14;
        *(undefined4 *)(iVar6 + 0x309c) = 0;
        *(undefined4 *)(iVar6 + 0x3094) = 1;
        *(undefined4 *)(iVar6 + 0x30a0) = 0xffffffff;
        return;
      }
      if (iVar5 < 0x1f6) {
        if (iVar5 == 0x1f5) {
          func_0x82bb4bf0(iVar18,0x1f,0,0xffffffffffffffff);
          return;
        }
        if (iVar5 < 0x160) {
          if (iVar5 == 0x15f) {
LAB_82da771c:
            *(float *)(iVar6 + 0x2f14) = (float)dVar21;
            *(undefined4 *)(iVar6 + 0x2f10) = 0;
            func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
            func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
            func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
            uStack_25c = 0;
            func_0x82bb4b70(iVar18,&uStack_25c);
            func_0x82bb4a40(dVar21,dVar21,iVar18);
            func_0x82bb4bf0(iVar18,0,0,2);
            func_0x82bb4a40(dVar20,dVar21,iVar18);
            func_0x82bb4bf0(iVar18,0,0,3);
            func_0x82bb4a40(dVar21,dVar21,iVar18);
            if (iRam8333a59c == 1) {
              func_0x82bb4bf0(iVar18,0,0,5);
              func_0x82bb4a40(dVar20,dVar21,iVar18);
              func_0x82bb4bf0(iVar18,0,0,5);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
            }
            func_0x82bb4bf0(iVar18,0,0,3);
            if (iVar5 == 0x15f) {
              func_0x82bb4bf0(iVar18,0x20,0,0xffffffffffffffff);
            }
            iVar5 = *(int *)(iVar6 + 0x3560);
            if ((-2 < iVar5) && (iVar5 < 3)) {
              *(int *)(iVar6 + 0x3560) = iVar5 + 1;
              *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
              return;
            }
          }
          else {
            switch((int)(uVar3 - 0x137)) {
            case 0:
            case 1:
            case 2:
            case 3:
              func_0x82bb4bf0(iVar18,0x15,uVar3 - 0x137,0xffffffffffffffff);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            case 4:
            case 5:
            case 6:
              uVar2 = *(uint *)(&UNK_82151a88 + (int)((uVar3 - 0x13b & 0xffffffff) << 2));
              dVar20 = (double)func_0x8279e090(iVar6 + 0xe50,iVar4 + 0xe50);
              func_0x82bb4bf0(iVar18,0x17,(int)dVar20 << 0x10 | uVar2,0xffffffffffffffff);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            case 7:
            case 8:
            case 0xb:
            case 0xc:
              dVar20 = (double)func_0x8279e090(iVar6 + 0xe50,iVar4 + 0xe50);
              param_2 = ((ulonglong)(uint)(int)dVar20 & 0xffff) << 0x10 | param_2;
              if (iVar5 == 0x13e) {
                func_0x82bb4bf0(iVar18,0x16,param_2,uRam833c80c0);
                func_0x82bb4a40(dVar21,dVar21,iVar18);
                return;
              }
              if (iVar5 == 0x13f) {
                uStack_294 = 0x4000;
                func_0x82bb4b70(iVar18,&uStack_294);
                func_0x82bb4bf0(iVar18,0x17,param_2,uRam833c80c0);
                uStack_28c = 0;
                iVar6 = (int)&uStack_28c;
              }
              else if (iVar5 == 0x142) {
                uStack_284 = 0x800;
                func_0x82bb4b70(iVar18,&uStack_284);
                func_0x82bb4bf0(iVar18,0x16,param_2,10);
                uStack_27c = 0;
                iVar6 = (int)&uStack_27c;
              }
              else {
                if (iVar5 != 0x143) goto LAB_82da7464;
                uStack_274 = 0x2000;
                func_0x82bb4b70(iVar18,&uStack_274);
                func_0x82bb4bf0(iVar18,0x16,param_2,10);
                uStack_26c = 0;
                iVar6 = (int)&uStack_26c;
              }
              func_0x82bb4b70(iVar18,iVar6);
LAB_82da7464:
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            case 9:
              func_0x82bb4bf0(iVar18,0x27,0,param_2);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            case 10:
              func_0x82bb4bf0(iVar18,0x27,1,param_2);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            case 0xd:
              func_0x82bb4bf0(iVar18,0x28,0,param_2);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            case 0xe:
              func_0x82bb4bf0(iVar18,0x28,1,param_2);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              return;
            }
          }
        }
        else if (iVar5 < 0x1f5) {
          if (iVar5 == 500) {
            func_0x82bb4bf0(iVar18,0x1f,1,0xffffffffffffffff);
            return;
          }
          if ((uVar3 - 0x160 & 0xffffffff) < 6) {
            if ((int)(uVar3 - 0x160) == 0) {
LAB_82da788c:
              *(float *)(iVar6 + 0x2f14) = (float)dVar21;
              *(undefined4 *)(iVar6 + 0x2f10) = 0;
              func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
              func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
              func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
              uStack_254 = 0;
              func_0x82bb4b70(iVar18,&uStack_254);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              func_0x82bb4bf0(iVar18,0,0,2);
              func_0x82bb4a40(dVar21,dVar20,iVar18);
              func_0x82bb4bf0(iVar18,0,0,3);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              if (iRam8333a59c == 1) {
                func_0x82bb4bf0(iVar18,0,0,5);
                func_0x82bb4a40(dVar21,dVar20,iVar18);
                func_0x82bb4bf0(iVar18,0,0,5);
                func_0x82bb4a40(dVar21,dVar21,iVar18);
              }
              func_0x82bb4bf0(iVar18,0,0,1);
              if (iVar5 == 0x160) {
                func_0x82bb4bf0(iVar18,0x20,0,0xffffffffffffffff);
              }
              iVar5 = *(int *)(iVar6 + 0x3560);
              if ((-2 < iVar5) && (iVar5 < 3)) {
                *(int *)(iVar6 + 0x3560) = iVar5 + 1;
                *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
                return;
              }
            }
            else {
              if (uVar3 != 0x161) {
                if (uVar3 == 0x162) goto LAB_82da75a0;
                if (uVar3 == 0x163) goto LAB_82da771c;
                if (uVar3 == 0x164) goto LAB_82da788c;
              }
              *(float *)(iVar6 + 0x2f14) = (float)dVar21;
              *(undefined4 *)(iVar6 + 0x2f10) = 0;
              func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
              func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
              func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
              uStack_24c = 0;
              func_0x82bb4b70(iVar18,&uStack_24c);
              dVar20 = (double)(float)(dVar20 * -1.0);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              func_0x82bb4bf0(iVar18,0,0,2);
              func_0x82bb4a40(dVar21,dVar20,iVar18);
              func_0x82bb4bf0(iVar18,0,0,3);
              func_0x82bb4a40(dVar21,dVar21,iVar18);
              if (iRam8333a59c == 1) {
                func_0x82bb4bf0(iVar18,0,0,5);
                func_0x82bb4a40(dVar21,dVar20,iVar18);
                func_0x82bb4bf0(iVar18,0,0,5);
                func_0x82bb4a40(dVar21,dVar21,iVar18);
              }
              func_0x82bb4bf0(iVar18,0,0,1);
              if (iVar5 == 0x161) {
                func_0x82bb4bf0(iVar18,0x20,0,0xffffffffffffffff);
              }
              iVar5 = *(int *)(iVar6 + 0x3560);
              if ((-2 < iVar5) && (iVar5 < 3)) {
                *(int *)(iVar6 + 0x3560) = iVar5 + 1;
                *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
                return;
              }
            }
          }
        }
      }
      else {
        switch(iVar5 + -0x1f6) {
        case 0:
          uStack_244 = 0;
          func_0x82bb4b70(iVar18,&uStack_244);
          func_0x82bb4a40(dVar21,dVar21,iVar18);
          func_0x82bb4ad8(dVar21,dVar21,iVar18);
          return;
        case 1:
          func_0x82bb4a40(dVar20,dVar21,iVar18);
          func_0x82bb4bf0(iVar18,0,0,0x8000);
          func_0x82bb4a40(dVar21,dVar21,iVar18);
          uStack_23c = 0;
          func_0x82bb4b70(iVar18,&uStack_23c);
          return;
        case 2:
          func_0x82bb4a40(-dVar20,dVar21,iVar18);
          func_0x82bb4bf0(iVar18,0,0,0x8000);
          func_0x82bb4a40(dVar21,dVar21,iVar18);
          uStack_234 = 0;
          func_0x82bb4b70(iVar18,&uStack_234);
          return;
        case 3:
          func_0x82bb4a40(dVar21,dVar20,iVar18);
          func_0x82bb4bf0(iVar18,0,0,0x8000);
          func_0x82bb4a40(dVar21,dVar21,iVar18);
          uStack_22c = 0;
          func_0x82bb4b70(iVar18,&uStack_22c);
          return;
        case 4:
          func_0x82bb4a40(dVar21,-dVar20,iVar18);
          func_0x82bb4bf0(iVar18,0,0,0x8000);
          func_0x82bb4a40(dVar21,dVar21,iVar18);
          uStack_224 = 0;
          func_0x82bb4b70(iVar18,&uStack_224);
          return;
        case 5:
          uStack_21c = 0x4000;
          func_0x82bb4b70(iVar18,&uStack_21c);
          return;
        case 6:
          func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
          uStack_214 = 0x800;
          func_0x82bb4b70(iVar18,&uStack_214);
          func_0x82bb4bf0(iVar18,0xd,0,0xffffffffffffffff);
          uStack_20c = 0;
          func_0x82bb4b70(iVar18,&uStack_20c);
          return;
        case 7:
          func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
          uStack_204 = 0x2000;
          func_0x82bb4b70(iVar18,&uStack_204);
          func_0x82bb4bf0(iVar18,0xd,0,0xffffffffffffffff);
          uStack_1fc = 0;
          func_0x82bb4b70(iVar18,&uStack_1fc);
          return;
        case 8:
          func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
          func_0x82bb4bf0(iVar18,0x22,0,0x8000);
          return;
        case 9:
          func_0x82bb4bf0(iVar18,0x23,0,0xffffffffffffffff);
          return;
        case 10:
          func_0x82bb4ad8(dVar21,-dVar20,iVar18);
          func_0x82bb4bf0(iVar18,0,0,0x8000);
          func_0x82bb4ad8(dVar21,dVar21,iVar18);
          uStack_1f4 = 0;
          func_0x82bb4b70(iVar18,&uStack_1f4);
          return;
        case 0xb:
          func_0x82bb4bf0(iVar18,0x24,0,0xffffffffffffffff);
          return;
        case 0xc:
          func_0x82bb4bf0(iVar18,0x25,0,0xffffffffffffffff);
          return;
        case 0xd:
          uVar3 = func_0x827a89e8(0);
          uVar16 = func_0x827a47f8((double)((float)(uVar3 & 3) * 1.5707964));
          uStack_1ec = 0x400;
          func_0x82bb4b70(iVar18,&uStack_1ec);
          dVar20 = (double)FUN_82efdc58(uVar16);
          dVar19 = (double)(float)dVar20;
          dVar20 = (double)FUN_82efdb78(uVar16);
          func_0x82bb4ad8((double)(float)dVar20,dVar19,iVar18);
          func_0x82bb4bf0(iVar18,0,0,10);
          func_0x82bb4ad8(dVar21,dVar21,iVar18);
          uStack_1e4 = 0;
          func_0x82bb4b70(iVar18,&uStack_1e4);
          return;
        case 0xe:
          func_0x82bb4a40(-dVar20,dVar21,iVar18);
          func_0x82bb4bf0(iVar18,0x26,0,0x8000);
          func_0x82bb4a40(dVar21,dVar21,iVar18);
          uStack_1dc = 0;
          func_0x82bb4b70(iVar18,&uStack_1dc);
          return;
        case 0xf:
          goto LAB_82da6670;
        }
      }
    }
    else {
      switch(iVar5 + -0x20b) {
      case 0:
        func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
        func_0x82bb4bf0(iVar18,0x2d,0,param_2);
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        return;
      case 1:
        uStack_174 = 0x8000;
        func_0x82bb4b70(iVar18,&uStack_174);
        func_0x82bb4bf0(iVar18,0,0,param_2);
        uStack_16c = 0;
        func_0x82bb4b70(iVar18,&uStack_16c);
        func_0x82bb4bf0(iVar18,0,0,5);
        return;
      case 2:
        if (dVar20 <= dVar21) {
          if (iVar14 == 1) {
            func_0x82bb56d8(iVar6,2,2);
            func_0x82bb4bf0(iVar18,0,0,0x1e);
            func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
            auStack_158[5] = 0x40;
            func_0x82bb4b70(iVar18,auStack_158 + 5);
            func_0x82bb4bf0(iVar18,0,0,7);
            auStack_158[7] = 0;
            func_0x82bb4b70(iVar18,auStack_158 + 7);
            func_0x82bb4bf0(iVar18,0,0,1);
            *(undefined4 *)(iVar6 + 0x764) = 1;
            return;
          }
          func_0x82bb56d8(iVar6,2,0);
          func_0x82bb4bf0(iVar18,0,0,0x1e);
          func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
          auStack_158[9] = 0x20;
          func_0x82bb4b70(iVar18,auStack_158 + 9);
          func_0x82bb4bf0(iVar18,0,0,7);
          auStack_158[0xb] = 0;
          func_0x82bb4b70(iVar18,auStack_158 + 0xb);
          func_0x82bb4bf0(iVar18,0,0,1);
          *(undefined4 *)(iVar6 + 0x764) = 1;
          return;
        }
        if (iVar14 == 1) {
          func_0x82bb56d8(iVar6,2,0);
          func_0x82bb4bf0(iVar18,0,0,0x1e);
          func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
          uStack_164 = 0x40;
          func_0x82bb4b70(iVar18,&uStack_164);
          func_0x82bb4bf0(iVar18,0,0,7);
          uStack_15c = 0;
          func_0x82bb4b70(iVar18,&uStack_15c);
          func_0x82bb4bf0(iVar18,0,0,1);
          *(undefined4 *)(iVar6 + 0x764) = 1;
          return;
        }
        func_0x82bb56d8(iVar6,2,2);
        func_0x82bb4bf0(iVar18,0,0,0x1e);
        func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
        auStack_158[1] = 0x20;
        func_0x82bb4b70(iVar18,auStack_158 + 1);
        func_0x82bb4bf0(iVar18,0,0,7);
        auStack_158[3] = 0;
        func_0x82bb4b70(iVar18,auStack_158 + 3);
        func_0x82bb4bf0(iVar18,0,0,1);
        *(undefined4 *)(iVar6 + 0x764) = 1;
        return;
      case 3:
        *(int *)(iVar6 + 0x30cc) = iVar14;
        *(undefined4 *)(iVar6 + 0x30c8) = 1;
        return;
      case 4:
        auStack_158[0x1d] = 1;
        func_0x82bb4b70(iVar18,auStack_158 + 0x1d);
        func_0x82bb4bf0(iVar18,0,0,3);
        auStack_158[0x1f] = 0;
        func_0x82bb4b70(iVar18,auStack_158 + 0x1f);
        func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
        return;
      case 5:
        auStack_158[0x21] = 8;
        func_0x82bb4b70(iVar18,auStack_158 + 0x21);
        func_0x82bb4bf0(iVar18,0,0,3);
        auStack_158[0x23] = 0;
        func_0x82bb4b70(iVar18,auStack_158 + 0x23);
        func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
        return;
      case 6:
        auStack_158[0x25] = 2;
        func_0x82bb4b70(iVar18,auStack_158 + 0x25);
        func_0x82bb4bf0(iVar18,0,0,3);
        auStack_158[0x27] = 0;
        func_0x82bb4b70(iVar18,auStack_158 + 0x27);
        func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
        return;
      case 7:
        auStack_158[0x29] = 4;
        func_0x82bb4b70(iVar18,auStack_158 + 0x29);
        func_0x82bb4bf0(iVar18,0,0,3);
        auStack_158[0x2b] = 0;
        func_0x82bb4b70(iVar18,auStack_158 + 0x2b);
        func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
        return;
      case 8:
        *(int *)(iVar6 + 0x30a0) = iVar14;
        *(undefined4 *)(iVar6 + 0x3094) = 0;
        *(undefined4 *)(iVar6 + 0x309c) = 1;
        *(undefined4 *)(iVar6 + 0x3098) = 0xffffffff;
        return;
      case 9:
        *(int *)(iVar6 + 0x30ac) = iVar14;
        return;
      case 10:
        if (iVar14 < 1) {
          *(undefined4 *)(iVar6 + 0x3970) = 0xf;
        }
        else {
          *(int *)(iVar6 + 0x3970) = iVar14;
        }
        func_0x82bb4bf0(iVar18,0x3d,0xd,0xffffffffffffffff);
        return;
      case 0xb:
        if (iVar14 < 1) {
          *(undefined4 *)(iVar6 + 0x3970) = 0xf;
        }
        else {
          *(int *)(iVar6 + 0x3970) = iVar14;
        }
        func_0x82bb4bf0(iVar18,0x3d,0x11,0xffffffffffffffff);
        return;
      case 0xc:
        *(int *)(iVar6 + 0x3584) = iVar14;
        return;
      case 0xd:
        if (piVar9[0x109b] != 0) {
          if (dVar20 == 1.0) {
            uVar16 = 0xb;
          }
          else {
            if (dVar20 != -1.0) goto LAB_82da8fa4;
            uVar16 = 9;
          }
          func_0x82bb4bf0(iVar18,0x35,uVar16,0xffffffffffffffff);
        }
LAB_82da8fa4:
        func_0x82bb4bf0(iVar18,0x3a,0,0xffffffffffffffff);
        return;
      case 0xe:
        iVar5 = func_0x82c8be68(param_3);
        uVar3 = param_3;
        if (*(int *)(iVar5 + 0x130) == 0) {
          uVar3 = (ulonglong)uVar2;
        }
        iVar5 = func_0x82c8be68(uVar3);
        if (iVar5 != 0) {
          dVar19 = (double)*(float *)(iVar5 + 0xa8);
          dVar21 = (double)*(float *)(iVar5 + 0xdc);
          iVar5 = func_0x82c8be68(param_3);
          dVar20 = (double)(*(float *)(iVar6 + 0x2fc4) * 2.0);
          if (*(int *)(iVar5 + 0x130) != 0) {
            dVar20 = (double)func_0x827a47f8((double)(float)(dVar19 * 0.01745329238474369 - dVar20))
            ;
            *(float *)(iVar6 + 0x2fc0) = (float)dVar20;
            return;
          }
          dVar20 = (double)func_0x827a47f8((double)(float)(dVar21 * 0.01745329238474369 - dVar20));
          *(float *)(iVar6 + 0x2fc0) = (float)dVar20;
          return;
        }
        break;
      case 0xf:
        func_0x82bb4ee8(iVar6);
        func_0x82d97778(0xffffffffffffffff,param_2);
        return;
      case 0x10:
        func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
        uStack_1d4 = 0;
        func_0x82bb4b70(iVar18,&uStack_1d4);
        iVar5 = func_0x82e982e0();
        uStack_1cc = 0x400;
        if (iVar5 != 0x800000) {
          uStack_1cc = 0x800;
        }
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,2);
        func_0x82bb4b70(iVar18,&uStack_1cc);
        func_0x82bb4a40(dVar20,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        uStack_1c4 = 0;
        func_0x82bb4b70(iVar18,&uStack_1c4);
        func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
        iVar5 = *(int *)(iVar6 + 0x3560);
        if ((-2 < iVar5) && (iVar5 < 3)) {
          *(int *)(iVar6 + 0x3560) = iVar5 + 1;
          *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
          *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
        }
        func_0x82bb4bf0(iVar18,0x37,0,param_2);
        *(int *)(iVar6 + 0x2f28) = iVar14;
        *(undefined4 *)((*(int *)(iVar6 + 0x2f60) + 0xbce) * 4 + iVar6) = 0;
        if (*(int *)(iVar6 + 0x2f60) < 9) {
          *(int *)(iVar6 + 0x2f60) = *(int *)(iVar6 + 0x2f60) + 1;
          return;
        }
        break;
      case 0x11:
        func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
        uStack_1bc = 0;
        func_0x82bb4b70(iVar18,&uStack_1bc);
        iVar5 = func_0x82e982e0();
        uStack_1b4 = 0x400;
        if (iVar5 != 0x800000) {
          uStack_1b4 = 0x800;
        }
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,2);
        func_0x82bb4b70(iVar18,&uStack_1b4);
        func_0x82bb4a40(-dVar20,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        uStack_1ac = 0;
        func_0x82bb4b70(iVar18,&uStack_1ac);
        func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
        iVar5 = *(int *)(iVar6 + 0x3560);
        if ((-2 < iVar5) && (iVar5 < 3)) {
          *(int *)(iVar6 + 0x3560) = iVar5 + 1;
          *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
          *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
        }
        func_0x82bb4bf0(iVar18,0x37,0,param_2);
        *(int *)(iVar6 + 0x2f2c) = iVar14;
        *(undefined4 *)((*(int *)(iVar6 + 0x2f60) + 0xbce) * 4 + iVar6) = 1;
        if (*(int *)(iVar6 + 0x2f60) < 9) {
          *(int *)(iVar6 + 0x2f60) = *(int *)(iVar6 + 0x2f60) + 1;
          return;
        }
        break;
      case 0x12:
        func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
        uStack_1a4 = 0;
        func_0x82bb4b70(iVar18,&uStack_1a4);
        iVar5 = func_0x82e982e0();
        uStack_19c = 0x400;
        if (iVar5 != 0x800000) {
          uStack_19c = 0x800;
        }
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,2);
        func_0x82bb4b70(iVar18,&uStack_19c);
        func_0x82bb4a40(dVar21,dVar20,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        uStack_194 = 0;
        func_0x82bb4b70(iVar18,&uStack_194);
        func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
        iVar5 = *(int *)(iVar6 + 0x3560);
        if ((-2 < iVar5) && (iVar5 < 3)) {
          *(int *)(iVar6 + 0x3560) = iVar5 + 1;
          *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
          *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
        }
        func_0x82bb4bf0(iVar18,0x37,0,param_2);
        *(int *)(iVar6 + 0x2f30) = iVar14;
        *(undefined4 *)((*(int *)(iVar6 + 0x2f60) + 0xbce) * 4 + iVar6) = 2;
        if (*(int *)(iVar6 + 0x2f60) < 9) {
          *(int *)(iVar6 + 0x2f60) = *(int *)(iVar6 + 0x2f60) + 1;
          return;
        }
        break;
      case 0x13:
        func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
        uStack_18c = 0;
        func_0x82bb4b70(iVar18,&uStack_18c);
        iVar5 = func_0x82e982e0();
        uStack_184 = 0x400;
        if (iVar5 != 0x800000) {
          uStack_184 = 0x800;
        }
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,2);
        func_0x82bb4b70(iVar18,&uStack_184);
        func_0x82bb4a40(dVar21,-dVar20,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        func_0x82bb4a40(dVar21,dVar21,iVar18);
        func_0x82bb4bf0(iVar18,0,0,1);
        uStack_17c = 0;
        func_0x82bb4b70(iVar18,&uStack_17c);
        func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
        iVar5 = *(int *)(iVar6 + 0x3560);
        if ((-2 < iVar5) && (iVar5 < 3)) {
          *(int *)(iVar6 + 0x3560) = iVar5 + 1;
          *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
          *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
        }
        func_0x82bb4bf0(iVar18,0x37,0,param_2);
        *(int *)(iVar6 + 0x2f34) = iVar14;
        *(undefined4 *)((*(int *)(iVar6 + 0x2f60) + 0xbce) * 4 + iVar6) = 3;
        if (*(int *)(iVar6 + 0x2f60) < 9) {
          *(int *)(iVar6 + 0x2f60) = *(int *)(iVar6 + 0x2f60) + 1;
          return;
        }
        break;
      case 0x14:
        *(float *)(iVar6 + 0x2f14) = (float)dVar21;
        uVar17 = 3;
        goto LAB_82da909c;
      case 0x15:
        if (dVar20 <= dVar21) {
          if (iVar14 == 1) {
            func_0x82bb56d8(iVar6,2,2);
            func_0x82bb4bf0(iVar18,0,0,0x1e);
            func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
            auStack_158[0x15] = 0x1040;
            func_0x82bb4b70(iVar18,auStack_158 + 0x15);
            func_0x82bb4bf0(iVar18,0,0,7);
            auStack_158[0x17] = 0;
            func_0x82bb4b70(iVar18,auStack_158 + 0x17);
            func_0x82bb4bf0(iVar18,0,0,1);
            *(undefined4 *)(iVar6 + 0x764) = 1;
            return;
          }
          func_0x82bb56d8(iVar6,2,0);
          func_0x82bb4bf0(iVar18,0,0,0x1e);
          func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
          auStack_158[0x19] = 0x1020;
          func_0x82bb4b70(iVar18,auStack_158 + 0x19);
          func_0x82bb4bf0(iVar18,0,0,7);
          auStack_158[0x1b] = 0;
          func_0x82bb4b70(iVar18,auStack_158 + 0x1b);
          func_0x82bb4bf0(iVar18,0,0,1);
          *(undefined4 *)(iVar6 + 0x764) = 1;
          return;
        }
        if (iVar14 == 1) {
          func_0x82bb56d8(iVar6,2,0);
          func_0x82bb4bf0(iVar18,0,0,0x1e);
          func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
          auStack_158[0xd] = 0x1040;
          func_0x82bb4b70(iVar18,auStack_158 + 0xd);
          func_0x82bb4bf0(iVar18,0,0,7);
          auStack_158[0xf] = 0;
          func_0x82bb4b70(iVar18,auStack_158 + 0xf);
          func_0x82bb4bf0(iVar18,0,0,1);
          *(undefined4 *)(iVar6 + 0x764) = 1;
          return;
        }
        func_0x82bb56d8(iVar6,2,2);
        func_0x82bb4bf0(iVar18,0,0,0x1e);
        func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
        auStack_158[0x11] = 0x1020;
        func_0x82bb4b70(iVar18,auStack_158 + 0x11);
        func_0x82bb4bf0(iVar18,0,0,7);
        auStack_158[0x13] = 0;
        func_0x82bb4b70(iVar18,auStack_158 + 0x13);
        func_0x82bb4bf0(iVar18,0,0,1);
        *(undefined4 *)(iVar6 + 0x764) = 1;
        return;
      }
    }
    goto LAB_82da90a0;
  }
  if (0x12f < iVar5) {
    uVar2 = *(uint *)(&UNK_82151a94 + (int)((uVar3 - 0x130 & 0xffffffff) << 2));
    dVar20 = (double)func_0x8279e090(iVar6 + 0xe50,iVar4 + 0xe50);
    func_0x82bb4bf0(iVar18,0x16,(int)dVar20 << 0x10 | uVar2,0xffffffffffffffff);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    return;
  }
  switch(iVar5) {
  case 0:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_158[0] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_158);
    func_0x82bb4bf0(iVar18,0,0,7);
    auStack_158[0x2d] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x2d);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 1:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_640[0] = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,auStack_640);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_370 = 0;
    func_0x82bb4b70(iVar18,&uStack_370);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 2:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_640[2] = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,auStack_640 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_208 = 0;
    func_0x82bb4b70(iVar18,&uStack_208);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 3:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_630[0] = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,auStack_630);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_368 = 0;
    func_0x82bb4b70(iVar18,&uStack_368);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 4:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5b4[3] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_5b4 + 3);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0x28] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x28);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 5:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5a0[0] = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,auStack_5a0);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_320 = 0;
    func_0x82bb4b70(iVar18,&uStack_320);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 6:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5a0[2] = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,auStack_5a0 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_1e0 = 0;
    func_0x82bb4b70(iVar18,&uStack_1e0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 7:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_590[0] = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,auStack_590);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_318 = 0;
    func_0x82bb4b70(iVar18,&uStack_318);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 8:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_590[2] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_590 + 2);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[6] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 6);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 9:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_580[0] = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,auStack_580);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_310 = 0;
    func_0x82bb4b70(iVar18,&uStack_310);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 10:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_580[2] = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,auStack_580 + 2);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_1d8 = 0;
    func_0x82bb4b70(iVar18,&uStack_1d8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xb:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_570[0] = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,auStack_570);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_308 = 0;
    func_0x82bb4b70(iVar18,&uStack_308);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xc:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_570[2] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_570 + 2);
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0x1a] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x1a);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xd:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_560[0] = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,auStack_560);
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_300 = 0;
    func_0x82bb4b70(iVar18,&uStack_300);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xe:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_560[2] = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,auStack_560 + 2);
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_1d0 = 0;
    func_0x82bb4b70(iVar18,&uStack_1d0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xf:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_550[0] = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,auStack_550);
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2f8 = 0;
    func_0x82bb4b70(iVar18,&uStack_2f8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x10:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_550[2] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_550 + 2);
    func_0x82bb4a40(dVar21,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[8] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x11:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_540[0] = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,auStack_540);
    func_0x82bb4a40(dVar21,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2f0 = 0;
    func_0x82bb4b70(iVar18,&uStack_2f0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x12:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_540[2] = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,auStack_540 + 2);
    func_0x82bb4a40(dVar21,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_1c8 = 0;
    func_0x82bb4b70(iVar18,&uStack_1c8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x13:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_530[0] = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,auStack_530);
    func_0x82bb4a40(dVar21,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2e8 = 0;
    func_0x82bb4b70(iVar18,&uStack_2e8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x14:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4a8[0] = uVar15 | 0x1080;
    func_0x82bb4b70(iVar18,auStack_4a8);
    func_0x82bb4bf0(iVar18,0,0,7);
    auStack_158[0x2c] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x2c);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x15:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4a8[2] = uVar15 | 0x1010;
    func_0x82bb4b70(iVar18,auStack_4a8 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_2a0 = 0;
    func_0x82bb4b70(iVar18,&uStack_2a0);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x16:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_498[0] = uVar15 | 0x1040;
    func_0x82bb4b70(iVar18,auStack_498);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_1a0 = 0;
    func_0x82bb4b70(iVar18,&uStack_1a0);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x17:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_498[2] = uVar15 | 0x1020;
    func_0x82bb4b70(iVar18,auStack_498 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_298 = 0;
    func_0x82bb4b70(iVar18,&uStack_298);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x18:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3f0[10] = uVar15 | 0x1080;
    func_0x82bb4b70(iVar18,auStack_3f0 + 10);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0x14] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x14);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x19:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3c0[0] = uVar15 | 0x1010;
    func_0x82bb4b70(iVar18,auStack_3c0);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_230 = 0;
    func_0x82bb4b70(iVar18,&uStack_230);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x1a:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3c0[2] = uVar15 | 0x1040;
    func_0x82bb4b70(iVar18,auStack_3c0 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_168 = 0;
    func_0x82bb4b70(iVar18,&uStack_168);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x1b:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3b0[0] = uVar15 | 0x1020;
    func_0x82bb4b70(iVar18,auStack_3b0);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_228 = 0;
    func_0x82bb4b70(iVar18,&uStack_228);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x1c:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3b0[2] = uVar15 | 0x1080;
    func_0x82bb4b70(iVar18,auStack_3b0 + 2);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0x2a] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x2a);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x1d:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3a0[0] = uVar15 | 0x1010;
    func_0x82bb4b70(iVar18,auStack_3a0);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_220 = 0;
    func_0x82bb4b70(iVar18,&uStack_220);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x1e:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3a0[2] = uVar15 | 0x1040;
    func_0x82bb4b70(iVar18,auStack_3a0 + 2);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_160 = 0;
    func_0x82bb4b70(iVar18,&uStack_160);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x1f:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_390[0] = uVar15 | 0x1020;
    func_0x82bb4b70(iVar18,auStack_390);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_218 = 0;
    func_0x82bb4b70(iVar18,&uStack_218);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x20:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_530[2] = uVar15 | 0x480;
    func_0x82bb4b70(iVar18,auStack_530 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    auStack_158[0x24] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x24);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x21:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_520[0] = uVar15 | 0x410;
    func_0x82bb4b70(iVar18,auStack_520);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_2e0 = 0;
    func_0x82bb4b70(iVar18,&uStack_2e0);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x22:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_520[2] = uVar15 | 0x440;
    func_0x82bb4b70(iVar18,auStack_520 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_1c0 = 0;
    func_0x82bb4b70(iVar18,&uStack_1c0);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x23:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_510[0] = uVar15 | 0x420;
    func_0x82bb4b70(iVar18,auStack_510);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_2d8 = 0;
    func_0x82bb4b70(iVar18,&uStack_2d8);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x24:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4e8[0] = uVar15 | 0x480;
    func_0x82bb4b70(iVar18,auStack_4e8);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0x1c] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x1c);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x25:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4e8[2] = uVar15 | 0x410;
    func_0x82bb4b70(iVar18,auStack_4e8 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2c0 = 0;
    func_0x82bb4b70(iVar18,&uStack_2c0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x26:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4d8[0] = uVar15 | 0x440;
    func_0x82bb4b70(iVar18,auStack_4d8);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_1b0 = 0;
    func_0x82bb4b70(iVar18,&uStack_1b0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x27:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4d8[2] = uVar15 | 0x420;
    func_0x82bb4b70(iVar18,auStack_4d8 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2b8 = 0;
    func_0x82bb4b70(iVar18,&uStack_2b8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x28:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4c8[0] = uVar15 | 0x480;
    func_0x82bb4b70(iVar18,auStack_4c8);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0xc] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0xc);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x29:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4c8[2] = uVar15 | 0x410;
    func_0x82bb4b70(iVar18,auStack_4c8 + 2);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2b0 = 0;
    func_0x82bb4b70(iVar18,&uStack_2b0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x2a:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4b8[0] = uVar15 | 0x440;
    func_0x82bb4b70(iVar18,auStack_4b8);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_1a8 = 0;
    func_0x82bb4b70(iVar18,&uStack_1a8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x2b:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_4b8[2] = uVar15 | 0x420;
    func_0x82bb4b70(iVar18,auStack_4b8 + 2);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_2a8 = 0;
    func_0x82bb4b70(iVar18,&uStack_2a8);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x2c:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_608 = 0;
      func_0x82bb4b70(iVar18,&uStack_608);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_158[2] = 0x80;
      func_0x82bb4b70(iVar18,auStack_158 + 2);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_600 = 0;
      iVar5 = (int)&uStack_600;
LAB_82da0944:
      func_0x82bb4b70(iVar18,iVar5);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_350 = 0;
      func_0x82bb4b70(iVar18,&uStack_350);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_5f8 = 0x80;
      func_0x82bb4b70(iVar18,&uStack_5f8);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_1f8 = 0;
      iVar5 = (int)&uStack_1f8;
      goto LAB_82da0944;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x2d:
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      auStack_5f4[1] = 0;
      func_0x82bb4b70(iVar18,auStack_5f4 + 1);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_348 = 0x10;
      func_0x82bb4b70(iVar18,&uStack_348);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_5f4[3] = 0;
      puVar8 = auStack_5f4 + 3;
LAB_82da0b68:
      func_0x82bb4b70(iVar18,puVar8);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      auStack_158[0x18] = 0;
      func_0x82bb4b70(iVar18,auStack_158 + 0x18);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_5e0 = 0x10;
      func_0x82bb4b70(iVar18,&uStack_5e0);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_340 = 0;
      puVar8 = &uStack_340;
      goto LAB_82da0b68;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x2e:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_5d8 = 0;
      func_0x82bb4b70(iVar18,&uStack_5d8);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_1f0 = 0x40;
      func_0x82bb4b70(iVar18,&uStack_1f0);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_5d4[1] = 0;
      puVar8 = auStack_5d4 + 1;
LAB_82da0d8c:
      func_0x82bb4b70(iVar18,puVar8);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_338 = 0;
      func_0x82bb4b70(iVar18,&uStack_338);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      auStack_5d4[3] = 0x40;
      func_0x82bb4b70(iVar18,auStack_5d4 + 3);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_158[4] = 0;
      puVar8 = auStack_158 + 4;
      goto LAB_82da0d8c;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x2f:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_5c0 = 0;
      func_0x82bb4b70(iVar18,&uStack_5c0);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_330 = 0x20;
      func_0x82bb4b70(iVar18,&uStack_330);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_5b8 = 0;
      puVar7 = &uStack_5b8;
LAB_82da0fb0:
      func_0x82bb4b70(iVar18,puVar7);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_1e8 = 0;
      func_0x82bb4b70(iVar18,&uStack_1e8);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      auStack_5b4[1] = 0x20;
      func_0x82bb4b70(iVar18,auStack_5b4 + 1);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_328 = 0;
      puVar7 = &uStack_328;
      goto LAB_82da0fb0;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x30:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_488 = 0;
      func_0x82bb4b70(iVar18,&uStack_488);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_158[0xe] = 0x1080;
      func_0x82bb4b70(iVar18,auStack_158 + 0xe);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_480 = 0;
      puVar7 = &uStack_480;
LAB_82da27d4:
      func_0x82bb4b70(iVar18,puVar7);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_290 = 0;
      func_0x82bb4b70(iVar18,&uStack_290);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_478 = 0x1080;
      func_0x82bb4b70(iVar18,&uStack_478);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_198 = 0;
      puVar7 = &uStack_198;
      goto LAB_82da27d4;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x31:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_470 = 0;
      func_0x82bb4b70(iVar18,&uStack_470);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_288 = 0x1010;
      func_0x82bb4b70(iVar18,&uStack_288);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_468 = 0;
      puVar7 = &uStack_468;
LAB_82da29f0:
      func_0x82bb4b70(iVar18,puVar7);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      auStack_158[0x1e] = 0;
      func_0x82bb4b70(iVar18,auStack_158 + 0x1e);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_460 = 0x1010;
      func_0x82bb4b70(iVar18,&uStack_460);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_280 = 0;
      puVar7 = &uStack_280;
      goto LAB_82da29f0;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x32:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_458 = 0;
      func_0x82bb4b70(iVar18,&uStack_458);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_190 = 0x1040;
      func_0x82bb4b70(iVar18,&uStack_190);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_450[0] = 0;
      puVar8 = auStack_450;
LAB_82da2c0c:
      func_0x82bb4b70(iVar18,puVar8);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_278 = 0;
      func_0x82bb4b70(iVar18,&uStack_278);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      auStack_450[2] = 0x1040;
      func_0x82bb4b70(iVar18,auStack_450 + 2);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_158[0x10] = 0;
      puVar8 = auStack_158 + 0x10;
      goto LAB_82da2c0c;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x33:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_440 = 0;
      func_0x82bb4b70(iVar18,&uStack_440);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_270 = 0x1020;
      func_0x82bb4b70(iVar18,&uStack_270);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_438 = 0;
      puVar7 = &uStack_438;
LAB_82da2e28:
      func_0x82bb4b70(iVar18,puVar7);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_188 = 0;
      func_0x82bb4b70(iVar18,&uStack_188);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_430 = 0x1020;
      func_0x82bb4b70(iVar18,&uStack_430);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_268 = 0;
      puVar7 = &uStack_268;
      goto LAB_82da2e28;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x34:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_428 = 0;
      func_0x82bb4b70(iVar18,&uStack_428);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_158[0x26] = 0x480;
      func_0x82bb4b70(iVar18,auStack_158 + 0x26);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_420 = 0;
      puVar7 = &uStack_420;
LAB_82da3044:
      func_0x82bb4b70(iVar18,puVar7);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_260 = 0;
      func_0x82bb4b70(iVar18,&uStack_260);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_418 = 0x480;
      func_0x82bb4b70(iVar18,&uStack_418);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_180 = 0;
      puVar7 = &uStack_180;
      goto LAB_82da3044;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x35:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_410 = 0;
      func_0x82bb4b70(iVar18,&uStack_410);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_258 = 0x410;
      func_0x82bb4b70(iVar18,&uStack_258);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_408 = 0;
      puVar7 = &uStack_408;
LAB_82da3260:
      func_0x82bb4b70(iVar18,puVar7);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      auStack_158[0x12] = 0;
      func_0x82bb4b70(iVar18,auStack_158 + 0x12);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      uStack_400 = 0x410;
      func_0x82bb4b70(iVar18,&uStack_400);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_250 = 0;
      puVar7 = &uStack_250;
      goto LAB_82da3260;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x36:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_3f8 = 0;
      func_0x82bb4b70(iVar18,&uStack_3f8);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_178 = 0x440;
      func_0x82bb4b70(iVar18,&uStack_178);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_3f0[0] = 0;
      puVar8 = auStack_3f0;
LAB_82da347c:
      func_0x82bb4b70(iVar18,puVar8);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_248 = 0;
      func_0x82bb4b70(iVar18,&uStack_248);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      auStack_3f0[2] = 0x440;
      func_0x82bb4b70(iVar18,auStack_3f0 + 2);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_158[0x20] = 0;
      puVar8 = auStack_158 + 0x20;
      goto LAB_82da347c;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x37:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    if (iVar14 == 0) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      auStack_3f0[4] = 0;
      func_0x82bb4b70(iVar18,auStack_3f0 + 4);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_240 = 0x420;
      func_0x82bb4b70(iVar18,&uStack_240);
      func_0x82bb4bf0(iVar18,0,0,2);
      auStack_3f0[6] = 0;
      puVar8 = auStack_3f0 + 6;
LAB_82da3698:
      func_0x82bb4b70(iVar18,puVar8);
      func_0x82bb4bf0(iVar18,0,0,1);
      *(undefined4 *)(iVar6 + 0x764) = 1;
    }
    else if (iVar14 == 1) {
      func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
      uStack_170 = 0;
      func_0x82bb4b70(iVar18,&uStack_170);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,3);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,0xe);
      auStack_3f0[8] = 0x420;
      func_0x82bb4b70(iVar18,auStack_3f0 + 8);
      func_0x82bb4bf0(iVar18,0,0,2);
      uStack_238 = 0;
      puVar8 = &uStack_238;
      goto LAB_82da3698;
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x38:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,0,0x78);
    break;
  case 0x39:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,1,0x78);
    break;
  case 0x3a:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,2,0x78);
    break;
  case 0x3b:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,3,0x78);
    break;
  case 0x3c:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,4,0x78);
    break;
  case 0x3d:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,5,0x78);
    break;
  case 0x3e:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,6,0x78);
    break;
  case 0x3f:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x29,7,0x78);
    break;
  case 0x40:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) {
        if (iVar14 == 0) {
          func_0x82bb4bf0(iVar18,0x35,0x1b,0xffffffffffffffff);
          return;
        }
LAB_82da67d0:
        func_0x82bb4bf0(iVar18,0x35,0x1d,0xffffffffffffffff);
        return;
      }
      if (dVar20 == -1.0) {
        if (iVar14 == 0) {
          func_0x82bb4bf0(iVar18,0x35,0x1c,0xffffffffffffffff);
          return;
        }
LAB_82da682c:
        func_0x82bb4bf0(iVar18,0x35,0x1e,0xffffffffffffffff);
        return;
      }
    }
    goto LAB_82da90a0;
  case 0x41:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
  case 0xa2:
  case 0xb0:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) {
LAB_82da6a5c:
        func_0x82bb4bf0(iVar18,0x35,1,0xffffffffffffffff);
        return;
      }
      if (dVar20 == -1.0) {
        func_0x82bb4bf0(iVar18,0x35,2,0xffffffffffffffff);
        return;
      }
    }
    goto LAB_82da90a0;
  case 0x42:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
  case 0xbe:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) {
        func_0x82bb4bf0(iVar18,0x35,0x19,0xffffffffffffffff);
        return;
      }
      if (dVar20 == -1.0) {
        func_0x82bb4bf0(iVar18,0x35,0x1a,0xffffffffffffffff);
        return;
      }
    }
    goto LAB_82da90a0;
  case 0x43:
LAB_82da75a0:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_264 = 0;
    func_0x82bb4b70(iVar18,&uStack_264);
    dVar20 = (double)(float)(dVar20 * -1.0);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    if (iRam8333a59c == 1) {
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar20,dVar21,iVar18);
      func_0x82bb4bf0(iVar18,0,0,5);
      func_0x82bb4a40(dVar21,dVar21,iVar18);
    }
    func_0x82bb4bf0(iVar18,0,0,1);
    if (iVar5 == 0x43) {
      func_0x82bb4bf0(iVar18,0x20,0,0xffffffffffffffff);
    }
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x44:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_498[1] = 0;
    func_0x82bb4b70(iVar18,auStack_498 + 1);
    iVar5 = func_0x82e982e0();
    uStack_48c = 0x400;
    if (iVar5 != 0x800000) {
      uStack_48c = 0x800;
    }
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4b70(iVar18,&uStack_48c);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    uStack_484 = 0;
    func_0x82bb4b70(iVar18,&uStack_484);
    func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x45:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_47c = 0;
    func_0x82bb4b70(iVar18,&uStack_47c);
    iVar5 = func_0x82e982e0();
    uStack_474 = 0x400;
    if (iVar5 != 0x800000) {
      uStack_474 = 0x800;
    }
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4b70(iVar18,&uStack_474);
    func_0x82bb4a40(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    uStack_46c = 0;
    func_0x82bb4b70(iVar18,&uStack_46c);
    func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x46:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_464 = 0;
    func_0x82bb4b70(iVar18,&uStack_464);
    iVar5 = func_0x82e982e0();
    uStack_45c = 0x400;
    if (iVar5 != 0x800000) {
      uStack_45c = 0x800;
    }
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4b70(iVar18,&uStack_45c);
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    uStack_454 = 0;
    func_0x82bb4b70(iVar18,&uStack_454);
    func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x47:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_450[1] = 0;
    func_0x82bb4b70(iVar18,auStack_450 + 1);
    iVar5 = func_0x82e982e0();
    auStack_450[3] = 0x400;
    if (iVar5 != 0x800000) {
      auStack_450[3] = 0x800;
    }
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4b70(iVar18,auStack_450 + 3);
    func_0x82bb4a40(dVar21,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    uStack_43c = 0;
    func_0x82bb4b70(iVar18,&uStack_43c);
    func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
      return;
    }
    goto LAB_82da90a0;
  case 0x48:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_434 = 0;
    func_0x82bb4b70(iVar18,&uStack_434);
    iVar5 = func_0x82e982e0();
    uStack_42c = 0x400;
    if (iVar5 != 0x800000) {
      uStack_42c = 0x800;
    }
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4b70(iVar18,&uStack_42c);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    uStack_424 = 0;
    func_0x82bb4b70(iVar18,&uStack_424);
    func_0x82bb4bf0(iVar18,0x34,0,0xffffffffffffffff);
    iVar5 = *(int *)(iVar6 + 0x3560);
    if ((-2 < iVar5) && (iVar5 < 3)) {
      *(int *)(iVar6 + 0x3560) = iVar5 + 1;
      *(undefined4 *)((iVar5 + 0xd51) * 4 + iVar6) = 1;
      *(undefined4 *)((*(int *)(iVar6 + 0x3560) + 0xd54) * 4 + iVar6) = 1;
    }
    func_0x82bb4bf0(iVar18,0x33,0,0xffffffffffffffff);
    break;
  case 0x49:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_390[2] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_390 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_158[0x16] = 0;
    func_0x82bb4b70(iVar18,auStack_158 + 0x16);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x4a:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_380[0] = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,auStack_380);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_210 = 0;
    func_0x82bb4b70(iVar18,&uStack_210);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x4b:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_380[2] = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,auStack_380 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_648 = 0;
    func_0x82bb4b70(iVar18,&uStack_648);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x4c:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_644 = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,&uStack_644);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_640[1] = 0;
    func_0x82bb4b70(iVar18,auStack_640 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x4d:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_634 = uVar15 | 0x1080;
    func_0x82bb4b70(iVar18,&uStack_634);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_630[1] = 0;
    func_0x82bb4b70(iVar18,auStack_630 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x4e:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_630[3] = uVar15 | 0x1010;
    func_0x82bb4b70(iVar18,auStack_630 + 3);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_61c = 0;
    func_0x82bb4b70(iVar18,&uStack_61c);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x4f:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_614[0] = uVar15 | 0x1040;
    func_0x82bb4b70(iVar18,auStack_614);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_60c = 0;
    func_0x82bb4b70(iVar18,&uStack_60c);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x50:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_604 = uVar15 | 0x1020;
    func_0x82bb4b70(iVar18,&uStack_604);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_5fc = 0;
    func_0x82bb4b70(iVar18,&uStack_5fc);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x51:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5f4[0] = uVar15 | 0x480;
    func_0x82bb4b70(iVar18,auStack_5f4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_5f4[2] = 0;
    func_0x82bb4b70(iVar18,auStack_5f4 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x52:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5f4[4] = uVar15 | 0x410;
    func_0x82bb4b70(iVar18,auStack_5f4 + 4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_5dc = 0;
    func_0x82bb4b70(iVar18,&uStack_5dc);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x53:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5d4[0] = uVar15 | 0x440;
    func_0x82bb4b70(iVar18,auStack_5d4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_5d4[2] = 0;
    func_0x82bb4b70(iVar18,auStack_5d4 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x54:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5d4[4] = uVar15 | 0x420;
    func_0x82bb4b70(iVar18,auStack_5d4 + 4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_5bc = 0;
    func_0x82bb4b70(iVar18,&uStack_5bc);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x55:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_5b4[0] = uVar15 | 0x80;
    func_0x82bb4b70(iVar18,auStack_5b4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_5b4[2] = 0;
    func_0x82bb4b70(iVar18,auStack_5b4 + 2);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x56:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_5a4 = uVar15 | 0x10;
    func_0x82bb4b70(iVar18,&uStack_5a4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_5a0[1] = 0;
    func_0x82bb4b70(iVar18,auStack_5a0 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x57:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_594 = uVar15 | 0x40;
    func_0x82bb4b70(iVar18,&uStack_594);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_590[1] = 0;
    func_0x82bb4b70(iVar18,auStack_590 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x58:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_584 = uVar15 | 0x20;
    func_0x82bb4b70(iVar18,&uStack_584);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_580[1] = 0;
    func_0x82bb4b70(iVar18,auStack_580 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x59:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_574 = uVar15 | 0x1080;
    func_0x82bb4b70(iVar18,&uStack_574);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_570[1] = 0;
    func_0x82bb4b70(iVar18,auStack_570 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x5a:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_564 = uVar15 | 0x1010;
    func_0x82bb4b70(iVar18,&uStack_564);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_560[1] = 0;
    func_0x82bb4b70(iVar18,auStack_560 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x5b:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_554 = uVar15 | 0x1040;
    func_0x82bb4b70(iVar18,&uStack_554);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_550[1] = 0;
    func_0x82bb4b70(iVar18,auStack_550 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x5c:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_544 = uVar15 | 0x1020;
    func_0x82bb4b70(iVar18,&uStack_544);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_540[1] = 0;
    func_0x82bb4b70(iVar18,auStack_540 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x5d:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_534 = uVar15 | 0x480;
    func_0x82bb4b70(iVar18,&uStack_534);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_530[1] = 0;
    func_0x82bb4b70(iVar18,auStack_530 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x5e:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_524 = uVar15 | 0x410;
    func_0x82bb4b70(iVar18,&uStack_524);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_520[1] = 0;
    func_0x82bb4b70(iVar18,auStack_520 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x5f:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_514 = uVar15 | 0x440;
    func_0x82bb4b70(iVar18,&uStack_514);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_510[1] = 0;
    func_0x82bb4b70(iVar18,auStack_510 + 1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x60:
    if (iVar14 != 0) {
      uVar15 = 0x2800;
    }
    dVar20 = -dVar20;
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_510[3] = uVar15 | 0x420;
    func_0x82bb4b70(iVar18,auStack_510 + 3);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    uStack_4fc = 0;
    func_0x82bb4b70(iVar18,&uStack_4fc);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x61:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_630[2] = 0x880;
    func_0x82bb4b70(iVar18,auStack_630 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    auStack_158[0x22] = 0x800;
    func_0x82bb4b70(iVar18,auStack_158 + 0x22);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x62:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_620 = 0x810;
    func_0x82bb4b70(iVar18,&uStack_620);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_360 = 0x800;
    func_0x82bb4b70(iVar18,&uStack_360);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 99:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_618 = 0x840;
    func_0x82bb4b70(iVar18,&uStack_618);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_200 = 0x800;
    func_0x82bb4b70(iVar18,&uStack_200);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 100:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_614[1] = 0x820;
    func_0x82bb4b70(iVar18,auStack_614 + 1);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_358 = 0x800;
    func_0x82bb4b70(iVar18,&uStack_358);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x65:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_510[2] = 0xc80;
    func_0x82bb4b70(iVar18,auStack_510 + 2);
    func_0x82bb4bf0(iVar18,0,0,7);
    auStack_158[10] = 0x800;
    func_0x82bb4b70(iVar18,auStack_158 + 10);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x66:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_500 = 0xc10;
    func_0x82bb4b70(iVar18,&uStack_500);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_2d0 = 0x800;
    func_0x82bb4b70(iVar18,&uStack_2d0);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x67:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_4f8 = 0xc40;
    func_0x82bb4b70(iVar18,&uStack_4f8);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_1b8 = 0x800;
    func_0x82bb4b70(iVar18,&uStack_1b8);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x68:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_4f0 = 0xc20;
    func_0x82bb4b70(iVar18,&uStack_4f0);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_2c8 = 0x800;
    func_0x82bb4b70(iVar18,&uStack_2c8);
    func_0x82bb4bf0(iVar18,0,0,4);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0x69:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) {
        if (iVar14 == 0) {
          func_0x82bb4bf0(iVar18,0x35,0x1f,0xffffffffffffffff);
          return;
        }
        goto LAB_82da67d0;
      }
      if (dVar20 == -1.0) {
        if (iVar14 == 0) {
          func_0x82bb4bf0(iVar18,0x35,0x20,0xffffffffffffffff);
          return;
        }
        goto LAB_82da682c;
      }
    }
  default:
    goto LAB_82da90a0;
  case 0x96:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    uStack_4f4 = 0;
    func_0x82bb4b70(iVar18,&uStack_4f4);
    uStack_4ec = 0x400;
    func_0x82bb4b70(iVar18,&uStack_4ec);
    func_0x82bb4ad8(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    auStack_4e8[1] = 0;
    func_0x82bb4b70(iVar18,auStack_4e8 + 1);
    break;
  case 0x97:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    uStack_4dc = 0;
    func_0x82bb4b70(iVar18,&uStack_4dc);
    auStack_4d8[1] = 0x400;
    func_0x82bb4b70(iVar18,auStack_4d8 + 1);
    func_0x82bb4ad8(-dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    uStack_4cc = 0;
    func_0x82bb4b70(iVar18,&uStack_4cc);
    break;
  case 0x98:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    auStack_4c8[1] = 0;
    func_0x82bb4b70(iVar18,auStack_4c8 + 1);
    uStack_4bc = 0x400;
    func_0x82bb4b70(iVar18,&uStack_4bc);
    func_0x82bb4ad8(dVar21,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    auStack_4b8[1] = 0;
    func_0x82bb4b70(iVar18,auStack_4b8 + 1);
    break;
  case 0x99:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    uStack_4ac = 0;
    func_0x82bb4b70(iVar18,&uStack_4ac);
    auStack_4a8[1] = 0x400;
    func_0x82bb4b70(iVar18,auStack_4a8 + 1);
    func_0x82bb4ad8(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    uStack_49c = 0;
    func_0x82bb4b70(iVar18,&uStack_49c);
    break;
  case 0x9a:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    uStack_41c = 0x8400;
    func_0x82bb4b70(iVar18,&uStack_41c);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_414 = 0;
    func_0x82bb4b70(iVar18,&uStack_414);
    break;
  case 0x9e:
    if (iVar14 != 0) {
      uVar12 = param_2;
    }
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,uVar12);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0x9f:
    if (iVar14 != 0) {
      uVar12 = param_2;
    }
    func_0x82bb4a40((double)(float)(dVar20 * -1.0),dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,uVar12);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xa0:
    if (iVar14 != 0) {
      uVar12 = param_2;
    }
    func_0x82bb4a40(dVar21,(double)(float)(dVar20 * -1.0),iVar18);
    func_0x82bb4bf0(iVar18,0,0,uVar12);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xa1:
    if (iVar14 != 0) {
      uVar12 = param_2;
    }
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,uVar12);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xa3:
  case 0xb1:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == -1.0) goto LAB_82da6a5c;
      if (dVar20 == 1.0) {
        func_0x82bb4bf0(iVar18,0x35,2,0xffffffffffffffff);
        return;
      }
    }
    goto LAB_82da90a0;
  case 0xa4:
  case 0xb2:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) goto LAB_82da6258;
      if (dVar20 == -1.0) {
        func_0x82bb4bf0(iVar18,0x35,4,0xffffffffffffffff);
        return;
      }
    }
    goto LAB_82da90a0;
  case 0xa5:
  case 0xb3:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == -1.0) goto LAB_82da6258;
      if (dVar20 == 1.0) {
        func_0x82bb4bf0(iVar18,0x35,4,0xffffffffffffffff);
        return;
      }
    }
    goto LAB_82da90a0;
  case 0xa6:
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_40c = 0x4000;
    func_0x82bb4b70(iVar18,&uStack_40c);
    func_0x82bb4bf0(iVar18,0,0,7);
    uStack_404 = 0;
    func_0x82bb4b70(iVar18,&uStack_404);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xa7:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    uStack_3fc = 0;
    func_0x82bb4b70(iVar18,&uStack_3fc);
    func_0x82bb4bf0(iVar18,0,0,2);
    uStack_3f4 = 0x8000;
    func_0x82bb4b70(iVar18,&uStack_3f4);
    func_0x82bb4bf0(iVar18,0,0,7);
    auStack_3f0[1] = 0;
    func_0x82bb4b70(iVar18,auStack_3f0 + 1);
    break;
  case 0xa8:
  case 0xa9:
    *(int *)(iVar6 + 0x3060) = iVar5 + -0xa8;
    break;
  case 0xaa:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    auStack_3f0[3] = 0;
    func_0x82bb4b70(iVar18,auStack_3f0 + 3);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    auStack_3f0[5] = 0x8000;
    func_0x82bb4b70(iVar18,auStack_3f0 + 5);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_3f0[7] = 0;
    func_0x82bb4b70(iVar18,auStack_3f0 + 7);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 0xab:
    if (iVar14 != 0) {
      uVar12 = param_2;
    }
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    func_0x82bb4ad8(dVar20,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,uVar12);
    func_0x82bb4ad8(dVar21,dVar21,iVar18);
    break;
  case 0xac:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xad:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4a40((double)(float)(dVar20 * -1.0),dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xae:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4a40(dVar21,(double)(float)(dVar20 * -1.0),iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xaf:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4a40(dVar21,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xb4:
    func_0x82bb4a40(0x3ff0000000000000,dVar21,iVar18);
    func_0x82bb4ad8(dVar21,0xbff0000000000000,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0x50);
    break;
  case 0xb5:
    uVar16 = 0x3ff0000000000000;
    func_0x82bb4a40(0x3ff0000000000000,dVar21,iVar18);
    func_0x82bb4ad8(dVar21,uVar16,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0x50);
    break;
  case 0xb6:
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4a40(dVar21,0x3ff0000000000000,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xb7:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    func_0x82bb4a40(dVar21,0xbff0000000000000,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    break;
  case 0xb8:
    if (piVar9[0x109b] != 0) {
LAB_82da6258:
      func_0x82bb4bf0(iVar18,0x35,3,0xffffffffffffffff);
      return;
    }
    goto LAB_82da90a0;
  case 0xb9:
    if (piVar9[0x109b] != 0) {
      func_0x82bb4bf0(iVar18,0x35,4,0xffffffffffffffff);
      return;
    }
    goto LAB_82da90a0;
  case 0xba:
    uStack_3b4 = 1;
    if (dVar20 < dVar21) {
      uStack_3b4 = 4;
    }
    func_0x82bb4b70(iVar18,&uStack_3b4);
    func_0x82bb4bf0(iVar18,0,0,3);
    auStack_3b0[1] = 0;
    func_0x82bb4b70(iVar18,auStack_3b0 + 1);
    func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
    break;
  case 0xbb:
    uStack_3a4 = 4;
    if (dVar20 < dVar21) {
      uStack_3a4 = 1;
    }
    func_0x82bb4b70(iVar18,&uStack_3a4);
    func_0x82bb4bf0(iVar18,0,0,3);
    auStack_3a0[1] = 0;
    func_0x82bb4b70(iVar18,auStack_3a0 + 1);
    func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
    break;
  case 0xbc:
    uStack_394 = 8;
    if (dVar20 < dVar21) {
      uStack_394 = 2;
    }
    func_0x82bb4b70(iVar18,&uStack_394);
    func_0x82bb4bf0(iVar18,0,0,3);
    auStack_390[1] = 0;
    func_0x82bb4b70(iVar18,auStack_390 + 1);
    func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
    break;
  case 0xbd:
    uVar17 = 2;
    if (dVar20 < dVar21) {
      uVar17 = 8;
    }
    if (((iVar10 == 0) || (*(short *)(iVar4 + 0xe8a) != 3)) &&
       (iVar6 = func_0x82b6dfa8(iVar10), iVar6 == 0)) {
      uStack_384 = uVar17;
      func_0x82bb4b70(iVar18,&uStack_384);
      func_0x82bb4bf0(iVar18,0,0,3);
      auStack_380[1] = 0;
      func_0x82bb4b70(iVar18,auStack_380 + 1);
      func_0x82bb4bf0(iVar18,0x13,0,0xffffffffffffffff);
      return;
    }
    goto LAB_82da90a0;
  case 0xbf:
    func_0x82bb4bf0(iVar18,0x18,0,0xffffffffffffffff);
    break;
  case 0xc0:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    func_0x82bb4bf0(iVar18,3,0,0xffffffffffffffff);
    uStack_33c = 0x1000;
    func_0x82bb4b70(iVar18,&uStack_33c);
    func_0x82bb4ad8(dVar20,-dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,5);
    uStack_334 = 0;
    func_0x82bb4b70(iVar18,&uStack_334);
    func_0x82bb4ad8(dVar21,dVar21,iVar18);
    break;
  case 0xc1:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    func_0x82bb4bf0(iVar18,3,0,0xffffffffffffffff);
    uStack_32c = 0x1000;
    func_0x82bb4b70(iVar18,&uStack_32c);
    func_0x82bb4ad8(dVar20,dVar20,iVar18);
    func_0x82bb4bf0(iVar18,0,0,5);
    uStack_324 = 0;
    func_0x82bb4b70(iVar18,&uStack_324);
    func_0x82bb4ad8(dVar21,dVar21,iVar18);
    break;
  case 0xc2:
    func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
    uStack_31c = 0x400;
    func_0x82bb4b70(iVar18,&uStack_31c);
    func_0x82bb4ad8(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,3);
    uStack_314 = 0;
    func_0x82bb4b70(iVar18,&uStack_314);
    func_0x82bb4ad8(dVar21,dVar21,iVar18);
    break;
  case 0xc3:
    *(undefined4 *)(iVar6 + 0x397c) = 1;
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    uStack_30c = 0x800;
    func_0x82bb4b70(iVar18,&uStack_30c);
    func_0x82bb4bf0(iVar18,0xc,0,0xffffffffffffffff);
    func_0x82bb4bf0(iVar18,0,0,3);
    uStack_304 = 0;
    func_0x82bb4b70(iVar18,&uStack_304);
    break;
  case 0xc4:
    *(undefined4 *)(iVar6 + 0x397c) = 2;
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    uStack_2fc = 0x2000;
    func_0x82bb4b70(iVar18,&uStack_2fc);
    func_0x82bb4bf0(iVar18,0xc,0,0xffffffffffffffff);
    func_0x82bb4bf0(iVar18,0,0,3);
    uStack_2f4 = 0;
    func_0x82bb4b70(iVar18,&uStack_2f4);
    break;
  case 0xc5:
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    uStack_2ec = 0x800;
    func_0x82bb4b70(iVar18,&uStack_2ec);
    break;
  case 0xc6:
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    uStack_2e4 = 0x2000;
    func_0x82bb4b70(iVar18,&uStack_2e4);
    break;
  case 199:
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    if (dVar20 == 1.0) {
      uVar16 = 0xb;
LAB_82da6d0c:
      func_0x82bb4bf0(iVar18,0x35,uVar16,0xffffffffffffffff);
    }
    else if (dVar20 == -1.0) {
      uVar16 = 9;
      goto LAB_82da6d0c;
    }
    func_0x82bb4bf0(iVar18,0xe,0,0xffffffffffffffff);
    func_0x82bb4ad8(dVar21,dVar21,iVar18);
    break;
  case 200:
    iVar5 = func_0x82b6dfa8(iVar10);
    if (((iVar5 != 0) && (iVar5 = func_0x82d9e5e8((ulonglong)uVar2), -1 < iVar5)) && (iVar5 < 0x31))
    {
      if (iVar5 < 0x2f) {
        fVar1 = 1.0;
      }
      else {
        fVar1 = -1.0;
      }
      func_0x82bb4ad8(dVar21,(double)fVar1,iVar18);
      func_0x82bb4bf0(iVar18,0xb,0,0xffffffffffffffff);
      func_0x82bb4bf0(iVar18,0xc,0,0xffffffffffffffff);
      uStack_2dc = 0;
      *(undefined2 *)(iVar6 + 0x71c) = 10;
      func_0x82bb4b70(iVar18,&uStack_2dc);
      *(undefined2 *)(iVar6 + 0x71c) = 5;
      return;
    }
    goto LAB_82da90a0;
  case 0xc9:
    func_0x82bb4bf0(iVar18,0x1b,0,0xffffffffffffffff);
    break;
  case 0xca:
    func_0x82bb4bf0(iVar18,0x1c,0,0xffffffffffffffff);
    break;
  case 0xcb:
    func_0x82bb4bf0(iVar18,0x1d,0,0xffffffffffffffff);
    break;
  case 0xcc:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) {
        uVar16 = 0xb;
LAB_82da6eb0:
        func_0x82c90548(piVar9[0x109b],uVar16,0xffffffffffffffff);
      }
      else if (dVar20 == -1.0) {
        uVar16 = 9;
        goto LAB_82da6eb0;
      }
      *(undefined4 *)(iVar6 + 0x760) = 1;
    }
    func_0x82bb4bf0(iVar18,0x31,0,0xffffffffffffffff);
    break;
  case 0xcd:
    iVar6 = func_0x82b6dfa8(iVar11);
    if (iVar6 == 0) {
      func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
      uStack_2d4 = 0x800;
      func_0x82bb4b70(iVar18,&uStack_2d4);
      func_0x82bb4bf0(iVar18,0xf,0,0xffffffffffffffff);
      uStack_2cc = 0;
      func_0x82bb4b70(iVar18,&uStack_2cc);
      return;
    }
    goto LAB_82da90a0;
  case 0xce:
    iVar6 = func_0x82b6dfa8(iVar11);
    if (iVar6 == 0) {
      func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
      uStack_2c4 = 0x2000;
      func_0x82bb4b70(iVar18,&uStack_2c4);
      func_0x82bb4bf0(iVar18,0xf,0,0xffffffffffffffff);
      uStack_2bc = 0;
      func_0x82bb4b70(iVar18,&uStack_2bc);
      return;
    }
    goto LAB_82da90a0;
  case 0xcf:
    func_0x82bb56d8(iVar6,1,param_2);
    break;
  case 0xd0:
    func_0x82bb56d8(iVar6,0,param_2);
    break;
  case 0xd2:
    *(undefined4 *)(iVar6 + 0x397c) = 1;
    if (iVar14 < 0) {
      *(undefined4 *)(iVar6 + 0x2f10) = 1;
    }
    else {
      *(undefined4 *)(iVar6 + 0x2f10) = 0;
      *(float *)(iVar6 + 0x2f14) = (float)dVar21;
      func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
      func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
      func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
      uStack_2b4 = 0x800;
      func_0x82bb4b70(iVar18,&uStack_2b4);
      func_0x82bb4bf0(iVar18,0x2c,0,param_2);
      uStack_2ac = 0;
      func_0x82bb4b70(iVar18,&uStack_2ac);
    }
    break;
  case 0xd3:
    uVar17 = 2;
    *(undefined4 *)(iVar6 + 0x397c) = 2;
    if (-1 < iVar14) {
      *(float *)(iVar6 + 0x2f14) = (float)dVar21;
      *(undefined4 *)(iVar6 + 0x2f10) = 0;
      func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
      func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
      func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
      uStack_2a4 = 0x2000;
      func_0x82bb4b70(iVar18,&uStack_2a4);
      func_0x82bb4bf0(iVar18,0x2c,1,param_2);
      uStack_29c = 0;
      func_0x82bb4b70(iVar18,&uStack_29c);
      return;
    }
LAB_82da909c:
    *(undefined4 *)(iVar6 + 0x2f10) = uVar17;
    goto LAB_82da90a0;
  case 0xd4:
    func_0x82bb4bf0(iVar18,0x12,0,0xffffffffffffffff);
    break;
  case 0xd5:
    if (piVar9[0x109b] != 0) {
      if (dVar20 == 1.0) {
        func_0x82bb4bf0(iVar18,0x35,6,0xffffffffffffffff);
        return;
      }
      if (dVar20 == -1.0) {
        func_0x82bb4bf0(iVar18,0x35,5,0xffffffffffffffff);
        return;
      }
    }
LAB_82da90a0:
    break;
  case 0xd6:
    func_0x82bb4bf0(iVar18,0x11,0,0xffffffffffffffff);
    break;
  case 0xd7:
LAB_82da6670:
    func_0x82bb4ad8(-dVar20,dVar21,iVar18);
    break;
  case 0xd8:
    *(undefined4 *)(iVar6 + 0x397c) = 1;
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    uStack_35c = 0x800;
    func_0x82bb4b70(iVar18,&uStack_35c);
    func_0x82bb4bf0(iVar18,0xc,0,0xffffffffffffffff);
    uStack_354 = 0;
    func_0x82bb4b70(iVar18,&uStack_354);
    break;
  case 0xd9:
    *(undefined4 *)(iVar6 + 0x397c) = 2;
    func_0x82bb4bf0(iVar18,0x2f,0,0xffffffffffffffff);
    uStack_34c = 0x2000;
    func_0x82bb4b70(iVar18,&uStack_34c);
    func_0x82bb4bf0(iVar18,0xc,0,0xffffffffffffffff);
    uStack_344 = 0;
    func_0x82bb4b70(iVar18,&uStack_344);
    break;
  case 0xda:
    func_0x82bb4bf0(iVar18,0x2a,0,0xffffffffffffffff);
    break;
  case 0xdb:
    func_0x82bb4bf0(iVar18,0x2b,0,0xffffffffffffffff);
    break;
  case 0xdc:
    func_0x82bb56d8(iVar6,2,param_2);
    break;
  case 0xdd:
    func_0x82bb4bf0(iVar18,3,0,0xffffffffffffffff);
    uStack_374 = 0x1400;
    func_0x82bb4b70(iVar18,&uStack_374);
    func_0x82bb4bf0(iVar18,0,0,3);
    uStack_36c = 0x1400;
    func_0x82bb4b70(iVar18,&uStack_36c);
    func_0x82bb4ad8(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,5);
    uStack_364 = 0;
    func_0x82bb4b70(iVar18,&uStack_364);
    func_0x82bb4ad8(dVar21,dVar21,iVar18);
    break;
  case 0xde:
    func_0x82bb4bf0(iVar18,0x30,0,0xffffffffffffffff);
    break;
  case 0xdf:
    *(float *)(iVar6 + 0x2f14) = (float)dVar21;
    *(undefined4 *)(iVar6 + 0x2f10) = 0;
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,0);
    func_0x82c90548(piVar9[0x109b],0xffffffffffffffff,1);
    auStack_3f0[9] = 0;
    func_0x82bb4b70(iVar18,auStack_3f0 + 9);
    func_0x82bb4bf0(iVar18,0,0,2);
    func_0x82bb4bf0(iVar18,0x36,uVar16,0xffffffffffffffff);
    uStack_3c4 = 0x8400;
    func_0x82bb4b70(iVar18,&uStack_3c4);
    func_0x82bb4a40(dVar20,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,0xb);
    auStack_3c0[1] = 0;
    func_0x82bb4b70(iVar18,auStack_3c0 + 1);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
    func_0x82bb4bf0(iVar18,0,0,1);
    *(undefined4 *)(iVar6 + 0x764) = 1;
    break;
  case 300:
  case 0x12d:
  case 0x12e:
  case 0x12f:
    func_0x82bb4bf0(iVar18,0x14,uVar3 - 300,0xffffffffffffffff);
    func_0x82bb4a40(dVar21,dVar21,iVar18);
  }
  return;
}

