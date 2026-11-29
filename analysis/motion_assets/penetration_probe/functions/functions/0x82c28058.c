// rea decompile_all
// name: FUN_82c28058
// address: 0x82c28058
// body: available
// range: 0x82c28058-0x82c28163 inclusive
// range: 0x82c28560-0x82c2d6ff inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9da06d3652ae53b5cc0a51b0f474cd2dd33122c3033e09ccb8025e43767025da
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c280c4 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c286a4 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c2872c to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28800 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28888 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c288c8 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28910 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28954 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28994 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28d14 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28d74 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28d90 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28dac to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c28dc8 to 0x82efc940 FUN_82efc940 (
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82c2ac58) */

void FUN_82c28058(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  bool bVar2;
  float fVar3;
  float fVar4;
  int *piVar8;
  int iVar9;
  int iVar10;
  short sVar19;
  char cVar20;
  undefined4 *puVar11;
  undefined8 *puVar12;
  char cVar21;
  int *piVar13;
  undefined8 uVar5;
  int iVar14;
  int iVar15;
  longlong lVar6;
  undefined4 uVar16;
  undefined4 uVar17;
  short *psVar18;
  undefined8 uVar7;
  undefined8 uVar22;
  char *pcVar23;
  uint uVar24;
  ulonglong *puVar25;
  uint uVar26;
  ulonglong uVar27;
  ulonglong uVar28;
  int *piVar29;
  double dVar30;
  double dVar31;
  undefined1 auStack_558 [28];
  int local_53c;
  undefined4 local_534;
  undefined4 local_52c;
  ulonglong local_520 [2];
  char *local_510 [2];
  undefined8 local_508;
  int local_500;
  int iStack_4fc;
  undefined4 local_4f8;
  undefined4 uStack_4f4;
  undefined4 local_4f0;
  uint uStack_4ec;
  uint local_4e8;
  undefined4 uStack_4e4;
  undefined4 local_4e0;
  undefined4 uStack_4dc;
  undefined4 local_4d8;
  undefined4 uStack_4d4;
  undefined4 local_4d0;
  undefined4 uStack_4cc;
  undefined4 local_4c8;
  undefined4 local_4c4;
  undefined4 local_4c0;
  int local_4bc;
  undefined4 local_4b8;
  undefined4 local_4b4;
  int local_4b0;
  int iStack_4ac;
  undefined4 local_4a8;
  undefined4 uStack_4a4;
  undefined4 local_4a0;
  undefined4 uStack_49c;
  int local_498;
  undefined4 uStack_494;
  undefined4 local_490;
  undefined4 uStack_48c;
  undefined4 local_488;
  undefined4 uStack_484;
  undefined4 local_480;
  undefined4 uStack_47c;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  int local_46c;
  undefined4 local_468;
  undefined4 local_464;
  int local_460 [12];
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
  undefined4 local_3bc;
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
  float local_380;
  undefined4 local_37c;
  undefined4 local_378;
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
  int local_2f0 [20];
  undefined1 auStack_2a0 [4];
  undefined1 auStack_29c [4];
  undefined1 auStack_298 [8];
  int local_290;
  int iStack_28c;
  undefined8 local_288;
  undefined8 local_280;
  undefined4 local_278;
  undefined4 uStack_274;
  undefined8 local_270;
  undefined8 local_268;
  undefined8 local_260;
  undefined1 auStack_258 [12];
  int local_24c;
  undefined8 local_240;
  undefined8 local_238;
  undefined8 local_230;
  int local_228;
  undefined4 uStack_224;
  undefined8 local_220;
  undefined8 local_218;
  undefined8 local_210;
  undefined1 auStack_208 [24];
  undefined1 auStack_1f0 [4];
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined1 auStack_160 [80];
  undefined1 auStack_110 [80];
  undefined1 auStack_c0 [192];
  
  piVar8 = (int *)FUN_82efc8f0();
  if ((piVar8[0x34] == 0) || (piVar8[0x131] == -100)) goto switchD_82c28160_caseD_0;
  pcVar23 = (char *)param_2;
  if (piVar8[0x131] == -99) {
    if ((*pcVar23 == -0x76) && (*(int *)(pcVar23 + 4) == 2)) {
      piVar8[0x22] = 1;
      FUN_82efc940();
      return;
    }
    goto switchD_82c28160_caseD_0;
  }
  iVar9 = (**(code **)(*piVar8 + 0x90))(piVar8,param_2);
  if (iVar9 != 0) goto switchD_82c28160_caseD_0;
  iVar9 = 0;
  cVar21 = *pcVar23;
  piVar29 = *(int **)(piVar8[8] + 0x130);
  if (piVar8[0x131] != 0x10) {
LAB_82c28144:
    if (cVar21 != -1) goto LAB_82c2814c;
    goto switchD_82c28160_caseD_6;
  }
  func_0x822c2840(piVar29);
  iVar10 = func_0x82b7ac40();
  if (iVar10 == 0) goto LAB_82c28144;
  func_0x822c2840(piVar29);
  iVar10 = func_0x82b6dfa8();
  if ((iVar10 == 0) || (cVar21 != '\x02')) goto LAB_82c28144;
  piVar29[0x1085] = 0;
  piVar29[0x1084] = 1;
LAB_82c2814c:
                    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
                    /* WARNING: Could not find normalized switch variable to match jumptable */
  switch(cVar21) {
  case '\0':
  case '\x10':
  case '\x14':
  case '!':
  case '0':
  case '\\':
  case -0x78:
  case -0x77:
  case -0x6b:
  case -0x68:
  case -99:
  case -0x5b:
  case -0xd:
    break;
  case '\x01':
    func_0x82c8d6e8(&local_240,piVar29,1);
    cVar21 = func_0x82904660(&local_240);
    if (cVar21 == '\0') {
      local_520[0] = (ulonglong)*(int *)(pcVar23 + 8);
      fVar3 = 0.0;
      if (0.0 < (float)(longlong)local_520[0]) {
        fVar3 = (float)(longlong)local_520[0];
      }
      if (piVar29[0xf46] == 0) {
        fVar4 = (float)piVar8[0x75] + (float)piVar8[0x74];
        if ((float)piVar8[0x75] + (float)piVar8[0x74] < 0.0) {
          fVar4 = 0.0;
        }
        if (((float)piVar8[0x73] <= fVar4) || (1.0 <= fVar4 / (float)piVar8[0x73])) {
          piVar8[0x72] = (int)fVar3;
        }
        else {
          piVar8[0x86] = 1;
        }
      }
      iVar9 = piVar8[0xac];
      uVar7 = func_0x82235e00(piVar8[9],*(undefined4 *)(pcVar23 + 4));
      local_53c = piVar8[0xa7];
      local_52c = 0;
      FUN_82efcac0(auStack_558,piVar8 + 0x102,0x18);
      func_0x82c238a8(uVar7,piVar8,*(undefined8 *)(piVar8 + 0xf4),*(undefined8 *)(piVar8 + 0xf6),
                      *(undefined8 *)(piVar8 + 0xf8),*(undefined8 *)(piVar8 + 0xfa),
                      *(undefined8 *)(piVar8 + 0xfc),*(undefined8 *)(piVar8 + 0xfe),
                      *(undefined8 *)(piVar8 + 0x100));
      piVar8[0xac] = iVar9 + 1;
      FUN_82efc940();
      return;
    }
    if (local_228 == 0) {
      iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      if (iVar9 == 0) goto LAB_82c2ab80;
    }
    else {
      iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      if (iVar9 != 0) goto LAB_82c2ab80;
    }
    piVar8[0x15b] = 1;
LAB_82c2ab80:
    local_52c = 0;
    local_53c = 0;
    FUN_82efcac0(auStack_558,auStack_208,0x18);
    func_0x82c238a8(0,piVar8,local_240,local_238,local_230,CONCAT44(local_228,uStack_224),local_220,
                    local_218,local_210);
    FUN_82efc940();
    return;
  case '\x02':
    FUN_82efcac0(&local_290,piVar29 + 0x184c,0x50);
    if (((iStack_28c == 2) &&
        ((((0 < local_290 && (local_290 < 9)) || (local_290 == 0x2b)) ||
         (((local_290 == 0x2c || (local_290 == 0x2d)) ||
          ((local_290 == 0x30 || (local_290 == 0x2f)))))))) ||
       (((local_24c == 1 || (local_24c == 0x14)) || (local_24c == 0x1c)))) {
      uVar7 = func_0x82ba9f78(auStack_c0,piVar29,&local_290);
      FUN_82efcac0(&local_290,uVar7,0x50);
      local_278 = (**(code **)(*piVar29 + 0x180))(piVar29);
    }
    uVar7 = func_0x82ba3f80(piVar29,piVar8,&local_290);
    if ((piVar8[0x137] == 2) && (piVar29[0x1b0e] != 0)) {
      FUN_82efcac0(piVar8 + 0x13f,&local_290,0x50);
      piVar8[0x13e] = 2;
      FUN_82efc940();
      return;
    }
    local_52c = 0;
    local_53c = 0;
    FUN_82efcac0(auStack_558,auStack_258,0x18);
    func_0x82c238a8(uVar7,piVar8,CONCAT44(local_290,iStack_28c),local_288,local_280,
                    CONCAT44(local_278,uStack_274),local_270,local_268,local_260);
    if ((piVar29[0x1b0e] != 0) &&
       (iVar9 = (**(code **)(*(int *)piVar8[0x9e] + 0x18))
                          ((int *)piVar8[0x9e],piVar8[0xa8],piVar8[0xa9]), iVar9 < 2)) {
      *(undefined1 *)(piVar8 + 0x134) = 1;
      *(undefined1 *)((int)piVar8 + 0x4d1) = 1;
      FUN_82efc940();
      return;
    }
    break;
  case '\x03':
  case -0x60:
    func_0x82c21c90(&local_500,piVar8);
    cVar20 = func_0x82b6f5d8(&local_500);
    uVar7 = 0;
    if (cVar20 != '\0') {
      if (*(int *)(pcVar23 + 4) == 0) {
        local_52c = 0;
        local_53c = 0;
        FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
        func_0x82c238a8(uVar7,piVar8,*(undefined8 *)(piVar29 + 0x184c),
                        *(undefined8 *)(piVar29 + 0x184e),*(undefined8 *)(piVar29 + 0x1850),
                        *(undefined8 *)(piVar29 + 0x1852),*(undefined8 *)(piVar29 + 0x1854),
                        *(undefined8 *)(piVar29 + 0x1856),*(undefined8 *)(piVar29 + 0x1858));
      }
      else {
        puVar11 = (undefined4 *)func_0x8223a790(auStack_298,*(int *)(pcVar23 + 4),5);
        func_0x82c21c10(auStack_1f0,&local_500,*puVar11);
        if (cVar21 == -0x60) {
          local_4f8 = *(undefined4 *)(pcVar23 + 8);
        }
      }
    }
    if ((piVar8[0x137] == 2) && (piVar29[0x1b0e] != 0)) {
LAB_82c29ab8:
      FUN_82efcac0(piVar8 + 0x13f,&local_500,0x50);
      piVar8[0x13e] = 2;
      FUN_82efc940();
      return;
    }
    local_52c = 0;
    local_53c = 0;
    FUN_82efcac0(auStack_558,&local_4c8,0x18);
    func_0x82c238a8(uVar7,piVar8,CONCAT44(local_500,iStack_4fc),CONCAT44(local_4f8,uStack_4f4),
                    CONCAT44(local_4f0,uStack_4ec),CONCAT44(local_4e8,uStack_4e4),
                    CONCAT44(local_4e0,uStack_4dc),CONCAT44(local_4d8,uStack_4d4),
                    CONCAT44(local_4d0,uStack_4cc));
    if ((piVar29[0x1b0e] != 0) &&
       (iVar9 = (**(code **)(*(int *)piVar8[0x9e] + 0x18))
                          ((int *)piVar8[0x9e],piVar8[0xa8],piVar8[0xa9]), iVar9 < 2)) {
      *(undefined1 *)(piVar8 + 0x134) = 1;
      *(undefined1 *)((int)piVar8 + 0x4d1) = 1;
      FUN_82efc940();
      return;
    }
    break;
  case '\x04':
    func_0x82c21c90(&local_500,piVar8);
    cVar21 = func_0x82b6f5d8(&local_500);
    if (cVar21 != '\0') {
      if (*(int *)(pcVar23 + 4) == 0) {
        local_52c = 0;
        local_53c = 0;
        FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
        func_0x82c238a8(0,piVar8,*(undefined8 *)(piVar29 + 0x184c),*(undefined8 *)(piVar29 + 0x184e)
                        ,*(undefined8 *)(piVar29 + 0x1850),*(undefined8 *)(piVar29 + 0x1852),
                        *(undefined8 *)(piVar29 + 0x1854),*(undefined8 *)(piVar29 + 0x1856),
                        *(undefined8 *)(piVar29 + 0x1858));
      }
      else {
        puVar11 = (undefined4 *)func_0x8223a790(auStack_29c,*(int *)(pcVar23 + 4),5);
        func_0x82c21c10(auStack_1f0,&local_500,*puVar11);
      }
    }
    if ((piVar8[0x137] == 2) && (piVar29[0x1b0e] != 0)) goto LAB_82c29ab8;
    local_52c = 0;
    local_520[0] = (ulonglong)*(int *)(pcVar23 + 8);
    local_53c = 0;
    FUN_82efcac0(auStack_558,&local_4c8,0x18);
    func_0x82c238a8((double)(longlong)local_520[0],piVar8,CONCAT44(local_500,iStack_4fc),
                    CONCAT44(local_4f8,uStack_4f4),CONCAT44(local_4f0,uStack_4ec),
                    CONCAT44(local_4e8,uStack_4e4),CONCAT44(local_4e0,uStack_4dc),
                    CONCAT44(local_4d8,uStack_4d4),CONCAT44(local_4d0,uStack_4cc));
    if ((piVar29[0x1b0e] != 0) &&
       (iVar9 = (**(code **)(*(int *)piVar8[0x9e] + 0x18))
                          ((int *)piVar8[0x9e],piVar8[0xa8],piVar8[0xa9]), iVar9 < 2)) {
      *(undefined1 *)(piVar8 + 0x134) = 1;
      *(undefined1 *)((int)piVar8 + 0x4d1) = 1;
      FUN_82efc940();
      return;
    }
    break;
  case '\x05':
  case -0x28:
    if (cVar21 == -0x28) {
      uVar16 = *(undefined4 *)(pcVar23 + 0xc);
    }
    else {
      uVar16 = *(undefined4 *)(pcVar23 + 8);
    }
    func_0x82c21c90(&local_500,piVar8);
    cVar20 = func_0x82b6f5d8(&local_500);
    if (cVar20 != '\0') {
      if (*(int *)(pcVar23 + 4) == 0) {
        local_52c = 0;
        local_53c = 0;
        FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
        func_0x82c238a8(0,piVar8,*(undefined8 *)(piVar29 + 0x184c),*(undefined8 *)(piVar29 + 0x184e)
                        ,*(undefined8 *)(piVar29 + 0x1850),*(undefined8 *)(piVar29 + 0x1852),
                        *(undefined8 *)(piVar29 + 0x1854),*(undefined8 *)(piVar29 + 0x1856),
                        *(undefined8 *)(piVar29 + 0x1858));
      }
      else {
        puVar11 = (undefined4 *)func_0x8223a790(auStack_2a0,*(int *)(pcVar23 + 4),5);
        func_0x82c21c10(auStack_1f0,&local_500,*puVar11);
        if (cVar21 == -0x28) {
          local_4f8 = *(undefined4 *)(pcVar23 + 8);
        }
      }
    }
    if ((piVar8[0x137] == 2) && (piVar29[0x1b0e] != 0)) goto LAB_82c29ab8;
    local_52c = 0;
    local_53c = 0;
    local_534 = uVar16;
    FUN_82efcac0(auStack_558,&local_4c8,0x18);
    func_0x82c23a38(piVar8,CONCAT44(local_500,iStack_4fc),CONCAT44(local_4f8,uStack_4f4),
                    CONCAT44(local_4f0,uStack_4ec),CONCAT44(local_4e8,uStack_4e4),
                    CONCAT44(local_4e0,uStack_4dc),CONCAT44(local_4d8,uStack_4d4),
                    CONCAT44(local_4d0,uStack_4cc));
    if ((piVar29[0x1b0e] != 0) &&
       (iVar9 = (**(code **)(*(int *)piVar8[0x9e] + 0x18))
                          ((int *)piVar8[0x9e],piVar8[0xa8],piVar8[0xa9]), iVar9 < 2)) {
      *(undefined1 *)(piVar8 + 0x134) = 1;
      *(undefined1 *)((int)piVar8 + 0x4d1) = 1;
      FUN_82efc940();
      return;
    }
    break;
  default:
    goto switchD_82c28160_caseD_6;
  case '\x11':
    if (piVar29[0xbb6] == 0) {
      piVar8[0x154] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case '\x12':
    bVar1 = 0 < piVar8[0xac];
    if ((((((piVar8[0x131] == 0x10) && (piVar29[0x1b0e] != 0)) &&
          (iVar9 = piVar29[0x1b18], iVar9 != -1)) && ((-1 < iVar9 && (iVar9 < 10)))) &&
        (iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08), iVar9 != 0)) &&
       (0 < *(int *)(*(int *)(iVar9 + 0x6ee4) + 0x2b0))) {
      bVar1 = true;
    }
    if (*(short *)(pcVar23 + 2) == 0) {
      if (((piVar29 != (int *)0x0) && (iVar9 = func_0x82c9aa80(piVar29), iVar9 != 0)) && (!bVar1)) {
        if ((piVar8[0x78] & 1U) == 0) {
          piVar8[0x73] = (int)(float)(longlong)*(int *)(pcVar23 + 4);
          if (piVar8[0x46] == -1) {
            piVar8[0x46] = *(int *)(pcVar23 + 8) + -1;
          }
          iVar9 = piVar8[0x46];
          if ((iVar9 != 4) && (iVar9 != 5)) {
            local_508 = (longlong)*(int *)(pcVar23 + 0xc);
            local_510[0] = (char *)((float)local_508 * 0.01);
            func_0x8223ae58(piVar8 + 0x4c,iVar9,local_510);
            FUN_82efc940();
            return;
          }
          iVar10 = *(int *)(pcVar23 + 0xc);
          iVar14 = iVar10 / 100 + (iVar10 >> 0x1f);
          local_508 = (longlong)(iVar10 + (iVar14 - (iVar14 >> 0x1f)) * -100);
          local_510[0] = (char *)((float)(longlong)(iVar10 / 100) * 0.01);
          func_0x8223ae58(piVar8 + 0x4c,iVar9,local_510);
          FUN_82efc940();
          return;
        }
        if ((piVar8[0x339] != 0) && (piVar8[0x339] == 1)) {
          FUN_82efcac0(&local_500,(ulonglong)(uint)piVar29[0x1bb9] + 0x330,0x50);
          func_0x822c1278(piVar29,&local_500);
          iVar9 = func_0x82b6dfa8();
          if (iVar9 == 0) {
            piVar8[0x73] = (int)(float)(longlong)*(int *)(pcVar23 + 4);
            if (piVar8[0x46] == -1) {
              piVar8[0x46] = *(int *)(pcVar23 + 8) + -1;
            }
            iVar9 = piVar8[0x46];
            if ((iVar9 != 4) && (iVar9 != 5)) {
              local_508 = (longlong)*(int *)(pcVar23 + 0xc);
              local_510[0] = (char *)((float)local_508 * 0.01);
              func_0x8223ae58(piVar8 + 0x4c,iVar9,local_510);
              FUN_82efc940();
              return;
            }
            iVar10 = *(int *)(pcVar23 + 0xc);
            iVar14 = iVar10 / 100 + (iVar10 >> 0x1f);
            local_508 = (longlong)(iVar10 / 100);
            local_520[0] = (ulonglong)(iVar10 + (iVar14 - (iVar14 >> 0x1f)) * -100);
            local_510[0] = (char *)((float)local_508 * 0.01);
            func_0x8223ae58(piVar8 + 0x4c,iVar9,local_510);
            FUN_82efc940();
            return;
          }
        }
      }
      break;
    }
    goto switchD_82c28160_caseD_6;
  case '\x13':
    if ((piVar29[0xbb6] == 0) && (piVar29[4000] == 0)) {
      piVar29[4000] = 1;
      piVar29[0xfa1] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case '\x16':
    if (piVar29[0xbb6] == 0) {
      if (*(int *)(pcVar23 + 4) != 0) {
        piVar29[0xf9c] = 2;
        FUN_82efc940();
        return;
      }
      if (piVar29[0xf9c] == 0) {
        *(undefined1 *)((int)piVar8 + 0x4d3) = 1;
      }
      piVar29[0xf9c] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case '\x17':
    if (piVar29[0xbb6] == 0) {
      piVar29[0xf9c] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case '\x1a':
    if (piVar29[0xbb6] == 0) {
      if (piVar29[0x1a0b] == 0) {
        piVar29[0x1a13] = piVar29[0xf6f];
      }
      piVar29[0x1a14] = 3;
      piVar29[0x1a15] = 0x3f800000;
      piVar29[0x1a16] = 0x3f800000;
      piVar29[0x1a0b] = *(int *)(pcVar23 + 4) + 1;
      FUN_82efc940();
      return;
    }
    break;
  case '\x1b':
    if (piVar29[0xbb6] == 0) {
      local_520[0] = (ulonglong)*(int *)(pcVar23 + 8);
      uVar24 = *(int *)(pcVar23 + 4) - 1;
      fVar3 = 0.0;
      fVar4 = (float)(longlong)local_520[0] * 0.01;
      if ((0.0 <= fVar4) && (fVar3 = fVar4, 1.0 < fVar4)) {
        fVar3 = 1.0;
      }
      if (uVar24 == 0xffffffff) {
        piVar29[0x1a15] = (int)fVar3;
        piVar29[0x1a16] = piVar29[0x1a15];
      }
      else if ((-1 < (int)uVar24) && ((int)uVar24 < 2)) {
        piVar29[*(int *)(pcVar23 + 4) + 0x1a14] = (int)fVar3;
      }
      if (fVar3 <= 0.0) {
        if ((int)uVar24 < 0) {
          uVar24 = 0;
        }
        else {
          uVar24 = ~(1 << (uVar24 & 0x3f));
        }
        uVar26 = piVar29[0x1a14];
        piVar29[0x1a14] = uVar24 & uVar26;
        if ((uVar24 & uVar26 & 3) == 0) {
          piVar29[0x1a0b] = 0;
          FUN_82efc940();
          return;
        }
      }
    }
    break;
  case ' ':
    if (piVar29[0xbb6] == 0) {
      iVar9 = func_0x82c26518(piVar8,*(undefined4 *)(pcVar23 + 4));
      if (0 < iVar9) {
        piVar29[0xc8d] = 1;
        piVar29[0xc8e] = 1;
        if (((DAT_83574a68 != 0) && (iVar9 = (**(code **)(*piVar29 + 0xbc))(piVar29), -1 < iVar9))
           && ((iVar9 < 2 && (*(int *)((iVar9 + 1) * 4 + DAT_83574a68) != 0)))) {
          iVar9 = (**(code **)(*piVar29 + 0xbc))(piVar29);
          if ((iVar9 < 0) || (1 < iVar9)) {
            uVar16 = 0;
          }
          else {
            uVar16 = *(undefined4 *)((iVar9 + 1) * 4 + DAT_83574a68);
          }
          func_0x82bb59f8(uVar16,7,0);
        }
      }
      iVar9 = func_0x82ba79b8(piVar29);
      if (iVar9 == 0) {
        piVar29[0x1a0b] = 0;
      }
      piVar29[0x19d4] = -1;
    }
    piVar8[0x2c3] = 1;
    if (DAT_83532818 != 0) {
      func_0x82cf27d0(DAT_83532818,piVar29);
      FUN_82efc940();
      return;
    }
    break;
  case '\"':
    if ((piVar29[0xbb6] != 0) || (piVar8[0x2ef] != 0)) break;
    piVar29[0xc6e] = 0x3f800000;
    piVar29[0xc6f] = -0x40800000;
    piVar29[0xc74] = -1;
    piVar29[0xc72] = 0;
    uVar7 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    uVar28 = func_0x82d510c8(*(undefined4 *)(pcVar23 + 8),uVar7);
    uVar7 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    uVar7 = func_0x82d51100(*(undefined4 *)(pcVar23 + 0xc),uVar7);
    func_0x82d511d8(piVar29[0x1c8a]);
    func_0x82d51648(piVar29[0x1c8a],*(undefined4 *)(pcVar23 + 4),uVar28,uVar7);
    if (*(int *)(pcVar23 + 4) == 0) {
      func_0x82cfab98(*(undefined4 *)(piVar29[0x1c8a] + 0x88),0xffffffffffffffff,0xffffffffffffffff,
                      0x10,0xffffffff82c1d438);
      iVar9 = (**(code **)(*piVar29 + 0x128))(piVar29);
      if (iVar9 != 0) {
        uVar7 = (**(code **)(*piVar29 + 0x128))(piVar29);
        func_0x82d63680(uVar7,0xffffffffffffffff,0xffffffffffffffff,0x10);
      }
      piVar29[0xc6d] = 1;
      FUN_82efcac0(&local_500,(ulonglong)(uint)piVar29[0x1bb9] + 0x330,0x50);
      iVar9 = func_0x822c1278(piVar29,&local_500);
      if (iVar9 == 0) {
LAB_82c29600:
        piVar29[0xc70] = 0;
        iVar9 = DAT_8333a540;
      }
      else {
        sVar19 = *(short *)(iVar9 + 4);
        if (sVar19 == 3) {
          uVar24 = (uint)*(ushort *)(iVar9 + 8);
          if (uVar24 - 0xb < 6) {
            if (((uVar24 == 0xc) || (uVar24 == 0xd)) ||
               ((uVar24 != 0xe && ((uVar24 != 0xf && (uVar24 == 0xb)))))) {
              piVar29[0xc70] = 1;
              iVar9 = DAT_8333a53c;
            }
            else {
              piVar29[0xc70] = 2;
              iVar9 = DAT_8333a538;
            }
          }
          else {
            piVar29[0xc70] = 0;
            iVar9 = DAT_8333a538;
          }
        }
        else {
          if ((sVar19 != 4) && (sVar19 != 0x195)) goto LAB_82c29600;
          piVar29[0xc70] = 0;
          iVar9 = DAT_8333a530;
        }
      }
      piVar29[0xc6f] = iVar9;
      if ((uVar28 & 0xffffffff) < 4) {
        if ((int)uVar28 == 0) {
          piVar29[0xc6d] = 1;
        }
        else if (uVar28 == 1) {
          piVar29[0xc6d] = 3;
        }
        else if (uVar28 == 2) {
          piVar29[0xc6d] = 4;
        }
        else {
          piVar29[0xc6d] = 2;
        }
      }
    }
    else if (*(int *)(pcVar23 + 4) == 1) {
      FUN_82efcac0(&local_500,(ulonglong)(uint)piVar29[0x1bb9] + 0x330,0x50);
      iVar9 = func_0x822c1278(piVar29,&local_500);
      if ((iVar9 != 0) && ((*(short *)(iVar9 + 10) == 0x25f || (*(short *)(iVar9 + 10) == 0x26b))))
      {
        piVar29[0xc6f] = DAT_8333a534;
        func_0x82cfab98(*(undefined4 *)(piVar29[0x1c8a] + 0x88),0xffffffffffffffff,
                        0xffffffffffffffff,0x40,0xffffffff82c1d438);
        iVar9 = (**(code **)(*piVar29 + 0x128))(piVar29);
        if (iVar9 != 0) {
          uVar7 = (**(code **)(*piVar29 + 0x128))(piVar29);
          func_0x82d63680(uVar7,0xffffffffffffffff,0xffffffffffffffff,0x40);
        }
        if ((uVar28 & 0xffffffff) < 4) {
          if ((int)uVar28 == 0) {
            piVar29[0xc6d] = 1;
          }
          else if (uVar28 == 1) {
            piVar29[0xc6d] = 3;
          }
          else if (uVar28 == 2) {
            piVar29[0xc6d] = 4;
          }
          else {
            piVar29[0xc6d] = 2;
          }
        }
        piVar29[0xc70] = 0;
      }
    }
    if (((piVar8[0x130] != 0) && (iVar9 = *(int *)(piVar8[0x130] + 0x14), iVar9 != 0)) &&
       (uVar24 = *(uint *)(iVar9 + 0x60), iVar9 = (int)(uVar24 << 7 | uVar24 >> 0x19) >> 0x19,
       -1 < iVar9)) {
      local_520[0] = (ulonglong)iVar9;
      piVar29[0xc6f] = (int)(float)(longlong)local_520[0];
    }
    if ((((piVar29[0xe65] != 0) && (piVar29[0xe66] == 0)) &&
        ((iVar9 = (**(code **)(*piVar29 + 0xbc))(piVar29), -1 < iVar9 &&
         ((iVar9 < 10 && (*(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08) != 0)))))) &&
       (((sVar19 = func_0x82c5d490(), sVar19 == 4 ||
         ((((sVar19 == 0xb || (sVar19 == 0xc)) || (sVar19 == 0xd)) || (sVar19 == 0xe)))) &&
        ((float)piVar29[0xc6f] < 40.0)))) {
      piVar29[0xc6f] = 0x42200000;
      FUN_82efc940();
      return;
    }
    break;
  case '#':
    if (piVar29[0xbb6] == 0) {
      func_0x82c5f040(piVar29);
      FUN_82efc940();
      return;
    }
    break;
  case '$':
    if ((piVar29[0xbb6] == 0) && (piVar29[0x1b0e] != 0)) {
      iVar9 = piVar29[0x1b18];
      piVar29[0x1b35] = piVar8[0xa5];
      if (iVar9 == -1) {
        iVar9 = piVar29[0x199];
      }
      piVar29[0x1b36] = iVar9;
      iVar9 = func_0x82c5c9f8(piVar29,iVar9,0);
      iVar10 = func_0x82c5c9f8(piVar29,piVar29[0x1b36],1);
      iVar14 = func_0x82c5c9f8(piVar29,piVar29[0x1b36],2);
      piVar29[0x1b39] = *(int *)(iVar9 + 0x6c3c);
      piVar29[0x1b3c] = *(int *)(iVar9 + 0x3dc8);
      if (iVar10 == 0) {
        piVar29[0x1b37] = -1;
      }
      else {
        piVar29[0x1b37] = *(int *)(iVar10 + 0x664);
        piVar29[0x1b3a] = *(int *)(iVar10 + 0x6c3c);
        piVar29[0x1b3d] = *(int *)(iVar10 + 0x3dc8);
      }
      if (iVar14 == 0) {
        piVar29[0x1b38] = -1;
      }
      else {
        piVar29[0x1b38] = *(int *)(iVar14 + 0x664);
        piVar29[0x1b3b] = *(int *)(iVar14 + 0x6c3c);
        piVar29[0x1b3e] = *(int *)(iVar14 + 0x3dc8);
      }
      *(undefined1 *)(piVar8 + 0x134) = 2;
      *(undefined1 *)((int)piVar8 + 0x4d1) = 2;
    }
    piVar8[0xb7] = -0x42000000;
    piVar8[0xbd] = -0x42000000;
    piVar8[0xc3] = -0x42000000;
    piVar8[0xc9] = -0x42000000;
    FUN_82efc940();
    return;
  case '&':
    iVar9 = *(int *)(pcVar23 + 4);
    piVar29[0xf3e] = 0;
    piVar29[0xf3f] = iVar9;
    iVar10 = func_0x82c1dcc8(iVar9);
    piVar29[0xf40] = iVar10;
    iVar14 = func_0x82c1e668(iVar9);
    if (iVar14 != 0) {
      piVar29[0xf41] = 1;
    }
    if ((((piVar29[0xf41] != 0) && (iVar15 = func_0x82c8be58(piVar29), iVar15 != 0)) &&
        (*(int *)(iVar15 + 0x120) == 1)) && (DAT_83574a08 != 0)) {
      func_0x82b7e0e0();
    }
    piVar29[0xf43] = iVar9;
    piVar29[0xf41] = 1;
    if (iVar14 != 0) {
      piVar29[0xf44] = iVar9;
      piVar29[0xf42] = 1;
      func_0x82dbebf0(piVar29[0x154a],0xe);
      if ((float)piVar8[0x84] == 0.0) {
        local_520[0] = (ulonglong)(int)(uint)*(ushort *)(pcVar23 + 2);
        func_0x82c1e0c8((double)local_520[0],piVar8,0x80);
      }
    }
    piVar29[0xb44] = iVar10;
    iVar9 = func_0x82c1e6d8(iVar9);
    if (iVar9 != 0) {
      func_0x82c603a0(piVar29);
      FUN_82efc940();
      return;
    }
    break;
  case '\'':
    piVar29[0xf41] = 0;
    piVar29[0xf45] = 1;
    piVar29[0xf43] = -1;
    FUN_82efc940();
    return;
  case '(':
    if (piVar29[0xbb6] == 0) {
      piVar29[0xe1e] = *(int *)(pcVar23 + 4) + 1U & 0xff | piVar29[0xe1e];
      FUN_82efc940();
      return;
    }
    break;
  case ')':
    if (piVar29[0xbb6] == 0) {
      piVar29[0xe1e] = piVar29[0xe1e] & ~(*(int *)(pcVar23 + 4) + 1U & 0xff);
      FUN_82efc940();
      return;
    }
    break;
  case '2':
    func_0x828d5820(DAT_83574a08,*(undefined4 *)(pcVar23 + 4));
    if (piVar29[0xbb6] == 0) {
      uVar24 = *(uint *)(pcVar23 + 4);
      if (uVar24 == 0) {
        func_0x827d90d8((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,piVar29[0x199]);
        FUN_82efc940();
        return;
      }
      if (uVar24 == 1) {
        func_0x827d9140((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,piVar29[0x199]);
        FUN_82efc940();
        return;
      }
      if (uVar24 < 3) {
        func_0x827d91a8((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848,piVar29[0x199]);
        FUN_82efc940();
        return;
      }
    }
    break;
  case '3':
    if (DAT_83532818 != 0) {
      func_0x82cf25b0(DAT_83532818,*(undefined4 *)(pcVar23 + 4));
      FUN_82efc940();
      return;
    }
    break;
  case '4':
    func_0x82c1f6a8(piVar8,param_2);
    FUN_82efc940();
    return;
  case '@':
    if (piVar29[0xbb6] == 0) {
      func_0x82c73650(piVar29,0,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8));
      func_0x82b7b6b0(DAT_83574a08,2,0,0,0);
      FUN_82efc940();
      return;
    }
    break;
  case 'A':
  case -0x1b:
    piVar8[0x2f5] = *(int *)(pcVar23 + 4);
    piVar8[0x2f6] = 0;
    FUN_82efc940();
    return;
  case 'B':
  case -0x1a:
    piVar8[0x2f5] = -1;
    FUN_82efc940();
    return;
  case 'C':
    if (piVar29[0xbb6] == 0) {
      func_0x82c1cc58(piVar29,*(undefined4 *)(pcVar23 + 4));
      FUN_82efc940();
      return;
    }
    break;
  case 'P':
    iVar9 = piVar29[0x2ed];
    if (iVar9 != 0) {
      uVar7 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      func_0x82be7098(iVar9,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8),uVar7);
      FUN_82efc940();
      return;
    }
    break;
  case 'Q':
    iVar9 = piVar29[0x2ed];
    if (iVar9 != 0) {
      uVar7 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      func_0x82be6e90(iVar9,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8),uVar7);
      FUN_82efc940();
      return;
    }
    break;
  case 'S':
    if ((piVar29 == (int *)0x0) || (iVar9 = piVar29[0x1bcc], iVar9 == 0)) break;
    if (piVar8[0x13] == 0) {
LAB_82c2cad8:
      iVar9 = func_0x82e306b8(iVar9,1);
      if (iVar9 == 0) {
        piVar8[0x428] = *(int *)(pcVar23 + 4);
        piVar8[0x429] = *(int *)(pcVar23 + 8);
        FUN_82efc940();
        return;
      }
      break;
    }
    goto LAB_82c2ca88;
  case 'T':
    if ((piVar29 == (int *)0x0) || (iVar9 = piVar29[0x1bcc], iVar9 == 0)) break;
    if (piVar8[0x13] != 0) goto LAB_82c2cad8;
LAB_82c2ca88:
    iVar9 = func_0x82e306b8(iVar9,0);
    if (iVar9 == 0) {
      piVar8[0x42c] = *(int *)(pcVar23 + 4);
      piVar8[0x42d] = *(int *)(pcVar23 + 8);
      FUN_82efc940();
      return;
    }
    break;
  case 'U':
    piVar8[0x33c] = *(int *)(pcVar23 + 4);
    FUN_82efc940();
    return;
  case 'V':
    local_520[0] = (ulonglong)*(int *)(pcVar23 + 4);
    piVar8[0x2ec] = (int)(float)(longlong)local_520[0];
    FUN_82efc940();
    return;
  case 'W':
    if (piVar29[0xbb6] == 0) {
      func_0x82c20838(piVar8,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8));
      FUN_82efc940();
      return;
    }
    break;
  case 'X':
    if (piVar29[0xbb6] == 0) {
      piVar8 = piVar8 + 0x1bd;
      lVar6 = 0x57;
      do {
        piVar8 = piVar8 + 1;
        *piVar8 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      FUN_82efc940();
      return;
    }
    break;
  case 'Y':
    piVar8[0x2ed] = 1;
    iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    if (iVar9 != 0) {
      local_520[0] = (ulonglong)*(int *)(pcVar23 + 4);
      dVar31 = (double)func_0x827a47f8((double)((float)(longlong)local_520[0] * 0.017453292));
      piVar8[0x2ee] = (int)(float)dVar31;
      FUN_82efc940();
      return;
    }
    local_520[0] = (ulonglong)-*(int *)(pcVar23 + 4);
    dVar31 = (double)func_0x827a47f8((double)((float)(longlong)local_520[0] * 0.017453292));
    piVar8[0x2ee] = (int)(float)dVar31;
    FUN_82efc940();
    return;
  case 'Z':
    piVar8[0x2ed] = 0;
    FUN_82efc940();
    return;
  case '[':
    func_0x82c25c10(piVar8,param_2);
    FUN_82efc940();
    return;
  case ']':
    func_0x82c63f60(&local_500,piVar29,param_2);
    cVar21 = func_0x82904660(&local_500);
    if (cVar21 != '\0') {
      puVar25 = local_520;
      local_520[0] = local_520[0] & 0xffffffffffffff;
      lVar6 = 9;
      do {
        puVar25 = (ulonglong *)((int)puVar25 + 1);
        *(undefined1 *)puVar25 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      func_0x82b97ad0(piVar8 + 0xa5,local_520);
      if ((local_520[0]._0_1_ == 'H') || (local_520[0]._0_1_ == 'G')) {
        piVar29[0xc6c] = 1;
      }
      uVar7 = 0;
      if (piVar29[0x1b0e] != 0) {
        local_330 = 0;
        local_324 = 0;
        local_340 = 0;
        local_33c = 0;
        local_338 = 0;
        local_334 = 0xffffffff;
        local_32c = 0;
        local_328 = 0;
        local_320 = 8;
        local_31c = 1;
        local_318 = 0;
        local_314 = 0xffffffff;
        local_310 = 0;
        local_30c = 0;
        local_308 = 0;
        local_304 = 0xffffffff;
        local_300 = 0xffffffff;
        local_2fc = 0xffffffff;
        local_2f8 = 0;
        local_2f4 = 0;
        func_0x82c64728(piVar29,2,&local_340);
        func_0x82754e60(piVar29[0x2fd],1,piVar29[0x165]);
      }
      if (piVar8[0x131] == 0x10) {
        func_0x82ba15d0(piVar29,&local_500);
      }
      piVar8[0x15b] = 0;
      local_52c = 0;
      local_53c = 0;
      FUN_82efcac0(auStack_558,&local_4c8,0x18);
      func_0x82c238a8(uVar7,piVar8,CONCAT44(local_500,iStack_4fc),CONCAT44(local_4f8,uStack_4f4),
                      CONCAT44(local_4f0,uStack_4ec),CONCAT44(local_4e8,uStack_4e4),
                      CONCAT44(local_4e0,uStack_4dc),CONCAT44(local_4d8,uStack_4d4),
                      CONCAT44(local_4d0,uStack_4cc));
      piVar29[0x1077] = (uint)(piVar29[0x3dc] == 1);
      FUN_82efc940();
      return;
    }
    break;
  case '^':
    if (piVar8[0x597] == 0) {
      iVar9 = *(int *)(pcVar23 + 4);
      iVar10 = *(int *)(pcVar23 + 8);
      if (((0 < iVar9) && (iVar9 != 0x29)) && (iVar9 != 0x2a)) {
        if (((piVar29[0xb25] != 0) || (piVar29[0xb26] != 0)) && (iVar9 == 0x15)) {
          iVar9 = 1;
        }
        local_510[0] = (char *)0x0;
        local_430 = func_0x82efae98(DAT_83577bcc,iVar9,local_510);
        local_428 = 0;
        local_424 = 0xffffffff;
        local_42c = 2;
        local_41c = 0;
        local_420 = 0;
        local_418 = 0;
        local_414 = 0;
        local_410 = 8;
        local_40c = 1;
        local_408 = 0;
        local_404 = 0xffffffff;
        local_400 = 0;
        local_3fc = 0;
        local_3f8 = 0;
        local_3f4 = 0xffffffff;
        local_3f0 = 0xffffffff;
        local_3ec = 0xffffffff;
        local_3e8 = 0;
        local_3e4 = 0;
        cVar21 = func_0x82904660(&local_430);
        if (cVar21 != '\0') {
          if ((piVar29[0x3de] == 0) && (iVar14 = func_0x82ba1240(piVar29,&local_430,1), iVar14 != 0)
             ) {
            local_428 = func_0x82bfecf0(piVar29);
          }
          iVar9 = func_0x82efb0b8(0xffffffff833444f8,iVar9);
          if (iVar9 != 0) {
            local_418 = (**(code **)(*piVar29 + 0x17c))(piVar29);
            FUN_82efcac0(piVar8 + 0x582,&local_430,0x50);
            piVar8[0x598] = iVar10;
            piVar8[0x596] = (int)local_510[0];
            local_520[0] = (ulonglong)*(int *)(iVar9 + 8);
            dVar30 = 0.01745329238474369;
            dVar31 = (double)func_0x827a47f8((double)(float)((double)(longlong)local_520[0] *
                                                            0.01745329238474369));
            piVar8[0x599] = (int)(float)dVar31;
            local_520[0] = (ulonglong)*(int *)(iVar9 + 4);
            dVar31 = (double)func_0x827a47f8((double)(float)((double)(longlong)local_520[0] * dVar30
                                                            ));
            piVar8[0x59a] = (int)(float)dVar31;
            FUN_82efc940();
            return;
          }
        }
      }
    }
    break;
  case '_':
    piVar8[0x590] = 0;
    piVar8[0x598] = 0;
    piVar8[0x597] = 0;
    piVar8[0x585] = -1;
    piVar8[0x583] = 2;
    piVar8[0x582] = -1;
    piVar8[0x59a] = 0;
    piVar8[0x591] = -1;
    piVar8[0x586] = 0;
    piVar8[0x58c] = 0;
    piVar8[0x599] = 0;
    piVar8[0x58e] = 0;
    piVar8[0x589] = 0;
    piVar8[0x58d] = -1;
    piVar8[0x592] = -1;
    piVar8[0x596] = 0;
    piVar8[0x584] = 0;
    piVar8[0x58f] = 0;
    piVar8[0x593] = -1;
    iVar9 = piVar29[0x199];
    lVar6 = func_0x82b33760();
    func_0x82cce7d8(lVar6 + 0x80,iVar9,1);
    FUN_82efc940();
    return;
  case '`':
    if ((piVar8[0x5b0] == 0) && (iVar9 = *(int *)(pcVar23 + 4), 0 < iVar9)) {
      uVar24 = *(uint *)(piVar29[0x1bb9] + 0x4c);
      uVar16 = func_0x82b9a478(piVar29,0);
      local_510[0] = (char *)0x0;
      local_500 = func_0x82efae98(DAT_83577bc8,iVar9,local_510);
      local_4f8 = 0;
      uStack_4f4 = 0xffffffff;
      iStack_4fc = 2;
      uStack_4ec = 0;
      local_4f0 = 0;
      local_4e8 = 0;
      uStack_4e4 = 0;
      local_4e0 = 8;
      uStack_4dc = 1;
      local_4d8 = 0;
      uStack_4d4 = 0xffffffff;
      local_4d0 = 0;
      uStack_4cc = 0;
      local_4c8 = 0;
      local_4c4 = 0xffffffff;
      local_4c0 = 0xffffffff;
      local_4bc = -1;
      local_4b8 = 0;
      local_4b4 = 0;
      cVar21 = func_0x82904660(&local_500);
      if (cVar21 != '\0') {
        uStack_4ec = (uint)LZCOUNT(uVar16) >> 5;
        local_4e8 = uVar24;
        iVar10 = func_0x822c1278(piVar29,piVar8 + 0xcc);
        if (((iVar10 != 0) &&
            (((sVar19 = *(short *)(iVar10 + 8), sVar19 == 0x207 || (sVar19 == 0x20e)) ||
             ((*(short *)(iVar10 + 4) == 0xc && ((*(short *)(iVar10 + 6) == 3 && (sVar19 == 1)))))))
            ) && ((piVar8[0xce] / 10 == 2 || (piVar8[0xce] / 10 == 3)))) {
          local_4e8 = (uint)LZCOUNT(uVar24) >> 5;
        }
        iVar9 = func_0x82efb0b8(0xffffffff83344500,iVar9);
        if (iVar9 != 0) {
          FUN_82efcac0(piVar8 + 0x59b,&local_500,0x50);
          piVar8[0x5af] = (int)local_510[0];
          piVar8[0x5b2] = (int)((float)(longlong)*(int *)(iVar9 + 8) * 0.017453292);
          local_520[0] = (ulonglong)*(int *)(iVar9 + 4);
          piVar8[0x5b3] = (int)((float)(longlong)local_520[0] * 0.017453292);
          FUN_82efc940();
          return;
        }
      }
    }
    break;
  case 'a':
    piVar8[0x59d] = 0;
    piVar8[0x5a5] = 0;
    piVar8[0x5a8] = 0;
    piVar8[0x59e] = -1;
    piVar8[0x59b] = -1;
    piVar8[0x59c] = 2;
    piVar8[0x59f] = 0;
    piVar8[0x5a6] = -1;
    piVar8[0x5a2] = 0;
    piVar8[0x5a7] = 0;
    piVar8[0x5b2] = 0;
    piVar8[0x5a9] = 0;
    piVar8[0x5b3] = 0;
    piVar8[0x5aa] = -1;
    piVar8[0x5ab] = -1;
    piVar8[0x5ac] = -1;
    piVar8[0x5af] = 0;
    piVar8[0x5b0] = 0;
    piVar8[0x5b1] = 0;
    FUN_82efc940();
    return;
  case 'b':
    if (*(int *)(pcVar23 + 4) == 0) {
      local_52c = 0;
      local_53c = 0;
      FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
      func_0x82c238a8(0,piVar8,*(undefined8 *)(piVar29 + 0x184c),*(undefined8 *)(piVar29 + 0x184e),
                      *(undefined8 *)(piVar29 + 0x1850),*(undefined8 *)(piVar29 + 0x1852),
                      *(undefined8 *)(piVar29 + 0x1854),*(undefined8 *)(piVar29 + 0x1856),
                      *(undefined8 *)(piVar29 + 0x1858));
      FUN_82efc940();
      return;
    }
    local_510[0] = (char *)0x0;
    local_500 = func_0x82efae98(DAT_83577bc4,*(int *)(pcVar23 + 4),local_510);
    local_4f8 = 0;
    uStack_4f4 = 0xffffffff;
    iStack_4fc = 2;
    uVar7 = 0;
    uStack_4ec = 0;
    local_4f0 = 0;
    local_4e8 = 0;
    uStack_4e4 = 0;
    local_4e0 = 8;
    uStack_4dc = 1;
    local_4d8 = 0;
    uStack_4d4 = 0xffffffff;
    local_4d0 = 0;
    uStack_4cc = 0;
    local_4c8 = 0;
    local_4c4 = 0xffffffff;
    local_4c0 = 0xffffffff;
    local_4bc = -1;
    local_4b8 = 0;
    local_4b4 = 0;
    cVar21 = func_0x82904660(&local_500);
    if (cVar21 != '\0') {
      local_4e8 = (**(code **)(*piVar29 + 0x180))(piVar29);
      local_52c = 0;
      local_53c = 0;
      FUN_82efcac0(auStack_558,&local_4c8,0x18);
      func_0x82c238a8(uVar7,piVar8,CONCAT44(local_500,iStack_4fc),CONCAT44(local_4f8,uStack_4f4),
                      CONCAT44(local_4f0,uStack_4ec),CONCAT44(local_4e8,uStack_4e4),
                      CONCAT44(local_4e0,uStack_4dc),CONCAT44(local_4d8,uStack_4d4),
                      CONCAT44(local_4d0,uStack_4cc));
      FUN_82efc940();
      return;
    }
    break;
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case -0x7f:
  case -0x7d:
  case -0x5f:
  case -0x5d:
  case -0x32:
  case -0x31:
    func_0x82c213e0(piVar8,param_2);
    FUN_82efc940();
    return;
  case 'g':
    uVar24 = *(uint *)(pcVar23 + 4);
    if (piVar8[0x13] != 0) {
      uVar26 = uVar24 + 1;
      uVar24 = (((int)uVar24 >> 1) + (uint)((int)uVar24 < 0 && (uVar24 & 1) != 0)) * 2 +
               uVar26 + (((int)uVar26 >> 1) + (uint)((int)uVar26 < 0 && (uVar26 & 1) != 0) &
                        0x7fffffff) * -2;
    }
    if ((-1 < (int)uVar24) && ((int)uVar24 < 6)) {
      piVar8[uVar24 + 0x2fa] = 2;
      FUN_82efc940();
      return;
    }
    break;
  case 'h':
    uVar24 = *(uint *)(pcVar23 + 4);
    if (piVar8[0x13] != 0) {
      uVar26 = uVar24 + 1;
      uVar24 = (((int)uVar24 >> 1) + (uint)((int)uVar24 < 0 && (uVar24 & 1) != 0)) * 2 +
               uVar26 + (((int)uVar26 >> 1) + (uint)((int)uVar26 < 0 && (uVar26 & 1) != 0) &
                        0x7fffffff) * -2;
    }
    if ((-1 < (int)uVar24) && ((int)uVar24 < 6)) {
      piVar8[uVar24 + 0x2fa] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case 'k':
    iVar9 = *(int *)(pcVar23 + 4) + -1;
    if (iVar9 < 1) {
      if (iVar9 == -1) {
        piVar8[0x300] = 2;
        FUN_82efc940();
        return;
      }
      if (-1 < iVar9) {
        piVar8[*(int *)(pcVar23 + 4) + 0x2ff] = 2;
        FUN_82efc940();
        return;
      }
    }
    break;
  case 'l':
    iVar9 = *(int *)(pcVar23 + 4) + -1;
    if (iVar9 < 1) {
      if (iVar9 == -1) {
        piVar8[0x300] = 1;
        FUN_82efc940();
        return;
      }
      if (-1 < iVar9) {
        piVar8[*(int *)(pcVar23 + 4) + 0x2ff] = 1;
        FUN_82efc940();
        return;
      }
    }
    break;
  case 'm':
    piVar8[0x5b4] = -1;
    piVar8[0x5b5] = -1;
    FUN_82efc940();
    return;
  case 'n':
    piVar8[0x5b4] = *(int *)(pcVar23 + 4);
    piVar8[0x5b5] = *(int *)(pcVar23 + 8);
    FUN_82efc940();
    return;
  case 'o':
    lVar6 = 0;
    dVar31 = 0.20000000298023224;
    dVar30 = 0.0;
    do {
      iVar9 = func_0x82b7b3a8(DAT_83574a08,lVar6);
      if (iVar9 != 0) {
        uVar16 = *(undefined4 *)(pcVar23 + 4);
        *(undefined4 *)(iVar9 + 0x97c) = 1;
        *(undefined4 *)(iVar9 + 0x374) = 0;
        *(undefined4 *)(iVar9 + 0x984) = 1;
        *(undefined4 *)(iVar9 + 0x980) = uVar16;
        if (0 < *(int *)(pcVar23 + 8)) {
          *(float *)(iVar9 + 0x370) = (float)dVar30;
          *(undefined4 *)(iVar9 + 0x374) = 1;
          local_520[0] = (ulonglong)(short)*(undefined4 *)(pcVar23 + 8);
          *(short *)(iVar9 + 0x930) = (short)*(undefined4 *)(pcVar23 + 8);
          local_508 = (longlong)(int)((double)(longlong)local_520[0] * dVar31);
          *(short *)(iVar9 + 0x932) = (short)(int)((double)(longlong)local_520[0] * dVar31);
          if (0xc < (short)*(undefined4 *)(iVar9 + 0x930)) {
            *(undefined2 *)(iVar9 + 0x932) = 0xc;
          }
        }
      }
      lVar6 = lVar6 + 1;
    } while ((int)lVar6 < 2);
    FUN_82efc940();
    return;
  case 'p':
    if (piVar8[0x131] != 0x10) {
      FUN_82efcac0(&local_500,(ulonglong)(uint)piVar29[piVar8[0x131] + 0x1bbb] + 0x330,0x50);
      FUN_82efcac0(piVar29 + 0x1cca,&local_500,0x50);
      FUN_82efc940();
      return;
    }
    FUN_82efcac0(piVar29 + 0x1cca,(ulonglong)(uint)piVar29[0x1bb9] + 0x330,0x50);
    FUN_82efc940();
    return;
  case 'q':
    func_0x82c1fd20(piVar8,*(undefined4 *)(pcVar23 + 4));
    FUN_82efc940();
    return;
  case 'r':
    func_0x82c1fbd8(piVar8,*(undefined4 *)(pcVar23 + 4));
    FUN_82efc940();
    return;
  case 's':
  case 'u':
    func_0x82c1f8a0(piVar8,param_2);
    FUN_82efc940();
    return;
  case 't':
  case 'v':
    func_0x82c1f7f0(piVar8,param_2);
    FUN_82efc940();
    return;
  case 'y':
    if ((piVar29[0xb25] != 0) || (piVar29[0xb26] != 0)) {
      piVar8[0x161] = 1;
      if (piVar29[0x1b18] != -1) {
        iVar9 = (**(code **)(*piVar29 + 0xbc))(piVar29);
        if ((iVar9 < 0) || (9 < iVar9)) {
          piVar29 = (int *)0x0;
        }
        else {
          piVar29 = *(int **)((iVar9 + 0x5f) * 4 + DAT_83574a08);
        }
      }
      if (((piVar29 != (int *)0x0) && (piVar8 = (int *)piVar29[0x1bb9], piVar8[0x160] == 0)) &&
         (piVar8[0x15f] == 0)) {
        local_3e0 = 0;
        local_3dc = 0;
        local_3d8 = 0;
        local_3d4 = 0xffffffff;
        local_3cc = 0;
        local_3c8 = 0;
        local_3d0 = 0;
        local_3c0 = 8;
        local_3c4 = 0;
        local_3bc = 1;
        local_3b8 = 0;
        local_3b4 = 0xffffffff;
        local_3b0 = 0;
        local_3ac = 0;
        local_3a8 = 0;
        local_3a4 = 0xffffffff;
        local_3a0 = 0xffffffff;
        local_39c = 0xffffffff;
        local_398 = 0;
        local_394 = 0;
        iVar9 = func_0x82c642a8(piVar29,&local_3e0,0);
        if ((((iVar9 != 0) && (iVar9 = func_0x822c1278(piVar29,&local_3e0), iVar9 != 0)) &&
            ((*(short *)(iVar9 + 2) == 8 || (*(short *)(iVar9 + 2) == 9)))) &&
           (iVar9 = func_0x82c5fdc8(piVar29,piVar8,0xf4), iVar9 != 0)) {
          (**(code **)(*piVar8 + 0x7c))(piVar8,param_2);
          FUN_82efc940();
          return;
        }
      }
    }
    break;
  case 'z':
    if (DAT_8333b798 != 0) {
      iVar9 = func_0x82c8be68(piVar29);
      if (*(int *)(iVar9 + 0x130) == 0) {
        iVar9 = (**(code **)(*piVar29 + 0xbc))(piVar29);
        if ((-1 < iVar9) && (iVar9 < 10)) {
          func_0x82c8be68(*(undefined4 *)((iVar9 + 0x5f) * 4 + DAT_83574a08));
          func_0x82cf7190();
          FUN_82efc940();
          return;
        }
        func_0x82c8be68(0);
      }
      func_0x82cf7190();
      FUN_82efc940();
      return;
    }
    break;
  case '|':
    func_0x82c4fd08(*(undefined4 *)(*(int *)(piVar8[8] + 0x130) + 0x77d0));
    FUN_82efc940();
    return;
  case '~':
    func_0x82c1dda8(param_2,piVar29);
    FUN_82efc940();
    return;
  case -0x80:
    if (piVar8[0x313] != 0) break;
    if ((param_2 & 0xffffffff) == (ulonglong)(uint)piVar8[0x312]) {
      piVar8[0x312] = 0;
      FUN_82efc940();
      return;
    }
switchD_82c28160_caseD_6:
    func_0x8223e498(piVar8,param_2);
    break;
  case -0x7e:
  case -0x7c:
  case -0x5e:
  case -0x5c:
  case -0x30:
  case -0x2f:
    func_0x82c21888(piVar8,param_2);
    FUN_82efc940();
    return;
  case -0x7b:
    if (piVar29[0xbb6] == 0) {
      func_0x82c20ab8(piVar8,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8));
      FUN_82efc940();
      return;
    }
    break;
  case -0x7a:
    if (((piVar29[0xbb6] == 0) && (iVar9 = piVar29[0x1a0], iVar9 != 7)) &&
       ((iVar9 != 8 && ((iVar9 != 10 && (iVar9 != 9)))))) {
      piVar29[0xf4c] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x79:
    if ((((piVar29[0xbb6] == 0) && (iVar9 = piVar29[0x1a0], iVar9 != 7)) && (iVar9 != 8)) &&
       ((iVar9 != 10 && (iVar9 != 9)))) {
      piVar29[0xf4c] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case -0x76:
    cVar21 = *(char *)((int)piVar8 + 0x4d2);
    cVar20 = cVar21 + '\x01';
    *(char *)((int)piVar8 + 0x4d2) = cVar20;
    if (cVar20 < '\0') {
      *(char *)((int)piVar8 + 0x4d2) = cVar21;
    }
    piVar8[0x135] = *(int *)(pcVar23 + 4) + 1;
    psVar18 = (short *)func_0x822c2840(piVar29);
    if ((((psVar18 != (short *)0x0) && ((*psVar18 == 5 || (*psVar18 == 0xb)))) ||
        ((iVar9 = func_0x82b95cf8(psVar18), iVar9 != 0 &&
         (iVar9 = func_0x82b33120(psVar18), iVar9 != 0)))) && (piVar29[0x156e] == 5)) {
      iVar9 = func_0x82ba1240(piVar29,piVar29 + 0x156c,6);
      if (iVar9 == 0) {
        func_0x82b7fe00(auStack_160,piVar29 + 0x156c,0x157c);
        FUN_82efc940();
        return;
      }
      piVar29[0x156e] = 6;
      FUN_82efc940();
      return;
    }
    break;
  case -0x75:
    if (piVar29[0xbb6] == 0) {
      piVar8 = piVar8 + 0x26b;
      lVar6 = 0x57;
      do {
        piVar8[-0x56] = 0;
        piVar8 = piVar8 + 1;
        *piVar8 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      FUN_82efc940();
      return;
    }
    break;
  case -0x74:
    goto switchD_82c28160_caseD_8c;
  case -0x73:
  case -0x19:
    if ((DAT_8333a2c8 == 0) && ((param_2 & 0xffffffff) == (ulonglong)(uint)piVar8[0x338])) {
      piVar8[0x165] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x72:
    *(undefined1 *)((int)piVar8 + 0x4d3) = 1;
    FUN_82efc940();
    return;
  case -0x71:
    if ((piVar29[0xbb6] == 0) && (piVar29[0x156b] == 0)) {
      FUN_82efcac0(piVar29 + 0x156c,piVar8 + 0xf4,0x50);
      piVar29[0x156e] = 0;
      if ((piVar29[0x3de] != 0) && (piVar29[0x156a] != 0)) {
        iVar9 = piVar29[0x1bb9];
        FUN_82efcac0(auStack_558,iVar9 + 0x368,0x18);
        cVar21 = func_0x82b97cc0(piVar29 + 0x1555,*(undefined8 *)(iVar9 + 0x330),
                                 *(undefined8 *)(iVar9 + 0x338),*(undefined8 *)(iVar9 + 0x340),
                                 *(undefined8 *)(iVar9 + 0x348),*(undefined8 *)(iVar9 + 0x350),
                                 *(undefined8 *)(iVar9 + 0x358),*(undefined8 *)(iVar9 + 0x360));
        if (cVar21 != '\0') {
          piVar29[0x1557] = 0;
          piVar29[0x155f] = 0;
          piVar29[0x1562] = 0;
          piVar29[0x1558] = -1;
          piVar29[0x1555] = -1;
          piVar29[0x1556] = 2;
          piVar29[0x1559] = 0;
          piVar29[0x1560] = -1;
          piVar29[0x155c] = 0;
          piVar29[0x1561] = 0;
          piVar29[0x1563] = 0;
          piVar29[0x1564] = -1;
          piVar29[0x1565] = -1;
          piVar29[0x1566] = -1;
          piVar29[0x1569] = 0;
          piVar29[0x156a] = 0;
          iVar9 = func_0x82ba1240(piVar29,piVar29 + 0x156c,5);
          if (iVar9 != 0) {
            piVar29[0x156e] = 5;
          }
        }
      }
      if (piVar29[0x156e] != 0) {
        piVar29[0x156b] = 1;
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x70:
    if (piVar29[0xbb6] == 0) {
      piVar29[0xe20] = 0;
      iVar14 = 0;
      iVar10 = piVar29[0x1c8a];
      if (0 < *(int *)(iVar10 + 0x60)) {
        do {
          iVar14 = iVar14 + 1;
          iVar15 = *(int *)(iVar9 + *(int *)(iVar10 + 100));
          iVar9 = iVar9 + 4;
          *(uint *)(iVar15 + 0x74) = *(uint *)(iVar15 + 0x74) | 0x100;
        } while (iVar14 < *(int *)(iVar10 + 0x60));
      }
      iVar9 = (**(code **)(*piVar29 + 0x128))(piVar29);
      if (iVar9 != 0) {
        uVar7 = (**(code **)(*piVar29 + 0x128))(piVar29);
        func_0x82d62970(uVar7,0xffffffffffffffff,0x100);
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x6f:
    if (piVar29[0xbb6] == 0) {
      iVar10 = piVar29[0x1c8a];
      iVar14 = 0;
      piVar29[0xe20] = -1;
      if (0 < *(int *)(iVar10 + 0x60)) {
        do {
          iVar14 = iVar14 + 1;
          iVar15 = *(int *)(iVar9 + *(int *)(iVar10 + 100));
          iVar9 = iVar9 + 4;
          *(uint *)(iVar15 + 0x74) = *(uint *)(iVar15 + 0x74) & 0xfffffeff;
        } while (iVar14 < *(int *)(iVar10 + 0x60));
      }
      iVar9 = (**(code **)(*piVar29 + 0x128))(piVar29);
      if (iVar9 != 0) {
        uVar7 = (**(code **)(*piVar29 + 0x128))(piVar29);
        func_0x82d62970(uVar7,0xfffffffffffffeff,0);
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x6e:
    if (((piVar29[0xbb6] == 0) && (piVar8[0x137] = *(int *)(pcVar23 + 4) + 1, piVar29[0x1b18] == -1)
        ) && ((int *)piVar29[0x1bb9] == piVar8)) {
      lVar6 = 2;
      iVar9 = 0x180;
      do {
        if (((((-1 < lVar6 + -2) && ((int)(lVar6 + -2) < 10)) &&
             (piVar8 = *(int **)(iVar9 + DAT_83574a08 + -4), piVar8 != (int *)0x0)) &&
            ((piVar8 != piVar29 && (piVar8[0x1b0e] != 0)))) && (piVar8[0x1b18] == piVar29[0x199])) {
          *(undefined4 *)(piVar8[0x1bb9] + 0x4dc) = 3;
        }
        if (((-1 < lVar6 + -1) && ((int)(lVar6 + -1) < 10)) &&
           ((piVar8 = *(int **)(iVar9 + DAT_83574a08), piVar8 != (int *)0x0 &&
            (((piVar8 != piVar29 && (piVar8[0x1b0e] != 0)) && (piVar8[0x1b18] == piVar29[0x199])))))
           ) {
          *(undefined4 *)(piVar8[0x1bb9] + 0x4dc) = 3;
        }
        iVar10 = (int)lVar6;
        if ((((-1 < iVar10) && (iVar10 < 10)) &&
            ((piVar8 = *(int **)(iVar9 + DAT_83574a08 + 4), piVar8 != (int *)0x0 &&
             ((piVar8 != piVar29 && (piVar8[0x1b0e] != 0)))))) && (piVar8[0x1b18] == piVar29[0x199])
           ) {
          *(undefined4 *)(piVar8[0x1bb9] + 0x4dc) = 3;
        }
        if (((((-1 < lVar6 + 1) && ((int)(lVar6 + 1) < 10)) &&
             (piVar8 = *(int **)(iVar9 + DAT_83574a08 + 8), piVar8 != (int *)0x0)) &&
            ((piVar8 != piVar29 && (piVar8[0x1b0e] != 0)))) && (piVar8[0x1b18] == piVar29[0x199])) {
          *(undefined4 *)(piVar8[0x1bb9] + 0x4dc) = 3;
        }
        if (((-1 < lVar6 + 2) && ((int)(lVar6 + 2) < 10)) &&
           ((piVar8 = *(int **)(iVar9 + DAT_83574a08 + 0xc), piVar8 != (int *)0x0 &&
            (((piVar8 != piVar29 && (piVar8[0x1b0e] != 0)) && (piVar8[0x1b18] == piVar29[0x199])))))
           ) {
          *(undefined4 *)(piVar8[0x1bb9] + 0x4dc) = 3;
        }
        lVar6 = lVar6 + 5;
        iVar9 = iVar9 + 0x14;
      } while (iVar10 + 3 < 10);
      FUN_82efc940();
      return;
    }
    break;
  case -0x6d:
    if (piVar29[0xbb6] == 0) {
      piVar29[0x1b1a] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x6c:
    if (piVar29[0xbb6] == 0) {
      piVar29[0x1b1a] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case -0x6a:
    if ((piVar29[0xbb6] == 0) &&
       (((((iVar9 = (**(code **)(*piVar29 + 0xbc))(piVar29), iVar9 < 0 || (9 < iVar9)) ||
          (iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08), iVar9 == 0)) ||
         ((piVar29[0xc11] != 0x18 || (iVar10 = func_0x82ba5ec8(iVar9), iVar10 == 0)))) ||
        (*(int *)(iVar9 + 0x3d14) == 0)))) {
      piVar8[0x30b] = 1;
      piVar8[0x30c] = *(int *)(pcVar23 + 4);
      piVar8[0x30d] = *(int *)(pcVar23 + 8);
      if (*(int *)(pcVar23 + 0xc) == 0) {
        piVar8[0x30f] = 0;
        piVar8[0x311] = 0;
        piVar8[0x30e] = 0x3f490fdb;
        FUN_82efc940();
        return;
      }
      local_520[0] = (ulonglong)*(int *)(pcVar23 + 0xc);
      piVar8[0x30f] = 0;
      piVar8[0x311] = 0;
      piVar8[0x30e] = (int)((float)(longlong)local_520[0] * 0.017453292);
      FUN_82efc940();
      return;
    }
    break;
  case -0x69:
    if (piVar29[0xbb6] == 0) {
      piVar8[0x30b] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case -0x67:
    if (piVar29[0xbb6] == 0) {
      if (piVar8[0x138] != -1) {
        piVar8[0x13a] = *(int *)(pcVar23 + 4);
        uVar28 = (ulonglong)*(uint *)(pcVar23 + 8);
        iVar9 = *(int *)(piVar8[0x11] + 4);
        if (0 < (int)*(uint *)(pcVar23 + 8)) {
          do {
            iVar9 = (uint)*(ushort *)(iVar9 + 2) + iVar9;
            uVar28 = uVar28 - 1;
          } while (uVar28 != 0);
        }
        iVar9 = func_0x82754e90(piVar29,*(undefined4 *)(iVar9 + 4));
        piVar8[0x13b] = iVar9;
        FUN_82efc940();
        return;
      }
      piVar8[0x138] = *(int *)(pcVar23 + 4);
      uVar28 = (ulonglong)*(uint *)(pcVar23 + 8);
      iVar9 = *(int *)(piVar8[0x11] + 4);
      if (0 < (int)*(uint *)(pcVar23 + 8)) {
        do {
          iVar9 = (uint)*(ushort *)(iVar9 + 2) + iVar9;
          uVar28 = uVar28 - 1;
        } while (uVar28 != 0);
      }
      iVar9 = func_0x82754e90(piVar29,*(undefined4 *)(iVar9 + 4));
      piVar8[0x139] = iVar9;
      FUN_82efc940();
      return;
    }
    break;
  case -0x66:
    uVar24 = *(uint *)(pcVar23 + 4);
    if (uVar24 < 4) {
      if (uVar24 == 1) {
        piVar8[(piVar8[0x13] == 0) + 0x2e6] = 1;
        FUN_82efc940();
        return;
      }
      if (uVar24 == 2) {
        piVar8[(piVar8[0x13] == 0 ^ 1) + 0x2e8] = 1;
        FUN_82efc940();
        return;
      }
      if (uVar24 != 0) {
        piVar8[(piVar8[0x13] == 0) + 0x2e8] = 1;
        FUN_82efc940();
        return;
      }
      piVar8[0x2e7 - (uint)(piVar8[0x13] == 0)] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x65:
    uVar24 = *(uint *)(pcVar23 + 4);
    if (uVar24 < 4) {
      if (uVar24 == 1) {
        piVar8[(piVar8[0x13] == 0) + 0x2e6] = 2;
        FUN_82efc940();
        return;
      }
      if (uVar24 == 2) {
        piVar8[(piVar8[0x13] == 0 ^ 1) + 0x2e8] = 2;
        FUN_82efc940();
        return;
      }
      if (uVar24 != 0) {
        piVar8[(piVar8[0x13] == 0) + 0x2e8] = 2;
        FUN_82efc940();
        return;
      }
      piVar8[0x2e7 - (uint)(piVar8[0x13] == 0)] = 2;
      FUN_82efc940();
      return;
    }
    break;
  case -100:
    if (piVar29[0xbb6] == 0) {
      if (piVar29[0x1a0b] == 0) {
        piVar29[0x1a13] = piVar29[0xf6f];
      }
      piVar29[0x1a14] = 3;
      piVar29[0x1a15] = 0x3f800000;
      piVar29[0x1a16] = 0x3f800000;
      piVar29[0x1a0b] = -1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x62:
    piVar8[0x305] = 2;
    FUN_82efc940();
    return;
  case -0x61:
    piVar8[0x305] = 1;
    FUN_82efc940();
    return;
  case -0x55:
    piVar29[0x1a17] = 1;
    fVar4 = 0.0;
    uVar24 = *(int *)(pcVar23 + 4) - 1;
    local_520[0] = (ulonglong)(100 - *(int *)(pcVar23 + 8));
    fVar3 = (float)(longlong)local_520[0] * 0.01;
    if ((0.0 <= fVar3) && (fVar4 = fVar3, 1.0 < fVar3)) {
      fVar4 = 1.0;
    }
    if (uVar24 == 0xffffffff) {
      piVar29[0x1a19] = (int)fVar4;
      piVar29[0x1a1a] = piVar29[0x1a19];
    }
    else if ((-1 < (int)uVar24) && ((int)uVar24 < 2)) {
      piVar29[*(int *)(pcVar23 + 4) + 0x1a18] = (int)fVar4;
    }
    if (fVar4 <= 0.0) {
      if (-1 < (int)uVar24) {
        piVar29[0x1a18] = 1 << (uVar24 & 0x3f) | piVar29[0x1a18];
        FUN_82efc940();
        return;
      }
      piVar29[0x1a18] = piVar29[0x1a18] | 3;
      FUN_82efc940();
      return;
    }
    break;
  case -0x54:
    piVar8[0x2f9] = *(int *)(pcVar23 + 4);
    FUN_82efc940();
    return;
  case -0x53:
    func_0x828d5820(piVar29,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8));
    FUN_82efc940();
    return;
  case -0x52:
    local_520[0] = (ulonglong)*(int *)(pcVar23 + 4);
    piVar29[0xe2b] = (int)(float)(longlong)local_520[0];
    FUN_82efc940();
    return;
  case -0x51:
    piVar8[0x153] = 1;
    FUN_82efc940();
    return;
  case -0x50:
    piVar8[0x135] = 2;
    piVar29[0x158b] = *(int *)(pcVar23 + 4);
    iVar9 = *(int *)(pcVar23 + 8);
    piVar29[0xf41] = 1;
    piVar29[0x158c] = iVar9;
    FUN_82efc940();
    return;
  case -0x4c:
    piVar8[0x308] = *(int *)(pcVar23 + 4);
    FUN_82efc940();
    return;
  case -0x4b:
    piVar8[0x308] = 0;
    FUN_82efc940();
    return;
  case -0x49:
  case -0x47:
    iVar9 = (**(code **)(*piVar29 + 0x180))(piVar29);
    if (iVar9 != 0) {
LAB_82c29114:
      piVar8[0x2f7] = 1;
      FUN_82efc940();
      return;
    }
    goto LAB_82c290e4;
  case -0x46:
    iVar9 = (**(code **)(*piVar29 + 0x180))(piVar29);
    if (iVar9 == 0) goto LAB_82c29114;
LAB_82c290e4:
    piVar8[0x2f7] = 0;
    FUN_82efc940();
    return;
  case -0x45:
    piVar29[0xc9a] = 0;
    FUN_82efc940();
    return;
  case -0x43:
    (**(code **)(*piVar29 + 0x16c))(piVar29,piVar8,param_2);
    FUN_82efc940();
    return;
  case -0x41:
    local_520[0] = (ulonglong)*(int *)(pcVar23 + 4);
    piVar8[0x2ea] = (int)(float)(longlong)local_520[0];
    FUN_82efc940();
    return;
  case -0x40:
    func_0x82c21948(piVar8,param_2);
    FUN_82efc940();
    return;
  case -0x3d:
    iVar9 = *(int *)(pcVar23 + 4);
    uVar24 = *(uint *)(pcVar23 + 0xc);
    iVar10 = func_0x82b7b2f8(DAT_83574a08);
    if (*(int *)(iVar10 + 0x96c) == iVar9) {
      uVar24 = *(uint *)(iVar10 + 0x970);
    }
    uVar27 = (ulonglong)uVar24;
    uVar28 = func_0x82cd7d68(iVar10,8,iVar9);
    if ((int)uVar24 < 0) {
      if (0 < (int)uVar28) {
        trapWord(6,uVar28,0);
        uVar27 = (ulonglong)*(uint *)(DAT_83574a08 + 0xa0) -
                 (longlong)(int)((ulonglong)*(uint *)(DAT_83574a08 + 0xa0) / (uVar28 & 0xffffffff))
                 * (longlong)(int)uVar28;
      }
      uVar27 = ((uVar27 & 0xffffffff) >> 0x1f) - 1 & uVar27;
    }
    lVar6 = 0;
    dVar31 = 0.20000000298023224;
    dVar30 = 0.0;
    do {
      iVar10 = func_0x82b7b3a8(DAT_83574a08,lVar6);
      *(char *)(iVar10 + 0x445) = (char)uVar27;
      *(char *)(iVar10 + 0x444) = (char)iVar9;
      uVar7 = func_0x82cd1598(iVar10,*(int *)(iVar10 + 0x444) >> 0x18,
                              (*(int *)(iVar10 + 0x444) << 8) >> 0x18);
      FUN_82efcac0(auStack_1f0,uVar7,0x68);
      FUN_82efcac0(iVar10 + 0x470,auStack_1f0,0x68);
      *(float *)(iVar10 + 0x370) = (float)dVar30;
      *(undefined4 *)(iVar10 + 0x43c) = 1;
      *(undefined4 *)(iVar10 + 0x374) = 1;
      local_520[0] = (ulonglong)(short)*(undefined4 *)(pcVar23 + 8);
      *(short *)(iVar10 + 0x930) = (short)*(undefined4 *)(pcVar23 + 8);
      local_508 = (longlong)(int)((double)(longlong)local_520[0] * dVar31);
      *(short *)(iVar10 + 0x932) = (short)(int)((double)(longlong)local_520[0] * dVar31);
      if (0xc < (short)*(undefined4 *)(iVar10 + 0x930)) {
        *(undefined2 *)(iVar10 + 0x932) = 0xc;
      }
      func_0x82cd1d90(iVar10,piVar29);
      func_0x82cd1ff0(iVar10,piVar29);
      lVar6 = lVar6 + 1;
      *(undefined4 *)(iVar10 + 0x438) = 0;
      *(undefined4 *)(iVar10 + 0x454) = 0;
      *(undefined4 *)(iVar10 + 0x458) = 0;
    } while ((int)lVar6 < 2);
    if ((DAT_83574a00 != 0) && (iVar9 = func_0x82ee8cc0(), iVar9 != 0)) {
      lVar6 = 2;
      iVar9 = 0x180;
      do {
        if (((-1 < lVar6 + -2) && ((int)(lVar6 + -2) < 10)) &&
           (iVar10 = *(int *)(iVar9 + DAT_83574a08 + -4), iVar10 != 0)) {
          *(uint *)(iVar10 + 0x3f10) = *(uint *)(iVar10 + 0x3f10) & 0xdfffffff;
        }
        if (((-1 < lVar6 + -1) && ((int)(lVar6 + -1) < 10)) &&
           (iVar10 = *(int *)(iVar9 + DAT_83574a08), iVar10 != 0)) {
          *(uint *)(iVar10 + 0x3f10) = *(uint *)(iVar10 + 0x3f10) & 0xdfffffff;
        }
        iVar10 = (int)lVar6;
        if (((-1 < iVar10) && (iVar10 < 10)) &&
           (iVar14 = *(int *)(iVar9 + DAT_83574a08 + 4), iVar14 != 0)) {
          *(uint *)(iVar14 + 0x3f10) = *(uint *)(iVar14 + 0x3f10) & 0xdfffffff;
        }
        if (((-1 < lVar6 + 1) && ((int)(lVar6 + 1) < 10)) &&
           (iVar14 = *(int *)(iVar9 + DAT_83574a08 + 8), iVar14 != 0)) {
          *(uint *)(iVar14 + 0x3f10) = *(uint *)(iVar14 + 0x3f10) & 0xdfffffff;
        }
        if (((-1 < lVar6 + 2) && ((int)(lVar6 + 2) < 10)) &&
           (iVar14 = *(int *)(iVar9 + DAT_83574a08 + 0xc), iVar14 != 0)) {
          *(uint *)(iVar14 + 0x3f10) = *(uint *)(iVar14 + 0x3f10) & 0xdfffffff;
        }
        lVar6 = lVar6 + 5;
        iVar9 = iVar9 + 0x14;
      } while (iVar10 + 3 < 10);
      FUN_82efc940();
      return;
    }
    break;
  case -0x3c:
    iVar9 = func_0x82b7b3a8(DAT_83574a08,piVar29[0xbbf]);
    if (*(int *)(iVar9 + 0x968) == 0) {
      lVar6 = 0;
      dVar31 = 0.0;
      do {
        iVar10 = func_0x82b7b3a8(DAT_83574a08,lVar6);
        *(undefined4 *)(iVar10 + 0x434) = 1;
        iVar9 = piVar29[0x199];
        *(float *)(iVar10 + 0x370) = (float)dVar31;
        *(undefined4 *)(iVar10 + 0x438) = 0;
        *(undefined4 *)(iVar10 + 0x374) = 1;
        *(int *)(iVar10 + 0x440) = iVar9;
        func_0x82cd1620();
        func_0x82cd1690(iVar10);
        iVar9 = piVar29[0x199];
        lVar6 = lVar6 + 1;
        *(undefined4 *)(iVar10 + 0x458) = 3;
        *(int *)(iVar10 + 0x454) = iVar9;
      } while ((int)lVar6 < 2);
    }
switchD_82c28160_caseD_8c:
    func_0x82b33760();
    func_0x82b38ae8();
    FUN_82efc940();
    return;
  case -0x3b:
    piVar8[0x2f9] = -1;
    FUN_82efc940();
    return;
  case -0x38:
    func_0x82c5db38(piVar29,1,*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8),
                    *(undefined4 *)(pcVar23 + 0xc));
    if (DAT_8333a2b8 != 0) {
      piVar29[0x1a17] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x37:
    func_0x82c5db38(piVar29,0,0xffffffffffffffff,0xffffffffffffffff,0xffffffffffffffff);
    if (DAT_8333a2b8 != 0) {
      piVar29[0x1a17] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case -0x36:
    piVar8[0x5b6] = *(int *)(pcVar23 + 4);
    FUN_82efc940();
    return;
  case -0x35:
    piVar8[0x5b6] = -1;
    FUN_82efc940();
    return;
  case -0x34:
    if ((((*(int *)(pcVar23 + 4) == 1) && (DAT_83574a08 != 0)) &&
        (iVar10 = func_0x82b7baa8(DAT_83574a08,0), iVar9 = DAT_835329a0, iVar10 != 0)) &&
       (DAT_835329a0 != 0)) {
      piVar8 = local_460 + 2;
      local_460[2] = 0;
      local_460[1] = 0xffffffff;
      lVar6 = 8;
      do {
        piVar8 = piVar8 + 1;
        *piVar8 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      piVar8 = local_460 + 3;
      local_460[3] = 0xffffffff;
      local_460[0] = 0x38;
      lVar6 = 7;
      do {
        piVar8 = piVar8 + 1;
        *piVar8 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      iVar10 = *(int *)(iVar10 + 0x76ac);
      if (iVar10 == 1) {
        local_460[3] = 0;
      }
      else {
        if (iVar10 == 2) {
          local_460[3] = 2;
          func_0x82d53c70(iVar9,local_460);
          FUN_82efc940();
          return;
        }
        if (iVar10 == 3) {
          local_460[3] = 1;
          func_0x82d53c70(iVar9,local_460);
          FUN_82efc940();
          return;
        }
      }
      func_0x82d53c70(iVar9,local_460);
      FUN_82efc940();
      return;
    }
    break;
  case -0x33:
    piVar8[0x306] = *(int *)(pcVar23 + 4);
    FUN_82efc940();
    return;
  case -0x2d:
    piVar8[0x307] = *(int *)(pcVar23 + 4) + -1;
    FUN_82efc940();
    return;
  case -0x2c:
    if (piVar29[0xbb6] == 0) {
      iVar9 = (**(code **)(*piVar29 + 0xb8))(piVar29);
      if (iVar9 != 0) {
        *(int *)(*(int *)(piVar8[8] + 0x130) + 0x76d4) = *(int *)(pcVar23 + 4) + 1;
      }
      piVar8[0x13c] = 1;
      if (*(int *)(pcVar23 + 4) == 2) {
        piVar8[0x13d] = 1;
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x2b:
    if (piVar29[0xbb6] == 0) {
      piVar29[0xf9c] = 0;
      piVar29[0xf9d] = 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x29:
    piVar8[0x155] = 1;
    FUN_82efc940();
    return;
  case -0x27:
    if (piVar8[0x13] != 0) {
      piVar8[0x157] = 1;
      piVar8[0x15a] = 1;
      FUN_82efc940();
      return;
    }
    piVar8[0x157] = 0;
    piVar8[0x15a] = 1;
    FUN_82efc940();
    return;
  case -0x26:
    if (piVar8[0x13] != 0) {
      piVar8[0x157] = 0;
      piVar8[0x15a] = 1;
      FUN_82efc940();
      return;
    }
    piVar8[0x157] = 1;
    piVar8[0x15a] = 1;
    FUN_82efc940();
    return;
  case -0x25:
    piVar8[0x15b] = 1;
    FUN_82efc940();
    return;
  case -0x24:
    goto switchD_82c28160_caseD_dc;
  case -0x23:
    func_0x82b9f758(piVar29,piVar8,piVar8 + 0xcc,1);
    piVar8[0x15c] = 1;
    if ((DAT_8333a240 == 0) || (piVar29[0xc66] != 0)) {
      iVar9 = *(int *)(pcVar23 + 4);
      piVar8[0x15d] = iVar9;
      if ((-1 < iVar9) && (piVar8[0x13] == 0)) {
        piVar8[0x15d] = 1 - iVar9;
      }
      piVar8[0x15e] = *(int *)(pcVar23 + 8);
      if (piVar29[0xc66] != 0) {
        piVar29[0x14b1] = 1;
      }
    }
    piVar8[0x2c3] = 1;
    piVar8[0x2e4] = 1;
    piVar8[0x2d9] = 1;
    iVar9 = DAT_8344ac98;
    iVar10 = func_0x82b9c870(piVar29,piVar8 + 0xcc);
    if (((iVar9 != 0) && (iVar10 != 0)) && ((iVar14 = piVar29[0x199], iVar14 == 0 || (iVar14 == 1)))
       ) {
      local_508 = 0x100000002;
      iVar14 = func_0x82b87dc8(iVar9,*(undefined4 *)((int)&local_508 + iVar14 * 4));
      if (iVar14 != 0) {
        func_0x82b93858(iVar9,piVar29[0x199],*(byte *)(iVar10 + 0x24) & 0x1f);
        if ((*(uint *)(iVar10 + 0x70) & 2) != 0) {
          func_0x82b8bd18(iVar9,piVar29[0x199]);
        }
        func_0x82b87d80(iVar9,*(undefined4 *)((int)&local_508 + piVar29[0x199] * 4),0);
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x22:
    piVar8[0x154] = 0;
    if (piVar29[0xc8f] == 0) {
      piVar8[0x15f] = 1;
      iVar9 = func_0x82c5dc88(piVar29,piVar8 + 0xcc);
      if (iVar9 != 0) {
        local_520[0] = (ulonglong)(int)(uint)*(ushort *)(pcVar23 + 2);
        func_0x82c1e120((double)local_520[0],piVar8,0x80);
        FUN_82efc940();
        return;
      }
      if ((float)piVar8[0x84] == 0.0) {
        local_520[0] = (ulonglong)(int)(uint)*(ushort *)(pcVar23 + 2);
        func_0x82c1e0c8((double)local_520[0],piVar8,0x80);
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x21:
    local_4b0 = 0;
    iStack_4ac = 0;
    local_4a8 = 0;
    uVar7 = 0;
    uStack_4a4 = 0xffffffff;
    local_4a0 = 0;
    uStack_49c = 0;
    uStack_494 = 0;
    local_498 = 0;
    local_490 = 8;
    iVar9 = 0;
    uStack_48c = 1;
    local_488 = 0;
    uStack_484 = 0xffffffff;
    local_480 = 0;
    uStack_47c = 0;
    local_478 = 0;
    local_474 = 0xffffffff;
    local_470 = 0xffffffff;
    local_46c = -1;
    local_468 = 0;
    local_464 = 0;
    local_510[0] = pcVar23;
    if (*(int *)(pcVar23 + 4) == 0) {
      if (piVar8[0x131] == 0x10) {
        func_0x82ba15d0(piVar29,piVar29 + 0x184c);
      }
      FUN_82efcac0(&local_500,piVar29 + 0x184c,0x50);
      if (((iStack_4fc == 2) &&
          (((((0 < local_500 && (local_500 < 9)) ||
             ((local_500 == 0x2b || ((local_500 == 0x2c || (local_500 == 0x2d)))))) ||
            (local_500 == 0x30)) || (local_500 == 0x2f)))) ||
         (((local_4bc == 1 || (local_4bc == 0x14)) || (local_4bc == 0x1c)))) {
        puVar12 = (undefined8 *)(**(code **)(*piVar29 + 0x20c))(auStack_110,piVar29);
        local_52c = 0;
        local_53c = 0;
        FUN_82efcac0(auStack_558,puVar12 + 7,0x18);
        func_0x82c238a8(uVar7,piVar8,*puVar12,puVar12[1],puVar12[2],puVar12[3],puVar12[4],puVar12[5]
                        ,puVar12[6]);
      }
      else {
        local_52c = 0;
        local_53c = 0;
        FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
        func_0x82c238a8(uVar7,piVar8,*(undefined8 *)(piVar29 + 0x184c),
                        *(undefined8 *)(piVar29 + 0x184e),*(undefined8 *)(piVar29 + 0x1850),
                        *(undefined8 *)(piVar29 + 0x1852),*(undefined8 *)(piVar29 + 0x1854),
                        *(undefined8 *)(piVar29 + 0x1856),*(undefined8 *)(piVar29 + 0x1858));
      }
      goto LAB_82c2a2ac;
    }
    func_0x82c642a8(piVar29,&local_4b0,local_510);
    cVar21 = func_0x82904660(&local_4b0);
    iVar9 = local_498;
    if (cVar21 == '\0') {
      local_52c = 0;
      local_53c = 0;
      local_510[0] = pcVar23;
      FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
      func_0x82c238a8(uVar7,piVar8,*(undefined8 *)(piVar29 + 0x184c),
                      *(undefined8 *)(piVar29 + 0x184e),*(undefined8 *)(piVar29 + 0x1850),
                      *(undefined8 *)(piVar29 + 0x1852),*(undefined8 *)(piVar29 + 0x1854),
                      *(undefined8 *)(piVar29 + 0x1856),*(undefined8 *)(piVar29 + 0x1858));
      if ((piVar29[0x1b0e] != 0) && (piVar29[0x1b18] == -1)) {
        FUN_82efcac0(auStack_558,piVar29 + 0x185a,0x18);
        iVar9 = func_0x82c26910(piVar8,*(undefined8 *)(piVar29 + 0x184c),
                                *(undefined8 *)(piVar29 + 0x184e),*(undefined8 *)(piVar29 + 0x1850),
                                *(undefined8 *)(piVar29 + 0x1852),*(undefined8 *)(piVar29 + 0x1854),
                                *(undefined8 *)(piVar29 + 0x1856),*(undefined8 *)(piVar29 + 0x1858))
        ;
        if (iVar9 < 2) {
          if (((DAT_83574a08 == 0) || (iVar9 = piVar29[0x1b1d], iVar9 < 0)) || (9 < iVar9)) {
            uVar28 = 0;
          }
          else {
            uVar28 = (ulonglong)*(uint *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
          }
          if (uVar28 != 0) {
            func_0x82b961a8(uVar28,uVar28 + 0x6130,0);
            FUN_82efc940();
            return;
          }
        }
      }
      break;
    }
    iVar10 = *(int *)(local_510[0] + 4);
    iVar14 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    if ((iVar14 != 0) && (*(int *)(local_510[0] + 8) != 0)) {
      iVar10 = *(int *)(local_510[0] + 8);
    }
    if (iVar10 < 0xfca) {
      if (iVar10 == 0xfc9) {
LAB_82c2a1b8:
        uVar22 = 0;
        goto LAB_82c2a1f0;
      }
      if (2999 < iVar10) {
        if (iVar10 < 0xbba) {
          FUN_82efcac0(piVar29 + 0xbfc,&local_4b0,0x50);
        }
        else if (iVar10 == 0xfc8) goto LAB_82c2a1b8;
      }
    }
    else {
      if (iVar10 == 0xfd2) {
        uVar22 = 2;
      }
      else {
        if (iVar10 != 0xfd3) goto LAB_82c2a2ac;
        uVar22 = 1;
      }
LAB_82c2a1f0:
      uVar5 = 0;
      if (piVar29 != (int *)0xffffa9c2) {
        if ((*(short *)(piVar29 + 0x1590) == 8) || (*(short *)(piVar29 + 0x1590) == 9)) {
          uVar5 = 5;
        }
        else if ((piVar29 != (int *)0xffffa9c2) &&
                ((*(short *)(piVar29 + 0x1590) == 6 || (*(short *)(piVar29 + 0x1590) == 7)))) {
          uVar5 = 1;
        }
      }
      piVar13 = piVar29;
      if (((piVar8[0x137] != 2) || (piVar29[0x1b0e] == 0)) ||
         ((iVar10 = (**(code **)(*piVar29 + 0xbc))(piVar29), -1 < iVar10 &&
          ((iVar10 < 10 &&
           (piVar13 = *(int **)((iVar10 + 0x5f) * 4 + DAT_83574a08), piVar13 != (int *)0x0)))))) {
        func_0x82c8d120(piVar13,uVar5,uVar22);
      }
    }
LAB_82c2a2ac:
    local_508._4_4_ = 0;
    local_508._0_4_ = piVar29;
    iVar10 = (**(code **)(*piVar29 + 0xbc))(piVar29);
    if ((iVar10 < 0) || (9 < iVar10)) {
      uVar16 = 0;
    }
    else {
      uVar16 = *(undefined4 *)((iVar10 + 0x5f) * 4 + DAT_83574a08);
    }
    local_508 = CONCAT44(local_508._0_4_,uVar16);
    lVar6 = 0;
    uVar22 = 0xb;
    do {
      iVar10 = *(int *)((int)&local_508 + (int)lVar6);
      bVar1 = false;
      if (iVar10 != 0) {
        if ((*(int *)(iVar10 + 0x2c94) != 0) || (*(int *)(iVar10 + 0x2c98) != 0)) {
          bVar1 = true;
        }
        if (((*(int *)(iVar10 + 0x74b0) != 0) || (bVar1)) &&
           (iVar14 = *(int *)(local_510[0] + (int)lVar6 + 4), iVar14 < 0xfc)) {
          if (iVar14 < 0xfa) {
            if ((iVar14 < 0xe6) || (0xe7 < iVar14)) goto LAB_82c2a398;
            *(undefined4 *)(iVar10 + 0x2d10) = 0;
            uVar5 = 0;
            piVar29[0xf3f] = 0;
          }
          else {
            *(undefined4 *)(iVar10 + 0x2d10) = 2;
            uVar5 = 0xb;
            piVar29[0xf3f] = (int)uVar22;
          }
          piVar29[0xf3e] = 1;
          iVar10 = func_0x82c1dcc8(uVar5);
          piVar29[0xf40] = iVar10;
        }
      }
LAB_82c2a398:
      lVar6 = lVar6 + 4;
    } while ((int)lVar6 < 8);
    piVar29[0x1077] = iVar9;
    if (((piVar29[0x1b0e] != 0) && (piVar29[0x1b18] == -1)) &&
       ((iVar10 = (**(code **)(*piVar29 + 0xbc))(piVar29), -1 < iVar10 &&
        (((iVar10 < 10 && (iVar10 = *(int *)((iVar10 + 0x5f) * 4 + DAT_83574a08), iVar10 != 0)) &&
         (iVar14 = func_0x8223a410(*(undefined4 *)(*(int *)(iVar10 + 0x6ee4) + 0x24),0,0xdf),
         iVar14 == 0)))))) {
      *(int *)(iVar10 + 0x41dc) = iVar9;
    }
    if (iVar9 == 0) {
      iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      if (iVar9 != 0) {
LAB_82c2a454:
        piVar8[0x15b] = 1;
      }
    }
    else {
      iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      if (iVar9 == 0) goto LAB_82c2a454;
    }
    if ((piVar8[0x137] == 2) && (piVar29[0x1b0e] != 0)) {
      FUN_82efcac0(piVar8 + 0x13f,&local_4b0,0x50);
      piVar8[0x13e] = 2;
    }
    else {
      if (((iStack_4ac == 2) &&
          (((0 < local_4b0 && (local_4b0 < 9)) ||
           ((local_4b0 == 0x2b ||
            ((((local_4b0 == 0x2c || (local_4b0 == 0x2d)) || (local_4b0 == 0x30)) ||
             (local_4b0 == 0x2f)))))))) ||
         (((local_46c == 1 || (local_46c == 0x14)) || (local_46c == 0x1c)))) {
        uVar22 = func_0x82ba9f78(auStack_160,piVar29,&local_4b0);
        FUN_82efcac0(&local_4b0,uVar22,0x50);
      }
      if (piVar8[0x131] == 0x10) {
        func_0x82ba15d0(piVar29,&local_4b0);
      }
      local_52c = 0;
      local_53c = 0;
      FUN_82efcac0(auStack_558,&local_478,0x18);
      func_0x82c238a8(uVar7,piVar8,CONCAT44(local_4b0,iStack_4ac),CONCAT44(local_4a8,uStack_4a4),
                      CONCAT44(local_4a0,uStack_49c),CONCAT44(local_498,uStack_494),
                      CONCAT44(local_490,uStack_48c),CONCAT44(local_488,uStack_484),
                      CONCAT44(local_480,uStack_47c));
      if ((piVar29[0x1b0e] != 0) &&
         (iVar9 = (**(code **)(*(int *)piVar8[0x9e] + 0x18))
                            ((int *)piVar8[0x9e],piVar8[0xa8],piVar8[0xa9]), iVar9 < 2)) {
        func_0x82754e60(piVar29[0x2fd],1,piVar29[0x165]);
        *(undefined1 *)(piVar8 + 0x134) = 1;
        *(undefined1 *)((int)piVar8 + 0x4d1) = 1;
      }
    }
    iVar9 = *(int *)(local_510[0] + 4);
    iVar10 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    if ((iVar10 != 0) && (*(int *)(local_510[0] + 8) != 0)) {
      iVar9 = *(int *)(local_510[0] + 8);
    }
    if ((((((iVar9 == 10) || (iVar9 == 0xb)) || (iVar9 == 0x14)) ||
         (((iVar9 == 0x15 || (iVar9 == 0x1e)) ||
          ((iVar9 == 0x1f || ((iVar9 == 0x28 || (iVar9 == 0x29)))))))) || (iVar9 == 0x32)) ||
       ((((iVar9 == 0x33 || (iVar9 == 0x3c)) || (iVar9 == 0x3d)) ||
        ((iVar9 == 0x46 || (iVar9 == 0x47)))))) {
      func_0x82b33760();
      func_0x82b3c870();
      FUN_82efc940();
      return;
    }
    break;
  case -0x20:
    local_510[0] = (char *)0x0;
    uVar7 = func_0x82c1e4f8(*(undefined4 *)(pcVar23 + 4));
    uVar7 = func_0x82efae98(DAT_83577bd8,uVar7,local_510);
    func_0x82b7fe00(auStack_160,piVar8 + 0x2c4,uVar7);
    FUN_82efc940();
    return;
  case -0x1f:
  case -6:
    uVar24 = *(uint *)(pcVar23 + 4);
    uVar26 = (int)uVar24 / 100 + ((int)uVar24 >> 0x1f);
    uVar28 = (ulonglong)uVar24 + ((longlong)(int)uVar26 + (ulonglong)(uVar26 >> 0x1f)) * -100;
    if (((int)uVar24 / 100 != 2) && (piVar8[0x309] == 0)) {
      bVar2 = true;
      bVar1 = true;
      FUN_82efcac0(&local_500,(ulonglong)(uint)piVar29[0x1bb9] + 0x330,0x50);
      iVar9 = func_0x822c1278(piVar29,&local_500);
      iVar10 = (int)uVar28;
      if (iVar9 != 0) {
        bVar1 = bVar2;
        if (((*(short *)(iVar9 + 2) == 6) || (*(short *)(iVar9 + 2) == 7)) &&
           ((piVar29[0x14bf] == 2 && (piVar29[0x14be] != -1)))) {
          local_2f0[2] = 0;
          local_2f0[5] = 0;
          local_2f0[3] = 0xffffffff;
          local_2f0[1] = 2;
          local_2f0[6] = 0;
          local_2f0[4] = 0;
          local_2f0[8] = 8;
          local_2f0[7] = 0;
          local_2f0[9] = 1;
          local_2f0[10] = 0;
          local_2f0[0xb] = 0xffffffff;
          local_2f0[0xc] = 0;
          local_2f0[0xd] = 0;
          local_2f0[0xe] = 0;
          local_2f0[0xf] = 0xffffffff;
          local_2f0[0x10] = 0xffffffff;
          local_2f0[0x11] = 0xffffffff;
          local_2f0[0x12] = 0;
          local_2f0[0x13] = 0;
          local_2f0[0] = piVar29[0x14be];
          iVar14 = func_0x822c1278(piVar29,local_2f0);
          iVar15 = func_0x82b95cf8();
          if (iVar15 == 0) {
            if ((iVar14 != 0) && ((*(short *)(iVar14 + 2) == 6 || (*(short *)(iVar14 + 2) == 7)))) {
              if (*(short *)(iVar14 + 6) == 0x1f5) {
                bVar1 = uVar28 != 0;
              }
              else if ((*(short *)(iVar14 + 6) == 0x1f6) && (iVar10 == 1)) {
                bVar1 = false;
              }
            }
          }
          else if ((iVar10 == 1) || (iVar10 == 0)) {
            bVar1 = false;
          }
        }
        if (*(short *)(iVar9 + 2) == 0xe) {
          lVar6 = func_0x82e31530(piVar29);
          bVar1 = (bool)(lVar6 == 0 & bVar1);
        }
      }
      if ((piVar29[0x3bc] == 0) && (bVar1)) {
        uVar16 = *(undefined4 *)(pcVar23 + 8);
        uVar17 = *(undefined4 *)(pcVar23 + 0xc);
        uVar27 = uVar28;
        if (piVar8[0x13] != 0) {
          if ((iVar10 != 4) &&
             (uVar27 = uVar28 + 1,
             uVar28 != ((longlong)(iVar10 >> 1) + (ulonglong)(iVar10 < 0 && (uVar28 & 1) != 0) &
                       0x7fffffff) << 1)) {
            uVar27 = uVar28 - 1;
          }
          uVar16 = func_0x82e16eb0(uVar16);
          uVar17 = func_0x82e16eb0(uVar17);
        }
        if ((piVar29[0x1bcc] == 0) ||
           ((((int)uVar27 != 0 && ((int)uVar27 != 1)) ||
            (iVar9 = func_0x82e306b8(piVar29[0x1bcc],uVar27 != 0), iVar9 == 0)))) {
          func_0x82c1e778(auStack_1f0);
          local_1ec = uVar16;
          local_1e8 = uVar17;
          func_0x82d81370((double)DAT_8333ab78,(double)DAT_8333ab7c,(double)DAT_8333ab80,piVar29,
                          piVar8[0x131],uVar27,1,auStack_1f0,-(uint)(cVar21 == -6) & (uint)piVar29,0
                         );
          FUN_82efc940();
          return;
        }
      }
    }
    break;
  case -0x1e:
  case -5:
    uVar24 = *(uint *)(pcVar23 + 4);
    uVar26 = (int)uVar24 / 100 + ((int)uVar24 >> 0x1f);
    uVar28 = (ulonglong)uVar24 + ((longlong)(int)uVar26 + (ulonglong)(uVar26 >> 0x1f)) * -100;
    if ((int)uVar24 / 100 != 2) {
      if ((piVar8[0x13] != 0) && (iVar9 = (int)uVar28, iVar9 != 4)) {
        if (uVar28 == ((longlong)(iVar9 >> 1) + (ulonglong)(iVar9 < 0 && (uVar28 & 1) != 0) &
                      0x7fffffff) * 2) {
          uVar28 = uVar28 + 1;
        }
        else {
          uVar28 = uVar28 - 1;
        }
      }
      if ((piVar29[0x1bcc] == 0) ||
         ((((int)uVar28 != 0 && ((int)uVar28 != 1)) ||
          (iVar9 = func_0x82e306b8(piVar29[0x1bcc],uVar28 != 0), iVar9 == 0)))) {
        func_0x82d81370((double)DAT_8333ab78,(double)DAT_8333ab7c,(double)DAT_8333ab80,piVar29,
                        piVar8[0x131],uVar28,0,0,0,0);
        FUN_82efc940();
        return;
      }
    }
    break;
  case -0x1d:
    iVar10 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    iVar9 = *(int *)(pcVar23 + 4);
    local_460[0] = 1;
    local_460[1] = 0;
    local_460[2] = 3;
    local_460[3] = 2;
    local_460[4] = 4;
    local_460[5] = 5;
    if (iVar10 != 0) {
      iVar9 = local_460[iVar9];
    }
    piVar8[0x2da] = iVar9;
    FUN_82efc940();
    return;
  case -0x1c:
    piVar8[0x2da] = -1;
    FUN_82efc940();
    return;
  case -0x18:
    if (piVar29[0x1c8c] != 0) {
      func_0x82d53438(piVar29[0x1c8c],*(undefined4 *)(pcVar23 + 4),*(undefined4 *)(pcVar23 + 8));
      FUN_82efc940();
      return;
    }
    break;
  case -0x17:
    if (piVar29[0x1c8c] != 0) {
      func_0x82d51730();
      FUN_82efc940();
      return;
    }
    break;
  case -0x16:
    piVar8[0x2e3] = *(int *)(pcVar23 + 4);
    iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
    if (iVar9 != 0) {
      piVar8[0x2e3] = piVar8[0x2e3] ^ 1;
      FUN_82efc940();
      return;
    }
    break;
  case -0x15:
    piVar8[0x2e3] = 4;
    FUN_82efc940();
    return;
  case -0x14:
    piVar8[0x2d9] = *(int *)(pcVar23 + 4);
    func_0x82b9f758(piVar29,piVar8,piVar8 + 0xcc);
    piVar8[0x2e4] = 1;
    if (piVar8[0x2d9] == 1) {
      FUN_82efcac0(auStack_558,piVar8 + 0xda,0x18);
      func_0x82c1d978(piVar29,*(undefined8 *)(piVar8 + 0xcc),*(undefined8 *)(piVar8 + 0xce),
                      *(undefined8 *)(piVar8 + 0xd0),*(undefined8 *)(piVar8 + 0xd2),
                      *(undefined8 *)(piVar8 + 0xd4),*(undefined8 *)(piVar8 + 0xd6),
                      *(undefined8 *)(piVar8 + 0xd8));
      FUN_82efc940();
      return;
    }
    break;
  case -0x13:
    if (piVar29[0x1c8c] != 0) {
      func_0x82d51748();
      FUN_82efc940();
      return;
    }
    break;
  case -0xe:
    iVar9 = func_0x82b9c7e8(piVar29,piVar8 + 0xcc);
    if ((((iVar9 != 0) && (*(int *)(iVar9 + 8) == 2)) && (DAT_83577770 != 0)) &&
       (iVar9 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar9 + 0x34)),
       *(short *)(iVar9 + 0xc) != -1)) {
      func_0x82c5f358(piVar29);
      iVar10 = (**(code **)(*piVar29 + 0xbc))(piVar29);
      if ((-1 < iVar10) && (iVar10 < 10)) {
        func_0x82c5f358(*(undefined4 *)((iVar10 + 0x5f) * 4 + DAT_83574a08),
                        *(undefined2 *)(iVar9 + 0xc));
        FUN_82efc940();
        return;
      }
      func_0x82c5f358(0,*(undefined2 *)(iVar9 + 0xc));
      FUN_82efc940();
      return;
    }
    break;
  case -0xc:
    func_0x82d7a9e8(piVar29,piVar8);
    FUN_82efc940();
    return;
  case -0xb:
    piVar8[0x339] = *(int *)(pcVar23 + 8);
    local_520[0] = (ulonglong)*(int *)(pcVar23 + 4);
    piVar8[0x78] = piVar8[0x78] | 2;
    piVar8[0x72] = (int)(float)(longlong)local_520[0];
    FUN_82efc940();
    return;
  case -10:
    if (*(int *)(pcVar23 + 8) == *(int *)(piVar29[0x109b] + 0x2b8)) {
      piVar29[0xb4c] = *(int *)(pcVar23 + 4);
      piVar29[0xb4d] = *(int *)(pcVar23 + 8);
      lVar6 = (ulonglong)*(uint *)(pcVar23 + 0xc) - 2;
      piVar29[0xb4e] = (int)lVar6 - ((*(uint *)(pcVar23 + 0xc) - 3) + (uint)(lVar6 == 0));
      FUN_82efc940();
      return;
    }
    break;
  case -9:
    iVar9 = *(int *)(pcVar23 + 4);
    if (iVar9 == -2) {
      iVar9 = piVar29[0x3ba];
      if (iVar9 != 0) {
        *(undefined4 *)(iVar9 + 0x4f0) = 1;
        *(undefined4 *)(iVar9 + 0x4cc) = 0;
        *(undefined4 *)(iVar9 + 0x4e4) = 0xffffffff;
        *(undefined8 *)(iVar9 + 0x4d0) = 0;
        *(undefined8 *)(iVar9 + 0x4d8) = 0;
        *(undefined4 *)(iVar9 + 0x4e0) = 0;
        FUN_82efc940();
        return;
      }
    }
    else if (iVar9 == -1) {
      iVar9 = piVar29[0x3ba];
      if (iVar9 != 0) {
        *(undefined4 *)(iVar9 + 0x4cc) = 0;
        *(undefined4 *)(iVar9 + 0x4e4) = 0xffffffff;
        *(undefined8 *)(iVar9 + 0x4d0) = 0;
        *(undefined8 *)(iVar9 + 0x4d8) = 0;
        *(undefined4 *)(iVar9 + 0x4e0) = 0;
        *(undefined4 *)(iVar9 + 0x4f0) = 0;
        FUN_82efc940();
        return;
      }
    }
    else if ((-1 < iVar9) && (iVar9 = piVar29[0x3ba], iVar9 != 0)) {
      *(undefined4 *)(iVar9 + 0x4cc) = 1;
      puVar12 = &local_508;
      lVar6 = 8;
      *(undefined4 *)(iVar9 + 0x4e4) = *(undefined4 *)(pcVar23 + 4);
      do {
        puVar12 = puVar12 + 1;
        *puVar12 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      iVar14 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      uVar24 = *(uint *)(pcVar23 + 8);
      uVar28 = (ulonglong)uVar24;
      iVar10 = *(int *)(piVar8[0x11] + 4);
      if (iVar14 == 0) {
        if (0 < (int)uVar24) {
          do {
            iVar10 = (uint)*(ushort *)(iVar10 + 2) + iVar10;
            uVar28 = uVar28 - 1;
          } while (uVar28 != 0);
        }
        iVar10 = func_0x82754e90(piVar29,*(undefined4 *)(iVar10 + 4));
        if ((iVar10 < 0) || (piVar29[0x2f] <= iVar10)) {
          pcVar23 = (char *)0x0;
        }
        else {
          pcVar23 = (char *)(iVar10 * 0x50 + piVar29[0x2e]);
        }
        lVar6 = 0x3f;
        piVar8 = &local_500;
        while (local_500._0_1_ != '\0') {
          lVar6 = lVar6 + -1;
          if (lVar6 < 1) goto LAB_82c28cc0;
          piVar8 = (int *)((int)piVar8 + 1);
          local_500._0_1_ = *(char *)piVar8;
        }
        do {
          lVar6 = lVar6 + -1;
          if (*pcVar23 == '\0') break;
          *(char *)piVar8 = *pcVar23;
          piVar8 = (int *)((int)piVar8 + 1);
          pcVar23 = pcVar23 + 1;
        } while (0 < (int)lVar6);
LAB_82c28cc0:
        *(char *)piVar8 = '\0';
      }
      else {
        if (0 < (int)uVar24) {
          do {
            iVar10 = (uint)*(ushort *)(iVar10 + 2) + iVar10;
            uVar28 = uVar28 - 1;
          } while (uVar28 != 0);
        }
        iVar10 = func_0x82754e90(piVar29,*(undefined4 *)(iVar10 + 4));
        if ((iVar10 < 0) || (piVar29[0x2f] <= iVar10)) {
          iVar10 = 0;
        }
        else {
          iVar10 = iVar10 * 0x50 + piVar29[0x2e];
        }
        iVar14 = func_0x82f02cf0(iVar10,0xffffffff82135718);
        if (iVar14 == 0) {
          iVar14 = func_0x82f02cf0(iVar10,0xffffffff82135710);
          lVar6 = 0x3f;
          piVar8 = &local_500;
          if (iVar14 == 0) {
            while (local_500._0_1_ != '\0') {
              lVar6 = lVar6 + -1;
              if (lVar6 < 1) goto LAB_82c28c18;
              piVar8 = (int *)((int)piVar8 + 1);
              local_500._0_1_ = *(char *)piVar8;
            }
            iVar10 = iVar10 - (int)piVar8;
            do {
              cVar21 = *(char *)((int)piVar8 + iVar10);
              lVar6 = lVar6 + -1;
              if (cVar21 == '\0') break;
              *(char *)piVar8 = cVar21;
              piVar8 = (int *)((int)piVar8 + 1);
            } while (0 < (int)lVar6);
LAB_82c28c18:
            *(char *)piVar8 = '\0';
          }
          else {
            cVar21 = local_500._0_1_;
            while (cVar21 != '\0') {
              lVar6 = lVar6 + -1;
              if (lVar6 < 1) goto LAB_82c28b7c;
              piVar8 = (int *)((int)piVar8 + 1);
              cVar21 = *(char *)piVar8;
            }
            iVar14 = (int)"Bip L " - (int)piVar8;
            do {
              cVar21 = *(char *)((int)piVar8 + iVar14);
              lVar6 = lVar6 + -1;
              if (cVar21 == '\0') break;
              *(char *)piVar8 = cVar21;
              piVar8 = (int *)((int)piVar8 + 1);
            } while (0 < (int)lVar6);
LAB_82c28b7c:
            *(char *)piVar8 = '\0';
            lVar6 = 0x3f;
            piVar8 = &local_500;
            while (local_500._0_1_ != '\0') {
              lVar6 = lVar6 + -1;
              if (lVar6 < 1) goto LAB_82c28bcc;
              piVar8 = (int *)((int)piVar8 + 1);
              local_500._0_1_ = *(char *)piVar8;
            }
            iVar10 = (iVar10 + 6) - (int)piVar8;
            do {
              cVar21 = *(char *)((int)piVar8 + iVar10);
              lVar6 = lVar6 + -1;
              if (cVar21 == '\0') break;
              *(char *)piVar8 = cVar21;
              piVar8 = (int *)((int)piVar8 + 1);
            } while (0 < (int)lVar6);
LAB_82c28bcc:
            *(char *)piVar8 = '\0';
          }
        }
        else {
          pcVar23 = "Bip R ";
          lVar6 = 0x3f;
          piVar8 = &local_500;
          cVar21 = local_500._0_1_;
          while (cVar21 != '\0') {
            lVar6 = lVar6 + -1;
            if (lVar6 < 1) goto LAB_82c28ac0;
            piVar8 = (int *)((int)piVar8 + 1);
            cVar21 = *(char *)piVar8;
          }
          do {
            lVar6 = lVar6 + -1;
            if (*pcVar23 == '\0') break;
            *(char *)piVar8 = *pcVar23;
            piVar8 = (int *)((int)piVar8 + 1);
            pcVar23 = pcVar23 + 1;
          } while (0 < (int)lVar6);
LAB_82c28ac0:
          *(char *)piVar8 = '\0';
          lVar6 = 0x3f;
          piVar8 = &local_500;
          while (local_500._0_1_ != '\0') {
            lVar6 = lVar6 + -1;
            if (lVar6 < 1) goto LAB_82c28b10;
            piVar8 = (int *)((int)piVar8 + 1);
            local_500._0_1_ = *(char *)piVar8;
          }
          iVar10 = (iVar10 + 6) - (int)piVar8;
          do {
            cVar21 = *(char *)((int)piVar8 + iVar10);
            lVar6 = lVar6 + -1;
            if (cVar21 == '\0') break;
            *(char *)piVar8 = cVar21;
            piVar8 = (int *)((int)piVar8 + 1);
          } while (0 < (int)lVar6);
LAB_82c28b10:
          *(char *)piVar8 = '\0';
        }
      }
      *(undefined8 *)(iVar9 + 0x4d0) = 0;
      pcVar23 = (char *)(iVar9 + 0x4d0);
      *(undefined8 *)(iVar9 + 0x4d8) = 0;
      *(undefined4 *)(iVar9 + 0x4e0) = 0;
      iVar14 = 0x13;
      iVar10 = (int)&local_500 - (int)pcVar23;
      do {
        iVar14 = iVar14 + -1;
        if (pcVar23[iVar10] == '\0') break;
        *pcVar23 = pcVar23[iVar10];
        pcVar23 = pcVar23 + 1;
      } while (0 < iVar14);
      *pcVar23 = '\0';
      *(undefined4 *)(iVar9 + 0x4f0) = 0;
      FUN_82efc940();
      return;
    }
    break;
  case -8:
    if (piVar29[0xbb6] != 0) break;
    func_0x82b7b6b0(DAT_83574a08,*(undefined4 *)(pcVar23 + 4),0,0,*(undefined4 *)(pcVar23 + 8));
    iVar9 = *(int *)(pcVar23 + 8);
    if (iVar9 == 1) {
      func_0x82c1cc58(piVar29,0x12);
      uVar7 = 0x377d7645;
    }
    else if (iVar9 == 2) {
      func_0x82c1cc58(piVar29,0x13);
      uVar7 = 0xffffffffe0a48f8f;
    }
    else {
      if (iVar9 != 3) goto LAB_82c2c0cc;
      func_0x82c1cc58(piVar29,0x14);
      uVar7 = 0x264b6efa;
    }
    func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x57d8982,uVar7);
LAB_82c2c0cc:
    func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffc5f9ec18,3);
    FUN_82efc940();
    return;
  case -7:
    local_4f8 = 0;
    uStack_4ec = 0;
    local_500 = -1;
    uStack_4f4 = 0xffffffff;
    dVar31 = 0.0;
    iStack_4fc = 2;
    local_4f0 = 0;
    local_4e8 = 0;
    uStack_4e4 = 0;
    local_4e0 = 8;
    uStack_4dc = 1;
    local_4d8 = 0;
    uStack_4d4 = 0xffffffff;
    local_4d0 = 0;
    uStack_4cc = 0;
    local_4c8 = 0;
    local_4c4 = 0xffffffff;
    local_4c0 = 0xffffffff;
    local_4bc = -1;
    local_4b8 = 0;
    local_4b4 = 0;
    if (((*(int *)(pcVar23 + 8) != 0) &&
        ((*(int *)(pcVar23 + 8) != 1 ||
         (iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29), iVar9 != 0)))) &&
       ((*(int *)(pcVar23 + 8) != 2 ||
        (iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29), iVar9 == 0)))) break;
    if (*(int *)(pcVar23 + 4) == 0) {
      uVar7 = 0x25b;
LAB_82c2c5ac:
      func_0x82b7fe00(auStack_1f0,&local_500,uVar7);
    }
    else if (*(int *)(pcVar23 + 4) == 1) {
      uVar7 = 0x25a;
      goto LAB_82c2c5ac;
    }
    if (piVar29[0x1b0e] != 0) {
      local_380 = (float)dVar31;
      local_390 = 0;
      local_374 = (float)dVar31;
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
      func_0x82c64728(piVar29,2,&local_390);
    }
    if ((piVar29[0x1077] < 0) || (piVar29[0x1077] == 0)) {
      iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      if (iVar9 != 0) goto LAB_82c2c670;
    }
    else {
      iVar9 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      if (iVar9 == 0) {
LAB_82c2c670:
        piVar8[0x15b] = 1;
      }
    }
    iVar9 = func_0x82c5dc88(piVar29,piVar8 + 0xcc);
    if (iVar9 == 0) {
      if ((double)(float)piVar8[0x84] == dVar31) {
        local_520[0] = (ulonglong)(int)(uint)*(ushort *)(pcVar23 + 2);
        func_0x82c1e0c8((double)local_520[0],piVar8,0x80);
      }
    }
    else {
      local_520[0] = (ulonglong)(int)(uint)*(ushort *)(pcVar23 + 2);
      func_0x82c1e120((double)local_520[0],piVar8,0x80);
    }
    local_52c = 0;
    local_53c = 0;
    FUN_82efcac0(auStack_558,&local_4c8,0x18);
    func_0x82c238a8(dVar31,piVar8,CONCAT44(local_500,iStack_4fc),CONCAT44(local_4f8,uStack_4f4),
                    CONCAT44(local_4f0,uStack_4ec),CONCAT44(local_4e8,uStack_4e4),
                    CONCAT44(local_4e0,uStack_4dc),CONCAT44(local_4d8,uStack_4d4),
                    CONCAT44(local_4d0,uStack_4cc));
    if (piVar8[0x15b] != 0) {
switchD_82c28160_caseD_dc:
      piVar8[0x15b] = 0;
      FUN_82efc940();
      return;
    }
    break;
  case -4:
    func_0x82c1cbc0(piVar29 + 0x1488);
    func_0x82c1cbc0(piVar29 + 0x1493);
    func_0x82c1cbc0(piVar29 + 0x149e);
    FUN_82efc940();
    return;
  case -3:
    uVar24 = piVar29[0x2ed];
    if ((ulonglong)uVar24 != 0) {
      uVar7 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      func_0x82c1d560((ulonglong)uVar24 + 0xbbfc,*(undefined4 *)(pcVar23 + 4),1,
                      *(undefined4 *)(pcVar23 + 8),uVar7);
      FUN_82efc940();
      return;
    }
    break;
  case -2:
    uVar24 = piVar29[0x2ed];
    if ((ulonglong)uVar24 != 0) {
      uVar7 = (**(code **)(*piVar29 + 0x17c))(piVar29);
      func_0x82c1d560((ulonglong)uVar24 + 0xbbfc,*(undefined4 *)(pcVar23 + 4),0,0,uVar7);
      FUN_82efc940();
      return;
    }
  }
switchD_82c28160_caseD_0:
  FUN_82efc940();
  return;
}

