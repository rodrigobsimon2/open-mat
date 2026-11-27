// rea decompile_all
// name: entry
// address: 0x82ba6038
// body: available
// range: 0x82ba6038-0x82ba6843 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  float fVar1;
  short sVar2;
  uint uVar3;
  int *piVar4;
  bool bVar5;
  float fVar6;
  bool bVar7;
  longlong lVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  char cVar14;
  bool bVar15;
  float *pfVar16;
  uint uVar17;
  undefined8 uVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  float fStack_90;
  float afStack_8c [35];
  
  FUN_82efc8f4();
  lVar8 = FUN_82efd1b0();
  piVar4 = (int *)lVar8;
  fVar1 = (float)piVar4[0x1a1e];
  if (((float)piVar4[0x1a1f] < fVar1) &&
     (fVar6 = DAT_833c80f0 * DAT_8333a044 + (float)piVar4[0x1a1f], piVar4[0x1a1f] = (int)fVar6,
     fVar1 < fVar6)) {
    piVar4[0x1a1f] = (int)fVar1;
  }
  dVar23 = 0.0;
  if ((((piVar4[0x1b0e] == 0) &&
       (((lVar8 == -0x563e ||
         ((*(short *)(piVar4 + 0x1592) != 0x25e && (*(short *)(piVar4 + 0x1592) != 0x26e)))) &&
        (piVar9 = (int *)func_0x82ba4bd8(lVar8), piVar9 != (int *)0x0)))) &&
      (((((iVar10 = piVar9[0x2f9], iVar10 != 0 && (iVar10 != 1)) && (iVar10 != 3)) &&
        ((iVar10 != 0x14 && (iVar10 != 0x15)))) &&
       (dVar19 = (double)(**(code **)(*piVar9 + 0x30))(piVar9,0x10), dVar23 <= dVar19)))) &&
     (dVar19 <= (double)(float)piVar9[0xc])) {
    if (piVar4[0x1a0b] < 2) {
      piVar4[0x1a0b] = 2;
    }
    piVar4[0x1a14] = 3;
  }
  iVar10 = func_0x82c1ea80((ulonglong)(uint)piVar4[0x1bb9] + 0x294);
  if (((iVar10 != 0) ||
      (iVar10 = func_0x82c1eae0((ulonglong)(uint)piVar4[0x1bb9] + 0x294), iVar10 != 0)) &&
     ((*(int *)(piVar4[0x1bb9] + 0x298) == 0 && (0 < *(int *)(piVar4[0x1bb9] + 0xb64))))) {
    piVar4[0x1a0b] = 0;
    piVar4[0x1a14] = 0;
  }
  if ((((lVar8 != -0x563e) && (*(short *)(piVar4 + 0x1590) == 5)) &&
      (iVar10 = (**(code **)(*piVar4 + 0xbc))(lVar8), -1 < iVar10)) &&
     ((iVar10 < 10 && (iVar10 = *(int *)((iVar10 + 0x5f) * 4 + DAT_83574a08), iVar10 != 0)))) {
    iVar11 = func_0x82c1d898((ulonglong)*(uint *)(iVar10 + 0x6ee4) + 0x294);
    if (iVar11 != 0) {
      piVar4[0x1a0b] = 0;
      piVar4[0x1a14] = 0;
    }
    iVar10 = func_0x82b9c7e8(iVar10,(ulonglong)*(uint *)(iVar10 + 0x6ee4) + 0x330);
    if (((iVar10 != 0) && (*(int *)(iVar10 + 8) == 1)) &&
       ((*(byte *)(iVar10 + 0x24) & 0x1f) == 0x18)) {
      piVar4[0x1a0b] = 0;
      piVar4[0x1a14] = 0;
    }
  }
  iVar10 = piVar4[0x1a1b];
  piVar4[0x1a1b] = 0;
  if (((piVar4[0x1a0b] == 0) || (piVar4[0xfa4] != 0)) || (uVar17 = 1, piVar4[0x1b0e] != 0)) {
    uVar17 = 0;
  }
  iVar11 = piVar4[0x1bb9];
  uVar17 = -(uint)((1 << (piVar4[0x199] & 0x3fU) & uRam8333a13c) == 0) & uVar17;
  iVar12 = func_0x822c1278(lVar8,(int *)(iVar11 + 0x330));
  if (uVar17 != 0) {
    if ((((*(int *)(iVar11 + 0x374) != 1) ||
         (iVar13 = (**(code **)(*piVar4 + 0xbc))(lVar8), iVar13 < 0)) ||
        ((9 < iVar13 ||
         ((iVar13 = *(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08), iVar13 == 0 ||
          (*(int *)(*(int *)(iVar13 + 0x6ee4) + 0x374) != 1)))))) ||
       (dVar19 = (double)func_0x82c5e908(lVar8,1), 15.0 <= dVar19)) {
      if ((piVar4[0xe5c] < 1) && (iVar13 = func_0x82b95cf8(iVar12), iVar13 != 0)) {
        cVar14 = func_0x82904660(lVar8 + 0x5a24);
        if ((cVar14 != '\0') && ((dVar23 < (double)(float)piVar4[0x1728] && (piVar4[0x1778] == 0))))
        {
          if ((piVar4[0x168a] == 2) && (uVar3 = *(uint *)(lVar8 + 0x5a24), 0x3b < (int)uVar3)) {
            uVar17 = -(uint)(0x41 < uVar3) - ((int)uVar3 >> 0x1f) & uVar17;
          }
          uVar3 = piVar4[0x169a];
          if (0xf < (int)uVar3) {
            uVar17 = -(uint)(0x12 < uVar3) - ((int)uVar3 >> 0x1f) & uVar17;
          }
        }
      }
    }
    else {
      uVar17 = 0;
    }
  }
  bVar5 = true;
  dVar19 = 1.0;
  if (uVar17 != 0) {
    piVar4[0x1a1b] = piVar4[0x1a14];
    iVar13 = (**(code **)(*piVar4 + 0xbc))(lVar8);
    if ((iVar13 < 0) || (9 < iVar13)) {
      iVar13 = 0;
    }
    else {
      iVar13 = *(int *)((iVar13 + 0x5f) * 4 + DAT_83574a08);
    }
    piVar4[0x1a1c] = piVar4[0x1a15];
    if ((iVar13 != 0) &&
       (fVar1 = (float)(dVar19 - (double)*(float *)(iVar13 + 0x6864)), fVar1 < (float)piVar4[0x1a15]
       )) {
      piVar4[0x1a1c] = (int)fVar1;
    }
    piVar4[0x1a1d] = piVar4[0x1a16];
    if (iVar13 != 0) {
      fVar1 = (float)(dVar19 - (double)*(float *)(iVar13 + 0x6868));
      if (fVar1 < (float)piVar4[0x1a16]) {
        piVar4[0x1a1d] = (int)fVar1;
      }
      if (*(int *)(iVar13 + 0x685c) != 0) {
        piVar4[0x1a1b] = piVar4[0x1a1b] & ~*(uint *)(iVar13 + 0x6860);
      }
    }
    if (piVar4[0x1a1b] == 0) {
      uVar17 = 0;
    }
    else {
      bVar5 = (piVar4[0x1a1b] & 1U) != 0;
    }
  }
  if ((iVar10 == 0) || (bVar15 = true, iVar10 == 3)) {
    bVar15 = false;
  }
  if ((piVar4[0x1a1b] == 0) || (bVar7 = true, piVar4[0x1a1b] == 3)) {
    bVar7 = false;
  }
  if ((bVar15) && (!bVar7)) {
    piVar4[0xf6f] = piVar4[0x1a13];
  }
  if (bVar5) {
    fVar1 = (float)piVar4[0xf6f];
  }
  else {
    fVar1 = (float)piVar4[0x1a13];
  }
  dVar22 = (double)fVar1;
  dVar21 = 0.5;
  if (uVar17 != 0) {
    iVar13 = 0;
    bVar5 = false;
    dVar24 = dVar19;
    iVar10 = func_0x82b6dfa8(iVar12);
    if (iVar10 == 0) {
      if (((*(int *)(iVar11 + 0x334) == 2) &&
          (((((iVar10 = *(int *)(iVar11 + 0x330), iVar10 == 0x2cc || (iVar10 == 0x2cd)) ||
             (iVar10 == 0x2ce)) || ((iVar10 == 0x2cf || (iVar10 == 0x1986)))) || (iVar10 == 0x1a4e))
          )) || (((iVar10 = *(int *)(iVar11 + 0x374), iVar10 == 4 || (iVar10 == 0x17)) ||
                 (iVar10 == 0x1f)))) {
        dVar24 = (double)(float)piVar4[0x1b99];
      }
    }
    else {
      iVar10 = func_0x82b9c7e8(lVar8,(ulonglong)(uint)piVar4[0x1bb9] + 0x330);
      if (((iVar10 == 0) || (*(int *)(iVar10 + 8) != 1)) ||
         ((*(uint *)(iVar10 + 0x48) & 0xf000) != 0)) {
        iVar13 = 1;
      }
      else {
        iVar13 = 2;
      }
    }
    if (piVar4[0x1a0b] == 2) {
      dVar24 = (double)(float)(dVar24 * dVar21);
    }
    else if (piVar4[0x1a0b] == -1) {
      bVar5 = true;
    }
    uVar18 = 1;
    if ((((iVar12 != 0) && (sVar2 = *(short *)(iVar12 + 2), sVar2 != 6)) &&
        (((sVar2 != 7 && ((sVar2 != 8 && (sVar2 != 9)))) && (sVar2 != 5)))) &&
       (((((sVar2 != 0xe && (sVar2 != 0xf)) &&
          (iVar10 = (**(code **)(*piVar4 + 0xbc))(lVar8), -1 < iVar10)) &&
         ((iVar10 < 10 && (*(int *)((iVar10 + 0x5f) * 4 + DAT_83574a08) != 0)))) &&
        (iVar10 = func_0x82c5f5c0(), iVar10 != 0)))) {
      uVar18 = 7;
    }
    dVar20 = (double)func_0x82c5e8f8(lVar8,uVar18);
    if (bVar5) {
      fVar1 = (float)(dVar20 - dVar22) + 3.1415927;
    }
    else {
      fVar1 = (float)(dVar20 - dVar22);
    }
    dVar20 = (double)func_0x827a47f8((double)fVar1);
    if (iVar13 != -1) {
      uVar17 = (uint)(dVar23 < dVar20);
      iVar10 = (**(code **)(*piVar4 + 0x180))(lVar8);
      if (iVar10 != 0) {
        uVar17 = uVar17 ^ 1;
      }
      dVar23 = (double)*(float *)((iVar13 * 2 + uVar17) * 4 + -0x7ccc5efc);
    }
    if ((piVar4[0x1a1b] & 1U) == 0) {
      fVar1 = (float)piVar4[0x1a1d];
    }
    else {
      fVar1 = (float)piVar4[0x1a1c];
    }
    dVar23 = (double)(fVar1 * (float)(dVar24 * dVar23));
    if ((float)piVar4[0x1a1f] < (float)piVar4[0x1a1e]) {
      afStack_8c[0] = (float)piVar4[0x1a1f] / (float)piVar4[0x1a1e];
      fStack_90 = (float)dVar19;
      pfVar16 = &fStack_90;
      if ((double)afStack_8c[0] <= dVar19) {
        pfVar16 = afStack_8c;
      }
      dVar23 = (double)(float)((double)*pfVar16 * dVar23);
    }
    if ((dVar20 <= dVar23) && (dVar19 = -dVar23, dVar23 = dVar20, dVar20 < dVar19)) {
      dVar23 = dVar19;
    }
    dVar23 = (double)func_0x827a47f8((double)(float)(dVar23 + dVar22));
    dVar22 = (double)func_0x827a47f8((double)(float)(dVar23 - (double)(float)piVar4[0x1a0c]));
    dVar19 = (double)(float)piVar4[0x1a0d];
    dVar23 = -dVar19;
    if ((dVar23 <= dVar22) && (dVar23 = dVar22, dVar19 < dVar22)) {
      dVar23 = dVar19;
    }
    dVar22 = (double)func_0x827a47f8((double)(float)((double)(float)piVar4[0x1a0c] + dVar23));
  }
  if (dVar22 < 0.0) {
    dVar21 = -0.5;
  }
  fVar1 = (float)(longlong)(dVar22 * 32768.0 + dVar21) * 3.0517578e-05;
  if ((piVar4[0x1a1b] & 1U) == 0) {
    piVar4[0x1a13] = (int)fVar1;
    FUN_82efd1fc();
  }
  else {
    piVar4[0xf6f] = (int)fVar1;
    FUN_82efd1fc();
  }
  return;
}

