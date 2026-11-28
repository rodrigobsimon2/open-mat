// rea decompile_all
// name: FUN_82ceb8a0
// address: 0x82ceb8a0
// body: available
// range: 0x82ceb8a0-0x82cebdb3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ceb8a0(undefined8 param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  int *piVar5;
  int iVar6;
  int *piVar7;
  undefined8 uVar4;
  uint uVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  undefined4 uVar13;
  longlong lVar12;
  
  piVar5 = (int *)FUN_82efc8f4();
  uVar13 = DAT_83574a0c;
  if (param_2 < 0xd8) {
    if (param_2 == 0xd7) {
      return;
    }
    if (param_2 < 0x74) {
      if (param_2 == 0x73) {
        return;
      }
      if (param_2 < 0x6e) {
        if (param_2 == 0x6d) goto LAB_82ceb950;
        if (param_2 == -1) {
          return;
        }
        bVar1 = param_2 == 0x69;
      }
      else {
        bVar1 = param_2 == 0x6f;
      }
    }
    else {
      if (param_2 == 0xcd) {
        return;
      }
      if (param_2 == 0xd1) goto LAB_82ceb950;
      bVar1 = param_2 == 0xd3;
    }
  }
  else if (param_2 < 0x13c) {
    if (param_2 == 0x13b) {
      return;
    }
    if (param_2 < 0x136) {
      if (param_2 == 0x135) goto LAB_82ceb950;
      if (param_2 == 0xd9) {
        return;
      }
      bVar1 = param_2 == 0x131;
    }
    else {
      bVar1 = param_2 == 0x137;
    }
  }
  else {
    if (param_2 == 0x13d) {
      return;
    }
    if (param_2 == 0x2715) {
      return;
    }
    bVar1 = param_2 == 0x2779;
  }
  if (bVar1) {
    return;
  }
LAB_82ceb950:
  bVar1 = false;
  iVar6 = func_0x82228230(DAT_83574a0c,3);
  if (iVar6 != 0) {
    piVar7 = (int *)func_0x82228230(uVar13,3);
    (**(code **)(*piVar7 + 0x14))();
    piVar7 = (int *)func_0x82228230(DAT_83574a0c,3);
    iVar6 = (**(code **)(*piVar7 + 0x10))();
    uVar13 = DAT_83574a0c;
    if (iVar6 == 0) {
      bVar1 = true;
    }
  }
  iVar6 = func_0x82228230(uVar13,4);
  if (iVar6 != 0) {
    piVar7 = (int *)func_0x82228230(uVar13,4);
    (**(code **)(*piVar7 + 0x14))();
    piVar7 = (int *)func_0x82228230(DAT_83574a0c,4);
    iVar6 = (**(code **)(*piVar7 + 0x10))();
    uVar13 = DAT_83574a0c;
    if (iVar6 == 0) {
      bVar1 = true;
    }
  }
  iVar6 = func_0x82228230(uVar13,5);
  if (iVar6 != 0) {
    piVar7 = (int *)func_0x82228230(uVar13,5);
    (**(code **)(*piVar7 + 0x14))();
    piVar7 = (int *)func_0x82228230(DAT_83574a0c,5);
    iVar6 = (**(code **)(*piVar7 + 0x10))();
    uVar13 = DAT_83574a0c;
    if (iVar6 == 0) {
      bVar1 = true;
    }
  }
  iVar6 = func_0x82228230(uVar13,6);
  if (iVar6 != 0) {
    piVar7 = (int *)func_0x82228230(uVar13,6);
    (**(code **)(*piVar7 + 0x14))();
    piVar7 = (int *)func_0x82228230(DAT_83574a0c,6);
    iVar6 = (**(code **)(*piVar7 + 0x10))();
    uVar13 = DAT_83574a0c;
    if (iVar6 == 0) {
      bVar1 = true;
    }
  }
  iVar6 = func_0x82228230(uVar13,7);
  if (iVar6 != 0) {
    piVar7 = (int *)func_0x82228230(uVar13,7);
    (**(code **)(*piVar7 + 0x14))();
    piVar7 = (int *)func_0x82228230(DAT_83574a0c,7);
    iVar6 = (**(code **)(*piVar7 + 0x10))();
    uVar13 = DAT_83574a0c;
    if (iVar6 == 0) {
      bVar1 = true;
    }
  }
  iVar6 = func_0x82228230(uVar13,8);
  if (iVar6 != 0) {
    piVar7 = (int *)func_0x82228230(uVar13,8);
    (**(code **)(*piVar7 + 0x14))();
    piVar7 = (int *)func_0x82228230(DAT_83574a0c,8);
    iVar6 = (**(code **)(*piVar7 + 0x10))();
    if (iVar6 == 0) {
      bVar1 = true;
    }
  }
  iVar6 = *piVar5;
  if ((*(uint *)(iVar6 + 0x3d70) & 0x2000) != 0) {
    bVar1 = true;
  }
  *(uint *)(iVar6 + 0x3d70) = (uint)!bVar1 << 0x1a | *(uint *)(iVar6 + 0x3d70) & 0xfbffffff;
  iVar6 = func_0x82ecf7c0();
  if ((iVar6 == 0) || (param_2 != 0x6d)) {
    if (((*(uint *)(*piVar5 + 0x3d70) & 0x80000000) == 0) ||
       ((*(uint *)(*piVar5 + 0x3d70) & 0x10000000) == 0)) {
      uVar10 = func_0x82b45110();
      lVar12 = 0;
      uVar11 = 1;
      do {
        if ((uVar11 & uVar10) != 0) {
          iVar6 = func_0x8279f778(lVar12);
          bVar3 = false;
          bVar2 = false;
          if ((*(uint *)(iVar6 + 0xc) & 0x100) == 0) {
            if ((*(uint *)(iVar6 + 0xc) & uRam83322404) != 0) {
              bVar3 = true;
            }
          }
          else {
            bVar2 = true;
          }
          if (!bVar1) {
            if (bVar2) {
              iVar6 = *piVar5;
              uVar8 = *(uint *)(iVar6 + 0x3d70) | 0x80000000;
            }
            else {
              if (!bVar3) goto LAB_82cebd9c;
              iVar6 = *piVar5;
              uVar8 = *(uint *)(iVar6 + 0x3d70) | 0x10000000;
            }
            *(uint *)(iVar6 + 0x3d70) = uVar8;
          }
        }
LAB_82cebd9c:
        lVar12 = lVar12 + 1;
        uVar11 = (uVar11 & 0x7fffffff) << 1 | uVar11 >> 0x1f;
      } while ((int)lVar12 < 4);
    }
  }
  else {
    uVar4 = func_0x82322688();
    iVar6 = 0;
    if (piVar5[5] == 0) {
      uVar8 = func_0x82b45110();
      lVar12 = 0;
      do {
        if ((1 << ((uint)lVar12 & 0x3f) & uVar8) != 0) {
          iVar9 = func_0x8279f778(lVar12);
          if (((*(uint *)(iVar9 + 0xc) & uRam83322404) != 0) ||
             ((*(uint *)(iVar9 + 0xc) & 0x100) != 0)) {
            piVar5[5] = 1;
            func_0x823267f0(uVar4);
            if (DAT_83574a00 != 0) {
              func_0x82eea560();
            }
            break;
          }
        }
        lVar12 = lVar12 + 1;
      } while ((int)lVar12 < 4);
    }
    uVar10 = 0;
    piVar7 = piVar5 + 3;
    do {
      iVar9 = func_0x823230b8(uVar4,uVar10);
      if ((iVar9 != 0) && (*piVar7 == 0)) {
        *piVar7 = 1;
      }
      if (0 < *piVar7) {
        iVar6 = iVar6 + 1;
      }
      uVar10 = uVar10 + 1;
      piVar7 = piVar7 + 1;
    } while ((uVar10 & 0xffffffff) < 2);
    if (1 < iVar6) {
      *(uint *)(*piVar5 + 0x3d70) = *(uint *)(*piVar5 + 0x3d70) | 0x80000000;
      piVar5[3] = 0;
      piVar5[4] = 0;
      if (DAT_83574a00 != 0) {
        func_0x82eea638();
      }
    }
  }
  return;
}

