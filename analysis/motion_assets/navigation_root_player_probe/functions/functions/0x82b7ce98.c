// rea decompile_all
// name: FUN_82b7ce98
// address: 0x82b7ce98
// body: available
// range: 0x82b7ce98-0x82b7d28b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7ce98(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  longlong lVar8;
  
  piVar1 = (int *)FUN_82efc904();
  (**(code **)(*piVar1 + 0x18))();
  if ((int *)piVar1[0xf8a] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[0xf8a] + 0x18))();
  }
  iVar3 = piVar1[0xf8a];
  if (iVar3 != 0) {
    if (piVar1[0xf8c] == 0) {
      *(undefined4 *)(iVar3 + 4) = 0;
    }
    else {
      *(undefined4 *)(iVar3 + 4) = 2;
    }
  }
  if (DAT_8344ac48 != 0) {
    func_0x82b3faa0();
  }
  iVar3 = piVar1[0xfb7];
  lVar8 = 10;
  puVar4 = (undefined4 *)(iVar3 + 0x24);
  *(undefined4 *)(iVar3 + 0x18) = 0xffffffff;
  *(undefined4 *)(iVar3 + 0x1c) = 0;
  *(undefined4 *)(iVar3 + 0x20) = 0;
  *(undefined4 *)(iVar3 + 0x24) = 0;
  do {
    puVar4 = puVar4 + 1;
    *puVar4 = 0xffffffff;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  iVar3 = 0xf8d;
  do {
    iVar6 = 0;
    lVar8 = 10;
    do {
      iVar5 = iVar3 + iVar6;
      iVar6 = iVar6 + 1;
      piVar1[iVar5] = 0;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    iVar3 = iVar3 + 10;
  } while (iVar3 < 0xfb5);
  *(undefined4 *)(piVar1[0xfb7] + 0x54) = 0;
  *(undefined4 *)(piVar1[0xfb7] + 0x50) = 0;
  piVar1[0xf89] = 0;
  if (DAT_83574928 == 7) {
    piVar2 = (int *)func_0x82ecfa28();
    if (piVar2 == (int *)0x0) {
      return;
    }
    func_0x82cb57e8(piVar2,0);
    (**(code **)(*piVar2 + 0x28))(piVar2);
    piVar2[3] = 0;
  }
  if (piVar1[0xf8b] != 0) {
    func_0x82c95180(piVar1[0xf8b],piVar1);
  }
  func_0x82b7b5f8(piVar1);
  piVar7 = piVar1 + 0x5f;
  lVar8 = 10;
  piVar2 = piVar7;
  do {
    if (*piVar2 != 0) {
      func_0x82c736c0();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  lVar8 = 10;
  piVar2 = piVar7;
  do {
    if (*piVar2 != 0) {
      func_0x82ba9cd8();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  lVar8 = 10;
  piVar2 = piVar7;
  do {
    if ((int *)*piVar2 != (int *)0x0) {
      (**(code **)(*(int *)*piVar2 + 0x144))();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  lVar8 = 10;
  piVar2 = piVar7;
  do {
    if ((int *)*piVar2 != (int *)0x0) {
      (**(code **)(*(int *)*piVar2 + 0x200))();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  if (DAT_83532804 != 0) {
    func_0x82ce52d8(0xbff0000000000000,DAT_83532804,2);
    piVar1[0xf43] = 1;
  }
  lVar8 = 10;
  piVar2 = piVar7;
  do {
    if (*piVar2 != 0) {
      func_0x82ca0628();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  lVar8 = 10;
  do {
    if (*piVar7 != 0) {
      func_0x828d5820();
    }
    lVar8 = lVar8 + -1;
    piVar7 = piVar7 + 1;
  } while (lVar8 != 0);
  if (piVar1[0x24] != 0) {
    func_0x82cd8d10(piVar1[0x24],0,0);
  }
  if (piVar1[0x25] != 0) {
    func_0x82cd8d10(piVar1[0x25],1,0);
  }
  if (piVar1[0x26] != 0) {
    func_0x82cd8d10(piVar1[0x26],0,0);
  }
  if (piVar1[0x27] != 0) {
    func_0x82cd8d10(piVar1[0x27],1,0);
  }
  piVar2 = piVar1 + 0x69;
  lVar8 = 10;
  do {
    if ((int *)*piVar2 != (int *)0x0) {
      (**(code **)(*(int *)*piVar2 + 0x144))();
      func_0x82b5cd98(*piVar2,1);
      (**(code **)(*(int *)*piVar2 + 0x10))();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  piVar2 = piVar1 + 0x73;
  lVar8 = 10;
  do {
    if ((int *)*piVar2 != (int *)0x0) {
      (**(code **)(*(int *)*piVar2 + 0x144))();
      func_0x82b5cd98(*piVar2,1);
      (**(code **)(*(int *)*piVar2 + 0x10))();
    }
    lVar8 = lVar8 + -1;
    piVar2 = piVar2 + 1;
  } while (lVar8 != 0);
  if (piVar1[0x24] != 0) {
    func_0x82cd8d10(piVar1[0x24],0,0);
  }
  if (piVar1[0x25] != 0) {
    func_0x82cd8d10(piVar1[0x25],1,0);
  }
  if (piVar1[0x26] != 0) {
    func_0x82cd8d10(piVar1[0x26],0,0);
  }
  if (piVar1[0x27] != 0) {
    func_0x82cd8d10(piVar1[0x27],1,0);
  }
  piVar1[0x2b] = 0;
  piVar1[0x2c] = 0;
  return;
}

