// rea decompile_all
// name: FUN_83128d70
// address: 0x83128d70
// body: available
// range: 0x83128d70-0x831296f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 21a0dd0f6d7ec10e9c25d85673df10625779410bb862ec5e7dd15ed52678838a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x831296f0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/command_probe/seeds.tsv (sha256 99725935852a0fad2251f924db61ffe89653eea32474037669ad1b602bf17304: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_83128d70(undefined8 param_1,int *param_2)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  int iVar10;
  undefined8 uVar8;
  undefined8 uVar9;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int *piVar15;
  undefined4 uVar16;
  char *pcVar17;
  uint uVar18;
  undefined1 *puVar19;
  int iVar21;
  undefined1 *puVar22;
  ulonglong uVar20;
  int iVar23;
  int iVar24;
  int iVar25;
  char *pcVar26;
  longlong lVar27;
  char acStack_c0 [3];
  char local_bd;
  undefined1 uStack_b9;
  char local_b8 [8];
  undefined1 auStack_b0 [8];
  undefined1 auStack_a8 [8];
  char acStack_a0 [160];
  
  iVar10 = FUN_82efc8d0();
  iVar4 = *param_2;
  pcVar5 = (char *)param_2[5];
  iVar11 = param_2[2];
  iVar6 = param_2[6];
  iVar7 = param_2[3];
  if (DAT_83577bb4 == 0) goto LAB_831296ec;
  if ((iVar4 < 0) || (9 < iVar4)) {
    iVar21 = 0;
  }
  else {
    iVar21 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar25 = param_2[1] * 0x20 + *(int *)(iVar21 + 0x7248);
  iVar24 = iVar25 + 4;
  iVar21 = *(int *)(iVar25 + 0x20);
  uVar8 = FUN_82ef8dd0(DAT_83577bb4,iVar24);
  uVar9 = FUN_82ef8e20(DAT_83577bb4,iVar24);
  if (iVar21 == 0) goto LAB_831296ec;
  *(int *)(iVar10 + 0x3f90) = iVar11;
  iVar23 = (int)uVar8;
  *(int *)(iVar10 + 0x3f84) = iVar23;
  *(int *)(iVar10 + 0x3f88) = (int)uVar9;
  *(int *)(iVar10 + 0x3fac) = param_2[4];
  FUN_82ef11a8(local_b8,iVar25 + 0x14);
  iVar11 = func_0x82ef8b68(DAT_83577bb4,iVar24);
  if (*(char *)(iVar11 + 7) == '6') {
    iVar12 = FUN_82ef11a8(auStack_b0,iVar11 + 6);
    puVar19 = &uStack_b9;
    puVar22 = (undefined1 *)(iVar12 + -1);
    lVar27 = 6;
    do {
      puVar22 = puVar22 + 1;
      puVar19 = puVar19 + 1;
      *puVar19 = *puVar22;
      lVar27 = lVar27 + -1;
    } while (lVar27 != 0);
  }
  FUN_82ef11a8(auStack_a8,iVar11 + 6);
  *(int *)(iVar10 + 0x3f8c) = iVar11;
  if ((local_b8[0] < '0') || ('9' < local_b8[0])) {
    if ((local_b8[0] < 'A') || (iVar12 = local_b8[0] + -0x37, 'Z' < local_b8[0])) {
      iVar12 = 0;
    }
  }
  else {
    iVar12 = local_b8[0] + -0x30;
  }
  pcVar17 = pcVar5;
  if (iVar12 == 0xd) {
    pcVar26 = "A01";
    iVar13 = func_0x827a0308(pcVar5,0xffffffff82160930,3);
    if (iVar13 == 0) {
      pcVar26 = "A00";
    }
    else {
      iVar13 = func_0x827a0308(pcVar5,0xffffffff821049a8,3);
      if ((iVar13 != 0) &&
         (iVar13 = func_0x827a0308(pcVar5,0xffffffff821049ac,3), pcVar26 = "A02", iVar13 != 0))
      goto LAB_83128f88;
    }
    func_0x8279fe68(acStack_a0,8,pcVar5);
    pcVar17 = pcVar26;
    do {
      cVar2 = *pcVar17;
      pcVar17 = pcVar17 + 1;
    } while (cVar2 != '\0');
    func_0x8279ff18(acStack_a0,8,pcVar26,pcVar17 + (-1 - (int)pcVar26));
    pcVar17 = acStack_a0;
  }
LAB_83128f88:
  pcVar26 = (char *)(iVar10 + 0x3f74);
  func_0x827a4848(pcVar26,0x30,6);
  func_0x827a4848(iVar10 + 0x3f7a,0x30,6);
  iVar13 = iVar10 + 0x10;
  *(int *)(iVar10 + 0x28) = iVar4;
  if (*(int *)(iVar21 + 8) == 1) {
    iVar14 = func_0x831263f0(iVar13);
    *(uint *)((*(int *)(iVar14 + 0x664) + 0x22) * 4 + iVar10) =
         (uint)((*(uint *)(iVar21 + 0x94) & 0x700) != 0);
  }
  else if (*(int *)(iVar21 + 8) == 2) {
    iVar14 = func_0x831263f0(iVar13);
    *(uint *)((*(int *)(iVar14 + 0x664) + 0x22) * 4 + iVar10) =
         (uint)((*(uint *)(iVar21 + 0x60) & 0xe) != 0);
  }
  else {
    iVar14 = func_0x831263f0(iVar13);
    *(undefined4 *)((*(int *)(iVar14 + 0x664) + 0x22) * 4 + iVar10) = 0;
  }
  bVar1 = false;
  uVar18 = 0;
  do {
    if (5 < uVar18) break;
    cVar2 = local_b8[uVar18];
    if ((cVar2 != '\0') && (pcVar26[uVar18] = cVar2, cVar2 != '0')) {
      bVar1 = true;
    }
    uVar18 = uVar18 + 1;
  } while ((int)uVar18 < 6);
  if (!bVar1) {
    uVar18 = 0;
    do {
      if (5 < uVar18) break;
      cVar2 = *(char *)(iVar11 + 6 + uVar18);
      if (cVar2 != '\0') {
        pcVar26[uVar18] = cVar2;
      }
      uVar18 = uVar18 + 1;
    } while ((int)uVar18 < 6);
  }
  iVar11 = func_0x83127250(iVar10,pcVar5,iVar6,pcVar26,uVar8,uVar9,iVar25 + 0xc);
  *(int *)(iVar10 + 0x3f80) = iVar11;
  if (iVar11 == 0xd) {
    iVar11 = func_0x83125d08(iVar10,pcVar26);
    *(int *)(iVar10 + 0x3f70) = iVar11;
    if (iVar11 < 0) {
      if (iVar11 < 10) goto LAB_83129628;
    }
    else if (iVar11 < 10) {
      *(int *)(iVar10 + 0x30) = iVar7;
      cVar2 = pcVar5[2];
      if (((cVar2 == '5') || (cVar2 == '6')) || (cVar2 == '7')) {
        bVar3 = pcVar5[3];
        *(undefined4 *)(iVar10 + 0x80) = 0;
        *(undefined4 *)(iVar10 + 0x2c) = 0xb5;
        *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
        if (*(int *)(iVar10 + 0x3f70) < 5) {
          *(uint *)(iVar10 + 0x30) = (uint)LZCOUNT(iVar7) >> 5;
        }
      }
      else {
        bVar3 = pcVar5[3];
        *(undefined4 *)(iVar10 + 0x80) = 0;
        *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
        if (iVar11 < 5) {
          *(undefined4 *)(iVar10 + 0x2c) = 0xb2;
        }
        else {
          *(undefined4 *)(iVar10 + 0x2c) = 0xb3;
        }
      }
      goto LAB_83129630;
    }
    if (0xf < iVar11) goto LAB_83129628;
    *(int *)(iVar10 + 0x30) = iVar7;
    bVar3 = pcVar5[3];
    *(undefined4 *)(iVar10 + 0x2c) = 0xb4;
    *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
    *(undefined4 *)(iVar10 + 0x80) = 0;
  }
  else {
    iVar25 = *(int *)(iVar10 + 0x3f84);
    if (iVar25 == 1) {
      if (*(int *)(iVar10 + 0x3f88) == 5) {
        bVar3 = pcVar5[3];
        *(undefined4 *)(iVar10 + 0x80) = 0;
        *(undefined4 *)(iVar10 + 0x2c) = 0xdc;
        *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
      }
      else {
        if (*(int *)(iVar10 + 0x3f88) != 6) goto LAB_83129234;
        bVar3 = pcVar5[3];
        *(undefined4 *)(iVar10 + 0x80) = 0;
        *(undefined4 *)(iVar10 + 0x2c) = 0xde;
        *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
      }
    }
    else {
LAB_83129234:
      if (iVar11 == 2) {
        if (iVar25 == 2) {
          cVar2 = *pcVar26;
          if (cVar2 != '\0') {
            if ((cVar2 < '0') || ('9' < cVar2)) {
              if ((cVar2 < 'A') || ('Z' < cVar2)) goto code_r0x831292dc;
              iVar11 = cVar2 + -0x37;
            }
            else {
              iVar11 = cVar2 + -0x30;
            }
            if (iVar11 == 3) {
              iVar11 = func_0x827a0308(pcVar5,0xffffffff820f9fd0,3);
              bVar3 = pcVar5[3];
              *(undefined4 *)(iVar10 + 0x80) = 0;
              *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
              if (iVar11 == 0) {
                *(undefined4 *)(iVar10 + 0x2c) = 0x7b;
              }
              else {
                *(undefined4 *)(iVar10 + 0x2c) = 0x14;
              }
              goto LAB_83129630;
            }
          }
        }
code_r0x831292dc:
        if ((((iVar25 == 3) && (*pcVar5 == 'A')) && (pcVar5[1] == '0')) && (pcVar5[2] == '2')) {
          bVar3 = pcVar5[3];
          iVar11 = *(int *)(&DAT_83355ddc + iVar4 * 4);
          *(undefined4 *)(iVar10 + 0x80) = 0;
          *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
          *(int *)(iVar10 + 0x2c) = iVar11 + 1;
          goto LAB_83129630;
        }
      }
      if ((iVar25 == 6) && (*(int *)(iVar10 + 0x3f88) == 3)) {
        iVar11 = *(int *)(iVar10 + 0x28);
        if ((iVar11 < 0) || (9 < iVar11)) {
          iVar11 = 0;
        }
        else {
          iVar11 = *(int *)((iVar11 + 0x5f) * 4 + DAT_83574a08);
        }
        iVar11 = func_0x83125c68(iVar10,*(undefined4 *)(iVar11 + 0x664),iVar24,acStack_c0);
        if (iVar11 != 0) {
          pcVar17 = acStack_c0;
          local_bd = (local_bd == '0') + '0';
LAB_83129628:
          func_0x831255d8(iVar13,pcVar17);
        }
      }
      else {
        iVar11 = func_0x827a0308(pcVar5,0xffffffff820f9fd0,3);
        if (iVar11 == 0) {
          if ((iVar12 != 0xd) && (iVar12 != 3)) goto LAB_83129628;
          bVar3 = pcVar5[3];
          *(undefined4 *)(iVar10 + 0x80) = 0;
          *(undefined4 *)(iVar10 + 0x2c) = 0x7b;
          *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
        }
        else {
          iVar11 = func_0x827a0308(pcVar5,0xffffffff820f9fc8,3);
          if (((iVar11 == 0) || (iVar11 = func_0x827a0308(pcVar5,0xffffffff820f9fc4,3), iVar11 == 0)
              ) && (*(int *)(iVar10 + 0x3f84) == 6)) {
            bVar3 = pcVar5[3];
            *(undefined4 *)(iVar10 + 0x80) = 0;
            *(undefined4 *)(iVar10 + 0x2c) = 0x75;
            *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
          }
          else {
            if (((*(int *)(iVar10 + 0x3f84) != 5) || (*(int *)(iVar10 + 0x3f88) != 1)) &&
               ((*(int *)(iVar10 + 0x3f84) != 6 || (*(int *)(iVar10 + 0x3f88) != 4))))
            goto LAB_83129628;
            func_0x831255d8(iVar13,pcVar17);
            if ((*(uint *)(iVar21 + 0x28) >> 0x17 & 0xff) != 0) {
              piVar15 = (int *)func_0x82efb108(0xffffffff83344508);
              if (*piVar15 == 1) {
                uVar16 = 0x8b;
                iVar11 = *(int *)(iVar10 + 0x2c);
                if (*(char *)(iVar10 + 0x3f77) == '1') {
                  if (iVar11 < 0x59) {
                    if (iVar11 == 0x58) {
                      uVar16 = 0xca;
                    }
                    else if (iVar11 == 0x4c) {
                      uVar16 = 0x8b;
                    }
                    else if (iVar11 == 0x53) {
                      uVar16 = 0xc6;
                    }
                  }
                  else if (iVar11 == 0x5b) {
                    uVar16 = 0xce;
                  }
                  else if (iVar11 == 0x71) {
                    uVar16 = 0xef;
                  }
                }
                else if (iVar11 < 0x59) {
                  if (iVar11 == 0x58) {
                    uVar16 = 0xcb;
                  }
                  else if (iVar11 == 0x4c) {
                    uVar16 = 0xd9;
                  }
                  else if (iVar11 == 0x53) {
                    uVar16 = 199;
                  }
                }
                else if (iVar11 == 0x5b) {
                  uVar16 = 0xcf;
                }
                else if (iVar11 == 0x71) {
                  uVar16 = 0xf0;
                }
                bVar3 = pcVar5[3];
                *(undefined4 *)(iVar10 + 0x2c) = uVar16;
                *(undefined4 *)(iVar10 + 0x80) = 0;
                *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
              }
              else if (*piVar15 == 2) {
                iVar11 = *(int *)(iVar10 + 0x2c);
                if ((iVar11 - 0x4cU < 8) && (iVar11 != 0x4d)) {
                  if (iVar11 == 0x4e) {
                    iVar11 = 0xe8;
                  }
                  else if ((iVar11 != 0x4f) && (iVar11 != 0x50)) {
                    if (iVar11 == 0x51) {
                      iVar11 = 0xea;
                    }
                    else if (iVar11 != 0x52) {
                      if (iVar11 == 0x4c) {
                        iVar11 = 0xe2;
                      }
                      else {
                        iVar11 = 0xe6;
                      }
                    }
                  }
                }
                bVar3 = pcVar5[3];
                *(int *)(iVar10 + 0x2c) = iVar11;
                *(uint *)(iVar10 + 0x34) = (uint)LZCOUNT(bVar3 - 0x31) >> 5;
                *(undefined4 *)(iVar10 + 0x80) = 0;
              }
            }
          }
        }
      }
    }
  }
LAB_83129630:
  uVar16 = FUN_83127440(iVar10,iVar4,pcVar26,iVar6);
  *(undefined4 *)(iVar10 + 0x3f94) = uVar16;
  *(int *)(iVar10 + 0x3f64) = iVar7;
  *(undefined4 *)(iVar10 + 0x3f98) = 0;
  *(undefined4 *)(iVar10 + 0x3fa4) = 0;
  *(undefined4 *)(iVar10 + 0x3fbc) = 0;
  if (iVar7 != 0) {
    *(undefined4 *)(iVar10 + 0x3fbc) = 1;
  }
  if (iVar23 == 7) {
    uVar18 = *(uint *)(iVar10 + 0x3fbc) | 2;
LAB_83129694:
    *(uint *)(iVar10 + 0x3fbc) = uVar18;
  }
  else if (iVar23 == 3) {
    uVar18 = *(uint *)(iVar10 + 0x3fbc) | 4;
    goto LAB_83129694;
  }
  lVar27 = func_0x831270c0(iVar10,iVar6,pcVar26);
  uVar20 = lVar27 - 1;
  *(int *)(iVar10 + 0x3f9c) = (int)lVar27;
  if ((uVar20 & 0xffffffff) < 4) {
    bVar1 = (int)uVar20 != 0;
    if ((lVar27 == 2 && bVar1) || ((uVar20 != 2 || !bVar1 && (bVar1)))) {
      *(undefined4 *)(iVar10 + 0x3fa0) = 2;
    }
    else {
      *(undefined4 *)(iVar10 + 0x3fa0) = 1;
    }
  }
  if (*(int *)(iVar10 + 0x3f80) == 0xd) {
    *(undefined4 *)(iVar10 + 0x3f9c) = 0;
  }
LAB_831296ec:
  FUN_82efc920();
  return;
}

