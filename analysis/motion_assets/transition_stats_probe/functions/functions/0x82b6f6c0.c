// rea decompile_all
// name: FUN_82b6f6c0
// address: 0x82b6f6c0
// body: available
// range: 0x82b6f6c0-0x82b6fb77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f00c8933f4a00bf039576b61e6423535bd41d90e8e538f889efbd09a8eb1aaee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b6fb74 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/transition_stats_probe/seeds.tsv (sha256 b54bd36194a38a6debfbb03e481d5f5cd5795d4b17806a6f268cce3e9f5578e6: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b6f6c0(void)

{
  short sVar1;
  uint uVar2;
  bool bVar3;
  int iVar5;
  undefined2 uVar8;
  undefined8 uVar4;
  int iVar6;
  int iVar7;
  undefined4 *puVar9;
  int *piVar10;
  undefined4 *puVar11;
  int *piVar12;
  longlong lVar13;
  int iVar14;
  int *piVar15;
  longlong lVar16;
  double dVar17;
  double dVar18;
  undefined8 uVar19;
  undefined4 uStack_f0;
  int iStack_e0;
  int iStack_dc;
  
  iVar5 = FUN_82efc8e0();
  piVar12 = (int *)(iVar5 + 0x58);
  lVar13 = 2;
  iVar6 = iRam83574a08;
  piVar15 = piVar12;
  do {
    if (((iVar6 == 0) || (iVar14 = piVar15[-0x12], iVar14 < 0)) || (9 < iVar14)) {
      iVar14 = 0;
    }
    else {
      iVar14 = *(int *)((iVar14 + 0x5f) * 4 + iVar6);
    }
    if (iVar14 != 0) {
      piVar15[1] = *piVar15;
      if ((*(int *)(iVar14 + 0x2c94) != 0) || (iVar6 = 0, *(int *)(iVar14 + 0x2c98) != 0)) {
        iVar6 = 1;
      }
      *piVar15 = iVar6;
      iVar6 = iRam83574a08;
      if (*(int *)(iVar14 + 0x5528) != 0) {
        uStack_f0 = 0;
        uVar8 = func_0x82c5d3e8(iVar14);
        func_0x82edb008(uRam83576fe8,&uStack_f0,uVar8,iVar14,0);
        iVar6 = iRam83574a08;
        if (((piVar15[9] ^ uStack_f0) & 0xffffff00) != 0) {
          piVar10 = piVar15 + 0xc;
          lVar16 = 3;
          do {
            *(undefined1 *)piVar10 = *(undefined1 *)(piVar10 + -1);
            *(undefined1 *)((int)piVar10 + 1) = *(undefined1 *)((int)piVar10 + -3);
            *(undefined1 *)((int)piVar10 + 2) = *(undefined1 *)((int)piVar10 + -2);
            *(undefined1 *)((int)piVar10 + 3) = *(undefined1 *)((int)piVar10 + -1);
            piVar10 = piVar10 + -1;
            lVar16 = lVar16 + -1;
          } while (lVar16 != 0);
          *(undefined1 *)(piVar15 + 9) = uStack_f0._0_1_;
          *(undefined1 *)((int)piVar15 + 0x25) = uStack_f0._1_1_;
          *(undefined1 *)((int)piVar15 + 0x26) = uStack_f0._2_1_;
          *(undefined1 *)((int)piVar15 + 0x27) = (undefined1)uStack_f0;
          piVar15[0xd] = 1;
          iVar6 = iRam83574a08;
        }
      }
    }
    lVar13 = lVar13 + -1;
    piVar15 = piVar15 + 0x22;
  } while (lVar13 != 0);
  lVar13 = 0;
  dVar18 = 0.5;
  uVar19 = 0x3ff0000000000000;
  do {
    if (((iVar6 == 0) || (iVar14 = piVar12[-0x12], iVar14 < 0)) || (9 < iVar14)) {
      iVar14 = 0;
    }
    else {
      iVar14 = *(int *)((iVar14 + 0x5f) * 4 + iVar6);
    }
    if (iVar14 != 0) {
      if ((piVar12[1] != *piVar12) && (*piVar12 != 0)) {
        func_0x82b6edb8(uVar19,iVar5,(int)lVar13 == 0,2);
      }
      piVar15 = piVar12 + -0x11;
      lVar16 = 0x11;
      do {
        iVar6 = *piVar15;
        if (iVar6 != -1) {
          if (iVar6 == 0x10) {
            uVar2 = *(uint *)(iVar14 + 0x6ee4);
          }
          else {
            uVar2 = *(uint *)((iVar6 + 0x1bbb) * 4 + iVar14);
          }
          if ((ulonglong)uVar2 != 0) {
            FUN_82efcac0(&iStack_e0,(ulonglong)uVar2 + 0x330,0x50);
            if (iStack_dc == 1) {
              if ((uRam8335645c & 1) == 0) {
                iRam83356458 = -1;
                uRam8335645c = uRam8335645c | 1;
              }
              bVar3 = iRam83356458 == iStack_e0;
            }
            else if (iStack_dc == 2) {
              bVar3 = iStack_e0 == -1;
            }
            else if (iStack_dc == 3) {
              bVar3 = iStack_e0 == 0;
            }
            else {
              bVar3 = true;
            }
            if (!bVar3) {
              if (iStack_dc == 3) {
                uVar4 = func_0x82b9c7e8(iVar14,&iStack_e0);
                iVar6 = func_0x82b97330(iVar14,uVar4);
              }
              else {
                uVar4 = func_0x82b994e8();
                iVar6 = func_0x82b99578(iVar14,uVar4);
              }
              if (iVar6 != 0) {
                iVar7 = func_0x82b6dfa8();
                if (iVar7 != 0) {
                  func_0x82b6edb8(uVar19,iVar5,lVar13,4);
                }
                if (((*(short *)(iVar6 + 4) == 3) && (*(short *)(iVar6 + 6) == 0x12)) &&
                   (*(int *)(iVar14 + 0x6c60) != -1)) {
                  func_0x82b6edb8(uVar19,iVar5,lVar13,7);
                }
                if (((*(short *)(iVar6 + 4) == 4) && (*(short *)(iVar6 + 6) != 0xc)) &&
                   (*(short *)(iVar6 + 8) != 0x16)) {
                  func_0x82b6edb8(uVar19,iVar5,lVar13,0xc);
                }
                sVar1 = *(short *)(iVar6 + 6);
                if ((((sVar1 == 0x192) || (sVar1 == 0x19e)) || (sVar1 == 0x19f)) &&
                   (*(int *)(iVar14 + 0x39cc) == 0)) {
                  func_0x82b6edb8(uVar19,iVar5,lVar13,8);
                }
                iVar6 = func_0x82c8be68(iVar14);
                if (*(int *)(iVar6 + 0x130) != 0) {
                  if (*(int *)(iVar6 + 300) == 1) {
                    if (piVar12[0xe] == 0) {
                      func_0x82b6edb8(uVar19,iVar5,lVar13,0xd);
                      piVar12[0xe] = 1;
                    }
                    iVar7 = func_0x82cf3490(iVar6);
                    if (((iVar7 != 0) && (dVar17 = (double)func_0x82cf3518(iVar6), dVar18 <= dVar17)
                        ) && (piVar12[0xf] == 0)) {
                      func_0x82b6edb8(uVar19,iVar5,lVar13,10);
                      piVar12[0xf] = 1;
                    }
                  }
                  else {
                    piVar12[0xe] = 0;
                    piVar12[0xf] = 0;
                  }
                }
              }
            }
          }
        }
        lVar16 = lVar16 + -1;
        piVar15 = piVar15 + 1;
        iVar6 = iRam83574a08;
      } while (lVar16 != 0);
    }
    lVar13 = lVar13 + 1;
    piVar12 = piVar12 + 0x22;
  } while ((int)lVar13 < 2);
  puVar9 = (undefined4 *)(iVar5 + 0x8c);
  lVar13 = 2;
  do {
    puVar11 = puVar9 + -0x1f;
    lVar16 = 0x11;
    do {
      puVar11 = puVar11 + 1;
      *puVar11 = 0xffffffff;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
    *puVar9 = 0;
    lVar13 = lVar13 + -1;
    puVar9 = puVar9 + 0x22;
  } while (lVar13 != 0);
  FUN_82efc930();
  return;
}

