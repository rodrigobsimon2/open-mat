// rea decompile_all
// name: FUN_82904738
// address: 0x82904738
// body: available
// range: 0x82904738-0x82905407 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82904988 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904a8c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904b58 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904c28 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904dcc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904e70 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82905358 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82905404 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82904738(undefined8 param_1,longlong param_2,undefined8 param_3,longlong param_4,
                 int *param_5,ulonglong param_6,undefined8 param_7)

{
  bool bVar1;
  short sVar2;
  undefined *puVar3;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  ulonglong uVar4;
  char cVar13;
  longlong lVar5;
  int iVar12;
  int iVar14;
  undefined1 *puVar15;
  undefined1 uVar16;
  uint uVar17;
  undefined4 *puVar18;
  int *piVar19;
  undefined1 *puVar20;
  int iVar21;
  undefined4 uVar24;
  undefined8 uVar22;
  undefined8 uVar23;
  longlong lVar25;
  longlong lVar26;
  undefined4 local_e60;
  undefined1 local_e5c;
  undefined1 local_e5b;
  undefined1 uStack_e59;
  undefined1 local_e58 [5];
  undefined1 auStack_e53 [2];
  undefined1 uStack_e51;
  undefined4 local_e50;
  undefined4 local_e4c;
  undefined4 local_e48;
  undefined4 local_e44;
  undefined4 local_e40;
  undefined4 local_e3c;
  undefined4 local_e38;
  undefined4 local_e34;
  undefined4 local_e30;
  undefined4 local_e2c;
  undefined4 local_e28;
  undefined4 local_e24;
  undefined4 local_e20;
  undefined4 local_e1c;
  undefined4 local_e18;
  undefined4 local_e14;
  undefined4 local_e10;
  undefined4 local_e0c;
  undefined4 local_e08;
  undefined4 local_e04;
  undefined4 local_e00;
  undefined4 local_dfc;
  undefined4 local_df8;
  undefined4 local_df4;
  undefined4 local_df0;
  undefined4 local_dec;
  undefined4 local_de8;
  undefined4 local_de4;
  undefined4 local_de0;
  undefined4 local_ddc;
  undefined4 local_dd8;
  undefined4 local_dd4;
  undefined4 local_dd0;
  undefined4 local_dcc;
  undefined4 local_dc8;
  undefined4 local_dc4;
  undefined4 local_dc0;
  undefined4 local_dbc;
  undefined4 local_db8;
  undefined4 local_db4;
  undefined4 local_db0;
  undefined4 local_dac;
  undefined4 local_da8;
  undefined4 local_da4;
  undefined4 local_da0;
  undefined4 local_d9c;
  undefined4 local_d98;
  undefined4 local_d94;
  undefined4 local_d90;
  undefined4 local_d8c;
  undefined4 local_d88;
  undefined4 local_d84;
  undefined4 local_d80;
  undefined4 local_d7c;
  undefined4 local_d78;
  undefined4 local_d74;
  undefined4 local_d70;
  undefined4 local_d6c;
  undefined4 local_d68;
  undefined4 local_d64;
  undefined4 local_d60;
  undefined4 local_d5c;
  undefined4 local_d58;
  undefined4 local_d54;
  undefined4 local_d50;
  undefined4 local_d4c;
  undefined4 local_d48;
  undefined4 local_d44;
  undefined4 local_d40;
  undefined4 local_d3c;
  undefined4 local_d38;
  undefined4 local_d34;
  undefined4 local_d30;
  undefined4 local_d2c;
  undefined4 local_d28;
  undefined4 local_d24;
  undefined4 local_d20;
  undefined4 local_d1c;
  undefined4 local_d18;
  undefined4 local_d14;
  undefined *local_d10 [4];
  undefined *local_d00;
  undefined *local_cfc;
  undefined *local_cf8;
  undefined *local_cf4;
  undefined *local_cf0;
  undefined *local_cec;
  undefined *local_ce8;
  undefined *local_ce4;
  undefined *local_ce0;
  undefined4 local_cdc;
  undefined1 auStack_cc0 [32];
  undefined1 local_ca0 [512];
  undefined1 auStack_aa0 [508];
  undefined4 uStack_8a4;
  int local_8a0 [128];
  undefined1 local_6a0 [512];
  undefined1 auStack_4a0 [508];
  undefined4 uStack_2a4;
  int local_2a0 [168];
  
  local_e60 = CONCAT22(CONCAT11(local_e60._0_1_,local_e60._1_1_),local_e60._2_2_);
  piVar6 = (int *)FUN_82efc8d0();
  if ((DAT_83574928 == 8) || (iVar11 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar11 = 0;
  }
  if (((int)param_2 < 0) || (9 < (int)param_2)) {
    iVar11 = 0;
  }
  else {
    iVar11 = *(int *)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + iVar11);
  }
  iVar12 = *(int *)(iVar11 + 0x7248);
  iVar7 = FUN_82ef17a8(DAT_83577768,param_3,iVar12);
  iVar21 = iVar7 * 0x20 + iVar12;
  iVar7 = *(int *)(iVar21 + 0x1c);
  if (*piVar6 == 2) {
    func_0x82ef9638(auStack_cc0,param_3,param_7,param_6);
    iVar8 = func_0x82a77658(auStack_cc0);
    if (iVar8 == 0) {
      local_e60 = 0;
      local_e5c = 0;
      local_e5b = 0;
      func_0x82ef9098(auStack_cc0,&local_e60);
      iVar7 = *(int *)(iVar11 + 0x7248);
      iVar8 = FUN_82ef17a8(DAT_83577768,&local_e60,iVar7);
      iVar7 = *(int *)(iVar8 * 0x20 + iVar7 + 0x1c);
    }
  }
  if (iVar7 == 0) {
    iVar8 = *(int *)(iVar21 + 0x20);
    iVar9 = func_0x82b97330(iVar11,iVar8);
    uVar24 = *(undefined4 *)(iVar8 + 0x2c);
  }
  else {
    iVar8 = *(int *)(iVar7 + 0x14);
    iVar9 = func_0x82b99578(iVar11,iVar7);
    uVar24 = *(undefined4 *)(iVar7 + 8);
  }
  if (iVar8 == 0) goto LAB_82905400;
  iVar7 = (int)param_3;
  if (*(int *)(iVar8 + 8) == 1) {
    uVar17 = *(uint *)(iVar8 + 0x18) >> 5 & 7;
    if (uVar17 == 1) {
      bVar1 = *(char *)(iVar7 + 10) == '1';
    }
    else if (uVar17 == 2) {
      bVar1 = *(char *)(iVar7 + 10) == '2';
    }
    else if (uVar17 == 3) {
      bVar1 = *(char *)(iVar7 + 10) == '3';
    }
    else {
      if (uVar17 != 4) goto LAB_82904904;
      bVar1 = *(char *)(iVar7 + 10) == '4';
    }
    if (!bVar1) goto LAB_82905400;
  }
LAB_82904904:
  bVar1 = false;
  iVar10 = func_0x829033d0(piVar6,iVar8);
  piVar19 = DAT_83576fe4;
  if (iVar10 != 0) {
    local_e60 = 0;
    _local_e58 = CONCAT53(SUB85((ulonglong)*(undefined8 *)(iVar8 + 0x10) >> 0x18,0),0x5f0000);
    _local_e58 = CONCAT62(_local_e58,0x3100);
    _local_e58 = CONCAT71(_local_e58,0x30);
    func_0x8223a618(&local_e60,local_e58);
    iVar11 = func_0x82c87670(DAT_8357498c,2,param_6,0,local_e60,param_4,param_4 + 0x200,0x80);
    *param_5 = iVar11;
    FUN_82efc920();
    return;
  }
  if ((iVar8 == 0) || (iVar9 == 0)) {
LAB_82904fe4:
    iVar7 = func_0x829044d0(piVar6,iVar8,iVar8,iVar9,iVar21 + 0xc);
    uVar23 = _local_e58;
    piVar6 = DAT_83576fe4;
    if (iVar7 == 0) {
      if (iVar9 != 0) {
        if (*(short *)(iVar9 + 4) == 10) goto LAB_82905400;
        if (*(short *)(iVar9 + 8) == 0x203) {
          puVar20 = local_e58;
          lVar5 = 6;
          do {
            puVar20 = puVar20 + 1;
            *puVar20 = 0;
            lVar5 = lVar5 + -1;
          } while (lVar5 != 0);
          puVar15 = &uStack_e59;
          puVar20 = (undefined1 *)(iVar21 + 3);
          lVar5 = 6;
          do {
            puVar20 = puVar20 + 1;
            puVar15 = puVar15 + 1;
            *puVar15 = *puVar20;
            lVar5 = lVar5 + -1;
          } while (lVar5 != 0);
          if ((*(char *)(iVar21 + 8) == 'T') && (*(char *)(iVar21 + 9) == '2')) {
            uVar16 = 0x30;
          }
          else {
            if ((*(char *)(iVar21 + 8) != 'U') || (*(char *)(iVar21 + 9) != '2')) goto LAB_82905360;
            uVar16 = 0x36;
          }
          local_e58._0_4_ = SUB84(uVar23,4);
          stack0xfffff1ac = CONCAT13(0x49,CONCAT12(uVar16,stack0xfffff1ae));
          iVar11 = FUN_82ef1738(DAT_83577768,local_e58,iVar12);
          if ((iVar11 != 0) && (*(int *)(iVar11 + 0x1c) != 0)) {
            func_0x8223a618(&local_e60,*(undefined4 *)(iVar11 + 0x18));
            iVar11 = func_0x82c87670(DAT_8357498c,2,0,0,local_e60,param_4,param_4 + 0x200,0x80);
            *param_5 = iVar11;
            FUN_82efc920();
            return;
          }
          goto LAB_82905400;
        }
      }
    }
    else if (DAT_83576fe4 != (int *)0x0) {
      local_da8 = 0;
      local_d9c = 0;
      local_d98 = 0;
      local_da4 = 0xffffffff;
      local_db0 = 0x50fb;
      local_dac = 2;
      local_da0 = 0;
      local_d90 = 8;
      local_d94 = 0;
      local_d8c = 1;
      local_d88 = 0;
      local_d84 = 0xffffffff;
      local_d80 = 0;
      local_d7c = 0;
      local_d78 = 0;
      local_d74 = 0xffffffff;
      local_d70 = 0xffffffff;
      local_d6c = 0xffffffff;
      local_d68 = 0;
      local_d64 = 0;
      iVar12 = func_0x82c885f8(iVar11,&local_db0);
      uVar17 = piVar6[1];
      uVar4 = (ulonglong)uVar17;
      if ((int)uVar17 < 1) {
        param_6 = param_6 & 0xffffffff;
      }
      else {
        iVar7 = 0;
        do {
          iVar10 = *piVar6;
          iVar14 = iVar7 + iVar10;
          if ((*(int *)(iVar7 + iVar10) == 0) && (iVar12 == *(int *)(iVar14 + 4))) {
            uVar23 = func_0x82c8be58(iVar11);
            func_0x82c88940(uVar23,iVar14);
            uVar22 = 0;
            iVar10 = (*(int *)(iVar8 + 0x24) << 0x1a) >> 0x1a;
            if (((iVar10 < 0) || (3 < iVar10)) && ((9 < iVar10 && (iVar10 < 0xe)))) {
              uVar22 = 2;
            }
            uVar23 = func_0x82c888b8(uVar23);
            func_0x82c8ad30(local_d10,iVar11,uVar23,uVar22,uVar22,iVar14);
            puVar3 = local_d10[0];
            FUN_82efca20(local_6a0,0,0x200);
            FUN_82efca20(auStack_4a0,0,0x200);
            FUN_82efca20(local_2a0,0xff,0x200);
            lVar5 = func_0x82c87670(DAT_8357498c,2,0,0,puVar3,local_6a0,auStack_4a0,0x80);
            if (0 < (int)lVar5) {
              puVar18 = &uStack_2a4;
              lVar25 = lVar5;
              do {
                puVar18 = puVar18 + 1;
                *puVar18 = *(undefined4 *)(iVar14 + 0xc);
                lVar25 = lVar25 + -1;
              } while (lVar25 != 0);
            }
            iVar10 = func_0x82c87670(DAT_8357498c,2,0,0,puVar3,param_4,param_4 + 0x200,0x80);
            iVar14 = 0;
            *param_5 = iVar10;
            lVar25 = param_4;
            if (0 < iVar10) {
              do {
                if (0 < (int)lVar5) {
                  piVar19 = local_2a0;
                  lVar26 = lVar5;
                  do {
                    if (*(int *)lVar25 == piVar19[-0x100]) {
                      ((int *)lVar25)[0x100] = *piVar19;
                    }
                    piVar19 = piVar19 + 1;
                    lVar26 = lVar26 + -1;
                  } while (lVar26 != 0);
                }
                iVar14 = iVar14 + 1;
                lVar25 = lVar25 + 4;
              } while (iVar14 < *param_5);
            }
            bVar1 = true;
          }
          uVar4 = uVar4 - 1;
          iVar7 = iVar7 + 0x30;
        } while (uVar4 != 0);
        param_6 = param_6 & 0xffffffff;
LAB_82904fd8:
        if (bVar1) goto LAB_82905400;
      }
    }
  }
  else {
    sVar2 = *(short *)(iVar9 + 4);
    if (sVar2 == 3) {
      if (*(short *)(iVar9 + 6) == 0x1d) {
        local_d50 = 0;
        local_d44 = 0;
        local_d58 = 0;
        local_d4c = 0;
        local_d48 = 0;
        local_d54 = 0xffffffff;
        local_d60 = 0x54f0;
        local_d5c = 2;
        local_d40 = 8;
        local_d3c = 1;
        local_d38 = 0;
        local_d34 = 0xffffffff;
        local_d30 = 0;
        local_d2c = 0;
        local_d28 = 0;
        local_d24 = 0xffffffff;
        local_d20 = 0xffffffff;
        local_d1c = 0xffffffff;
        local_d18 = 0;
        local_d14 = 0;
        uVar4 = func_0x82b994e8(iVar11,&local_d60);
        if ((uVar4 & 0xffffffff) != 0) {
          local_e60 = 0;
          func_0x8223a618(&local_e60,uVar4);
          iVar11 = func_0x82c87670(DAT_8357498c,2,param_6,0,local_e60,param_4,param_4 + 0x200,0x80);
          *param_5 = iVar11;
          FUN_82efc920();
          return;
        }
      }
      else if (*(short *)(iVar9 + 6) == 0x1e) {
        local_df0 = 0;
        local_de4 = 0;
        local_df8 = 0;
        local_dec = 0;
        local_de8 = 0;
        local_df4 = 0xffffffff;
        local_e00 = 0x54f1;
        local_dfc = 2;
        local_de0 = 8;
        local_ddc = 1;
        local_dd8 = 0;
        local_dd4 = 0xffffffff;
        local_dd0 = 0;
        local_dcc = 0;
        local_dc8 = 0;
        local_dc4 = 0xffffffff;
        local_dc0 = 0xffffffff;
        local_dbc = 0xffffffff;
        local_db8 = 0;
        local_db4 = 0;
        uVar4 = func_0x82b994e8(iVar11,&local_e00);
        if ((uVar4 & 0xffffffff) != 0) {
          local_e60 = 0;
          func_0x8223a618(&local_e60,uVar4);
          iVar11 = func_0x82c87670(DAT_8357498c,2,param_6,0,local_e60,param_4,param_4 + 0x200,0x80);
          *param_5 = iVar11;
          FUN_82efc920();
          return;
        }
      }
      else {
        local_e40 = 0;
        local_e34 = 0;
        local_e48 = 0;
        local_e3c = 0;
        local_e44 = 0xffffffff;
        local_e4c = 2;
        local_e38 = 0;
        local_e30 = 8;
        local_e2c = 1;
        local_e28 = 0;
        local_e24 = 0xffffffff;
        local_e20 = 0;
        local_e1c = 0;
        local_e18 = 0;
        local_e14 = 0xffffffff;
        local_e10 = 0xffffffff;
        local_e0c = 0xffffffff;
        local_e08 = 0;
        local_e04 = 0;
        local_e50 = uVar24;
        cVar13 = func_0x82904660(&local_e50);
        if ((cVar13 != '\0') &&
           (uVar4 = func_0x82b994e8(iVar11,&local_e50), (uVar4 & 0xffffffff) != 0)) {
          local_e60 = 0;
          func_0x8223a618(&local_e60,uVar4);
          iVar11 = func_0x82c87670(DAT_8357498c,2,param_6,0,local_e60,param_4,param_4 + 0x200,0x80);
          *param_5 = iVar11;
          FUN_82efc920();
          return;
        }
      }
    }
    else {
      if ((sVar2 != 4) && (sVar2 != 0x195)) goto LAB_82904fe4;
      if (DAT_83576fe4 != (int *)0x0) {
        local_cdc = 0;
        local_d10[1] = &DAT_820f9f9c;
        local_d10[2] = &DAT_820f9f98;
        local_d10[3] = &DAT_820f9f94;
        local_d00 = &DAT_820f9f90;
        uVar4 = 0xffffffff820f9f84;
        local_cf0 = &DAT_820f9f8c;
        local_d10[0] = &DAT_820f9f84;
        local_cec = &DAT_820f9f88;
        local_cfc = &DAT_820f9f80;
        local_cf8 = &DAT_820f9f7c;
        local_cf4 = &DAT_820f9f78;
        local_ce8 = &DAT_820f9f74;
        local_ce4 = &DAT_820f9f70;
        local_ce0 = &DAT_820f9f6c;
        iVar11 = 0;
        do {
          iVar10 = func_0x827a0308(uVar4,param_3,3);
          iVar12 = (int)param_4;
          if (iVar10 == 0) {
            sVar2 = *(short *)(iVar9 + 8);
            local_e60 = 0;
            if (sVar2 == 3) {
              uVar23 = 0xffffffff820f9f64;
LAB_82904e08:
              func_0x8279fe68(&local_e60,4,uVar23);
            }
            else if ((sVar2 == 4) || (sVar2 == 5)) {
              uVar23 = 0xffffffff820f9f60;
              goto LAB_82904e08;
            }
            iVar11 = func_0x82903360(piVar6,&local_e60,param_4,*param_5,1);
            if ((iVar11 == 0) && (*param_5 < 0x80)) {
              *(undefined4 *)(*param_5 * 4 + iVar12) = local_e60;
              *(undefined4 *)((*param_5 + 0x80) * 4 + iVar12) = 1;
              *param_5 = *param_5 + 1;
              FUN_82efc920();
              return;
            }
            goto LAB_82905360;
          }
          iVar11 = iVar11 + 1;
          uVar4 = ZEXT48(local_d10[iVar11]);
        } while (uVar4 != 0);
        uVar17 = *(uint *)(iVar7 + 0xc) >> 4;
        if ((uVar17 / 100 == 8) && ((uVar17 = uVar17 % 100, uVar17 == 1 || (uVar17 == 2)))) {
          local_e60 = 0;
          func_0x8279fe68(&local_e60,4,0xffffffff820f9f68);
          iVar11 = func_0x82903360(piVar6,&local_e60,param_4,*param_5,1);
          if (iVar11 == 0) {
            *(undefined4 *)(*param_5 * 4 + iVar12) = local_e60;
            *(undefined4 *)((*param_5 + 0x80) * 4 + iVar12) = 1;
            *param_5 = *param_5 + 1;
            FUN_82efc920();
            return;
          }
        }
        else {
          uVar17 = piVar19[1];
          uVar4 = (ulonglong)uVar17;
          if (0 < (int)uVar17) {
            iVar11 = 0;
            do {
              iVar12 = *piVar19;
              iVar7 = iVar12 + iVar11;
              if ((*(int *)(iVar12 + iVar11) == 0) &&
                 ((*(int *)(iVar8 + 0x24) << 0x1a) >> 0x1a == *(int *)(iVar7 + 4))) {
                func_0x8223a618(&local_e60,iVar7 + 0x24);
                FUN_82efca20(local_ca0,0,0x200);
                FUN_82efca20(auStack_aa0,0,0x200);
                FUN_82efca20(local_8a0,0xff,0x200);
                uVar24 = local_e60;
                lVar5 = func_0x82c87670(DAT_8357498c,2,0,0,local_e60,local_ca0,auStack_aa0,0x80);
                if (0 < (int)lVar5) {
                  puVar18 = &uStack_8a4;
                  lVar25 = lVar5;
                  do {
                    puVar18 = puVar18 + 1;
                    *puVar18 = *(undefined4 *)(iVar7 + 0xc);
                    lVar25 = lVar25 + -1;
                  } while (lVar25 != 0);
                }
                iVar12 = func_0x82c87670(DAT_8357498c,2,0,0,uVar24,param_4,param_4 + 0x200,0x80);
                iVar7 = 0;
                *param_5 = iVar12;
                lVar25 = param_4;
                if (0 < iVar12) {
                  do {
                    if (0 < (int)lVar5) {
                      piVar6 = local_8a0;
                      lVar26 = lVar5;
                      do {
                        if (*(int *)lVar25 == piVar6[-0x100]) {
                          ((int *)lVar25)[0x100] = *piVar6;
                        }
                        piVar6 = piVar6 + 1;
                        lVar26 = lVar26 + -1;
                      } while (lVar26 != 0);
                    }
                    iVar7 = iVar7 + 1;
                    lVar25 = lVar25 + 4;
                  } while (iVar7 < *param_5);
                }
                bVar1 = true;
              }
              uVar4 = uVar4 - 1;
              iVar11 = iVar11 + 0x30;
            } while (uVar4 != 0);
            goto LAB_82904fd8;
          }
        }
      }
    }
  }
LAB_82905360:
  uVar23 = 0;
  if (((((int)param_6 != 0) && (iVar9 != 0)) &&
      ((*(short *)(iVar9 + 2) == 8 || (*(short *)(iVar9 + 2) == 9)))) &&
     ((((*(short *)(iVar9 + 10) == 0x25f || (*(short *)(iVar9 + 10) == 0x26b)) &&
       (*(char *)(iVar21 + 0xf) == 'd')) && (*(char *)(iVar21 + 0x10) == '0')))) {
    uVar23 = 1;
  }
  func_0x8223a598(&local_e60,iVar8 + 0x10);
  iVar11 = func_0x82c87670(DAT_8357498c,2,param_6,uVar23,local_e60,param_4,param_4 + 0x200,0x80);
  *param_5 = iVar11;
LAB_82905400:
  FUN_82efc920();
  return;
}

