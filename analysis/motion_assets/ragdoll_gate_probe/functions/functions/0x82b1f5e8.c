// rea decompile_all
// name: FUN_82b1f5e8
// address: 0x82b1f5e8
// body: available
// range: 0x82b1f5e8-0x82b1fa33 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b1f5e8(void)

{
  int *piVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  uint uVar6;
  int iVar7;
  
  piVar3 = (int *)FUN_82efc900();
  iVar5 = DAT_83450200;
  iVar4 = piVar3[0x13];
  if (0 < iVar4) {
    if (iVar4 == 1) {
      iVar4 = func_0x82b1e518(piVar3);
      if (iVar4 == 0) {
        return;
      }
      if (iVar5 != 0) {
        func_0x82c80268(iVar5);
      }
      piVar3[0x13] = 2;
      return;
    }
    if (iVar4 != 2) {
      return;
    }
    iVar4 = func_0x82b1e570();
    if (iVar4 == 0) {
      return;
    }
    func_0x82eea060(DAT_83574a00);
    piVar3[0x13] = 3;
    return;
  }
  if (DAT_83574a08 == 0) {
    return;
  }
  iVar4 = *(int *)(DAT_83574a08 + 0x3e2c);
  if (iVar4 == 0) {
    return;
  }
  piVar1 = *(int **)(iVar4 + 4);
  if ((piVar3[7] != 0) && (iVar5 = func_0x82c94ca0(iVar4), iVar5 != 0)) {
    piVar3[7] = 0;
    piVar3[8] = 1;
  }
  if ((piVar3[6] == 0) && (piVar3[8] == 0)) {
    if (piVar3[9] == 0) goto LAB_82b1f988;
    uVar6 = piVar3[10];
    if (piVar3[4] != 0) {
      if (*(int *)(iVar4 + 0xa8) < 0) {
        piVar3[4] = 0;
        FUN_82c957a0(iVar4);
      }
      uVar6 = (uint)LZCOUNT(piVar3[4]) >> 5;
      if (piVar3[4] != 0) {
        *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
        (**(code **)(*piVar1 + 0xec))((double)(longlong)piVar3[0xf],piVar1);
        goto LAB_82b1f988;
      }
    }
    if (uVar6 != 0) {
      *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
      iVar5 = piVar3[0xf];
      piVar3[0xf] = iVar5 + 2;
      if (piVar3[0xe] <= iVar5 + 2) {
        piVar3[0xf] = piVar3[0xe];
        piVar3[10] = 0;
        func_0x82c95838(iVar4);
      }
      (**(code **)(*piVar1 + 0xec))((double)(longlong)piVar3[0xf],piVar1);
      goto LAB_82b1f988;
    }
  }
  else if (piVar3[6] == 0) {
    if (piVar3[8] != 0) {
      iVar5 = func_0x82c94ca0(iVar4);
      if (iVar5 == 0) {
        uVar6 = piVar3[0x11];
        goto LAB_82b1f86c;
      }
      goto LAB_82b1f874;
    }
  }
  else {
    iVar5 = 0;
    if (piVar3[4] != 0) {
      if (*(int *)(iVar4 + 0xa8) < 0) {
        piVar3[4] = 0;
        *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
        FUN_82c957a0(iVar4);
      }
      iVar5 = piVar3[4];
    }
    uVar6 = (uint)LZCOUNT(iVar5) >> 5;
    if (iVar5 != 0) {
      *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
      (**(code **)(*piVar1 + 0xec))((double)(longlong)piVar3[0xf],piVar1);
      goto LAB_82b1f988;
    }
LAB_82b1f86c:
    if (uVar6 != 0) {
LAB_82b1f874:
      iVar5 = piVar3[0xf];
      iVar7 = piVar3[0xe];
      piVar3[0xf] = iVar5 + 2;
      if (iVar7 == -1) {
        iVar7 = piVar3[0x10];
      }
      if ((iVar5 + 2 < iVar7) && (piVar3[0x11] == 0)) {
        *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
      }
      else {
        piVar3[0xf] = iVar7;
        if (piVar3[6] != 0) {
          func_0x82c95838(iVar4);
          iVar5 = func_0x82b31bd8();
          if (iVar5 != 0) {
            uVar2 = func_0x82b31bd8();
            func_0x82b31be8(uVar2,2);
          }
          if (piVar3[5] != 0) {
            piVar3[5] = 0;
            *(undefined4 *)(iVar4 + 0x10) = 0;
          }
        }
        if (((piVar3[8] != 0) && (piVar3[0x11] == 0)) && (*(int *)(iVar4 + 0xac) == 0)) {
          piVar3[0xe] = -1;
        }
        piVar3[6] = 0;
        piVar3[8] = 0;
        piVar3[0x11] = 0;
        DAT_8333a0cc = 0;
        func_0x82c94cf0(iVar4,1);
        *(undefined4 *)(DAT_83574a08 + 0x3df0) = 1;
      }
      (**(code **)(*piVar1 + 0xec))((double)(longlong)piVar3[0xf],piVar1);
      goto LAB_82b1f988;
    }
  }
  *(undefined4 *)(DAT_83574a08 + 0x3df0) = 1;
LAB_82b1f988:
  if ((DAT_835769e0 != 0) && (*(int *)(DAT_835769e0 + 0x2c0) != 0)) {
    *(undefined4 *)(*(int *)(DAT_835769e0 + 0x2c0) + 0x10) = *(undefined4 *)(DAT_83574a08 + 0x3df0);
  }
  if (((int)(uint)*(ushort *)(*piVar3 + 0x68) <= piVar3[0xf]) &&
     (*(int *)(DAT_83574a08 + 0x184) != 0)) {
    func_0x82cb7bf8();
  }
  if ((*(int *)(DAT_83574a08 + 0x3df0) == 0) &&
     (((iVar4 = func_0x823d6b38(DAT_83574a00), iVar4 != 0 ||
       (iVar4 = func_0x82ee8c78(DAT_83574a00), iVar4 != 0)) ||
      (iVar4 = func_0x82ee8910(DAT_83574a00), iVar4 != 0)))) {
    *(undefined4 *)(DAT_83574a08 + 0x3df0) = 1;
    piVar3[6] = 0;
    piVar3[10] = 0;
  }
  return;
}

