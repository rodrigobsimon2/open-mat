// rea decompile_all
// name: FUN_82c9ecf8
// address: 0x82c9ecf8
// body: available
// range: 0x82c9ecf8-0x82c9f6c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c9f6c0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82c9ecf8(void)

{
  byte bVar1;
  char cVar2;
  float fVar3;
  float *pfVar4;
  undefined4 *puVar5;
  float fVar6;
  short sVar7;
  undefined2 uVar8;
  undefined8 in_r0;
  int *piVar11;
  int iVar12;
  int *piVar13;
  longlong lVar9;
  undefined8 uVar10;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  undefined8 uVar18;
  ulonglong uVar19;
  byte bVar21;
  uint uVar20;
  code *pcVar22;
  code *pcVar23;
  code *pcVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  undefined8 uVar28;
  undefined1 in_vs32 [16];
  undefined1 auVar29 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar30 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar31 [16];
  int in_register_00010310;
  int in_register_00010314;
  int in_register_00010318;
  int in_vr49;
  int in_register_00010320;
  int in_register_00010324;
  int in_register_00010328;
  int in_vr50;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined1 auVar32 [16];
  float fVar33;
  float fVar34;
  short local_4e0;
  undefined2 local_4de;
  int local_4dc;
  undefined1 local_4d0 [8];
  longlong local_4c8;
  undefined4 local_4c0;
  ulonglong local_4b8;
  undefined1 local_4b0 [8];
  uint local_4a8;
  undefined4 uStack_4a4;
  ulonglong local_4a0;
  ulonglong local_498;
  float local_490 [4];
  float local_480 [4];
  undefined1 auStack_470 [48];
  undefined1 auStack_440 [60];
  undefined4 local_404;
  undefined1 auStack_400 [64];
  int local_3c0 [16];
  int aiStack_380 [16];
  int aiStack_340 [16];
  int aiStack_300 [32];
  int aiStack_280 [16];
  int aiStack_240 [16];
  int aiStack_200 [16];
  int aiStack_1c0 [16];
  int aiStack_180 [16];
  int aiStack_140 [16];
  int aiStack_100 [64];
  
  piVar11 = (int *)FUN_82efc8d0();
  if ((((((DAT_8333ac64 != '\0') && (piVar11[0x199e] == 0)) && (piVar11[0x1bd0] == 0)) &&
       ((*(int *)(piVar11[0x1bce] + 0xe10) != 2 && (iVar12 = func_0x82ba4bd8(), iVar12 != 0)))) &&
      (iVar12 = (**(code **)(*piVar11 + 0x128))(piVar11), iVar12 != 0)) &&
     (iVar12 = func_0x82b97648(piVar11), iVar12 != 0)) {
    piVar13 = (int *)func_0x82ba4bd8(piVar11);
    dVar25 = (double)(**(code **)(*piVar13 + 0x30))(piVar13,0x20);
    iVar12 = func_0x82ba4bd8(piVar11);
    if (dVar25 <= (double)*(float *)(iVar12 + 0x30)) {
      func_0x822c1278(piVar11,(ulonglong)(uint)piVar11[0x1bb9] + 0x330);
      iVar12 = func_0x82b7ac40();
      if (iVar12 != 0) {
        lVar9 = func_0x82ba4bd8(piVar11);
        iVar12 = func_0x82b9c870(piVar11,lVar9 + 0x330);
        local_4dc = iVar12;
        if (iVar12 != 0) {
          uVar10 = (**(code **)(*piVar11 + 0x128))(piVar11);
          piVar13 = (int *)func_0x82d62e58(uVar10,1);
          if (((piVar13 == (int *)0x0) || (*piVar13 == 0)) ||
             ((piVar13[0x10] == 0 || (iVar14 = func_0x82efa298(piVar11[0xc10]), iVar14 != 0)))) {
            FUN_82efca20(local_3c0,0,0x300);
            iVar14 = func_0x82ba5760(piVar11,1);
            if (iVar14 == 0) {
              iVar14 = func_0x82ba5760(piVar11,2);
              if (iVar14 == 0) goto LAB_82c9f6a8;
              local_4c0 = 0x3e000;
              iVar17 = 0x17;
              iVar14 = 2;
              pcVar24 = (code *)&SUB_82cfa280;
              pcVar23 = (code *)&SUB_82cfa1e0;
              pcVar22 = (code *)&SUB_82cfa050;
            }
            else {
              iVar17 = 0x16;
              iVar14 = 1;
              local_4c0 = 0xf8;
              pcVar24 = (code *)&SUB_82cfa230;
              pcVar23 = (code *)&SUB_82cfa190;
              pcVar22 = (code *)&SUB_82cfa000;
            }
            if ((((DAT_83574a08 != 0) &&
                 (iVar15 = (**(code **)(*piVar11 + 0xbc))(piVar11), -1 < iVar15)) && (iVar15 < 10))
               && (*(int *)((iVar15 + 0x5f) * 4 + DAT_83574a08) != 0)) {
              iVar15 = (**(code **)(*piVar11 + 0xbc))(piVar11);
              if ((iVar15 < 0) || (9 < iVar15)) {
                iVar15 = 0;
              }
              else {
                iVar15 = *(int *)((iVar15 + 0x5f) * 4 + DAT_83574a08);
              }
              if (*(int *)(iVar15 + 0xbf4) != 0) {
                iVar15 = (**(code **)(*piVar11 + 0xbc))(piVar11);
                if ((iVar15 < 0) || (9 < iVar15)) {
                  iVar15 = 0;
                }
                else {
                  iVar15 = *(int *)((iVar15 + 0x5f) * 4 + DAT_83574a08);
                }
                func_0x8228dcf8(*(int *)(iVar15 + 0xbf4),auStack_440,
                                *(undefined4 *)(*(int *)(iVar15 + 0xbf4) + 0x158));
                func_0x8228dcf8(piVar11[0x2fd],auStack_400,*(undefined4 *)(piVar11[0x2fd] + 0x158));
                auVar32 = vectorSplatImmediateSignedWord128(1);
                vectorSplatImmediateSignedWord128(0);
                local_4de = 0;
                local_4b8 = CONCAT44(local_4d0,local_4b8._4_4_);
                altv207_13(in_vs32,in_vs43);
                altv207_13(in_vs32,in_vs42);
                auVar31 = vectorConvertFromSignedFixedPoint128(auVar32,1);
                local_4e0 = 0;
                dVar25 = 0.0;
                lVar9 = 0;
                iVar16 = (int)in_r0;
                pfVar4 = (float *)((uint)(local_4d0 + iVar16) & 0xfffffff0);
                *pfVar4 = in_register_000103d0 - in_register_000103c0;
                pfVar4[1] = in_register_000103d4 - in_register_000103c4;
                pfVar4[2] = in_register_000103d8 - in_register_000103c8;
                pfVar4[3] = in_vr61 - in_vr60;
                altv207_13(in_vs32,in_vs63);
                puVar5 = (undefined4 *)((uint)(local_4b0 + iVar16) & 0xfffffff0);
                *puVar5 = in_register_000103a0;
                puVar5[1] = in_register_000103a4;
                puVar5[2] = in_register_000103a8;
                puVar5[3] = in_vr58;
                altv207_13(in_vs32,in_vs56);
                fVar33 = auVar32._0_4_ * auVar32._0_4_ + auVar32._4_4_ * auVar32._4_4_ +
                         auVar32._8_4_ * auVar32._8_4_;
                auVar30 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
                auVar29 = vectorMultiplyAddFloatingPoint(in_vs32,auVar30,in_vs32);
                vectorConditionalSelect(auVar29,in_vs43,in_vs41);
                pfVar4 = (float *)((uint)(local_4d0 + iVar16) & 0xfffffff0);
                *pfVar4 = fVar33 * auVar31._0_4_;
                pfVar4[1] = fVar33 * auVar31._4_4_;
                pfVar4[2] = fVar33 * auVar31._8_4_;
                pfVar4[3] = fVar33 * auVar31._12_4_;
                local_4c8 = (ulonglong)local_4a8 << 0x20;
                iVar16 = func_0x82d62f28(uVar10,auStack_470,1,&local_4e0,&local_4de,0);
                if (iVar16 != 0) {
                  fVar33 = *(float *)(((uint)(local_4d0 + (int)in_r0) & 0xfffffff0) + 4);
                  fVar34 = *(float *)(((uint)(local_4d0 + (int)in_r0) & 0xfffffff0) + 8);
                  uVar28 = 0x3ff0000000000000;
                  dVar27 = 0.01745329238474369;
                  do {
                    uVar8 = local_4de;
                    sVar7 = local_4e0;
                    iVar16 = (*pcVar24)(local_4de);
                    bVar1 = *(byte *)(iVar12 + 0x24) & 0x1f;
                    if (iVar16 == 0) {
                      if ((bVar1 == 2) || (bVar1 == 3)) {
                        iVar12 = func_0x82cfa190(sVar7);
                        if (iVar12 == 0) {
                          if (sVar7 == 0x2b) {
                            piVar13 = aiStack_340;
                            iVar12 = 1;
                          }
                          else {
                            iVar12 = func_0x82cfa000(sVar7);
                            if (iVar12 == 0) {
                              iVar12 = func_0x82cfa230(sVar7);
                              if (iVar12 == 0) {
                                iVar12 = func_0x82cfa0a0(sVar7);
                                if (iVar12 == 0) {
                                  iVar12 = func_0x82cfa1e0(sVar7);
                                  if (iVar12 == 0) {
                                    if (sVar7 == 0x35) {
                                      piVar13 = aiStack_1c0;
                                      iVar12 = 2;
                                    }
                                    else {
                                      iVar12 = func_0x82cfa050(sVar7);
                                      if (iVar12 == 0) {
                                        iVar12 = func_0x82cfa280(sVar7);
                                        if (iVar12 == 0) {
                                          iVar12 = func_0x82cfa118(sVar7);
                                          if (iVar12 == 0) {
                                            iVar12 = func_0x82cf9e98(sVar7);
                                            if (iVar12 == 0) goto LAB_82c9f4f8;
                                            piVar13 = aiStack_140;
                                            iVar12 = 0;
                                          }
                                          else {
                                            piVar13 = aiStack_100;
                                            iVar12 = 4;
                                          }
                                        }
                                        else {
                                          piVar13 = aiStack_180;
                                          iVar12 = 2;
                                        }
                                      }
                                      else {
                                        piVar13 = aiStack_200;
                                        iVar12 = 2;
                                      }
                                    }
                                  }
                                  else {
                                    piVar13 = aiStack_240;
                                    iVar12 = 2;
                                  }
                                }
                                else {
                                  piVar13 = aiStack_280;
                                  iVar12 = 3;
                                }
                              }
                              else {
                                piVar13 = aiStack_300;
                                iVar12 = 1;
                              }
                            }
                            else {
                              piVar13 = aiStack_380;
                              iVar12 = 1;
                            }
                          }
                        }
                        else {
                          piVar13 = local_3c0;
                          iVar12 = 1;
                        }
                        iVar16 = (*pcVar23)(uVar8);
                        if (iVar16 == 0) {
                          iVar16 = (*pcVar22)(uVar8);
                          if (iVar16 == 0) goto LAB_82c9f4f8;
                          piVar13[1] = 1;
                          altv207_13(auVar29,in_vs43);
                          piVar13[8] = in_register_00010310;
                          piVar13[9] = in_register_00010314;
                          piVar13[10] = in_register_00010318;
                          piVar13[0xb] = in_vr49;
                        }
                        else {
                          *piVar13 = 1;
                          altv207_13(auVar29,in_vs43);
                          piVar13[4] = in_register_00010320;
                          piVar13[5] = in_register_00010324;
                          piVar13[6] = in_register_00010328;
                          piVar13[7] = in_vr50;
                        }
                        uVar20 = 0;
                        do {
                          if (*piVar13 == 0) goto LAB_82c9f4f8;
                          uVar20 = uVar20 + 1;
                          piVar13 = piVar13 + 1;
                        } while (uVar20 < 2);
                        cVar2 = *(char *)(piVar11 + 0x199c);
                        *(byte *)(piVar11 + 0x199c) = cVar2 + 1U;
                        bVar1 = DAT_8333ac6a;
                        if (*(int *)(iVar15 + 0x38bc) != 0) {
                          bVar1 = DAT_8333ac6b;
                        }
                        local_4a0 = (ulonglong)bVar1;
                        if ((double)local_4a0 <= (double)(byte)(cVar2 + 1U)) {
                          if ((iVar12 == 0) ||
                             (iVar17 = func_0x82ba5760(iVar15,iVar12), iVar17 != 0)) {
                            iVar17 = func_0x82ba4bd8(iVar15);
                            if (iVar17 != 0) {
                              lVar9 = func_0x82ba4bd8(iVar15);
                              iVar17 = func_0x82b9c870(iVar15,lVar9 + 0x330);
                              if (iVar17 != 0) {
                                bVar1 = *(byte *)(local_4dc + 0x24) & 0x1f;
                                if (bVar1 != 2) {
                                  if (bVar1 != 3) goto LAB_82c9f648;
                                  uVar20 = (uint)LZCOUNT((*(byte *)(iVar17 + 0x24) & 0x1f) - 2) >> 5
                                  ;
                                  goto LAB_82c9f620;
                                }
                                bVar1 = *(byte *)(iVar17 + 0x24) & 0x1f;
                                if (bVar1 < 4) {
                                  if (bVar1 == 3) goto LAB_82c9f628;
                                  if (bVar1 == 2) {
                                    uVar20 = (uint)LZCOUNT(iVar14 - iVar12) >> 5;
                                    goto LAB_82c9f620;
                                  }
                                }
                                else if ((0x11 < bVar1) && (bVar1 < 0x14)) goto LAB_82c9f628;
                              }
                            }
                          }
                          else {
                            uVar10 = 0xf8;
                            if (iVar12 != 1) {
                              uVar10 = 0x3e000;
                            }
                            func_0x82be6c68(uVar28,uVar28,dVar25,*(undefined4 *)(iVar15 + 0xbb4),3,
                                            0x1b,0,8,uVar10);
                          }
LAB_82c9f648:
                          if ((double)(float)piVar11[0x1999] < dVar25) {
                            uVar20 = (uint)DAT_8333ac6e;
                            piVar11[0x1999] = (int)(float)uVar20;
                            piVar11[0x199a] = (int)(float)uVar20;
                            piVar11[0x199b] = DAT_8333ac70;
                          }
                          func_0x82be6c68(uVar28,uVar28,dVar25,piVar11[0x2ed],3,0x1b,0,8,local_4c0);
                        }
                        else if (((iVar12 == 1) || (iVar12 == 2)) &&
                                (iVar16 = func_0x82ba5760(iVar15,iVar12), iVar16 == 0)) {
                          uVar18 = 0xf8;
                          if (iVar12 != 1) {
                            uVar18 = 0x3e000;
                          }
                          func_0x82be6c68(uVar28,uVar28,dVar25,*(undefined4 *)(iVar15 + 0xbb4),3,
                                          0x1b,0,8,uVar18);
                          goto LAB_82c9f4f8;
                        }
                        piVar11[0x199d] = 1;
                        break;
                      }
                    }
                    else if (((bVar1 == 2) || ((*(byte *)(iVar12 + 0x24) & 0x1f) == 0)) ||
                            (bVar1 == 1)) {
                      iVar16 = func_0x82cf9e98(sVar7);
                      if ((iVar16 == 0) || (sVar7 == 0x20)) {
                        iVar16 = func_0x82cf9f60(sVar7);
                        if ((iVar16 == 0) &&
                           ((iVar16 = func_0x82cf9fb0(sVar7), iVar16 == 0 &&
                            (iVar16 = func_0x82cfa410(sVar7), iVar16 == 0)))) goto LAB_82c9f4f8;
                        uVar19 = (ulonglong)DAT_8333ac67;
                        local_498 = uVar19;
                      }
                      else if ((*(byte *)(iVar12 + 0x24) & 0x1f) == 2) {
                        uVar19 = (ulonglong)DAT_8333ac65;
                        local_4b8 = uVar19;
                      }
                      else {
                        uVar19 = (ulonglong)DAT_8333ac66;
                        local_4b8 = uVar19;
                      }
                      dVar26 = (double)FUN_82efdc58((double)(float)((double)uVar19 * dVar27));
                      altv207_13(auVar29,in_vs43);
                      fVar3 = in_register_00010380 * 0.0 + fVar33 * in_register_00010384 +
                              fVar34 * in_register_00010388;
                      pfVar4 = (float *)((int)local_490 + (int)in_r0 & 0xfffffff0);
                      *pfVar4 = fVar3;
                      pfVar4[1] = fVar3;
                      pfVar4[2] = fVar3;
                      pfVar4[3] = fVar3;
                      if ((-(float)dVar26 <= local_490[0]) &&
                         (-1 < *(int *)((iVar17 + 0x54) * 4 + piVar11[0x2fd]))) {
                        func_0x8228dcf8(piVar11[0x2fd],auStack_440);
                        fVar6 = DAT_8333ac74 * DAT_8333ac74;
                        altv207_13(auVar29,in_vs43);
                        altv207_13(auVar29,auVar30);
                        pfVar4 = (float *)((uint)(local_4b0 + (int)in_r0) & 0xfffffff0);
                        *pfVar4 = in_register_00010350 - in_register_00010360;
                        pfVar4[1] = in_register_00010354 - in_register_00010364;
                        pfVar4[2] = in_register_00010358 - in_register_00010368;
                        pfVar4[3] = in_vr53 - in_vr54;
                        uStack_4a4 = local_404;
                        altv207_13(auVar29,in_vs40);
                        fVar3 = auVar32._0_4_ * auVar32._0_4_ + auVar32._4_4_ * auVar32._4_4_ +
                                auVar32._8_4_ * auVar32._8_4_;
                        pfVar4 = (float *)((int)local_480 + (int)in_r0 & 0xfffffff0);
                        *pfVar4 = fVar3;
                        pfVar4[1] = fVar3;
                        pfVar4[2] = fVar3;
                        pfVar4[3] = fVar3;
                        if (local_480[0] <= fVar6) {
                          bVar21 = *(char *)((int)piVar11 + 0x6671) + 1;
                          *(byte *)((int)piVar11 + 0x6671) = bVar21;
                          bVar1 = DAT_8333ac68;
                          if (*(int *)(iVar15 + 0x38bc) != 0) {
                            bVar1 = DAT_8333ac69;
                          }
                          if (bVar1 <= bVar21) {
                            if ((*(byte *)(iVar12 + 0x24) & 0x1f) != 2) {
                              uVar20 = *(uint *)(local_4dc + 0x28) >> 1 & 1;
LAB_82c9f620:
                              if (uVar20 == 0) goto LAB_82c9f648;
                            }
LAB_82c9f628:
                            piVar11[0x1bd0] = 1;
                            *(undefined4 *)(piVar11[0x1bce] + 0xe14) = 0;
                            bVar1 = DAT_8333ac6d;
                            iVar12 = piVar11[0x1bce];
                            *(undefined4 *)(iVar12 + 0xe2c) = 0xf4;
                            *(uint *)(iVar12 + 0xe34) = (uint)bVar1;
                            goto LAB_82c9f648;
                          }
                        }
                      }
                    }
LAB_82c9f4f8:
                    lVar9 = lVar9 + 1;
                    iVar16 = func_0x82d62f28(uVar10,auStack_470,1,&local_4e0,&local_4de,lVar9);
                    iVar12 = local_4dc;
                  } while (iVar16 != 0);
                }
              }
            }
          }
          else {
            piVar11[0x199e] = 1;
          }
        }
      }
    }
  }
LAB_82c9f6a8:
  FUN_82efc920();
  return;
}

