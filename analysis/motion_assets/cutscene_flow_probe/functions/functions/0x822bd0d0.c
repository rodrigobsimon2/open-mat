// rea decompile_all
// name: FUN_822bd0d0
// address: 0x822bd0d0
// body: available
// range: 0x822bd0d0-0x822bd76b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822bd768 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bd0d0(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  int iVar9;
  uint *puVar11;
  longlong lVar10;
  int iVar13;
  longlong lVar12;
  longlong lVar14;
  uint uVar15;
  ulonglong uVar16;
  uint uVar17;
  uint uVar18;
  int *piVar19;
  uint uVar20;
  int *piVar21;
  int *piVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  undefined1 *puVar27;
  int *piVar28;
  int iVar29;
  int iVar30;
  int iVar31;
  longlong lVar32;
  undefined1 auStack_110 [272];
  
  iVar4 = FUN_82efc8d0();
  uVar5 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  puVar27 = auStack_110;
  lVar32 = 10;
  do {
    func_0x828d33f0(puVar27);
    lVar32 = lVar32 + -1;
    puVar27 = puVar27 + 0xc;
  } while (lVar32 != 0);
  piVar28 = (int *)(iVar4 + 0x44c);
  lVar32 = 10;
  piVar22 = piVar28;
  do {
    for (iVar31 = *piVar22; iVar31 != 0; iVar31 = *(int *)(iVar31 + 4)) {
      iVar26 = 0;
      uVar18 = 1;
      iVar23 = 0;
      if (0 < *(int *)(iVar4 + 0xc)) {
        iVar24 = 0;
        iVar13 = 0;
        iVar25 = 0;
        do {
          if ((*(int *)(iVar31 + 0x30) <= iVar26) && (iVar26 <= *(int *)(iVar31 + 0x38))) {
            iVar9 = *(int *)(iVar4 + 0x18);
            iVar30 = 0;
            uVar17 = 1 << (*(uint *)(iVar31 + 0x28) & 0x3f);
LAB_822bd190:
            if ((*(uint *)((iVar25 + 8 + iVar30) * 4 + iVar9) & uVar17) == 0) goto code_r0x822bd1a8;
            iVar29 = iVar26 - uVar18;
            piVar21 = (int *)(iVar9 + iVar13 + 0x48);
            puVar11 = (uint *)((iVar25 + iVar30 + 8) * 4 + iVar9);
            iVar9 = iVar26;
            iVar6 = iVar24;
            do {
              if (*piVar21 == 0) {
                uVar18 = 0;
                piVar19 = (int *)(*(int *)(iVar4 + 0x444) + iVar6);
                iVar1 = *piVar19;
                if (((iVar1 != 0) && (iVar2 = piVar19[1], iVar2 != 0)) &&
                   (uVar15 = (uint)*(ushort *)(iVar1 + 2), uVar15 != 0)) {
                  uVar20 = 0;
                  do {
                    if (*(int *)(uVar20 * 0x40 + iVar2 + 0x3c) == 0) {
                      uVar18 = uVar18 + 1 & 0xffff;
                    }
                    uVar20 = uVar20 + 1 & 0xffff;
                  } while (uVar20 < uVar15);
                }
              }
              else {
                uVar18 = 1;
              }
              puVar11 = puVar11 + 0x22;
              iVar9 = uVar18 + iVar9;
              piVar21 = piVar21 + 0x22;
              iVar6 = iVar6 + 8;
            } while (((uVar17 & *puVar11) != 0) && (iVar9 <= *(int *)(iVar31 + 0x38)));
            iVar6 = func_0x8279d3b0();
            if (iVar6 == 0) {
              puVar7 = (undefined4 *)func_0x8279dd90(4,1);
            }
            else {
              puVar7 = (undefined4 *)func_0x8279cf88(0x3c);
            }
            if (puVar7 == (undefined4 *)0x0) {
              puVar7 = (undefined4 *)0x0;
            }
            else {
              *puVar7 = &DAT_821625b4;
            }
            FUN_82efcac0(puVar7,iVar31,0x3c);
            puVar7[1] = 0;
            puVar7[2] = 0;
            if ((*(int *)(iVar31 + 0x18) == 0) ||
               (iVar6 = *(int *)(*(int *)(iVar31 + 0x18) + 0x68c), iVar6 == 0)) {
              if (*(int *)(iVar31 + 0x2c) == 0) {
                puVar7[4] = iVar30;
                iVar6 = iVar30;
              }
              else {
                iVar6 = puVar7[4];
              }
              uVar8 = func_0x82ed9998(iVar6);
              puVar7[5] = uVar8;
            }
            else {
              puVar7[4] = *(undefined4 *)(iVar6 + 0x14);
              puVar7[5] = *(undefined4 *)(iVar6 + 0x28);
              *(undefined4 *)(iVar31 + 0x2c) = 1;
            }
            if ((DAT_83574928 == 7) && (puVar7[5] == 0x19)) {
              puVar7[5] = 0x1b;
            }
            puVar7[0xc] = iVar29;
            iVar6 = *(int *)(iVar31 + 0x34);
            if (iVar6 <= iVar29) {
              iVar6 = iVar29 + 1;
            }
            puVar7[0xd] = iVar6;
            if (iVar6 < iVar9 + -1) {
              iVar6 = iVar9 + -1;
            }
            puVar7[0xe] = iVar6;
            iVar9 = FUN_822bc578(iVar4,auStack_110 + puVar7[4] * 0xc,puVar7);
            if (iVar9 == 0) {
              func_0x822c97f8(auStack_110 + iVar30 * 0xc,puVar7,0);
              (**(code **)*puVar7)(puVar7,1);
            }
          }
LAB_822bd3dc:
          if (*(int *)(iVar13 + *(int *)(iVar4 + 0x18) + 0x48) == 0) {
            uVar18 = 0;
            piVar21 = (int *)(*(int *)(iVar4 + 0x444) + iVar24);
            iVar9 = *piVar21;
            if (((iVar9 != 0) && (iVar30 = piVar21[1], iVar30 != 0)) &&
               (uVar17 = (uint)*(ushort *)(iVar9 + 2), uVar17 != 0)) {
              uVar15 = 0;
              do {
                if (*(int *)(uVar15 * 0x40 + iVar30 + 0x3c) == 0) {
                  uVar18 = uVar18 + 1 & 0xffff;
                }
                uVar15 = uVar15 + 1 & 0xffff;
              } while (uVar15 < uVar17);
            }
          }
          else {
            uVar18 = 1;
          }
          iVar23 = iVar23 + 1;
          iVar26 = uVar18 + iVar26;
          iVar25 = iVar25 + 0x22;
          iVar13 = iVar13 + 0x88;
          iVar24 = iVar24 + 8;
        } while (iVar23 < *(int *)(iVar4 + 0xc));
      }
    }
    lVar32 = lVar32 + -1;
    piVar22 = piVar22 + 3;
  } while (lVar32 != 0);
  puVar27 = auStack_110;
  lVar32 = 10;
  do {
    if ((undefined4 *)*piVar28 != (undefined4 *)0x0) {
      puVar7 = (undefined4 *)*piVar28;
      do {
        puVar3 = (undefined4 *)puVar7[1];
        func_0x822c97f8(piVar28 + -1,puVar7,0);
        (**(code **)*puVar7)(puVar7,1);
        puVar7 = puVar3;
      } while (puVar3 != (undefined4 *)0x0);
    }
    func_0x822c9228(piVar28 + -1,puVar27);
    iVar23 = *piVar28;
    iVar31 = 0;
    while (iVar26 = iVar23, iVar26 != 0) {
      if (((iVar31 == 0) || (*(int *)(iVar31 + 0xc) != *(int *)(iVar26 + 0xc))) ||
         ((*(int *)(iVar31 + 0x10) != *(int *)(iVar26 + 0x10) ||
          (*(int *)(iVar31 + 0x14) != *(int *)(iVar26 + 0x14))))) {
        iVar31 = 0;
        uVar16 = 0;
        if (0 < *(int *)(iVar4 + 0xc)) {
          iVar13 = 0;
          iVar23 = 0;
          do {
            if (*(int *)(iVar26 + 0x30) <= iVar31) break;
            if (*(int *)(*(int *)(iVar4 + 0x18) + iVar23 + 0x48) == 0) {
              uVar18 = 0;
              piVar22 = (int *)(*(int *)(iVar4 + 0x444) + iVar13);
              iVar24 = *piVar22;
              if (((iVar24 != 0) && (iVar25 = piVar22[1], iVar25 != 0)) &&
                 (uVar17 = (uint)*(ushort *)(iVar24 + 2), uVar17 != 0)) {
                uVar15 = 0;
                do {
                  if (*(int *)(uVar15 * 0x40 + iVar25 + 0x3c) == 0) {
                    uVar18 = uVar18 + 1 & 0xffff;
                  }
                  uVar15 = uVar15 + 1 & 0xffff;
                } while (uVar15 < uVar17);
              }
            }
            else {
              uVar18 = 1;
            }
            uVar16 = uVar16 + 1;
            iVar31 = uVar18 + iVar31;
            iVar23 = iVar23 + 0x88;
            iVar13 = iVar13 + 8;
          } while ((int)uVar16 < *(int *)(iVar4 + 0xc));
        }
        iVar23 = *(int *)(iVar26 + 0x30);
        if (iVar23 < iVar31) {
          uVar16 = uVar16 - 1;
          iVar31 = iVar23;
        }
        if (-1 < (int)uVar16) {
          lVar14 = (uVar16 & 0x1fffffff) << 3;
          lVar10 = uVar16 * 0x88 + (ulonglong)*(uint *)(iVar4 + 0x18) + 0x48;
          lVar12 = (uVar16 * 0x22 + (ulonglong)*(uint *)(iVar26 + 0x10) + 8 & 0x3fffffff) * 4 +
                   (ulonglong)*(uint *)(iVar4 + 0x18);
          do {
            if (*(int *)lVar12 != 1 << (*(uint *)(iVar26 + 0x28) & 0x3f)) break;
            uVar16 = uVar16 - 1;
            lVar12 = lVar12 + -0x88;
            lVar10 = lVar10 + -0x88;
            lVar14 = lVar14 + -8;
            if ((longlong)uVar16 < 0) {
              iVar31 = -1;
            }
            else {
              if (*(int *)lVar10 == 0) {
                uVar18 = 0;
                piVar22 = (int *)(*(int *)(iVar4 + 0x444) + (int)lVar14);
                iVar13 = *piVar22;
                if (((iVar13 != 0) && (iVar24 = piVar22[1], iVar24 != 0)) &&
                   (uVar17 = (uint)*(ushort *)(iVar13 + 2), uVar17 != 0)) {
                  uVar15 = 0;
                  do {
                    if (*(int *)(uVar15 * 0x40 + iVar24 + 0x3c) == 0) {
                      uVar18 = uVar18 + 1 & 0xffff;
                    }
                    uVar15 = uVar15 + 1 & 0xffff;
                  } while (uVar15 < uVar17);
                }
              }
              else {
                uVar18 = 1;
              }
              iVar31 = iVar31 - uVar18;
            }
          } while (-1 < (int)uVar16);
        }
        if (iVar31 < iVar23) {
          iVar23 = -1;
          if (-2 < iVar31) {
            iVar23 = iVar31;
          }
          goto LAB_822bd72c;
        }
      }
      else {
        iVar23 = *(int *)(iVar31 + 0x38);
LAB_822bd72c:
        *(int *)(iVar26 + 0x30) = iVar23;
      }
      iVar31 = iVar26;
      iVar23 = *(int *)(iVar26 + 4);
    }
    lVar32 = lVar32 + -1;
    puVar27 = puVar27 + 0xc;
    piVar28 = piVar28 + 3;
    if (lVar32 == 0) {
      *(undefined4 *)(iVar4 + 0x4cc) = 1;
      *(undefined4 *)(iVar4 + 0x4d0) = 1;
      func_0x8279d358(uVar5);
      FUN_82efc920();
      return;
    }
  } while( true );
code_r0x822bd1a8:
  iVar30 = iVar30 + 1;
  if (9 < iVar30) goto LAB_822bd3dc;
  goto LAB_822bd190;
}

