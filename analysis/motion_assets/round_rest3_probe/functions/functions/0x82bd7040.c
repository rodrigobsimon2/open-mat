// rea decompile_all
// name: FUN_82bd7040
// address: 0x82bd7040
// body: available
// range: 0x82bd7040-0x82bd7eb3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82bd7470 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82bd7e4c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82bd7eb0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: ram */

void FUN_82bd7040(void)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ulonglong uVar4;
  int iVar10;
  uint *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  longlong lVar17;
  int *piVar18;
  undefined2 uVar21;
  longlong lVar19;
  longlong lVar20;
  short sVar22;
  double dVar23;
  short local_c0;
  
  piVar5 = (int *)FUN_82efc8d0();
  piVar18 = DAT_8344ad8c;
  if (((DAT_83574900 == 0xd) && (DAT_8344ad8c != (int *)0x0)) &&
     ((DAT_8344ad8c[0xc] != 0 || (DAT_8344ad8c[0xd] != 0)))) {
    if (DAT_8344ad8c[0xd] != 0) {
      iVar7 = DAT_83574a08[0x60];
      iVar6 = func_0x822c2840(DAT_83574a08[0x5f]);
      if (((iVar6 != 0) && (*(short *)(iVar6 + 2) == 0xe)) ||
         ((iVar7 = func_0x822c2840(iVar7), iVar7 != 0 && (*(short *)(iVar7 + 2) == 0xe)))) {
        piVar18[0xd] = 0;
      }
    }
    iVar7 = func_0x8279f778(0);
    iVar6 = func_0x8279f778(1);
    iVar8 = func_0x8279f778(2);
    iVar9 = func_0x8279f778(3);
    if (((((*(uint *)(iVar7 + 0xc) & 0x200) != 0) || ((*(uint *)(iVar6 + 0xc) & 0x200) != 0)) ||
        ((*(uint *)(iVar8 + 0xc) & 0x200) != 0)) ||
       (((*(uint *)(iVar9 + 0xc) & 0x200) != 0 || (piVar18[0xd] != 0)))) {
      piVar18[0xd] = 0;
      func_0x82bc9310(piVar18,0x41303200);
      func_0x82b43c78(DAT_83574a08 + 0xd4);
      piVar18[7] = 1;
      func_0x82b43c78(DAT_83574a08 + 0x75a);
      piVar18[8] = 1;
      piVar18[9] = 1;
      piVar18[10] = 1;
    }
  }
  if (((piVar5[0xa0e] == -2) && (DAT_8335d4a0 != 0)) && (*(int *)(DAT_8335d4a0 + 0x50) == 0)) {
    uVar1 = *(uint *)(*(int *)(DAT_8335d4a0 + 0x1c) + 0x1c);
    piVar5[0xa0e] = uVar1;
    if (DAT_8344ad8c != (int *)0x0) {
      if (uVar1 == 1) {
        lVar17 = 100;
LAB_82bd721c:
        func_0x82bc8d48(DAT_8344ad8c,0,0x67,1,lVar17);
      }
      else if ((1 < (int)uVar1) && ((int)uVar1 < 5)) {
        lVar17 = (ulonglong)uVar1 * 100 + -100;
        goto LAB_82bd721c;
      }
      if ((DAT_83574a00 == 0) || (iVar7 = func_0x82ee8ca8(), iVar7 == 0)) {
        piVar5[0xa0c] = 0;
        *(undefined2 *)(piVar5 + 0xa0b) = 0x3e8a;
      }
      else {
        if ((DAT_83574902 == '\x01') || (uVar15 = 0, DAT_83574902 == '\x02')) {
          uVar15 = 1;
        }
        func_0x82ee8b88(DAT_83574a00,0x3e8a,0x1b,uVar15);
      }
    }
  }
  if (piVar5[0xa11] != 0) {
    piVar5[0xa11] = 0;
    if (DAT_8344adb8 != 0) {
      *(undefined4 *)(DAT_8344adb8 + 4) = 0;
    }
    iVar7 = DAT_8344a260;
    uVar1 = *(uint *)(DAT_83577434 + 0x140f0);
    lVar17 = func_0x830f3ab0(DAT_8344a260);
    lVar17 = lVar17 - (ulonglong)uVar1;
    if (iVar7 != 0) {
      iVar7 = func_0x82941af8(iVar7,-(ulonglong)(lVar17 != 0) & (ulonglong)uVar1,-lVar17);
      if (DAT_8344ad8c != (int *)0x0) {
        func_0x82bc8d48(DAT_8344ad8c,0,0x67,*(undefined4 *)(iVar7 + 4),*(undefined4 *)(iVar7 + 8));
      }
      uVar21 = 0x7534;
      if (*(int *)(iVar7 + 0x20) == -1) {
        uVar21 = 0x7536;
      }
      if ((DAT_83574a00 == 0) || (iVar7 = func_0x82ee8ca8(), iVar7 == 0)) {
        *(undefined2 *)(piVar5 + 0xa0b) = uVar21;
        piVar5[0xa0c] = 0;
      }
      else {
        piVar5[0xa10] = 1;
        if ((DAT_83574902 == '\x01') || (uVar15 = 0, DAT_83574902 == '\x02')) {
          uVar15 = 1;
        }
        func_0x82ee8b88(DAT_83574a00,uVar21,0x1b,uVar15);
      }
    }
  }
  iVar7 = DAT_83532800;
  piVar18 = DAT_8344ad8c;
  if (piVar5[0x908] != 0) {
    iVar7 = func_0x82b7b2c0(DAT_83574a08);
    if (((iVar7 != 0) && (piVar5[0x908] = 0, DAT_8344ad8c != (int *)0x0)) && (*DAT_8344ad8c != 0)) {
      if (DAT_83574a08 != (int *)0x0) {
        DAT_83574a08[0xe99] = 1;
        (**(code **)(*DAT_83574a08 + 0x58))(DAT_83574a08,0,5,0x1f5,0xffffffffffffffff);
        DAT_83574a08[0xea0] = 0;
      }
      DAT_83541eac = 0;
      DAT_83541ebc = 5;
      DAT_83541eba = 0x1f5;
      DAT_83541ec2 = 0;
      func_0x82b494b8(DAT_83574a08,1,0xffffffffffffffff,0xffffffffffffffff,0,0,0x1f5,0);
      if (DAT_834458f8 != 0) {
        func_0x829f93f0(DAT_834458f8,0xffffffffe32891ad);
        FUN_82efc920();
        return;
      }
    }
    goto LAB_82bd7ea4;
  }
  if ((piVar5[0xa12] != 0) && (DAT_8344ad8c != (int *)0x0)) {
    piVar5[0xa12] = 0;
    func_0x82bc8d48(piVar18,piVar5[0xa13],piVar5[0xa14],piVar5[0xa15],piVar5[0xa16]);
  }
  sVar22 = *(short *)(piVar5 + 0xa0b);
  if (sVar22 != 0) {
    if (sVar22 == 0x3e84) {
      piVar5[0xa10] = 1;
    }
    else if (sVar22 == 0x3e85) {
      piVar5[0xa10] = 2;
    }
    else {
      piVar5[0xa10] = 0;
    }
    if ((DAT_83574902 == '\x01') || (uVar15 = 0, DAT_83574902 == '\x02')) {
      uVar15 = 1;
    }
    func_0x82ee8b88(DAT_83574a00,sVar22,0x1b,uVar15);
    *(undefined2 *)(piVar5 + 0xa0b) = 0;
  }
  if ((((DAT_83574a00 != 0) && (iVar6 = func_0x82ee8ca8(), iVar6 != 0)) &&
      (*(int *)(iVar7 + 0x3b60) == -1)) && (piVar5[0xa0c] != 0)) {
    piVar18 = (int *)DAT_83574a08[0xea9];
    uVar4 = (**(code **)(*piVar18 + 4))(piVar18);
    if ((int)uVar4 == -1) {
      uVar4 = (ulonglong)*(uint *)(DAT_83574a08[0x5f] + 0x674);
    }
    func_0x82b46e00(DAT_83574a08,uVar4,0);
    (**(code **)(*piVar18 + 8))(piVar18,uVar4,0xffffffffffffffff);
    piVar5[0xa0c] = 0;
  }
  if (piVar5[0x55] != 0) {
    piVar5[0x55] = 0;
  }
  if (iVar7 != 0) {
    func_0x82ce3f58(iVar7 + 0x3b60);
    func_0x828d5820(iVar7 + 0x3df0,0);
  }
  if (piVar5[0xa0c] == 0) {
    iVar6 = 0;
    iVar8 = 0;
    do {
      *piVar5 = iVar6;
      func_0x82df1f28((int)piVar5 + iVar8 + 400);
      iVar8 = iVar8 + 0x228;
      iVar6 = iVar6 + 1;
    } while (iVar8 < 0x2280);
  }
  *piVar5 = -1;
  if (*(int *)(iVar7 + 0x447c) != 0) {
    if (*(int *)(iVar7 + 0x3b60) == 1) {
      if (piVar5[0xa0d] != 0) {
        *(undefined4 *)(iVar7 + 0x3db8) = 1;
      }
    }
    else if (*(int *)(iVar7 + 0x3b60) == 2) {
      if (piVar5[0xa10] != 0) {
        lVar17 = 0;
        iVar6 = 0x17c;
        do {
          if (((-1 < (int)lVar17) && ((int)lVar17 < 10)) &&
             (*(int *)(iVar6 + (int)DAT_83574a08) != 0)) {
            func_0x82df7c48(*(int *)(iVar6 + (int)DAT_83574a08),0,lVar17,0,0);
          }
          iVar6 = iVar6 + 4;
          lVar17 = lVar17 + 1;
        } while (iVar6 < 0x184);
      }
      iVar6 = *(int *)(iVar7 + 0x447c);
      piVar18 = piVar5;
      if (iVar6 == -1) {
LAB_82bd76c4:
        func_0x82df1bf8(piVar18 + 100);
      }
      else if (-2 < iVar6) {
        piVar18 = piVar5 + iVar6 * 0x8a;
        goto LAB_82bd76c4;
      }
      func_0x82bd6b20(piVar5);
      *(undefined4 *)(iVar7 + 0x447c) = 0;
      if (piVar5[0xa0d] != 0) {
        piVar5[0xa0d] = 0;
        *(undefined2 *)(piVar5 + 0xa0b) = 0x3e83;
        if ((DAT_83574a00 == 0) || (iVar6 = func_0x82ee8ca8(), iVar6 == 0)) {
          piVar5[0xa0c] = 0;
        }
        else {
          if ((DAT_83574902 == '\x01') || (uVar15 = 0, DAT_83574902 == '\x02')) {
            uVar15 = 1;
          }
          func_0x82ee8b88(DAT_83574a00,0x3e83,0x1b,uVar15);
          piVar5[0xa0c] = 1;
        }
      }
    }
    if ((*(int *)(iVar7 + 0x3b60) == 0) && (piVar5[0xa0d] != 0)) {
      piVar5[0xa0d] = 0;
      *(undefined2 *)(piVar5 + 0xa0b) = 0x3e83;
      if ((DAT_83574a00 == 0) || (iVar6 = func_0x82ee8ca8(), iVar6 == 0)) {
        piVar5[0xa0c] = 0;
      }
      else {
        if ((DAT_83574902 == '\x01') || (uVar15 = 0, DAT_83574902 == '\x02')) {
          uVar15 = 1;
        }
        func_0x82ee8b88(DAT_83574a00,0x3e83,0x1b,uVar15);
        piVar5[0xa0c] = 1;
      }
    }
  }
  local_c0 = 0;
  if (DAT_8335d4a0 != 0) {
    local_c0 = 7;
  }
  lVar17 = 0;
  piVar18 = piVar5 + 0x73;
  dVar23 = 0.0;
  uVar15 = 0x403e000000000000;
  do {
    if (*piVar18 == 0) {
      if (dVar23 < (double)(float)piVar18[-1]) {
        piVar5[0x55] = 1;
      }
    }
    else {
      *piVar18 = 0;
      piVar18[-3] = 0;
      piVar5[0xa0a] = -1;
      piVar3 = DAT_8344ad8c;
      iVar14 = DAT_8344a260;
      iVar6 = piVar18[4];
      iVar8 = piVar18[-7];
      iVar9 = piVar18[-8];
      if (DAT_83574900 == 0xf) {
        if (DAT_83574a08 != (int *)0x0) {
          DAT_83574a08[0xe99] = 1;
          (**(code **)(*DAT_83574a08 + 0x58))(DAT_83574a08,0,5,0x1f5,0xffffffffffffffff);
          DAT_83574a08[0xea0] = 0;
        }
        DAT_83541eac = 0;
        DAT_83541ebc = 5;
        DAT_83541eba = 0x1f5;
        DAT_83541ec2 = 0;
        func_0x82b494b8(DAT_83574a08,1,0xffffffffffffffff,0xffffffffffffffff,0,0,0x1f5,0);
        FUN_82efc920();
        return;
      }
      if (*(short *)(piVar5 + 0xa0b) == 0) {
        uVar4 = 0xffffffffffffffff;
        if (DAT_8344a260 != 0) {
          lVar19 = 0;
          iVar10 = func_0x830f3ab0(DAT_8344a260);
          if (0 < iVar10) {
            do {
              puVar11 = (uint *)func_0x82941af8(iVar14,lVar19);
              if ((puVar11[1] == piVar3[4]) && (puVar11[2] == piVar3[5])) {
                uVar4 = (ulonglong)*puVar11;
                if (((0 < (int)puVar11[8]) &&
                    (((iVar14 = func_0x82941af8(iVar14,(ulonglong)puVar11[8] - 1), iVar14 != 0 &&
                      (-1 < *(int *)(iVar14 + 4))) && (-1 < *(int *)(iVar14 + 8))))) &&
                   (iVar14 = func_0x82bc8d48(piVar3,0,0x67), iVar14 != -1)) {
                  piVar18[1] = 1;
                  if ((DAT_8344adb8 == 0) || (*(int *)(DAT_8344adb8 + 0xc) == 0)) {
                    sVar22 = local_c0 + 0x3e85;
                  }
                  else {
                    sVar22 = 0x7535;
                  }
                  if ((DAT_83574a00 == 0) || (iVar14 = func_0x82ee8ca8(), iVar14 == 0)) {
                    *(short *)(piVar5 + 0xa0b) = sVar22;
                    piVar5[0xa0c] = 0;
                  }
                  else {
                    piVar5[0xa10] = 2;
                    if ((DAT_83574902 == '\x01') || (uVar16 = 0, DAT_83574902 == '\x02')) {
                      uVar16 = 1;
                    }
                    func_0x82ee8b88(DAT_83574a00,sVar22,0x1b,uVar16);
                  }
                  goto LAB_82bd7cb0;
                }
                break;
              }
              lVar19 = lVar19 + 1;
              iVar10 = func_0x830f3ab0(iVar14);
            } while ((int)lVar19 < iVar10);
          }
        }
        piVar3 = DAT_8344ad8c;
        if ((DAT_8344ad8c == (int *)0x0) || (iVar14 = *DAT_8344ad8c, iVar14 == 0))
        goto LAB_82bd7ea4;
        iVar12 = func_0x82bc8e98(DAT_8344ad8c);
        iVar10 = 0;
        if ((DAT_8344adb8 != 0) && (iVar10 = *(int *)(DAT_8344adb8 + 0xc), iVar10 != 0)) {
          func_0x82ca7b10(DAT_83577434 + 0x13e04,piVar3[4],piVar3[5],uVar4);
        }
        iVar2 = DAT_8344a260;
        lVar19 = 0;
        if (DAT_8344a260 != 0) {
          lVar20 = 0;
          iVar13 = func_0x830f3ab0(DAT_8344a260);
          if (0 < iVar13) {
            do {
              iVar13 = func_0x82941af8(iVar2,lVar20);
              if (*(int *)(iVar13 + 0x20) < 1) {
                lVar19 = lVar19 + 1;
              }
              if ((*(int *)(iVar13 + 4) == piVar3[4]) && (*(int *)(iVar13 + 8) == piVar3[5])) {
                func_0x82b43b28(DAT_8344ac4c,7,lVar19);
                break;
              }
              lVar20 = lVar20 + 1;
              iVar13 = func_0x830f3ab0(iVar2);
            } while ((int)lVar20 < iVar13);
          }
        }
        if ((iVar12 == 0) && (iVar12 = func_0x82bc8e98(piVar3), iVar12 != 0)) {
          piVar5[0x908] = 1;
        }
        else {
          if (iVar10 == 0) {
            if (*(int *)(iVar7 + 0x3b60) == -1) {
              *(undefined4 *)(iVar14 + 0x2840) = 0;
              *(undefined4 *)(DAT_83532800 + 0x3db8) = 1;
              if (DAT_8357493c != 0x3ee) {
                *(undefined4 *)(iVar14 + 0x2834) = 1;
              }
              func_0x82ce2f60(uVar15,uVar15,uVar15,iVar7 + 0x3b60);
              *(undefined4 *)(iVar7 + 0x447c) = 0xfffffffe;
              iVar14 = DAT_83574a08[0x5f];
              *(undefined4 *)(iVar14 + 0x3d08) = 0;
              *(undefined4 *)(iVar14 + 0x3d18) = 0;
              *(undefined4 *)(iVar14 + 0x3d10) = 0xffffffff;
              iVar14 = DAT_83574a08[0x60];
              *(undefined4 *)(iVar14 + 0x3d08) = 0;
              *(undefined4 *)(iVar14 + 0x3d10) = 0xffffffff;
              *(undefined4 *)(iVar14 + 0x3d18) = 0;
            }
            else {
              *(undefined4 *)(DAT_83574a08[0xf7e] * 0x228 + iVar14 + 0x1d0) = 1;
              *(undefined4 *)(iVar14 + 0x2840) = 0;
              if (DAT_8357493c != 0x3ee) {
                *(undefined4 *)(iVar14 + 0x2834) = 1;
              }
              if ((DAT_83574a00 == 0) || (iVar12 = func_0x82ee8ca8(), iVar12 == 0)) {
                *(undefined2 *)(iVar14 + 0x282c) = 0x3e83;
              }
              else {
                if ((DAT_83574902 == '\x01') || (uVar16 = 0, DAT_83574902 == '\x02')) {
                  uVar16 = 1;
                }
                func_0x82ee8b88(DAT_83574a00,0x3e83,0x1b,uVar16);
              }
            }
          }
          else if (*(int *)(iVar7 + 0x3b60) == -1) {
            *(undefined2 *)(piVar5 + 0xa0b) = 0x3e82;
            if ((DAT_83574902 == '\x01') || (uVar16 = 0, DAT_83574902 == '\x02')) {
              uVar16 = 1;
            }
            func_0x82ee8b88(DAT_83574a00,0x3e82,0x1b,uVar16);
            piVar5[0xa0c] = 1;
            *(undefined4 *)(iVar14 + 0x2840) = 0;
            *(undefined4 *)(DAT_83532800 + 0x3db8) = 1;
            iVar14 = DAT_83574a08[0x5f];
            *(undefined4 *)(iVar14 + 0x3d08) = 0;
            *(undefined4 *)(iVar14 + 0x3d10) = 0xffffffff;
            *(undefined4 *)(iVar14 + 0x3d18) = 0;
            iVar14 = DAT_83574a08[0x60];
            *(undefined4 *)(iVar14 + 0x3d08) = 0;
            *(undefined4 *)(iVar14 + 0x3d10) = 0xffffffff;
            *(undefined4 *)(iVar14 + 0x3d18) = 0;
          }
          if ((piVar5[0x908] == 0) && (iVar10 == 0)) {
            func_0x82bc8df0(piVar3,0xffffffffffffffff,0xffffffffffffffff,0xffffffffffffffff,
                            0xffffffffffffffff,1);
          }
        }
      }
LAB_82bd7cb0:
      if (((iVar9 != -1) && (iVar8 != -1)) && ((int)lVar17 == piVar5[6])) {
        if (piVar5[5] < 0x40) {
          (piVar5 + 1)[piVar5[5] + 0xb] = iVar6;
        }
        if ((piVar5[0x4c] != 0) || (piVar5[0xb] < 0x32)) {
          piVar5[5] = piVar5[5] + 1;
          func_0x82bd6980(piVar5,lVar17,iVar9,iVar8);
          piVar5[0x904] = iVar6;
          goto LAB_82bd7d60;
        }
        piVar5[1] = iVar9;
        piVar5[2] = iVar8;
        piVar5[0x4f] = 1;
      }
      piVar5[0x904] = iVar6;
    }
LAB_82bd7d60:
    lVar17 = lVar17 + 1;
    piVar18 = piVar18 + 0x8a;
  } while ((int)lVar17 < 0x10);
  iVar7 = DAT_83574a08[0x5f];
  if ((iVar7 != 0) && (DAT_8344adbc != 0)) {
    if (*(int *)(*(int *)(iVar7 + 0x6ee4) + 0x334) == 3) {
      uVar15 = func_0x82b9c7e8(iVar7,*(int *)(iVar7 + 0x6ee4) + 0x330);
      iVar6 = func_0x82b97330(iVar7,uVar15);
    }
    else {
      uVar15 = func_0x82b994e8();
      iVar6 = func_0x82b99578(iVar7,uVar15);
    }
    if (((iVar6 == 0) || (*(short *)(iVar6 + 2) != 0xe)) ||
       (iVar6 = func_0x82ba0000(iVar7), iVar6 != 0)) {
      func_0x82df8598(*(undefined4 *)(iVar7 + 0x39f4),0,0,0x15,0);
      DAT_8344adbc = 0;
    }
  }
LAB_82bd7ea4:
  FUN_82efc920();
  return;
}

