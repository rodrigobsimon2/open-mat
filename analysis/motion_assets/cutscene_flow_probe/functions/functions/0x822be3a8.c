// rea decompile_all
// name: FUN_822be3a8
// address: 0x822be3a8
// body: available
// range: 0x822be3a8-0x822be5e3 inclusive
// range: 0x822be644-0x822beaf7 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822beaf4 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822be3a8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  ulonglong uVar8;
  undefined4 *puVar10;
  longlong lVar9;
  int iVar11;
  undefined4 *puVar12;
  int *piVar13;
  int iVar14;
  longlong lVar15;
  int *piVar16;
  int iVar17;
  int *piVar18;
  int iVar19;
  longlong lVar20;
  int iVar21;
  uint local_100;
  undefined4 uStack_f4;
  uint local_f0 [4];
  uint local_e0;
  uint local_dc;
  uint local_d8;
  uint local_d4;
  uint local_d0;
  uint local_cc;
  undefined4 uStack_c4;
  undefined4 local_c0 [48];
  
  iVar3 = FUN_82efc8d0();
  if (*(int *)(iVar3 + 0x4cc) == 0) {
    FUN_822bc8a8();
  }
  lVar20 = 0;
  puVar12 = &uStack_c4;
  do {
    uVar4 = FUN_822bce98(lVar20);
    lVar20 = lVar20 + 1;
    puVar12 = puVar12 + 1;
    *puVar12 = uVar4;
  } while ((int)lVar20 < 10);
  piVar18 = (int *)(iVar3 + 0x44c);
  uVar8 = 10;
  local_100 = 10;
  do {
    iVar7 = *piVar18;
    if (*piVar18 != 0) {
      do {
        iVar1 = *(int *)(iVar7 + 0x14);
        piVar13 = (int *)(iVar7 + 0x14);
        iVar2 = *(int *)(iVar7 + 4);
        if (iVar1 != 0x1b) {
          puVar10 = &uStack_f4;
          puVar12 = &uStack_c4;
          lVar20 = 10;
          do {
            puVar12 = puVar12 + 1;
            puVar10 = puVar10 + 1;
            *puVar10 = *puVar12;
            lVar20 = lVar20 + -1;
          } while (lVar20 != 0);
          iVar19 = 10;
          if (DAT_83576fbc == 3) {
            iVar19 = 2;
          }
          iVar11 = 0;
          iVar14 = -1;
          if (iVar19 != 0) {
            do {
              iVar5 = func_0x82ed9998(iVar11);
              iVar14 = iVar11;
              if (iVar5 == iVar1) break;
              iVar11 = iVar11 + 1;
              iVar14 = -1;
            } while (iVar11 < iVar19);
          }
          lVar20 = func_0x822bc170(*(undefined4 *)(iVar7 + 0x24));
          if (((iVar14 < 0) || (9 < iVar14)) || ((int)lVar20 < 1)) {
            *piVar13 = 0x1b;
          }
          else {
            piVar16 = (int *)(iVar3 + 0x44c);
            lVar15 = 10;
            local_f0[iVar14] = local_f0[iVar14] - (int)lVar20;
            do {
              iVar1 = *piVar16;
              do {
                do {
                  iVar19 = iVar1;
                  if (iVar19 == 0) goto LAB_822be6a8;
                  iVar1 = *(int *)(iVar19 + 4);
                } while (iVar7 == iVar19);
                if ((((*(int *)(iVar7 + 0x30) <= *(int *)(iVar19 + 0x30)) ||
                     (*(int *)(iVar19 + 0x30) <= *(int *)(iVar7 + 0x38))) ||
                    ((*(int *)(iVar7 + 0x30) <= *(int *)(iVar19 + 0x38) ||
                     (*(int *)(iVar19 + 0x38) <= *(int *)(iVar7 + 0x38))))) &&
                   (((*(int *)(iVar7 + 0x24) != *(int *)(iVar19 + 0x24) ||
                     (*(int *)(iVar7 + 0x28) != *(int *)(iVar19 + 0x28))) ||
                    ((*(int *)(iVar7 + 0xc) != *(int *)(iVar19 + 0xc) ||
                     ((*(int *)(iVar7 + 0x10) != *(int *)(iVar19 + 0x10) ||
                      (*piVar13 != *(int *)(iVar19 + 0x14))))))))) {
                  iVar11 = *(int *)(iVar19 + 0x14);
                  iVar5 = 10;
                  if (DAT_83576fbc == 3) {
                    iVar5 = 2;
                  }
                  iVar21 = 0;
                  iVar17 = -1;
                  if (iVar5 != 0) {
                    do {
                      iVar6 = func_0x82ed9998(iVar21);
                      iVar17 = iVar21;
                      if (iVar6 == iVar11) break;
                      iVar21 = iVar21 + 1;
                      iVar17 = -1;
                    } while (iVar21 < iVar5);
                  }
                  switch(*(undefined4 *)(iVar19 + 0x24)) {
                  case 0:
                  case 1:
                    iVar11 = 0x1180;
                    break;
                  case 2:
                    iVar11 = 0x600;
                    break;
                  case 3:
                  case 4:
                  case 5:
                  case 6:
                  case 7:
                  case 8:
                  case 9:
                  case 10:
                  case 0xb:
                  case 0xc:
                  case 0xd:
                  case 0xe:
                  case 0xf:
                  case 0x10:
                  case 0x11:
                  case 0x12:
                  case 0x13:
                  case 0x14:
                  case 0x15:
                  case 0x16:
                  case 0x17:
                    iVar11 = 0x1f20;
                    break;
                  default:
                    iVar11 = -1;
                  }
                  if (((-1 < iVar17) && (iVar17 < 10)) && (0 < iVar11)) {
                    local_f0[iVar17] = local_f0[iVar17] - iVar11;
                  }
                }
              } while (*(int *)(iVar19 + 0x38) < *(int *)(iVar7 + 0x38));
LAB_822be6a8:
              lVar15 = lVar15 + -1;
              piVar16 = piVar16 + 3;
            } while (lVar15 != 0);
            if ((int)local_f0[iVar14] < 0) {
              iVar7 = -1;
              if (iVar14 < 3) {
                lVar9 = (ulonglong)local_f0[0] - lVar20;
                lVar15 = 0x7fffffff;
                if ((-1 < lVar9) && (lVar15 = 0x7fffffff, (int)lVar9 <= 0x7fffffff)) {
                  iVar7 = 0;
                  lVar15 = lVar9;
                }
                lVar9 = (ulonglong)local_f0[1] - lVar20;
                if ((-1 < lVar9) && ((int)lVar9 <= (int)lVar15)) {
                  iVar7 = 1;
                  lVar15 = lVar9;
                }
                if (((longlong)((ulonglong)local_f0[2] - lVar20) < 0) ||
                   ((int)lVar15 < (int)((ulonglong)local_f0[2] - lVar20))) {
LAB_822be808:
                  if (iVar7 < 0) {
                    *piVar13 = 0x1b;
                  }
                  else {
                    iVar7 = func_0x82ed9998();
                    *piVar13 = iVar7;
                  }
                }
                else {
                  iVar7 = func_0x82ed9998(2);
                  *piVar13 = iVar7;
                }
              }
              else {
                lVar9 = (ulonglong)local_f0[3] - lVar20;
                lVar15 = 0x7fffffff;
                if ((-1 < lVar9) && (lVar15 = 0x7fffffff, (int)lVar9 <= 0x7fffffff)) {
                  iVar7 = 3;
                  lVar15 = lVar9;
                }
                lVar9 = (ulonglong)local_e0 - lVar20;
                if ((-1 < lVar9) && ((int)lVar9 <= (int)lVar15)) {
                  iVar7 = 4;
                  lVar15 = lVar9;
                }
                lVar9 = (ulonglong)local_dc - lVar20;
                if ((-1 < lVar9) && ((int)lVar9 <= (int)lVar15)) {
                  iVar7 = 5;
                  lVar15 = lVar9;
                }
                lVar9 = (ulonglong)local_d8 - lVar20;
                if ((-1 < lVar9) && ((int)lVar9 <= (int)lVar15)) {
                  iVar7 = 6;
                  lVar15 = lVar9;
                }
                lVar9 = (ulonglong)local_d4 - lVar20;
                if ((-1 < lVar9) && ((int)lVar9 <= (int)lVar15)) {
                  iVar7 = 7;
                  lVar15 = lVar9;
                }
                lVar9 = (ulonglong)local_d0 - lVar20;
                if ((-1 < lVar9) && ((int)lVar9 <= (int)lVar15)) {
                  iVar7 = 8;
                  lVar15 = lVar9;
                }
                if (((longlong)((ulonglong)local_cc - lVar20) < 0) ||
                   ((int)lVar15 < (int)((ulonglong)local_cc - lVar20))) goto LAB_822be808;
                iVar7 = func_0x82ed9998(9);
                *piVar13 = iVar7;
              }
            }
          }
        }
        iVar7 = iVar2;
      } while (iVar2 != 0);
      uVar8 = (ulonglong)local_100;
    }
    uVar8 = uVar8 - 1;
    piVar18 = piVar18 + 3;
    local_100 = (uint)uVar8;
    if (uVar8 == 0) {
      piVar18 = (int *)(iVar3 + 0x44c);
      lVar20 = 10;
      do {
        iVar7 = *piVar18;
        while (iVar7 != 0) {
          iVar7 = *(int *)(iVar7 + 4);
          piVar13 = (int *)(iVar3 + 0x44c);
          lVar15 = 10;
          do {
            for (iVar1 = *piVar13; iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
            }
            piVar13 = piVar13 + 3;
            lVar15 = lVar15 + -1;
          } while (lVar15 != 0);
        }
        lVar20 = lVar20 + -1;
        piVar18 = piVar18 + 3;
      } while (lVar20 != 0);
      if ((*(int *)(iVar3 + 0x44c) != 0) && (*(int *)(iVar3 + 0x344) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x44c) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x340);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x458) != 0) && (*(int *)(iVar3 + 0x35c) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x458) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x358);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x464) != 0) && (*(int *)(iVar3 + 0x374) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x464) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x370);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x470) != 0) && (*(int *)(iVar3 + 0x38c) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x470) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x388);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x47c) != 0) && (*(int *)(iVar3 + 0x3a4) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x47c) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x3a0);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x488) != 0) && (*(int *)(iVar3 + 0x3bc) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x488) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x3b8);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x494) != 0) && (*(int *)(iVar3 + 0x3d4) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x494) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x3d0);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x4a0) != 0) && (*(int *)(iVar3 + 0x3ec) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x4a0) + 8);
        puVar10 = (undefined4 *)(iVar3 + 1000);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x4ac) != 0) && (*(int *)(iVar3 + 0x404) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x4ac) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x400);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if ((*(int *)(iVar3 + 0x4b8) != 0) && (*(int *)(iVar3 + 0x41c) == 9999)) {
        puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x4b8) + 8);
        puVar10 = (undefined4 *)(iVar3 + 0x418);
        lVar20 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar10 = puVar10 + 1;
          *puVar10 = *puVar12;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      *(undefined4 *)(iVar3 + 0x4d0) = 1;
      FUN_82efc920();
      return;
    }
  } while( true );
}

