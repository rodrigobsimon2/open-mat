// rea decompile_all
// name: FUN_82d691a8
// address: 0x82d691a8
// body: available
// range: 0x82d691a8-0x82d69603 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 371def5403a640e74cc7d984e22e05cf26d85fb18290b2a9658c33b742ae0e70
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d69600 to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_cylinder_helpers_probe/seeds.tsv (sha256 9d83f48ea9c110742b65dafa817f4f9e53050788059c074c70bea92d4d4ea31f: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d691a8(undefined8 param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  longlong lVar9;
  double dVar10;
  double dVar11;
  
  piVar3 = (int *)FUN_82efc8fc();
  if (((DAT_83574a08 == 0) || (iVar4 = (**(code **)(*piVar3 + 0xbc))(), iVar4 < 0)) || (9 < iVar4))
  {
    uVar8 = 0;
  }
  else {
    uVar8 = (ulonglong)*(uint *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
  }
  bVar1 = false;
  bVar2 = false;
  iVar4 = (int)uVar8;
  if ((uVar8 != 0) && (*(int *)(iVar4 + 0x3d04) != 0)) {
    iVar5 = *(int *)(iVar4 + 0x3d0c);
    if (iVar5 < 0x21) {
      if (iVar5 < 0x1e) {
        if ((iVar5 - 2U < 5) &&
           (((((iVar5 == 3 || (iVar5 != 4)) && (uVar8 != 0xffffffffffffa9c2)) &&
             ((*(short *)(iVar4 + 0x5642) == 4 && (*(short *)(iVar4 + 0x5644) != 0xc)))) &&
            (*(short *)(iVar4 + 0x5646) != 0x16)))) {
          bVar2 = true;
        }
      }
      else {
LAB_82d692a0:
        bVar1 = true;
      }
    }
    else if ((0x22 < iVar5) && (iVar5 < 0x25)) goto LAB_82d692a0;
  }
  lVar9 = (ulonglong)(uint)piVar3[0x1bb9] + 0x294;
  iVar5 = func_0x82c1ec00(lVar9);
  if (iVar5 == 0) {
    iVar5 = func_0x82c1ec60(lVar9);
    if (iVar5 == 0) {
      iVar5 = func_0x82c1ea80(lVar9);
      if (iVar5 == 0) {
        if (bVar1) {
          dVar10 = (double)DAT_8333aa50;
        }
        else if (bVar2) {
          dVar10 = (double)DAT_8333aa18;
        }
        else {
          iVar5 = func_0x829f68d8(piVar3);
          if (iVar5 == 0) {
            dVar10 = (double)DAT_8333aa30;
          }
          else {
            iVar5 = func_0x82c629a0(piVar3);
            if (iVar5 == 0) {
              dVar10 = (double)DAT_8333aa34;
            }
            else {
              iVar5 = func_0x82c5f5c0(piVar3);
              if (iVar5 == 0) {
                iVar5 = piVar3[0xf41];
                if (iVar5 != 0) {
                  if (piVar3[0xf43] == 0x1e) {
                    dVar10 = (double)DAT_8333aa40;
                    goto LAB_82d69568;
                  }
                  if (iVar5 != 0) {
                    if ((piVar3[0xf43] == 0x1f) || (piVar3[0xf43] == 0x23)) {
                      dVar10 = (double)DAT_8333aa44;
                      goto LAB_82d69568;
                    }
                    if (iVar5 != 0) {
                      if ((piVar3[0xf43] == 0x20) || (piVar3[0xf43] == 0x24)) {
                        iVar5 = func_0x82d68000(piVar3);
                        if (iVar5 == 0) {
                          dVar10 = (double)DAT_8333aa48;
                        }
                        else {
                          dVar10 = (double)DAT_8333aa4c;
                        }
                        goto LAB_82d69568;
                      }
                      if ((iVar5 != 0) && (iVar5 = func_0x82c1e6d8(piVar3[0xf43]), iVar5 != 0)) {
                        dVar10 = (double)DAT_8333aa24;
                        if ((((uVar8 != 0) && (iVar5 = func_0x822c2840(piVar3), iVar5 != 0)) &&
                            (((*(short *)(iVar5 + 10) == 0x25f || (*(short *)(iVar5 + 10) == 0x26b))
                             && (iVar5 = func_0x822c2840(uVar8), iVar5 != 0)))) &&
                           ((*(short *)(iVar5 + 10) == 0x25f || (*(short *)(iVar5 + 10) == 0x26b))))
                        {
                          dVar10 = (double)DAT_8333aa38;
                        }
                        goto LAB_82d69568;
                      }
                    }
                  }
                }
                if ((piVar3 == (int *)0xffffa9c2) || (*(short *)(piVar3 + 0x1590) != 5)) {
                  iVar5 = piVar3[0xe65];
                  if ((uVar8 != 0) &&
                     ((*(int *)(iVar4 + 0x3d04) != 0 &&
                      (iVar6 = func_0x82c1e6d8(*(undefined4 *)(iVar4 + 0x3d0c)), iVar6 != 0)))) {
                    iVar5 = 1;
                  }
                  if ((param_2 == 0) && (iVar5 != 0)) {
                    dVar10 = (double)DAT_8333aa20;
                  }
                  else {
                    iVar5 = func_0x822c2840(piVar3);
                    if ((iVar5 == 0) ||
                       (((*(short *)(iVar5 + 4) != 4 || (*(short *)(iVar5 + 6) == 0xc)) ||
                        (*(short *)(iVar5 + 8) == 0x16)))) {
                      if ((piVar3 == (int *)0xffffa9c2) || (*(short *)((int)piVar3 + 0x5642) != 3))
                      {
                        iVar5 = func_0x82b96990(piVar3);
                        if (iVar5 == 0) {
                          dVar10 = (double)DAT_8333aa0c;
                        }
                        else {
                          dVar10 = (double)DAT_8333aa3c;
                        }
                      }
                      else {
                        dVar10 = (double)DAT_8333aa1c;
                      }
                    }
                    else {
                      dVar10 = (double)DAT_8333aa10;
                    }
                  }
                }
                else if (param_2 == 0) {
                  dVar10 = (double)DAT_8333aa24;
                }
                else {
                  dVar10 = (double)DAT_8333aa2c;
                }
              }
              else {
                iVar5 = func_0x82ba4fe8(piVar3);
                if (iVar5 == 0) {
                  dVar10 = (double)DAT_8333aa28;
                }
                else {
                  dVar10 = (double)DAT_8333aa14;
                }
              }
            }
          }
        }
      }
      else {
        dVar10 = 40.0;
      }
    }
    else {
      dVar10 = 60.0;
    }
  }
  else {
    dVar10 = 60.0;
  }
LAB_82d69568:
  if (((DAT_8333a4b0 != 0) && (piVar3[0x1b74] != 0)) && (0 < piVar3[0xe5b])) {
    dVar10 = (double)(DAT_8333a4b8 * DAT_8333a894);
  }
  dVar11 = (double)(float)((double)(float)piVar3[0xe2b] + dVar10);
  if ((double)(float)((double)(float)piVar3[0xe2b] + dVar10) < 0.0) {
    dVar11 = 0.0;
  }
  uVar7 = (ulonglong)((uint)piVar3[0x376] >> 0x14) & 0x1f;
  if (uVar8 != 0) {
    uVar8 = (ulonglong)(*(uint *)(iVar4 + 0xdd8) >> 0x14) & 0x1f;
    iVar4 = FUN_82d672d0(uVar8);
    iVar5 = FUN_82d672d0(uVar7);
    if (iVar4 < iVar5) {
      uVar7 = uVar8;
    }
  }
  dVar10 = (double)func_0x82ee6d78(uVar7);
  FUN_82efc94c((double)(float)(dVar10 * dVar11));
  return;
}

