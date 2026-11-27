// rea decompile_all
// name: FUN_8296bac8
// address: 0x8296bac8
// body: available
// range: 0x8296bac8-0x8296cbe3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8296cbd0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8296cbe0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8296bac8(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  bool bVar3;
  uint *puVar6;
  int iVar7;
  undefined8 uVar4;
  int iVar8;
  longlong lVar5;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  short sVar15;
  int iVar13;
  int iVar14;
  int iVar16;
  int iVar18;
  longlong lVar17;
  int iVar19;
  char cVar20;
  ulonglong uVar21;
  uint uVar22;
  uint *puVar23;
  uint *puVar24;
  int *piVar25;
  uint *puVar26;
  char *pcVar27;
  char *pcVar28;
  uint *puVar29;
  uint uVar30;
  undefined1 *puVar31;
  uint *puVar32;
  int *piVar33;
  uint uVar34;
  ulonglong uVar35;
  uint *puVar36;
  int iVar38;
  ulonglong uVar37;
  undefined2 *puVar39;
  undefined4 *puVar40;
  uint local_500;
  int *local_4f8;
  undefined1 local_4f4;
  undefined1 local_4f3;
  undefined1 local_4f2;
  undefined1 local_4f1;
  undefined1 local_4f0;
  undefined1 local_4ef;
  int local_4ec;
  undefined1 local_4e8 [2];
  undefined1 local_4e6;
  undefined1 local_4e5;
  undefined1 local_4e4;
  undefined1 local_4e3;
  undefined4 local_4e0;
  undefined4 local_4d0 [2];
  undefined4 local_4c8;
  undefined4 local_4c4;
  undefined4 local_4c0;
  undefined4 local_4bc;
  undefined1 auStack_4b8 [8];
  uint local_4b0;
  uint local_4a0 [128];
  undefined1 auStack_2a0 [672];
  
  puVar6 = (uint *)FUN_82efc8d0();
  iVar16 = (int)param_2;
  iVar18 = (int)param_3;
  iVar14 = (int)param_4;
  if ((((DAT_83574928 != 8) && (DAT_83574928 != 9)) && (DAT_83574a08 != 0)) &&
     (DAT_83577bb4 != (int *)0x0)) {
    if ((iVar16 < 0) || (9 < iVar16)) {
      local_4f8 = (int *)0x0;
    }
    else {
      local_4f8 = *(int **)((int)((param_2 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
    }
    iVar12 = local_4f8[0x1c92];
    if (iVar14 == 6) {
      func_0x8296b398(param_2);
    }
    if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
       ((iVar18 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar18)))) {
      lVar17 = 0;
    }
    else {
      lVar17 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
    }
    FUN_82907890(auStack_4b8,5,lVar17,param_2);
    local_500 = 0;
    iVar7 = func_0x8279d3b0();
    local_4b0 = (uint)(iVar7 == 0);
    func_0x8279c6c8();
    func_0x8279c748(1);
    uVar4 = func_0x8279c638();
    local_4e0 = func_0x8279c6c8();
    func_0x8279d358(uVar4);
    iVar7 = func_0x827a9df0(0x2000);
    if (iVar7 == 0) {
      iVar7 = 0;
    }
    else {
      puVar40 = (undefined4 *)(iVar7 + -4);
      lVar17 = 0x100;
      do {
        puVar40[1] = 0xffffffff;
        puVar40[2] = 0xffffffff;
        puVar40[3] = 0;
        puVar40[4] = 0;
        puVar40[5] = 0;
        puVar40[6] = 0;
        puVar40[7] = 0;
        puVar40 = puVar40 + 8;
        *puVar40 = 0;
        lVar17 = lVar17 + -1;
      } while (lVar17 != 0);
    }
    lVar17 = 0;
    uVar21 = param_3;
    uVar35 = param_2;
    uVar37 = param_4;
    if (0 < *(int *)*DAT_83577bb4) {
      iVar13 = 0;
      puVar23 = (uint *)(iVar7 + -4);
      do {
        uVar22 = 1;
        iVar19 = iVar13 + *DAT_83577bb4;
        puVar31 = (undefined1 *)(iVar19 + 4);
        iVar8 = FUN_82906a00(*(uint *)(iVar19 + 0x10) & 3);
        if (iVar8 != 0) {
          uVar34 = *(uint *)(iVar19 + 0x10) >> 4;
          if ((uVar34 / 100 == (uint)uVar37) && (iVar8 = FUN_829069a0(), 0 < iVar8)) {
            local_4f4 = *puVar31;
            local_4f3 = *(undefined1 *)(iVar19 + 5);
            local_4f2 = *(undefined1 *)(iVar19 + 6);
            local_4f1 = *(undefined1 *)(iVar19 + 7);
            local_4f0 = *(undefined1 *)(iVar19 + 8);
            local_4ef = *(undefined1 *)(iVar19 + 9);
            if ((uint)uVar37 == 6) {
              lVar5 = func_0x8296b0f0(puVar31,&local_4f4);
              uVar22 = -(uint)(lVar5 != 0) & 1;
            }
            iVar8 = FUN_82efe460(&local_4f4,auStack_4b8,4);
            if ((iVar8 == 0) && (iVar8 = FUN_82908728(uVar35,puVar31), iVar8 != 0)) {
              uVar9 = func_0x82ef17a8(DAT_83577768,puVar31,iVar12);
              iVar8 = func_0x82b48440(*(undefined4 *)(local_4f8[0x109b] + 0x414));
              iVar38 = uVar9 * 0x20 + iVar12;
              if (iVar8 == 2) {
                if ((*(char *)(iVar38 + 10) != '?') && (*(char *)(iVar38 + 0xb) != '?')) {
                  uVar4 = func_0x82b9a478(local_4f8,0);
                  func_0x82ef95f0(local_4d0,lVar17,uVar21,uVar4);
                  iVar10 = func_0x82a77658(local_4d0);
                  if (iVar10 == 0) {
                    local_4e8[0] = 0;
                    local_4e6 = 0;
                    local_4e5 = 0;
                    local_4e4 = 0;
                    local_4e3 = 0;
                    func_0x82ef9098(local_4d0,local_4e8);
                    iVar10 = func_0x82ef17a8(DAT_83577768,local_4e8,iVar12);
                    if (iVar10 != 0) {
                      iVar10 = iVar10 * 0x20 + iVar12;
                      if (*(char *)(iVar10 + 10) != '?') {
                        cVar20 = *(char *)(iVar10 + 0xb);
                        goto joined_r0x8296be50;
                      }
                      goto LAB_8296be54;
                    }
                  }
                  goto LAB_8296c0bc;
                }
              }
              else if (*(char *)(iVar38 + 10) != '?') {
                cVar20 = *(char *)(iVar38 + 0xb);
joined_r0x8296be50:
                if (cVar20 != '?') goto LAB_8296c0bc;
              }
LAB_8296be54:
              iVar10 = func_0x82ef0df8(iVar38 + 4U,puVar31);
              if ((iVar10 == 0) &&
                 (((*(int *)(iVar38 + 0x1c) != 0 &&
                   (uVar35 = (ulonglong)*(uint *)(*(int *)(iVar38 + 0x1c) + 0x14), uVar35 != 0)) ||
                  (uVar35 = (ulonglong)*(uint *)(iVar38 + 0x20), uVar35 != 0)))) {
                uVar30 = 0;
                if (iVar8 == 2) {
                  func_0x82ef95f0(local_4d0,lVar17,uVar21,*(char *)(iVar19 + 7) == '1');
                  iVar8 = func_0x82a77658(local_4d0);
                  if (iVar8 == 0) {
                    iVar8 = func_0x82ef8fc8(local_4d0);
                    if (iVar8 != 0) goto LAB_8296c0bc;
                    func_0x8223a598(&local_4ec,uVar35 + 0x10);
                    iVar10 = 0;
                    iVar8 = FUN_82c87670(DAT_8357498c,2,0,0,local_4ec,local_4a0,auStack_2a0,0x80);
                    if (0 < iVar8) {
                      uVar30 = local_4a0[0];
                    }
                    if (0 < (int)local_500) {
                      piVar25 = (int *)(iVar7 + 0x10);
                      iVar8 = DAT_8357498c;
                      do {
                        iVar11 = *piVar25;
                        if (((*(char *)(iVar11 + 6) == *(char *)(iVar19 + 10)) &&
                            (*(char *)(iVar11 + 7) == *(char *)(iVar19 + 0xb))) &&
                           ((*(char *)(iVar11 + 8) == *(char *)(iVar19 + 0xc) &&
                            ((*(char *)(iVar11 + 10) == *(char *)(iVar19 + 0xe) &&
                             (*(char *)(iVar11 + 0xb) == *(char *)(iVar19 + 0xf))))))) {
                          cVar20 = *(char *)(iVar11 + 9);
                          if ((((cVar20 == 'I') && (*(char *)(iVar19 + 0xd) == 'J')) ||
                              (((cVar20 == 'K' && (*(char *)(iVar19 + 0xd) == 'L')) ||
                               (((cVar20 == 'J' && (*(char *)(iVar19 + 0xd) == 'I')) ||
                                ((cVar20 == 'L' && (*(char *)(iVar19 + 0xd) == 'K')))))))) &&
                             (piVar25[1] == uVar30)) {
LAB_8296c128:
                            uVar21 = param_3 & 0xffffffff;
                            *(undefined4 *)(iVar10 * 0x20 + iVar7 + 0x18) = 1;
                            goto LAB_8296c0bc;
                          }
                          if (iVar8 != 0) {
                            if ((((*(int *)(iVar8 + 8) == 0) || (*(int *)(iVar8 + 4) == 0)) ||
                                (iVar18 < 0)) || (*(int *)(iVar8 + 4) <= iVar18)) {
                              iVar11 = 0;
                            }
                            else {
                              iVar11 = iVar18 * 8 + *(int *)(iVar8 + 8);
                            }
                            if (((*(char *)(iVar11 + 5) == '\x02') && (piVar25[1] == uVar30)) &&
                               (iVar11 = func_0x827a0230(uVar35 + 0x10,0xffffffff82100b60),
                               iVar8 = DAT_8357498c, iVar11 != 0)) goto LAB_8296c128;
                          }
                        }
                        iVar10 = iVar10 + 1;
                        piVar25 = piVar25 + 8;
                      } while (iVar10 < (int)local_500);
                    }
                    uVar21 = param_3 & 0xffffffff;
                  }
                }
                puVar23[1] = uVar9;
                local_500 = local_500 + 1;
                puVar23[2] = uVar34 % 100;
                puVar23[3] = iVar38 + 4U;
                puVar23[4] = (uint)uVar35;
                puVar23[5] = (uint)puVar31;
                puVar23[6] = uVar30;
                puVar23 = puVar23 + 8;
                *puVar23 = uVar22;
              }
            }
          }
        }
LAB_8296c0bc:
        uVar37 = param_4 & 0xffffffff;
        lVar17 = lVar17 + 1;
        uVar35 = param_2 & 0xffffffff;
        iVar13 = iVar13 + 0x10;
      } while ((int)lVar17 < *(int *)*DAT_83577bb4);
    }
    uVar22 = local_500;
    if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
       (((int)uVar21 < 0 || (*(int *)(DAT_8357498c + 4) <= (int)uVar21)))) {
      lVar17 = 0;
    }
    else {
      lVar17 = (uVar21 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
    }
    uVar4 = FUN_829076f8(uVar35,lVar17);
    local_4ec = func_0x82c911b0(local_4f8[0x109b]);
    iVar13 = 0;
    uVar9 = 0;
    iVar12 = FUN_829069a0(uVar37);
    lVar17 = 0;
    uVar34 = 0;
    if (0 < iVar12) {
      do {
        uVar9 = uVar34;
        bVar3 = true;
        if (0 < (int)local_500) {
          uVar21 = (ulonglong)local_500;
          puVar24 = puVar6 + iVar13 * 0x67;
          puVar32 = (uint *)(iVar7 + 4);
          pcVar27 = (char *)((int)puVar24 + 0x199);
          pcVar28 = (char *)((int)puVar24 + 0x19a);
          puVar39 = (undefined2 *)((int)puVar24 + 0x196);
          puVar36 = puVar24 + 100;
          puVar29 = puVar24 + 99;
          puVar26 = puVar24 + 2;
          puVar23 = puVar24 + -0x66;
          do {
            if (*puVar32 == (uint)lVar17) {
              if (bVar3) {
                if ((uint)lVar17 != 0) {
                  if (iVar13 < 0x40) {
                    puVar23 = puVar23 + 0x67;
                    *puVar23 = 0xffffffff;
                    puVar24[0x67] = *puVar32;
                    FUN_82907210(puVar26,0x80,iVar14,lVar17);
                    iVar13 = iVar13 + 1;
                    puVar26 = puVar26 + 0x67;
                    puVar29 = puVar29 + 0x67;
                    puVar36 = puVar36 + 0x67;
                    puVar39 = puVar39 + 0xce;
                    pcVar28 = pcVar28 + 0x19c;
                    pcVar27 = pcVar27 + 0x19c;
                    puVar24 = puVar24 + 0x67;
                  }
                  uVar9 = uVar9 + 1;
                }
                bVar3 = false;
              }
              if (iVar13 < 0x40) {
                FUN_8296b608(puVar6,iVar16,iVar18,iVar14,iVar13,puVar32 + -1,uVar4);
                *puVar29 = puVar32[6];
                puVar1 = (uint *)puVar32[3];
                *puVar36 = *puVar1;
                *(undefined2 *)(puVar36 + 1) = *(undefined2 *)(puVar1 + 1);
                *puVar39 = *(undefined2 *)((int)puVar1 + 6);
                puVar39[1] = *(undefined2 *)(puVar1 + 2);
                puVar39[2] = *(undefined2 *)((int)puVar1 + 10);
                if ((int)uVar4 != 0) {
                  cVar20 = *pcVar28;
                  if (cVar20 == '1') {
                    cVar20 = '2';
                  }
                  else if (cVar20 == '2') {
                    cVar20 = '1';
                  }
                  else if (cVar20 == '3') {
                    cVar20 = '4';
                  }
                  else {
                    if (cVar20 != '4') goto LAB_8296c2f4;
                    cVar20 = '3';
                  }
                  *pcVar28 = cVar20;
                }
LAB_8296c2f4:
                if (local_4ec == 0) {
                  cVar20 = *pcVar27;
                  if (cVar20 == 'I') {
                    *pcVar27 = 'J';
                  }
                  else if (cVar20 == 'J') {
                    *pcVar27 = 'I';
                  }
                  else if (cVar20 == 'K') {
                    *pcVar27 = 'L';
                  }
                  else if (cVar20 == 'L') {
                    *pcVar27 = 'K';
                  }
                }
                iVar13 = iVar13 + 1;
                puVar23 = puVar23 + 0x67;
                puVar26 = puVar26 + 0x67;
                puVar29 = puVar29 + 0x67;
                puVar36 = puVar36 + 0x67;
                puVar24 = puVar24 + 0x67;
                *puVar24 = *puVar32;
                puVar39 = puVar39 + 0xce;
                pcVar28 = pcVar28 + 0x19c;
                pcVar27 = pcVar27 + 0x19c;
              }
              uVar9 = uVar9 + 1;
            }
            uVar21 = uVar21 - 1;
            puVar32 = puVar32 + 8;
          } while (uVar21 != 0);
        }
        lVar17 = lVar17 + 1;
        uVar34 = uVar9;
      } while ((int)lVar17 < iVar12);
    }
    uVar21 = (ulonglong)local_500;
    *puVar6 = uVar9;
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      local_500 = func_0x8279dd90(0x670,2);
    }
    else {
      local_500 = func_0x8279cf88(0x6700);
    }
    if (local_500 == 0) {
      local_500 = 0;
    }
    else {
      lVar17 = 0x3f;
      iVar12 = local_500 + 0x104;
      do {
        *(undefined4 *)(iVar12 + -0x104) = 0xffffffff;
        FUN_82efca20(iVar12 + -0x100,0,0x100);
        FUN_82efca20(iVar12,0,0x80);
        *(undefined4 *)(iVar12 + 0x84) = 0;
        *(undefined4 *)(iVar12 + 0x80) = 0;
        lVar17 = lVar17 + -1;
        *(undefined4 *)(iVar12 + 0x88) = 0;
        *(undefined2 *)(iVar12 + 0x8c) = 0;
        *(undefined2 *)(iVar12 + 0x8e) = 0;
        *(undefined2 *)(iVar12 + 0x90) = 0;
        *(undefined2 *)(iVar12 + 0x92) = 0;
        *(undefined4 *)(iVar12 + 0x94) = 0xffffffff;
        iVar12 = iVar12 + 0x19c;
      } while (-1 < lVar17);
    }
    lVar17 = ((ulonglong)*puVar6 & 0x3fffffff) << 2;
    if (0x3fffffff < *puVar6) {
      lVar17 = -1;
    }
    iVar12 = func_0x8279d3b0();
    if (iVar12 == 0) {
      iVar12 = func_0x8279dd90((lVar17 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar12 = func_0x8279cf88(lVar17);
    }
    iVar13 = 0;
    if (0 < (int)*puVar6) {
      puVar23 = puVar6 + 1;
LAB_8296c4a0:
      if ((iVar13 == 0) || (*puVar23 == 0xffffffff)) {
        lVar17 = 0;
        uVar34 = puVar23[0x66];
        iVar8 = iVar13 + 1;
        if (*puVar23 != 0xffffffff) {
          iVar8 = iVar13;
        }
        FUN_82efca20(iVar12,0,*puVar6 << 2);
        if (0 < (int)uVar22) {
          piVar25 = (int *)(iVar7 + 0x10);
          uVar35 = uVar21;
          uVar9 = local_500;
LAB_8296c4fc:
          iVar19 = *piVar25;
          if (uVar34 == (*(uint *)(iVar19 + 0xc) >> 4) % 100) {
            if (iVar8 < (int)*puVar6) {
              piVar33 = (int *)(iVar8 * 4 + iVar12);
              puVar24 = puVar6 + (iVar8 + 1) * 0x67;
              iVar38 = iVar8;
              do {
                if ((puVar24[-0x66] == 0xffffffff) || (uVar34 != *puVar24)) break;
                if ((*piVar33 != 1) &&
                   (iVar10 = func_0x827a0308(iVar19 + 6,(int)puVar24 + -6,6), iVar10 == 0))
                goto LAB_8296c614;
                iVar38 = iVar38 + 1;
                piVar33 = piVar33 + 1;
                puVar24 = puVar24 + 0x67;
              } while (iVar38 < (int)*puVar6);
            }
            if (iVar8 < (int)*puVar6) {
              piVar33 = (int *)(iVar8 * 4 + iVar12);
              puVar24 = puVar6 + (iVar8 + 1) * 0x67;
              iVar38 = iVar8;
              do {
                if ((puVar24[-0x66] == 0xffffffff) || (uVar34 != *puVar24)) break;
                if ((*piVar33 != 1) &&
                   (iVar10 = func_0x827a0308(iVar19,puVar24 + -3,6), iVar10 == 0))
                goto LAB_8296c614;
                iVar38 = iVar38 + 1;
                piVar33 = piVar33 + 1;
                puVar24 = puVar24 + 0x67;
              } while (iVar38 < (int)*puVar6);
            }
          }
          goto LAB_8296c63c;
        }
      }
      goto LAB_8296c684;
    }
LAB_8296c698:
    sVar15 = func_0x82c5d3e8(local_4f8);
    iVar13 = (**(code **)(*local_4f8 + 0x180))(local_4f8);
    if ((iVar14 == 5) &&
       ((((((sVar15 == 0xd0 || (sVar15 == 0xd1)) || (sVar15 == 0xd2)) ||
          ((((sVar15 == 0xd3 || (sVar15 == 0xd4)) ||
            ((sVar15 == 0xd5 || ((sVar15 == 0xd6 || (sVar15 == 0xd7)))))) || (sVar15 == 0xd8)))) ||
         (((sVar15 == 0xd9 || (sVar15 == 0xda)) || (sVar15 == 0xdb)))) ||
        (((sVar15 == 0xf0 || (sVar15 == 0xf1)) ||
         ((((sVar15 == 0xf2 || ((sVar15 == 0xf3 || (sVar15 == 0xf6)))) || (sVar15 == 0xf7)) ||
          ((sVar15 == 0xf8 || (sVar15 == 0xf9)))))))))) {
      if (iVar13 == 0) {
        iVar14 = func_0x82b48440(*(undefined4 *)(local_4f8[0x109b] + 0x414));
        if ((iVar14 != 2) && (iVar14 = 0, 0 < (int)*puVar6)) {
          puVar23 = puVar6 + 0xa9;
          do {
            if ((puVar23[-0x41] == 0xffffffff) || (puVar23[-0xa8] == 0xffffffff)) break;
            uVar4 = func_0x827a0560(puVar23);
            iVar13 = func_0x827a0380(puVar23,0xffffffff820e7f0c,uVar4);
            if (iVar13 == 0) {
              iVar13 = func_0x82c911b0(local_4f8[0x109b]);
              if ((iVar13 == 0) && (iVar13 = 0, 0 < (int)uVar22)) {
                puVar40 = (undefined4 *)(iVar7 + 0x10);
                do {
                  uVar2 = *puVar40;
                  iVar8 = func_0x827a0308(uVar2,puVar23 + -0x45,6);
                  if (iVar8 == 0) {
                    local_4d0[0] = 0;
                    local_4c8 = 0;
                    local_4c4 = 0;
                    local_4c0 = 0;
                    local_4bc = 0;
                    uVar4 = func_0x82b48440(*(undefined4 *)(local_4f8[0x109b] + 0x414));
                    if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
                        (iVar18 < 0)) || (*(int *)(DAT_8357498c + 4) <= iVar18)) {
                      lVar17 = 0;
                    }
                    else {
                      lVar17 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
                    }
                    FUN_82909220(iVar16,uVar2,local_4f8,lVar17,5,puVar23 + -0x67,0x40,uVar4);
                    break;
                  }
                  iVar13 = iVar13 + 1;
                  puVar40 = puVar40 + 8;
                } while (iVar13 < (int)uVar22);
              }
            }
            else {
              uVar4 = func_0x827a0560(puVar23 + -0x67);
              iVar13 = func_0x827a0380(puVar23 + -0x67,0xffffffff820e7f0c,uVar4);
              if (((iVar13 == 0) && (iVar13 = func_0x82c911b0(local_4f8[0x109b]), iVar13 == 0)) &&
                 (iVar13 = 0, 0 < (int)uVar22)) {
                puVar40 = (undefined4 *)(iVar7 + 0x10);
                do {
                  iVar8 = func_0x827a0308(*puVar40,puVar23 + 0x22,6);
                  if (iVar8 == 0) break;
                  iVar13 = iVar13 + 1;
                  puVar40 = puVar40 + 8;
                } while (iVar13 < (int)uVar22);
              }
            }
            iVar14 = iVar14 + 2;
            puVar23 = puVar23 + 0xce;
          } while (iVar14 < (int)*puVar6);
        }
      }
      else {
        iVar14 = func_0x82b48440(*(undefined4 *)(local_4f8[0x109b] + 0x414));
        if ((iVar14 != 2) && (iVar14 = 0, 0 < (int)*puVar6)) {
          puVar23 = puVar6 + 0xa9;
          do {
            if ((puVar23[-0x41] == 0xffffffff) || (puVar23[-0xa8] == 0xffffffff)) break;
            uVar4 = func_0x827a0560(puVar23);
            iVar13 = func_0x827a0380(puVar23,0xffffffff820e7f0c,uVar4);
            if (iVar13 == 0) {
              iVar13 = 0;
              if (0 < (int)uVar22) {
                puVar40 = (undefined4 *)(iVar7 + 0x10);
                do {
                  uVar2 = *puVar40;
                  iVar8 = func_0x827a0308(uVar2,puVar23 + -0x45,6);
                  if (iVar8 == 0) {
                    local_4d0[0] = 0;
                    local_4c8 = 0;
                    local_4c4 = 0;
                    local_4c0 = 0;
                    local_4bc = 0;
                    uVar4 = func_0x82b48440(*(undefined4 *)(local_4f8[0x109b] + 0x414));
                    if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
                        (iVar18 < 0)) || (*(int *)(DAT_8357498c + 4) <= iVar18)) {
                      lVar17 = 0;
                    }
                    else {
                      lVar17 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
                    }
                    FUN_82909220(iVar16,uVar2,local_4f8,lVar17,5,puVar23 + -0x67,0x40,uVar4);
                    break;
                  }
                  iVar13 = iVar13 + 1;
                  puVar40 = puVar40 + 8;
                } while (iVar13 < (int)uVar22);
              }
            }
            else {
              uVar4 = func_0x827a0560(puVar23 + -0x67);
              iVar13 = func_0x827a0380(puVar23 + -0x67,0xffffffff820e7f0c,uVar4);
              if (iVar13 == 0) {
                iVar13 = 0;
                if (0 < (int)uVar22) {
                  puVar40 = (undefined4 *)(iVar7 + 0x10);
                  do {
                    iVar8 = func_0x827a0308(*puVar40,puVar23 + 0x22,6);
                    if (iVar8 == 0) break;
                    iVar13 = iVar13 + 1;
                    puVar40 = puVar40 + 8;
                  } while (iVar13 < (int)uVar22);
                }
              }
              else if ((*(short *)(puVar23 + -0xa7) != 0) && (*(short *)(puVar23 + -0x40) != 0)) {
                FUN_82efcac0(local_4a0,puVar23 + -0xa7,0x100);
                FUN_82efcac0(puVar23 + -0xa7,puVar23 + -0x40,0x100);
                FUN_82efcac0(puVar23 + -0x40,local_4a0,0x100);
              }
            }
            iVar14 = iVar14 + 2;
            puVar23 = puVar23 + 0xce;
          } while (iVar14 < (int)*puVar6);
        }
      }
    }
    if (iVar12 != 0) {
      func_0x8279dfd0(iVar12,2);
    }
    if (local_500 != 0) {
      func_0x8279dfd0(local_500,2);
    }
    if (iVar7 != 0) {
      func_0x8279dfd0(iVar7,2);
    }
    func_0x8279d358(local_4e0);
    if (local_4b0 == 0) {
      func_0x8279c748(0);
    }
    else if (local_4b0 == 1) {
      func_0x8279c748(1);
      FUN_82efc920();
      return;
    }
  }
  FUN_82efc920();
  return;
LAB_8296c614:
  FUN_82efcac0(uVar9,puVar6 + iVar38 * 0x67 + 1,0x19c);
  uVar9 = uVar9 + 0x19c;
  lVar17 = lVar17 + 1;
  *(undefined4 *)(iVar38 * 4 + iVar12) = 1;
LAB_8296c63c:
  uVar35 = uVar35 - 1;
  piVar25 = piVar25 + 8;
  if (uVar35 == 0) goto code_r0x8296c648;
  goto LAB_8296c4fc;
code_r0x8296c648:
  if (0 < (int)lVar17) {
    puVar24 = puVar6 + iVar8 * 0x67 + 1;
    uVar34 = local_500;
    do {
      FUN_82efcac0(puVar24,uVar34,0x19c);
      lVar17 = lVar17 + -1;
      puVar24 = puVar24 + 0x67;
      uVar34 = uVar34 + 0x19c;
    } while (lVar17 != 0);
  }
LAB_8296c684:
  iVar13 = iVar13 + 1;
  puVar23 = puVar23 + 0x67;
  if ((int)*puVar6 <= iVar13) goto LAB_8296c698;
  goto LAB_8296c4a0;
}

