// rea decompile_all
// name: FUN_82b7a428
// address: 0x82b7a428
// body: available
// range: 0x82b7a428-0x82b7ab9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c97e1aba3cbb9bc182d7d643536dda0225bc998f9c5fb49a9de91c362b9d3cb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b7a4dc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b7a6bc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b7a7d4 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b7a970 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b7ab98 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdms_probe/seeds.tsv (sha256 16592469dc2eb7dcaaa351b94cecc9fc36f71c912a03b37cb8824b0fd8a4ff4d: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7a428(void)

{
  undefined4 uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  int *piVar11;
  longlong lVar12;
  longlong lVar13;
  
  iVar3 = FUN_82efc8d0();
  iVar4 = iRam834458f8;
  if (*(int *)(iVar3 + 0x288) != 0) {
    if (*(int *)(iVar3 + 0x16c) == 0) {
      iVar4 = func_0x82b444a0(DAT_83574a08);
      if (((iVar4 == 0) && (-1 < *(int *)(iVar3 + 0x170))) &&
         (iVar4 = *(int *)(iVar3 + 0x170) * 4, *(int *)(iVar4 + iVar3) != 0)) {
        *(undefined4 *)(iVar4 + iVar3) = 0;
        uVar8 = 0;
        *(undefined4 *)(iVar3 + 0x16c) = 1;
        if (piRam8344ac8c[1] != 0) {
          iVar4 = 0;
          while (iVar6 = *piRam8344ac8c + iVar4,
                *(int *)(iVar3 + 0x170) + 1 != *(int *)(*piRam8344ac8c + iVar4)) {
            uVar8 = uVar8 + 1;
            iVar4 = iVar4 + 0x164;
            if ((uint)piRam8344ac8c[1] <= uVar8) {
              FUN_82efc920();
              return;
            }
          }
          *(undefined4 *)((*(int *)(iVar3 + 0x170) + 0x3c) * 4 + iVar3) =
               *(undefined4 *)(iVar6 + 0xc);
          *(undefined4 *)(iVar3 + 0x168) = 300;
          iVar4 = FUN_82b7a060(iVar3,0);
          if ((iVar4 < 0) || (9 < iVar4)) {
            iVar4 = 0;
          }
          else {
            iVar4 = DAT_83574a08[iVar4 + 0x5f];
          }
          func_0x82b46e00(DAT_83574a08,*(undefined4 *)(*(int *)(iVar4 + 0x426c) + 0x414),0);
          FUN_82efcac0(iVar3 + 0x17c,iVar6 + 0x14,0x20);
          FUN_82efcac0(iVar3 + 0x1fc,iVar6 + 0x34,0x20);
          *(undefined4 *)(iVar3 + 0x298) = 1;
          iVar4 = FUN_82b7a060(iVar3,0);
          if ((iVar4 < 0) || (9 < iVar4)) {
            iVar4 = 0;
          }
          else {
            iVar4 = DAT_83574a08[iVar4 + 0x5f];
          }
          iVar4 = func_0x82b48440(*(undefined4 *)(*(int *)(iVar4 + 0x426c) + 0x414));
          if (iVar4 != 0) {
            iVar4 = 0;
            lVar12 = -0x7cccc824;
            lVar13 = lVar12;
            while (iVar5 = func_0x827a0230(iVar6 + 0x14,lVar13), iVar5 != 0) {
              lVar13 = lVar13 + 8;
              iVar4 = iVar4 + 1;
              if (-0x7cccc7fd < (int)lVar13) goto LAB_82b7a62c;
            }
            puVar9 = (undefined1 *)(iVar3 + 0x17b);
            lVar13 = 10;
            puVar10 = (undefined1 *)(iVar4 * 10 + -0x7cccc859);
            do {
              puVar10 = puVar10 + 1;
              puVar9 = puVar9 + 1;
              *puVar9 = *puVar10;
              lVar13 = lVar13 + -1;
            } while (lVar13 != 0);
LAB_82b7a62c:
            iVar4 = 0;
            while (iVar5 = func_0x827a0230(iVar6 + 0x34,lVar12), iVar5 != 0) {
              lVar12 = lVar12 + 8;
              iVar4 = iVar4 + 1;
              if (-0x7cccc7fd < (int)lVar12) goto LAB_82b7a68c;
            }
            puVar9 = (undefined1 *)(iVar3 + 0x1fb);
            lVar13 = 10;
            puVar10 = (undefined1 *)(iVar4 * 10 + -0x7cccc859);
            do {
              puVar10 = puVar10 + 1;
              puVar9 = puVar9 + 1;
              *puVar9 = *puVar10;
              lVar13 = lVar13 + -1;
            } while (lVar13 != 0);
          }
LAB_82b7a68c:
          *(undefined4 *)(iVar3 + 0x27c) = *(undefined4 *)(iVar6 + 0x10);
          (**(code **)(*DAT_83574a08 + 0x60))
                    (DAT_83574a08,0x37,0xffffffffffffffff,0xffffffffffffffff,0);
          FUN_82efc920();
          return;
        }
      }
    }
    else if ((*(int *)(iVar3 + 0x290) < 1) && (iRam834458f8 != 0)) {
      iVar6 = FUN_82b7a060(iVar3,0);
      if ((iVar6 < 0) || (9 < iVar6)) {
        iVar6 = 0;
      }
      else {
        iVar6 = DAT_83574a08[iVar6 + 0x5f];
      }
      iVar6 = *(int *)(*(int *)(iVar6 + 0x426c) + 0x414);
      if (iVar6 == -1) {
        iVar6 = iRam8333a048;
      }
      *(int *)(*(int *)(iVar4 + 300) + 4) = iVar6;
      uVar1 = *(undefined4 *)(iVar4 + 300);
      DAT_83574a08[0xcb] = 1;
      if (((iRam83574a00 != 0) &&
          (iVar4 = func_0x82ee8d98(iRam83574a00,0xffffffffffffffff), iVar4 == 0)) &&
         (iVar4 = func_0x82913910(uVar1), iVar4 != 0)) {
        *(undefined4 *)(iVar3 + 0x290) = 0x32;
        func_0x82913ad8(uVar1);
        uVar8 = 0;
        if (piRam8344ac8c[1] != 0) {
          iVar6 = 0;
          iVar4 = *(int *)(iVar3 + 0x170) + 1;
          while (iVar5 = *piRam8344ac8c + iVar6,
                *(int *)(iVar3 + 0x170) + 1 != *(int *)(*piRam8344ac8c + iVar6)) {
            uVar8 = uVar8 + 1;
            iVar6 = iVar6 + 0x164;
            if ((uint)piRam8344ac8c[1] <= uVar8) {
              FUN_82efc920();
              return;
            }
          }
          if (*(int *)(*(int *)(iVar3 + 0x174) * 0x44 + iVar5 + 0x54) != 0) {
            iVar4 = *(int *)(iVar3 + 0x174) + 1;
            *(int *)(iVar3 + 0x174) = iVar4;
            FUN_82efcac0(iVar3 + 0x17c,iVar4 * 0x44 + iVar5 + 0x14,0x20);
            FUN_82efcac0(iVar3 + 0x1fc,*(int *)(iVar3 + 0x174) * 0x44 + iVar5 + 0x34,0x20);
            *(undefined4 *)(iVar3 + 0x298) = 1;
            iVar4 = FUN_82b7a060(iVar3,0);
            if ((iVar4 < 0) || (9 < iVar4)) {
              iVar4 = 0;
            }
            else {
              iVar4 = DAT_83574a08[iVar4 + 0x5f];
            }
            iVar4 = func_0x82b48440(*(undefined4 *)(*(int *)(iVar4 + 0x426c) + 0x414));
            if (iVar4 != 0) {
              iVar4 = 0;
              lVar12 = -0x7cccc824;
              lVar13 = lVar12;
              while (iVar6 = func_0x827a0230(iVar5 + 0x14,lVar13), iVar6 != 0) {
                lVar13 = lVar13 + 8;
                iVar4 = iVar4 + 1;
                if (-0x7cccc7fd < (int)lVar13) goto LAB_82b7a8f4;
              }
              puVar9 = (undefined1 *)(iVar3 + 0x17b);
              lVar13 = 10;
              puVar10 = (undefined1 *)(iVar4 * 10 + -0x7cccc859);
              do {
                puVar10 = puVar10 + 1;
                puVar9 = puVar9 + 1;
                *puVar9 = *puVar10;
                lVar13 = lVar13 + -1;
              } while (lVar13 != 0);
LAB_82b7a8f4:
              iVar4 = 0;
              while (iVar6 = func_0x827a0230(iVar5 + 0x34,lVar12), iVar6 != 0) {
                lVar12 = lVar12 + 8;
                iVar4 = iVar4 + 1;
                if (-0x7cccc7fd < (int)lVar12) goto LAB_82b7a958;
              }
              puVar9 = (undefined1 *)(iVar3 + 0x1fb);
              lVar13 = 10;
              puVar10 = (undefined1 *)(iVar4 * 10 + -0x7cccc859);
              do {
                puVar10 = puVar10 + 1;
                puVar9 = puVar9 + 1;
                *puVar9 = *puVar10;
                lVar13 = lVar13 + -1;
              } while (lVar13 != 0);
            }
LAB_82b7a958:
            *(undefined4 *)(iVar3 + 0x27c) =
                 *(undefined4 *)(*(int *)(iVar3 + 0x174) * 0x44 + iVar5 + 0x10);
            FUN_82efc920();
            return;
          }
          bVar2 = true;
          if (iVar4 < 0x1e) {
            piVar11 = (int *)(iVar4 * 4 + iVar3);
            do {
              if (*piVar11 != 0) {
                *piVar11 = 0;
                bVar2 = false;
                *(undefined4 *)(iVar3 + 0x16c) = 1;
                uVar8 = 0;
                if (piRam8344ac8c[1] != 0) {
                  iVar6 = 0;
                  do {
                    iVar5 = *piRam8344ac8c + iVar6;
                    if (iVar4 + 1 == *(int *)(*piRam8344ac8c + iVar6)) {
                      piVar11[0x3c] = *(int *)(iVar5 + 0xc);
                      *(undefined4 *)(iVar3 + 0x168) = 300;
                      FUN_82efcac0(iVar3 + 0x17c,iVar5 + 0x14,0x20);
                      FUN_82efcac0(iVar3 + 0x1fc,iVar5 + 0x34,0x20);
                      iVar6 = FUN_82b7a060(iVar3,0);
                      if ((iVar6 < 0) || (9 < iVar6)) {
                        iVar6 = 0;
                      }
                      else {
                        iVar6 = DAT_83574a08[iVar6 + 0x5f];
                      }
                      iVar6 = func_0x82b48440(*(undefined4 *)(*(int *)(iVar6 + 0x426c) + 0x414));
                      if (iVar6 == 0) goto LAB_82b7ab40;
                      iVar6 = 0;
                      lVar13 = -0x7cccc824;
                      goto LAB_82b7aa88;
                    }
                    uVar8 = uVar8 + 1;
                    iVar6 = iVar6 + 0x164;
                  } while (uVar8 < (uint)piRam8344ac8c[1]);
                }
              }
LAB_82b7ab4c:
              iVar4 = iVar4 + 1;
              piVar11 = piVar11 + 1;
            } while (iVar4 < 0x1e);
            if (!bVar2) goto LAB_82b7ab94;
          }
          *(undefined4 *)(iVar3 + 0x27c) = 0;
          *(undefined4 *)(iVar3 + 0x170) = 0xffffffff;
          func_0x82b6a658(DAT_83574a08,0x37,0,0);
          *(undefined4 *)(iVar3 + 0x16c) = 0;
          func_0x82b46e20(DAT_83574a08,0);
        }
      }
    }
  }
LAB_82b7ab94:
  FUN_82efc920();
  return;
LAB_82b7aa88:
  iVar7 = func_0x827a0230(iVar5 + 0x14,lVar13);
  if (iVar7 != 0) goto code_r0x82b7aa9c;
  puVar9 = (undefined1 *)(iVar3 + 0x17b);
  lVar13 = 10;
  puVar10 = (undefined1 *)(iVar6 * 10 + -0x7cccc859);
  do {
    puVar10 = puVar10 + 1;
    puVar9 = puVar9 + 1;
    *puVar9 = *puVar10;
    lVar13 = lVar13 + -1;
  } while (lVar13 != 0);
LAB_82b7aae0:
  iVar6 = 0;
  lVar13 = -0x7cccc824;
  while (iVar7 = func_0x827a0230(iVar5 + 0x34,lVar13), iVar7 != 0) {
    lVar13 = lVar13 + 8;
    iVar6 = iVar6 + 1;
    if (-0x7cccc7fd < (int)lVar13) goto LAB_82b7ab40;
  }
  puVar9 = (undefined1 *)(iVar3 + 0x1fb);
  lVar13 = 10;
  puVar10 = (undefined1 *)(iVar6 * 10 + -0x7cccc859);
  do {
    puVar10 = puVar10 + 1;
    puVar9 = puVar9 + 1;
    *puVar9 = *puVar10;
    lVar13 = lVar13 + -1;
  } while (lVar13 != 0);
LAB_82b7ab40:
  *(int *)(iVar3 + 0x27c) = *(int *)(iVar5 + 0x10) + 2;
  goto LAB_82b7ab4c;
code_r0x82b7aa9c:
  lVar13 = lVar13 + 8;
  iVar6 = iVar6 + 1;
  if (-0x7cccc7fd < (int)lVar13) goto LAB_82b7aae0;
  goto LAB_82b7aa88;
}

