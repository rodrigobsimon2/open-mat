// rea decompile_all
// name: FUN_82d8c138
// address: 0x82d8c138
// body: available
// range: 0x82d8c138-0x82d8c7ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d8c138(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  bool bVar4;
  bool bVar5;
  ulonglong uVar6;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined8 uVar7;
  int iVar15;
  int iVar16;
  longlong lVar17;
  ulonglong uVar18;
  ulonglong local_80;
  undefined4 local_78;
  
  uVar6 = FUN_82efc8e4();
  piVar3 = (int *)uVar6;
  iVar15 = piVar3[0xbdd];
  if (6 < iVar15) {
    return;
  }
  iVar12 = piVar3[0xbe3];
  if ((piVar3[0xbdb] != -1) || (bVar5 = false, piVar3[0xbdc] != -1)) {
    bVar5 = true;
  }
  iVar13 = piVar3[0xbe6];
  if (((DAT_8357490c & 0x8000) == 0) || (bVar4 = true, DAT_8333a344 != 0)) {
    bVar4 = false;
  }
  if (DAT_83574a08 != (int *)0x0) {
    if (((DAT_83574900 == 0xd) || (DAT_83574900 == 0x15)) && (DAT_83574a08[0xe75] != 0)) {
      bVar4 = false;
    }
    else if (DAT_83574900 == 4) {
      bVar4 = false;
    }
    else {
      lVar17 = func_0x82b446c0();
      bVar4 = (bool)(lVar17 == 0 & bVar4);
    }
  }
  iVar1 = DAT_8333a348;
  iVar14 = DAT_8333a348 + -1 + (uint)(DAT_8333a348 == 0);
  if ((piVar3[0x3bc] == 0) && (DAT_8333a348 == iVar14)) {
    iVar8 = (**(code **)(*piVar3 + 0xbc))(uVar6);
    if ((iVar8 < 0) || (9 < iVar8)) {
      iVar8 = 0;
    }
    else {
      iVar8 = DAT_83574a08[iVar8 + 0x5f];
    }
    iVar9 = func_0x82c5ce80(uVar6);
    if (iVar9 == 0) {
      return;
    }
    if ((iVar8 != 0) && (iVar9 = func_0x82c62fa0(iVar8,uVar6 + 0x2f04), iVar9 == 0)) {
      return;
    }
    if (((piVar3[0xbf0] == 0) && (iVar12 != 5)) && (piVar3[0x1b0e] == 0)) {
      return;
    }
    iVar9 = func_0x82c8cfe8(uVar6);
    if (iVar9 == 0) {
      return;
    }
    if (piVar3[0x158e] == 0x4f303200) {
      return;
    }
    if ((iVar8 != 0) && (iVar8 = func_0x82b7ac98(iVar8), iVar8 != 0)) {
      return;
    }
  }
  if (!bVar4) {
    return;
  }
  iVar8 = 0;
  if ((iVar15 == 0) || (iVar9 = -1, iVar15 == 2)) {
    iVar8 = (iVar15 + 1) - (iVar15 + (uint)(iVar15 + 1 == 0));
    iVar9 = iVar15;
  }
  iVar10 = func_0x82c8ce88(uVar6);
  iVar16 = piVar3[0xbf0];
  if (iVar1 != iVar14) {
    iVar16 = 1;
  }
  if (piVar3[0x3bc] != 0) {
    return;
  }
  if (bVar5) {
    return;
  }
  if (iVar13 != 0) {
    return;
  }
  if (iVar8 == 0) {
    return;
  }
  if (iVar10 == 0) {
    return;
  }
  if ((iVar16 == 0) && (iVar12 != 5)) {
    return;
  }
  if (iVar15 == 0) {
    uVar11 = (uint)LZCOUNT(iVar12 + -2) >> 5;
    if (((iVar1 == iVar14) &&
        (((DAT_8333aa98 == 0 || (uVar11 == 0)) ||
         (iVar13 = func_0x82ee1ce0(piVar3[0xb5d]), iVar13 == 0)))) &&
       (((piVar3[0xb25] == 0 && (piVar3[0xb26] == 0)) ||
        (iVar12 = func_0x82ee1dd8(iVar12 == 5,piVar3[0xb33] == 0), iVar12 == 0)))) {
      if (uVar11 == 0) {
        return;
      }
      if (iVar9 != 0) {
        return;
      }
      if (DAT_8344ad8c == 0) {
        return;
      }
      uVar11 = (uint)LZCOUNT(piVar3[0x199] - *(int *)(DAT_8344ad8c + 0x3c)) >> 5;
      goto joined_r0x82d8c4a4;
    }
  }
  else {
    if (iVar15 != 2) {
      return;
    }
    if (iVar1 == iVar14) {
      local_80 = (ulonglong)piVar3[0x3d2];
      uVar11 = func_0x82ee2560((double)(longlong)piVar3[0xbd9],(double)(longlong)local_80);
joined_r0x82d8c4a4:
      if (uVar11 == 0) {
        return;
      }
    }
  }
  if ((int *)piVar3[0xbf9] == (int *)0x0) {
    iVar12 = 0;
  }
  else {
    iVar12 = *(int *)piVar3[0xbf9];
  }
  lVar17 = uVar6 + 0x2f04;
  iVar14 = 1;
  iVar13 = func_0x82dbc568(piVar3[0x154a],iVar12,lVar17);
  if (iVar13 != 0) {
    iVar14 = func_0x82dbc550(piVar3[0x154a],iVar12,lVar17);
  }
  piVar3[0x3bf] = 1;
  if (iVar9 == 0) {
    piVar3[0x3bc] = 1;
    piVar3[0x3bd] = 1;
  }
  else {
    piVar3[0x3c0] = 1;
  }
  local_78 = (undefined4)lVar17;
  local_80 = uVar6 & 0xffffffff;
  (**(code **)(*piVar3 + 0xc0))(uVar6,4,&local_80);
  if (iVar9 == 0) {
    iVar13 = piVar3[0x199];
    iVar1 = *DAT_83574a08;
    uVar7 = (**(code **)(*piVar3 + 0xbc))(uVar6);
    (**(code **)(iVar1 + 0x58))(DAT_83574a08,uVar7,3,0x12e,iVar13);
    (**(code **)(*piVar3 + 0xbc))(uVar6);
    func_0x82bac508();
    uVar7 = 0xffffffff8b1e527b;
  }
  else {
    if ((iVar9 < 5) || (6 < iVar9)) {
      iVar13 = piVar3[0x199];
      iVar1 = *DAT_83574a08;
      uVar7 = (**(code **)(*piVar3 + 0xbc))(uVar6);
      (**(code **)(iVar1 + 0x58))(DAT_83574a08,uVar7,4,0x1c3,iVar13);
      goto LAB_82d8c650;
    }
    iVar13 = piVar3[0x199];
    iVar1 = *DAT_83574a08;
    uVar7 = (**(code **)(*piVar3 + 0xbc))(uVar6);
    (**(code **)(iVar1 + 0x58))(DAT_83574a08,uVar7,4,0x1c3,iVar13);
    uVar7 = 0x783ba69e;
  }
  FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar7,3);
LAB_82d8c650:
  iVar13 = func_0x82b9c870(iVar12,lVar17);
  if (iVar13 == 0) {
    uVar18 = 0xffffffffffffffff;
  }
  else {
    uVar18 = (ulonglong)*(byte *)(iVar13 + 0x24) & 0x1f;
  }
  piVar2 = (int *)piVar3[0x1baa];
  func_0x82b7fe80(piVar2);
  *piVar2 = piVar3[0x199];
  if (iVar12 == 0) {
    iVar13 = (**(code **)(*piVar3 + 0xbc))(uVar6);
  }
  else {
    iVar13 = *(int *)(iVar12 + 0x664);
  }
  piVar2[1] = iVar13;
  FUN_82efcac0(piVar2 + 6,lVar17,0x50);
  piVar2[0x1a] = piVar3[0xbdd];
  piVar2[0x1b] = **(int **)(piVar3[0x3bb] + 0x1f8);
  uVar11 = func_0x82ee8580(piVar3[iVar15 + 0xbe8],iVar15);
  piVar2[2] = (int)-uVar11 >> 0x1f & uVar11;
  iVar15 = func_0x82efb598(piVar3[0xbde],uVar18);
  piVar2[0x1c] = iVar15;
  if (iVar15 == -1) {
    piVar2[0x1c] = 4;
  }
  if ((iVar14 == 0) || (iVar15 = 1, piVar2[0x1c] == -1)) {
    iVar15 = 0;
  }
  piVar2[0x1d] = iVar15;
  uVar7 = func_0x82ccfe38(piVar3[0xbd5],DAT_8357776c,*(undefined4 *)(iVar12 + 0x664));
  *(undefined8 *)(piVar2 + 0x1e) = uVar7;
  iVar15 = func_0x822c2840(uVar6);
  if ((iVar15 == 0) || ((*(short *)(iVar15 + 2) != 8 && (*(short *)(iVar15 + 2) != 9)))) {
    if (DAT_83574a08[0xe92] == 4) {
      piVar3[0x1ba9] = 2;
    }
    else {
      piVar3[0x1ba9] = 0;
    }
  }
  else {
    piVar3[0x1ba9] = 1;
  }
  if (piVar3[0xb33] == 0) {
    DAT_83574a08[0xc0] = 0;
    DAT_83574a08[0xc3] = -1;
    piVar3 = DAT_83574a08;
    DAT_83574a08[0xc2] = 0;
    piVar3[0xc9] = 1;
    piVar3 = DAT_83574a08;
    DAT_83574a08[0xc6] = 0;
    piVar3[200] = 0;
    func_0x82c749d8(uVar6,1);
    func_0x82c736f0(uVar6);
  }
  return;
}

