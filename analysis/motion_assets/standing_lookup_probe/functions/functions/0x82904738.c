// rea decompile_all
// name: entry
// address: 0x82904738
// body: available
// range: 0x82904738-0x82905407 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82904988 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904a8c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904b58 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904c28 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904dcc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82904e70 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82905358 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82905404 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void entry(undefined8 param_1,longlong param_2,undefined8 param_3,longlong param_4,int *param_5,
          ulonglong param_6,undefined8 param_7)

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
  undefined4 uStack_e60;
  undefined1 uStack_e5c;
  undefined1 uStack_e5b;
  undefined1 uStack_e59;
  undefined1 auStack_e58 [5];
  undefined1 auStack_e53 [2];
  undefined1 uStack_e51;
  undefined4 uStack_e50;
  undefined4 uStack_e4c;
  undefined4 uStack_e48;
  undefined4 uStack_e44;
  undefined4 uStack_e40;
  undefined4 uStack_e3c;
  undefined4 uStack_e38;
  undefined4 uStack_e34;
  undefined4 uStack_e30;
  undefined4 uStack_e2c;
  undefined4 uStack_e28;
  undefined4 uStack_e24;
  undefined4 uStack_e20;
  undefined4 uStack_e1c;
  undefined4 uStack_e18;
  undefined4 uStack_e14;
  undefined4 uStack_e10;
  undefined4 uStack_e0c;
  undefined4 uStack_e08;
  undefined4 uStack_e04;
  undefined4 uStack_e00;
  undefined4 uStack_dfc;
  undefined4 uStack_df8;
  undefined4 uStack_df4;
  undefined4 uStack_df0;
  undefined4 uStack_dec;
  undefined4 uStack_de8;
  undefined4 uStack_de4;
  undefined4 uStack_de0;
  undefined4 uStack_ddc;
  undefined4 uStack_dd8;
  undefined4 uStack_dd4;
  undefined4 uStack_dd0;
  undefined4 uStack_dcc;
  undefined4 uStack_dc8;
  undefined4 uStack_dc4;
  undefined4 uStack_dc0;
  undefined4 uStack_dbc;
  undefined4 uStack_db8;
  undefined4 uStack_db4;
  undefined4 uStack_db0;
  undefined4 uStack_dac;
  undefined4 uStack_da8;
  undefined4 uStack_da4;
  undefined4 uStack_da0;
  undefined4 uStack_d9c;
  undefined4 uStack_d98;
  undefined4 uStack_d94;
  undefined4 uStack_d90;
  undefined4 uStack_d8c;
  undefined4 uStack_d88;
  undefined4 uStack_d84;
  undefined4 uStack_d80;
  undefined4 uStack_d7c;
  undefined4 uStack_d78;
  undefined4 uStack_d74;
  undefined4 uStack_d70;
  undefined4 uStack_d6c;
  undefined4 uStack_d68;
  undefined4 uStack_d64;
  undefined4 uStack_d60;
  undefined4 uStack_d5c;
  undefined4 uStack_d58;
  undefined4 uStack_d54;
  undefined4 uStack_d50;
  undefined4 uStack_d4c;
  undefined4 uStack_d48;
  undefined4 uStack_d44;
  undefined4 uStack_d40;
  undefined4 uStack_d3c;
  undefined4 uStack_d38;
  undefined4 uStack_d34;
  undefined4 uStack_d30;
  undefined4 uStack_d2c;
  undefined4 uStack_d28;
  undefined4 uStack_d24;
  undefined4 uStack_d20;
  undefined4 uStack_d1c;
  undefined4 uStack_d18;
  undefined4 uStack_d14;
  undefined *apuStack_d10 [4];
  undefined *puStack_d00;
  undefined *puStack_cfc;
  undefined *puStack_cf8;
  undefined *puStack_cf4;
  undefined *puStack_cf0;
  undefined *puStack_cec;
  undefined *puStack_ce8;
  undefined *puStack_ce4;
  undefined *puStack_ce0;
  undefined4 uStack_cdc;
  undefined1 auStack_cc0 [32];
  undefined1 auStack_ca0 [512];
  undefined1 auStack_aa0 [508];
  undefined4 uStack_8a4;
  int aiStack_8a0 [128];
  undefined1 auStack_6a0 [512];
  undefined1 auStack_4a0 [508];
  undefined4 uStack_2a4;
  int aiStack_2a0 [168];
  
  uStack_e60 = CONCAT22(CONCAT11(uStack_e60._0_1_,uStack_e60._1_1_),uStack_e60._2_2_);
  piVar6 = (int *)FUN_82efc8d0();
  if ((iRam83574928 == 8) || (iVar11 = DAT_83574a08, iRam83574928 == 9)) {
    iVar11 = 0;
  }
  if (((int)param_2 < 0) || (9 < (int)param_2)) {
    iVar11 = 0;
  }
  else {
    iVar11 = *(int *)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + iVar11);
  }
  iVar12 = *(int *)(iVar11 + 0x7248);
  iVar7 = func_0x82ef17a8(uRam83577768,param_3,iVar12);
  iVar21 = iVar7 * 0x20 + iVar12;
  iVar7 = *(int *)(iVar21 + 0x1c);
  if (*piVar6 == 2) {
    func_0x82ef9638(auStack_cc0,param_3,param_7,param_6);
    iVar8 = func_0x82a77658(auStack_cc0);
    if (iVar8 == 0) {
      uStack_e60 = 0;
      uStack_e5c = 0;
      uStack_e5b = 0;
      func_0x82ef9098(auStack_cc0,&uStack_e60);
      iVar7 = *(int *)(iVar11 + 0x7248);
      iVar8 = func_0x82ef17a8(uRam83577768,&uStack_e60,iVar7);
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
  piVar19 = piRam83576fe4;
  if (iVar10 != 0) {
    uStack_e60 = 0;
    _auStack_e58 = CONCAT53(SUB85((ulonglong)*(undefined8 *)(iVar8 + 0x10) >> 0x18,0),0x5f0000);
    _auStack_e58 = CONCAT62(_auStack_e58,0x3100);
    _auStack_e58 = CONCAT71(_auStack_e58,0x30);
    func_0x8223a618(&uStack_e60,auStack_e58);
    iVar11 = func_0x82c87670(uRam8357498c,2,param_6,0,uStack_e60,param_4,param_4 + 0x200,0x80);
    *param_5 = iVar11;
    FUN_82efc920();
    return;
  }
  if ((iVar8 == 0) || (iVar9 == 0)) {
LAB_82904fe4:
    iVar7 = func_0x829044d0(piVar6,iVar8,iVar8,iVar9,iVar21 + 0xc);
    uVar23 = _auStack_e58;
    piVar6 = piRam83576fe4;
    if (iVar7 == 0) {
      if (iVar9 != 0) {
        if (*(short *)(iVar9 + 4) == 10) goto LAB_82905400;
        if (*(short *)(iVar9 + 8) == 0x203) {
          puVar20 = auStack_e58;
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
          auStack_e58._0_4_ = SUB84(uVar23,4);
          stack0xfffff1ac = CONCAT13(0x49,CONCAT12(uVar16,stack0xfffff1ae));
          iVar11 = func_0x82ef1738(uRam83577768,auStack_e58,iVar12);
          if ((iVar11 != 0) && (*(int *)(iVar11 + 0x1c) != 0)) {
            func_0x8223a618(&uStack_e60,*(undefined4 *)(iVar11 + 0x18));
            iVar11 = func_0x82c87670(uRam8357498c,2,0,0,uStack_e60,param_4,param_4 + 0x200,0x80);
            *param_5 = iVar11;
            FUN_82efc920();
            return;
          }
          goto LAB_82905400;
        }
      }
    }
    else if (piRam83576fe4 != (int *)0x0) {
      uStack_da8 = 0;
      uStack_d9c = 0;
      uStack_d98 = 0;
      uStack_da4 = 0xffffffff;
      uStack_db0 = 0x50fb;
      uStack_dac = 2;
      uStack_da0 = 0;
      uStack_d90 = 8;
      uStack_d94 = 0;
      uStack_d8c = 1;
      uStack_d88 = 0;
      uStack_d84 = 0xffffffff;
      uStack_d80 = 0;
      uStack_d7c = 0;
      uStack_d78 = 0;
      uStack_d74 = 0xffffffff;
      uStack_d70 = 0xffffffff;
      uStack_d6c = 0xffffffff;
      uStack_d68 = 0;
      uStack_d64 = 0;
      iVar12 = func_0x82c885f8(iVar11,&uStack_db0);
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
            func_0x82c8ad30(apuStack_d10,iVar11,uVar23,uVar22,uVar22,iVar14);
            puVar3 = apuStack_d10[0];
            FUN_82efca20(auStack_6a0,0,0x200);
            FUN_82efca20(auStack_4a0,0,0x200);
            FUN_82efca20(aiStack_2a0,0xff,0x200);
            lVar5 = func_0x82c87670(uRam8357498c,2,0,0,puVar3,auStack_6a0,auStack_4a0,0x80);
            if (0 < (int)lVar5) {
              puVar18 = &uStack_2a4;
              lVar25 = lVar5;
              do {
                puVar18 = puVar18 + 1;
                *puVar18 = *(undefined4 *)(iVar14 + 0xc);
                lVar25 = lVar25 + -1;
              } while (lVar25 != 0);
            }
            iVar10 = func_0x82c87670(uRam8357498c,2,0,0,puVar3,param_4,param_4 + 0x200,0x80);
            iVar14 = 0;
            *param_5 = iVar10;
            lVar25 = param_4;
            if (0 < iVar10) {
              do {
                if (0 < (int)lVar5) {
                  piVar19 = aiStack_2a0;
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
        uStack_d50 = 0;
        uStack_d44 = 0;
        uStack_d58 = 0;
        uStack_d4c = 0;
        uStack_d48 = 0;
        uStack_d54 = 0xffffffff;
        uStack_d60 = 0x54f0;
        uStack_d5c = 2;
        uStack_d40 = 8;
        uStack_d3c = 1;
        uStack_d38 = 0;
        uStack_d34 = 0xffffffff;
        uStack_d30 = 0;
        uStack_d2c = 0;
        uStack_d28 = 0;
        uStack_d24 = 0xffffffff;
        uStack_d20 = 0xffffffff;
        uStack_d1c = 0xffffffff;
        uStack_d18 = 0;
        uStack_d14 = 0;
        uVar4 = func_0x82b994e8(iVar11,&uStack_d60);
        if ((uVar4 & 0xffffffff) != 0) {
          uStack_e60 = 0;
          func_0x8223a618(&uStack_e60,uVar4);
          iVar11 = func_0x82c87670(uRam8357498c,2,param_6,0,uStack_e60,param_4,param_4 + 0x200,0x80)
          ;
          *param_5 = iVar11;
          FUN_82efc920();
          return;
        }
      }
      else if (*(short *)(iVar9 + 6) == 0x1e) {
        uStack_df0 = 0;
        uStack_de4 = 0;
        uStack_df8 = 0;
        uStack_dec = 0;
        uStack_de8 = 0;
        uStack_df4 = 0xffffffff;
        uStack_e00 = 0x54f1;
        uStack_dfc = 2;
        uStack_de0 = 8;
        uStack_ddc = 1;
        uStack_dd8 = 0;
        uStack_dd4 = 0xffffffff;
        uStack_dd0 = 0;
        uStack_dcc = 0;
        uStack_dc8 = 0;
        uStack_dc4 = 0xffffffff;
        uStack_dc0 = 0xffffffff;
        uStack_dbc = 0xffffffff;
        uStack_db8 = 0;
        uStack_db4 = 0;
        uVar4 = func_0x82b994e8(iVar11,&uStack_e00);
        if ((uVar4 & 0xffffffff) != 0) {
          uStack_e60 = 0;
          func_0x8223a618(&uStack_e60,uVar4);
          iVar11 = func_0x82c87670(uRam8357498c,2,param_6,0,uStack_e60,param_4,param_4 + 0x200,0x80)
          ;
          *param_5 = iVar11;
          FUN_82efc920();
          return;
        }
      }
      else {
        uStack_e40 = 0;
        uStack_e34 = 0;
        uStack_e48 = 0;
        uStack_e3c = 0;
        uStack_e44 = 0xffffffff;
        uStack_e4c = 2;
        uStack_e38 = 0;
        uStack_e30 = 8;
        uStack_e2c = 1;
        uStack_e28 = 0;
        uStack_e24 = 0xffffffff;
        uStack_e20 = 0;
        uStack_e1c = 0;
        uStack_e18 = 0;
        uStack_e14 = 0xffffffff;
        uStack_e10 = 0xffffffff;
        uStack_e0c = 0xffffffff;
        uStack_e08 = 0;
        uStack_e04 = 0;
        uStack_e50 = uVar24;
        cVar13 = func_0x82904660(&uStack_e50);
        if ((cVar13 != '\0') &&
           (uVar4 = func_0x82b994e8(iVar11,&uStack_e50), (uVar4 & 0xffffffff) != 0)) {
          uStack_e60 = 0;
          func_0x8223a618(&uStack_e60,uVar4);
          iVar11 = func_0x82c87670(uRam8357498c,2,param_6,0,uStack_e60,param_4,param_4 + 0x200,0x80)
          ;
          *param_5 = iVar11;
          FUN_82efc920();
          return;
        }
      }
    }
    else {
      if ((sVar2 != 4) && (sVar2 != 0x195)) goto LAB_82904fe4;
      if (piRam83576fe4 != (int *)0x0) {
        uStack_cdc = 0;
        apuStack_d10[1] = &UNK_820f9f9c;
        apuStack_d10[2] = &UNK_820f9f98;
        apuStack_d10[3] = &UNK_820f9f94;
        puStack_d00 = &UNK_820f9f90;
        uVar4 = 0xffffffff820f9f84;
        puStack_cf0 = &UNK_820f9f8c;
        apuStack_d10[0] = &UNK_820f9f84;
        puStack_cec = &UNK_820f9f88;
        puStack_cfc = &UNK_820f9f80;
        puStack_cf8 = &UNK_820f9f7c;
        puStack_cf4 = &UNK_820f9f78;
        puStack_ce8 = &UNK_820f9f74;
        puStack_ce4 = &UNK_820f9f70;
        puStack_ce0 = &UNK_820f9f6c;
        iVar11 = 0;
        do {
          iVar10 = func_0x827a0308(uVar4,param_3,3);
          iVar12 = (int)param_4;
          if (iVar10 == 0) {
            sVar2 = *(short *)(iVar9 + 8);
            uStack_e60 = 0;
            if (sVar2 == 3) {
              uVar23 = 0xffffffff820f9f64;
LAB_82904e08:
              func_0x8279fe68(&uStack_e60,4,uVar23);
            }
            else if ((sVar2 == 4) || (sVar2 == 5)) {
              uVar23 = 0xffffffff820f9f60;
              goto LAB_82904e08;
            }
            iVar11 = func_0x82903360(piVar6,&uStack_e60,param_4,*param_5,1);
            if ((iVar11 == 0) && (*param_5 < 0x80)) {
              *(undefined4 *)(*param_5 * 4 + iVar12) = uStack_e60;
              *(undefined4 *)((*param_5 + 0x80) * 4 + iVar12) = 1;
              *param_5 = *param_5 + 1;
              FUN_82efc920();
              return;
            }
            goto LAB_82905360;
          }
          iVar11 = iVar11 + 1;
          uVar4 = ZEXT48(apuStack_d10[iVar11]);
        } while (uVar4 != 0);
        uVar17 = *(uint *)(iVar7 + 0xc) >> 4;
        if ((uVar17 / 100 == 8) && ((uVar17 = uVar17 % 100, uVar17 == 1 || (uVar17 == 2)))) {
          uStack_e60 = 0;
          func_0x8279fe68(&uStack_e60,4,0xffffffff820f9f68);
          iVar11 = func_0x82903360(piVar6,&uStack_e60,param_4,*param_5,1);
          if (iVar11 == 0) {
            *(undefined4 *)(*param_5 * 4 + iVar12) = uStack_e60;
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
                func_0x8223a618(&uStack_e60,iVar7 + 0x24);
                FUN_82efca20(auStack_ca0,0,0x200);
                FUN_82efca20(auStack_aa0,0,0x200);
                FUN_82efca20(aiStack_8a0,0xff,0x200);
                uVar24 = uStack_e60;
                lVar5 = func_0x82c87670(uRam8357498c,2,0,0,uStack_e60,auStack_ca0,auStack_aa0,0x80);
                if (0 < (int)lVar5) {
                  puVar18 = &uStack_8a4;
                  lVar25 = lVar5;
                  do {
                    puVar18 = puVar18 + 1;
                    *puVar18 = *(undefined4 *)(iVar7 + 0xc);
                    lVar25 = lVar25 + -1;
                  } while (lVar25 != 0);
                }
                iVar12 = func_0x82c87670(uRam8357498c,2,0,0,uVar24,param_4,param_4 + 0x200,0x80);
                iVar7 = 0;
                *param_5 = iVar12;
                lVar25 = param_4;
                if (0 < iVar12) {
                  do {
                    if (0 < (int)lVar5) {
                      piVar6 = aiStack_8a0;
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
  func_0x8223a598(&uStack_e60,iVar8 + 0x10);
  iVar11 = func_0x82c87670(uRam8357498c,2,param_6,uVar23,uStack_e60,param_4,param_4 + 0x200,0x80);
  *param_5 = iVar11;
LAB_82905400:
  FUN_82efc920();
  return;
}

