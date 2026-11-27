// rea decompile_all
// name: FUN_82cecc70
// address: 0x82cecc70
// body: available
// range: 0x82cecc70-0x82ced09f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cecc70(undefined8 param_1,int param_2)

{
  int iVar1;
  int *piVar3;
  int iVar4;
  undefined8 uVar2;
  undefined1 uVar5;
  int *piVar6;
  int iVar8;
  ulonglong uVar7;
  undefined4 uVar9;
  undefined4 uVar10;
  longlong lVar11;
  double dVar12;
  
  piVar3 = (int *)FUN_82efc8f8();
  uVar9 = 0x70;
  uVar10 = 0x6d;
  *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) & 0xefffffff;
  if (param_2 == 0x6c) {
    uVar9 = 0x70;
    uVar10 = 0x6d;
  }
  else if (param_2 == 0xd0) {
    uVar9 = 0xd4;
    uVar10 = 0xd1;
  }
  else if (param_2 == 0x134) {
    uVar9 = 0x138;
    uVar10 = 0x135;
  }
  func_0x82b7bb40(*piVar3);
  if ((*(uint *)(*piVar3 + 0x3d70) & 0x80000000) != 0) {
    piVar3[6] = -1;
    piVar3[7] = 0;
    piVar3[8] = 0;
    piVar6 = piVar3 + 9;
    piVar3[9] = 0;
    lVar11 = 10;
    do {
      piVar6 = piVar6 + 1;
      *piVar6 = -1;
      lVar11 = lVar11 + -1;
    } while (lVar11 != 0);
    iVar4 = *piVar3;
    *(undefined4 *)(iVar4 + 0x3d10) = uVar9;
    *(undefined4 *)(iVar4 + 0x3d14) = 0;
    return 0;
  }
  dVar12 = 0.0;
  if ((*(uint *)(*piVar3 + 0x3d70) & 0x2000) != 0) {
    iVar4 = (**(code **)(**(int **)(DAT_8335d4a0 + 0x1c) + 0x24))();
    piVar3[8] = 0;
    if (iVar4 != 0) {
      piVar3[6] = -1;
      piVar3[7] = 0;
      piVar3[9] = 0;
      piVar6 = piVar3 + 9;
      lVar11 = 10;
      do {
        piVar6 = piVar6 + 1;
        *piVar6 = -1;
        lVar11 = lVar11 + -1;
      } while (lVar11 != 0);
      iVar4 = *piVar3;
      *(float *)(iVar4 + 0x3d14) = (float)dVar12;
      *(undefined4 *)(iVar4 + 0x3d10) = uVar9;
    }
  }
  iVar4 = piVar3[8];
  if ((iVar4 < 10) && (iVar4 < piVar3[7])) {
    piVar6 = piVar3 + 6;
    if (iVar4 < piVar3[7]) {
      iVar8 = piVar6[iVar4 + 4];
    }
    else {
      iVar8 = -1;
    }
    *piVar6 = iVar8;
    iVar1 = DAT_8344ac48;
    if ((-1 < iVar8) && (DAT_8344ac48 != 0)) {
      *(float *)(*piVar3 + 0x3d18) = DAT_833c80f0 * DAT_8333a044 * 2.0;
      if (*(int *)(*piVar3 + 0x3e28) != 0) {
        *(undefined4 *)(*(int *)(*piVar3 + 0x3e28) + 0x14) = 0x42480000;
        *(undefined4 *)(*(int *)(*piVar3 + 0x3e28) + 0xc) = 1;
        func_0x829f93f0(*(undefined4 *)(*piVar3 + 0x3e28),*(undefined4 *)((*piVar6 + 6) * 4 + iVar1)
                       );
        func_0x82ce05b0(iVar1 + 0x1cc,*piVar6);
        *(uint *)(*(int *)(*piVar3 + 0x3e28) + 0x4c) =
             (uint)((~(ulonglong)*(uint *)(*piVar3 + 0x3d70) & 0xffffffff) >> 0xd) & 1;
        (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x28))();
        piVar3[9] = 0;
      }
      if (DAT_8344ac84 != 0) {
        func_0x82b74a08(DAT_8344ac84,1);
      }
      iVar4 = *piVar3;
      *(undefined4 *)(iVar4 + 0x3d10) = uVar10;
      *(float *)(iVar4 + 0x3d14) = (float)dVar12;
      uVar7 = (ulonglong)(uint)piVar3[8];
      iVar4 = *(int *)((*(int *)((int)((uVar7 + 10 & 0xffffffff) << 2) + (int)piVar3) + 6) * 4 +
                      iVar1);
      uVar9 = *(undefined4 *)(iVar4 + 0x6c);
      if (piVar3[7] != 1) {
        if (piVar3[7] == 3) {
          iVar8 = 1;
          piVar6 = piVar3 + 0xb;
          do {
            if (piVar3[10] != *piVar6) break;
            iVar8 = iVar8 + 1;
            piVar6 = piVar6 + 1;
          } while (iVar8 < piVar3[7]);
          if (iVar8 == 3) goto LAB_82cecf80;
        }
        if ((1 < piVar3[8]) &&
           (*(int *)((int)((uVar7 + 9 & 0xffffffff) << 2) + (int)piVar3) ==
            *(int *)((int)((uVar7 + 10 & 0xffffffff) << 2) + (int)piVar3))) {
          uVar7 = 0xffffffffffffffff;
        }
      }
LAB_82cecf80:
      if ((uVar7 & 0xffffffff) == 0) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffead8d439,3);
        uVar5 = func_0x82ceb4f0(piVar3,piVar3 + 10,piVar3[7]);
        lVar11 = func_0x82b33760();
        func_0x82cce168(lVar11 + 0x80,7,uVar5);
        uVar2 = func_0x82b33760();
        func_0x82b3a4b0(uVar2,uVar9,*(undefined8 *)(iVar4 + 0xa0));
        return 0;
      }
      if ((uVar7 & 0xffffffff) != 1) {
        if (2 < (uVar7 & 0xffffffff)) {
          return 0;
        }
        uVar2 = func_0x82b33760();
        func_0x82b3aae0(uVar2,uVar9,*(undefined8 *)(iVar4 + 0xa0));
        return 0;
      }
      uVar2 = func_0x82b33760();
      func_0x82b3a7c0(uVar2,uVar9,*(undefined8 *)(iVar4 + 0xa0));
      return 0;
    }
  }
  if (2 < iVar4) {
    piVar3[0x15] = 1;
  }
  piVar3[6] = -1;
  piVar3[7] = 0;
  piVar3[8] = 0;
  piVar6 = piVar3 + 9;
  piVar3[9] = 0;
  lVar11 = 10;
  do {
    piVar6 = piVar6 + 1;
    *piVar6 = -1;
    lVar11 = lVar11 + -1;
  } while (lVar11 != 0);
  iVar4 = *piVar3;
  *(float *)(iVar4 + 0x3d14) = (float)dVar12;
  *(undefined4 *)(iVar4 + 0x3d10) = uVar9;
  if (param_2 != 0xd0) {
    func_0x82b33760();
    func_0x82b3add8();
  }
  return 0;
}

