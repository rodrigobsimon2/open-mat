// rea decompile_all
// name: FUN_82c76338
// address: 0x82c76338
// body: available
// range: 0x82c76338-0x82c777b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c777b0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c76338(undefined8 param_1,ulonglong param_2,longlong param_3,undefined8 param_4)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  byte bVar5;
  ulonglong uVar6;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  ulonglong uVar7;
  undefined8 uVar8;
  int iVar13;
  uint uVar14;
  int iVar15;
  undefined4 uVar16;
  longlong lVar17;
  longlong lVar18;
  ulonglong *puVar19;
  int iVar22;
  ulonglong uVar20;
  longlong lVar21;
  undefined4 *puVar23;
  ulonglong *puVar24;
  int iVar25;
  longlong lVar26;
  bool bVar27;
  bool bVar28;
  longlong lVar29;
  double dVar30;
  ulonglong local_180;
  undefined4 local_178;
  undefined4 *local_174;
  int local_170;
  int local_16c;
  ulonglong local_168;
  int local_160 [6];
  undefined4 local_148;
  undefined1 uStack_143;
  int local_120;
  undefined4 local_11c;
  int local_118;
  undefined1 auStack_108 [80];
  int local_b8;
  undefined4 local_b4;
  undefined8 local_a8;
  
  uVar6 = FUN_82efc8d0();
  if (((((DAT_8333a398 == 0) ||
        (piVar3 = (int *)uVar6, (1 << (piVar3[0x199] & 0x3fU) & DAT_83574a08[0xe7a]) != 0)) ||
       ((iVar15 = (int)param_2, DAT_8333a6f8 != 0 &&
        ((((iVar15 == 3 || (iVar15 == 4)) || (iVar15 == 5)) || (iVar15 == 6)))))) ||
      (iVar9 = (**(code **)(*piVar3 + 0x138))(uVar6,param_4,0), iVar9 != 0)) ||
     ((iVar9 = (int)param_3, (int)param_4 != 0 && (iVar9 < 0)))) goto LAB_82c777a8;
  local_170 = (int)((param_2 + 0x3d0 & 0x3fffffff) << 2);
  iVar13 = *(int *)(local_170 + (int)piVar3);
  iVar4 = (int)((param_2 + 0x3c9 & 0x3fffffff) << 2);
  iVar25 = *(int *)(iVar4 + (int)piVar3);
  iVar22 = iVar13 + iVar9;
  *(int *)(local_170 + (int)piVar3) = iVar22;
  if (iVar22 < 0) {
    iVar22 = 0;
  }
  else if (iVar25 < iVar22) {
    iVar22 = iVar25;
  }
  *(int *)(local_170 + (int)piVar3) = iVar22;
  param_3 = -param_3;
  if (-1 < iVar9) {
    param_3 = 0;
  }
  iVar25 = (int)param_3;
  if (((piVar3[0xb25] != 0) || (piVar3[0xb26] != 0)) && (iVar9 < 0)) {
    iVar22 = (int)((param_2 + 0xb3b & 0xffffffff) << 2);
    *(int *)(iVar22 + (int)piVar3) = *(int *)(iVar22 + (int)piVar3) + iVar25;
  }
  iVar22 = DAT_8344ac98;
  if ((piVar3[0xbdb] != -1) || (iVar11 = 0, piVar3[0xbdc] != -1)) {
    iVar11 = 1;
  }
  iVar12 = piVar3[0xbe6];
  local_16c = iVar11;
  if ((iVar9 < 0) && (DAT_8344ac98 != 0)) {
    func_0x82b89778(DAT_8344ac98,piVar3[0x199]);
    func_0x82b89800(iVar22,piVar3[0x199]);
    if (iVar11 == 0) {
      func_0x82b8bdd0(iVar22,piVar3[0x199]);
      func_0x82b8be28(iVar22,piVar3[0x199]);
    }
    local_160[1] = 0;
    local_160[2] = 0;
    local_160[3] = 0;
    local_160[0] = iVar25;
    func_0x82b88c10(iVar22,piVar3[0x199],local_160);
  }
  local_174 = &DAT_83541fe0;
  if (((DAT_8357490c & 0x8000) == 0) || (bVar28 = true, DAT_8333a344 != 0)) {
    bVar28 = false;
  }
  if (DAT_83574a08 != (int *)0x0) {
    if (((DAT_83574900 == 0xd) || (DAT_83574900 == 0x15)) && (DAT_83574a08[0xe75] != 0)) {
      bVar28 = false;
    }
    else {
      lVar26 = func_0x82b446c0(DAT_83574a08);
      bVar28 = (bool)(lVar26 == 0 & bVar28);
    }
  }
  bVar27 = DAT_8333a348 != 0;
  if (bVar27) {
LAB_82c7667c:
    if (bVar28) {
      uVar14 = 0;
      if ((iVar15 == 0) || ((4 < iVar15 && (iVar15 < 7)))) {
        if (bVar27) {
          if ((iVar15 == -1) || (iVar15 != piVar3[0xbdd])) {
            uVar14 = 0;
          }
          else {
            uVar14 = 1;
          }
        }
        else {
          uVar14 = (int)(param_2 + 1) - (iVar15 + (uint)(param_2 + 1 == 0));
        }
      }
      if (iVar15 == 5) {
        lVar26 = (**(code **)(*piVar3 + 0x180))(uVar6);
        uVar14 = -(uint)(lVar26 == 0) & uVar14;
      }
      else if ((iVar15 == 6) && (iVar22 = (**(code **)(*piVar3 + 0x180))(uVar6), iVar22 == 0)) {
        uVar14 = 0;
      }
      iVar10 = func_0x82c8ce88(uVar6);
      iVar22 = piVar3[0xbf0];
      if ((piVar3[0x1b0e] != 0) || (bVar27)) {
        iVar22 = 1;
      }
      if ((((piVar3[0x3bc] == 0) && (iVar11 == 0)) && (iVar12 == 0)) &&
         (((uVar14 != 0 && (iVar10 != 0)) && (iVar22 != 0)))) {
        if (iVar15 == 0) {
          if (!bVar27) {
            iVar22 = func_0x82ee1650((ulonglong)(uint)piVar3[0x3d0],
                                     (ulonglong)(uint)piVar3[0x3d0] + param_3);
LAB_82c76888:
            if (iVar22 == 0) goto LAB_82c76bc8;
          }
        }
        else {
          if ((iVar15 < 5) || (6 < iVar15)) goto LAB_82c76bc8;
          bVar28 = iVar15 == 5;
          func_0x82ee2510();
          iVar22 = func_0x82c73510(((ulonglong)bVar28 + 5) * 0x104 + uVar6 + 0xff0);
          iVar11 = func_0x82c73510(param_2 * 0x104 + uVar6 + 0xff0);
          local_180 = (ulonglong)(iVar22 + iVar11);
          dVar30 = (double)(longlong)local_180;
          if (!bVar27) {
            local_180 = (ulonglong)piVar3[bVar28 + 0x3d5];
            iVar22 = func_0x82ee23e0((double)(longlong)*(int *)(local_170 + (int)piVar3),
                                     (double)(longlong)local_180,
                                     (double)(longlong)*(int *)(iVar4 + (int)piVar3),
                                     (double)(longlong)piVar3[bVar28 + 0x3ce],dVar30);
            goto LAB_82c76888;
          }
        }
        if ((int *)piVar3[0xbf9] == (int *)0x0) {
          iVar22 = 0;
        }
        else {
          iVar22 = *(int *)piVar3[0xbf9];
        }
        lVar26 = uVar6 + 0x2f04;
        iVar12 = 1;
        iVar11 = func_0x82dbc568(piVar3[0x154a],iVar22,lVar26);
        if (iVar11 != 0) {
          iVar12 = func_0x82dbc550(piVar3[0x154a],iVar22,lVar26);
        }
        piVar3[0x3bf] = 1;
        if (iVar15 == 0) {
          piVar3[0x3bc] = 1;
          piVar3[0x3d7] = iVar25 - iVar13;
        }
        else {
          piVar3[0x3c0] = 1;
        }
        local_178 = (undefined4)lVar26;
        local_180 = uVar6 & 0xffffffff;
        (**(code **)(*piVar3 + 0xc0))(uVar6,4,&local_180);
        if (iVar15 == 0) {
          if ((DAT_8333b2f8 == 2) &&
             (uVar7 = func_0x82ecf7e8(2,0), uVar20 = (uVar7 & 0xffffffff) * 0x446f8657 >> 0x20,
             (uVar7 + (((uVar7 - uVar20 & 0xffffffff) >> 1) + uVar20 >> 6) * -0x65 & 0xffffffff) <=
             (ulonglong)DAT_8333a788)) {
            func_0x82b5be80((double)DAT_8333b2fc,(double)DAT_8333b300,uVar6);
          }
          iVar13 = piVar3[0x199];
          iVar11 = *DAT_83574a08;
          uVar8 = (**(code **)(*piVar3 + 0xbc))(uVar6);
          (**(code **)(iVar11 + 0x58))(DAT_83574a08,uVar8,3,0x12d,iVar13);
          (**(code **)(*piVar3 + 0xbc))(uVar6);
          func_0x82bac508();
          uVar8 = 0xffffffff8b1e527b;
LAB_82c769e8:
          FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar8,3);
        }
        else {
          if ((4 < iVar15) && (iVar15 < 7)) {
            iVar13 = piVar3[0x199];
            iVar11 = *DAT_83574a08;
            uVar8 = (**(code **)(*piVar3 + 0xbc))(uVar6);
            (**(code **)(iVar11 + 0x58))(DAT_83574a08,uVar8,4,0x1c2,iVar13);
            uVar8 = 0x783ba69e;
            goto LAB_82c769e8;
          }
          iVar13 = piVar3[0x199];
          iVar11 = *DAT_83574a08;
          uVar8 = (**(code **)(*piVar3 + 0xbc))(uVar6);
          (**(code **)(iVar11 + 0x58))(DAT_83574a08,uVar8,4,0x1c2,iVar13);
        }
        iVar13 = func_0x82b9c870(iVar22,lVar26);
        if (iVar13 == 0) {
          uVar20 = 0xffffffffffffffff;
        }
        else {
          uVar20 = (ulonglong)*(byte *)(iVar13 + 0x24) & 0x1f;
        }
        piVar1 = (int *)piVar3[0x1baa];
        func_0x82b7fe80(piVar1);
        *piVar1 = piVar3[0x199];
        if (iVar22 == 0) {
          iVar13 = -1;
        }
        else {
          iVar13 = *(int *)(iVar22 + 0x664);
        }
        piVar1[1] = iVar13;
        piVar1[2] = iVar25;
        FUN_82efcac0(piVar1 + 6,lVar26,0x50);
        piVar1[0x1a] = piVar3[0xbdd];
        piVar1[0x1b] = **(int **)(piVar3[0x3bb] + 0x1f8);
        iVar13 = func_0x82efb598(piVar3[0xbde],uVar20);
        piVar1[0x1c] = iVar13;
        if (iVar13 == -1) {
          piVar1[0x1c] = 4;
        }
        if (-1 < DAT_8333a74c) {
          piVar1[0x1c] = DAT_8333a74c;
        }
        if ((iVar12 == 0) || (iVar13 = 1, piVar1[0x1c] == -1)) {
          iVar13 = 0;
        }
        piVar1[0x1d] = iVar13;
        uVar8 = func_0x82ccfe38(piVar3[0xbd5],DAT_8357776c,*(undefined4 *)(iVar22 + 0x664));
        *(undefined8 *)(piVar1 + 0x1e) = uVar8;
        iVar13 = func_0x822c2840(uVar6);
        if ((iVar13 == 0) || ((*(short *)(iVar13 + 2) != 8 && (*(short *)(iVar13 + 2) != 9)))) {
          if (DAT_83574a08[0xe92] == 4) {
            piVar3[0x1ba9] = 2;
          }
          else {
            piVar3[0x1ba9] = 0;
          }
        }
        else {
          piVar3[0x1ba9] = 1;
        }
      }
    }
  }
  else {
    iVar22 = (**(code **)(*piVar3 + 0xbc))(uVar6);
    if ((iVar22 < 0) || (9 < iVar22)) {
      iVar22 = 0;
    }
    else {
      iVar22 = DAT_83574a08[iVar22 + 0x5f];
    }
    iVar10 = func_0x82c5ce80(uVar6);
    if (((iVar10 != 0) &&
        ((iVar22 == 0 || (iVar10 = func_0x82c62fa0(iVar22,uVar6 + 0x2f04), iVar10 != 0)))) &&
       (((piVar3[0xbf0] != 0 || (piVar3[0x1b0e] != 0)) &&
        (((iVar10 = func_0x82c8cfe8(uVar6), iVar10 != 0 && (piVar3[0x158e] != 0x4f303200)) &&
         ((iVar22 == 0 || (iVar22 = func_0x82b7ac98(iVar22), iVar22 == 0)))))))) goto LAB_82c7667c;
  }
LAB_82c76bc8:
  if (((((piVar3[0xb25] == 0) && (piVar3[0xb26] == 0)) && (piVar3[0xca3] == 0)) &&
      (DAT_8333a358 == 0)) ||
     (((piVar3[0xb33] == 0 && (piVar3[0xca3] == 0)) && (DAT_8333a358 != 1)))) {
LAB_82c77090:
    if ((iVar9 < 0) && (iVar9 = func_0x82b7ac98(uVar6), iVar9 == 0)) {
      iVar9 = piVar3[0xbf0];
      local_168._0_4_ = 100;
      if (DAT_8333a350 == 1) {
        iVar9 = 1;
      }
      if (((DAT_8333b034 == 0) &&
          ((((iVar15 == 0 || (iVar15 == 2)) && (iVar13 = func_0x82c5cf88(uVar6), iVar13 != 0)) &&
           ((iVar9 != 0 || (piVar3[0xe24] != 0)))))) || (bVar28 = false, DAT_8333a350 == 1)) {
        bVar28 = true;
      }
      if ((((DAT_83574a08 == (int *)0x0) ||
           ((*(short *)(local_174 + 0xca48) != 0xd && (*(short *)(local_174 + 0xca48) != 0x15)))) ||
          (DAT_83574a08[0xe75] == 0)) && (bVar28)) {
        iVar9 = (**(code **)(*piVar3 + 0xbc))(uVar6);
        bVar5 = 1;
        if ((iVar9 < 0) || (9 < iVar9)) {
          iVar9 = 0;
        }
        else {
          iVar9 = DAT_83574a08[iVar9 + 0x5f];
          if ((iVar9 != 0) && ((*(int *)(iVar9 + 0x2c94) != 0 || (*(int *)(iVar9 + 0x2c98) != 0))))
          {
            bVar5 = 0;
          }
        }
        iVar13 = func_0x82c8cfe8(uVar6);
        if (iVar13 == 0) {
          bVar28 = false;
        }
        else {
          func_0x82b9cb50(&local_180,uVar6,(ulonglong)(uint)piVar3[0x1bb9] + 0x330,0,0);
          lVar26 = func_0x82c1e890(&local_180);
          bVar28 = (bool)(lVar26 == 0 & bVar5);
        }
        if (((DAT_8333a6fc != 0) &&
            (((piVar3[0xb25] != 0 || (piVar3[0xb26] != 0)) && (piVar3[0xb42] == 2)))) &&
           (iVar15 == 0)) {
          FUN_82efcac0(&local_120,(ulonglong)(uint)piVar3[0x1bb9] + 0x330,0x50);
          iVar13 = func_0x822c1278(uVar6,&local_120);
          if ((iVar13 != 0) && (*(short *)(iVar13 + 6) == 0x265)) {
            piVar3[0xb46] = 1;
          }
        }
        if ((((piVar3[0xb25] == 0) && (piVar3[0xb26] == 0)) || (piVar3[0xb46] != 0)) && (bVar28)) {
          iVar22 = func_0x82ee1118(param_2);
          iVar13 = local_170;
          local_180 = (ulonglong)iVar22;
          uVar20 = (ulonglong)*(uint *)(local_170 + (int)piVar3);
          lVar26 = func_0x82c73510((double)(longlong)local_180,param_2 * 0x104 + uVar6 + 0x2544);
          iVar22 = func_0x82ee1198(param_2,uVar20,lVar26 + uVar20,uVar6);
          if ((-1 < piVar3[0xbb9]) && ((DAT_83574a08[0xe77] & 1 << (piVar3[0xbb9] & 0x3fU)) != 0)) {
            iVar22 = 1;
          }
          if (iVar9 == 0) {
            iVar11 = 0;
          }
          else {
            iVar11 = func_0x82c631a0(iVar9,uVar6 + 0x2f04);
          }
          iVar12 = func_0x82c63440(uVar6);
          if (piVar3[0xe24] == 0) {
            iVar10 = func_0x82c8ce88(uVar6);
            bVar28 = false;
            if (iVar10 != 0) goto LAB_82c7736c;
          }
          else {
LAB_82c7736c:
            bVar28 = true;
          }
          if (((((iVar22 != 0) && (iVar11 != 0)) && (iVar12 == 0)) && (bVar28)) ||
             (DAT_8333a350 == 1)) {
            lVar18 = uVar6 + 0x2544;
            lVar17 = 7;
            dVar30 = 0.0;
            do {
              lVar21 = lVar18 + 0x7c;
              lVar29 = 0x20;
              do {
                *(undefined4 *)((int)lVar21 + -0x7c) = 0;
                lVar21 = lVar21 + 4;
                *(undefined4 *)lVar21 = 0;
                lVar29 = lVar29 + -1;
              } while (lVar29 != 0);
              *(undefined4 *)((int)lVar18 + 0x100) = 0;
              lVar17 = lVar17 + -1;
              lVar18 = lVar18 + 0x104;
            } while (lVar17 != 0);
            if (piVar3[0xb25] == 0) {
              piVar3[0xb47] = 1;
              piVar3[0xb25] = 1;
              piVar3[0xb48] = 0;
              piVar3[0xb26] = 0;
            }
            iVar22 = DAT_835329a0;
            if (DAT_835329a0 != 0) {
              puVar23 = &local_148;
              local_148 = 0;
              lVar17 = 8;
              do {
                puVar23 = puVar23 + 1;
                *puVar23 = 0;
                lVar17 = lVar17 + -1;
              } while (lVar17 != 0);
              local_160[5] = piVar3[0x199];
              local_160[4] = 0x1b;
              if ((undefined4 *)piVar3[0xbd5] == (undefined4 *)0x0) {
                uStack_143 = (undefined1)param_2;
              }
              else {
                local_148 = *(undefined4 *)piVar3[0xbd5];
                func_0x82d540b8(iVar22,local_160 + 4,uVar6 + 0x2f04);
              }
              func_0x82d53c70(iVar22,local_160 + 4);
            }
            puVar19 = (ulonglong *)(piVar3 + 0xb2a);
            puVar24 = &local_168;
            if (piVar3[0xb2a] < 0x65) {
              puVar24 = puVar19;
            }
            iVar22 = (int)((param_2 + 0xb2b & 0xffffffff) << 2);
            *(int *)puVar19 = *(int *)puVar24;
            iVar11 = *(int *)(iVar22 + (int)piVar3) + 1;
            local_180 = CONCAT44(iVar11,local_180._4_4_);
            puVar24 = &local_168;
            if (iVar11 < 0x65) {
              puVar24 = &local_180;
            }
            uVar16 = *(undefined4 *)(iVar13 + (int)piVar3);
            uVar2 = *(undefined4 *)(iVar4 + (int)piVar3);
            *(undefined4 *)(iVar22 + (int)piVar3) = *(undefined4 *)puVar24;
            iVar13 = func_0x82ee8648(param_2,uVar6 + 0xdb0,piVar3[0xbd9],*(int *)puVar19,uVar16,
                                     uVar2,piVar3[0xb5b]);
            local_180 = (ulonglong)iVar13;
            piVar3[0xb29] = (int)(float)dVar30;
            piVar3[0xb32] = (int)(float)dVar30;
            piVar3[0xb42] = iVar15;
            piVar3[0xb28] = (int)(float)(longlong)local_180;
            lVar17 = uVar6 + 0x2ce8;
            piVar3[0xb33] = 0;
            lVar18 = 7;
            do {
              *(undefined4 *)((int)lVar17 + -0x18) = *(undefined4 *)((int)lVar17 + -0x1da8);
              lVar17 = lVar17 + 4;
              *(undefined4 *)lVar17 = 0;
              lVar18 = lVar18 + -1;
            } while (lVar18 != 0);
            piVar3[0xb43] = (int)(float)dVar30;
            piVar3[0xb44] = 4;
            func_0x82c73e38(uVar6,param_2,uVar20,lVar26 + uVar20);
            local_178 = (undefined4)(uVar6 + 0x2f04);
            local_180 = uVar6 & 0xffffffff;
            (**(code **)(*piVar3 + 0xc0))(uVar6,1,&local_180);
            uVar20 = func_0x822c2840(uVar6);
            iVar15 = func_0x822c2840(iVar9);
            iVar13 = func_0x82b6dfa8();
            if (iVar13 != 0) {
              bVar28 = false;
              if ((((uVar20 & 0xffffffff) != 0) && (iVar15 != 0)) &&
                 ((iVar15 = func_0x82b7ac40(uVar20), iVar15 != 0 &&
                  (iVar15 = func_0x82b7ac40(uVar20), iVar15 != 0)))) {
                bVar28 = true;
              }
              iVar15 = func_0x82d8bd10(uVar6,local_16c,0xffffffffffffffff);
              if ((iVar15 != 0) || (uVar8 = 0xb, !bVar28)) {
                uVar8 = 0xc;
              }
              func_0x82b3c8f8(&local_120);
              func_0x82b7fe80(&local_120);
              local_120 = piVar3[0x199];
              uVar16 = *(undefined4 *)(iVar9 + 0x664);
              local_11c = uVar16;
              local_118 = iVar25;
              FUN_82efcac0(auStack_108,uVar6 + 0x2f04,0x50);
              local_b8 = piVar3[0xbdd];
              local_b4 = **(undefined4 **)(piVar3[0x3bb] + 0x1f8);
              local_a8 = func_0x82ccfe38(piVar3[0xbd5],DAT_8357776c,uVar16);
              func_0x82b80278(DAT_83574a08,uVar8,&local_120,1,0);
            }
            piVar3[0xb45] = 1;
            if (DAT_83574a68 != 0) {
              uVar14 = piVar3[0x199];
              if (((-1 < (int)uVar14) && ((int)uVar14 < 2)) &&
                 (*(int *)((int)(((ulonglong)uVar14 + 1 & 0xffffffff) << 2) + DAT_83574a68) != 0)) {
                if (((int)uVar14 < 0) || (1 < (int)uVar14)) {
                  uVar16 = 0;
                }
                else {
                  uVar16 = *(undefined4 *)
                            ((int)(((ulonglong)uVar14 + 1 & 0xffffffff) << 2) + DAT_83574a68);
                }
                func_0x82bae6b0(uVar16);
              }
            }
          }
        }
      }
    }
  }
  else {
    if ((((*(ushort *)(local_174 + 0xca4b) & 0x4000) == 0) || (DAT_8333a354 != 0)) ||
       (bVar28 = true, DAT_8333aa9c == 0)) {
      bVar28 = false;
    }
    iVar13 = (**(code **)(*piVar3 + 0xbc))(uVar6);
    puVar23 = local_174;
    if ((iVar13 < 0) || (9 < iVar13)) {
      iVar13 = 0;
    }
    else {
      iVar13 = DAT_83574a08[iVar13 + 0x5f];
    }
    if (DAT_83574a08 != (int *)0x0) {
      if (((*(short *)(local_174 + 0xca48) == 0xd) || (*(short *)(local_174 + 0xca48) == 0x15)) &&
         (DAT_83574a08[0xe75] != 0)) {
        bVar28 = false;
      }
      else {
        lVar26 = func_0x82b446c0();
        bVar28 = (bool)(lVar26 == 0 & bVar28);
      }
    }
    iVar22 = func_0x82b7ac98(uVar6);
    if ((iVar22 == 0) && (DAT_8333a358 != 1)) {
      iVar22 = func_0x82c5ce80(uVar6);
      if (iVar22 == 0) {
        bVar28 = false;
      }
      else {
        iVar22 = func_0x82c8cfe8(uVar6);
        if (iVar22 == 0) {
          bVar28 = false;
        }
        else if (((piVar3[0xca3] == 0) && (iVar13 != 0)) &&
                (iVar22 = func_0x82c63120(iVar13,uVar6 + 0x2f04), iVar22 == 0)) {
          bVar28 = false;
        }
        else if ((bVar28) && (iVar13 != 0)) {
          lVar26 = func_0x82b7ac98(iVar13);
          bVar28 = lVar26 == 0;
        }
      }
    }
    iVar22 = func_0x82c8ce88(uVar6);
    iVar11 = func_0x82b7ac98(uVar6);
    if (((iVar11 != 0) || (!bVar28)) ||
       ((piVar3[0xca3] == 0 &&
        (((int)(param_2 + 1) == iVar15 + (uint)(param_2 + 1 == 0) || (iVar22 == 0))))))
    goto LAB_82c77090;
    iVar22 = piVar3[0xb34];
    if (piVar3[0xb36] < piVar3[0xb34]) {
      iVar22 = piVar3[0xb36];
    }
    uVar14 = 0;
    if (((piVar3[0xb25] != 0) || (piVar3[0xb26] != 0)) &&
       (uVar14 = (uint)(DAT_8333a358 != 0), DAT_8333a358 == 0)) {
      uVar14 = func_0x82ee1a70(param_2,iVar22,
                               *(undefined4 *)
                                ((int)((param_2 + 0xb3b & 0xffffffff) << 2) + (int)piVar3));
    }
    if ((piVar3[0xca3] == 0) || (piVar3[0x3fb] == 0)) {
LAB_82c76ea0:
      if (uVar14 == 0) goto LAB_82c77090;
    }
    else {
      piVar3[0x3fb] = 0;
      if (uVar14 == 0) {
        uVar14 = (uint)(DAT_8333a358 != 0);
      }
      if (*(char *)((int)puVar23 + 0x32927) == '\x01') {
        if (uVar14 == 0) {
          local_180 = (ulonglong)piVar3[0xbd9];
          uVar14 = func_0x82ee73f0((double)(longlong)local_180);
          goto LAB_82c76ea0;
        }
      }
      else if (uVar14 == 0) {
        uVar14 = func_0x82ee22b8((double)(float)piVar3[0xca4]);
        goto LAB_82c76ea0;
      }
    }
    piVar3[0x3c0] = 1;
    if (piVar3[0x158e] == 0x4f303200) {
      piVar3[0xb25] = 1;
    }
    (**(code **)(*piVar3 + 0xc0))(uVar6,2,0);
    uVar20 = (ulonglong)(uint)piVar3[0x158e];
    if (0x42313700 < uVar20) {
      if (uVar20 < 0x4f303001) {
        if ((uVar20 == 0x4f303000) || (uVar20 - 0x42333100 == 0)) goto LAB_82c76fd0;
        bVar28 = (uVar20 - 0x42333100 & 0xffffffff) == 0x200;
      }
      else {
        bVar28 = uVar20 == 0x4f303200;
      }
      goto LAB_82c76f5c;
    }
    if (uVar20 == 0x42313700) {
LAB_82c76fd0:
      iVar22 = piVar3[0x199];
      iVar11 = *DAT_83574a08;
      uVar8 = (**(code **)(*piVar3 + 0xbc))(uVar6);
      (**(code **)(iVar11 + 0x58))(DAT_83574a08,uVar8,3,0x15e,iVar22);
    }
    else {
      if (0x42303700 < uVar20) {
        if (uVar20 - 0x42313100 != 0) {
          bVar28 = (uVar20 - 0x42313100 & 0xffffffff) == 0x400;
          goto LAB_82c76f5c;
        }
        goto LAB_82c76fd0;
      }
      if ((uVar20 == 0x42303700) || (uVar20 - 0x42303300 == 0)) goto LAB_82c76fd0;
      bVar28 = (uVar20 - 0x42303300 & 0xffffffff) == 0x200;
LAB_82c76f5c:
      if (bVar28) goto LAB_82c76fd0;
      iVar22 = piVar3[0x199];
      iVar11 = *DAT_83574a08;
      uVar8 = (**(code **)(*piVar3 + 0xbc))(uVar6);
      (**(code **)(iVar11 + 0x58))(DAT_83574a08,uVar8,4,0x191,iVar22);
      if (piVar3[0xca3] != 0) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x783ba69e,3);
        func_0x82b33760();
        func_0x82b39e98();
      }
    }
    if (iVar9 < 0) {
      func_0x82b3c8f8(&local_120);
      func_0x82b7fe80(&local_120);
      local_120 = piVar3[0x199];
      uVar16 = *(undefined4 *)(iVar13 + 0x664);
      local_11c = uVar16;
      local_118 = iVar25;
      FUN_82efcac0(auStack_108,uVar6 + 0x2f04,0x50);
      local_b8 = piVar3[0xbdd];
      local_b4 = **(undefined4 **)(piVar3[0x3bb] + 0x1f8);
      local_a8 = func_0x82ccfe38(piVar3[0xbd5],DAT_8357776c,uVar16);
      func_0x82b80278(DAT_83574a08,2,&local_120,1,0);
      goto LAB_82c77090;
    }
  }
  if ((((DAT_83574a08 == (int *)0x0) ||
       ((*(short *)(local_174 + 0xca48) != 0xd && (*(short *)(local_174 + 0xca48) != 0x15)))) ||
      (DAT_83574a08[0xe75] == 0)) && (DAT_8333b030 == 0)) {
    iVar9 = (int)((param_2 & 0xffffffff) << 2);
    iVar15 = *(int *)(&DAT_8213ad38 + iVar9);
    if ((iVar15 != 0) && (iVar15 - 1U < 9)) {
      if (iVar15 == 1) {
        iVar15 = func_0x82ee0ad0();
      }
      else {
        if (iVar15 == 2) goto LAB_82c777a8;
        if (iVar15 == 3) {
          iVar15 = func_0x82ee09e0();
        }
        else {
          if ((iVar15 == 4) || (iVar15 == 5)) goto LAB_82c777a8;
          if ((iVar15 == 6) || (iVar15 == 7)) {
            iVar15 = func_0x82ee0a30();
          }
          else {
            iVar15 = func_0x82ee0b70();
          }
        }
      }
      if ((-1 < iVar15) && (*(int *)(local_170 + (int)piVar3) <= iVar15)) {
        iVar15 = *(int *)(&DAT_8213ad38 + iVar9);
        piVar3[0x158d] = iVar15;
        piVar3[iVar15 + 1000] = 1;
      }
    }
  }
LAB_82c777a8:
  FUN_82efc920();
  return;
}

