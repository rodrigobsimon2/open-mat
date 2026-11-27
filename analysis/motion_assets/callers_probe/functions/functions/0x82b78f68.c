// rea decompile_all
// name: FUN_82b78f68
// address: 0x82b78f68
// body: available
// range: 0x82b78f68-0x82b798a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b78f68(void)

{
  float fVar1;
  uint uVar2;
  bool bVar3;
  int *piVar6;
  undefined8 uVar4;
  ulonglong uVar5;
  int iVar7;
  int *piVar8;
  int *piVar10;
  undefined8 uVar9;
  int iVar11;
  uint *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  
  piVar6 = (int *)FUN_82efc900();
  uVar4 = func_0x8279c6c8();
  func_0x8279d358(0x11);
  uVar5 = func_0x82cc62f0(*(undefined4 *)(*piVar6 + 0x18),0x1f);
  if ((uVar5 & 0xffffffff) != 0) {
    iVar7 = FUN_827a4b28(uVar5,0,0,0);
    iVar11 = *(int *)(iVar7 + 0xc);
    iVar15 = 0;
    if (3 < iVar11) {
      iVar14 = 0;
      do {
        iVar15 = iVar15 + 4;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x10);
        *(float *)(iVar13 + 0x10) = -*(float *)(iVar13 + 4);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 4) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x14);
        *(float *)(iVar13 + 0x14) = -*(float *)(iVar13 + 8);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 8) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x40);
        *(float *)(iVar13 + 0x40) = -*(float *)(iVar13 + 0x34);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x34) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x44);
        *(float *)(iVar13 + 0x44) = -*(float *)(iVar13 + 0x38);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x38) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x70);
        *(float *)(iVar13 + 0x70) = -*(float *)(iVar13 + 100);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 100) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x74);
        *(float *)(iVar13 + 0x74) = -*(float *)(iVar13 + 0x68);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x68) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0xa0);
        *(float *)(iVar13 + 0xa0) = -*(float *)(iVar13 + 0x94);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x94) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0xa4);
        *(float *)(iVar13 + 0xa4) = -*(float *)(iVar13 + 0x98);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x98) = -fVar1;
        iVar14 = iVar14 + 0xc0;
      } while (iVar15 < iVar11 + -3);
    }
    if (iVar15 < iVar11) {
      iVar11 = iVar11 - iVar15;
      iVar15 = iVar15 * 0x30;
      do {
        iVar14 = iVar15 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar14 + 0x10);
        *(float *)(iVar14 + 0x10) = -*(float *)(iVar14 + 4);
        *(float *)(iVar15 + *(int *)(iVar7 + 0x14) + 4) = -fVar1;
        iVar14 = iVar15 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar14 + 0x14);
        *(float *)(iVar14 + 0x14) = -*(float *)(iVar14 + 8);
        *(float *)(iVar15 + *(int *)(iVar7 + 0x14) + 8) = -fVar1;
        iVar15 = iVar15 + 0x30;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
    iVar11 = *(int *)(iVar7 + 4);
    iVar15 = 0;
    if (3 < iVar11) {
      iVar14 = 0;
      do {
        iVar15 = iVar15 + 4;
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 4) = -*(float *)(iVar13 + 4);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 8) = -*(float *)(iVar13 + 8);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x10) = -*(float *)(iVar13 + 0x10);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x14) = -*(float *)(iVar13 + 0x14);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x1c) = -*(float *)(iVar13 + 0x1c);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x20) = -*(float *)(iVar13 + 0x20);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x28) = -*(float *)(iVar13 + 0x28);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x2c) = -*(float *)(iVar13 + 0x2c);
        iVar14 = iVar14 + 0x30;
      } while (iVar15 < iVar11 + -3);
    }
    if (iVar15 < iVar11) {
      iVar11 = iVar11 - iVar15;
      iVar15 = iVar15 * 0xc;
      do {
        iVar14 = iVar15 + *(int *)(iVar7 + 0x18);
        *(float *)(iVar14 + 4) = -*(float *)(iVar14 + 4);
        iVar14 = iVar15 + *(int *)(iVar7 + 0x18);
        *(float *)(iVar14 + 8) = -*(float *)(iVar14 + 8);
        iVar15 = iVar15 + 0xc;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
    func_0x82c49338(piVar6 + 0xda9c,iVar7);
    func_0x82c49338(piVar6 + 0xdadc,iVar7);
    piVar6[0x10e4e] = 0;
    piVar6[0xda98] = iVar7;
    func_0x82b73550(piVar6);
    bVar3 = false;
    if (((piVar6[0x6a] == 0) || ((int *)piVar6[0x6e] == (int *)0x0)) || (*(int *)piVar6[0x6e] < 1))
    {
      func_0x82b77ae0(piVar6);
    }
    else {
      bVar3 = true;
      piVar6[0x10e52] = 100;
    }
    iVar11 = 0;
    if (0 < piVar6[0x599]) {
      puVar12 = (uint *)(piVar6 + 0x4bec);
      do {
        if (bVar3) {
          *puVar12 = (int)*(char *)(piVar6[0x6e] + iVar11 + 4);
          puVar12[3] = (int)*(char *)(piVar6[0x6e] + iVar11 + 0x5e0);
        }
        uVar2 = *puVar12;
        if ((-1 < (int)uVar2) && ((int)uVar2 < 0x14)) {
          if (puVar12[1] == 0) {
            uVar5 = (ulonglong)uVar2 + 0x4871;
            iVar7 = (int)((uVar5 + (uVar5 & 0x7fffffff) * 2 & 0xffffffff) << 2);
            *(int *)(iVar7 + (int)piVar6) = *(int *)(iVar7 + (int)piVar6) + 1;
          }
          else {
            piVar10 = (int *)((int)piVar6 +
                             (int)(((ulonglong)uVar2 + ((ulonglong)uVar2 & 0x7fffffff) * 2 &
                                   0xffffffff) << 2) + 0x36550);
            *piVar10 = *piVar10 + 1;
          }
        }
        iVar11 = iVar11 + 1;
        puVar12 = puVar12 + 0x14;
      } while (iVar11 < piVar6[0x599]);
    }
  }
  uVar5 = func_0x82cc62f0(*(undefined4 *)(*piVar6 + 0x18),0x21);
  if ((uVar5 & 0xffffffff) != 0) {
    iVar7 = FUN_827a4b28(uVar5,0,0,0);
    iVar11 = *(int *)(iVar7 + 0xc);
    iVar15 = 0;
    if (3 < iVar11) {
      iVar14 = 0;
      do {
        iVar15 = iVar15 + 4;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x10);
        *(float *)(iVar13 + 0x10) = -*(float *)(iVar13 + 4);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 4) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x14);
        *(float *)(iVar13 + 0x14) = -*(float *)(iVar13 + 8);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 8) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x40);
        *(float *)(iVar13 + 0x40) = -*(float *)(iVar13 + 0x34);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x34) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x44);
        *(float *)(iVar13 + 0x44) = -*(float *)(iVar13 + 0x38);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x38) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x70);
        *(float *)(iVar13 + 0x70) = -*(float *)(iVar13 + 100);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 100) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0x74);
        *(float *)(iVar13 + 0x74) = -*(float *)(iVar13 + 0x68);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x68) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0xa0);
        *(float *)(iVar13 + 0xa0) = -*(float *)(iVar13 + 0x94);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x94) = -fVar1;
        iVar13 = iVar14 + *(int *)(iVar7 + 0x14);
        fVar1 = *(float *)(iVar13 + 0xa4);
        *(float *)(iVar13 + 0xa4) = -*(float *)(iVar13 + 0x98);
        *(float *)(iVar14 + *(int *)(iVar7 + 0x14) + 0x98) = -fVar1;
        iVar14 = iVar14 + 0xc0;
      } while (iVar15 < iVar11 + -3);
    }
    if (iVar15 < iVar11) {
      iVar11 = iVar11 - iVar15;
      iVar15 = iVar15 * 0x30;
      do {
        iVar14 = *(int *)(iVar7 + 0x14) + iVar15;
        fVar1 = *(float *)(iVar14 + 0x10);
        *(float *)(iVar14 + 0x10) = -*(float *)(iVar14 + 4);
        *(float *)(*(int *)(iVar7 + 0x14) + iVar15 + 4) = -fVar1;
        iVar14 = *(int *)(iVar7 + 0x14) + iVar15;
        fVar1 = *(float *)(iVar14 + 0x14);
        *(float *)(iVar14 + 0x14) = -*(float *)(iVar14 + 8);
        *(float *)(*(int *)(iVar7 + 0x14) + iVar15 + 8) = -fVar1;
        iVar15 = iVar15 + 0x30;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
    iVar11 = *(int *)(iVar7 + 4);
    iVar15 = 0;
    if (3 < iVar11) {
      iVar14 = 0;
      do {
        iVar15 = iVar15 + 4;
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 4) = -*(float *)(iVar13 + 4);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 8) = -*(float *)(iVar13 + 8);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x10) = -*(float *)(iVar13 + 0x10);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x14) = -*(float *)(iVar13 + 0x14);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x1c) = -*(float *)(iVar13 + 0x1c);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x20) = -*(float *)(iVar13 + 0x20);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x28) = -*(float *)(iVar13 + 0x28);
        iVar13 = *(int *)(iVar7 + 0x18) + iVar14;
        *(float *)(iVar13 + 0x2c) = -*(float *)(iVar13 + 0x2c);
        iVar14 = iVar14 + 0x30;
      } while (iVar15 < iVar11 + -3);
    }
    if (iVar15 < iVar11) {
      iVar11 = iVar11 - iVar15;
      iVar15 = iVar15 * 0xc;
      do {
        iVar14 = *(int *)(iVar7 + 0x18) + iVar15;
        *(float *)(iVar14 + 4) = -*(float *)(iVar14 + 4);
        iVar14 = *(int *)(iVar7 + 0x18) + iVar15;
        *(float *)(iVar14 + 8) = -*(float *)(iVar14 + 8);
        iVar15 = iVar15 + 0xc;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
    func_0x82c49338(piVar6 + 0xdb20,iVar7);
    func_0x82c49338(piVar6 + 0xdb60,iVar7);
    piVar6[0x10e4e] = 0;
    piVar6[0xdb1c] = iVar7;
    func_0x82b739b0(piVar6);
    iVar11 = 0;
    if (0 < piVar6[0xc6fa]) {
      piVar10 = piVar6 + 0xcef5;
      do {
        uVar2 = piVar10[-1];
        if ((-1 < (int)uVar2) && ((int)uVar2 < 0x14)) {
          if ((*piVar10 == 0) || (*piVar10 != 1)) {
            piVar8 = (int *)((int)piVar6 +
                            (int)(((ulonglong)uVar2 + ((ulonglong)uVar2 & 0x7fffffff) * 2 &
                                  0xffffffff) << 2) + 0x366e0);
            *piVar8 = *piVar8 + 1;
          }
          else {
            uVar5 = (ulonglong)uVar2 + 0x4893;
            iVar7 = (int)((uVar5 + (uVar5 & 0x7fffffff) * 2 & 0xffffffff) << 2);
            *(int *)(iVar7 + (int)piVar6) = *(int *)(iVar7 + (int)piVar6) + 1;
          }
        }
        iVar11 = iVar11 + 1;
        piVar10 = piVar10 + 0x14;
      } while (iVar11 < piVar6[0xc6fa]);
    }
  }
  uVar5 = func_0x82cc62f0(*(undefined4 *)(*piVar6 + 0x18),0x20);
  if ((uVar5 & 0xffffffff) != 0) {
    uVar9 = 0;
    if (((piVar6[0x6a] != 0) && (piVar6[0x6e] != 0)) && (0 < *(int *)(piVar6[0x6e] + 0x1198))) {
      uVar9 = 1;
    }
    FUN_82b71458(piVar6 + 0xda08,uVar5,piVar6[0x10e52],uVar9,0);
  }
  func_0x8279d358(uVar4);
  return;
}

