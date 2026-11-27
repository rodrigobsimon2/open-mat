// rea decompile_all
// name: FUN_82d9d840
// address: 0x82d9d840
// body: available
// range: 0x82d9d840-0x82d9dadf inclusive
// range: 0x82d9db28-0x82d9db97 inclusive
// range: 0x82d9dbc0-0x82d9de5f inclusive
// range: 0x82d9dea4-0x82d9dfe3 inclusive
// range: 0x82d9e02c-0x82d9e1ef inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d9e1ec to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d9d840(void)

{
  int iVar1;
  int iVar2;
  ushort *puVar3;
  char cVar6;
  int iVar4;
  int iVar5;
  undefined4 uVar7;
  ushort uVar8;
  short *psVar10;
  longlong lVar9;
  uint uVar11;
  int iVar12;
  undefined4 uVar13;
  float fVar14;
  short sVar15;
  double dVar16;
  double dVar17;
  undefined1 local_1f0 [8];
  undefined1 local_1e8 [8];
  undefined4 local_1e0;
  float local_1dc;
  undefined2 local_1d8;
  char cStack_1d6;
  undefined1 uStack_1d5;
  undefined4 local_1d4;
  float local_1d0;
  undefined4 local_1cc;
  int local_1c8;
  float local_1c4;
  undefined **local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  float local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  float local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  float local_150;
  undefined4 local_14c;
  undefined4 local_148;
  float local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  longlong local_110;
  undefined1 auStack_100 [256];
  
  iVar1 = FUN_82efc8d0();
  uVar13 = 0x1a;
  if (DAT_83574a68 != 0) {
    uVar13 = *(undefined4 *)(DAT_83574a68 + 0x100);
  }
  local_1bc = func_0x8279c6c8();
  func_0x8279d358(uVar13);
  if (*(int *)(iVar1 + 0x60) == 0) {
    *(undefined4 *)(iVar1 + 0x60) = 1;
    func_0x82d9d140(iVar1 + 0x2c);
    func_0x82d9d190(iVar1 + 0x3c);
    fVar14 = 0.0;
    dVar17 = 0.0;
    if (0 < *(int *)(iVar1 + 0x58)) {
      iVar12 = 0;
      dVar16 = 50.0;
      do {
        local_1d0 = (float)dVar16;
        local_1d4 = (float)dVar17;
        psVar10 = (short *)(*(int *)(iVar1 + 0x50) + iVar12);
        local_1cc = CONCAT22(0xffff,local_1cc._2_2_);
        local_1c8 = 0;
        local_1e0 = (int)*psVar10;
        local_1c4 = (float)(longlong)psVar10[1];
        local_1d8 = (undefined2)((uint)local_1c4 >> 0x10);
        cStack_1d6 = (char)((uint)local_1c4 >> 8);
        uStack_1d5 = SUB41(local_1c4,0);
        local_1dc = fVar14;
        func_0x82d9d5d0(iVar1 + 0x2c,&local_1e0);
        fVar14 = (float)((int)fVar14 + 1);
        iVar12 = iVar12 + 4;
      } while ((int)fVar14 < *(int *)(iVar1 + 0x58));
    }
    iVar12 = 0;
    local_1b8 = *(undefined4 *)(DAT_83574a68 + 0x80);
    uVar13 = *(undefined4 *)(DAT_83574a68 + 0x7c);
    if (0 < *(int *)(iVar1 + 0x5c)) {
      local_1c0 = &PTR_DAT_833374c8;
      do {
        psVar10 = (short *)(iVar12 * 0xe + *(int *)(iVar1 + 0x54));
        iVar2 = func_0x82d9b938(iVar1,psVar10);
        if (iVar2 == 0) goto LAB_82d9e1c4;
        local_110 = (longlong)psVar10[4];
        uVar7 = *(undefined4 *)(psVar10 + 2);
        lVar9 = (longlong)*(char *)(psVar10 + 5) + 1;
        sVar15 = psVar10[1];
        local_1c8 = (int)lVar9 - ((int)*(char *)(psVar10 + 5) + (uint)(lVar9 == 0));
        cStack_1d6 = (char)((uint)uVar7 >> 0x18);
        cVar6 = cStack_1d6;
        uStack_1d5 = (undefined1)((uint)uVar7 >> 0x10);
        local_1d4._0_2_ = (undefined2)uVar7;
        local_1dc = (float)local_110;
        local_1e0 = CONCAT22(sVar15,*psVar10);
        local_1d0 = (float)CONCAT13(*(char *)(psVar10 + 6),local_1d0._1_3_);
        local_1d4._2_2_ = 0xffff;
        local_1cc = 0;
        local_1d8 = 0;
        if (*psVar10 == -1) {
          if (cStack_1d6 == '\n') {
            local_1a0 = (float)dVar17;
            local_1b0 = 0;
            local_194 = (float)dVar17;
            local_1ac = 0;
            local_1a8 = 0;
            local_1a4 = 0xffffffff;
            local_19c = 0;
            local_198 = 0;
            local_190 = 8;
            local_18c = 1;
            local_188 = 0;
            local_184 = 0xffffffff;
            local_180 = 0;
            local_17c = 0;
            local_178 = 0;
            local_174 = 0xffffffff;
            local_170 = 0xffffffff;
            local_16c = 0xffffffff;
            local_168 = 0;
            local_164 = 0;
            puVar3 = (ushort *)func_0x82d9acc0(uVar13,sVar15);
            lVar9 = 0;
            local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
            if (puVar3 == (ushort *)0x0) goto LAB_82d9e1c4;
            func_0x8279ff18(local_1f0,8,puVar3 + 2,4);
            switch(uStack_1d5) {
            case 0x34:
            case 0x35:
            case 0x37:
              lVar9 = 0;
              break;
            case 0x36:
            case 0x38:
              lVar9 = 2;
              break;
            case 0x41:
            case 0x42:
            case 0x44:
              lVar9 = 1;
              break;
            case 0x43:
            case 0x45:
              lVar9 = 3;
            }
            uVar11 = (uint)*puVar3;
            if ((short)*puVar3 < 0xca) {
              uVar7 = *(undefined4 *)((int)&PTR_DAT_83337488 + (int)(lVar9 << 2));
              goto LAB_82d9dc48;
            }
            if (uVar11 < 0xe0) {
              if (uVar11 < 0xde) {
                switch(uVar11) {
                case 0xca:
                case 0xcb:
                case 0xd2:
                case 0xd3:
                  break;
                default:
                  goto switchD_82d9db94_caseD_cc;
                }
              }
switchD_82d9db94_caseD_ca:
              uVar7 = *(undefined4 *)((int)(lVar9 << 2) + (int)local_1c0);
LAB_82d9dc48:
              func_0x8279ffc8(local_1f0,8,uVar7);
            }
            else {
              if ((uVar11 - 0xf4 < 8) &&
                 ((((uVar11 == 0xf4 || (uVar11 == 0xf5)) || (uVar11 == 0xf6)) ||
                  ((uVar11 == 0xf7 || ((uVar11 != 0xf8 && (uVar11 != 0xf9))))))))
              goto switchD_82d9db94_caseD_ca;
switchD_82d9db94_caseD_cc:
              uVar8 = puVar3[1];
              if ((longlong)(short)uVar8 !=
                  ((longlong)((int)(short)uVar8 >> 1) +
                   (ulonglong)((short)uVar8 < 0 && (uVar8 & 1) != 0) & 0x7fffffff) << 1) {
                uVar7 = *(undefined4 *)((int)(lVar9 << 2) + -0x7ccc8b58);
                goto LAB_82d9dc48;
              }
              if (((int)lVar9 == 0) || ((int)lVar9 == 2)) {
                uVar7 = *(undefined4 *)((int)&PTR_DAT_833374ac + (int)(lVar9 << 2));
                goto LAB_82d9dc48;
              }
            }
            iVar2 = FUN_82ef1738(DAT_83577768,local_1f0,
                                 *(undefined4 *)(*(int *)(iVar1 + 100) + 0x7248));
            local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
            if (iVar2 != 0) {
              if (*(int *)(iVar2 + 0x18) == 0) {
                if (*(undefined4 **)(iVar2 + 0x1c) != (undefined4 *)0x0) {
                  func_0x82d9c8f0(auStack_100,&local_1b0,**(undefined4 **)(iVar2 + 0x1c));
                }
              }
              else {
                func_0x82b7fe00(auStack_100,&local_1b0,
                                *(undefined4 *)(*(int *)(iVar2 + 0x18) + 0x18));
              }
              cVar6 = func_0x82904660(&local_1b0);
              local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
              if (cVar6 != '\0') {
                iVar2 = func_0x82b9c8a8(*(undefined4 *)(iVar1 + 100),&local_1b0);
                local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                if ((iVar2 != 0) &&
                   (local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_), DAT_83577770 != 0)
                   ) {
                  iVar4 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar2 + 0x34));
                  local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                  if (iVar4 != 0) {
                    sVar15 = *(short *)(iVar4 + 0xc);
                    if (sVar15 < 0xd3) {
                      if (sVar15 == 0xd2) {
LAB_82d9dd24:
                        sVar15 = 0xd0;
                      }
                      else if ((sVar15 == 200) || (sVar15 == 0xca)) {
                        sVar15 = 200;
                      }
                      else if (sVar15 == 0xd0) goto LAB_82d9dd24;
                    }
                    else if (sVar15 == 0xd8) {
                      sVar15 = 0xd8;
                    }
                    else if (sVar15 == 0xf0) {
                      sVar15 = 0xf2;
                    }
                    local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                    if (*(short *)(iVar4 + 8) != 0x201) {
                      if (*(short *)(iVar4 + 8) != 0x203) {
                        uVar8 = *puVar3;
                        if (((0xc9 < (short)uVar8) &&
                            ((int)(short)uVar8 +
                             (((int)(short)uVar8 >> 1) +
                             (uint)((short)uVar8 < 0 && ((int)(short)uVar8 & 1U) != 0)) * -2 == 1))
                           && (iVar2 = func_0x82d9ad90(local_1b8,iVar2 + 0x10), iVar2 == 0)) {
                          sVar15 = sVar15 + 1;
                        }
                        goto LAB_82d9e1a0;
                      }
                      func_0x8279fe68(local_1f0,8,puVar3 + 2);
                      func_0x8279ffc8(local_1f0,8,
                                      *(undefined4 *)((int)&PTR_DAT_83337498 + (int)(lVar9 << 2)));
                      iVar5 = FUN_82ef1738(DAT_83577768,local_1f0,
                                           *(undefined4 *)(*(int *)(iVar1 + 100) + 0x7248));
                      local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                      if (iVar5 != 0) {
                        if (*(int *)(iVar5 + 0x18) == 0) {
                          if (*(undefined4 **)(iVar5 + 0x1c) != (undefined4 *)0x0) {
                            func_0x82d9c8f0(auStack_100,&local_1b0,**(undefined4 **)(iVar5 + 0x1c));
                          }
                        }
                        else {
                          func_0x82b7fe00(auStack_100,&local_1b0,
                                          *(undefined4 *)(*(int *)(iVar5 + 0x18) + 0x18));
                        }
                        cVar6 = func_0x82904660(&local_1b0);
                        if (cVar6 != '\0') {
                          iVar2 = func_0x82b9c8a8(*(undefined4 *)(iVar1 + 100),&local_1b0);
                        }
                        if (iVar2 != 0) {
                          local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                          if (DAT_83577770 == 0) goto LAB_82d9e1c4;
                          iVar4 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar2 + 0x34));
                        }
                        local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                        if (iVar4 != 0) {
                          sVar15 = *(short *)(iVar4 + 0xc);
                          switch(sVar15) {
                          case 200:
                          case 0xca:
                            sVar15 = 200;
                          default:
                            uVar8 = *puVar3;
                            break;
                          case 0xd0:
                          case 0xd2:
                            uVar8 = *puVar3;
                            sVar15 = 0xd0;
                            break;
                          case 0xd8:
                            uVar8 = *puVar3;
                            sVar15 = 0xd8;
                          }
                          goto LAB_82d9e170;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
          else {
            if ((cStack_1d6 == '\n') || (*(char *)(psVar10 + 6) == '\0')) goto LAB_82d9e1b8;
            local_150 = (float)dVar17;
            local_160 = 0;
            local_144 = (float)dVar17;
            local_15c = 0;
            local_158 = 0;
            local_154 = 0xffffffff;
            local_14c = 0;
            local_148 = 0;
            local_140 = 8;
            local_13c = 1;
            local_138 = 0;
            local_134 = 0xffffffff;
            local_130 = 0;
            local_12c = 0;
            local_128 = 0;
            local_124 = 0xffffffff;
            local_120 = 0xffffffff;
            local_11c = 0xffffffff;
            local_118 = 0;
            local_114 = 0;
            puVar3 = (ushort *)func_0x82d9acc0(uVar13,sVar15);
            iVar2 = 0;
            local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
            if (puVar3 != (ushort *)0x0) {
              func_0x8279ff18(local_1e8,8,puVar3 + 2,4);
              switch(cVar6) {
              case '4':
              case '5':
              case '7':
                iVar2 = 0;
                break;
              case '6':
              case '8':
                iVar2 = 2;
                break;
              case 'A':
              case 'B':
              case 'D':
                iVar2 = 1;
                break;
              case 'C':
              case 'E':
                iVar2 = 3;
              }
              func_0x8279ffc8(local_1e8,8,(&PTR_DAT_833374b8)[iVar2]);
              iVar2 = FUN_82ef1738(DAT_83577768,local_1e8,
                                   *(undefined4 *)(*(int *)(iVar1 + 100) + 0x7248));
              local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
              if (iVar2 != 0) {
                if (*(int *)(iVar2 + 0x18) == 0) {
                  if (*(undefined4 **)(iVar2 + 0x1c) != (undefined4 *)0x0) {
                    func_0x82d9c8f0(auStack_100,&local_160,**(undefined4 **)(iVar2 + 0x1c));
                  }
                }
                else {
                  func_0x82b7fe00(auStack_100,&local_160,
                                  *(undefined4 *)(*(int *)(iVar2 + 0x18) + 0x18));
                }
                cVar6 = func_0x82904660(&local_160);
                local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                if (cVar6 != '\0') {
                  iVar2 = func_0x82b9c8a8(*(undefined4 *)(iVar1 + 100),&local_160);
                  local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                  if ((iVar2 == 0) ||
                     (local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_),
                     DAT_83577770 == 0)) goto LAB_82d9e1c4;
                  iVar2 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar2 + 0x34));
                  if (iVar2 == 0) goto LAB_82d9e1c4;
                  sVar15 = *(short *)(iVar2 + 0xc);
                  if (sVar15 < 0xd3) {
                    if (sVar15 == 0xd2) {
LAB_82d9e140:
                      sVar15 = 0xd0;
                    }
                    else if ((sVar15 == 200) || (sVar15 == 0xca)) {
                      sVar15 = 200;
                    }
                    else if (sVar15 == 0xd0) goto LAB_82d9e140;
                  }
                  else if (sVar15 == 0xd8) {
                    sVar15 = 0xd8;
                  }
                  else if (sVar15 == 0xf0) {
                    sVar15 = 0xf2;
                  }
                  uVar8 = *puVar3;
LAB_82d9e170:
                  if ((0xc9 < (short)uVar8) &&
                     ((int)(short)uVar8 +
                      (((int)(short)uVar8 >> 1) +
                      (uint)((short)uVar8 < 0 && ((int)(short)uVar8 & 1U) != 0)) * -2 == 1)) {
                    sVar15 = sVar15 + 1;
                  }
LAB_82d9e1a0:
                  iVar2 = func_0x82d9ad40(uVar13,sVar15);
                  local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
                  if (iVar2 != 0) {
                    local_1e0 = CONCAT22(local_1e0._0_2_,*(undefined2 *)(iVar2 + 2));
                    goto LAB_82d9e1b8;
                  }
                }
              }
            }
          }
        }
        else {
LAB_82d9e1b8:
          func_0x82d9d6d8(iVar1 + 0x3c,&local_1e0);
          local_1d4 = (float)CONCAT22(local_1d4._0_2_,local_1d4._2_2_);
        }
LAB_82d9e1c4:
        iVar12 = iVar12 + 1;
      } while (iVar12 < *(int *)(iVar1 + 0x5c));
    }
  }
  func_0x8279d358(local_1bc);
  FUN_82efc920(1);
  return;
}

