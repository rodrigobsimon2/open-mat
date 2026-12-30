// rea decompile_all
// name: FUN_822bde90
// address: 0x822bde90
// body: available
// range: 0x822bde90-0x822be3a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822be3a0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bde90(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char cVar9;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  int iVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  undefined4 *puVar15;
  uint uVar16;
  undefined4 *puVar17;
  short sVar18;
  uint uVar19;
  char *pcVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  undefined4 uVar27;
  int iVar28;
  int iVar29;
  longlong lVar30;
  int iVar31;
  int local_b0;
  int local_ac;
  
  iVar3 = FUN_82efc8d0();
  if ((*(int *)(iVar3 + 0x444) != 0) && (1 < *(int *)(iVar3 + 0x4c8))) {
    iVar26 = iVar3 + 0x448;
    lVar30 = 10;
    do {
      func_0x828d33f0(iVar26);
      lVar30 = lVar30 + -1;
      iVar26 = iVar26 + 0xc;
    } while (lVar30 != 0);
    iVar26 = 0;
    local_ac = 0;
    if (0 < *(int *)(iVar3 + 0xc)) {
      local_b0 = 0;
      iVar22 = 0;
      do {
        iVar21 = 0;
        iVar24 = 0;
        while( true ) {
          uVar16 = 0;
          piVar14 = (int *)(iVar22 + *(int *)(iVar3 + 0x444));
          iVar23 = *(int *)(iVar22 + *(int *)(iVar3 + 0x444));
          if (((iVar23 != 0) && (piVar14[1] != 0)) &&
             (uVar11 = (uint)*(ushort *)(iVar23 + 2), uVar11 != 0)) {
            uVar19 = 0;
            uVar16 = 0;
            do {
              if (*(int *)(uVar19 * 0x40 + piVar14[1] + 0x3c) == 0) {
                uVar16 = uVar16 + 1 & 0xffff;
              }
              uVar19 = uVar19 + 1 & 0xffff;
            } while (uVar19 < uVar11);
          }
          if ((int)uVar16 <= iVar21) break;
          iVar23 = 0;
          if (*(char *)(*(int *)(piVar14[1] + iVar24) + 2) != '\0') {
            iVar25 = 0;
            do {
              iVar29 = -1;
              pcVar20 = (char *)(*(int *)(*(int *)(iVar22 + *(int *)(iVar3 + 0x444) + 4) + iVar24 +
                                         0xc) + iVar25);
              iVar4 = *(int *)(pcVar20 + 8);
              cVar1 = *pcVar20;
              if (iVar4 < 0x12c001) {
                if (0 < iVar4) {
                  iVar29 = iVar4 / 100;
                  cVar9 = cVar1;
                  if ((*(int *)(iVar3 + 8) == 0xf) && (iVar29 == 0x1fe)) {
                    cVar9 = '=';
                  }
                  goto LAB_822be00c;
                }
              }
              else {
                cVar9 = func_0x822bb7e8(iVar4);
LAB_822be00c:
                iVar4 = func_0x822bbcd8(cVar9,*(int *)(iVar3 + 0x18) + local_b0,iVar3 + 0x1c);
                if (iVar4 < 0x1f) {
                  uVar27 = 1;
                  iVar31 = iVar4 * 0x18 + iVar3;
                  iVar5 = *(int *)(iVar31 + 0x44);
                  if (iVar5 < 0) {
                    uVar27 = 0;
                    iVar5 = func_0x822bb530();
                    if (iVar5 < 0) goto LAB_822be2c0;
                  }
                  if ((iVar5 < 10) &&
                     ((iVar6 = *(int *)((iVar4 + 3) * 0x18 + iVar3), -1 < iVar6 ||
                      (iVar6 = func_0x822bb620(iVar4), -1 < iVar6)))) {
                    iVar28 = iVar5 * 0xc + iVar3;
                    iVar7 = *(int *)(iVar28 + 0x44c);
                    if (*(int *)(iVar31 + 0x40) != 0xf41dc) {
                      if (iVar29 < 0) {
                        iVar29 = *(int *)(iVar31 + 0x40);
                      }
                      if (iVar7 != 0) {
LAB_822be0d0:
                        if ((((*(int *)(iVar7 + 0xc) != iVar29) || (*(int *)(iVar7 + 0x10) != iVar5)
                             ) || (*(int *)(iVar7 + 0x14) != iVar6)) ||
                           ((*(int *)(iVar7 + 0x24) != (int)cVar1 ||
                            (*(int *)(iVar7 + 0x28) != iVar4)))) goto LAB_822be10c;
                        iVar12 = iVar26;
                        if (*(int *)(iVar7 + 0x30) <= iVar26) {
                          iVar12 = *(int *)(iVar7 + 0x30);
                        }
                        iVar10 = iVar26;
                        if (iVar26 <= *(int *)(iVar7 + 0x38)) {
                          iVar10 = *(int *)(iVar7 + 0x38);
                        }
                        iVar13 = 0;
                        do {
                          for (iVar2 = *(int *)(iVar13 * 0xc + iVar3 + 0x44c); iVar2 != 0;
                              iVar2 = *(int *)(iVar2 + 4)) {
                            if ((((iVar2 != iVar7) &&
                                 ((*(int *)(iVar2 + 0x30) <= iVar12 ||
                                  (*(int *)(iVar2 + 0x30) < iVar10)))) &&
                                ((iVar12 < *(int *)(iVar2 + 0x38) ||
                                 (iVar10 <= *(int *)(iVar2 + 0x38))))) &&
                               ((((*(int *)(iVar7 + 0x24) != *(int *)(iVar2 + 0x24) ||
                                  (*(int *)(iVar7 + 0xc) != *(int *)(iVar2 + 0xc))) ||
                                 (*(int *)(iVar7 + 0x10) != *(int *)(iVar2 + 0x10))) ||
                                ((*(int *)(iVar7 + 0x14) != *(int *)(iVar2 + 0x14) ||
                                 (*(int *)(iVar7 + 0x28) != *(int *)(iVar2 + 0x28))))))) {
                              iVar7 = 0;
                              iVar13 = 10;
                              break;
                            }
                          }
                          iVar13 = iVar13 + 1;
                        } while (iVar13 < 10);
                        if (iVar7 == 0) goto LAB_822be118;
                        *(int *)(iVar7 + 0x30) = iVar12;
                        *(int *)(iVar7 + 0x38) = iVar10;
                        if (iVar26 < *(int *)(iVar7 + 0x34)) {
                          *(int *)(iVar7 + 0x34) = iVar26;
                        }
                        goto LAB_822be2c0;
                      }
LAB_822be118:
                      iVar7 = func_0x8279d3b0();
                      if (iVar7 == 0) {
                        puVar8 = (undefined4 *)func_0x8279dd90(4,1);
                      }
                      else {
                        puVar8 = (undefined4 *)func_0x8279cf88(0x3c);
                      }
                      if (puVar8 == (undefined4 *)0x0) {
                        puVar8 = (undefined4 *)0x0;
                      }
                      else {
                        *puVar8 = &DAT_821625b4;
                      }
                      puVar17 = (undefined4 *)(iVar31 + 0x3c);
                      puVar15 = puVar8 + 2;
                      lVar30 = 6;
                      do {
                        puVar17 = puVar17 + 1;
                        puVar15 = puVar15 + 1;
                        *puVar15 = *puVar17;
                        lVar30 = lVar30 + -1;
                      } while (lVar30 != 0);
                      puVar8[4] = iVar5;
                      puVar8[5] = iVar6;
                      puVar8[9] = (int)cVar1;
                      puVar8[3] = iVar29;
                      puVar8[10] = iVar4;
                      puVar8[0xb] = uVar27;
                      puVar8[0xc] = iVar26 + -1;
                      puVar8[0xd] = iVar26;
                      puVar8[0xe] = iVar26;
                      puVar8[2] = 0;
                      puVar8[1] = 0;
                      func_0x822c90a0(iVar28 + 0x448);
                    }
                  }
                }
              }
LAB_822be2c0:
              iVar23 = iVar23 + 1;
              iVar25 = iVar25 + 0x10;
            } while (iVar23 < (int)(uint)*(byte *)(*(int *)(*(int *)(iVar22 + *(int *)(iVar3 + 0x444
                                                                                      ) + 4) +
                                                           iVar24) + 2));
          }
          iVar26 = iVar26 + 1;
          iVar21 = iVar21 + 1;
          iVar24 = iVar24 + 0x40;
        }
        if (*(int *)(*(int *)(iVar3 + 0x18) + local_b0 + 0x48) != 0) {
          sVar18 = 0;
          if (((*piVar14 != 0) && (piVar14[1] != 0)) &&
             (uVar16 = (uint)*(ushort *)(*piVar14 + 2), uVar16 != 0)) {
            uVar11 = 0;
            do {
              if (*(int *)(uVar11 * 0x40 + piVar14[1] + 0x3c) == 0) {
                sVar18 = sVar18 + 1;
              }
              uVar11 = uVar11 + 1 & 0xffff;
            } while (uVar11 < uVar16);
          }
          if (sVar18 == 0) {
            iVar26 = iVar26 + 1;
          }
        }
        local_b0 = local_b0 + 0x88;
        iVar22 = iVar22 + 8;
        local_ac = local_ac + 1;
      } while (local_ac < *(int *)(iVar3 + 0xc));
    }
  }
  FUN_82efc920();
  return;
LAB_822be10c:
  iVar7 = *(int *)(iVar7 + 4);
  if (iVar7 == 0) goto LAB_822be118;
  goto LAB_822be0d0;
}

