// rea decompile_all
// name: FUN_82d7fe78
// address: 0x82d7fe78
// body: available
// range: 0x82d7fe78-0x82d8136f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d8136c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Heritage AFTER dead removal. Example location: r0x8333a388 : 0x82d80370 */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void FUN_82d7fe78(undefined8 param_1,int param_2)

{
  float fVar1;
  float fVar2;
  short sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  bool bVar10;
  longlong lVar11;
  char cVar15;
  int iVar13;
  undefined8 uVar12;
  int iVar14;
  ulonglong uVar16;
  int *piVar17;
  int iVar18;
  uint uVar19;
  longlong lVar20;
  longlong lVar21;
  longlong lVar22;
  longlong lVar23;
  char *pcVar25;
  ulonglong uVar24;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  int local_2b0;
  uint local_2a8;
  int local_2a4;
  uint local_290 [36];
  undefined1 auStack_200 [4];
  int local_1fc;
  undefined1 auStack_1b0 [4];
  int local_1ac;
  undefined1 auStack_160 [4];
  int local_15c;
  undefined1 auStack_110 [272];
  
  FUN_82efc8d0();
  lVar11 = FUN_82efd1b0();
  piVar8 = (int *)lVar11;
  local_2a4 = 0;
  if (piVar8[0x1af2] == 0) {
    dVar26 = (double)(DAT_833c80f0 * DAT_8333a044);
  }
  else {
    dVar26 = (double)func_0x82b989e0(lVar11,1);
  }
  dVar29 = 1.0;
  dVar31 = 0.0;
  if (param_2 == 0) {
    lVar22 = 0;
    lVar21 = lVar11 + 0x6eec;
    lVar20 = lVar11 + 0x56b4;
    do {
      cVar15 = func_0x82904660(lVar20);
      piVar17 = (int *)lVar21;
      if (cVar15 == '\0') {
        func_0x82c1de90(*piVar17);
      }
      else {
        dVar27 = dVar26;
        if (piVar17[-0x47e] != 5) {
          dVar27 = (double)func_0x82b98b18(lVar11,lVar22);
          dVar27 = (double)(float)(dVar27 * dVar26);
          (**(code **)(*(int *)*piVar17 + 0x28))(dVar27);
          (**(code **)(*(int *)*piVar17 + 0x70))();
          if (piVar8[0x1bce] != 0) {
            func_0x82e73838(piVar8[0x1bce],*piVar17);
          }
        }
        dVar28 = (double)func_0x82b98d58(lVar11,lVar22);
        if (dVar28 == dVar31) {
          iVar13 = *piVar17;
          dVar28 = (double)*(float *)(iVar13 + 0x16ec);
          if (dVar28 < dVar31) {
            dVar28 = dVar29;
            if ((double)*(float *)(iVar13 + 0x16e8) <= dVar31) goto LAB_82d7ffd4;
            func_0x82b98d68((double)(float)(dVar29 / (double)*(float *)(iVar13 + 0x16e8)),lVar11,
                            lVar22);
          }
          else if (*(int *)(iVar13 + 0x16f4) == 0) {
LAB_82d7ffd4:
            func_0x82b98d68(dVar28,lVar11,lVar22);
          }
          else {
            func_0x82b98d68((double)(float)(dVar28 * dVar27),lVar11,lVar22);
          }
        }
      }
      lVar22 = lVar22 + 1;
      lVar21 = lVar21 + 4;
      lVar20 = lVar20 + 0x50;
    } while ((int)lVar22 < 0x10);
    func_0x82d7db88((double)(DAT_833c80f0 * DAT_8333a044),lVar11);
    func_0x82d7f2d8(lVar11,0);
    func_0x82d7f690(lVar11);
  }
  if ((((*(uint *)(piVar8[0x109b] + 0x2a8) & 0x20000000) != 0) ||
      ((*(uint *)(piVar8[0x109b] + 0x2a8) & 0x10000000) != 0)) || (piVar8[0xc21] != -1)) {
    if (DAT_8333a554 != -1) {
      func_0x82b98c68(lVar11,0xb);
    }
    goto LAB_82d800bc;
  }
  iVar13 = DAT_8333a554;
  if (DAT_8333a554 == -1) {
    if (DAT_8333a388 != 0) {
      iVar13 = 0xe;
      goto LAB_82d80078;
    }
  }
  else {
LAB_82d80078:
    func_0x82b98c68(lVar11,0xb,iVar13);
  }
  local_2a4 = func_0x82c74eb8(lVar11,lVar11 + 0x60d4);
LAB_82d800bc:
  uVar19 = 0x10;
  lVar20 = 0;
  local_2b0 = 0x10;
  if (param_2 == 0) {
    uVar19 = 9;
    local_2b0 = 9;
  }
  else {
    lVar20 = 9;
  }
  local_2a8 = (uint)lVar20;
  if (local_2a8 < uVar19) {
    lVar22 = (lVar20 + 0x1bbb) * 4 + lVar11;
    lVar23 = (lVar20 + 0x7ef) * 0xc + lVar11;
    lVar21 = lVar20;
    do {
      pcVar25 = (char *)lVar23;
      pcVar25[3] = *pcVar25;
      if (*pcVar25 != '\0') {
        func_0x822478f0((double)*(float *)(pcVar25 + 4),dVar31,*(undefined4 *)lVar22,
                        piVar8[(byte)pcVar25[1] + 0x1bbb],piVar8[(byte)pcVar25[2] + 0x1bbb],
                        ((byte)pcVar25[1] + 0x1bbb) * 4,0);
        if (*(int *)(pcVar25 + 8) != -1) {
          dVar27 = (double)func_0x82b98b18(lVar11,lVar21);
          (**(code **)(*(int *)*(undefined4 *)lVar22 + 0x58))((double)(float)(dVar27 * dVar26));
        }
      }
      lVar21 = lVar21 + 1;
      lVar22 = lVar22 + 4;
      lVar23 = lVar23 + 0xc;
    } while ((int)lVar21 < (int)uVar19);
  }
  if (local_2a8 < uVar19) {
    do {
      local_290[0xb] = 8;
      local_290[0x1d] = 8;
      local_290[4] = 0;
      local_290[0xc] = 9;
      local_290[0xd] = 10;
      local_290[0x14] = 0;
      local_290[0x1b] = 9;
      local_290[0x1c] = 10;
      local_290[5] = 1;
      local_290[6] = 2;
      local_290[7] = 3;
      local_290[8] = 4;
      local_290[9] = 5;
      local_290[10] = 6;
      local_290[0xe] = 7;
      local_290[0xf] = 0xb;
      local_290[0x10] = 0xc;
      local_290[0x11] = 0xd;
      local_290[0x12] = 0xe;
      local_290[0x13] = 0xf;
      local_290[0x15] = 1;
      local_290[0x16] = 2;
      local_290[0x17] = 3;
      local_290[0x18] = 4;
      local_290[0x19] = 5;
      local_290[0x1a] = 6;
      local_290[0x1e] = 7;
      local_290[0x1f] = 0xb;
      local_290[0x20] = 0xc;
      local_290[0x21] = 0xd;
      local_290[0x22] = 0xe;
      local_290[0x23] = 0xf;
      uVar19 = *(uint *)((int)local_290 +
                        (int)((((ulonglong)(uint)piVar8[0x1836] & 0xfffffff) * 0x10 + lVar20 &
                              0xffffffff) << 2) + 0x10);
      uVar24 = (ulonglong)uVar19;
      iVar13 = func_0x82e31530(lVar11);
      if ((iVar13 == 0) || (uVar19 != 10)) {
        iVar13 = (int)((uVar24 + 0x171d & 0xffffffff) << 2);
        dVar27 = (double)*(float *)(iVar13 + (int)piVar8);
        dVar26 = dVar31;
        if (dVar27 < dVar31) {
LAB_82d802d8:
          *(float *)(iVar13 + (int)piVar8) = (float)dVar26;
        }
        else if (dVar29 < dVar27) {
          if ((dVar31 <= dVar27) && (dVar26 = dVar27, dVar29 < dVar27)) {
            dVar26 = dVar29;
          }
          goto LAB_82d802d8;
        }
        uVar5 = *(undefined4 *)((int)((uVar24 + 0x174d & 0xffffffff) << 2) + (int)piVar8);
        dVar26 = (double)func_0x82b98d58(lVar11,uVar24);
        if ((dVar26 != dVar31) || (dVar27 = dVar29, dVar28 = dVar29, dVar31 <= (double)DAT_83336e34)
           ) {
          dVar28 = (double)func_0x82efefa8(dVar26);
          dVar27 = dVar29;
          dVar28 = (double)(float)dVar28;
        }
        dVar29 = dVar27;
        if (((double)(float)(dVar27 - dVar26) != dVar31) || (dVar31 <= (double)DAT_83336e30)) {
          dVar27 = (double)func_0x82efefa8();
          dVar27 = (double)(float)dVar27;
        }
        dVar26 = (double)(float)((double)(float)((double)(float)(dVar29 - dVar27) - dVar28) * dVar26
                                + dVar28);
        if ((uVar19 == 0xb) && (local_2a4 != 0)) {
          if (DAT_8333a388 == 0) goto LAB_82d80590;
          dVar26 = (double)(float)piVar8[0x1835];
        }
        iVar13 = (int)((uVar24 + 0x1bbb & 0x3fffffff) << 2);
        if (*(char *)(*(int *)(iVar13 + (int)piVar8) + 0x2c4) == '\0') {
          iVar18 = (int)((uVar24 + 0x178d & 0xffffffff) << 2);
          uVar6 = *(uint *)(iVar18 + (int)piVar8);
          if (uVar6 == 0) {
            if (dVar31 < dVar26) {
              func_0x82246b98(dVar26,dVar31,piVar8[0x1bb9],*(int *)(iVar13 + (int)piVar8));
            }
          }
          else {
            iVar7 = *(int *)((int)((uVar24 + 0x179d & 0xffffffff) << 2) + (int)piVar8);
            if (iVar7 == 1) {
              lVar21 = uVar24 * 0x38 + lVar11;
              lVar20 = lVar21 + 0x6220;
              func_0x82bff240((double)*(float *)((int)((uVar24 + 0x17ad & 0xffffffff) << 2) +
                                                (int)piVar8),dVar29,lVar20);
              uVar4 = *(undefined4 *)((int)lVar21 + 0x6224);
              uVar12 = func_0x82bff220(lVar20);
              func_0x82d77360(lVar11,uVar24,piVar8[0x1bb1],uVar4,piVar8[0x1bb2],uVar12);
LAB_82d80500:
              uVar16 = uVar24 + ((ulonglong)uVar19 & 0x3fffffff) * 4;
              lVar20 = (uVar16 & 0xfffffff) * 0x10 + lVar11;
              func_0x82246b98(dVar26,(double)*(float *)((int)lVar20 + 0x56c4),piVar8[0x1bb9],
                              *(undefined4 *)(iVar13 + (int)piVar8),lVar20,uVar5,piVar8[0x1bb1],
                              uVar16,(ulonglong)uVar6 + 8);
            }
            else {
              if (iVar7 == 2) {
                lVar21 = uVar24 * 0x38 + lVar11;
                lVar20 = lVar21 + 0x6220;
                func_0x82bff240((double)*(float *)((int)((uVar24 + 0x17ad & 0xffffffff) << 2) +
                                                  (int)piVar8),dVar26,lVar20);
                uVar4 = *(undefined4 *)((int)lVar21 + 0x6224);
                uVar12 = func_0x82bff220(lVar20);
                dVar26 = dVar29;
                func_0x82d77360(lVar11,uVar24,piVar8[0x1bb1],uVar4,piVar8[0x1bb2],uVar12);
                dVar29 = dVar26;
                goto LAB_82d80500;
              }
              if (dVar31 < dVar26) {
                func_0x822458d0(piVar8[0x1bb9],*(undefined4 *)(piVar8[0x2fd] + 200),auStack_110);
                uVar5 = *(undefined4 *)(*(int *)(iVar18 + (int)piVar8) + 4);
                uVar12 = func_0x82bff220();
                func_0x82d77360(lVar11,uVar24,piVar8[0x1bb1],uVar5,piVar8[0x1bb2],uVar12);
                func_0x82246b98(dVar26,(double)*(float *)((int)piVar8 +
                                                         (int)((uVar24 + ((ulonglong)uVar19 &
                                                                         0x3fffffff) * 4 &
                                                               0xffffffff) << 4) + 0x56c4),
                                piVar8[0x1bb9],*(undefined4 *)(iVar13 + (int)piVar8));
                func_0x822458d0(piVar8[0x1bb9],*(undefined4 *)(piVar8[0x2fd] + 200),local_290 + 4);
              }
            }
            iVar13 = (int)((uVar24 + 0x17ad & 0x3fffffff) << 2);
            if (dVar31 < (double)*(float *)(iVar13 + (int)piVar8)) {
              fVar1 = (float)(dVar29 / (double)*(float *)(iVar13 + (int)piVar8));
              dVar26 = (double)fVar1;
              *(float *)(iVar13 + (int)piVar8) = fVar1;
              if (dVar26 <= dVar29) {
                *(float *)(iVar13 + (int)piVar8) = (float)dVar29;
              }
              else {
                *(float *)(iVar13 + (int)piVar8) =
                     (float)(dVar29 / (double)(float)(dVar26 - dVar29));
              }
            }
          }
        }
      }
LAB_82d80590:
      lVar20 = (ulonglong)local_2a8 + 1;
      local_2a8 = (uint)lVar20;
    } while ((int)local_2a8 < local_2b0);
  }
  if (param_2 == 1) {
    local_290[0] = 10;
    local_290[2] = 8;
    local_290[3] = 7;
    local_290[1] = 9;
    iVar18 = 0;
    dVar26 = 0.6000000238418579;
    iVar13 = 0;
    uVar19 = DAT_8335645c;
    do {
      uVar6 = *(uint *)((int)local_290 + iVar13);
      uVar24 = (ulonglong)uVar6;
      iVar13 = (int)((uVar24 + 0x173d & 0xffffffff) << 2);
      if (*(int *)(iVar13 + (int)piVar8) == 5) {
LAB_82d806a8:
        dVar27 = (double)func_0x82b98d58(lVar11,uVar24);
        iVar9 = (int)((uVar24 + 0x1bbb & 0x3fffffff) << 2);
        iVar7 = *(int *)(iVar9 + (int)piVar8);
        if ((int)uVar6 < 0x10) {
          iVar14 = *(int *)((int)((uVar24 + 0x176d & 0xffffffff) << 2) + (int)piVar8);
        }
        else {
          iVar14 = 0;
        }
        if ((uVar6 != 10) || (bVar10 = true, piVar8[0xefe] == 0)) {
          bVar10 = false;
        }
        if (((*(int *)(iVar7 + 0x588) == 0) && (!bVar10)) || (iVar14 != 0)) {
          if (((*(int *)(iVar13 + (int)piVar8) == 5) || (*(int *)(iVar7 + 0x88) == 0)) &&
             (iVar14 == 0)) {
            if (*(int *)(iVar7 + 0x588) == 0) {
              dVar30 = (double)(DAT_833c80f0 * DAT_8333a044);
              dVar28 = (double)func_0x82b98da0(lVar11,uVar24);
              dVar27 = (double)(float)(dVar28 * dVar30 + dVar27);
              if (dVar29 < dVar27) {
                dVar27 = dVar29;
              }
            }
          }
          else {
            dVar30 = (double)(DAT_833c80f0 * DAT_8333a044);
            dVar28 = (double)func_0x82b98da0(lVar11,uVar24);
            dVar27 = -(double)(float)(dVar28 * dVar30 - dVar27);
            if (dVar27 < dVar31) {
              iVar13 = (int)((uVar24 + ((ulonglong)uVar6 & 0x3fffffff) * 4 & 0xffffffff) << 4);
              *(undefined4 *)((int)piVar8 + iVar13 + 0x56b8) = 0;
              *(undefined4 *)((int)piVar8 + iVar13 + 0x56c0) = 0xffffffff;
              iVar13 = piVar8[0x1bb3];
              dVar27 = dVar31;
              if ((*(int *)(iVar13 + 0x150) == 1) && (*(uint *)(iVar13 + 8) == uVar6)) {
                FUN_82c00b38(iVar13,0);
              }
              if (iVar14 != 0) {
                *(undefined4 *)(*(int *)(iVar9 + (int)piVar8) + 0x88) = 1;
              }
            }
          }
LAB_82d809ac:
          if ((uVar6 == 10) || (uVar6 == 0)) {
            piVar17 = piVar8 + 0x1675;
            if (piVar8[0x1676] == 1) {
              if ((DAT_8335645c & 1) == 0) {
                DAT_8335645c = DAT_8335645c | 1;
                DAT_83356458 = -1;
              }
              if (*piVar17 == DAT_83356458) goto LAB_82d80b0c;
LAB_82d80b38:
              bVar10 = true;
            }
            else {
LAB_82d80b0c:
              if (((piVar8[0x1676] == 2) && (*piVar17 != -1)) ||
                 ((piVar8[0x1676] == 3 && (*piVar17 != 0)))) goto LAB_82d80b38;
              bVar10 = false;
            }
            if (((bVar10) && (iVar13 = piVar8[0x1bb9], *(int *)(iVar13 + 0x580) == 0)) &&
               (*(int *)(iVar13 + 0x57c) == 0)) {
              FUN_82efcac0(auStack_1b0,iVar13 + 0x330,0x50);
              if (local_1ac == 3) {
                uVar12 = func_0x82b9c7e8(lVar11,auStack_1b0);
                iVar13 = func_0x82b97330(lVar11,uVar12);
              }
              else {
                uVar12 = func_0x82b994e8();
                iVar13 = func_0x82b99578(lVar11,uVar12);
              }
              bVar10 = false;
              if (iVar13 != 0) {
                sVar3 = *(short *)(iVar13 + 10);
                if ((sVar3 == 0x25e) || (sVar3 == 0x26e)) {
                  iVar13 = (**(code **)(*piVar8 + 0xbc))(lVar11);
                  if ((((-1 < iVar13) &&
                       ((iVar13 < 10 &&
                        (iVar13 = *(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08), iVar13 != 0)))) &&
                      (iVar14 = func_0x82c5d2c8(lVar11), iVar14 == 0)) &&
                     (((iVar14 = func_0x82c5d2c8(iVar13), iVar14 == 0 &&
                       (iVar14 = *(int *)(piVar8[0x1bb9] + 0xb64), iVar13 = func_0x82c8be48(iVar13),
                       iVar14 != 0)) && (*(int *)(iVar13 + 0x15c) != 0)))) goto LAB_82d80c58;
                }
                else if ((((sVar3 == 0x25f) || (sVar3 == 0x26b)) ||
                         (*(short *)(iVar13 + 8) == 0x206)) && (*(short *)(iVar13 + 6) != 0x44c)) {
                  bVar10 = true;
                  iVar13 = func_0x82b9a478(lVar11,0);
                  if (iVar13 == 0) {
                    FUN_82efcac0(auStack_160,iVar7 + 0x330,0x50);
                    if (local_15c == 3) {
                      uVar12 = func_0x82b9c7e8(lVar11,auStack_160);
                      iVar13 = func_0x82b97330(lVar11,uVar12);
                    }
                    else {
                      uVar12 = func_0x82b994e8();
                      iVar13 = func_0x82b99578(lVar11,uVar12);
                    }
                    if ((iVar13 != 0) &&
                       ((*(short *)(iVar13 + 10) == 0x25f || (*(short *)(iVar13 + 10) == 0x26b)))) {
                      if (*(int *)(*(int *)(iVar9 + (int)piVar8) + 0x588) == 0) {
                        piVar8[uVar6 * 0xb + 0x1a49] = (int)(float)dVar31;
                        *(undefined4 *)(iVar7 + 0x588) = 1;
                        *(undefined4 *)(iVar7 + 700) = *(undefined4 *)(piVar8[0x1bb9] + 0x30);
                        *(undefined4 *)(iVar7 + 0x58c) = *(undefined4 *)(piVar8[0x1bb9] + 0x1cc);
                        *(undefined4 *)(iVar7 + 0x590) = 1;
                      }
                      goto LAB_82d80cc4;
                    }
                  }
LAB_82d80c58:
                  if ((*(int *)(*(int *)(iVar9 + (int)piVar8) + 0x588) == 0) && (dVar27 == dVar29))
                  {
                    *(undefined4 *)(iVar7 + 0x588) = 1;
                    *(undefined4 *)(iVar7 + 700) = *(undefined4 *)(iVar7 + 0x30);
                  }
                  if (((bVar10) && ((double)*(float *)(iVar7 + 0x58c) <= dVar31)) &&
                     (*(int *)(*(int *)(iVar9 + (int)piVar8) + 0x588) != 0)) {
                    fVar1 = *(float *)(piVar8[0x1bb9] + 0x1cc);
                    fVar2 = *(float *)(piVar8[0x1bb9] + 0x30);
                    if (fVar2 < fVar1) {
                      *(float *)(iVar7 + 0x58c) = (fVar1 - fVar2) + *(float *)(iVar7 + 0x30);
                    }
                  }
                }
              }
            }
          }
          else if (uVar6 == 8) {
            piVar17 = piVar8 + 0x164d;
            if (piVar8[0x164e] == 1) {
              if ((DAT_8335645c & 1) == 0) {
                DAT_8335645c = DAT_8335645c | 1;
                DAT_83356458 = -1;
              }
              if (*piVar17 == DAT_83356458) goto LAB_82d80a08;
LAB_82d80a34:
              bVar10 = true;
            }
            else {
LAB_82d80a08:
              if (((piVar8[0x164e] == 2) && (*piVar17 != -1)) ||
                 ((piVar8[0x164e] == 3 && (*piVar17 != 0)))) goto LAB_82d80a34;
              bVar10 = false;
            }
            if (bVar10) {
              FUN_82efcac0(auStack_200,iVar7 + 0x330,0x50);
              if (local_1fc == 3) {
                uVar12 = func_0x82b9c7e8(lVar11,auStack_200);
                iVar13 = func_0x82b97330(lVar11,uVar12);
              }
              else {
                uVar12 = func_0x82b994e8();
                iVar13 = func_0x82b99578(lVar11,uVar12);
              }
              if (((iVar13 != 0) && (*(short *)(iVar13 + 10) == 0x259)) && (piVar8[0xc21] != -1)) {
                func_0x82baa568(lVar11,8,0);
              }
            }
          }
LAB_82d80cc4:
          if (dVar27 != dVar31) {
            dVar28 = dVar31;
            if ((dVar31 <= dVar27) && (dVar28 = dVar27, dVar29 < dVar27)) {
              dVar28 = dVar29;
            }
            if (dVar28 < dVar31) {
LAB_82d80dec:
              func_0x82b9d1e0(dVar31,lVar11,uVar24);
              uVar19 = DAT_8335645c;
            }
            else {
              if (dVar29 < dVar28) {
                if (dVar28 < dVar31) goto LAB_82d80dec;
                if (dVar29 < dVar28) {
                  dVar28 = dVar29;
                }
              }
              func_0x82b9d1e0(dVar28,lVar11,uVar24);
              uVar19 = DAT_8335645c;
            }
            goto LAB_82d8083c;
          }
        }
        else {
          if (*(int *)(iVar7 + 0x590) == 0) {
            fVar1 = *(float *)(iVar7 + 0x30);
LAB_82d80744:
            dVar30 = (double)fVar1;
            dVar28 = (double)*(float *)(iVar7 + 0x58c);
            dVar32 = (double)*(float *)(iVar7 + 700);
          }
          else {
            dVar28 = dVar31;
            dVar30 = dVar31;
            dVar32 = dVar31;
            if (*(int *)(iVar7 + 0x590) == 1) {
              fVar1 = *(float *)(piVar8[0x1bb9] + 0x30);
              goto LAB_82d80744;
            }
          }
          if (bVar10) {
            dVar32 = (double)(float)piVar8[0xeff];
            dVar28 = (double)(float)piVar8[0xf00];
          }
          else if (dVar28 <= dVar31) {
            dVar28 = (double)func_0x822427c0(iVar7);
          }
          if (((dVar32 < dVar31) || ((double)(float)(dVar28 - dVar32) <= dVar31)) ||
             (dVar27 = (double)(float)(dVar29 - (double)(float)((double)(float)(dVar30 - dVar32) /
                                                               (double)(float)(dVar28 - dVar32))),
             dVar31 < dVar27)) goto LAB_82d809ac;
          iVar13 = (int)((uVar24 + ((ulonglong)uVar6 & 0x3fffffff) * 4 & 0xffffffff) << 4);
          *(undefined4 *)((int)piVar8 + iVar13 + 0x56b8) = 0;
          *(undefined4 *)((int)piVar8 + iVar13 + 0x56c0) = 0xffffffff;
          dVar27 = dVar31;
          if (uVar6 != 9) goto LAB_82d809ac;
          dVar27 = (double)func_0x82b98d58(lVar11,9);
          if (dVar26 <= dVar27) {
            cVar15 = func_0x82904660(lVar11 + 0x5a24);
            if (cVar15 != '\0') {
              func_0x822c1278(lVar11,lVar11 + 0x5a24);
              iVar13 = func_0x82b95e08();
              if (iVar13 != 0) {
                func_0x82b9d1e0(dVar29,lVar11,0xb);
              }
            }
          }
        }
        func_0x82baa568(lVar11,uVar24,1);
        uVar19 = DAT_8335645c;
        if (*(int *)(iVar7 + 0x590) == 1) {
          piVar8[uVar6 * 0xb + 0x1a49] = (int)(float)dVar29;
          uVar19 = DAT_8335645c;
        }
      }
      else {
        iVar7 = (int)((uVar24 + ((ulonglong)uVar6 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar7 + 0x56b4);
        if (*(int *)((int)piVar8 + iVar7 + 0x56b8) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d80664;
LAB_82d80690:
          bVar10 = true;
        }
        else {
LAB_82d80664:
          iVar7 = *(int *)((int)piVar8 + iVar7 + 0x56b8);
          if (((iVar7 == 2) && (*piVar17 != -1)) || ((iVar7 == 3 && (*piVar17 != 0))))
          goto LAB_82d80690;
          bVar10 = false;
        }
        if (bVar10) goto LAB_82d806a8;
      }
LAB_82d8083c:
      iVar18 = iVar18 + 1;
      iVar13 = iVar18 * 4;
    } while (iVar18 < 4);
    uVar24 = 0;
    do {
      iVar13 = (int)uVar24;
      if (iVar13 != 0xb) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x56b4);
        if (*(int *)((int)piVar8 + iVar18 + 0x56b8) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d808a4;
LAB_82d808d0:
          bVar10 = true;
        }
        else {
LAB_82d808a4:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x56b8);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d808d0;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bbb & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 10) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x5704);
        if (*(int *)((int)piVar8 + iVar18 + 0x5708) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d80ea0;
LAB_82d80ecc:
          bVar10 = true;
        }
        else {
LAB_82d80ea0:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x5708);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d80ecc;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bbc & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 9) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x5754);
        if (*(int *)((int)piVar8 + iVar18 + 0x5758) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d80f58;
LAB_82d80f84:
          bVar10 = true;
        }
        else {
LAB_82d80f58:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x5758);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d80f84;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bbd & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 8) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x57a4);
        if (*(int *)((int)piVar8 + iVar18 + 0x57a8) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d81010;
LAB_82d8103c:
          bVar10 = true;
        }
        else {
LAB_82d81010:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x57a8);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d8103c;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bbe & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 7) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x57f4);
        if (*(int *)((int)piVar8 + iVar18 + 0x57f8) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d810c8;
LAB_82d810f4:
          bVar10 = true;
        }
        else {
LAB_82d810c8:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x57f8);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d810f4;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bbf & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 6) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x5844);
        if (*(int *)((int)piVar8 + iVar18 + 0x5848) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d81180;
LAB_82d811ac:
          bVar10 = true;
        }
        else {
LAB_82d81180:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x5848);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d811ac;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bc0 & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 5) {
        iVar18 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar18 + 0x5894);
        if (*(int *)((int)piVar8 + iVar18 + 0x5898) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d81238;
LAB_82d81264:
          bVar10 = true;
        }
        else {
LAB_82d81238:
          iVar18 = *(int *)((int)piVar8 + iVar18 + 0x5898);
          if (((iVar18 == 2) && (*piVar17 != -1)) || ((iVar18 == 3 && (*piVar17 != 0))))
          goto LAB_82d81264;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar18 = *(int *)((int)((uVar24 + 0x1bc1 & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar18 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar18 + 0x1e0) = *(uint *)(iVar18 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      if (iVar13 != 4) {
        iVar13 = (int)((uVar24 + (uVar24 & 0x3fffffff) * 4 & 0xffffffff) << 4);
        piVar17 = (int *)((int)piVar8 + iVar13 + 0x58e4);
        if (*(int *)((int)piVar8 + iVar13 + 0x58e8) == 1) {
          if ((uVar19 & 1) == 0) {
            DAT_8335645c = uVar19 | 1;
            DAT_83356458 = -1;
            uVar19 = DAT_8335645c;
          }
          if (*piVar17 == DAT_83356458) goto LAB_82d812f0;
LAB_82d8131c:
          bVar10 = true;
        }
        else {
LAB_82d812f0:
          iVar13 = *(int *)((int)piVar8 + iVar13 + 0x58e8);
          if (((iVar13 == 2) && (*piVar17 != -1)) || ((iVar13 == 3 && (*piVar17 != 0))))
          goto LAB_82d8131c;
          bVar10 = false;
        }
        if (!bVar10) {
          iVar13 = *(int *)((int)((uVar24 + 0x1bc2 & 0xffffffff) << 2) + (int)piVar8);
          *(float *)(iVar13 + 0x1c8) = (float)dVar31;
          *(uint *)(iVar13 + 0x1e0) = *(uint *)(iVar13 + 0x1e0) | 2;
          uVar19 = DAT_8335645c;
        }
      }
      uVar24 = uVar24 + 8;
    } while ((int)uVar24 < 0x10);
  }
  FUN_82efd1fc();
  FUN_82efc920();
  return;
}

